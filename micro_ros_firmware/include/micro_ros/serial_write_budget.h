#ifndef SERIAL_WRITE_BUDGET_H
#define SERIAL_WRITE_BUDGET_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
  void *context;
  uint32_t (*now_ms)(void *context);
  int (*available)(void *context);
  size_t (*write)(void *context, const uint8_t *data, size_t size);
  void (*wait)(void *context);
} serial_write_ports_t;
// 等待发送队列留出至少 min_space 字节可用空间；超时返回 false 且不写入任何字节。
bool serial_write_wait_space(const serial_write_ports_t *ports,
    size_t min_space, uint32_t deadline_ms);
// write 端口只接收不大于 available 的片段；截止点可由多次 framing 回调共享。
size_t serial_write_until(const serial_write_ports_t *ports,
    const uint8_t *data, size_t size, uint32_t deadline_ms);
#ifdef __cplusplus
}
#endif
#endif
