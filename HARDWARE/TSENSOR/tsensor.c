#include "tsensor.h"
#include "delay.h"
#include "sys.h"

void T_Adc_Init(void)
{
	ADC_InitTypeDef ADC_InitStru;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);

	ADC_DeInit(ADC1);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	ADC_InitStru.ADC_ContinuousConvMode=DISABLE;//不连续转换，单次转换
	ADC_InitStru.ADC_DataAlign=ADC_DataAlign_Right;//右对齐
	ADC_InitStru.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;//软件触发
	ADC_InitStru.ADC_Mode=ADC_Mode_Independent;//独立模式
	ADC_InitStru.ADC_NbrOfChannel=1;//序列长度
	ADC_InitStru.ADC_ScanConvMode=DISABLE;//不使用扫描模式
	ADC_Init(ADC1,&ADC_InitStru);
	
	ADC_TempSensorVrefintCmd(ENABLE);
	
	ADC_Cmd(ADC1,ENABLE);
	
	ADC_ResetCalibration(ADC1);//使能复位校准
	while(ADC_GetResetCalibrationStatus(ADC1));//等待复位校准结束
	ADC_StartCalibration(ADC1);//开启AD校准
	while(ADC_GetCalibrationStatus(ADC1));//等待校准结束
}

u16 T_Get_Adc(void)
{
	ADC_RegularChannelConfig(ADC1,ADC_Channel_16,1,ADC_SampleTime_239Cycles5);
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==0);
	return ADC_GetConversionValue(ADC1);
}	

u16 T_Get_Adc_Average(u8 times)
{
	u32 temp_val=0;
	u8 t;
	for(t=0;t<times;t++)
	{
		temp_val+=T_Get_Adc();
		delay_ms(5);	
	}
	return temp_val/times;
}

float Get_Temprate(void)
{
	u16 adcx;//12位数字信号
	float vsense;//转换为电压值
	float temprate;//转换为实际温度值
	adcx=T_Get_Adc_Average(20);
	vsense=(float)adcx*3.3/4096;
	temprate=(1.43-vsense)/0.0043+25;
	return temprate;
}
