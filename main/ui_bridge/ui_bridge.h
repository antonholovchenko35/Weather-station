/**
 * @file ui_bridge.h
 * @brief Updating of the sensor values on the UI
 */

#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create task for UI updating
 *
 * @return ESP_OK               Success
 * @return ESP_ERR_NO_MEM       Not enough memory for task creation
 */
esp_err_t ui_bridge_task_create(void);

#ifdef __cplusplus
}
#endif
