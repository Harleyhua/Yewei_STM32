#include "sys.h"
#include "usart.h"	
#include "led.h"
#include "delay.h"
#include "stmflash.h"
#include "crc.h"
#include "calibrate.h"
 
#if EN_USART1_RX   //如果使能了接收
u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
u8 ReceiveState=0;
u16 USART_RX_STA=0;       //接收状态标记	  

// bound 标准波特率。parity 奇偶校验：0x0000无校验，0x0400 偶校验，0x0600 奇校验。
void uart_init(u32 bound,u16 parity)
{
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
		USART_InitTypeDef USART_InitStructure;
		NVIC_InitTypeDef NVIC_InitStructure;
	 
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA, ENABLE);	//使能USART1，GPIOA时钟
		USART_DeInit(USART1);  //复位串口1
		
		//USART1_TX   PA.9
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //PA.9
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
    GPIO_Init(GPIOA, &GPIO_InitStructure); //初始化PA9
   
    //USART1_RX	  PA.10
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
    GPIO_Init(GPIOA, &GPIO_InitStructure);  //初始化PA10


   //USART 初始化设置

		USART_InitStructure.USART_BaudRate = bound;//一般设置为9600;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
		USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
		USART_InitStructure.USART_Parity = parity;//无奇偶校验位
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

    USART_Init(USART1, &USART_InitStructure); //初始化串口
	#if EN_USART1_RX		  //如果使能了接收  
   //Usart1 NVIC 配置
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=3 ;//抢占优先级3
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;		//子优先级3
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
		NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
   
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启中断
		USART_ITConfig(USART1, USART_IT_IDLE, ENABLE);//开启中断
	#endif
	
    USART_Cmd(USART1, ENABLE);                    //使能串口 

}
void USART1_IRQHandler(void)                	//串口1中断服务程序
{
			u8 res1=0,res2=0;
			if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
			{
				USART_ClearITPendingBit(USART1, USART_IT_RXNE); 
				USART_RX_BUF[ReceiveState&0X3FFF]=USART_ReceiveData(USART1); 
				ReceiveState++;
			}
			else if((USART_GetITStatus(USART1, USART_IT_IDLE) != RESET))
			{
					res1=USART1->SR;
					res2=USART1->DR;
				  res1=USART_ReceiveData(USART1);
					USART_RX_STA=0x8000+ReceiveState;
					ReceiveState = 0;					
//					RS485_TXEN=1;
			}	
} 

#endif	

