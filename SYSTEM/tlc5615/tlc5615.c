#include "tlc5615.h"

void GPIO_init(GPIO_TypeDef*GPIOx,u16 GPIO_Pin,GPIOMode_TypeDef Mode)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=Mode;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
}

void DA_OUTPUT(uint16_t value)
{
	uint8_t i;
	value<<=6;
	CS_0;CLK_0;
	
	for(i = 0; i < 12; i++)
	{
		if(value&0x8000)
		{
			DIN_1;
		}
		else
		{
			DIN_0;
		}
		CLK_1;
		value<<=1;
		CLK_0;
	}
	CS_1;CLK_0;
}