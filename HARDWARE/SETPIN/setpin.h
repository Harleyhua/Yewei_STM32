#ifndef  __SET_PIN_H
#define __SET_PIN_H

#include "sys.h"

// 初始化输出引脚
void OutputPins_Init(void);

// 输出指定序列
void OutputSequence(uint8_t index);

// 获取序列长度
uint8_t GetSequenceLength(void);

#endif