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

#define GPIO_CD_CS  GPIO_NUM_35

static volatile int cd_initied = 0;
static sdmmc_card_t *card;
static char time_buf_internal[BUF] = {'\0'};
static int abcd = 0;

void cd_write_task(void *arg){
    QueueHandle_t queue = *((QueueHandle_t *)arg);
    sensors_data_t *data_to_write;
    for (; ;){
        if (xQueueReceive(queue, &data_to_write, pdMS_TO_TICKS(300))){
            ESP_LOGW("CD", "Writing was started");
            xSemaphoreTake(time_mutex, pdMS_TO_TICKS(300));
            memcpy(time_buf_internal, time_buf, BUF);
            xSemaphoreGive(time_mutex);
            cd_write("/sdcard/weather_data.csv", *data_to_write);
            ESP_LOGW("CD", "Writing done");
            abcd++;
        }
    }
}

void cd_write_err_task(void *arg){
    for (; ;){
        size_t item_size;
        char *item = (char *)xRingbufferReceive(error_buf, &item_size, pdMS_TO_TICKS(50));
        if (item != NULL){
            if (!cd_initied){
                cd_init(GPIO_CD_CS);
                cd_initied = 1;
            }

            FILE *f = fopen("/sdcard/sensor_err.log", "a");
            fprintf(f, "%s; \n", item);
            fclose(f);
            vRingbufferReturnItem(error_buf, (void *)item);
        } else
            vTaskDelay(pdMS_TO_TICKS(60000));
    }
}

esp_err_t cd_init(gpio_num_t cs){
    esp_vfs_fat_mount_config_t mount_cfg = {
        .format_if_mount_failed = true,
        .max_files = 2
    };

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();

    spi_init(host.slot, SDSPI_DEFAULT_DMA, GPIO_NUM_0, GPIO_NUM_37, GPIO_NUM_36);

    sdspi_device_config_t slot_cfg = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_cfg.gpio_cs = cs;
    slot_cfg.host_id = host.slot;

    return esp_vfs_fat_sdspi_mount("/sdcard", &host, &slot_cfg, &mount_cfg, &card);
}

void cd_write(const char *path, sensors_data_t data){
    if (!cd_initied){
        cd_init(GPIO_CD_CS);
        cd_initied = 1;
    }
    int is_zero = 0;
    for (size_t i = 0; i < NUM_PARAM; ++i){
        if (data.temp == 0 && data.hum == 0 && data.pres == 0)
            is_zero = 1;
        else
            is_zero = 0;
    }
    if (is_zero){
        ESP_LOGW("CD", "Zero was returned");
        return;
    }
    FILE *f = fopen(path, "a");
    fseek(f, 0, SEEK_END);
    long position = ftell(f);
    if (position == 0)
        fprintf(f, "TIME,TEMP,HUM,PRES\n");
    fprintf(f, "%s,%f,%f,%f\n", time_buf_internal, data.temp, data.hum, data.pres);
    fclose(f);
}

esp_err_t cd_deinit(void){
    return esp_vfs_fat_sdcard_unmount("/sdcard", card);
}
