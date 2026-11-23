/**
 * @file config.h
 * @brief Defines pinout for the board
 */

#pragma once

#include "driver/gpio.h"

#ifdef __cplusplus
extern "C"{
#endif

#define I2C_GPIO_SDA        GPIO_NUM_8
#define I2C_GPIO_SCL        GPIO_NUM_9
#define I2C_CLK_SPEED_HZ    100000UL

#define I2C_ADDR_TCA9555    0x20
#define TCA_GPIO(n)         ((gpio_num_t)(GPIO_NUM_MAX + (n)))
#define TOUCH_PIN_RST       TCA_GPIO(0)     /* TCA9555 P00 */
#define LCD_DISP            TCA_GPIO(1)     /* TCA9555 P01 */

#define TOUCH_PIN_INT       GPIO_NUM_14

#define SPI_GPIO_MOSI       GPIO_NUM_11
#define SPI_GPIO_MISO       GPIO_NUM_13
#define SPI_GPIO_SCLK       GPIO_NUM_12

#define SD_GPIO_CS          GPIO_NUM_10

#define DS18B20_PIN         GPIO_NUM_15

#define LCD_PIN_DE          GPIO_NUM_4
#define LCD_PIN_VSYNC       GPIO_NUM_5
#define LCD_PIN_HSYNC       GPIO_NUM_6
#define LCD_PIN_PCLK        GPIO_NUM_7
#define LCD_PIN_R7          GPIO_NUM_42
#define LCD_PIN_R6          GPIO_NUM_41
#define LCD_PIN_R5          GPIO_NUM_40
#define LCD_PIN_R4          GPIO_NUM_2
#define LCD_PIN_R3          GPIO_NUM_1
#define LCD_PIN_G7          GPIO_NUM_18
#define LCD_PIN_G6          GPIO_NUM_21
#define LCD_PIN_G5          GPIO_NUM_47
#define LCD_PIN_G4          GPIO_NUM_48
#define LCD_PIN_G3          GPIO_NUM_38
#define LCD_PIN_G2          GPIO_NUM_39
#define LCD_PIN_B7          GPIO_NUM_45
#define LCD_PIN_B6          GPIO_NUM_46
#define LCD_PIN_B5          GPIO_NUM_0
#define LCD_PIN_B4          GPIO_NUM_16
#define LCD_PIN_B3          GPIO_NUM_17

#define LCD_HRES            800
#define LCD_VRES            480
#define LCD_PCLK            16000000UL
#define LCD_PIN_BL_PWM      GPIO_NUM_3

#ifdef __cplusplus
}
#endif
