#include "periph_buses/periph_buses.h"
#include "esp_check.h"
#include "config.h"
#include "io_expander.h"
#include "esp_io_expander_tca95xx_16bit.h"
#include "esp_io_expander_gpio_wrapper.h"

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

static const char *TAG = "TCA9555";

static esp_io_expander_handle_t s_tca9555_handle = NULL;
static SemaphoreHandle_t s_tca9555_mutex;

esp_err_t tca9555_init(){
    esp_err_t ret = ESP_OK;
    i2c_master_bus_handle_t i2c_bus = get_i2c_handle();

    ESP_GOTO_ON_ERROR(esp_io_expander_new_i2c_tca95xx_16bit(i2c_bus, I2C_ADDR_TCA9555, &s_tca9555_handle), err, TAG, "Failed to create TCA9555 handle");
    ESP_GOTO_ON_ERROR(esp_io_expander_gpio_wrapper_append_handler(s_tca9555_handle, GPIO_NUM_MAX), err, TAG, "Failed to register GPIO wrapper");

    s_tca9555_mutex = xSemaphoreCreateMutex();
    ESP_GOTO_ON_FALSE(s_tca9555_mutex != NULL, ESP_ERR_NO_MEM, err, TAG, "Failed to create TCA mutex");
    
    return ret;

    err:
        if (s_tca9555_mutex != NULL){
            vSemaphoreDelete(s_tca9555_mutex);
            s_tca9555_mutex = NULL;
        }

        esp_io_expander_gpio_wrapper_remove_handler(s_tca9555_handle);
        esp_io_expander_del(s_tca9555_handle);
        s_tca9555_handle = NULL;
        return ret;
}

bool tca9555_lock(uint32_t timeout_ms){
    if (s_tca9555_handle == NULL)
        return false;
    
    return xSemaphoreTake(s_tca9555_handle, pdMS_TO_TICKS(timeout_ms));
}

bool tca9555_unlock(void){
    if (s_tca9555_handle != NULL)
        xSemaphoreGive(s_tca9555_handle);
}
