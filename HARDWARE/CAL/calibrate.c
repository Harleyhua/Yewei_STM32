#include "calibrate.h"
#include "delay.h"
#include "adc.h"
#include "usart.h"	
#include "led.h"
#include "stmflash.h"

//根据输入的校准系数cad和当前传感器位置索引 S_Cont 计算位置值
int32_t Postion_value(u32 cab)                 //CRC16  ?? ????  ????
{
	int32_t Temp1,Temp2;
	int32_t Temp4,Temp5,Temp6;
	float temp3;
	temp3=cab*1.0f/50000.0f;
	if( S_Cont <= 256 )
	{
		Temp1=TMR_Compute_Value[S_Cont];
		Temp4=S_PH*1000*Temp1/Linear_PH;
		Temp5=U_temp[S_Cont]*1.0f + Temp4*1.0f;
	}
	Temp6=(temp3*1.0f)*(Temp5*1.0f);
	return Temp6;
}

//初始化通信，接收RS485指令，并根据指令执行不同的校准任务
void ModuleParaCalib(void)
{
	u8 i,ct;
	u8 Answer[5]={0};
	float value1,value2,value3;
	float CalFullScale;
	
	Answer[0] = SlaveDeviceAddr; Answer[1] = 0X45;  Answer[2] = 0X45;  Answer[3] = 0X0D; Answer[4] = 0X0A;
	RS485ModbusSendBata(Answer,5);
	RS485ClearProgram();
	while(1)
	{
		if(USART_RX_STA&0x8000)
		{	
			//初始化最大值和最小值
			if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X42))  // 读取峰峰值及基准值，用于归一化
			{	
				for(i=0;i<S_NUM;i++)
				{
					TMR_2653_MAX[i]=0X0000;
					TMR_2653_MIN[i]=0XFFFF;
				}
				RS485ClearProgram();
				RS485ModbusSendBata(Answer,5);
				
				//获取ADC数据并更新最大值和最小值
				while(1)
				{
					Adc_Scan();
					Adc_Max_Min();
					if(USART_RX_STA&0x8000)
					{
						if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X41))
						{
							RS485ClearProgram();
							break;
						}
						RS485ClearProgram();
					}
				}
				
				//计算修正系数和参考值
				for(i=0;i<S_NUM;i++)
				{	
					TMR_XI_SHU[i] = 1000 * 5000/(TMR_2653_MAX[i]-TMR_2653_MIN[i]);
					TMR_REF[i] = ( TMR_2653_MAX[i] + TMR_2653_MIN[i] ) / 2;
				}
				Flash_wWords(FLASH_Label_ADDR1,(u16*)TMR_REF,S_NUM);
				Flash_wWords(FLASH_Label_ADDR2,(u16*)TMR_XI_SHU,S_NUM);
				RS485ModbusSendBata(Answer,5);
				i=0;
			}

			//计算每个区段的偏移值
			if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X44))   // 读取每个芯片在量程上的偏移值，调制模组的线性连贯性。
			{	
				FlashDataRead(FLASH_Label_ADDR1,TMR_REF,S_NUM);
				FlashDataRead(FLASH_Label_ADDR2,TMR_XI_SHU,S_NUM);
				
				for(i=0;i<S_NUM;i++) { U_temp[i] = (S_PH+2)*1000 * i; postion[i]=0 ; }	
				ct=1;	
				RS485ModbusSendBata(Answer,5);				
				while(ct)
				{
					value1=0;
					value2=0;
					value3=0;
					
					TMR_Compute();	
					Adc_Weizhi_Scan();	
					if( S_Cont == ct )
					{
							S_Cont=ct;
							Angle=TMR_Compute_Value[S_Cont];
							value1=Postion_value(50000)*1.0f/1000.0f;
						
							S_Cont=ct-1;
							Angle=TMR_Compute_Value[S_Cont];
							value2=Postion_value(50000)*1.0f/1000.0f;
							
							value3 = value1 - value2;
						
							postion[ct] = postion[ct-1] + 1000*value3;
						
							ct++;
					}
					if( ct >= S_NUM )
						ct=0;							
				}	
	
				Flash_wWords(FLASH_Label_ADDR4,(u16*)postion,S_NUM);

				for(i=0;i<S_NUM;i++) { U_temp[i] = (S_PH+2)*1000 * i; U_temp[i]=U_temp[i]-postion[i]; }
				RS485ModbusSendBata(Answer,5);
				i=0;
			}		
			
			//计算比例系数
			if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X45))   //标定整体检测量程上的，量程系数。
			{	
				ct=1;
				value1=0;
				value2=0;
				value3=0;	
				CalFullScale = ModuleFullScale*1.0f/65536-1.0f*S_PH;
				
				FlashDataRead(FLASH_Label_ADDR1,TMR_REF,S_NUM);
				FlashDataRead(FLASH_Label_ADDR2,TMR_XI_SHU,S_NUM);
				
				FlashDataRead(FLASH_Label_ADDR4,postion,S_NUM);
				
				for(i=0;i<S_NUM;i++) { U_temp[i] = (S_PH+2)*1000 * i; U_temp[i]=U_temp[i]-postion[i]; }
				S_Cont = S_NUM-1 ;
				TMR_Compute_Value[S_Cont]=0;
				value2=Postion_value(50000)*1.0f/1000;	
				FsCoefficient = 50000 * CalFullScale / value2;
				if((FsCoefficient<=65000)&&(FsCoefficient>=40000))
						FsCoefficient=FsCoefficient;
				else 
						FsCoefficient=50000;
				ModbusReadRegister[0]=0X0000;
				ModbusReadRegister[1]=0X0000;
				ModbusReadRegister[39] = FsCoefficient;
				ModbusReadRegister[41] = 0X01;
				Flash_wWords(Flash_ModbusRead_Addr,(u16*)ModbusReadRegister,ReadRegisterLen);
				RS485ModbusSendBata(Answer,5);
				RS485ClearProgram();

				i=0;
			}		

			//退出校准模式
			if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X54))    //退出标定
			{
				
				RS485ClearProgram();
				RS485ModbusSendBata(Answer,5);
				break;
			}
			RS485ClearProgram();
		}
		delay_ms(10);
	}
}


