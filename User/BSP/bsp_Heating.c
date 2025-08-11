#include "bsp_Heating.h"

#define REF_VDD 2.5
#define TMP_R   1000

#define WINDOW_SIZE 100
#define OVER_OUTPUT	3000

#define TMP_COMPENSATIONI -2

#define HEAT_P	20
#define HEAT_I	0
#define HEAT_D	0
static int32_t tmp_sum = 0;//积分

static double currentTmp = 0;
static double currentPT1000R = 0;//当前PT1000的电阻
static uint16_t midValueWin[WINDOW_SIZE] = 0;//中值窗口
static uint8_t midValueWinIndex = 0;
static uint16_t outputValue  = 0;
static int16_t targetValue = 0;//目标温度
volatile float currentADCValue = 0;
static uint8_t isHeating = 0;//0:没有启动加热,1:启动加热

#define R_0 1000.0 // 标准电阻值
#define A 3.9083e-3 // 一次系数
#define B -5.775e-7 // 二次系数
#define C -4.183e-12 // 三次系数，仅在 t < 0 时使用

double GetTmp(double R_t) {
	// 当 t >= 0
	if (R_t >= R_0) {
		// 二次方程: R_t = R_0 * (1 + A * t + B * t^2)
		double a = B;
		double b = A;
		double c = 1 - (R_t / R_0); 

		double discriminant = b * b - 4 * a * c;
		if (discriminant < 0) {
			printf("无解 (t >= 0)\n");
			return -1;
		}

		// 求解二次方程
		double t1 = (-b + sqrt(discriminant)) / (2 * a);
		double t2 = (-b - sqrt(discriminant)) / (2 * a);

		// 返回非负解
		return (t1 >= 0) ? t1 : t2;
	}
	else {
		// 当 t < 0
		// 三次方程: R_t = R_0 * (1 + A * t + B * t^2 + C * (t - 100) * t^3)
		double a = C;
		double b = B - 100 * C;
		double c = A;
		double d = R_0 - R_t;

		// 使用牛顿法迭代求解
		double t = -10; // 初始猜测
		for (int i = 0; i < 100; i++) {
			double f_t = R_0 * (1 + A * t + B * t * t + C * (t - 100) * t * t * t) - R_t;
			double f_prime_t = R_0 * (A + 2 * B * t + 3 * C * (t - 100) * t * 2 + C * t * t);
			t = t - f_t / f_prime_t; // 牛顿法更新公式
			// 判断精度以停止迭代
			if (fabs(f_t) < 1e-6) break;
		}
		return t; // 返回温度
	}
}

float Heating_GetTmp(){
    volatile float value = 0;
    value = currentADCValue;
    float tmp_v = (value * REF_VDD * 1.0) / 4095;
    float I = tmp_v*1.0/TMP_R;
    currentPT1000R = (REF_VDD - tmp_v)*1.0/I;
    currentTmp = GetTmp(currentPT1000R) + TMP_COMPENSATIONI;
    //printf("adc:%d,currentADCValue:%f,tmp_v:%f,pt1000_v:%f,R:%f,T:%f\n",adcValue,value,tmp_v,REF_VDD - tmp_v,currentPT1000R,currentTmp);
    return currentTmp;
}

//设置输出的功率（本质设置占空比）0~2000
void Heating_SetOutputValue(int32_t value){
	if(value > OVER_OUTPUT){
		value = OVER_OUTPUT;
	}
	if(value < 0){
		value = 0;
	}
	outputValue = value;
	__HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_1,value);
}

uint8_t Heating_GetOutputPercentage(){
	return (uint8_t)(outputValue*100/OVER_OUTPUT);
}

void Heating_Init(void){
	Heating_SetOutputValue(0);
	HAL_TIM_Base_Start_IT(&htim1);
	HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
    HAL_ADC_Start(&hadc1);
    HAL_ADC_Start_IT(&hadc1);
}

void Heating_SetTargetValue(int32_t value){
	if(value > 250){
		value = 250;
	}
	if(value < 0){
		value = 0;
	}
	targetValue = value;
}


void Heating_Start(){
	isHeating = 1;
	tmp_sum = 0;
}

void Heating_Stop(){
	isHeating = 0;
}

void Heating_PID(){
	//如果启动了加热
	if(isHeating == 1){
		int16_t cTmp = (int16_t)Heating_GetTmp();
		tmp_sum += targetValue - cTmp;
		int32_t outPut = HEAT_P*(targetValue - cTmp) + HEAT_D*(targetValue - cTmp) + tmp_sum*HEAT_I;
		Heating_SetOutputValue(outPut);
		}else{
		Heating_SetOutputValue(0);
	}
}

//指数加权滤波
static float Filter(uint16_t inData)
{
	static float lastData = 0;
    float power = 0.2;
    float outData = 0;
    outData = power*lastData + (1-power) * inData ;
    lastData = outData;
    return outData;

}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
    uint16_t adcValue = HAL_ADC_GetValue(&hadc1);
    midValueWin[midValueWinIndex] = adcValue;
    midValueWinIndex=(midValueWinIndex+1)%WINDOW_SIZE;
    uint32_t midValue = 0;
    for(uint8_t i = 0; i < WINDOW_SIZE; i++){
        midValue += midValueWin[i];
    }
    midValue /= WINDOW_SIZE;
    currentADCValue = Filter(midValue);
}