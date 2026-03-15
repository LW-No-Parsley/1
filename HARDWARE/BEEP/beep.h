#ifndef __BEEP_H
#define __BEEP_H
#include "sys.h"

#define BEEP PCout(9)
// 蜂鸣器状态读取宏
#define BEEP_READ (GPIOC->IDR & GPIO_Pin_9)
#define BEEP_IS_ON() (BEEP_READ != 0)
#define BEEP_IS_OFF() (BEEP_READ == 0)
void BEEP_Init(void);



#endif
