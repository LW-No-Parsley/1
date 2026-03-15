#include "adc.h"
#include "delay.h"

//PC2，对应ADC1_IN12
void Adc_Init(void)
{
	GPIO_InitTypeDef GPIO_InitTypeStructer;
	ADC_InitTypeDef ADC_InitStru;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE|RCC_APB2Periph_ADC1,ENABLE);

	GPIO_InitTypeStructer.GPIO_Mode=GPIO_Mode_AIN;
	GPIO_InitTypeStructer.GPIO_Pin=GPIO_Pin_0;
	GPIO_Init(GPIOC,&GPIO_InitTypeStructer);
	
	ADC_DeInit(ADC1);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	ADC_InitStru.ADC_ContinuousConvMode=DISABLE;//不连续转换，单次转换
	ADC_InitStru.ADC_DataAlign=ADC_DataAlign_Right;//右对齐
	ADC_InitStru.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;//软件触发
	ADC_InitStru.ADC_Mode=ADC_Mode_Independent;//独立模式
	ADC_InitStru.ADC_NbrOfChannel=1;//序列长度
	ADC_InitStru.ADC_ScanConvMode=DISABLE;//不使用扫描模式
	ADC_Init(ADC1,&ADC_InitStru);
	
	ADC_Cmd(ADC1,ENABLE);
	
	ADC_ResetCalibration(ADC1);//使能复位校准
	while(ADC_GetResetCalibrationStatus(ADC1));//等待复位校准结束
	ADC_StartCalibration(ADC1);//开启AD校准
	while(ADC_GetCalibrationStatus(ADC1));//等待校准结束
}


u16 Get_Adc(void)
{
	ADC_RegularChannelConfig(ADC1,ADC_Channel_12,1,ADC_SampleTime_239Cycles5);
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==0);
	return ADC_GetConversionValue(ADC1);
}


u16 Get_Adc_Average(u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=Get_Adc();
		delay_ms(5);	
	}
	return temp_val/times;
}