u16  SlaveDeviceAddr=0;
u16  ModbusReadRegister[ReadRegisterLen]={0};
u16  ModbusWriteRegister[WriteRegisterLen]={0};
u32  FullScale=0;
u32  ZeroDrift=0;
u16  StepDistance=0;
u16  FsCoefficient=0;
u16 FlipFlopSign=0;
float ZeroDriftNum=0;
void RS485ClearProgram(void)
{
	u16 ModbusDataLen=0;
	ModbusDataLen=USART_RX_STA&0X7FFF;
	UartClearBuffer(ModbusDataLen);
	USART_RX_STA=0;
	ReceiveState=0;
	RS485_TXEN=0;
}
void UartClearBuffer(u16 rxlen)
{
	u8 i;
	for(i=0;i<rxlen;i++)
	{	
		USART_RX_BUF[i]=0;
	}
}
void ModbusInit(void)
{
	u16 i=0;
	u32 ModbusBound=0;
	
	for(i=0;i<ReadRegisterLen;i++)
				ModbusReadRegister[i]=0;
	
	for (i=0; i<ReadRegisterLen; i++)
	{
			ModbusReadRegister[i] = (*(volatile uint16_t*) (Flash_ModbusRead_Addr + (i<<1) ) );
	}
	
	if(ModbusReadRegister[ReadRegisterLen-1]==0X01)
	{
		ModbusReadRegister[0]=0;
		ModbusReadRegister[1]=0;
		ModbusReadRegister[6]=0;
	}
	else
			ModbusDefSet();
  ModbusWriteRegister[1] = ModbusReadRegister[21];
  ModbusWriteRegister[2] = ModbusReadRegister[22];
	ModbusWriteRegister[3] = ModbusReadRegister[23];
	ModbusWriteRegister[4] = ModbusReadRegister[24];
	ModbusWriteRegister[5] = ModbusReadRegister[25];
	ModbusWriteRegister[6] = ModbusReadRegister[20];
	ModbusWriteRegister[18] = ModbusReadRegister[38];
	ModbusWriteRegister[19] = ModbusReadRegister[39];
	
	if(ModbusReadRegister[21]==0X0000) FlipFlopSign = 0;
	else if(ModbusReadRegister[21]==0XFFFF) FlipFlopSign = 1;
	
	SlaveDeviceAddr = ModbusReadRegister[22];
	FullScale = ModuleFullScale/65536;
// 	FullScale = (((ModbusReadRegister[14]<<16)&0XFFFF0000) + ModbusReadRegister[15])/65536;
	ZeroDrift = ((ModbusReadRegister[24]<<16)&0XFFFF0000) + ModbusReadRegister[25];
	
	if(ZeroDrift&0x80000000) 
	{
		ZeroDrift=ZeroDrift&0x7FFFFFFF;
		ZeroDriftNum=(0.0f-ZeroDrift*1.0f)*1.0f/65536.0f;
	}
	else
	{
		ZeroDrift=ZeroDrift&0x7FFFFFFF;
		ZeroDriftNum=ZeroDrift*1.0f/65536.0f;
	}
	
	if(ModbusReadRegister[23]==1) 				ModbusBound=2400;
	else if(ModbusReadRegister[23]==2) 	  ModbusBound=4800;
	else if(ModbusReadRegister[23]==4) 	  ModbusBound=9600;
	else if(ModbusReadRegister[23]==8) 	  ModbusBound=19200;
	else if(ModbusReadRegister[23]==16) 	ModbusBound=38400;
	else if(ModbusReadRegister[23]==28) 	ModbusBound=57600;
	else if(ModbusReadRegister[23]==32) 	ModbusBound=115200;
	else ModbusBound=115200;
	
	uart_init(ModbusBound,ModbusReadRegister[20]);
// 	while((USART1->SR&0X40)==0);//等待发送结束
// 	while((USART1->SR&0X40)==0);//等待发送结束
// 	uart_init(ModbusBound,0X0000);
	StepDistance = ModbusReadRegister[38];
	FsCoefficient = ModbusReadRegister[39];
}
void ModbusHandle(void)
{
	u16 ModbusDataLen=0;
	u16 CRC_value=0;
	u16 CRC_value_L=0,CRC_value_H=0;
	if(USART_RX_STA&0x8000)
	{
			ModbusDataLen=USART_RX_STA&0X7FFF;
		
			if((ModbusDataLen>=64)||(ModbusDataLen<=3))
			{
				ModbusDataLen=64;
				UartClearBuffer(ModbusDataLen);
				USART_RX_STA=0;
				ReceiveState=0;
				RS485_TXEN=0;
				return;
			}
			// 地址校验
			if(USART_RX_BUF[0]!=SlaveDeviceAddr)
			{
				UartClearBuffer(ModbusDataLen);
				USART_RX_STA=0;
				ReceiveState=0;
				RS485_TXEN=0;
				return;
			}
			// CRC检验
			CRC_value=mc_check_crc16(USART_RX_BUF,ModbusDataLen-2);    //CRC16 低8位在前，高8位在后
			CRC_value_H=0XFF&CRC_value;
			CRC_value_L=(CRC_value>>8)&0XFF;
			if((CRC_value_L!=USART_RX_BUF[ModbusDataLen-2])||(CRC_value_H!=USART_RX_BUF[ModbusDataLen-1]))
			{
				UartClearBuffer(ModbusDataLen);
				USART_RX_STA=0;
				ReceiveState=0;
				RS485_TXEN=0;
				return;
			}
			// 判断 读, 取, 标定, 3种指令
			switch(USART_RX_BUF[1])
			{
				case ModbusReadOrder :  
          {   
            ModbusReadHandle();  
						UartClearBuffer(ModbusDataLen);
						USART_RX_STA=0;
						ReceiveState=0;
						RS485_TXEN=0;
          }break;
				case ModbusWriteOrder : 
					{   
						ModbusWriteHandle(); 
						ModbusInit();
						UartClearBuffer(ModbusDataLen);
						USART_RX_STA=0;
						ReceiveState=0;
						RS485_TXEN=0;
					}break;
				case ModuleCalOrder : 
					{                            
						ModuleParaCalib();
						ModbusInit();
						UartClearBuffer(ModbusDataLen);
						USART_RX_STA=0;
						ReceiveState=0;
						RS485_TXEN=0;
					}break;
		// 		default :   {   ModbusErrorHandle();     }break;
			}
			UartClearBuffer(ModbusDataLen);
			USART_RX_STA=0;
			ReceiveState=0;
			RS485_TXEN=0;
	}
}
void ModbusReadHandle(void)
{
		u8  i=0,RegisterNumLen=0,SendLen=0;
		u16 RegisterAddr=0;
		u8  ModbusSendBuf[100]={0};
		u16 CRC_value=0;
		
		RegisterAddr = ( (USART_RX_BUF[2]<<8) & 0XFF00 )+( USART_RX_BUF[3] & 0X00FF );
		RegisterNumLen  = ( (USART_RX_BUF[4]<<8) & 0XFF00 )+( USART_RX_BUF[5] & 0X00FF );

		if(RegisterAddr>=42)
			RegisterAddr=41;
		if((RegisterAddr+RegisterNumLen)>=42)
			RegisterNumLen=41-RegisterAddr;

		SendLen=5+RegisterNumLen*2;

		ModbusSendBuf[0]=SlaveDeviceAddr;
		ModbusSendBuf[1]=ModbusReadOrder;
		ModbusSendBuf[2]=2*RegisterNumLen;
		for(i=0;i<RegisterNumLen;i++)
		{
			ModbusSendBuf[i*2+3] = ( ModbusReadRegister[RegisterAddr+i]>>8 ) & 0X00FF;
			ModbusSendBuf[i*2+4] =  ModbusReadRegister[RegisterAddr+i] & 0X00FF;
		}
		CRC_value=mc_check_crc16(ModbusSendBuf,SendLen-2);  
		ModbusSendBuf[SendLen-2]=(CRC_value>>8)&0XFF;
		ModbusSendBuf[SendLen-1]=0XFF&CRC_value;
		
 		RS485_TXEN=1;
		delay_us(10);
		for(i=0;i<SendLen;i++)
		{ 
				USART1->DR=ModbusSendBuf[i];
				while((USART1->SR&0X40)==0);//等待发送结束
		}
		RS485_TXEN=0;
		
}
void ModbusWriteHandle(void)
{
		u8  i=0,RegisterNumLen=0,SendLen=0;
		u16 RegisterAddr=0;
		u16 ModbusDataLen=0;
		u8  ModbusSendBuf[16]={0};
		u16 CRC_value=0;
		ModbusDataLen=USART_RX_STA&0X7FFF;
		RegisterAddr = ( (USART_RX_BUF[2]<<8) & 0XFF00 )+( USART_RX_BUF[3] & 0X00FF );
		RegisterNumLen  = ( (USART_RX_BUF[4]<<8) & 0XFF00 )+( USART_RX_BUF[5] & 0X00FF );

		if(RegisterAddr>=42)
			RegisterAddr=41;
		if((RegisterAddr+RegisterNumLen)>=42)
			RegisterNumLen=41-RegisterAddr;

		if(ModbusDataLen!=(9+RegisterNumLen*2))  return; 
		
		SendLen=8;
		for(i=0;i<RegisterNumLen;i++)
		{
			ModbusWriteRegister[RegisterAddr+i] = ( (USART_RX_BUF[7+2*i]<<8) & 0XFF00 )+( USART_RX_BUF[8+2*i] & 0X00FF );
		}
		if(ModbusWriteRegister[0]==0XFFFF)
		{
				ModbusDefSet();
				Flash_wWords(Flash_ModbusRead_Addr,(u16*)ModbusReadRegister,ReadRegisterLen);
		}
		else
		{
// 				for(i=0;i<ReadRegisterLen;i++)
// 						ModbusReadRegister[i]=0;
				ModbusReadRegister[0]=0X0000;
				ModbusReadRegister[1]=0X0000;
				ModbusReadRegister[14]=( ModuleFullScale>>16 ) & 0X0000FFFF;
				ModbusReadRegister[15]= ModuleFullScale &0X0000FFFF;
				if( ( ModbusWriteRegister[1] == 0X0000 ) || ( ModbusWriteRegister[1] == 0XFFFF ) )
				{
						ModbusWriteRegister[1]=ModbusWriteRegister[1];
						ModbusReadRegister[21] = ModbusWriteRegister[1];
				}
				else
				{
						ModbusWriteRegister[1] = 0XFFFF;
						ModbusReadRegister[21] = ModbusWriteRegister[1];
				}
				if( ( ModbusWriteRegister[2] >= 1) && ( ModbusWriteRegister[2] <= 255 ) )
				{
						ModbusWriteRegister[2] = ModbusWriteRegister[2];
						ModbusReadRegister[22] = ModbusWriteRegister[2];
				}
				else
				{
						ModbusWriteRegister[2]=0X01;
						ModbusReadRegister[22] = ModbusWriteRegister[2];
				}
				if(ModbusWriteRegister[3]==1) 				ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==2) 	  ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==4) 	  ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==8) 	  ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==16) 	ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==28) 	ModbusReadRegister[23]=ModbusWriteRegister[3];
				else if(ModbusWriteRegister[3]==32) 	ModbusReadRegister[23]=ModbusWriteRegister[3];
				else 
				{
						ModbusWriteRegister[3]=32;
						ModbusReadRegister[23]=ModbusWriteRegister[3];
				};
				ModbusReadRegister[24] = ModbusWriteRegister[4];
				ModbusReadRegister[25] = ModbusWriteRegister[5];
				if( (ModbusWriteRegister[6]==0X0000) || (ModbusWriteRegister[6]==0X0400) || (ModbusWriteRegister[6]==0X0600) )
				{
					ModbusWriteRegister[6] = ModbusWriteRegister[6];
					ModbusReadRegister[20] = ModbusWriteRegister[6];
				}
				else
				{
					ModbusWriteRegister[6] = 0X0000;
					ModbusReadRegister[20] = ModbusWriteRegister[6];
				}	
				if( (ModbusWriteRegister[18]>=1)  && (ModbusWriteRegister[18]<=20) )
				{
					ModbusWriteRegister[18] = ModbusWriteRegister[18];
					ModbusReadRegister[38] = ModbusWriteRegister[18];
				}
				else
				{
					ModbusWriteRegister[18] = 1;
					ModbusReadRegister[38] = ModbusWriteRegister[18];
				}
