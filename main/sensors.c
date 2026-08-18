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
    ESP_LOGW("In Sensor", "Entering the loop");
    ESP_LOGW("In Sensor", "Queue init");
    QueueHandle_t queue = *((QueueHandle_t *)arg);
    ESP_LOGW("In Sensor", "Queue init done");
    for (; ;){
        ESP_LOGW("In Sensor", "BME init");
        sensors_data_t bme280_data;
        ESP_LOGW("In Sensor", "BME init done");
        ESP_LOGW("In Sensor", "Read BME");
        bme280_data = bme280_read();
        ESP_LOGW("In Sensor", "Read BME done");
        ESP_LOGW("In Sensor", "Read DS18B20");
        bme280_data.temp = ds18b20_read();
        ESP_LOGW("In Sensor", "Read DS18B20 done");
        ESP_LOGW("In Sensor", "Sending queue");
        sensors_data_t *bme280_data_ptr = &bme280_data;
        xQueueSend(queue, (void *) &bme280_data_ptr, pdMS_TO_TICKS(300));
        ESP_LOGW("In Sensor", "Sending queue done");
        vTaskDelay(pdMS_TO_TICKS(300000));
    }
}

static sensors_data_t bme280_read(){
    sensors_data_t bme280_data;
    if (bme280 == NULL || i2c_bme280 == NULL){
        i2c_bme280 = i2c_init(1, GPIO_NUM_6, GPIO_NUM_7);
        ESP_LOGW("In BME", "Creating config");
        bme280 = bme280_create(i2c_bme280, BME280_I2C_ADDRESS_DEFAULT);
        ESP_LOGW("In BME", "Creating config done");
        ESP_LOGW("In BME", "Init BME");
        if (bme280 == NULL)
            ESP_LOGW("In BME", "Init BME fail: Null after init");
        if (bme280_default_init(bme280) != ESP_OK)
            ESP_LOGW("In BME", "Init BME fail");
        ESP_LOGW("In BME", "Init BME done");
    }
    ESP_LOGW("In BME", "Read BME");
    // ret = bme280_read_temperature(bme280, &data[TEMP]);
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
