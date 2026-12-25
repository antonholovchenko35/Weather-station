#pragma once

#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t max17043_sensor_init(i2c_master_bus_handle_t i2c_bus);

esp_err_t max17043_sensor_get_soc(uint8_t *soc_percent);

#ifdef __cplusplus
}
#endif
