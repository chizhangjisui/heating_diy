#include "MainPage.h"

#define PAGE_WIDTH  160
#define PAGE_HEIGHT 80

extern const lv_font_t MYFONT_16;
extern const lv_font_t MYFONT_18;
extern const lv_font_t MYFONT_24;

static lv_obj_t * page, *svLabel;
static float svValue = 0;

void MainPage_UpdateSVLabel(void){
    char svLabelText[10];
    sprintf(svLabelText,"SV:%03.1f℃",svValue);
    lv_label_set_text(svLabel,svLabelText);
}

void MainPage_IncreaseSVValue(void){
    svValue += 0.1;
    MainPage_UpdateSVLabel();
    if(svValue > 250){
        svValue = 250;
    }
}

void MainPage_DecreaseSVValue(void){
    svValue -= 0.1;
    MainPage_UpdateSVLabel();
    if(svValue < 0){
        svValue = 0;
    }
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

    lv_obj_t * pvLabel = lv_label_create(page);
    lv_obj_set_size(pvLabel,PAGE_WIDTH/3*2,PAGE_HEIGHT/3*2);
    lv_obj_set_style_text_align(pvLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_grid_cell(pvLabel,LV_GRID_ALIGN_CENTER,0,1,LV_GRID_ALIGN_CENTER,0,1);
    lv_obj_set_style_text_color(pvLabel,MAINPAGE_PV_TEXT_COLOR,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(pvLabel,13,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(pvLabel,&MYFONT_24,LV_STATE_DEFAULT);
    lv_label_set_text(pvLabel,"000℃");

    svLabel = lv_label_create(page);
    lv_obj_set_size(svLabel,PAGE_WIDTH,PAGE_HEIGHT/3+1);
    lv_obj_set_style_bg_opa(svLabel,255,LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(svLabel,lv_color_hex(0xFFA500),LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(svLabel,LV_TEXT_ALIGN_CENTER,LV_STATE_DEFAULT);
    lv_obj_set_grid_cell(svLabel,LV_GRID_ALIGN_CENTER,0,2,LV_GRID_ALIGN_CENTER,1,1);
    lv_obj_set_style_text_color(svLabel,MAINPAGE_PV_TEXT_COLOR,LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(svLabel,&MYFONT_18,LV_STATE_DEFAULT);
    lv_obj_set_style_text_color(svLabel,lv_color_hex(0xEEEEEE),LV_STATE_DEFAULT);
    lv_obj_set_style_pad_top(svLabel,3,LV_STATE_DEFAULT);
    lv_label_set_text(svLabel,"SV:000℃");
    MainPage_UpdateSVLabel();
    // lv_obj_add_event_cb(svLabel,Encode_EventCb,LV_EVENT_KEY,NULL);
    // GUI_IndevGroup_Add_Obj(svLabel);

    // lv_obj_t * stateObj = lv_obj_create(page);
    // lv_obj_set_size(stateObj,PAGE_WIDTH/3+1,PAGE_HEIGHT*2/3);
    // lv_obj_set_grid_cell(stateObj,LV_GRID_ALIGN_CENTER,1,1,LV_GRID_ALIGN_CENTER,0,1);
    // lv_obj_set_style_border_width(stateObj,0,LV_STATE_DEFAULT);
    // lv_obj_set_style_shadow_width(stateObj,0,LV_STATE_DEFAULT);
    // lv_obj_set_style_pad_all(stateObj,0,LV_STATE_DEFAULT);
    // lv_obj_set_style_radius(stateObj,0,LV_STATE_DEFAULT);

    lv_obj_t * outPutLabel = lv_label_create(page);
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

    return page;
}
