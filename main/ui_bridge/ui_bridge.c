#include <stdbool.h>
#include <math.h>

#include "ui_bridge.h"
#include "ui.h"
#include "data_bus/data_bus.h"
#include "clock/datetime.h"
#include "save_data/save_data.h"
#include "settings/settings.h"

#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"

#define UI_LOOP_PERIOD_MS   200

static const char *TAG = "UI bridge";

// all update functions must be called with the LVGL lock held
// valid == false: "--" is shown instead of value

// room temperature (BME280), °C
static void update_temp_in(float temp, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_temperature_in, "%.1f", temp);
    else
        lv_label_set_text(ui_temperature_in, "--.-");
}

// outdoor temperature (DS18B20), °C
static void update_temp_out(float temp, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_temperature_out, "%.1f", temp);
    else
        lv_label_set_text(ui_temperature_out, "--.-");
}

// room humidity (BME280), %
static void update_humidity(float hum, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_hum_text, "%2d", (int)roundf(hum));
    else
        lv_label_set_text(ui_hum_text, "--");
}

// atmospheric pressure (BME280), hPa
static void update_pressure(float press, bool valid){
    if (valid)
        lv_label_set_text_fmt(ui_press_text, "%3d", (int)roundf(press));
    else
        lv_label_set_text(ui_press_text, "---");
}

static void update_sensor_data(const data_sensors_t data){
    update_temp_in(data.bme280_temp, data.bme280_valid);
    update_temp_out(data.ds18b20_temp, data.ds18b20_valid);
    update_humidity(data.bme280_hum, data.bme280_valid);
    update_pressure(data.bme280_press, data.bme280_valid);
}

static void update_time(const time_struct_t *t, bool valid){
    if (valid){
        lv_label_set_text_fmt(ui_Time, "%02u:%02u", t->tm_hour, t->tm_min);
        lv_label_set_text_fmt(ui_Date, "%02u.%02u.%04u", t->tm_mday, t->tm_mon, t->tm_year);
        lv_label_set_text_fmt(ui_Time_and_date_val, "%02u:%02u %02u.%02u.%04u",
                              t->tm_hour, t->tm_min, t->tm_mday, t->tm_mon, t->tm_year);
    } else {
        lv_label_set_text(ui_Time, "--:--");
        lv_label_set_text(ui_Date, "--.--.----");
        lv_label_set_text(ui_Time_and_date_val, "--:-- --.--.----");
    }
}

static void ui_bme280_set_status(const bool valid){
    const char *text = valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE;

    if (strcmp(lv_label_get_text(ui_BME280_status_label), text) != 0){
        lv_label_set_text(ui_BME280_status_label, valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE);
        lv_obj_set_style_text_color(ui_BME280_status_label, lv_color_hex(valid ? 0x00FF42 : 0xFF3B30), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
}

static void ui_ds18b20_set_status(const bool valid){
    const char *text = valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE;

    if (strcmp(lv_label_get_text(ui_DS18B20_status_label), text) != 0){
        lv_label_set_text(ui_DS18B20_status_label, valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE);
        lv_obj_set_style_text_color(ui_DS18B20_status_label, lv_color_hex(valid ? 0x00FF42 : 0xFF3B30), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
}

static void ui_sd_set_status(const bool valid){
    const char *text = valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE;

    if (strcmp(lv_label_get_text(ui_SD_status_label), text) != 0){
        lv_label_set_text(ui_SD_status_label, valid ? LV_SYMBOL_OK : LV_SYMBOL_CLOSE);
        lv_obj_set_style_text_color(ui_SD_status_label, lv_color_hex(valid ? 0x00FF42 : 0xFF3B30), LV_PART_MAIN | LV_STATE_DEFAULT);
    }
}

static void ui_bridge_task(void *arg){
    data_sensors_t data;
    time_struct_t ds3231_time;
    esp_err_t ds3231_valid;

    TickType_t last_wake = xTaskGetTickCount();

    for (; ;){
        time_t now = time(NULL);
        struct tm now_tm;
        localtime_r(&now, &now_tm);

        ds3231_time = (time_struct_t){
            .tm_year = now_tm.tm_year + 1900,
            .tm_mon = now_tm.tm_mon + 1,
            .tm_mday = now_tm.tm_mday,
            .tm_hour = now_tm.tm_hour,
            .tm_min = now_tm.tm_min,
            .tm_sec = now_tm.tm_sec
        };
        ds3231_valid = (ds3231_time.tm_year >= 2000) ? ESP_OK : ESP_ERR_INVALID_STATE;

        lvgl_port_lock(0);
        if (receive_queue_ui(&data) == pdTRUE){
            update_sensor_data(data);

            ui_bme280_set_status(data.bme280_valid);
            ui_ds18b20_set_status(data.ds18b20_valid);
        }

        ui_sd_set_status(sd_get_status());
        
        update_time(&ds3231_time, (ds3231_valid == ESP_OK) ? true : false);

        lvgl_port_unlock();

        xTaskDelayUntil(&last_wake, pdMS_TO_TICKS(UI_LOOP_PERIOD_MS));
    }
}

static void set_log_interval_label(void){
    lvgl_port_lock(0);

    uint32_t sec = sensors_storage_period_ms / 1000;
    if (sec < 60)
        lv_label_set_text_fmt(ui_Log_interval_val, "%ld s", sec);
    else if (sec >= 60 && sec < 3600)
        lv_label_set_text_fmt(ui_Log_interval_val, "%ld m", sec / 60);
    else
        lv_label_set_text_fmt(ui_Log_interval_val, "%ld h", sec / 3600);

    lvgl_port_unlock();
}

esp_err_t ui_bridge_task_create(void){
    BaseType_t err = xTaskCreate(ui_bridge_task, "UI_Bridge", 4096, NULL, 2, NULL);
    ESP_RETURN_ON_FALSE(err == pdPASS, ESP_ERR_NO_MEM, TAG, "Failed to create UI bridge task");

    set_log_interval_label();

    return ESP_OK;
}
