#ifndef __GUI_START_H
#define __GUI_START_H

#include "lvgl.h"

#include "MainPage.h"
#include "SetPage.h"

#define PRESS_KEY1 100
#define PRESS_KEY2 101
#define PRESS_KEY3 102
#define PRESS_ENCODE_CW 103
#define PRESS_ENCODE_CCW 104

#define PAGE_MAIN 0
#define PAGE_SET 1

void GUI_Start(void);
void GUI_IndevGroup_Add_Obj(lv_obj_t * obj);
void GUI_Indev_Set_Group(lv_indev_t * indev);
uint8_t GUI_GetCurrentPage(void);

#endif
