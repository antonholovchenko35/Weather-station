#include <stdint.h>
#include <string.h>

#include "bme280_port.h"

#include "driver/i2c_master.h"
#include "esp_rom_sys.h"
#include "esp_err.h"

BME280_INTF_RET_TYPE bme280_i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t length, void *intf_ptr){
    i2c_master_dev_handle_t i2c = intf_ptr;
    return i2c_master_transmit_receive(i2c, &reg_addr, 1, reg_data, length, 100) == ESP_OK ? 0 : -1;
}

BME280_INTF_RET_TYPE bme280_i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t length, void *intf_ptr){
    i2c_master_dev_handle_t i2c = intf_ptr;

    uint8_t buf[32];
    if (length + 1 > sizeof(buf))
        return -1;

    buf[0] = reg_addr;
    memcpy(&buf[1], reg_data, length);
    return i2c_master_transmit(i2c, buf, length + 1, 100) == ESP_OK ? 0 : -1;
}

void bme_delay_us(uint32_t us, void *intf_ptr){
    esp_rom_delay_us(us);
}
