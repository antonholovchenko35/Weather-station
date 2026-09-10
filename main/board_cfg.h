#pragma once

// defines for rgb panel
#define LCD_HRES        800
#define LCD_VRES        480
#define LCD_PCLK        16*1000*1000
#define LCD_PIN_DE      GPIO_NUM_4
#define LCD_PIN_VSYNC   GPIO_NUM_10
#define LCD_PIN_HSYNC   GPIO_NUM_6
#define LCD_PIN_PCLK    GPIO_NUM_7

#define LCD_PIN_R7      GPIO_NUM_1
#define LCD_PIN_R6      GPIO_NUM_2
#define LCD_PIN_R5      GPIO_NUM_40
#define LCD_PIN_R4      GPIO_NUM_41
#define LCD_PIN_R3      GPIO_NUM_42

#define LCD_PIN_G7      GPIO_NUM_39
#define LCD_PIN_G6      GPIO_NUM_38
#define LCD_PIN_G5      GPIO_NUM_48
#define LCD_PIN_G4      GPIO_NUM_47
#define LCD_PIN_G3      GPIO_NUM_21
#define LCD_PIN_G2      GPIO_NUM_18

#define LCD_PIN_B7      GPIO_NUM_17
#define LCD_PIN_B6      GPIO_NUM_16
#define LCD_PIN_B5      GPIO_NUM_15
#define LCD_PIN_B4      GPIO_NUM_14
#define LCD_PIN_B3      GPIO_NUM_13

// defines for touch
#define TOUCH_PIN_SDA   GPIO_NUM_8
#define TOUCH_PIN_SCL   GPIO_NUM_9
#define TOUCH_PIN_RST   GPIO_NUM_12
#define TOUCH_PIN_INT   GPIO_NUM_11