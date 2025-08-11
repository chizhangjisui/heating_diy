#include "GUI_MainPage_Data.h"

static lv_timer_t * pageUpdateTimer = NULL;


void GUI_MainPage_Update(lv_timer_t * timer){
    int16_t tmp = (int16_t)Heating_GetTmp();
    MainPage_UpdatePVLabel(tmp);
    MainPage_UpdateOutputLabel(Heating_GetOutputPercentage());
}

static void StartHeatingCb(){
    Heating_SetTargetValue(MainPage_GetSVValue());
    Heating_Start();
}

static void StopHeatingCb(){
    Heating_Stop();
}


void GUI_MainPage_Init(void){
    pageUpdateTimer = lv_timer_create(GUI_MainPage_Update, 200, NULL);
    MainPage_SetStartHeatingCb(StartHeatingCb);
    MainPage_SetStopHeatingCb(StopHeatingCb);
}