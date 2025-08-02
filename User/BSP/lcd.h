#ifndef __LCD_H__
#define __LCD_H__

#include "spi.h"

#define LCD_RESET_PIN GPIO_PIN_3
#define LCD_RESET_PORT GPIOA

#define LCD_RS_PIN GPIO_PIN_4
#define LCD_RS_PORT GPIOA

#define LCD_CS_PIN GPIO_PIN_6
#define LCD_CS_PORT GPIOA

#define LCD_BL_PIN GPIO_PIN_11
#define LCD_BL_PORT GPIOA

#define LCD_BL_OFF  GPIO_PIN_RESET
#define LCD_BL_ON   GPIO_PIN_SET

void Initial_ST7735(void);
void ST7735_Test();
void ST7735_set_area_fill(uint8_t x_start,uint8_t y_start,uint8_t x_end,uint8_t y_end,uint16_t* color);

#endif
