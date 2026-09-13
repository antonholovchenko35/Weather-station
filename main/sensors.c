#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/ringbuf.h"
#include "esp_log.h"
#include "esp_err.h"
#include "sensors.h"
#include "time_manager.h"
#include "bme280.h"
#include "ds18x20.h"
#include "protocols.h"
#include "general.h"

static bme280_handle_t bme280 = NULL;
static i2c_bus_handle_t i2c_bme280 = NULL;

static void bme280_read(sensors_data_t *read_data);
static void ds18b20_read(sensors_data_t *read_data);
void read_sensors_task(void *arg){
    QueueHandle_t queue = *((QueueHandle_t *)arg);
    for (; ;){
        sensors_data_t bme280_data;

        bme280_read(&bme280_data);
        ds18b20_read(&bme280_data);

        sensors_data_t *bme280_data_ptr = &bme280_data;
        xQueueSend(queue, (void *) &bme280_data_ptr, pdMS_TO_TICKS(300));
        vTaskDelay(pdMS_TO_TICKS(300000));
    }
}

static void send_err(ErrCodes_t code);
static void bme280_read(sensors_data_t *read_data){
    sensors_data_t bme280_data = {.hum = 0.0, .pres = 0.0, .bme280_valid = 1};
    if (bme280 == NULL || i2c_bme280 == NULL){
        i2c_bme280 = i2c_init(1, GPIO_NUM_6, GPIO_NUM_7);

        bme280 = bme280_create(i2c_bme280, BME280_I2C_ADDRESS_DEFAULT);

        if (bme280 == NULL){
            send_err(ERR_CREATE_BME280);
            read_data->bme280_valid = 0;
            return;
        }

        if (bme280_default_init(bme280) != ESP_OK){
            send_err(ERR_INIT_BME280);
            read_data->bme280_valid = 0;
            return;
        }
    }

    if(bme280_read_humidity(bme280, &(read_data->hum)) != ESP_OK){
        send_err(ERR_READ_HUM_BME280);
        read_data->bme280_valid = 0;
        return;
    }

    if(bme280_read_pressure(bme280, &(read_data->pres)) != ESP_OK){
        send_err(ERR_READ_PRES_BME280);
        bme280_data.bme280_valid = 0;
        return;
    }

    ESP_LOGW("In BME", "Read BME done");
}

static void send_err(ErrCodes_t code){
    char err_code[128];
    xSemaphoreTake(time_mutex, portMAX_DELAY);
    snprintf(err_code, strlen(time_buf) + 1, "%s", time_buf);
    xSemaphoreGive(time_mutex);
    snprintf(err_code + strlen(err_code), 128 - BUF, "\t\tERR %d BME280", code);
    xRingbufferSend(error_buf, err_code, 128, pdMS_TO_TICKS(50));
}

static void ds18b20_read(sensors_data_t *read_data){
    float temp = 0;
    if (ds18b20_measure_and_read(GPIO_NUM_10, DS18X20_ANY, &temp) != ESP_OK)
        read_data->ds18b20_valid = 0;
    else{
        read_data->ds18b20_valid = 1;
        read_data->temp = temp;
    }
}
