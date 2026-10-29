#include <stdbool.h>
#include <math.h>

#include "ui_bridge.h"
#include "ui.h"
#include "data_bus/data_bus.h"

#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"

static const char *TAG = "UI bridge";

// all update functions must be called with the LVGL lock held
// valid == false: "--" is shown instead of value

// room temperature (BME280), °C
static void ui_bridge_update_temp_in(float temp, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_temperature_in, "%.1f", temp);
    else
        lv_label_set_text(ui_temperature_in, "--.-");
}

// outdoor temperature (DS18B20), °C
static void ui_bridge_update_temp_out(float temp, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_temperature_out, "%.1f", temp);
    else
        lv_label_set_text(ui_temperature_out, "--.-");
}

// room humidity (BME280), %
static void ui_bridge_update_humidity(float hum, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_hum_text, "%2d", (int)roundf(hum));
    else
        lv_label_set_text(ui_hum_text, "--");
}

// atmospheric pressure (BME280), hPa
static void ui_bridge_update_pressure(float press, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_press_text, "%3d", (int)roundf(press));
    else
        lv_label_set_text(ui_press_text, "---");
}

static void ui_bridge_task(void *arg){
    data_sensors_t data;

    for (; ;){
        if (receive_queue_ui(&data) == pdTRUE){
            lvgl_port_lock(0);

            ui_bridge_update_temp_in(data.bme280_temp, data.bme280_valid);
            ui_bridge_update_temp_out(data.ds18b20_temp, data.ds18b20_valid);
            ui_bridge_update_humidity(data.bme280_hum, data.bme280_valid);
            ui_bridge_update_pressure(data.bme280_press, data.bme280_valid);

            lvgl_port_unlock();
        }
    }
}

esp_err_t ui_bridge_task_create(void){
    BaseType_t err = xTaskCreate(ui_bridge_task, "UI_Bridge", 4096, NULL, 2, NULL);
    ESP_RETURN_ON_FALSE(err == pdPASS, ESP_ERR_NO_MEM, TAG, "Failed to create UI bridge task");

    return ESP_OK;
}
