#ifndef __I2C_SUPPORT_H__
#define __I2C_SUPPORT_H__

/* Device Controller includes */
#include "device_controller.h"

#include <stdint.h>

/* I2C */
void open_i2c(void);
void close_i2c(void);

uint8_t i2c_write(uint8_t *buf, uint16_t size, int need_crc);
uint8_t i2c_read(uint8_t *buf, uint16_t size);

#endif
