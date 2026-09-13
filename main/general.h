#ifndef GENERAL_H
#define GENERAL_H

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/ringbuf.h"

#define BUF    64

typedef enum {
    TEMP,
    HUM,
    PRES,
    NUM_PARAM
} bme280_data;

typedef enum {
    ERR_CREATE_BME280,
    ERR_INIT_BME280,
    ERR_READ_HUM_BME280,
    ERR_READ_PRES_BME280
} ErrCodes_t;

typedef struct {
    float temp;
    bool ds18b20_valid;
    float hum;
    bool bme280_valid;
    ErrCodes_t bme280_err_code;
    float pres;
} sensors_data_t;

extern volatile int stop_writing;
extern SemaphoreHandle_t time_mutex;
extern RingbufHandle_t error_buf;

#endif