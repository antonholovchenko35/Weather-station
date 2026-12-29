#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "read_sensors.h"
#include "data_bus/data_bus.h"
#include "periph_buses/periph_buses.h"
#include "settings/settings.h"
#include "max17043_sensor.h"

#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"

#include "config.h"
#include "settings/settings.h"
#include "clock/datetime.h"
#include "bme280.h"
#include "bme280_port.h"
#include "ds18x20.h"

static const char *TAG = "Sensors_init";

static data_sensors_t s_data;

static i2c_master_bus_handle_t s_i2c_bus;

static uint8_t s_bme280_invalid_count = 0;
static uint8_t s_ds18b20_invalid_count = 0;
static uint8_t s_max17043_invalid_count = 0;

static bool s_max17043_not_accessible = true;

static i2c_master_dev_handle_t s_bme280_i2c;

static uint32_t s_delay_us;
static struct bme280_dev s_dev;

static esp_err_t bme280_i2c_add_device(void){
    i2c_device_config_t cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = BME280_I2C_ADDR_PRIM,
        .scl_speed_hz = I2C_CLK_SPEED_HZ
    };

    ESP_RETURN_ON_ERROR(i2c_master_bus_add_device(s_i2c_bus, &cfg, &s_bme280_i2c),
                        TAG, "Failed to add BME280 to I2C bus");

    return ESP_OK;
}

static esp_err_t init_sensors(void){
    s_dev.read = bme280_i2c_read;
    s_dev.write = bme280_i2c_write;
    s_dev.intf = BME280_I2C_INTF;
    s_dev.delay_us = bme_delay_us;
    s_dev.intf_ptr = s_bme280_i2c;

    ESP_RETURN_ON_FALSE(bme280_init(&s_dev) == BME280_OK, ESP_FAIL, TAG, "Failed to initialize BME280");

    struct bme280_settings settings;

    bme280_get_sensor_settings(&settings, &s_dev);

    settings.filter = BME280_FILTER_COEFF_4;
    settings.osr_t = BME280_OVERSAMPLING_1X;
    settings.osr_p = BME280_OVERSAMPLING_8X;
    settings.osr_h = BME280_OVERSAMPLING_1X;

    ESP_RETURN_ON_FALSE(bme280_set_sensor_settings(BME280_SEL_ALL_SETTINGS, &settings, &s_dev) == BME280_OK,
                        ESP_ERR_INVALID_RESPONSE, TAG, "Failed to set BME280 settings");

    bme280_set_sensor_mode(BME280_POWERMODE_FORCED, &s_dev);

    bme280_cal_meas_delay(&s_delay_us, &settings);

    return ESP_OK;
}

static esp_err_t read_bme(void){
    struct bme280_data read_data;
    if (bme280_set_sensor_mode(BME280_POWERMODE_FORCED, &s_dev)){
        s_bme280_invalid_count++;

        if (s_bme280_invalid_count >= 5){
            bme280_not_accessible = true;
            return ESP_FAIL;
        }

        return ESP_OK;
    } /*else {
        bme280_not_accessible = false;
        s_bme280_invalid_count = 0;
    } */

    vTaskDelay(pdMS_TO_TICKS(s_delay_us/1000.0 + 1));
    if (bme280_get_sensor_data(BME280_ALL, &read_data, &s_dev)){
        s_bme280_invalid_count++;

        if (s_bme280_invalid_count >= 5){
            bme280_not_accessible = true;
            return ESP_FAIL;
        }

        return ESP_OK;
    } else {
        bme280_not_accessible = false;
        s_bme280_invalid_count = 0;
    }

    s_data.bme280_temp  = read_data.temperature;
    s_data.bme280_hum   = read_data.humidity;
    s_data.bme280_press = read_data.pressure / 100.0;
    s_data.bme280_valid = true;

    return ESP_OK;
}

static esp_err_t read_max17043(void){
    uint8_t soc;
    if (max17043_sensor_get_soc(&soc) != ESP_OK){
        s_max17043_invalid_count++;

        if (s_max17043_invalid_count >= 5){
            s_max17043_not_accessible = true;
            return ESP_FAIL;
        }

        return ESP_OK;
    } else {
        s_max17043_not_accessible = false;
        s_max17043_invalid_count = 0;
    }

    s_data.battery_soc   = soc;
    s_data.battery_valid = true;

    return ESP_OK;
}

static void read_ds18b20(void){
    esp_err_t err = ds18b20_measure_and_read(DS18B20_PIN, DS18X20_ANY, &s_data.ds18b20_temp);

    if (err != ESP_OK){
        s_ds18b20_invalid_count++;

        if (s_ds18b20_invalid_count >= 5)
            ds18b20_not_accessible = true;
    } else{
        s_data.ds18b20_valid = true;
        ds18b20_not_accessible = false;
        s_ds18b20_invalid_count = 0;
    }
}

static void read_sensors_task(void *arg){
    TickType_t ticks_task = xTaskGetTickCount();
    TickType_t ticks_task_storage = xTaskGetTickCount();

    for (; ;) {
        s_data.bme280_valid = false;
        s_data.ds18b20_valid = false;
        s_data.battery_valid = false;

        if (!bme280_not_accessible)
            read_bme();
        else {
            if (init_sensors() == ESP_OK){
                bme280_not_accessible = false;
                s_bme280_invalid_count = 0;
            }
        }

        read_ds18b20();

        if (!s_max17043_not_accessible)
            read_max17043();
        else {
            if (max17043_sensor_init(s_i2c_bus) == ESP_OK){
                s_max17043_not_accessible = false;
                s_max17043_invalid_count = 0;
            }
        }

        time_t now = time(NULL);
        struct tm now_tm;
        localtime_r(&now, &now_tm);

        s_data.time_read = (time_struct_t){
            .tm_year = now_tm.tm_year + 1900,
            .tm_mon = now_tm.tm_mon + 1,
            .tm_mday = now_tm.tm_mday,
            .tm_hour = now_tm.tm_hour,
            .tm_min = now_tm.tm_min,
            .tm_sec = now_tm.tm_sec
        };

        if (ticks_task - ticks_task_storage >= pdMS_TO_TICKS(sensors_storage_period_ms)){
            send_queue_storage(&s_data);
            ticks_task_storage = ticks_task;
        }

        send_queue_ui(&s_data);

        xTaskDelayUntil(&ticks_task, pdMS_TO_TICKS(sensors_ui_period_ms));
    }
}

esp_err_t read_sensors_task_create(void){
    s_i2c_bus = get_i2c_handle();
    esp_err_t bme_i2c_ret = bme280_i2c_add_device();
    if (bme_i2c_ret != ESP_OK){
        bme280_not_accessible = true;
        ESP_LOGW(TAG, "Error durig bme initialization: device mot found");
    }

    bme_i2c_ret = init_sensors();
    if (bme_i2c_ret != ESP_OK){
        bme280_not_accessible = true;
        ESP_LOGW(TAG, "Error durig bme initialization: cant initialize it");
    } else
        bme280_not_accessible = false;

    esp_err_t max17043_ret = max17043_sensor_init(s_i2c_bus);
    if (max17043_ret != ESP_OK){
        s_max17043_not_accessible = true;
        ESP_LOGW(TAG, "Error during max17043 initialization: cant initialize it");
    } else
        s_max17043_not_accessible = false;

    BaseType_t err = xTaskCreate(read_sensors_task, "Read_Sensors", 4096, NULL, 2, NULL);
    ESP_RETURN_ON_FALSE(err == pdPASS, ESP_ERR_NO_MEM, TAG, "Failed to create read sensors task");

    return ESP_OK;
}
