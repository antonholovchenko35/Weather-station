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
    
    ESP_GOTO_ON_ERROR(gpio_set_direction(LCD_DISP, GPIO_MODE_OUTPUT), err, TAG, "Failed to configure disp pin");
    ESP_GOTO_ON_ERROR(gpio_set_level(LCD_DISP, 0), err, TAG, "Failed to turn off backlight");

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

esp_err_t tca9555_set_backlight(bool on){
    ESP_RETURN_ON_FALSE(s_tca9555_handle != NULL, ESP_ERR_INVALID_STATE, TAG, "IO expander not initialized");
    ESP_RETURN_ON_FALSE(xSemaphoreTake(s_tca9555_mutex, pdMS_TO_TICKS(100)), ESP_ERR_TIMEOUT, TAG, "Cannot take TCA9555 mutex");

    esp_err_t ret = gpio_set_level(LCD_DISP, on);

    xSemaphoreGive(s_tca9555_mutex);

    return ret;
}

bool tca9555_lock(uint32_t timeout_ms){
    if (s_tca9555_handle == NULL)
        return false;
    
    return xSemaphoreTake(s_tca9555_mutex, pdMS_TO_TICKS(timeout_ms));
}

bool tca9555_unlock(void){
    if (s_tca9555_handle != NULL)
        return xSemaphoreGive(s_tca9555_mutex);

    return false;
}
