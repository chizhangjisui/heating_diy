#include "MainPage.h"

#define PAGE_WIDTH  160
#define PAGE_HEIGHT 80

extern const lv_font_t MYFONT_16;
extern const lv_font_t MYFONT_18;
extern const lv_font_t MYFONT_24;

static lv_obj_t * page, *svLabel,*pvLabel,*svSpinBox,*outPutLabel;
static int16_t svValue = 0;
static uint8_t heatingState = 0;//0:没有启动加热 1:启动了加热
static lv_timer_t * svLabelTimer;
static void (*startHeatingCb)();
static void (*stopHeatingCb)();


int16_t MainPage_GetSVValue(){
    return svValue;
}


void MainPage_SetStartHeatingCb(void (*cb)()){
    startHeatingCb = cb;
}

void MainPage_SetStopHeatingCb(void (*cb)()){
    stopHeatingCb = cb;
}


void MainPage_UpdateSVLabel(void){
    // char svLabelText[10];
    // sprintf(svLabelText,"SV:%03d℃",svValue);
    // lv_label_set_text(svLabel,svLabelText); 
}

static void svLabelTimerCb(lv_timer_t * timer){
    static int8_t cnt = 0;
    char svLabelText[30];
    if(cnt == 0){
        sprintf(svLabelText,"%03d℃",svValue);
    }else if(cnt == 1){
        sprintf(svLabelText,"%03d℃.",svValue);
    }else if(cnt == 2){
        sprintf(svLabelText,"%03d℃..",svValue);
    }else if(cnt == 3){
        sprintf(svLabelText,"%03d℃...",svValue);
    }
    lv_label_set_text(svLabel,svLabelText);
    cnt = (cnt + 1) % 3;
}   

void MainPage_UpdateOutputLabel(uint8_t value){
    char outPutLabelText[20];
    sprintf(outPutLabelText,"%02d%%",value);
    lv_label_set_text(outPutLabel,outPutLabelText);
}


void MainPage_ToggleHeatingState(void){
    heatingState = !heatingState;
    if(heatingState == 0){  
        lv_label_set_text(svLabel,"SV:");
        lv_obj_align(svLabel,LV_ALIGN_LEFT_MID,10,0);
        lv_obj_clear_flag(svSpinBox, LV_OBJ_FLAG_HIDDEN);
        lv_timer_del(svLabelTimer);
        if(stopHeatingCb) stopHeatingCb();

    }else{
        lv_label_set_text(svLabel,"Heating");
        lv_obj_set_align(svLabel,LV_ALIGN_CENTER);
        lv_obj_add_flag(svSpinBox, LV_OBJ_FLAG_HIDDEN);
        svLabelTimer = lv_timer_create(svLabelTimerCb, 300, NULL);
        if(startHeatingCb) startHeatingCb();

    }
}


void MainPage_IncreaseSVValue(void){
    if(heatingState) return;
    lv_spinbox_increment(svSpinBox);
    svValue = lv_spinbox_get_value(svSpinBox);
}

void MainPage_DecreaseSVValue(void){
    if(heatingState) return;
    lv_spinbox_decrement(svSpinBox);
    svValue = lv_spinbox_get_value(svSpinBox);
}

void MainPage_MoveSelect(){
    if(heatingState) return;
    if(lv_spinbox_get_step(svSpinBox) == 100){
        lv_spinbox_step_next(svSpinBox);
        lv_spinbox_step_next(svSpinBox);
    }else{
        lv_spinbox_step_prev(svSpinBox);
    }
}

void MainPage_UpdatePVLabel(int16_t value){
    char pvLabelText[20];
    sprintf(pvLabelText,"%03d℃",value);
    lv_label_set_text(pvLabel,pvLabelText);
}

lv_obj_t * createMainPage(lv_obj_t * parent){
    page = lv_obj_create(parent);
    lv_obj_set_size(page,PAGE_WIDTH,PAGE_HEIGHT);
    lv_obj_set_style_border_width(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_shadow_width(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(page,0,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(page,MAINPAGE_BG_COLOR,LV_STATE_DEFAULT);

    static lv_coord_t row_dsc[] = {PAGE_HEIGHT/3*2, PAGE_HEIGHT/3+1, LV_GRID_TEMPLATE_LAST};
    static lv_coord_t column_dsc[] = {PAGE_WIDTH/3*2, PAGE_WIDTH/3+1, LV_GRID_TEMPLATE_LAST};
    lv_obj_set_style_pad_gap(page,0,LV_STATE_DEFAULT);
    //lv_obj_set_style_pad_column();
    lv_obj_set_grid_dsc_array(page, column_dsc, row_dsc);
    lv_obj_set_layout(page,LV_LAYOUT_GRID);

    pvLabel = lv_label_create(page);
    lv_obj_set_size(pvLabel,PAGE_WIDTH/3*2,PAGE_HEIGHT/3*2);
    lv_obj_set_style_text_align(pvLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_grid_cell(pvLabel,LV_GRID_ALIGN_CENTER,0,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_style_text_color(pvLabel,MAINPAGE_PV_TEXT_COLOR,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(pvLabel,13,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(pvLabel,&MYFONT_24,LV_STATE_DEFAULT);
    lv_label_set_text(pvLabel,"000℃");

    outPutLabel = lv_label_create(page);
    lv_obj_set_size(outPutLabel,PAGE_WIDTH/3+1,PAGE_HEIGHT*2/3);
    lv_obj_set_style_bg_opa(outPutLabel,255,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(outPutLabel,lv_color_hex(0xFF3030),LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(outPutLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_grid_cell(outPutLabel,LV_GRID_ALIGN_CENTER,1,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_style_text_color(outPutLabel,MAINPAGE_PV_TEXT_COLOR,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(outPutLabel,&MYFONT_18,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(outPutLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(outPutLabel,16,LV_STATE_DEFAULT);
    lv_label_set_text(outPutLabel,"00%");

    lv_obj_t * svBox = lv_obj_create(page);
    lv_obj_set_style_bg_color(svBox,lv_color_hex(0xFFA500),LV_STATE_DEFAULT);
    lv_obj_set_size(svBox,PAGE_WIDTH,PAGE_HEIGHT/3+1);
    lv_obj_set_grid_cell(svBox,LV_GRID_ALIGN_CENTER,0,2,LV_GRID_ALIGN_CENTER,1,1);
    lv_obj_set_style_pad_all(svBox,0,LV_STATE_DEFAULT);
    svLabel = lv_label_create(svBox);
    lv_obj_set_style_text_color(svLabel,MAINPAGE_PV_TEXT_COLOR,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(svLabel,&MYFONT_18,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(svLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_label_set_text(svLabel,"SV:");
    lv_obj_align(svLabel,LV_ALIGN_LEFT_MID,10,0);

    svSpinBox = lv_spinbox_create(svBox);
    lv_spinbox_set_range(svSpinBox,0,250);
    lv_spinbox_set_step(svSpinBox,1);
    lv_obj_set_size(svSpinBox,PAGE_WIDTH/2,PAGE_HEIGHT/3-3);
    lv_obj_align(svSpinBox,LV_ALIGN_RIGHT_MID,-20,0);
    lv_obj_set_style_text_font(svSpinBox,&MYFONT_18,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(svSpinBox,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(svSpinBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(svSpinBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(svSpinBox,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(svSpinBox,1,LV_STATE_DEFAULT);

    MainPage_UpdateSVLabel();

    //测试
    lv_spinbox_set_value(svSpinBox,100);
    svValue = 100;
    return page;
}
