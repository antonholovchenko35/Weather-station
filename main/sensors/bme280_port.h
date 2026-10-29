/**
 * @file bme280_port.h
 * @brief Interface functions connecting the Bosch BME280 API with ESP-IDF
 */

#pragma once

#include <stdint.h>
#include "bme280_defs.h"

#ifdef __cplusplus
extern "C"{
#endif

BME280_INTF_RET_TYPE bme280_i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t length, void *intf_ptr);
BME280_INTF_RET_TYPE bme280_i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t length, void *intf_ptr);
void bme_delay_us(uint32_t us, void *intf_ptr);

#ifdef __cplusplus
}
#endif
