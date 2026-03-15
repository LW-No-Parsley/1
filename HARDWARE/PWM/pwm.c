#include "pwm.h"
#include "sys.h"


void TIMER1_PWM_Init(void)
{
	GPIO_InitTypeDef GPIO_InitTypeStructer;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStru;
	TIM_OCInitTypeDef TIM_OCInitStru;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE|RCC_APB2Periph_AFIO,ENABLE);
	
	GPIO_InitTypeStructer.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitTypeStructer.GPIO_Pin=GPIO_Pin_13;
	GPIO_InitTypeStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOE,&GPIO_InitTypeStructer);
	
	GPIO_PinRemapConfig(GPIO_FullRemap_TIM1,ENABLE);
	
	TIM_TimeBaseInitStru.TIM_Period=899;
	TIM_TimeBaseInitStru.TIM_Prescaler=0;      //80kHz
	TIM_TimeBaseInitStru.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStru);
	
	TIM_OCInitStru.TIM_OCMode=TIM_OCMode_PWM2;
	TIM_OCInitStru.TIM_OCPolarity=TIM_OCNPolarity_High;
	TIM_OCInitStru.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OC3Init(TIM1,&TIM_OCInitStru);
	
	TIM_CtrlPWMOutputs(TIM1,ENABLE);	//高级定时器才用，MOE主输出使能	
		
	TIM_OC3PreloadConfig(TIM1,TIM_OCPreload_Enable);
	TIM_ARRPreloadConfig(TIM1,ENABLE);
	
	TIM_Cmd(TIM1,ENABLE);
}
