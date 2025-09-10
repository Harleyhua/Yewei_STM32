 #include "adc.h"
 #include "led.h"
 #include "delay.h"
 #include "math.h"
 #include "dma.h"
 #include "stmflash.h"
 #include "owi.h"
 #include "cordic.h"
 #include "usart.h"	
 #include "sys.h"
 #include "setpin.h"
 #include "delay_my.h"
 #include "tlc5615.h"
 #include <stdio.h>

volatile u32 adc_ch0_global = 0;

void  Adc_Init(void)
{ 	
	ADC_InitTypeDef ADC_InitStructure; 
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_ADC1	, ENABLE );	  //使能ADC1通道时钟
 

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M

	//PA1 作为模拟通道输入引脚  
// 	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;	
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOA, &GPIO_InitStructure);	

	ADC_DeInit(ADC1);  //复位ADC1,将外设 ADC1 的全部寄存器重设为缺省值

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;	//模数转换工作在单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 2;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   
	
		//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_7Cycles5 );	//ADC1,ADC通道0,采样时间为71.5周期	  			    
  ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_7Cycles5 );	//ADC1,ADC通道1,采样时间为71.5周期	 
//	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_28Cycles5 );	//ADC1,ADC通道2,采样时间为71.5周期	 
//	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 4, ADC_SampleTime_1Cycles5 );	//ADC1,ADC通道3,采样时间为71.5周期	 
// 	ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 5, ADC_SampleTime_1Cycles5 );	//ADC1,ADC通道4,采样时间为71.5周期	 
// 	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 6, ADC_SampleTime_1Cycles5 );	//ADC1,ADC通道5,采样时间为71.5周期	 
// 	ADC_RegularChannelConfig(ADC1, ADC_Channel_6, 7, ADC_SampleTime_1Cycles5 );	//ADC1,ADC通道6,采样时间为71.5周期	 
// 	ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 8, ADC_SampleTime_1Cycles5 );	//ADC1,ADC通道7,采样时间为71.5周期	

	ADC_DMACmd(ADC1, ENABLE);
  
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	
	ADC_ResetCalibration(ADC1);	//使能复位校准  
	 
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
	
	ADC_StartCalibration(ADC1);	 //开启AD校准
 
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束
	
	//配置源地址、目标地址、数据传输方向和传输大小
	MYDMA_Config(DMA1_Channel1,(u32)&ADC1->DR,(u32)ADC_Value,N*ADC_NUM);
	//启动ADC转换
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);	
	//使能DNA通道
	DMA_Cmd(DMA1_Channel1, ENABLE);
}			  

u16 ADC_Value[N][ADC_NUM];

volatile int32_t U_temp[S_NUM];
//int16_t TMR_2653_Linear[2*S_NUM];
//u16 TMR_2653_Linear_Flash[2*S_NUM];
u16 TMR_2653_Value[S_NUM];

u16 postion[S_NUM];

uint8_t current_index = 0;
//通过ADC扫描多个通道的数据，并计算每个通道的平均值
void Adc_Scan(void)
{
	u8 i=0,t=0;
	u32 adc_ch0=0,adc_ch1=0;
	
	for(i=0;i<6;i++)
	{
		//KaiGuang(i); //调用函数，控制某些外设的状态
		OutputSequence(current_index);
		current_index = (current_index + 1) % GetSequenceLength();
		delay_my_ms(1000);
		
		adc_ch0=0;
		adc_ch1=0;
		if(DMA_GetFlagStatus(DMA1_FLAG_TC1)!=RESET)	//判断通道1传输完成
		{
				//遍历N个数据点
				for(t=0;t<N;t++)
				{
					adc_ch0+=ADC_Value[t][0]; //累加通道0的ADC值
					//adc_ch1+=ADC_Value[t][1]; //累加通道1的ADC值
				}
			
			TMR_2653_Value[S_NUM-1-i]=adc_ch0/N; //计算通道0的平均值并存储
			//TMR_2653_Value[S_NUM-1-i-8]=adc_ch1/N; //计算通道1的平均值并存储
			
			char buffer[50];
			sprintf(buffer,"TMR_2653_Value_S_NUM[%d]: %d\r\n", S_NUM-1-i, TMR_2653_Value[S_NUM-1-i]);
			u8 len =strlen(buffer);
			
			for(u8 j = 0; j < len; j++)
			{
					USART_SendData(USART1,buffer[j]);
					while(USART_GetFlagStatus(USART1,USART_FLAG_TC) == RESET);
			}	

			DMA_ClearFlag(DMA1_FLAG_TC1);//清除通道1传输完成标志
		}	
		
		//delay_my_ms(1000);
	}
}

