#ifndef __TSENSOR_H
#define __TSENSOR_H
#include "sys.h"

void T_Adc_Init(void);
u16 T_Get_Adc(void);
u16 T_Get_Adc_Average(u8 times);
float Get_Temprate(void);

#endif
