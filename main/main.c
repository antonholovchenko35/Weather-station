#include <stdint.h>

#include "general.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "save_data.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "protocols.h"
#include "sensors.h"
#include "time_manager.h"

#define BUTTON_GPIO     GPIO_NUM_0

static QueueHandle_t sensor_queue;
SemaphoreHandle_t time_mutex = NULL;
RingbufHandle_t error_buf = NULL;

static QueueHandle_t button_queue = NULL;

volatile  int stop_writing = 0;

static void IRAM_ATTR gpio_interrupt_handler(void *arg){
    uint32_t gpio_num = (uint32_t)arg;

    xQueueSendFromISR(button_queue, (void *)&gpio_num, NULL);
}

static void button_task(void *arg){
    uint32_t gpio_num;

    while (1){
        if (xQueueReceive(button_queue, &gpio_num, portMAX_DELAY)){
            stop_writing = 1;
        }
    }
}

void app_main(void)
{
    sensor_queue = xQueueCreate(5, sizeof(sensors_data_t *));
    button_queue = xQueueCreate(10, sizeof(uint32_t));

    error_buf = xRingbufferCreate(4096, RINGBUF_TYPE_NOSPLIT);

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_NEGEDGE
    };

    gpio_config(&io_conf);

    xTaskCreate(button_task, "button_task", 4096, NULL, 10, NULL);
    gpio_install_isr_service(0);

    gpio_isr_handler_add(BUTTON_GPIO, gpio_interrupt_handler, (void *)BUTTON_GPIO);

    time_mutex = xSemaphoreCreateMutex();
    xTaskCreate(cd_write_err_task, "write sensor errors", 4096, NULL, 2, NULL);
    ESP_LOGW("CrTaskTime", "Creating task for time");
    xTaskCreate(get_time_task, "update time", 4096, NULL, 2, NULL);
    ESP_LOGW("CrTaskTime", "Done");
    ESP_LOGW("CrTaskSensor", "Creating task for sensor");
    xTaskCreate(read_sensors_task, "sensors", 4096, &sensor_queue, 2, NULL);
    ESP_LOGW("CrTaskSensor", "Done");
    ESP_LOGW("CrTaskCD", "Creating task for cd");
    xTaskCreate(cd_write_task, "cd write", 4096, &sensor_queue, 1, NULL);
    ESP_LOGW("CrTaskCD", "Done");
}