//			if((USART_RX_BUF[0]==SlaveDeviceAddr)&&(USART_RX_BUF[1]==0X41)&&(USART_RX_BUF[2]==0X43))  // 读取每个芯片的线性上下线值，用于计算磁铁在对应芯片处的偏移值。
//			{
//				FlashDataRead(FLASH_Label_ADDR1,TMR_REF,S_NUM);
//				FlashDataRead(FLASH_Label_ADDR2,TMR_XI_SHU,S_NUM);
//				for(i=0;i<2*S_NUM;i++)
//				{
//					TMR_2653_Linear_Flash[i] = 0;
//				}
//				ct=1;	
//				RS485ModbusSendBata(Answer,5);				
//				while(ct)
//				{
//					TMR_Compute();	
//					Adc_Weizhi_Scan();	
//					if( S_Cont == ct )
//					{
//							TMR_2653_Linear_Flash[2*ct-1] = TMR_Compute_Value[ct-1]+10000;
//							TMR_2653_Linear_Flash[2*ct]   = TMR_Compute_Value[ct]+10000;
//							ct++;
//					}
//					if( ct >= S_NUM )
//						ct=0;							
//				}
//				TMR_2653_Linear_Flash[0]   =   TMR_2653_Linear_Flash[0+2];
//				TMR_2653_Linear_Flash[2*S_NUM-1]   = TMR_2653_Linear_Flash[2*S_NUM-1-2];		
//				
//				Flash_wWords(FLASH_Label_ADDR3,(u16*)TMR_2653_Linear_Flash,2*S_NUM);
//				for(i=0;i<2*S_NUM;i++)
//				{
//					TMR_2653_Linear[i]=TMR_2653_Linear_Flash[i]-10000;
//				}
//				RS485ModbusSendBata(Answer,5);
//				i=0;
//			}
//			


//				TMR_Compute();	
//					Adc_Weizhi_Scan();	
//					if( ( S_Cont == 1 ) && ( ct==1 ) )
//					{
//							Angle=TMR_Compute_Value[S_Cont];
//							value1=Postion_value(50000)*1.0f/1000;	
//							ct++;
//					}
//					else if( ( S_Cont == ( S_NUM-1 ) ) && ( ct==2 ) )
//					{
//							Angle=TMR_Compute_Value[S_Cont];
//							value2=Postion_value(50000)*1.0f/1000;	

//							if(value2>=value1)
//									value3 = value2 - value1 ;
//							else
//									value3 = value1 - value2 ;
//							FsCoefficient = 50000 * CalFullScale / value3;
//							if((FsCoefficient<=65000)&&(FsCoefficient>=40000))
//									FsCoefficient=FsCoefficient;
//							else 
//									FsCoefficient=50000;
//							ModbusReadRegister[0]=0X0000;
//							ModbusReadRegister[1]=0X0000;
//							ModbusReadRegister[39] = FsCoefficient;
//							ModbusReadRegister[41] = 0X01;
//							Flash_wWords(Flash_ModbusRead_Addr,(u16*)ModbusReadRegister,ReadRegisterLen);
//							RS485ModbusSendBata(Answer,5);
//							RS485ClearProgram();
//							ct=0;
//							break;						
//					}			