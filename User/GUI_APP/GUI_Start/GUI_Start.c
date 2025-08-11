#include "GUI_Start.h"

static lv_obj_t * AppGUI,*MainPage,*SetPage;
lv_group_t * indev_group;

lv_timer_t * testTimer;

lv_obj_t * SetPage,* MainPage;

uint8_t CurrentPage = PAGE_MAIN;

static void ShowPage(uint8_t Page);

void timerCb(){
    SetPage_PreOption();
}

void GUI_Indev_Set_Group(lv_indev_t * indev){
    lv_indev_set_group(indev, indev_group);
}

void GUI_IndevGroup_Add_Obj(lv_obj_t * obj){
    lv_group_add_obj(indev_group,obj);
}   

uint8_t GUI_GetCurrentPage(void){
    return CurrentPage;
}

void MainPage_EventCb(lv_event_t * e){
    uint32_t key = *((uint32_t *)lv_event_get_param(e));
    // 打印按下的键
    if(CurrentPage == PAGE_MAIN){
        if(key == PRESS_KEY1){
            ShowPage(PAGE_SET);
            SetPageReset();
        }else if(key == PRESS_ENCODE_CW){
            MainPage_DecreaseSVValue();
        }else if(key == PRESS_ENCODE_CCW){
            MainPage_IncreaseSVValue();
        }else if(key == PRESS_KEY3){
            MainPage_MoveSelect();
        }else if(key == PRESS_KEY2){
            MainPage_ToggleHeatingState();
        }
    }else{
        if(key == PRESS_KEY1){
            ShowPage(PAGE_MAIN);
        }else if(key == PRESS_ENCODE_CW){
            SetPageEcoderCW();
        }else if(key == PRESS_ENCODE_CCW){
            SetPageEcoderCCW();
        }else if(key == PRESS_KEY2){
            SetPageEcoderBtn();
        }
    }
}

void GUI_Start(){
    AppGUI = lv_obj_create(lv_scr_act());
    lv_obj_align(AppGUI,LV_ALIGN_CENTER,0,0);
    lv_obj_set_size(AppGUI,160,80);
    lv_obj_set_style_border_width(AppGUI,0,LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(AppGUI,0,LV_STATE_DEFAULT);
    lv_obj_set_style_radius(AppGUI,0,LV_STATE_DEFAULT);
    SetPage = createSetPage(AppGUI);
    MainPage =  createMainPage(AppGUI);

    indev_group = lv_group_create();
    GUI_IndevGroup_Add_Obj(MainPage);
    GUI_IndevGroup_Add_Obj(SetPage);
    lv_obj_add_event_cb(MainPage,MainPage_EventCb,LV_EVENT_KEY,NULL);
}

static void ShowPage(uint8_t Page){
    CurrentPage = Page;
    if(Page == PAGE_MAIN){
        lv_obj_move_foreground(MainPage);
    }
    else if(Page == PAGE_SET){
        lv_obj_move_foreground(SetPage);
    }
}
