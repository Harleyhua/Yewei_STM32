#include "led.h"
#include "delay.h"

void PB_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);              
	DBGMCU->CR  &= ~((uint32_t)1<<5);    
	AFIO->MAPR = (AFIO->MAPR & ~((uint32_t)0x7 << 24)) | (2 << 24);  
}

void LED_Init(void)
{
	
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;				
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		
	GPIO_Init(GPIOA, &GPIO_InitStructure);				
	GPIO_ResetBits(GPIOA,GPIO_Pin_11);						 
	
}


//数码管
void SMG_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 	
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		
	GPIO_Init(GPIOB, &GPIO_InitStructure);				
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);			

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2;	    
	GPIO_Init(GPIOB, &GPIO_InitStructure);	  				
	GPIO_ResetBits(GPIOB,GPIO_Pin_1|GPIO_Pin_2); 					
	
}

//控制外设的显示
void KaiGuang(u8 kg)
{
	
	if(kg==0)
	{
		C_Ct=1;B_Ct=0;A_Ct=1;
	}
	
	if(kg==1)
	{
		C_Ct=1;B_Ct=1;A_Ct=1;
	}
	
	if(kg==2)
	{
		C_Ct=1;B_Ct=1;A_Ct=0;
	}
	
	if(kg==3)
	{
		C_Ct=1;B_Ct=0;A_Ct=0;
	}
	
	if(kg==4)
	{
		C_Ct=0;B_Ct=1;A_Ct=0;
	}
	
	if(kg==5)
	{
		C_Ct=0;B_Ct=0;A_Ct=1;
	}
	
	if(kg==6)
	{
		C_Ct=0;B_Ct=0;A_Ct=0;
	}
	
	if(kg==7)
	{
		C_Ct=0;B_Ct=1;A_Ct=1;
	}
}
//void KaiGuang(u8 kg)
//{
//	if(kg==0)
//	{
//		C_Ct=0;B_Ct=0;A_Ct=0;
//	}
//	if(kg==1)
//	{
//		C_Ct=0;B_Ct=0;A_Ct=1;
//	}
//	if(kg==2)
//	{
//		C_Ct=0;B_Ct=1;A_Ct=0;
//	}
//	if(kg==3)
//	{
//		C_Ct=0;B_Ct=1;A_Ct=1;
//	}
//	if(kg==4)
//	{
//		C_Ct=1;B_Ct=0;A_Ct=0;
//	}
//	if(kg==5)
//	{
//		C_Ct=1;B_Ct=0;A_Ct=1;
//	}
//	if(kg==6)
//	{
//		C_Ct=1;B_Ct=1;A_Ct=0;
//	}
//	if(kg==7)
//	{
//		C_Ct=1;B_Ct=1;A_Ct=1;
//	}
//}

