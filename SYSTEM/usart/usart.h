#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "sys.h" 
#include "adc.h"
 
#define USART_REC_LEN  			64  	//定义最大接收字节数 200
#define EN_USART1_RX 			1		//使能（1）/禁止（0）串口1接收
#define ReadRegisterLen 			42		//读寄存器长度
#define WriteRegisterLen 			20		//写寄存器长度
#define ModbusReadOrder 			0X03		//读寄存器长度
#define ModbusWriteOrder 			0X10		//写寄存器长度
#define ModuleCalOrder 			  0X41		//写寄存器长度
#define ModuleFullScale 			S_NUM*S_PH*65536		//写寄存器长度

extern u16  SlaveDeviceAddr;  // 设备地址
extern u8   ReceiveState;   // 接收完成标志
extern u8   USART_RX_BUF[USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u16  USART_RX_STA;         		//接收数据长度
extern u16  ModbusReadRegister[ReadRegisterLen];
extern u16  ModbusWriteRegister[WriteRegisterLen];
extern u32  FullScale;   // 满量程参数
extern u32  ZeroDrift;   // 零点迁移值
extern u16  StepDistance;   // 标定步距
extern u16  FsCoefficient;   // 量程系数
extern u16  FlipFlopSign;   // 正反标志
extern float ZeroDriftNum;
//如果想串口中断接收，请不要注释以下宏定义

// bound 标准波特率。parity 奇偶校验：0x0000无校验，0x0400 偶校验，0x0600 奇校验。
void uart_init(u32 bound,u16 parity);  
void ModbusInit(void);
void RS485ClearProgram(void);
void UartClearBuffer(u16 rxlen);
void ModbusHandle(void);
void ModbusReadHandle(void);
void ModbusWriteHandle(void);
void ModbusErrorHandle(void);
void ModbusDefSet(void);
void RS485ModbusSendBata(u8 *buf,u8 len);
#endif



