#ifndef __BSP_HEATING_H__
#define __BSP_HEATING_H__

#include "stm32f4xx_hal.h"
#include "math.h"
#include "stdio.h"
#include "adc.h"
#include "tim.h"

#define HEATING_PIN GPIO_PIN_8
#define HEATING_PORT GPIOA

void Heating_Init(void);
float Heating_GetTmp(void);
void Heating_SetOutputValue(int32_t value);
uint8_t Heating_GetOutputPercentage();//获取输出百分比
void Heating_PID();
void Heating_Start();
void Heating_Stop();
void Heating_SetTargetValue(int32_t value);

#endif
