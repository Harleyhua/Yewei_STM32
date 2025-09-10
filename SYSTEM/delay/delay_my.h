#ifndef DELAY_MY_H
#define DELAY_MY_H

#include "stm32f10x.h"

// 初始化延时函数
void delay_my_init(void);

// 微秒级延时函数
void delay_my_us(u16 nus);

// 毫秒级延时函数
void delay_my_ms(u32 nms);


#endif /* DELAY_MY_H */