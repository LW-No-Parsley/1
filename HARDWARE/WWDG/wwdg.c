#include "wwdg.h"
#include "sys.h"
#include "led.h"

static u8 WWDG_CNT;//用于记录看门狗计数值，方便喂狗函数直接使用

void WWDG_Init(u8 tr,u8 wr,u32 prer)
{
	NVIC_InitTypeDef NVIC_InitStru;
	WWDG_CNT=tr;//保存CNT配置，用于喂狗
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG,ENABLE);
	WWDG_SetPrescaler(prer);
	WWDG_SetWindowValue(wr);
	WWDG_Enable(tr);
	
	WWDG_ClearFlag();
	WWDG_EnableIT();
	NVIC_InitStru.NVIC_IRQChannel=WWDG_IRQn;
	NVIC_InitStru.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStru.NVIC_IRQChannelPreemptionPriority=1;
	NVIC_InitStru.NVIC_IRQChannelSubPriority=1;
	NVIC_Init(&NVIC_InitStru);
}


void WWDG_IRQHandler(void)
{
	WWDG_SetCounter(WWDG_CNT);
	WWDG_ClearFlag();
	LED1=!LED1;
}
