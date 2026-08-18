#ifndef PROTOCOLS_H
#define PROTOCOLS_H

#include "i2c_bus.h"
#include "driver/spi_master.h"

i2c_bus_handle_t i2c_init(i2c_port_t port, gpio_num_t gpio_sda, gpio_num_t gpio_scl);
esp_err_t spi_init(spi_host_device_t host, spi_dma_chan_t dma_chan, gpio_num_t mosi, gpio_num_t miso, gpio_num_t sclk);

#endif
