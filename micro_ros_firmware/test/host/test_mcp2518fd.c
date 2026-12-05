// SPI 对端替身只模拟芯片寄存器和 FIFO。初始化、帧编解码及错误处理均跑实际驱动。
#include "can4_spi.h"
#include "mcp2518fd.h"
#include <assert.h>
#include <string.h>

static uint8_t chip[4096];
static bool connected, corrupt_once, int_connected = true, int_stuck_low;
static bool unplug_on_ram_write, brownout_latched;
static bool power_on = true;
static bool ext_power_read_ok = true;
static bool fail_spi_once = false;
static bool spi_init_ok = true;
static uint32_t ext_power_mv = 24000U;
static unsigned resets, normal_tx, rx_pending, power_off_count, power_on_count, spi_transfers, spi_inits;
static uint32_t init_delay_ms_total;

static void put32(unsigned reg, uint32_t value) {
  for (unsigned i = 0; i < 4; ++i) chip[reg + i] = value >> (8 * i);
}

static unsigned fifo_ua(unsigned reg) {
  return chip[reg] | ((unsigned)chip[reg + 1] << 8);
}

static void reset_fifos(void) {
  put32(0x64, 0);
  put32(0x70, 8U * 72U);
  rx_pending = 0;
  chip[0x60] = 1;
  chip[0x6c] = 0;
}

// 微芯 CRC-16 的逐位参考算法（多项式 x^16+x^15+x^2+1）。
static uint16_t crc(const uint8_t *bytes, unsigned size) {
  unsigned value = 0xffff;
  for (unsigned i = 0; i < size; ++i) {
    for (unsigned mask = 128; mask; mask >>= 1) {
      bool feedback = !!(value & 0x8000) != !!(bytes[i] & mask);
      value <<= 1;
      if (feedback) value ^= 0x8005;
    }
  }
  return value;
}

static void reset_registers(void) {
  memset(chip, 0, sizeof(chip));
  chip[2] = 4U << 5;
  chip[3] = 4U;
  put32(0xe00, 0x460); // OSCRDY、CLKODIV
  chip[0xe14] = 0x01;
  reset_fifos();
}

bool can4_spi_init(void) { ++spi_inits; return spi_init_ok; }
void can4_spi_power_set(bool on) {
  if (!on) {
    if (power_on) ++power_off_count;
    power_on = false;
  } else {
    if (!power_on) {
      ++power_on_count;
      brownout_latched = false;
    }
    power_on = true;
  }
}
bool can4_ext_power_mv(uint32_t *out_mv) {
  if (!out_mv || !ext_power_read_ok) return false;
  *out_mv = ext_power_mv;
  return true;
}
void can4_init_delay_ms(uint32_t ms) { init_delay_ms_total += ms; }
bool can4_irq_asserted(void) {
  return int_stuck_low || (int_connected && (chip[0x6c] & 9U) &&
      (chip[0x68] & 1U) && (chip[0x1e] & 2U));
}

bool can4_spi_transfer(const uint8_t *tx, uint8_t *rx, uint16_t length, bool may_block) {
  ++spi_transfers;
  unsigned addr = ((tx[0] & 15U) << 8) | tx[1];
  assert(length <= CAN4_SPI_MAX_BYTES);
  assert(may_block == (tx[0] >> 4 == 11 && addr >= 0x400 && addr < 0xc00));
  memset(rx, 0xff, length);
  if (fail_spi_once) {
    fail_spi_once = false;
    return false;
  }
  if (!connected || !power_on || brownout_latched) return true; // 拔掉/欠压锁死时 H7 传输仍返回 true但读回 0xFF
  switch (tx[0] >> 4) {
  case 0:
    assert(length == 2 && addr == 0 && (chip[2] >> 5) == 4);
    ++resets;
    reset_registers();
    return true;
  case 2:
    assert(addr + length - 2 <= sizeof(chip));
    if (addr >= 0x400 && addr < 0xc00 && unplug_on_ram_write) {
      connected = false;
      return true;
    }
    memcpy(chip + addr, tx + 2, length - 2);
    if (addr <= 3 && addr + length - 2 > 3) {
      chip[2] = (chip[2] & 31U) | ((chip[3] & 7U) << 5);
      if ((chip[3] & 7U) == 4) reset_fifos();
    }
    if (addr == 0x5d && (tx[2] & 3U) == 3U) {
      unsigned head = fifo_ua(0x64);
      if ((chip[2] >> 5) == 2) {
        assert(chip[0x1d0] == 0x82);
        assert(chip[0x404 + head] == 0xcf); // 64 字节 FD+BRS；启动回环必须覆盖长写和长读
        memcpy(chip + 0x400 + fifo_ua(0x70), chip + 0x400 + head, 72);
        rx_pending = 1;
        chip[0x6c] |= 1;
      } else {
        assert((chip[2] >> 5) == 0);
        ++normal_tx;
      }
      put32(0x64, (head + 72U) % (8U * 72U));
    }
    if (addr == 0x6c && rx_pending) chip[0x6c] |= 1;
    if (addr == 0x69 && (tx[2] & 1U)) {
      assert(rx_pending);
      put32(0x70, 8U * 72U + (fifo_ua(0x70) - 8U * 72U + 72U) % (16U * 72U));
      if (--rx_pending == 0) chip[0x6c] &= ~1U;
    }
    return true;
  case 11: {
    unsigned size = (addr >= 0x400 && addr < 0xc00) ? 4U * tx[2] : tx[2];
    assert(length == size + 5 && addr + size <= sizeof(chip));
    memcpy(rx, tx, 3);
    memcpy(rx + 3, chip + addr, size);
    uint16_t expected = crc(rx, size + 3);
    rx[size + 3] = expected >> 8;
    rx[size + 4] = expected ^ corrupt_once;
    corrupt_once = false;
    return true;
  }
  default: assert(false); return false;
  }
}

