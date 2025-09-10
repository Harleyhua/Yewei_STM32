#include <stdarg.h>
#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "usart.h"	 
#include "adc.h"
#include "cordic.h"
#include "dma.h"
#include "stmflash.h"
#include "math.h"
#include "crc.h"
#include "calibrate.h"
#include "setpin.h"
#include "delay_my.h"
#include "tlc5615.h"

//int main(void)
//{
//	
//	u16 i=0;
//	//实时位置信息
//	u32 RealTimePosition=0;
//	float RealPosition=0; 
//	//失败相应数据
//	u8 FailAnswer[6]={0};

//	delay_init();	//延时函数
//	NVIC_Configuration(); 	//中断函数
//	
//	//引脚配置
//	PB_Init();
// 	LED_Init();
// 	SMG_Init();	
//	
//	//adc 数据采集
// 	Adc_Init();
//	

////	DMA_Cmd(DMA1_Channel1, ENABLE);
//	
//	//使用modbus协议
//	ModbusInit();
//	
//	//读取参考数据
//	FlashDataRead(FLASH_Label_ADDR1,TMR_REF,S_NUM);
//	//读取系数数据
//	FlashDataRead(FLASH_Label_ADDR2,TMR_XI_SHU,S_NUM);
////	FlashDataRead(FLASH_Label_ADDR3,TMR_2653_Linear_Flash,2*S_NUM);
////	for(i=0;i<2*S_NUM;i++)
////	{
////		TMR_2653_Linear[i]=TMR_2653_Linear_Flash[i]-10000;
////	}
////	

//	//初始化位置和电压数据
//	for(i=0;i<S_NUM;i++) 
//	{
//		//计算电压值
//		U_temp[i] = (S_PH+2)*1000 * i; 
//		//初始化位置数组
//		postion[i]=0 ; 
//	}
//	//读取位置数据
//	FlashDataRead(FLASH_Label_ADDR4,postion,S_NUM);
//	
//	//根据位置数据调整电压数组
//	if(postion[0]==0X00)
//	{
//		for(i=1;i<S_NUM;i++)
//		{
//				U_temp[i]=U_temp[i]-postion[i];
//		}
//	}
//	
//	//初始化失败响应数据
//	FailAnswer[0] = SlaveDeviceAddr; 	
//	FailAnswer[1] = 0XFF;  
//	FailAnswer[2] = 0XFF;  						
//	FailAnswer[3] = 0XFF; 
//	FailAnswer[4] = 0XFF;							
//	FailAnswer[5] = 0XFF;	
//	

//	while(1)
//	{	
//		//更新通道最大最小值
//		TMR_Compute();	
//		
//		//根据ADC数据计算位置
//		Adc_Weizhi_Scan();
//		
//		//根据S_Cont的值处理位置信息
//		if(S_Cont<=256)
//		{
//				//计算实际位置
//				RealPosition = Postion_value(FsCoefficient)*1.0f/1000;
//		// 		RealPosition = RealPosition - ZeroDriftNum;	
//				//根据标志位调整位置信息
//				if( FlipFlopSign == 0 )
//					RealPosition = FullScale * 1.0f - RealPosition;
//				if( FlipFlopSign == 1 )
//					RealPosition = RealPosition;
//				
//				//减去零漂
//				RealPosition = RealPosition - ZeroDriftNum;
//				
//				//将位置信息转换为modbus格式
//				if(RealPosition<0)
//				{
//					RealTimePosition=(0-RealPosition)*1.0f*65536;
//					RealTimePosition=RealTimePosition|0X80000000;
//				}
//				else
//				{
//					RealTimePosition=RealPosition*1.0f*65536;
//					RealTimePosition=RealTimePosition&0X7FFFFFFF;
//				}
//				ModbusReadRegister[0]=(RealTimePosition>>16)&0X0000FFFF;
//				ModbusReadRegister[1]=RealTimePosition&0X0000FFFF;
//				i=0;
//		}
//		else
//		{
//			//处理异常情况
//			if(S_Cont==0XFFDD)
//				RealPosition = -10000;
//			else if (S_Cont==0XFFBB)
//				RealPosition = 10000;
//			else
//				RealPosition = 30000;

//			//将位置信息转换为modbus格式
//			if(RealPosition<0)
//			{
//				RealTimePosition=(0-RealPosition)*1.0f*65536;
//				RealTimePosition=RealTimePosition|0X80000000;
//			}
//			else
//			{
//				RealTimePosition=RealPosition*1.0f*65536;
//				RealTimePosition=RealTimePosition&0X7FFFFFFF;
//			}
//			ModbusReadRegister[0]=(RealTimePosition>>16)&0X0000FFFF;
//			ModbusReadRegister[1]=RealTimePosition&0X0000FFFF;	
//			i=0;
//		}
//		i=0;
//		//调用modbus处理函数
//		ModbusHandle();	
//		i=0;
//	}
//}
//uint8_t current_index = 0;

int main(void)
{
    u16 adc_value;
    float voltage;
	  char buffer[50];
    u8 len;
	
		uart_init(9600,0x0000);

    Adc_Init();
		//delay_init();
		delay_my_init();
		OutputPins_Init();
	
		GPIO_init(GPIOB, CS_Pin | CLK_Pin | DIN_Pin, GPIO_Mode_Out_PP);
	
		while(1)
		{		
			Adc_Scan();
			Check_Max_Min();
			
			char buffer[50];
			sprintf(buffer, "vol_max_a:%f,vol_min_a:%f,F_Cont: %d, F_value:%d, vol_max_f:%f, gs_h:%f,h_range_1:%f, h_range:%f, vout:%f\r\n", vol_max_a,vol_min_a,F_Cont, F_value, vol_max_f, gs, h_range_1,h_range, vout);
			u8 len = strlen(buffer);

			for (u8 j = 0; j < len; j++) {
					USART_SendData(USART1, buffer[j]);
					while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
			}
			
			uint16_t dac_value = (uint16_t)((vout / 3.3f) * 4095);
			DA_OUTPUT(dac_value);
		}
}


