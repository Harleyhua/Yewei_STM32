#ifndef __OWI_H
#define __OWI_H	 

#include "sys.h"

#define t_PWROFF 100
#define t_PWRON  10
#define t_SET    50

#define channels  48

void OWI_write_bit_1(void);
void OWI_write_bit_0(void);
void OWI_writebyte(uint8_t bb);
void OWI_start(void);
void OWI_stop(void);
uint8_t OWI_readbit(void);
uint8_t OWI_readbyte(void);
void Write_2415(uint8_t add,uint8_t wdata);
uint8_t Read_2415(uint8_t add);
void StartOWI(void);
// void PowerOn_2415(uint16_t tPWRON);
// void PowerOff_2415(uint16_t tPWROFF);
void Set_2415(uint16_t tSET);
void SI_2415(void);
void CLK_2415(void);
void Change_2415(uint8_t rr);
void Init_2415(void);
void Init_set_2415(void);

#endif 
