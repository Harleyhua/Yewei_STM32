 #include "sys.h"
#include "cordic.h"


// cost 10.22us
int32_t GetAtan2(int32_t y_in, int32_t x_in)
{
   int32_t x[2], y[2], z;
   uint32_t abs_y, min_y;
   int32_t param_z;
   int32_t sita_di;

   if ((x_in > 134217727 || x_in < -134217728)//int28_t
       || (y_in > 134217727 || y_in < -134217728))
   {
       x_in >>= 4;
       y_in >>= 4;
   }

   if (y_in > 0 && x_in > 0)
   {
       if (y_in < x_in)//0~45?
       {
           sita_di = 0;//?0, T,atan(y/x)
           y[0] = y_in;
           x[0] = x_in;
           z = 0;
       }
       else//45~90?
       {
           sita_di = 1;//?1, F,atan(x/y)
           y[0] = x_in;
           x[0] = y_in;
           z = 0;
       }
   }
   else if (y_in > 0 && x_in < 0)
   {
       if (y_in > -x_in)//90~135?
       {
           sita_di = 2;//?2, F,atan(x/y)
           y[0] = -x_in;
           x[0] = y_in;
           z = 0;
       }
       else//135~180?
       {
           sita_di = 3;//?3, T,atan(y/x)
           y[0] = y_in;
           x[0] = -x_in;
           z = 0;
       }
   }
   else if (y_in < 0 && x_in < 0)
   {
       //(-y_in < -x_in)
       if (y_in > x_in)//180~225?
       {
           sita_di = 4;//?4, T,atan(y/x)
           y[0] = -y_in;
           x[0] = -x_in;
           z = 0;
       }
       else//225~270?
       {
           sita_di = 5;//?5, F,atan(x/y)
           y[0] = -x_in;
           x[0] = -y_in;
           z = 0;
       }
   }
   else if (y_in < 0 && x_in > 0)
   {
       if (-y_in > x_in)//270~315?
       {
           sita_di = 6;//?6, F,atan(x/y)
           y[0] = x_in;
           x[0] = -y_in;
           z = 0;
       }
       else//315~360?
       {
           sita_di = 7;//?7, T,atan(y/x)
           y[0] = -y_in;
           x[0] = x_in;
           z = 0;
       }
   }
   else
   {
       if (x_in == 0 && y_in > 0)
       {
           return Theta_init;//2 * Theta_0;//90;
       }
       else if (x_in < 0 && y_in == 0)
       {
           return Theta_180D;//4 * Theta_0;//180;
       }
       else if (x_in == 0 && y_in < 0)
       {
            return -Theta_init;//-2 * Theta_0;//270;
       }
       else//if (x_in > 0 && y_in == 0)
       {
           return 0;
       }
    }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   min_y = abs_y;
   param_z = z;

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 0);
       y[1] = y[0] - (x[0] >> 0);
       z = z + Theta_0;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 0);
       y[1] = y[0] + (x[0] >> 0);
       z = z - Theta_0;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 1);
       y[0] = y[1] - (x[1] >> 1);
       z = z + Theta_1;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 1);
       y[0] = y[1] + (x[1] >> 1);
       z = z - Theta_1;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 2);
       y[1] = y[0] - (x[0] >> 2);
       z = z + Theta_2;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 2);
       y[1] = y[0] + (x[0] >> 2);
       z = z - Theta_2;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 3);
       y[0] = y[1] - (x[1] >> 3);
       z = z + Theta_3;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 3);
       y[0] = y[1] + (x[1] >> 3);
       z = z - Theta_3;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 4);
       y[1] = y[0] - (x[0] >> 4);
       z = z + Theta_4;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 4);
       y[1] = y[0] + (x[0] >> 4);
       z = z - Theta_4;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 5);
       y[0] = y[1] - (x[1] >> 5);
       z = z + Theta_5;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 5);
       y[0] = y[1] + (x[1] >> 5);
       z = z - Theta_5;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 6);
       y[1] = y[0] - (x[0] >> 6);
       z = z + Theta_6;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 6);
       y[1] = y[0] + (x[0] >> 6);
       z = z - Theta_6;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 7);
       y[0] = y[1] - (x[1] >> 7);
       z = z + Theta_7;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 7);
       y[0] = y[1] + (x[1] >> 7);
       z = z - Theta_7;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 8);
       y[1] = y[0] - (x[0] >> 8);
       z = z + Theta_8;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 8);
       y[1] = y[0] + (x[0] >> 8);
       z = z - Theta_8;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 9);
       y[0] = y[1] - (x[1] >> 9);
       z = z + Theta_9;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 9);
       y[0] = y[1] + (x[1] >> 9);
       z = z - Theta_9;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 10);
       y[1] = y[0] - (x[0] >> 10);
       z = z + Theta_10;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 10);
       y[1] = y[0] + (x[0] >> 10);
       z = z - Theta_10;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 11);
       y[0] = y[1] - (x[1] >> 11);
       z = z + Theta_11;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 11);
       y[0] = y[1] + (x[1] >> 11);
       z = z - Theta_11;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 12);
       y[1] = y[0] - (x[0] >> 12);
       z = z + Theta_12;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 12);
       y[1] = y[0] + (x[0] >> 12);
       z = z - Theta_12;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[1] >= 0)
   {
       x[0] = x[1] + (y[1] >> 13);
       y[0] = y[1] - (x[1] >> 13);
       z = z + Theta_13;
   }
   else
   {
       x[0] = x[1] - (y[1] >> 13);
       y[0] = y[1] + (x[1] >> 13);
       z = z - Theta_13;
   }

   abs_y = (y[0] > 0) ? y[0] : (-y[0]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   // Rotate i	
   if (y[0] >= 0)
   {
       x[1] = x[0] + (y[0] >> 14);
       y[1] = y[0] - (x[0] >> 14);
       z = z + Theta_14;
   }
   else
   {
       x[1] = x[0] - (y[0] >> 14);
       y[1] = y[0] + (x[0] >> 14);
       z = z - Theta_14;
   }

   abs_y = (y[1] > 0) ? y[1] : (-y[1]);
   if (min_y > abs_y)
   {
       min_y = abs_y;
       param_z = z;
   }

   if (sita_di == 0)//0~45
   {
       //param_z = param_z;
   }
   else if (sita_di == 1)//45~90
   {
       param_z = Theta_init - param_z;//2 * Theta_0 - param_z;//90 - param_z;
   }
   else if (sita_di == 2)//90~135
   {
       param_z = Theta_init + param_z;//2 * Theta_0 + param_z;//90 + param_z;
   }
   else if (sita_di == 3)//135~180
   {
       param_z = Theta_180D - param_z;//4 * Theta_0 - param_z;//180 - param_z;
   }
   else if (sita_di == 4)//180~225
   {
       param_z = -Theta_180D + param_z;//-4 * Theta_0 + param_z;//180 + param_z;
   }
   else if (sita_di == 5)
   {
       param_z = -Theta_init - param_z;//-2 * Theta_0 - param_z;//270 - param_z;
   }
   else if (sita_di == 6)
   {
       param_z = -Theta_init + param_z;//-2 * Theta_0 + param_z;//270 + param_z;
   }
   else if (sita_di == 7)
   {
       param_z = -param_z;//360 - param_z;
   }
   return param_z;
}

