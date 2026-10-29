#include "periph_buses.h"
#include "driver/i2c_master.h"
#include "driver/spi_master.h"
#include "esp_log.h"
#include "esp_check.h"
#include "config.h"

static const char *TAG = "Periph buses";

static i2c_master_bus_handle_t s_i2c_bus;
static spi_host_device_t s_used_spi_slot;

esp_err_t bus_i2c_init(void){
    i2c_master_bus_config_t i2c_bus_cfg = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = false,
        .i2c_port = I2C_NUM_0,
        .sda_io_num = I2C_GPIO_SDA,
        .scl_io_num = I2C_GPIO_SCL
    };

    ESP_RETURN_ON_ERROR(i2c_new_master_bus(&i2c_bus_cfg, &s_i2c_bus), TAG, "Failed to create I2C master bus");
    ESP_RETURN_ON_FALSE(s_i2c_bus != NULL, ESP_FAIL, TAG, "I2C bus handle is NULL");

    return ESP_OK;
}

i2c_master_bus_handle_t get_i2c_handle(void){
    return s_i2c_bus;
}

esp_err_t bus_spi_init(void){
    spi_bus_config_t bus_cfg = {
        .mosi_io_num = SPI_GPIO_MOSI,
        .miso_io_num = SPI_GPIO_MISO,
        .sclk_io_num = SPI_GPIO_SCLK,
        .quadhd_io_num = -1,
        .quadwp_io_num = -1
    };

    s_used_spi_slot = SPI2_HOST;

    ESP_RETURN_ON_ERROR(spi_bus_initialize(SPI2_HOST, &bus_cfg, SPI_DMA_CH_AUTO), TAG, "Failed to initialize SPI bus");

    return ESP_OK;
}

spi_host_device_t get_spi_host(void){
    return s_used_spi_slot;
}
