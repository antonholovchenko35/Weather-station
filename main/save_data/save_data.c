#include <stdio.h>
#include <errno.h>

#include "config.h"
#include "save_data.h"
#include "data_bus/data_bus.h"
#include "periph_buses/periph_buses.h"
#include "clock/datetime.h"
#include "settings/settings.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_check.h"

#define MOUNT_POINT     "/sdcard"
#define MESSAGE_SIZE    52

static const char *TAG = "SD";

/*
TODO: make queue reading correct. It after initing in the read task not flushing into sd
*/

static bool s_sd_initied;
static uint16_t s_sd_invalid_count = 0;

static sdmmc_card_t *s_card;

static bool s_sd_req_eject = false;

static esp_err_t init_sd(void){
    esp_vfs_fat_mount_config_t mount_cfg = {
        .format_if_mount_failed = false,
        .max_files = 2
    };

    sdmmc_host_t host = SDSPI_HOST_DEFAULT();
    host.slot = get_spi_host();

    sdspi_device_config_t slot_cfg = SDSPI_DEVICE_CONFIG_DEFAULT();
    slot_cfg.gpio_cs = SD_GPIO_CS;
    slot_cfg.host_id = host.slot;

    ESP_RETURN_ON_ERROR(esp_vfs_fat_sdspi_mount(MOUNT_POINT, &host, &slot_cfg, &mount_cfg, &s_card),
                        TAG, "Failed to mount SD card");
    
    s_sd_initied = true;
    return ESP_OK;
}

static esp_err_t save_data_sd(data_sensors_t *data){
    if (!s_sd_initied)
        return ESP_ERR_NOT_FOUND;

    FILE *f = fopen(MOUNT_POINT"/weather.csv", "a");
    if (f == NULL){
        s_sd_invalid_count++;
        
        int err = errno;
        ESP_LOGW(TAG, "fopen failed: %s", strerror(err));

        return ESP_FAIL;
    }

    fseek(f, 0, SEEK_END);
    long position = ftell(f);
    if (position == 0)
        fprintf(f, "TIME,TEMP_OUT,TEMP_OUT_OK,TEMP_OUT_SRC,HUM,HUM_OK,PRES,PRES_OK\n");

    if (data->bme280_valid || data->ds18b20_valid){
        float temp  = data->ds18b20_valid ? data->ds18b20_temp : 0.0f;
        float hum   = data->bme280_valid ? data->bme280_hum : 0.0f;
        float press = data->bme280_valid ? data->bme280_press : 0.0f;

        if (temp > 99.999f)
            temp = 99.999f;
        else if (temp < -99.999f)
            temp = -99.999f;

        if (hum > 100.0f)
            hum = 100.0f;
        else if (hum < 0.0f)
            hum = 0.0f;

        if (press > 9999.999f)
            press = 9999.999f;
        else if (press < 0.0f)
            press = 0.0f;

        fprintf(f, "%04d-%02d-%02dT%02d:%02d:%02d,%+07.3f,%d,%d,%06.2f,%d,%08.3f,%d\n",
            data->time_read.tm_year, data->time_read.tm_mon, data->time_read.tm_mday,
            data->time_read.tm_hour, data->time_read.tm_min, data->time_read.tm_sec,
            temp, data->ds18b20_valid, 0, hum, data->bme280_valid, press, data->bme280_valid);
    }

    fclose(f);
    return ESP_OK;
}

esp_err_t sd_demount(void){
    esp_err_t ret = ESP_OK;

    ESP_GOTO_ON_ERROR(esp_vfs_fat_sdcard_unmount(MOUNT_POINT, s_card), err, TAG, "Failed to unmount SD card");

    s_card = NULL;
    s_sd_initied = false;

    return ret;

    err:
        s_card = NULL;
        s_sd_initied = false;

        return ret;
}

static void save_data_task(void *arg){
    data_sensors_t data;
    TickType_t ticks;
    BaseType_t queue_answ;
    esp_err_t save_ret;

    for (; ;){
        if (s_sd_req_eject){
            sd_demount();
            s_sd_req_eject = false;
            vTaskDelay(pdMS_TO_TICKS(10000));
        }

        if (s_card != NULL){
            if (sdmmc_get_status(s_card) == ESP_OK){
                s_sd_invalid_count = 0;

                queue_answ = peek_queue_storage(&data);
                if (queue_answ == pdTRUE){
                    save_ret = save_data_sd(&data);
                    if (save_ret == ESP_OK){
                        receive_queue_storage(&data);
                    } else{
                        ESP_LOGW(TAG, "Unable to save data: read/write error");
                        vTaskDelay(pdMS_TO_TICKS(1000));
                    }
                }
            } else {
                s_sd_invalid_count++;

                if (s_sd_invalid_count < 5){
                    vTaskDelay(pdMS_TO_TICKS(1000));
                    continue;
                } else {
                    sd_demount();
                    vTaskDelay(pdMS_TO_TICKS(1000));
                    continue;
                }
            }
        } else {
            if (init_sd() != ESP_OK){
                vTaskDelay(pdMS_TO_TICKS(1000));
                continue;
            }

            s_sd_invalid_count = 0;
        }
    }
}

esp_err_t save_data_task_create(void){
    esp_err_t ret;
    s_sd_initied = false;

    ret = init_sd();
    if (ret != ESP_OK){
        s_sd_initied = false;
        ESP_LOGW(TAG, "SD wasnt initialized: cant mount it");
    } else
        s_sd_initied = true;

    BaseType_t task_check = xTaskCreate(save_data_task, "Save_Task", 4096, NULL, 2, NULL);
    ESP_RETURN_ON_FALSE(task_check == pdPASS, ESP_ERR_NO_MEM, TAG, "Failed to create save task");

    return ESP_OK;
}

bool sd_get_status(void){
    return s_sd_initied;
}

void sd_req_eject(void){
    s_sd_req_eject = true;
}
