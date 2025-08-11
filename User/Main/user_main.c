#include "user_main.h"

void start_task(void *pvParameters);
void lvgl_task();

void user_main(void){
    printf("user_main\r\n");
    xTaskCreate(start_task, "start_task", 128, NULL, 1, NULL);
    BaseType_t value = xTaskCreate(lvgl_task, "lvgl_task", 1024, NULL, 1, NULL);
    if(value != pdTRUE){
        printf("lvgl_task create failed\r\n");
    }
    vTaskStartScheduler();
    while(1){

    }
}

static void lvgl_dev_read_cb(lv_indev_drv_t * indev_drv, lv_indev_data_t * data){
    Key_Scan();
    uint8_t key = Key_GetReleaseKey();
    uint8_t stateMap[5] = {PRESS_KEY1,PRESS_KEY2,PRESS_KEY3,PRESS_ENCODE_CW,PRESS_ENCODE_CCW};
    if(key>0){
        printf("key:%d\r\n",key);
        data->state = LV_INDEV_STATE_PRESSED;
        data->key = stateMap[key-1];
    }else{
        data->state = LV_INDEV_STATE_REL;
    }
}

lv_indev_t * indev;

//注册输入设备事件
void Lvgl_Indev_Init(void){
    Key_Init();
	//注册输入设备
	static lv_indev_drv_t dev;
	lv_indev_drv_init(&dev);
	dev.type = LV_INDEV_TYPE_KEYPAD;
	dev.read_cb = lvgl_dev_read_cb;
	indev = lv_indev_drv_register(&dev);
}


void lvgl_task(){
    lv_init();
    lv_port_disp_init();
    Lvgl_Indev_Init();
    GUI_Start();
    GUI_MainPage_Init();
    GUI_Indev_Set_Group(indev);
    while(1){
        vTaskDelay(1);
        lv_task_handler();
    }
}

//开始任务
void start_task(void *pvParameters)
{   
    uint32_t i=0;
    vTaskDelay(500);
    Heating_Init();
    while(1)
    {
        vTaskDelay(1000);
        i++;
    }
}

//温度任务
void tmp_task(void * pvParameters){
    uint32_t i = 0;

    while(1){
        
        vTaskDelay(20);
    }
}