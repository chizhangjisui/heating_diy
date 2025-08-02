#include "key.h"

void Key_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = KEY1_GPIO_PIN|KEY2_GPIO_PIN|ECODEBTN_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(ECODEBTN_GPIO_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = ECODECW_GPIO_PIN|ECODECCW_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(ECODECW_GPIO_PORT, &GPIO_InitStruct);
}

uint8_t Key_Scan(void){
    uint8_t key = 0;
    if(HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 0){
        key = 1;
    }
    if(HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == 0){
        key = 2;
    }
    if(HAL_GPIO_ReadPin(ECODEBTN_GPIO_PORT, ECODEBTN_GPIO_PIN) == 0){
        key = 3;
    }
    if(HAL_GPIO_ReadPin(ECODECW_GPIO_PORT, ECODECW_GPIO_PIN) == 0){
        key = 4;
    }
    if(HAL_GPIO_ReadPin(ECODECCW_GPIO_PORT, ECODECCW_GPIO_PIN) == 0){
        key = 5;
    }
    return key;
}



