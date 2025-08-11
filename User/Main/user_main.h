#ifndef __USER_MAIN_H__
#define __USER_MAIN_H__

#include <stdio.h>
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "task.h"
#include "bsp_Heating.h"
#include "key.h"
#include "lcd.h"
#include "lvgl.h"
#include "lv_port_disp_template.h"
#include "lv_port_indev_template.h"
#include "GUI_Start.h"
#include "GUI_MainPage_Data.h"

void user_main(void);


#endif