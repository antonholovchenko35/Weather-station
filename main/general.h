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

typedef struct {
    float temp;
    float hum;
    float pres;
} sensors_data_t;

extern volatile int stop_writing;
extern SemaphoreHandle_t time_mutex;
extern RingbufHandle_t error_buf;

#endif