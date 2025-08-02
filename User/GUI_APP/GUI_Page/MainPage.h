#ifndef _MAINPAGE_H_
#define _MAINPAGE_H_

#include "lvgl.h"
#include "GUI_Start.h"
#include <string.h>

#define MAINPAGE_BG_COLOR   lv_color_hex(0x222222)
#define MAINPAGE_PV_TEXT_COLOR lv_color_hex(0xFFFF55)

lv_obj_t * createMainPage(lv_obj_t * parent);
void MainPage_IncreaseSVValue(void);
void MainPage_DecreaseSVValue(void);

#endif
