#ifndef _CORDIC_H_
#define _CORDIC_H_

#include <stdio.h>
#include "sys.h"

//反正切对标Excel atan2计算误差 +0.002769096/-0.002769096
#define RotateNum				29

#define ATAN_MODE 			CORDIC_FOR_FULL// CORDIC_CUT_18 //
#define CORDIC_FOR_FULL 		0

#define Theta_180D   1073741824
#define Theta_init   536870912
#define Theta_0   268435456
#define Theta_1   158466702
#define Theta_2   83729453
#define Theta_3   42502378
#define Theta_4   21333665
#define Theta_5   10677232
#define Theta_6   5339919
#define Theta_7   2670122
#define Theta_8   1335081
#define Theta_9   667543
#define Theta_10   333772
#define Theta_11   166886
#define Theta_12   83443
#define Theta_13   41721
#define Theta_14   20860
#define Theta_15   10430
#define Theta_16   5215
#define Theta_17   2607
#define Theta_18   1303
#define Theta_19   651
#define Theta_20   325
#define Theta_21   162
#define Theta_22   81
#define Theta_23   40
#define Theta_24   20
#define Theta_25   10
#define Theta_26   5
#define Theta_27   2
#define Theta_28   1
#define Theta_29   0




//#else
//	/* degree value x100000 */
//	#define Theta_180D  18000000
//	#define Theta_init  9000000
//	#define Theta_0   4500000
//	#define Theta_1  2656505
//	#define Theta_2  1403624
//	#define Theta_3  712501
//	#define Theta_4  357633
//	#define Theta_5  178991
//	#define Theta_6  89517
//	#define Theta_7  44761
//	#define Theta_8  22381
//	#define Theta_9  11190
//	#define Theta_10  5595
//	#define Theta_11  2797
//	#define Theta_12  1398
//	#define Theta_13  699
//	#define Theta_14  349
//	#define Theta_15  174
//	#define Theta_16  87
//	#define Theta_17  43
//	#define Theta_18  21
//	#define Theta_19  10
//	#define Theta_20  5
//	#define Theta_21  2
//	#define Theta_22  1
//	#define Theta_23  0
//#endif





//----------------------------------------------
//example: int32_t 
// var_atan2 = GetAtan2(32768, 56755);//deg=30'
//----------------------------------------------
int32_t GetAtan2(int32_t y_in, int32_t x_in);

#endif /* _FLASH_DEMO_H_ */
