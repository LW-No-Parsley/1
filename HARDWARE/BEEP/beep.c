#include "stm32f10x.h"
#include "beep.h"

void BEEP_Init(void)
{
  GPIO_InitTypeDef GPIO_InitTypeStructer;
		
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	
  GPIO_InitTypeStructer.GPIO_Mode=GPIO_Mode_Out_PP;
  GPIO_InitTypeStructer.GPIO_Pin=GPIO_Pin_9;
  GPIO_InitTypeStructer.GPIO_Speed=GPIO_Speed_50MHz;		
  GPIO_Init(GPIOC,&GPIO_InitTypeStructer);
  BEEP=0;	//Ä¬ÈÏ²»Ïì
}

uint8_t BEEP_Read_State(void)
{

  return GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_9);
  
}

