/**
 * @file main.c
 * @brief Entry point: initializes all modules and starts tasks
 */

#include <stdio.h>
#include "lvgl.h"
#include "data_bus/data_bus.h"
#include "clock/datetime.h"
#include "periph_buses/periph_buses.h"
#include "sensors/read_sensors.h"
#include "save_data/save_data.h"
#include "ui_bridge/display_init.h"
#include "ui_bridge/ui_bridge.h"
#include "ui_bridge/brightness_cntrl.h"
#include "io_expander/io_expander.h"
#include "esp_lvgl_port.h"
#include "ui.h"

void app_main(void)
{
    ESP_ERROR_CHECK(bus_i2c_init());
    ESP_ERROR_CHECK(bus_spi_init());

    ESP_ERROR_CHECK(tca9555_init());
    
    lv_disp_t *disp = display_init();
    touch_init(disp);

    lvgl_port_lock(0);
    ui_init();
    lvgl_port_unlock();

    ESP_ERROR_CHECK(backlight_init());
    
    ESP_ERROR_CHECK(init_queue());
    ESP_ERROR_CHECK(rtc_sync_task_create());
    
    ESP_ERROR_CHECK(ui_bridge_task_create());
    ESP_ERROR_CHECK(read_sensors_task_create());
    ESP_ERROR_CHECK(save_data_task_create());

    ESP_ERROR_CHECK(tca9555_set_backlight(true));
    ESP_ERROR_CHECK(backlight_set_percent(100));
}