// 				ModbusReadRegister[39] = ModbusWriteRegister[19];
				ModbusReadRegister[ReadRegisterLen-1] = 0X01;
				
				Flash_wWords(Flash_ModbusRead_Addr,(u16*)ModbusReadRegister,ReadRegisterLen);
		}
		ModbusSendBuf[0]=SlaveDeviceAddr;
		ModbusSendBuf[1]=ModbusWriteOrder;
		ModbusSendBuf[2]=USART_RX_BUF[2];
		ModbusSendBuf[3]=USART_RX_BUF[3];
		ModbusSendBuf[4]=USART_RX_BUF[4];
		ModbusSendBuf[5]=USART_RX_BUF[5];
		CRC_value=mc_check_crc16(USART_RX_BUF,SendLen-2);  
		ModbusSendBuf[SendLen-1]=0XFF&CRC_value;
		ModbusSendBuf[SendLen-2]=(CRC_value>>8)&0XFF;
		
		RS485_TXEN=1;
		delay_us(500);
		for(i=0;i<SendLen;i++)
		{ 
				USART1->DR=ModbusSendBuf[i];
				while((USART1->SR&0X40)==0);//等待发送结束
		}
		RS485_TXEN=0;
}
void ModbusErrorHandle(void)
{
		u16 ModbusDataLen=0;
		u8 i=0;
		ModbusDataLen=USART_RX_STA&0X7FFF;
		RS485_TXEN=1;
		delay_us(500);	
		for(i=0;i<ModbusDataLen;i++)
		{ 
				USART1->DR=USART_RX_BUF[i];
				while((USART1->SR&0X40)==0);//等待发送结束
		}
		RS485_TXEN=0;
}

void ModbusDefSet(void)
{
		u8 i;
		for(i=0;i<ReadRegisterLen;i++)
				ModbusReadRegister[i]=0;
		ModbusReadRegister[14]=( ModuleFullScale>>16 ) & 0XFFFF;
		ModbusReadRegister[15]= ModuleFullScale &0XFFFF;
		ModbusReadRegister[20] = 0X0000;
		ModbusReadRegister[21] = 0XFFFF;
		ModbusReadRegister[22] = 0X0001;
		ModbusReadRegister[23] = 32;
		ModbusReadRegister[24] = 0X0000;
		ModbusReadRegister[25] = 0X0000;
		ModbusReadRegister[38] = 1;
		ModbusReadRegister[39] = 50000;
		ModbusReadRegister[ReadRegisterLen-1] = 0X00;
}

void RS485ModbusSendBata(u8 *buf,u8 len)
{
	u8 i;
	RS485_TXEN=1;
	delay_us(2);
	for(i=0;i<5;i++)
	{
			USART1->DR=buf[i];
			while((USART1->SR&0X40)==0);//等待发送结束
	}
	RS485_TXEN=0;
}

