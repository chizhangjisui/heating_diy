#ifndef _SETPAGE_H_
#define _SETPAGE_H_

#include "lvgl.h"

#define SETPAGE_BG_COLOR   lv_color_hex(0x222222)

lv_obj_t * createSetPage(lv_obj_t * parent);
void SetPValue(uint16_t value);
void SetIValue(uint16_t value);
void SetDValue(uint16_t value);
void SetPage_NextOption(void);
void SetPage_PreOption(void);
void SetPage_IncreaseSelectValue(void);
void SetPage_DecreaseSelectValue(void);

void SetPageEcoderCW();
void SetPageEcoderCCW();
void SetPageEcoderBtn();
void SetPageReset();

#endif
