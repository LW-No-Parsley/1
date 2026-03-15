#ifndef __KEY_H
#define __KEY_H
#include "sys.h" 

#define KEY1 PCin(3)
#define KEY2 PCin(13)

#define KEY1_PRES 1	//KEY1按下
#define KEY2_PRES 2	//KEY2按下
#define KEY3_PRES 3	//KEY3按下
#define KEY4_PRES 4	//KEY4按下
#define KEY5_PRES 5	//KEY5按下
#define KEY6_PRES 6	//KEY6按下

void KEY_Init(void);
u8 KEY_Scan(u8);

#endif
