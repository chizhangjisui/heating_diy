#ifndef _MAINPAGE_H_
#define _MAINPAGE_H_

#include "lvgl.h"
#include "GUI_Start.h"
#include <stdio.h>
#include <string.h>

#define MAINPAGE_BG_COLOR   lv_color_hex(0x222222)
#define MAINPAGE_PV_TEXT_COLOR lv_color_hex(0xFFFF55)

lv_obj_t * createMainPage(lv_obj_t * parent);
void MainPage_IncreaseSVValue(void);
void MainPage_DecreaseSVValue(void);
void MainPage_UpdatePVLabel(int16_t value);
void MainPage_MoveSelect();
void MainPage_ToggleHeatingState(void);
void MainPage_UpdateOutputLabel(uint8_t value);
void MainPage_SetStartHeatingCb(void (*cb)());
void MainPage_SetStopHeatingCb(void (*cb)());
int16_t MainPage_GetSVValue();

#endif
