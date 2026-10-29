/**
 * @file read_sensors.h
 * @brief Read data from sensors
 */

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @brief Create task for sensors reading
 * 
 * @return ESP_OK               Success
 * @return ESP_ERR_NO_MEM       Not enough memory for task creation
 */
esp_err_t read_sensors_task_create(void);

#ifdef __cplusplus
}
#endif
