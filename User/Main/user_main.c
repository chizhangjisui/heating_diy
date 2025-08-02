#include "user_main.h"

void start_task(void *pvParameters);
void key_task();
void lvgl_task();

void user_main(void){
    printf("user_main\r\n");
    xTaskCreate(start_task, "start_task", 128, NULL, 1, NULL);
    xTaskCreate(key_task, "key_task", 128, NULL, 1, NULL);
    BaseType_t value = xTaskCreate(lvgl_task, "lvgl_task", 1024, NULL, 1, NULL);
    if(value != pdTRUE){
        printf("lvgl_task create failed\r\n");
    }
    vTaskStartScheduler();
    while(1){

    }
}

void lvgl_task(){
    printf("lvgl_task\r\n");
    lv_init();
    lv_port_disp_init();
    printf("lvgl init ok!!\r\n");
    GUI_Start();
    while(1){
        vTaskDelay(5);
        lv_task_handler();
    }
}

void key_task(){
    uint8_t key = 0;
    Key_Init();
    while(1){
        vTaskDelay(10);
        key = Key_Scan();
        if(key != 0){
            printf("key:%d\r\n",key);
        }
    }
}

void start_task(void *pvParameters)
{   
    uint32_t i=0;
    Heating_Init();
    Heating_On();
    while(1)
    {
        printf("run:%d\r\n",i);
        vTaskDelay(1000);
        // if(i%2==0){
        //     Heating_On();
        // }else{
        //     Heating_Off();
        // }
        i++;
    }
}
