#include "key.h"

int16_t encodeCount = 0;

typedef struct KeyState {
    uint8_t Key1;   //按钮1
    uint8_t Key2;   //按钮2
    uint8_t Key3;   //编码器按钮
    uint8_t CW;   //编码器 CW
    uint8_t CCW;   //编码器 CCW
}KeyState;

KeyState keyState;

void Key_Init(void){
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitStruct.Pin = KEY1_GPIO_PIN|KEY2_GPIO_PIN|ECODEBTN_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(KEY1_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(KEY2_GPIO_PORT, &GPIO_InitStruct);
    HAL_GPIO_Init(ECODEBTN_GPIO_PORT, &GPIO_InitStruct);
    GPIO_InitStruct.Pin = ECODECCW_GPIO_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;

    HAL_GPIO_Init(ECODECCW_GPIO_PORT, &GPIO_InitStruct);
}

// 按键状态清除函数
void Key_Clear(void){
    keyState.Key1 = KEY_STATE_IDLE;
    keyState.Key2 = KEY_STATE_IDLE;
    keyState.Key3 = KEY_STATE_IDLE;
    keyState.CW = KEY_STATE_IDLE;
    keyState.CCW = KEY_STATE_IDLE;
    encodeCount = 0;
}

uint8_t Key_GetReleaseKey(void){
    uint8_t key = 0;
    if(keyState.Key1 == KEY_STATE_RELEASED){
        key = KEY1;
        keyState.Key1 = KEY_STATE_IDLE;
    }else if(keyState.Key2 == KEY_STATE_RELEASED){
        key = KEY2;
        keyState.Key2 = KEY_STATE_IDLE;
    }else if(keyState.Key3 == KEY_STATE_RELEASED){
        key = KEY3;
        keyState.Key3 = KEY_STATE_IDLE;
    }else if(keyState.CW == KEY_STATE_RELEASED){
        key = ENCODER_CW;
        keyState.CW = KEY_STATE_IDLE;
        encodeCount = 0;
    }else if(keyState.CCW == KEY_STATE_RELEASED){
        key = ENCODER_CCW;
        keyState.CCW = KEY_STATE_IDLE;
        encodeCount = 0;
    }
    return key;
}

// 按键扫描函数
void Key_Scan(void){
    if(HAL_GPIO_ReadPin(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == 0){
        keyState.Key1 = KEY_STATE_PRESSED;
    }else if(keyState.Key1 == KEY_STATE_PRESSED){
        keyState.Key1 = KEY_STATE_RELEASED;
    }
    if(HAL_GPIO_ReadPin(KEY2_GPIO_PORT, KEY2_GPIO_PIN) == 0){
        keyState.Key2 = KEY_STATE_PRESSED;
    }else if(keyState.Key2 == KEY_STATE_PRESSED){
        keyState.Key2 = KEY_STATE_RELEASED;
    }
    if(HAL_GPIO_ReadPin(ECODEBTN_GPIO_PORT, ECODEBTN_GPIO_PIN) == 0){
        keyState.Key3 = KEY_STATE_PRESSED;
    }else if(keyState.Key3 == KEY_STATE_PRESSED){
        keyState.Key3 = KEY_STATE_RELEASED;
    }
    if(encodeCount>0){
        keyState.CW = KEY_STATE_RELEASED;
    }else if(encodeCount<0){
        keyState.CCW = KEY_STATE_RELEASED;
    }
}

//外部中断
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    if(GPIO_Pin == ECODECW_GPIO_PIN){
        if(HAL_GPIO_ReadPin(ECODECW_GPIO_PORT, ECODECW_GPIO_PIN) == RESET && HAL_GPIO_ReadPin(ECODECCW_GPIO_PORT, ECODECCW_GPIO_PIN) == SET){
            // printf("CW\n");
            encodeCount++;
        }else if(HAL_GPIO_ReadPin(ECODECW_GPIO_PORT, ECODECW_GPIO_PIN) == RESET && HAL_GPIO_ReadPin(ECODECCW_GPIO_PORT, ECODECCW_GPIO_PIN) == RESET){
            // printf("CCW\n");
            encodeCount--;
        }
    }
}

