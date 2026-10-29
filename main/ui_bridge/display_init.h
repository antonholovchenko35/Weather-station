#pragma once

#include "esp_err.h"
#include "lvgl.h"

lv_disp_t *display_init(void);
void touch_init(lv_disp_t *display);
