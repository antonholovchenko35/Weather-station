#include <stdio.h>
#include <string.h>

#include "save_data.h"
#include "driver/gpio.h"
#include "protocols.h"
#include "esp_vfs_fat.h"
#include "esp_err.h"
#include "general.h"
#include "time_manager.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "esp_log.h"

#include "settings.h"
#include "ui_bridge.h"

#define GPIO_CD_CS  GPIO_NUM_35

bool sd_mounted = false;

static volatile int sd_initied = 0;
static sdmmc_card_t *card;
static char time_buf_internal[BUF] = {'\0'};

void sd_write_task(void *arg){
    QueueHandle_t queue = *((QueueHandle_t *)arg);
    sensors_data_t *data_to_write;
    for (; ;){
        if (sd_init(GPIO_CD_CS) == ESP_OK){
            if (xQueueReceive(queue, &data_to_write, portMAX_DELAY) && card != NULL){
                ESP_LOGW("CD", "Writing was started");
                xSemaphoreTake(time_mutex, portMAX_DELAY);
                memcpy(time_buf_internal, time_buf, BUF);
                xSemaphoreGive(time_mutex);

                char text[128];
                if (data_to_write->bme280_valid){
                    snprintf(text, sizeof(text) + sizeof(time_buf_internal), "%s,%f,%f,%f",
                        time_buf_internal, data_to_write->temp, data_to_write->hum, data_to_write->pres);
                    sd_write("/sdcard/weather_data.csv", text, SENSOR_DATA);
                } else{
                    snprintf(text, sizeof(text) + sizeof(time_buf_internal), "%s\tERR: %d; ",
                        time_buf_internal, data_to_write->bme280_err_code);
                    
                    sd_write("/sdcard/sensor_err.log", text, ERROR_DATA);
                }
                ESP_LOGW("CD", "Writing done");
            }
        } else{
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
}

esp_err_t sd_init(gpio_num_t cs){
    if (sd_mounted == true && sd_initied == 1)
        return ESP_OK;

    esp_vfs_fat_mount_config_t mount_cfg = {
        .format_if_mount_failed = true,
        .max_files = 2
    };

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();

    spi_init(host.slot, SDSPI_DEFAULT_DMA, GPIO_NUM_0, GPIO_NUM_37, GPIO_NUM_36);

    sdspi_device_config_t slot_cfg = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_cfg.gpio_cs = cs;
    slot_cfg.host_id = host.slot;

    esp_err_t ret = esp_vfs_fat_sdspi_mount("/sdcard", &host, &slot_cfg, &mount_cfg, &card);

    if (ret == ESP_OK){
        sd_mounted = true;
        sd_initied = 1;
        confirm_init_success();
    } else {
        sd_mounted = false;
        sd_initied = 0;
    }

    return ret;
}

void sd_write(const char *path, const char *data, data_write_t data_type){
    FILE *f = fopen(path, "a");

    if (data_type == SENSOR_DATA){
        fseek(f, 0, SEEK_END);
        long position = ftell(f);
        if (position == 0)
            fprintf(f, "TIME,TEMP,HUM,PRES\n");
        fprintf(f, "%s\n", data);
    } else
        fprintf(f, "%s; \n", data);
    
    fclose(f);
}

esp_err_t sd_deinit(void){
    esp_err_t ret = esp_vfs_fat_sdcard_unmount("/sdcard", card);
    card = NULL;
    sd_mounted = false;
    sd_initied = 0;
    return ret;
}
