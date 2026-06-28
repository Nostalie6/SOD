#ifndef __UART_SUPPORT_H__
#define __UART_SUPPORT_H__

/* Device Controller includes */
#include "device_controller.h"

#include <stdint.h>

void open_uart();
void uart_trans_data(uint8_t *uart_data, uint32_t size);

#endif
