#ifndef __ADC_H
#define __ADC_H	
#include "sys.h"
#include "cordic.h"
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//ADC 代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/7
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
////////////////////////////////////////////////////////////////////////////////// 
#define ADC_READ_LEN  			255  	//定义最大接收字节数 200
#define N 5
#define ADC_NUM 2 
//#define S_NUM 16
#define S_NUM 6
#define S_PH 8
#define Linear_PH 2500  //定义磁路最大线性度，±S_PH/2对应的是±Linear_PH；

extern u16 ADC_Value[N][ADC_NUM];


//extern int16_t TMR_2653_Linear[2*S_NUM];
//extern u16 TMR_2653_Linear_Flash[2*S_NUM];

extern u16 TMR_2653_Value[S_NUM];

extern volatile int32_t U_temp[S_NUM];

extern u16 postion[S_NUM];

extern u16 TMR_2653_MAX[S_NUM];
extern u16 TMR_2653_MIN[S_NUM];
extern u16 TMR_XI_SHU[S_NUM];
extern u16 TMR_REF[S_NUM];
extern int16_t TMR_Compute_Value[S_NUM];

extern u16 num_min;
extern u16 num_max;
extern u16 S_Cont;
extern int16_t Angle;

extern uint16_t F_Cont;
extern uint16_t F_value;
extern float vol_max_f;
extern float gs;
extern float h_range;
extern float h_range_1;
extern volatile float vout;

extern float vol_max_a;
extern float vol_min_a;

void Adc_Init(void);

void Adc_Scan(void);

void FlashDataRead(u32 addr,u16 *flashbuf,u16 flashlen);

void Adc_Max_Min(void);

void TMR_Compute(void);

void Adc_Weizhi_Scan(void);

void Check_Max_Min(void);

#endif 
