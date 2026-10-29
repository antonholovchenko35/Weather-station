/**
 * @file periph_buses.h
 * @brief initializing hardware peripheral and giving handlers to busses
 */

#pragma once

#include "esp_err.h"
#include "driver/i2c_master.h"
#include "driver/spi_master.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * @brief I2C bus initialization
 * 
 * @return ESP_OK       success
 * @return ESP_FAIL     initialization failed
 */
esp_err_t bus_i2c_init(void);

/**
 * @brief gets i2c bus handle if it needed
 * 
 * @warning don't use before calling bus_i2c_init(void)
 * 
 * @return i2c_master_bus_handle_t
 */
i2c_master_bus_handle_t get_i2c_handle(void);

/**
 * @brief SPI bus initialization
 * 
 * @return ESP_OK       Success
 */
esp_err_t bus_spi_init(void);

/**
 * @brief gets used SPI host ID
 * 
 * @warning don't use before calling bus_spi_init(void)
 * 
 * @return spi_host_device_t
 */
spi_host_device_t get_spi_host(void);

#ifdef __cplusplus
}
#endif