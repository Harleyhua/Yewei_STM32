#ifndef GPIO_H
#define GPIO_H

#include "stm32f10x.h"

#define CS_1   GPIO_SetBits(Pin_group,CS_Pin)
#define CS_0   GPIO_ResetBits(Pin_group,CS_Pin)										 
#define CLK_1  GPIO_SetBits(Pin_group,CLK_Pin)
#define CLK_0	 GPIO_ResetBits(Pin_group,CLK_Pin)									 
#define DIN_1  GPIO_SetBits(Pin_group,DIN_Pin)
#define DIN_0	 GPIO_ResetBits(Pin_group,DIN_Pin)
	
	
#define   CS_Pin    GPIO_Pin_6
#define   CLK_Pin   GPIO_Pin_7		
#define   DIN_Pin   GPIO_Pin_8

//定义引脚所在的组
#define   Pin_group   GPIOB
										 
#define   Pin_RCC   RCC_APB2Periph_GPIOB

void GPIO_init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin, GPIOMode_TypeDef Mode);
void DA_OUTPUT(uint16_t value);

#endif