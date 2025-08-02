#ifndef __BSP_HEATING_H__
#define __BSP_HEATING_H__

#include "stm32f4xx_hal.h"
#include "stdio.h"

#define HEATING_PIN GPIO_PIN_8
#define HEATING_PORT GPIOA

void Heating_Init(void);
void Heating_On(void);
void Heating_Off(void);


#endif
