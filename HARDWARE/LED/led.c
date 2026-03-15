#include "led.h"

void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // 使能GPIOE时钟
    RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);

    // 配置GPIOE13、14、15为输出模式
    GPIO_InitStructure.GPIO_Pin = LED1_PIN | LED2_PIN | LED3_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
	
	LED1_ON();
	LED2_ON();
	LED3_ON();	
}








