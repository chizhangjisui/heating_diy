#ifndef __KEY_H__
#define __KEY_H__

#include "stm32f4xx_hal.h"
#include "tim.h"

#define KEY1_GPIO_PORT GPIOB
#define KEY1_GPIO_PIN GPIO_PIN_13
#define KEY2_GPIO_PORT GPIOB
#define KEY2_GPIO_PIN GPIO_PIN_14
#define ECODEBTN_GPIO_PORT GPIOB
#define ECODEBTN_GPIO_PIN GPIO_PIN_15
#define ECODECW_GPIO_PORT GPIOC
#define ECODECW_GPIO_PIN GPIO_PIN_6
#define ECODECCW_GPIO_PORT GPIOC
#define ECODECCW_GPIO_PIN GPIO_PIN_7

void Key_Init(void);
uint8_t Key_Scan(void);
int16_t Ecoder_get(void);

#endif
