#include "setpin.h"
#include "delay.h"
#include "stm32f10x_gpio.h"

// π”√PA5 PA6 PA7
#define PIN_1 GPIO_Pin_5
#define PIN_2 GPIO_Pin_6
#define PIN_3 GPIO_Pin_7
#define PORT GPIOA

const uint16_t level_sequence[] = {
	  PIN_1,           // 001
    PIN_2,           // 010
    PIN_3,           // 100
    PIN_3 | PIN_2,   // 110
    PIN_1 | PIN_2 | PIN_3,  // 111
    PIN_1 | PIN_3    // 101
};

const uint8_t sequence_length = sizeof(level_sequence) / sizeof(level_sequence[0]);
//const uint8_t sequence_length = 1;

void OutputPins_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitStructure.GPIO_Pin = PIN_1 | PIN_2 | PIN_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PORT, &GPIO_InitStructure);
    GPIO_ResetBits(PORT, PIN_1 | PIN_2 | PIN_3);
}

void OutputSequence(uint8_t index)
{
    if (index < sequence_length) 
			{
        GPIO_ResetBits(PORT, PIN_1 | PIN_2 | PIN_3);
        GPIO_SetBits(PORT, level_sequence[index]);
    }
}

uint8_t GetSequenceLength(void)
{
    return sequence_length;
}