#include "timer.h"
#include "sys.h"
#include "led.h"

void TIMER3_Init(u16 arr,u16 psc)
{
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStru;
	NVIC_InitTypeDef NVIC_InitStru;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	TIM_TimeBaseInitStru.TIM_Period=arr;
	TIM_TimeBaseInitStru.TIM_Prescaler=psc;
	TIM_TimeBaseInitStru.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStru.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStru);
	
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE);
	
	NVIC_InitStru.NVIC_IRQChannel=TIM3_IRQn;
	NVIC_InitStru.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStru.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStru.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&NVIC_InitStru);
	
	TIM_Cmd(TIM3,ENABLE);
  }

void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)!=RESET)
	{
		LED1=!LED1;
		TIM_ClearITPendingBit(TIM3,TIM_IT_Update);	
	}      
}

