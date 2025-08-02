#include "SetPage.h"

#include <stdio.h>
#include <string.h>

#define PAGE_WIDTH  160
#define PAGE_HEIGHT 80

#define SETPAGE_ECODERMODE_EDIT     0
#define SETPAGE_ECPDERMODE_SELECT   1

#define OPTION_LEN  5

extern const lv_font_t MYFONT_16;
extern const lv_font_t MYFONT_18;
extern const lv_font_t MYFONT_24;

static lv_obj_t * page;
static lv_obj_t * createSetValueOption(lv_obj_t * parent,lv_color_t color,const char * title);
static lv_obj_t * createOption(lv_obj_t * parent,lv_color_t color,const char * title);
static void SetPageUpdatePIDLabel();
static void SetSelectOption(uint8_t i);
static lv_obj_t * option[OPTION_LEN];
static uint8_t currentOption;//当前指向的Option选项
static uint8_t ecoderMode = SETPAGE_ECPDERMODE_SELECT;
static int16_t PID[3];// 0:P 1:I 2:D

void SetPValue(uint16_t value){
    char buffer[20];
    sprintf(buffer,"%04d",value);
    lv_label_set_text(lv_obj_get_child(option[0],1),buffer);
}

void SetIValue(uint16_t value){
    char buffer[20];
    sprintf(buffer,"%04d",value);
    lv_label_set_text(lv_obj_get_child(option[1],1),buffer);
}

void SetDValue(uint16_t value){
    char buffer[20];
    sprintf(buffer,"%04d",value);
    lv_label_set_text(lv_obj_get_child(option[2],1),buffer);
}

void SetPageEcoderCW(){
    if(ecoderMode == SETPAGE_ECPDERMODE_SELECT){
        SetPage_NextOption();
    }else if(ecoderMode == SETPAGE_ECODERMODE_EDIT){
        SetPage_IncreaseSelectValue();
    }
}

void SetPageEcoderCCW(){
    if(ecoderMode == SETPAGE_ECPDERMODE_SELECT){
        SetPage_PreOption();
    }else if(ecoderMode == SETPAGE_ECODERMODE_EDIT){
        SetPage_DecreaseSelectValue();
    }
}

