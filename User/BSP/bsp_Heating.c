#include "bsp_Heating.h"

void Heating_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitStruct.Pin = HEATING_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(HEATING_PORT, &GPIO_InitStruct);
}

void Heating_On(void){
    HAL_GPIO_WritePin(HEATING_PORT, HEATING_PIN, GPIO_PIN_SET);
}

void Heating_Off(void){
    HAL_GPIO_WritePin(HEATING_PORT, HEATING_PIN, GPIO_PIN_RESET);
}