int main(void) {
  reset_registers();
  assert(!mcp2518fd_init() && !mcp2518fd_ready());
  connected = true;
  chip[2] = 0; // 只复位了 MCU，外部控制器仍处在正常模式
  corrupt_once = true;
  assert(mcp2518fd_init() && resets == 1 && normal_tx == 0);
  assert(mcp2518fd_ready() && (chip[2] >> 5) == 0);
  assert(chip[6] == 30 && chip[5] == 7 && chip[10] == 4 && chip[9] == 1);
  can_tx_frame_t frame = {.can_id = 0x1abcdef1, .is_extended = true,
                          .is_fd = true, .is_brs = true, .size = 64};
  for (unsigned i = 0; i < sizeof(frame.data); ++i) frame.data[i] = 0xf0 ^ i;
  assert(mcp2518fd_transmit(&frame, 15) && normal_tx == 1);
  uint32_t id = (frame.can_id >> 18) | ((frame.can_id & 0x3ffffU) << 11);
  for (unsigned i = 0; i < 4; ++i) assert(chip[0x400 + i] == (uint8_t)(id >> (8 * i)));
  assert(chip[0x404] == 0xdf && !memcmp(chip + 0x408, frame.data, 64));
  for (unsigned n = 1; n < 8; ++n) {
    frame.data[0] = n;
    assert(mcp2518fd_transmit(&frame, 15) && chip[0x408 + n * 72] == n);
  }
  assert(fifo_ua(0x64) == 0);
  chip[0x60] = 0;
  assert(!mcp2518fd_transmit(&frame, 15) && normal_tx == 8 && mcp2518fd_ready());

  can_rx_ring_t ring;
  can_rx_ring_init(&ring);
  const unsigned slot = 0x400 + 8 * 72;
  put32(slot, 0x456);
  put32(slot + 4, 0xc9); // 标准 CAN FD + BRS、12 字节
  memcpy(chip + slot + 8, frame.data, 12);
  rx_pending = 1;
  chip[0x6c] = 9; // 非空且曾溢出
  mcp2518fd_drain(&ring, 123);
  can_rx_frame_t received;
  assert(can_rx_ring_pop(&ring, &received, 1) == 1);
  assert(received.bus_index == 3 && received.can_id == 0x456 && received.rx_tick_ms == 123);
  assert(received.dlc == 12 && received.is_fd && received.is_brs && !received.is_extended);
  assert(!memcmp(received.data, frame.data, 12) && mcp2518fd_rx_overflows() == 1);
  // 末槽 RTR 后紧跟首槽的有效帧，两者同拍消费。
  put32(0x70, (8 + 15) * 72);
  chip[slot + 15 * 72 + 4] = 0x28;
  rx_pending = 2;
  chip[0x6c] = 1;
  mcp2518fd_drain(&ring, 124);
  assert((chip[0x6c] & 1U) == 0 && can_rx_ring_pop(&ring, &received, 1) == 1);
  assert(received.can_id == 0x456 && received.rx_tick_ms == 124);
  chip[0x60] = 1;
  unplug_on_ram_write = true;
  assert(!mcp2518fd_transmit(&frame, 15) && !mcp2518fd_ready() && normal_tx == 8);
  unplug_on_ram_write = false;
  connected = true;
  int_connected = false;
  assert(!mcp2518fd_init() && !mcp2518fd_ready() && normal_tx == 8);
  int_stuck_low = true;
  assert(!mcp2518fd_init() && !mcp2518fd_ready());

  // 1) 开机未上电失败后，后续上电通过非阻塞 drain() 自动重初始化恢复上线。
  int_stuck_low = false;
  int_connected = true;
  connected = false;
  assert(!mcp2518fd_init() && !mcp2518fd_ready());
  connected = true;
  chip[2] = 4U << 5;
  uint32_t t = 100U;
  mcp2518fd_drain(&ring, t); // arm backoff
  for (int i = 0; i < 60 && !mcp2518fd_ready(); ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && mcp2518fd_transmit(&frame, 15));

  // 2) 模拟欠压锁死（SPI 读全 0xFF 直到 PC15 硬断电再上电）：连续软件重试失败后触发 power cycle 并恢复。
  brownout_latched = true;
  unsigned prev_off = power_off_count, prev_on = power_on_count;
  t += 600U;
  mcp2518fd_drain(&ring, t); // 触发 HEALTH_CHECK 发现 CRC/SPI 错误
  assert(!mcp2518fd_ready());
  for (int i = 0; i < 120 && !mcp2518fd_ready(); ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && power_off_count > prev_off && power_on_count > prev_on && power_on);

  // 3) 静默掉电（模块被意外复位回 CONFIG 模式）：周期巡检发现后自动恢复 NORMAL。
  chip[2] = 4U << 5;
  t += 600U;
  mcp2518fd_drain(&ring, t);
  assert(!mcp2518fd_ready());
  for (int i = 0; i < 60 && !mcp2518fd_ready(); ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && (chip[2] >> 5) == 0);

  // 4) 运行期 TX FIFO1 卡死（连续 8 次满且持续 >=500ms）：自动触发软件重初始化恢复。
  chip[0x60] = 0;
  for (int i = 0; i < 8; ++i) assert(!mcp2518fd_transmit(&frame, 15));
  t += 10U;
  mcp2518fd_drain(&ring, t); // 记录卡死起点
  assert(mcp2518fd_ready());
  t += 600U;
  mcp2518fd_drain(&ring, t); // 超过 500ms 触发重初始化
  assert(!mcp2518fd_ready());
  for (int i = 0; i < 60 && !mcp2518fd_ready(); ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && (chip[0x60] & 1U) == 1U && mcp2518fd_transmit(&frame, 15));

  // 5) 仅 USB 供电开机（VCC_IN=0）：不使能 PC15、不初始化 SPI、不发 SPI，轮询数秒仍保持静默；滞回区间 7V 不误触发。
  ext_power_mv = 0U;
  unsigned prev_spi = spi_transfers, prev_spi_inits = spi_inits;
  prev_on = power_on_count;
  assert(!mcp2518fd_init() && !mcp2518fd_ready() && !power_on);
  assert(spi_transfers == prev_spi && spi_inits == prev_spi_inits && power_on_count == prev_on);
  for (int i = 0; i < 30; ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(!mcp2518fd_ready() && !power_on && spi_transfers == prev_spi &&
         spi_inits == prev_spi_inits && power_on_count == prev_on);
  ext_power_mv = 7000U; // 低于 CAN4_EXT_POWER_ON_MV(8000)，保持关闭
  t += 250U;
  mcp2518fd_drain(&ring, t);
  assert(!mcp2518fd_ready() && !power_on && spi_transfers == prev_spi &&
         spi_inits == prev_spi_inits && power_on_count == prev_on);

  // 5b) 模拟 USB 枚举期间插入外接电源：power_on 初始为 false，mcp2518fd_init() 使能 PC15、等待稳定时间再初始化上线。
  ext_power_mv = 24000U;
  uint32_t prev_delay = init_delay_ms_total;
  prev_on = power_on_count;
  assert(mcp2518fd_init() && mcp2518fd_ready() && power_on);
  assert(power_on_count == prev_on + 1U && init_delay_ms_total >= prev_delay + 30U);
  // 复位回仅 USB 无电状态以测场景 6（运行期插电热恢复）
  ext_power_mv = 0U;
  assert(!mcp2518fd_init() && !mcp2518fd_ready() && !power_on);
  prev_on = power_on_count;

  // 6) 运行中插上外接电源（24V）：使能 PC15 并完成非阻塞重初始化上线。
  ext_power_mv = 24000U;
  for (int i = 0; i < 40 && !mcp2518fd_ready(); ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && power_on && power_on_count == prev_on + 1U && mcp2518fd_transmit(&frame, 15));

  // 7) 在线运行中拔掉外接电源：7V、单次 0V 毛刺或 ADC 读失败均不误断电；连续 2 次 <6.5V 才断电释放引脚。
  ext_power_mv = 7000U;
  t += 250U;
  mcp2518fd_drain(&ring, t);
  assert(mcp2518fd_ready() && power_on);
  ext_power_mv = 0U;
  t += 250U;
  mcp2518fd_drain(&ring, t); // 第 1 次低电压样本，消抖保持在线
  assert(mcp2518fd_ready() && power_on);
  ext_power_read_ok = false;
  t += 250U;
  mcp2518fd_drain(&ring, t); // ADC 采样异常保持当前电源态
  assert(mcp2518fd_ready() && power_on);
  ext_power_read_ok = true;
  ext_power_mv = 24000U;
  t += 250U;
  mcp2518fd_drain(&ring, t); // 电压恢复，清零低电压计数
  assert(mcp2518fd_ready() && power_on);
  ext_power_mv = 0U;
  t += 250U;
  mcp2518fd_drain(&ring, t); // 再次第 1 次低电压
  assert(mcp2518fd_ready() && power_on);
  t += 250U;
  mcp2518fd_drain(&ring, t); // 连续第 2 次低电压，确认断电
  assert(!mcp2518fd_ready() && !power_on);
  prev_spi = spi_transfers;
  prev_on = power_on_count;
  for (int i = 0; i < 30; ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(!mcp2518fd_ready() && !power_on && spi_transfers == prev_spi && power_on_count == prev_on);

  // 8) 欠压重试进入 R_POWER_OFF 期间拔掉外接电源：等待到期后不得重新拉高 PC15。
  ext_power_mv = 24000U;
  for (int i = 0; i < 40 && !mcp2518fd_ready(); ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready() && power_on);
  brownout_latched = true;
  prev_off = power_off_count;
  t += 600U;
  mcp2518fd_drain(&ring, t); // 触发健康检查失败进入离线重试
  assert(!mcp2518fd_ready());
  // 推进状态机直至进入 R_POWER_OFF（power_on 刚被拉低）
  for (int i = 0; i < 120 && power_off_count == prev_off; ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(power_off_count == prev_off + 1U && !power_on);
  // 在 POWER_OFF_MS(60ms) 到期前拔掉外接电源，随后推进超过 60ms 及更长时间
  ext_power_mv = 0U;
  prev_on = power_on_count;
  for (int i = 0; i < 40; ++i) {
    t += 25U;
    mcp2518fd_drain(&ring, t);
  }
  // 9) 单次瞬态 SPI 读超时可通过有界重读自愈，不掉线。
  ext_power_mv = 24000U;
  for (int i = 0; i < 40 && !mcp2518fd_ready(); ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready());
  fail_spi_once = true;
  t += 600U;
  mcp2518fd_drain(&ring, t);
  assert(mcp2518fd_ready());

  // 10) TX 满拒绝累计后，若硬件 FIFO1 已排空且无后续发送，不误触发 TX_STALL。
  chip[0x60] = 0;
  for (int i = 0; i < 8; ++i) assert(!mcp2518fd_transmit(&frame, 15));
  t += 10U;
  mcp2518fd_drain(&ring, t);
  assert(mcp2518fd_ready());
  chip[0x60] = 1; // 硬件 FIFO1 已发空
  t += 600U;
  mcp2518fd_drain(&ring, t);
  assert(mcp2518fd_ready());

  // 11) 模块缺失时 power-cycle 退避指数拉长，不保持固定 3s 高频开关 PC15，插回后仍可恢复。
  connected = false;
  prev_off = power_off_count;
  t += 600U;
  mcp2518fd_drain(&ring, t); // 触发离线
  assert(!mcp2518fd_ready());
  for (int i = 0; i < 120; ++i) {
    t += 100U; // 推进 12s
    mcp2518fd_drain(&ring, t);
  }
  // 若无退避，12s 内约触发 4 次 power cycle；退避后 12s 内不超过 3 次。
  assert(power_off_count - prev_off >= 1U && power_off_count - prev_off <= 3U);
  connected = true;
  for (int i = 0; i < 400 && !mcp2518fd_ready(); ++i) {
    t += 100U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready());

  // 12) can4_spi_init() 首次失败后，后续重初始化可补齐 SPI 初始化并上线。
  spi_init_ok = false;
  assert(!mcp2518fd_init() && !mcp2518fd_ready());
  spi_init_ok = true;
  mcp2518fd_drain(&ring, t);
  for (int i = 0; i < 60 && !mcp2518fd_ready(); ++i) {
    t += 50U;
    mcp2518fd_drain(&ring, t);
  }
  assert(mcp2518fd_ready());
}
