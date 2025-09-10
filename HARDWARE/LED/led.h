#ifndef __LED_H
#define __LED_H	 
#include "sys.h"

#define RS485_TXEN		PAout(11)	//485模式控制.0,接收;1,发送.

#define A_Ct PBout(0)// PE
#define B_Ct PBout(1)// PE
#define C_Ct PBout(2)// PE
 
void PB_Init(void);
void LED_Init(void);//初始化
void SMG_Init(void);
void KaiGuang(u8 kg);
		 				    
#endif
