#include <stdio.h>
#include "ds1302.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "time_manager.h"
#include "esp_log.h"
#include "general.h"

char time_buf[BUF] = "2026-08-26T00:00:00";

static bool rtc_running_on_startup = false;
static ds1302_t dev = {
    .ce_pin = GPIO_NUM_3,
    .io_pin = GPIO_NUM_46,
    .sclk_pin = GPIO_NUM_45
};
static struct tm rtc_time = {
    .tm_year = 126,
    .tm_mon = 7,
    .tm_mday = 26,
    .tm_hour = 21,
    .tm_min = 40,
    .tm_sec = 0
};

static void get_time(void);
void get_time_task(void *arg){
    for (; ;){
        xSemaphoreTake(time_mutex, pdMS_TO_TICKS(100));
        get_time();
        snprintf(time_buf, BUF, 
        "%d-%02d-%02dT%02d:%02d:%02d",
        rtc_time.tm_year + 1900, rtc_time.tm_mon + 1, rtc_time.tm_mday, rtc_time.tm_hour, rtc_time.tm_min, rtc_time.tm_sec);
        xSemaphoreGive(time_mutex);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void get_time(void){
    if (!rtc_running_on_startup){
        if (ds1302_init(&dev) != ESP_OK){
            ESP_LOGW("DS1302", "Initialization failed");
            return;
        }

        bool running;
        if (ds1302_is_running(&dev, &running) != ESP_OK){
            ESP_LOGW("DS1302", "Can't access to clock running status");
            return; 
        }

        if (!running){
            ds1302_set_write_protect(&dev, false);
            if (ds1302_set_time(&dev, &rtc_time) != ESP_OK){
                ESP_LOGW("DS1302", "Failed to set time");
                return;
            }

            if (ds1302_start(&dev, true) != ESP_OK){
                ESP_LOGW("DS1302", "Failed to start clock");
                return;
            }
            ds1302_set_write_protect(&dev, true);
        }

        rtc_running_on_startup = true;
    }

    if (ds1302_get_time(&dev, &rtc_time) != ESP_OK){
        ESP_LOGW("DS1302", "Failed to get time");
        return;
    }
}