u16 TMR_2653_MAX[S_NUM];
u16 TMR_2653_MIN[S_NUM];
u16 TMR_XI_SHU[S_NUM];  //修正系数，对测量值进行比例缩放
u16 TMR_REF[S_NUM];  //参考值 用于校准或补偿
int16_t TMR_Compute_Value[S_NUM];

//更新每个通道的最大值和最小值
//void Adc_Max_Min(void)
//{
//	u8 i=0;
//	for(i=0;i<S_NUM;i++)
//	{
//		if(TMR_2653_Value[i]>TMR_2653_MAX[i]) 
//			TMR_2653_MAX[i]=TMR_2653_Value[i]; //更新最大值
//		
//		if(TMR_2653_Value[i]<TMR_2653_MIN[i]) 
//			TMR_2653_MIN[i]=TMR_2653_Value[i]; //更新最小值
//	}	
//}
u16 max_value = 0;
u8 max_index = 0;

u16 min_value = 0xFFFF; 
u8 min_index = 0;

float vol_max;
float vol_min;
float vol_max_a;
float vol_min_a;
float vol_max_f;
float gs;
float h_range_1;
float h_range;
volatile float vout;

//基准
static uint8_t h_range_1_init = 0;

uint16_t F_Cont=0;
uint16_t F_value;

void Adc_Max_Min(void) {
    u8 i = 0;
	
		max_value = 0;
    min_value = 0xFFFF;
	
    for (i = 0; i < S_NUM; i++) {
        if (TMR_2653_Value[i] > max_value) {
            max_value = TMR_2653_Value[i];
            max_index = i;
        }

        if (TMR_2653_Value[i] < min_value) {
            min_value = TMR_2653_Value[i];
            min_index = i;
        }
    }
		
    char buffer[50];
    sprintf(buffer, "Max Value: %d, Index: %d\r\n", max_value, max_index);
    u8 len = strlen(buffer);

    for (u8 j = 0; j < len; j++) {
        USART_SendData(USART1, buffer[j]);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }

    sprintf(buffer, "Min Value: %d, Index: %d\r\n", min_value, min_index);
    len = strlen(buffer);

    for (u8 j = 0; j < len; j++) {
        USART_SendData(USART1, buffer[j]);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
    }
		
}

void Check_Max_Min(void) {
		F_Cont=0;
		Adc_Max_Min();
	
		//相隔
		if ((max_index == min_index + 2) || (max_index == min_index - 2)) 
		{
			F_Cont =  max_index -1;
    }
		//相邻
    if ((max_index == min_index + 1) || (max_index == min_index - 1)) 
		{
			vol_max = ((max_value * 3.1f) / 4095.0f) + 0.02;
			vol_min = ((min_value * 3.1f) / 4095.0f) + 0.02;
			
			//取绝对值
			vol_max_a = fabs(vol_max - 1.55);;
			vol_min_a = fabs(vol_min - 1.55);
			
			if (vol_max_a > vol_min_a)
			{
				F_Cont =  min_index;
			}
			else
			{
				F_Cont =  max_index;
			}
    }
		//端点处
		if ((max_index == 0) && (min_index == 0))
		{
			if (max_value > min_value){
					F_Cont =  max_index;
			}
			else
			{
					F_Cont =  min_index;
			}
		}
		
		//计算距离和输出的模拟电压
		uint16_t F_value = TMR_2653_Value[F_Cont];
		vol_max_f = ((F_value * 3.1f) / 4096.0f) + 0.02;
		gs = (vol_max_f - 1.55 ) / 0.00496;
		
		if(F_Cont == 4)
		{
			//基准
			if (!h_range_1_init) 
			{
					h_range_1 = (gs / 34);
					h_range_1_init = 1;
			}
			h_range = (gs / 34) - h_range_1;
		}
		else if(F_Cont == 3)
		{
			h_range = (13 + (gs /34 )) - h_range_1;
		}
		else if (F_Cont == 2)
		{
			h_range = (26 + (gs /34 )) - h_range_1;
		}
		else if (F_Cont == 1)
		{
			h_range = (39 + (gs /34 )) - h_range_1;
		}
		else if (F_Cont == 0 )
		{
			h_range = (52 + (gs /34 )) - h_range_1;
		}
		
		if(h_range <= 51)
		{
			vout = 0.54 + (0.07863 * h_range);
		}
		else
		{
			h_range = 51;
			vout = 0.54 + (0.07863 * h_range);
		}
		
//		char buffer[50];
//		sprintf(buffer, "F_Cont: %d, F_value:%d, vol_max_f:%f, gs_h:%f, h_range_1:%f, h_range:%f, vout:%f\r\n", F_Cont, F_value, vol_max_f, gs, h_range_1,h_range, vout);
//		u8 len = strlen(buffer);

//		for (u8 j = 0; j < len; j++) {
//				USART_SendData(USART1, buffer[j]);
//				while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
//		}
//		
//    uint16_t dac_value = (uint16_t)((vout / 3.3f) * 4095);
//    DA_OUTPUT(dac_value);
}

