/*
主题： uC/OS-II 串口驱动程序编写
资源： 所有资源来自网络检索
关键字： 环形缓冲区
描述：
引入数据接收信号量、数据发送信号量分别对缓冲区两端的操作进行同步。
1、带环形缓冲区和信号量的串口接收。
ISR->放入缓冲区->通过信号量唤醒“读操作”
缓冲区满，则放弃字符！
2、带环形缓冲区和超时信号量的串口发送。
数据写入缓冲区->缓冲区的第一个字节->开发送中断
缓冲区空，则关闭中断！
Date: 2016-05-05 PM
*/

/* Includes ------------------------------------------------------------------*/
#include "ring_buffer.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/


/**
  * @brief  初始化环形缓冲区
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
	* @param  p_buffer: 	指char型变量的指针，即环形缓冲区的数据空间。
	* @param  lastIndex: 	环形缓冲区中最大的数据下标。
  * @retval 
	* @version            v1.0(2016-05-06)
  */
RingBuffer* RingBuffer_Create(RingBuffer *p_rb, char* p_buffer, int lastIndex)
{
    p_rb->length  = lastIndex + 1;//数据空间为0～length，共length+1格；其中仅可容纳length个数据！
    p_rb->start = 0;
    p_rb->end = 0;
    p_rb->buffer = &p_buffer[0];

    return p_rb;
}

/**
  * @brief  检测环形缓冲区是否已满
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
  * @retval 						0,false.
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_IsFull(RingBuffer *p_rb)
{
	if (p_rb->end > p_rb->start)
	{
		return (((p_rb->end + 1) % p_rb->length) == p_rb->start);
	}
	else
	{
		return ((p_rb->end + 1) == p_rb->start);
	}
}

/**
  * @brief  检测环形缓冲区是否已空
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
  * @retval 						0,false.
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_IsEmpty(RingBuffer *p_rb)
{
	return (p_rb->start == p_rb->end);
}

/**
  * @brief  清空环形缓冲区
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
  * @retval 						0,false.
	* @version            v1.0(2016-05-08)
  */
void RingBuffer_FlushToEmpty(RingBuffer *p_rb)
{
	//等效于get->read->(p_rb->start)
	p_rb->start = p_rb->end;
}

/**
  * @brief  获取环形缓冲区中可用数据的长度
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
  * @retval 						可用数据长度
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_AvailableData(RingBuffer *p_rb)
{
	if (p_rb->end >= p_rb->start)
	{
		return (p_rb->end - p_rb->start) % p_rb->length;
	}
	else
	{
		return (p_rb->length + p_rb->start - p_rb->end) % p_rb->length;
	}
}

/**
  * @brief  获取环形缓冲区中可用空间的长度
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
  * @retval 						可用空间长度
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_AvailableSpace(RingBuffer *p_rb)
{
	return (p_rb->length - RingBuffer_AvailableData(p_rb));
}

/**
  * @brief  向环形缓冲区中写入数据
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
	* @param  data: 			预写入数据的指针
	* @param  length: 		预写入数据的长度
  * @retval 						写入数据的长度，出错返回-1
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_Write(RingBuffer *p_rb, char *data, int length)
{
	int temp;

	//环形缓冲区为满，返回错误！
	if(RingBuffer_IsFull(p_rb))
	{
		return -1;
	}

	//计算环形缓冲区允许写入的最大数据量, length 最多允许写到缓冲区为满！
	temp = RingBuffer_AvailableSpace(p_rb);
	if (length > temp)
	{
		length = temp;
	}
	
	for (temp=0; temp<length; temp++)
	{
		p_rb->buffer[p_rb->end % p_rb->length] = *data;
		p_rb->end++;
		data++;
	}

	p_rb->end %= p_rb->length;

	return length;
}

/**
  * @brief  从环形缓冲区中取出数据
  * @param  p_rb: 			指向RingBuffer型变量的指针，用于获取环形缓冲区的当前状态。
	* @param  target: 		取出数据的存放指针
	* @param  amount: 		取出数据的长度
  * @retval 						取出的数据长度，出错返回-1
	* @version            v1.0(2016-05-06)
  */
int RingBuffer_Read(RingBuffer *p_rb, char *target, int amount)
{
	int temp;

	//环形缓冲区为空，返回错误！
	if(RingBuffer_IsEmpty(p_rb))
	{
		return -1;
	}

	//计算环形缓冲区允许读取的最大数据量, amount 最多允许读到缓冲区为空！
	temp = RingBuffer_AvailableData(p_rb);
	if (amount > temp)
	{
		amount = temp;
	}
	
	for (temp=0; temp<amount; temp++)
	{
		*target = p_rb->buffer[p_rb->start % p_rb->length];
		p_rb->start++;
		target++;
	}

	p_rb->start %= p_rb->length;

	return amount;
}


int RingBuffer_get_all(RingBuffer *buffer, char *target)
{
	return RingBuffer_Read(buffer, target, RingBuffer_AvailableData(buffer));
}


#ifdef TestOnPC //test func in VS2012 with cpp console.
#define BUFF_MAX_SIZE  10
char buff[BUFF_MAX_SIZE];
RingBuffer buffer;

#include <stdio.h>

void printMsg(RingBuffer *buffer)
{
	if (RingBuffer_IsEmpty(buffer))
	{
		printf("环形缓冲区已空,%d个数据\r\n", RingBuffer_AvailableData(buffer));
	}
	else if (RingBuffer_IsFull(buffer))
	{
		printf("环形缓冲区已满,%d个数据\r\n", RingBuffer_AvailableData(buffer));
	}
	else
	{
		printf("环形缓冲区有%d个数据\r\n", RingBuffer_AvailableData(buffer));
	}
}

int main()
{
	char data[11] = "1234567890";
	char dat2[20] = "";
	int ret = 0;
	int i = 0;
	RingBuffer_Create(&buffer, buff, BUFF_MAX_SIZE-1);

	while(1)
	{
		//打印状态
		printf("\r\n---1-----------------------------------------\r\n");
		printMsg(&buffer);

		for (i=0; i<11; i++)
		{
			if (RingBuffer_Puts(&buffer, &data[i], 1) != -1)
				printf("写[%d]=%d:", i,data[i]);
			printMsg(&buffer);
		}

		printf("\r\n--------------------------------------------\r\n");

		printMsg(&buffer);
		for (i=0; i<11; i++)
		{
			if (RingBuffer_Gets(&buffer, &dat2[i], 1) != -1)
				printf("读[%d]=%d:", i,dat2[i]);
			printMsg(&buffer);
		}
		
		printf("\r\n---1-----------------------------------------\r\n");

		printf("请输入字符串：\r\n");
		scanf("%s", data);

		printf("\r\n--------------------------------------------\r\n");
		printf("\r\n---2-----------------------------------------\r\n");

		printf("输入的字符串为：%s，\r\n", data);

		RingBuffer_Puts(&buffer, data, 5);
		printf("\r\n写入5个数据后，状态：");
		printMsg(&buffer);

		for (i=0; i<20; i++)
			dat2[i] = '\0';

		RingBuffer_get_all(&buffer, dat2);
		printf("\r\n清空后，状态：");
		printMsg(&buffer);

		printf("从环形缓冲区中读取字符串为：%s\r\n", dat2);

		printf("\r\n---2-----------------------------------------\r\n");

		scanf("%s", data);
		fflush(stdin);
	}
}
#endif
