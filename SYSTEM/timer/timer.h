#ifndef __TIMER_H
#define __TIMER_H
#include "sys.h"

extern unsigned char Count_timer;
extern unsigned char Flag_timer_5S;
extern unsigned char Count_time_wait_ok_x_100ms;
extern unsigned char Count_Timer3_value_USART1_receive_timeout;
extern unsigned char Count_Timer3_value_USART2_receive_timeout;
extern unsigned char Count_Timer3_value_USART3_receive_timeout;
extern unsigned char Count_Timer3_value_UART4_receive_timeout;
extern unsigned char Count_Timer3_value_UART5_receive_timeout;

void TIM3_Int_Init(u16 arr,u16 psc); //定时器3初始化
void TIM2_PWM_Init(u16 arr,u16 psc);//定时器2初始化
 
#endif
