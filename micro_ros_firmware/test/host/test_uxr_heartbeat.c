// 离线回归：直接编译锁定版本的 Micro-XRCE-DDS-Client output_reliable_stream.c，
// 复现 1 ms 轮询下 HEARTBEAT 永不触发的缺陷，并验证 NACK 重传、ACK 释放槽位与单槽 37 轴状态写入。
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include <uxr/client/config.h>
#include <ucdr/microcdr.h>
#include "core/session/stream/output_reliable_stream_internal.h"
#include "core/session/stream/seq_num_internal.h"
#include "core/session/submessage_internal.h"

enum {
  kMtu = 3072,
  kHistory = 4,
  kHeaderOffset = 8,
  kStatePayloadBytes = 2815,
};

static bool write_one_message(uxrOutputReliableStream *stream, size_t payload_bytes, uint8_t fill) {
  ucdrBuffer ub;
  if (!uxr_prepare_reliable_buffer_to_write(stream, payload_bytes, &ub)) {
    return false;
  }
  uint8_t payload[kStatePayloadBytes];
  assert(payload_bytes <= sizeof(payload));
  memset(payload, fill, payload_bytes);
  return ucdr_serialize_array_uint8_t(&ub, payload, (uint32_t)payload_bytes);
}

int main(void) {
  static uint8_t storage[kMtu * kHistory];
  uxrOutputReliableStream stream;
  uxr_init_output_reliable_stream(&stream, storage, sizeof(storage), kHistory, kHeaderOffset);

  // 1) 37 电机 /motor/state (~2815 B) 在 MTU=3072 下必须单槽容纳，不分片。
  assert(write_one_message(&stream, kStatePayloadBytes, 0xA5));
  uint8_t *buf = NULL;
  size_t len = 0;
  uxrSeqNum seq = 0;
  assert(uxr_prepare_next_reliable_buffer_to_send(&stream, &buf, &len, &seq));
  assert(seq == 0);
  assert(len == kHeaderOffset + kStatePayloadBytes);
  // 确认没有第二个分片
  assert(!uxr_prepare_next_reliable_buffer_to_send(&stream, &buf, &len, &seq));
  assert(!uxr_is_output_up_to_date(&stream));

  // 2) 模拟 micro_ros_task 每 1 ms 轮询一次，验证到期必须触发 HEARTBEAT（而非无限推迟）。
  int heartbeats = 0;
  int64_t first_hb_ts = -1;
  int64_t second_hb_ts = -1;
  for (int64_t t = 0; t <= UXR_CONFIG_MIN_HEARTBEAT_TIME_INTERVAL * 2 + 5; ++t) {
    if (uxr_update_output_stream_heartbeat_timestamp(&stream, t)) {
      ++heartbeats;
      if (first_hb_ts < 0) first_hb_ts = t;
      else if (second_hb_ts < 0) second_hb_ts = t;
    }
  }
  assert(heartbeats >= 2);
  assert(first_hb_ts == UXR_CONFIG_MIN_HEARTBEAT_TIME_INTERVAL);
  assert(second_hb_ts == UXR_CONFIG_MIN_HEARTBEAT_TIME_INTERVAL * 2);

  // 3) 填满剩余 3 个历史槽（总计 4 个未确认槽位），第 5 条必须被拒绝。
  for (uint16_t i = 1; i < kHistory; ++i) {
    assert(write_one_message(&stream, 64, (uint8_t)(0x10 + i)));
    assert(uxr_prepare_next_reliable_buffer_to_send(&stream, &buf, &len, &seq));
    assert(seq == i);
  }
  assert(!write_one_message(&stream, 64, 0xFF));

  // 4) 注入 NACK（确认 0，声称 1 丢失），验证重传迭代器吐出未确认槽位。
  uxr_process_acknack(&stream, 0x0001U, 1);
  uxrSeqNum it = uxr_begin_output_nack_buffer_it(&stream);
  unsigned retransmitted = 0;
  while (uxr_next_reliable_nack_buffer_to_send(&stream, &buf, &len, &it)) {
    assert(len > kHeaderOffset);
    ++retransmitted;
  }
  assert(retransmitted == kHistory - 1);

  // 5) 注入全部 ACK，验证槽位全部释放、流同步完成，且可立即开始下一轮发送。
  uxr_process_acknack(&stream, 0x0000U, kHistory);
  assert(uxr_is_output_up_to_date(&stream));
  assert(!uxr_update_output_stream_heartbeat_timestamp(&stream, 1000));
  assert(write_one_message(&stream, kStatePayloadBytes, 0x5A));
  assert(uxr_prepare_next_reliable_buffer_to_send(&stream, &buf, &len, &seq));
  assert(seq == kHistory);
  return 0;
}
