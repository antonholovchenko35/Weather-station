#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_err.h"
#include "sensors.h"
#include "bme280.h"
#include "ds18x20.h"
#include "protocols.h"
#include "general.h"

static bme280_handle_t bme280 = NULL;
static i2c_bus_handle_t i2c_bme280 = NULL;

static sensors_data_t bme280_read();
static float ds18b20_read();
void read_sensors_task(void *arg){
    QueueHandle_t queue = *((QueueHandle_t *)arg);
    for (; ;){
        sensors_data_t bme280_data;

        bme280_data = bme280_read();
        bme280_data.temp = ds18b20_read();
        sensors_data_t *bme280_data_ptr = &bme280_data;
        xQueueSend(queue, (void *) &bme280_data_ptr, pdMS_TO_TICKS(300));
        vTaskDelay(pdMS_TO_TICKS(300000));
    }
}

static sensors_data_t bme280_read(){
    sensors_data_t bme280_data;
    if (bme280 == NULL || i2c_bme280 == NULL){
        i2c_bme280 = i2c_init(1, GPIO_NUM_6, GPIO_NUM_7);

        bme280 = bme280_create(i2c_bme280, BME280_I2C_ADDRESS_DEFAULT);

        if (bme280 == NULL)
            ESP_LOGW("In BME", "Init BME fail: Null after init");
        if (bme280_default_init(bme280) != ESP_OK)
            ESP_LOGW("In BME", "Init BME fail");
    }
    bme280_read_humidity(bme280, &bme280_data.hum);
    bme280_read_pressure(bme280, &bme280_data.pres);
    ESP_LOGW("In BME", "Read BME done");
    return bme280_data;
}

static float ds18b20_read(){
    float temp = 0;
    ds18b20_measure_and_read(GPIO_NUM_18, DS18X20_ANY, &temp);
    return temp;
}
