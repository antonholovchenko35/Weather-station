/**
 * @file io_expander.h
 * @brief TCA9555 IO expander access
 */

#pragma once

#include "esp_err.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C"{
#endif

esp_err_t tca9555_init();

esp_err_t tca9555_set_backlight(bool on);

bool tca9555_lock(uint32_t timeout_ms);
bool tca9555_unlock(void);

#ifdef __cplusplus
}
#endif
