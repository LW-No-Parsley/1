#ifndef __WWDG_H
#define __WWDG_H
#include "sys.h"

//tr:计数器值，T[6:0]，0x7F~0x40
//wr:窗口值，W[6:0],0x7F~0x40，但wr<tr
//prer:分频系数，WDGTB

void WWDG_Init(u8 tr,u8 wr,u32 prer);

#endif
