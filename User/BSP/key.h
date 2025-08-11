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

#define KEY_STATE_PRESSED 2    //按钮按下
#define KEY_STATE_RELEASED 1    //按钮释放
#define KEY_STATE_IDLE 0        //按钮空闲

#define KEY1 1
#define KEY2 2
#define KEY3 3
#define ENCODER_CW 4
#define ENCODER_CCW 5

void Key_Init(void);
void Key_Scan(void);
uint8_t  Key_GetReleaseKey(void);

#endif
