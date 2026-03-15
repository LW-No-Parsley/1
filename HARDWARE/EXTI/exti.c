#include "exti.h"
#include "key.h"
#include "delay.h"
#include "led.h"
#include "stm32f10x.h"
#include "beep.h"


void EXTIX_Init(void)
{
  EXTI_InitTypeDef EXTI_InitTypeStru;
	NVIC_InitTypeDef NVIC_InitTypeStru;
	
	KEY_Init();

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);

//PC3，KEY1，初始化
  GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource3);

	EXTI_InitTypeStru.EXTI_Line=EXTI_Line3;
	EXTI_InitTypeStru.EXTI_LineCmd=ENABLE;
	EXTI_InitTypeStru.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitTypeStru.EXTI_Trigger=EXTI_Trigger_Rising;	
	EXTI_Init(&EXTI_InitTypeStru);

	NVIC_InitTypeStru.NVIC_IRQChannel=EXTI3_IRQn;
	NVIC_InitTypeStru.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitTypeStru.NVIC_IRQChannelPreemptionPriority=2;
	NVIC_InitTypeStru.NVIC_IRQChannelSubPriority=3;	
	NVIC_Init(&NVIC_InitTypeStru);

//PC13，KEY2，初始化
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource13);
	
	EXTI_InitTypeStru.EXTI_Line=EXTI_Line13;
	EXTI_Init(&EXTI_InitTypeStru);

	NVIC_InitTypeStru.NVIC_IRQChannel=EXTI15_10_IRQn;
	NVIC_InitTypeStru.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitTypeStru.NVIC_IRQChannelPreemptionPriority=2;
	NVIC_InitTypeStru.NVIC_IRQChannelSubPriority=2;	
	NVIC_Init(&NVIC_InitTypeStru);
}


//KEY1中断服务函数
void EXTI3_IRQHandler(void)
{
	delay_ms(10);
	if(KEY1==1)
	{
		BEEP=!BEEP;	
	}
	EXTI_ClearITPendingBit(EXTI_Line3);
}


//KEY2中断服务函数
void EXTI15_10_IRQHandler(void)
{
	delay_ms(10);
	if(KEY2==1)
	{
		LED1=!LED1;
		LED2=!LED2;
	}
	EXTI_ClearITPendingBit(EXTI_Line13);
}
