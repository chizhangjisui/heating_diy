/*********************
 *      INCLUDES
 *********************/
#include "lv_port_indev_template.h"
#include "lvgl.h"
#include "lcd.h"
/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void touchpad_init(void);
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data);

lv_indev_t * indev_touchpad;

void lv_port_indev_init(void)
{
    static lv_indev_drv_t indev_drv;
    touchpad_init();
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = touchpad_read;
    indev_touchpad = lv_indev_drv_register(&indev_drv);
}
/*Initialize your touchpad*/
static void touchpad_init(void)
{
    /*Your code comes here*/
    
}

/*Will be called by the library to read the touchpad*/
static void touchpad_read(lv_indev_drv_t * indev_drv, lv_indev_data_t * data)
{
//    static lv_point_t last_point;
//    static uint8_t frist_touch = 0;
//    FT6336_Scan(0);
//    uint16_t posi[2];
//    if(FT6336_HasTouch()){
//        FT6336_ReadXY(posi);
//        data->point.x = posi[0];  
//        data->point.y = posi[1];
//        data->state = LV_INDEV_STATE_PR;
//        //printf("posi:%d,%d\n",data->point.x,data->point.y);
//    }else{
//        data->state = LV_INDEV_STATE_REL;		// 清除被触摸状态
//    }
}
