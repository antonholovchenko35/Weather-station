#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

esp_err_t backlight_init(void);
esp_err_t backlight_set_percent(uint32_t val);

#ifdef __cplusplus
}
#endif