#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h" 

// 定义LED引脚
#define LED1_PIN        GPIO_Pin_13
#define LED2_PIN        GPIO_Pin_14
#define LED3_PIN        GPIO_Pin_15
#define LED_GPIO_PORT   GPIOE
#define LED_GPIO_CLK    RCC_APB2Periph_GPIOE

// 定义LED操作宏
#define LED1_ON()       GPIO_ResetBits(LED_GPIO_PORT, LED1_PIN)
#define LED1_OFF()      GPIO_SetBits(LED_GPIO_PORT, LED1_PIN)
#define LED1_TOGGLE()   GPIO_WriteBit(LED_GPIO_PORT, LED1_PIN, (BitAction)(1 - GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED1_PIN)))
#define LED1_IS_ON()    (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED1_PIN) == 0)
#define LED1_IS_OFF()   (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED1_PIN) == 1)

#define LED2_ON()       GPIO_ResetBits(LED_GPIO_PORT, LED2_PIN)
#define LED2_OFF()      GPIO_SetBits(LED_GPIO_PORT, LED2_PIN)
#define LED2_TOGGLE()   GPIO_WriteBit(LED_GPIO_PORT, LED2_PIN, (BitAction)(1 - GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED2_PIN)))
#define LED2_IS_ON()    (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED2_PIN) == 0)
#define LED2_IS_OFF()   (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED2_PIN) == 1)

#define LED3_ON()       GPIO_ResetBits(LED_GPIO_PORT, LED3_PIN)
#define LED3_OFF()      GPIO_SetBits(LED_GPIO_PORT, LED3_PIN)
#define LED3_TOGGLE()   GPIO_WriteBit(LED_GPIO_PORT, LED3_PIN, (BitAction)(1 - GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED3_PIN)))
#define LED3_IS_ON()    (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED3_PIN) == 0)
#define LED3_IS_OFF()   (GPIO_ReadOutputDataBit(LED_GPIO_PORT, LED3_PIN) == 1)

void LED_Init(void);

#endif
