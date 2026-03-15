#include "stm32f10x.h"
#include "key.h"
#include "sys.h" 
#include "delay.h"
#include "adc.h"

void KEY_Init(void)
{ 
 	GPIO_InitTypeDef GPIO_InitStructure;
	
	Adc_Init();
 
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);

	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_3|GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; //设置成下拉输入
 	GPIO_Init(GPIOC, &GPIO_InitStructure);
}


//mode:0,不支持连续按;1,支持连续按;
//0，没有任何按键按下
//1，KEY1按下
//2，KEY2按下
//注意此函数有响应优先级,KEY1>KEY2
u8 KEY_Scan(u8 mode)
{	 
	u16 adcx;//保存按键分压值的ADC值
	u8 KEY3=0,KEY4=0, KEY5=0,KEY6=0;
	
	static u8 key_up=1;//按键松开标志
	
	adcx=Get_Adc_Average(10);
	if(adcx>558 && adcx<807)
		KEY3=1;
	else if(adcx>1042 && adcx<1291)
		KEY4=1;
	else if(adcx>1402 && adcx<1651)
		KEY5=1;
	else if(adcx>1688 && adcx<1937)
		KEY6=1;	
	
	if(mode==1)key_up=1;  //支持连按		  
	if(key_up&&(KEY1==1||KEY2==1||KEY3==1||KEY4==1||KEY5==1||KEY6==1))
	{
		delay_ms(10);//去抖动 
		key_up=0;
		
		adcx=Get_Adc_Average(10);
	  if(adcx>558 && adcx<807)
		  KEY3=1;
	  else if(adcx>1042 && adcx<1291)
		  KEY4=1;
	  else if(adcx>1402 && adcx<1651)
		  KEY5=1;
	  else if(adcx>1688 && adcx<1937)
		  KEY6=1;		
		
		if(KEY1==1)return KEY1_PRES;
		else if(KEY2==1)return KEY2_PRES;
		else if(KEY3==1)return KEY3_PRES;		
		else if(KEY4==1)return KEY4_PRES;		
		else if(KEY5==1)return KEY5_PRES;		
		else if(KEY6==1)return KEY6_PRES;		
		
	}else if(KEY1==0&&KEY2==0&&KEY3==0&&KEY4==0&&KEY5==0&&KEY6==0)key_up=1; 	    
 	return 0;// 无按键按下
}
