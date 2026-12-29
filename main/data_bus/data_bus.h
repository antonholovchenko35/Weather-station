/**
 * @file data_bus.h
 * @brief Data transfer from sensors to UI and storage
 */

#pragma once

#include <stdbool.h>
#include "clock/datetime.h"
#include "freertos/FreeRTOS.h"
#include "esp_err.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/// @brief Data read from sensors
typedef struct {
    float bme280_temp;          ///< Temperature from bme280 (room)
    float bme280_hum;           ///< Humidity from bme280 (room)
    float bme280_press;         ///< Pressure from bme280 (room)
    bool  bme280_valid;         ///< Validity of data from bme280

    float ds18b20_temp;         ///< Temperature from DS18B20 (out)
    bool  ds18b20_valid;        ///< Validity of data from DS18B20

    uint8_t battery_soc;          ///< Battery state of charge, %
    bool battery_valid;

    time_struct_t time_read;    ///< the time of sensors reading
} data_sensors_t;

/**
 * @brief initialization of queue for storage and UI
 * 
 * @return ESP_OK           success
 * @return ESP_ERR_NO_MEM   not enough memory for queues
 */
esp_err_t init_queue(void);

/**
 * @brief sending data with queue for storage
 * 
 * @warning don't call this function before init_queue()
 * 
 * @param[in] *data     Data from sensors to send in storage
 */
void send_queue_storage(data_sensors_t *data_ptr);

/**
 * @brief receiving data with queues for storage
 * 
 * @warning don't call this function before init_queue()
 * 
 * @return BaseType_t
 */
BaseType_t receive_queue_storage(data_sensors_t *data_ptr);
BaseType_t peek_queue_storage(data_sensors_t *data_ptr);

/**
 * @brief sending data with queue for UI
 * 
 * @warning don't call this function before init_queue()
 * 
 * @param[in] *data     Data from sensors to send to UI
 */
void send_queue_ui(data_sensors_t *data);

/**
 * @brief receiving data with queue for UI
 * 
 * @warning don't call this function before init_queue()
 * 
 * @return data_sensors_t data
 */
BaseType_t receive_queue_ui(data_sensors_t *data_ptr);


#ifdef __cplusplus
}
#endif