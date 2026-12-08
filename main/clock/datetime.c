#include "datetime.h"
#include "ds3231.h"
#include "periph_buses/periph_buses.h"
#include "freertos/FreeRTOS.h"
#include "driver/i2c_master.h"
#include "freertos/semphr.h"
#include "esp_log.h"
#include "esp_check.h"

static const char *TAG = "Date and Time";

// mutex for excluding simultaneous acces to ds3231 from several tasks
static SemaphoreHandle_t s_time_mutex;

// handle of the rtc module
static ds3231_handle_t ds3231_handle;

// timer initialization. Runs from app_main only
esp_err_t init_timer(void){
    esp_err_t ret = ESP_OK;

    i2c_master_bus_handle_t i2c_bus = get_i2c_handle();
    ESP_RETURN_ON_FALSE(i2c_bus != NULL, ESP_ERR_INVALID_STATE, TAG, "I2C bus is not initialized");

    ds3231_config_t cfg = DS3231_DEFAULT_CONFIG();

    ESP_RETURN_ON_ERROR(ds3231_create(i2c_bus, &cfg, &ds3231_handle), TAG, "Failed to create DS3231 handle");

    s_time_mutex = xSemaphoreCreateMutex();
    ESP_GOTO_ON_FALSE(s_time_mutex != NULL, ESP_ERR_NO_MEM, err, TAG, "Failed to create time mutex");

    bool osc_on_battery;
    ESP_GOTO_ON_ERROR(ds3231_osc_battery_get_status(ds3231_handle, &osc_on_battery), err,
                      TAG, "Failed to read oscillator battery status");

    if (!osc_on_battery){
        ESP_GOTO_ON_ERROR(ds3231_osc_battery_set_status(ds3231_handle, true), err,
                          TAG, "Failed to enable oscillator on battery");
    }

    bool time_valid;
    ESP_GOTO_ON_ERROR(ds3231_get_time_valid(ds3231_handle, &time_valid), err,
                      TAG, "Failed to read time validity");

    if (!time_valid) {
        // struct for basic setting of the time
        // sets to date 26.08.2026 (Wednesday), 21:40
        struct tm rtc_time = {
            .tm_year = 126,
            .tm_mon = 7,
            .tm_mday = 26,
            .tm_wday = 3,
            .tm_hour = 21,
            .tm_min = 40,
            .tm_sec = 0
        };

        ESP_GOTO_ON_ERROR(ds3231_set_time(ds3231_handle, &rtc_time, DS3231_TIME_FORMAT_24H), err,
                          TAG, "Failed to set default time");
    }

    return ret;

    err:
        if (s_time_mutex != NULL){
            vSemaphoreDelete(s_time_mutex);
            s_time_mutex = NULL;
        }

        ds3231_delete(ds3231_handle);
        ds3231_handle = NULL;

        return ret;
}

// gets time from ds3231
esp_err_t get_time(time_struct_t *t){
    esp_err_t ret = ESP_OK;
    struct tm time_clk;

    ESP_RETURN_ON_FALSE(t != NULL, ESP_ERR_INVALID_ARG, TAG, "\"t\" must not be NULL");
    ESP_RETURN_ON_FALSE(s_time_mutex != NULL, ESP_ERR_INVALID_STATE, TAG, "Time module is not initialized");

    ESP_RETURN_ON_FALSE(xSemaphoreTake(s_time_mutex, pdMS_TO_TICKS(100)) == pdTRUE, ESP_ERR_TIMEOUT,
                        TAG, "Cannot take time mutex");

    ESP_GOTO_ON_FALSE(ds3231_get_time(ds3231_handle, &time_clk, NULL) == ESP_OK, ESP_FAIL, err,
                      TAG, "Cannot take time from module");

    xSemaphoreGive(s_time_mutex);

    t->tm_year = time_clk.tm_year + 1900;
    t->tm_mon = time_clk.tm_mon + 1;
    t->tm_mday = time_clk.tm_mday;
    t->tm_hour = time_clk.tm_hour;
    t->tm_min = time_clk.tm_min;
    t->tm_sec = time_clk.tm_sec;

    return ret;

    err:
        xSemaphoreGive(s_time_mutex);
        return ret;
}

esp_err_t set_time(time_struct_t *time_to_set){
    struct tm ds3231_time = {
        .tm_hour = time_to_set->tm_hour,
        .tm_min = time_to_set->tm_min,
        .tm_sec = time_to_set->tm_sec,

        .tm_mday = time_to_set->tm_mday,
        .tm_mon = time_to_set->tm_mon - 1,
        .tm_year = time_to_set->tm_year - 1900
    };

    if (xSemaphoreTake(s_time_mutex, pdMS_TO_TICKS(100)) == pdTRUE){
        ds3231_set_time(ds3231_handle, &ds3231_time, DS3231_TIME_FORMAT_24H);
        xSemaphoreGive(s_time_mutex);

        return ESP_OK;
    }

    return ESP_FAIL;
}
