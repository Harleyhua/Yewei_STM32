
#include "stm32f10x_flash.h"
#include "stmflash.h"

/**
  word 字,byte 字节,bit 位
  一般取末尾8页地址，每页1KB
  地址计算 = (烧录程序的KB+1)*0x0400 +(0x0800 0000)
  而且地址在容量范围内
  闪存存储器容量
  4 = 16K字节的闪存存储器
  6 = 32K字节的闪存存储器
  8 = 64K字节的闪存存储器
  B = 128K字节的闪存存储器
  C = 256K字节的闪存存储器
  D = 384K字节的闪存存储器
  E = 512K字节的闪存存储器
  //例如，32K地址范围0x0800 0000~0x0800 7FFF
  大容量产品，写保护是以每2页为单位实现的，剩下的存储器块(第62页至第255页)则是同时提供保护。
  小容量和中容量的产品，写保护是以每4页为单位实现的。
*/
/*-------  下面的宏 FlashSizeKB、ProgramSizeKB ***很重要，当用到Flash时需要校对 -------*/


/**
  * <b>数据保存到Flash的函数。</b>
  * <p>功能：在Flash地址页中写入单字，16位。
  * @param  addr        待写入的目的地址
  * @param  data        待写入的数据
  * @return             是否成功写入操作。
  * @version		1.1.2014.0228
  * <p>实现CM0与CM3兼容完成！
  * @author             Dylan
  * @see                Javadoc注释/Eclipse编辑

  */

HAL_StatusTypeDef Flash_wWord(uint32_t addr, uint16_t data)
{
	uint32_t Protected;
	HAL_StatusTypeDef  FLASHStatus;
	
  //地址有效否
  if ((addr >= FlashStartAddr) && (addr <= FlashEndAddr))
  {
    //CR_LOCK位=1执行解锁序列
    FLASH->KEYR = 0x45670123; 
    FLASH->KEYR = 0xCDEF89AB;
    
    // Clear All flags
    FLASH->SR = 0x35;
    
    //地址所在页到Flash页结束，是否存在写保护
    Protected = (FLASH->WRPR) & FlashWRPR_Value;
  
    if (Protected == 0x00)  //写保护
    {
// #if defined  (STM32F051) || defined  (STM32F042)
//       FLASH_OB_Erase();//Erases the FLASH option bytes.
// #elif defined (STM32F100) || defined (STM32F101) || defined (STM32F103) || defined (STM32F10X_HD)
      FLASH_EraseOptionBytes();//Erases the FLASH option bytes.
// #else
// 	#warning "Make sure needn't define STM32F051 etc. ?"
// #endif
      /* ---------------------------------------------------------------------------------------
      要将访问钥匙 0x05FA0000 与我们的操作 SYSRESETREQ[2]=1 相或,一起写入 SCB->AIRCR,才被CM3接受
      //NVIC_GenerateSystemReset();
      --------------------------------------------------------------------------------------- */
      SCB->AIRCR = (uint32_t)0x05FA0000 | (uint32_t)0x04;//先键入钥匙(uint32_t)0x05FA0000,然后产生一个系统复位
    }
    else
    {
      // Clear All flags
      FLASH->SR = 0x35;
  
      //擦除指定页 FLASH pages
			FLASH_PageErase(addr);
      //FLASHStatus = FLASH_ErasePage(addr);  //修改闪存地址寄存器FLASH_AR，来选择要擦除的页
      
      if (FLASHStatus == FLASH_COMPLETE)
        FLASHStatus = FLASH_ProgramHalfWord(addr, data);

      //读取写入的数据，比对
      if((*(volatile uint16_t*) addr) == data)
      return FLASH_COMPLETE;//0;
    }
  }
	
  return FLASH_ERROR_PG;//1;
}

/**
  * <b>数组保存到Flash的函数。</b>
  * <p>功能：在Flash地址页中写入单字，16位。
  * @param  addr        待写入的目的地址
  * @param  pData       待写入的数组指针
  * @param  len         待写入的数据长度
  * @return             是否成功写入操作。
  * @version		1.1.2014.0228
  * <p>实现CM0与CM3兼容完成！
  * @author             Dylan
  * @see                Javadoc注释/Eclipse编辑
  */
uint8_t Flash_wWords(uint32_t addr, uint16_t *pData, uint16_t len)
{
	uint32_t ProtectedPages;
	FLASH_Status FLASHStatus;
	uint16_t i;
	
  //地址有效否
  if ((addr >= FlashStartAddr) && ((addr+(len<<1)) <= FlashEndAddr))
  {
    //CR_LOCK位=1执行解锁序列
    FLASH->KEYR = 0x45670123;
    FLASH->KEYR = 0xCDEF89AB;
    
    // Clear All flags
    FLASH->SR = 0x35;
    
    //地址所在页到Flash页结束，是否存在写保护
    ProtectedPages = (FLASH->WRPR) & FlashWRPR_Value;
  
    if (ProtectedPages == 0x00) //写保护
    {
// #if defined  (STM32F051) || defined  (STM32F042)
//       FLASH_OB_Erase();//Erases the FLASH option bytes.
// #elif defined (STM32F100) || defined (STM32F101) || defined (STM32F103) || defined (STM32F10X_HD)
      FLASH_EraseOptionBytes();//Erases the FLASH option bytes.
// #else
// 	#warning "Make sure needn't define STM32F051 etc. ?"
// #endif

      SCB->AIRCR = (uint32_t)0x05FA0000 | (uint32_t)0x04;//先键入钥匙(uint32_t)0x05FA0000,然后产生一个系统复位
    }
    else
    {
      // Clear All flags
      FLASH->SR = 0x35;
  
      //擦除指定页 FLASH pages
      FLASHStatus = FLASH_ErasePage(addr);
      
      for (i=0; i<len; i++)
      {
        if (FLASHStatus == FLASH_COMPLETE)
          FLASHStatus = FLASH_ProgramHalfWord(addr + (i<<1), pData[i]);
      }
  
      for (i=0; i<len; i++)
      {
        if((*(volatile uint16_t*) (addr + (i<<1))) != pData[i])
          return 1;
      }
      return 0;
    }
  }
  return 1;
}








