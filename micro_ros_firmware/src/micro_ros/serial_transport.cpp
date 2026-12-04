#include "serial_transport.h"
#include <micro_ros_platformio.h>
#include <cdc_queue.h>
#include "serial_write_budget.h"
#if defined(USBCON) && defined(USE_USB_HS) && defined(USE_USB_HS_IN_FS)
#include <usbd_core.h>
#include <stm32h7xx_hal.h>
#include <stm32h7xx_ll_usb.h>
#endif

static_assert(CDC_TRANSMIT_QUEUE_BUFFER_SIZE >= 4096,
    "USB CDC TX queue must hold a complete reliable telemetry publication");

#if defined(USBCON) && defined(USE_USB_HS) && defined(USE_USB_HS_IN_FS)
// STM32H723 USB_OTG_HS FIFO SRAM 仅 4096 B (1024 words)；stm32duino 在 HS-in-FS 下
// 把 512 字节直接当 words 分配共 2056 words，导致 TX2 (CDC_IN) 与 EP0 混叠、TX3 < 16 words。
static constexpr uint16_t kUsbRxFifoWords = 256U;
static constexpr uint16_t kUsbTx0FifoWords = 64U;
static constexpr uint16_t kUsbTx1FifoWords = 16U;   // EP1 为 OUT，按 RM0468 最小 16 words 占位
static constexpr uint16_t kUsbTx2FifoWords = 512U;  // CDC_IN_EP (0x82): 2048 B
static constexpr uint16_t kUsbTx3FifoWords = 16U;   // CDC_CMD_EP (0x83): 64 B (>=16)
static_assert(kUsbTx0FifoWords >= 16U && kUsbTx1FifoWords >= 16U &&
              kUsbTx2FifoWords >= 16U && kUsbTx3FifoWords >= 16U,
    "RM0468 requires every DWC2 TX FIFO >= 16 words");
static_assert(static_cast<uint32_t>(kUsbRxFifoWords + kUsbTx0FifoWords +
              kUsbTx1FifoWords + kUsbTx2FifoWords + kUsbTx3FifoWords) * 4U <= USB_OTG_FIFO_SIZE,
    "USB OTG_HS FIFO allocation must fit in STM32H723 4096B SRAM");

extern "C" {
extern PCD_HandleTypeDef g_hpcd;
USBD_StatusTypeDef __real_USBD_LL_Init(USBD_HandleTypeDef *pdev);
USBD_StatusTypeDef __wrap_USBD_LL_Init(USBD_HandleTypeDef *pdev) {
  const USBD_StatusTypeDef status = __real_USBD_LL_Init(pdev);
  if (status == USBD_OK) {
    HAL_PCDEx_SetRxFiFo(&g_hpcd, kUsbRxFifoWords);
    HAL_PCDEx_SetTxFiFo(&g_hpcd, 0U, kUsbTx0FifoWords);
    HAL_PCDEx_SetTxFiFo(&g_hpcd, 1U, kUsbTx1FifoWords);
    HAL_PCDEx_SetTxFiFo(&g_hpcd, 2U, kUsbTx2FifoWords);
    HAL_PCDEx_SetTxFiFo(&g_hpcd, 3U, kUsbTx3FifoWords);
    (void)USB_FlushTxFifo(g_hpcd.Instance, 0x10U);
    (void)USB_FlushRxFifo(g_hpcd.Instance);
  }
  return status;
}
}
#endif
static bool g_budget_active = false;
static uint32_t g_write_deadline = 0U;
static constexpr uint32_t kWriteBudgetMs = 5U;
void serial_transport_send_begin(void) {
  g_write_deadline = millis() + kWriteBudgetMs;
  g_budget_active = true;
}
void serial_transport_send_end(void) { g_budget_active = false; }

static size_t bounded_write(uxrCustomTransport *transport,
    const uint8_t *data, size_t size, uint8_t *error) {
  // micro_ros 是唯一写者；IRQ 只释放队列，按可写空间切片避免进入 USBSerial 的等待循环。
  const serial_write_ports_t ports = {
    transport->args,
    [](void *) -> uint32_t { return millis(); },
    [](void *p) -> int { return static_cast<Stream *>(p)->availableForWrite(); },
    [](void *p, const uint8_t *bytes, size_t n) -> size_t {
      return static_cast<Stream *>(p)->write(bytes, n);
    },
    [](void *) { delay(1U); },
  };
  const uint32_t deadline = g_budget_active ? g_write_deadline : millis() + kWriteBudgetMs;
  const size_t sent = serial_write_until(&ports, data, size, deadline);
  *error = sent == size ? 0U : 1U;
  return sent;
}

void serial_transport_setup(Stream &serial) {
  rmw_uros_set_custom_transport(true, &serial,
      platformio_transport_open, platformio_transport_close,
      bounded_write, platformio_transport_read);
}