void SetPageEcoderBtn(){
    if(currentOption<3){
        if(ecoderMode == SETPAGE_ECODERMODE_EDIT){
            ecoderMode = SETPAGE_ECPDERMODE_SELECT;//改为选择模式
            lv_obj_set_style_border_color(option[currentOption],lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
        }else if(ecoderMode == SETPAGE_ECPDERMODE_SELECT){
            ecoderMode = SETPAGE_ECODERMODE_EDIT;//改为编辑模式
            lv_obj_set_style_border_color(option[currentOption],lv_color_hex(0x000000),LV_STATE_DEFAULT);
        }
    }else{
        ecoderMode = SETPAGE_ECPDERMODE_SELECT;
    }
}

void SetPageReset(){
    currentOption = 0;
    ecoderMode = SETPAGE_ECPDERMODE_SELECT;
    SetSelectOption(currentOption);
    lv_obj_set_style_border_color(option[currentOption],lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
}

lv_obj_t * createSetPage(lv_obj_t * parent){
    page = lv_obj_create(parent);
    lv_obj_set_size(page,PAGE_WIDTH,PAGE_HEIGHT);
    lv_obj_set_style_border_width(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(page,SETPAGE_BG_COLOR,LV_STATE_DEFAULT);

    lv_obj_set_layout(page,LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(page,LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_gap(page,0,LV_STATE_DEFAULT);
    lv_obj_set_flex_align(page,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_START);

    lv_obj_t * optionBox1 = lv_obj_create(page);
    lv_obj_clear_flag(optionBox1,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(optionBox1,PAGE_WIDTH/3*2-1,PAGE_HEIGHT);
    lv_obj_set_layout(optionBox1,LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(optionBox1,LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_gap(optionBox1,2,LV_STATE_DEFAULT);
    lv_obj_set_flex_align(optionBox1,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(optionBox1,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(optionBox1,0,LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(optionBox1,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(optionBox1,SETPAGE_BG_COLOR,LV_STATE_DEFAULT);

    lv_obj_t * optionBox2 = lv_obj_create(page);
    lv_obj_clear_flag(optionBox2,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(optionBox2,PAGE_WIDTH/3-1,PAGE_HEIGHT);
    lv_obj_set_layout(optionBox1,LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(optionBox2,LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_gap(optionBox2,2,LV_STATE_DEFAULT);
    lv_obj_set_flex_align(optionBox2,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(optionBox2,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(optionBox2,0,LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(optionBox2,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(optionBox2,SETPAGE_BG_COLOR,LV_STATE_DEFAULT);
    
    option[0] = createSetValueOption(optionBox1,lv_color_hex(0xFF8C00),"P");
    option[1] = createSetValueOption(optionBox1,lv_color_hex(0xCD2626),"I");
    option[2] = createSetValueOption(optionBox1,lv_color_hex(0x36648B),"D");

    option[3] = createOption(optionBox2,lv_color_hex(0xFF8C00),"RESET");
    option[4] = createOption(optionBox2,lv_color_hex(0x36648B),"OK");
    SetSelectOption(0);
    SetPageUpdatePIDLabel();
    return page;
}

static void SetSelectOption(uint8_t i){
    lv_obj_set_style_border_width(option[currentOption],0,LV_STATE_DEFAULT);
    currentOption = i;
    lv_obj_set_style_border_color(option[i],lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(option[i],2,LV_STATE_DEFAULT);
}

void SetPage_PreOption(){
    if(currentOption == 0){
        SetSelectOption(OPTION_LEN-1);
    }else{
        SetSelectOption(currentOption-1);
    }
}

void SetPage_NextOption(){
    if(currentOption == OPTION_LEN -1){
        SetSelectOption(0);
    }else{
        SetSelectOption(currentOption+1);
    }
}

void SetPage_IncreaseSelectValue(void){
    if(currentOption>=3){
        return;
    }
    PID[currentOption] ++;

    if(PID[currentOption] > 1000){
        PID[currentOption] = 1000;
    }
    SetPageUpdatePIDLabel();
}

void SetPage_DecreaseSelectValue(void){
    if(currentOption>=3){
        return;
    }
    PID[currentOption] --;

    if(PID[currentOption] < 0){
        PID[currentOption] = 0;
    }
    SetPageUpdatePIDLabel();
}

static void SetPageUpdatePIDLabel(){
    SetPValue(PID[0]);
    SetIValue(PID[1]);
    SetDValue(PID[2]);
}

static lv_obj_t * createSetValueOption(lv_obj_t * parent,lv_color_t color,const char * title){
    lv_obj_t * optionBox = lv_obj_create(parent);
    lv_obj_clear_flag(optionBox,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(optionBox,PAGE_WIDTH/3*2-5,PAGE_HEIGHT/3-1);
    lv_obj_set_grid_cell(optionBox,LV_GRID_ALIGN_CENTER,1,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_style_border_width(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(optionBox,color,LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(optionBox,0,LV_STATE_DEFAULT);

    lv_obj_set_layout(optionBox,LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(optionBox,LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(optionBox,LV_FLEX_ALIGN_START,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_CENTER);

    lv_obj_t * titleLabel = lv_label_create(optionBox);
    lv_obj_set_width(titleLabel,20);
    lv_obj_set_style_text_align(titleLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(titleLabel,&MYFONT_24,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(titleLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_label_set_text(titleLabel,title);

    lv_obj_t * valueLabel = lv_label_create(optionBox);
    lv_obj_set_width(valueLabel,70);
    lv_obj_set_style_text_align(valueLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(valueLabel,&MYFONT_24,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(valueLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_label_set_text(valueLabel,"0000");

    return optionBox;
}

static lv_obj_t * createOption(lv_obj_t * parent,lv_color_t color,const char * title){
    lv_obj_t * optionBox = lv_obj_create(parent);
    lv_obj_clear_flag(optionBox,LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(optionBox,PAGE_WIDTH/3-1,PAGE_HEIGHT/2-1);
    lv_obj_set_grid_cell(optionBox,LV_GRID_ALIGN_CENTER,1,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_style_border_width(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(optionBox,color,LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(optionBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(optionBox,0,LV_STATE_DEFAULT);

    lv_obj_t * titleLabel = lv_label_create(optionBox);
    lv_obj_align(titleLabel,LV_ALIGN_CENTER,0,0);
    lv_obj_set_style_text_align(titleLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(titleLabel,&MYFONT_16,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(titleLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_label_set_text(titleLabel,title);
    return optionBox;
}
