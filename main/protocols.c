#include "protocols.h"
#include "i2c_bus.h"
#include "driver/spi_master.h"
#include "esp_log.h"

static i2c_bus_handle_t i2c = NULL;
i2c_bus_handle_t i2c_init(i2c_port_t port, gpio_num_t gpio_sda, gpio_num_t gpio_scl){
    ESP_LOGW("In I2C", "Entered I2C");
    if (i2c == NULL){
        i2c_config_t i2c_cfg = {
            .mode = I2C_MODE_MASTER,
            .sda_io_num = GPIO_NUM_6,
            .scl_io_num = GPIO_NUM_7,
            .sda_pullup_en = GPIO_PULLUP_DISABLE,
            .scl_pullup_en = GPIO_PULLUP_DISABLE,
            .master.clk_speed = 400000
        };
        
        ESP_LOGW("In I2C", "Creation I2C");
        i2c = i2c_bus_create(port, &i2c_cfg);
        if (i2c == NULL)
            ESP_LOGW("In I2C", "I2C null after creation");
        ESP_LOGW("In I2C", "Creation I2C done");
    }

    return i2c;
}

esp_err_t spi_init(spi_host_device_t host, spi_dma_chan_t dma_chan, gpio_num_t mosi, gpio_num_t miso, gpio_num_t sclk){
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = mosi,
        .miso_io_num = miso,
        .sclk_io_num = sclk,
        .quadhd_io_num = -1,
        .quadwp_io_num = -1
    };

    return spi_bus_initialize(host, &bus_cfg, dma_chan);
}