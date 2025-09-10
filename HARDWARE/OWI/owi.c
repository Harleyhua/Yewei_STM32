

#include "owi.h"
#include "led.h"
#include "delay.h"
uint8_t addr[7]= {0x30,0x32,0x34,0x36,0x38,0x40,0x66};

uint8_t reg_data[3][7]={0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0,
                        0,0,0,0,0,0,0};

//uint8_t FineGain[32] = {0x10,0x11,0x12,0x13,0x14,0x15}

void OWI_write_bit_1(void)
{
    OWI_DQ = 1;
    delay_us(30);
    OWI_DQ = 0;
    delay_us(10); 
}
void OWI_write_bit_0(void)
{
    OWI_DQ = 1;
    delay_us(10);
    OWI_DQ = 0;
    delay_us(30); 
}
void OWI_writebyte(uint8_t bb)
{
    uint8_t i;
    for(i=0;i<8;i++)
    {
        if(bb&0x80)
        {
            OWI_write_bit_1();
        }
        else
        {
            OWI_write_bit_0(); 
        }
        bb  = bb <<1;   
    }
}
void OWI_start(void)
{
    OWI_DQ = 1;
    delay_us(20);
    OWI_DQ = 0;
    delay_us(20);
}

void OWI_stop(void)
{
    OWI_DQ = 0;
    delay_us(5);
    OWI_DQ = 1;
    delay_us(200);
}

uint8_t OWI_readbit(void)
{
   uint8_t r;
   uint8_t flag;
   uint8_t Htime=0;
   uint8_t Ltime=0;
   OWI_In();
   do
   {
        flag = OWI_DQ_IN;
         delay_us(3);
         Htime++;
   } while (flag);
   do
   {
         flag = OWI_DQ_IN;
         delay_us(3);
         Ltime++; 
   }while (!flag);
	 OWI_OUT();
   r = ((Htime>Ltime)? 1:0);
   return r;
}
uint8_t OWI_readbyte(void)
{
    uint8_t i,j;
    uint8_t rdata = 0;
    for(i=0;i<8;i++)
    {
        j = OWI_readbit();
        rdata = rdata<< 1;
        rdata = rdata | j;
        
    }
    return rdata;
}

void Write_2415(uint8_t add,uint8_t wdata)
{
    OWI_start();
    OWI_writebyte(add);
    OWI_write_bit_0();
    OWI_writebyte(wdata);
    OWI_stop();
}

// uint8_t Read_2415(uint8_t add)
// {
//     uint8_t rdata;
//     OWI_start();
//     OWI_writebyte(add);
//     OWI_write_bit_1();
//     TRISBbits.TRISB10 = 1;// 切换输入模式
//     CNPUBbits.CNPUB10 = 1;
//     Nop();
//     Nop();
//     rdata = OWI_readbyte();
//     
//     TRISBbits.TRISB10 = 0;// 切换输出模式
//     Nop();
//     OWI_stop();
// }

void StartOWI(void)
{
    Write_2415(0x7f,0x72);
    Write_2415(0x7f,0xac);
    Write_2415(0x7f,0x5d);
}

void PowerOn_2415(uint16_t tPWRON)
{
    //TMR2415_EN = 0;
    //__delay_ms(10);
    MCU_EN = 1;    
    delay_ms(tPWRON);
//     OWI_DQ = 1;
//     delay_us(200);
}
void PowerOff_2415(uint16_t tPWROFF)
{
    MCU_EN = 0;
//     OWI_DQ = 0;
    delay_ms(tPWROFF);
   // TMR2415_EN = 1;
  //  __delay_ms(50);
}
void Set_2415(uint16_t tSET)
{
    TMR2415_SET = 0;
    delay_ms(1);
    TMR2415_SET = 1;
    delay_ms(tSET);
    TMR2415_SET = 0;
    delay_ms(1);
}

void SI_2415(void)
{
    TMR2415_SI = 0;
    __nop();
    __nop();
    //__delay_us(1);
    TMR2415_CLK = 1;
    __nop();
    __nop();
    // __delay_us(1);
    TMR2415_SI = 1;
    __nop();
    __nop();
    //__delay_us(1);
    TMR2415_CLK = 0;
    __nop();
    __nop();
    // __delay_us(1);
    TMR2415_SI = 0;
    __nop();
    __nop();
    //__delay_us(1);
}
void CLK_2415(void)
{
    TMR2415_CLK = 1;
    __nop();//__delay_us(10);
    TMR2415_CLK = 0;
    __nop();
   // __delay_us(10);
}

void Change_2415(uint8_t rr)
{
    uint8_t i;
    for(i=0; i<rr; i++)
    {
        CLK_2415();
    }
}

void Init_2415(void)
{
//     uint8_t i,j;
    PowerOff_2415(t_PWROFF);
    PowerOn_2415(t_PWRON);    
//     SI_2415();
//     Change_2415(36);
//     SI_2415();
//     for(j=0;j<channels/12;j++)
//     {    
//         StartOWI();
//         for(i=0;i<7;i++)
//         {
//             Write_2415(addr[i],reg_data[j][i]);
// //            Nop();
// //            Nop();
// //            temp = Read_2415(0x66);
// //            Nop();
// //            Nop();
//         }  
//         Change_2415(12);
//     }
//     Set_2415(t_SET);
}

void Init_set_2415(void)
{
    uint8_t i,j;
    PowerOff_2415(t_PWROFF);
    PowerOn_2415(t_PWRON);  
    SI_2415();
    for(j=0;j<channels/12;j++)
    {    
        StartOWI();
        for(i=0;i<7;i++)
        {
            Write_2415(addr[i],reg_data[j][i]);
        }  
        Change_2415(12);
    }
    Set_2415(t_SET); 
}

