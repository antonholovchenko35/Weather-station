#include "max17043_sensor.h"
#include "max17043.h"
#include "periph_buses/periph_buses.h"
#include "config.h"

#include "esp_check.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "MAX17043";

static max17043_handle_t s_gauge = NULL;

esp_err_t max17043_sensor_init(i2c_master_bus_handle_t i2c_bus){
    esp_err_t ret = ESP_OK;
    i2c_master_bus_handle_t bus = get_i2c_handle();

    ESP_RETURN_ON_ERROR(i2c_master_probe(bus, MAX17043_I2C_ADDR, 200), TAG, "Failed to probe MAX17043: device not found"); 
    
    if (s_gauge != NULL)
        max17043_delete(s_gauge);
    
    s_gauge = max17043_create(bus, MAX17043_I2C_ADDR);
    ESP_GOTO_ON_FALSE(s_gauge != NULL, ESP_FAIL, err, TAG, "Failed to create MAX17043 handle");
    
    vTaskDelay(pdMS_TO_TICKS(500));  // wait for the first SOC update

    return ret;

    err:
        if (s_gauge != NULL){
            max17043_delete(s_gauge);
            s_gauge = NULL;
        }

        return ret;
}

esp_err_t max17043_sensor_get_soc(uint8_t *soc_percent){
    uint8_t soc_percent_temp;
    ESP_RETURN_ON_ERROR(max17043_read_soc(s_gauge, &soc_percent_temp), TAG, "Failed to read MAX17043");

    *soc_percent = soc_percent_temp;

    return ESP_OK;
}
