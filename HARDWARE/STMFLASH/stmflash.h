#ifndef __STMFLASH_H__
#define __STMFLASH_H__
#include "sys.h"  
//////////////////////////////////////////////////////////////////////////////////	 
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//ALIENTEK战舰STM32开发板
//STM32 FLASH 驱动代码	   
//正点原子@ALIENTEK
//技术论坛:www.openedv.com
//修改日期:2012/9/13
//版本：V1.0
//版权所有，盗版必究。
//Copyright(C) 广州市星翼电子科技有限公司 2009-2019
//All rights reserved									  
//////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////////////////////////////
//用户根据自己的需要设置

#define FLASH_SAVE_ADDR   0x08008000 //设置FLASH 保存地址(必须为偶数)
#define FLASH_Label_ADDR1  0X08008400 
#define FLASH_Label_ADDR2  0X08008800 
#define FLASH_Label_ADDR3  0X08008C00 
#define FLASH_Label_ADDR4  0X08009000 
#define FLASH_Label_ADDR5  0X08009400 
#define FLASH_Pos_ADDR  0X0800F400
#define Flash_ModbusRead_Addr  0X0800F800 
// #define FLASH_Zro_ADDR  0X0800F000 
// #define FLASH_Thv_ADDR  0X0800F400
// #define FLASH_Ura_ADDR  0X0800FC00

#define Current_FlashSizeKB				64
#define Current_ProgramSizeKB			32

typedef   FLASH_Status  HAL_StatusTypeDef;
#define FLASH_PageErase   FLASH_ErasePage
#define FlashSizeKB     Current_FlashSizeKB//64  //Flash容量
#define ProgramSizeKB   Current_ProgramSizeKB//14  //程序容量
#define FlashStartAddr  ((uint32_t)(0x08000000 + (ProgramSizeKB<<10)))  //程序下一页起始地址
#define FlashEndAddr    ((uint32_t)(0x08000000 + (FlashSizeKB<<10)-1))  //Flash结束地址
#define FlashWRPR_Value ((uint32_t)(0xFFFFFFFF << (uint8_t)((ProgramSizeKB>>2) + 1)))//4页
 
HAL_StatusTypeDef Flash_wWord(uint32_t addr, uint16_t data);
uint8_t Flash_wWords(uint32_t addr, uint16_t *pData, uint16_t len);					   
#endif