//调用 Adc_Scan 获取ADC数据，并根据参考值和修正系数计算最终值
void TMR_Compute(void)
{
	u8 i=0,t=0;
	Adc_Scan();
	for(i=0;i<S_NUM;i++)
	{
		TMR_Compute_Value[i] = ( TMR_2653_Value[i] - TMR_REF[i] ) * TMR_XI_SHU[i] / 1000; //计算修正后的值
		
		char buffer[50];
		sprintf(buffer,"TMR_XI_SHU[%d]: %d\r\n", i, TMR_XI_SHU[i]);
		u8 len =strlen(buffer);
		
		for(u8 j = 0; j < len; j++)
		{
				USART_SendData(USART1,buffer[j]);
				while(USART_GetFlagStatus(USART1,USART_FLAG_TC) == RESET);
		}
	}           
}

//从Flash存储器中读取数据
void FlashDataRead(u32 addr,u16 *flashbuf,u16 flashlen)
{
	u16 i=0;
	for (i=0; i<flashlen; i++)
	{
		flashbuf[i] = (*(volatile uint16_t*) (addr + (i<<1) ) );
	}
}

u16 num_min;
u16 num_max;
u16 S_Cont=0;
int16_t Angle;

//根据ADC数据计算位置
void Adc_Weizhi_Scan(void) // 256us
{
	u8 i=0; //定义循环变量
	int16_t adc_min=20000; //初始化最小值变量
	int16_t adc_max=-20000; //初始化最大值变量

	//遍历查找最大最小值
	for(i=0;i<S_NUM;i++)
	{
		//如果当前值小于最小值，则更新最小值
		if( TMR_Compute_Value[i] < adc_min )
		{
			adc_min = TMR_Compute_Value[i] ; //找到最小值
			num_min=i; //记录最小值索引
		}
		//如果当前值大于最大值，则更新最大值
		if( TMR_Compute_Value[i] > adc_max )
		{
			adc_max = TMR_Compute_Value[i] ; //找到最大值
			num_max=i;
		}
	}
	
	//判断最大值和最小值是否超出阈值范围
	if((TMR_Compute_Value[num_min]<-1000)||(TMR_Compute_Value[num_max]>1000)) //阈值3
	{
		//如果最小值索引小于最大值索引
		if( num_min < num_max )
		{
			//判断最小值是否小于-1000
			if(TMR_Compute_Value[num_min]<(0-1000))  //阈值1
			{
				//如果最小值索引为0
				if(num_min==0)
				{
					//判断第一个值是否小于-1500
					if(TMR_Compute_Value[1]<(0-1500))  //阈值2  值大一点好，大于上述阈值，就是TMR_Compute_Value[0]在最小值是的TMR_Compute_Value[1]的值
					{
						S_Cont=0;
						//角度为第0个值
						Angle=TMR_Compute_Value[S_Cont];
					}
					else
					{
						//异常
						S_Cont=0XFFDD;    // 浮子考经左边（0mm），在检测区间外
//						S_Cont=0;
//						Angle=TMR_2653_Linear[0];
					}
				}
				//最小值索引为1
				else if(num_min==1)
				{
					S_Cont=0;
					//角度为第0个值
					Angle=TMR_Compute_Value[S_Cont];
				}
			}
			//判断最大值是否大于1000
			else if(TMR_Compute_Value[num_max]>1000)  //阈值4
			{
				//如果最大值索引为S_NUM-1 
				if(num_max==(S_NUM-1))
				{
					//判断倒数第二个值是否大于1500
					if(TMR_Compute_Value[S_NUM-2]>1500)  //阈值5  值大一点好，大于上述阈值，就是TMR_Compute_Value[S_NUM-1]在最大值是的TMR_Compute_Value[S_NUM-2]的值
					{
						//设置状态为 S_NUM-1
						S_Cont=S_NUM-1;
						//角度为最后一个值
						Angle=TMR_Compute_Value[S_Cont];
					}
					else
					{
						S_Cont=0XFFBB;    // 浮子考经右边（S_NUM*8mm），在检测区间外
//						S_Cont=S_NUM-1;
//						Angle=TMR_2653_Linear[2*S_Cont-1];
					}
				}
				//如果最大值索引为 S_NUM-2
				else if(num_max==(S_NUM-2))
				{
					//设置状态为 S_NUM-1
					S_Cont=S_NUM-1;
					Angle=TMR_Compute_Value[S_Cont];
				}
			}
		}
		else
		{
			//如果最小值和最大值索引相差 1
			if( ( num_min - num_max ) == 1)
			{
					//比较最小值和最大值的绝对值
					if((0-TMR_Compute_Value[num_min])<=TMR_Compute_Value[num_max])  
					{
						S_Cont=num_min;
						Angle=TMR_Compute_Value[S_Cont];
					}
					else
					{
						S_Cont=num_max;
						Angle=TMR_Compute_Value[S_Cont];
					}
			}
			//如果最小值索引和最大值索引相差 2
			else if( ( num_min - num_max ) == 2)
			{
						//设置状态为两者的平均索引
						S_Cont=( num_min + num_max )/2;
						Angle=TMR_Compute_Value[S_Cont];
			}
			//如果最小值索引和最大值索引相差 3
			else if( ( num_min - num_max ) == 3)
			{
					//比较最小值前一个值的绝对值和最大值后一个值的绝对值
					if((0-TMR_Compute_Value[num_min-1])<=TMR_Compute_Value[num_max+1]) 
					{
						S_Cont=num_min-1;
						Angle=TMR_Compute_Value[S_Cont];
					}
					else
					{
						S_Cont=num_max+1;
						Angle=TMR_Compute_Value[S_Cont];
					}
			}
			//如果最小值索引和最大值索引相差 4 
			else if( ( num_min - num_max ) == 4)
			{
						//设置状态为两者的平均索引
						S_Cont=( num_min + num_max )/2;
						Angle=TMR_Compute_Value[S_Cont];
			}			
		}	
		i=0;
	}
	
	//如果最大值和最小值没有超出阈值范围
	else
	{
		S_Cont=0XFFFF;   // 不在范围内
	}
	i=0;
}


//		if( num_min < num_max )
//		{
//			if(TMR_Compute_Value[num_min]<(0-1000))  //阈值1
//			{
//				if(num_min==0)
//				{
//					if(TMR_Compute_Value[1]>(0-1500))  //阈值2
//					{
//						S_Cont=0;
//						Angle=-2500;
//					}
//					else
//					{
//						S_Cont=0;
//						Angle=TMR_Compute_Value[S_Cont];
//					}
//				}
//				else if(num_min==1)
//				{
//					S_Cont=0;
//					Angle=TMR_Compute_Value[S_Cont];
//				}
//			}
//			else if(TMR_Compute_Value[num_max]>1000)  //阈值4
//			{
//				if(num_max==(S_NUM-1))
//				{
//					if(TMR_Compute_Value[S_NUM-2]<1500)  //阈值5
//					{
//						S_Cont=S_NUM-1;
//						Angle=2500;
//					}
//					else
//					{
//						S_Cont=S_NUM-1;
//						Angle=TMR_Compute_Value[S_Cont];
//					}
//				}
//				else if(num_max==(S_NUM-2))
//				{
//					S_Cont=S_NUM-1;
//					Angle=TMR_Compute_Value[S_Cont];
//				}
//			}

