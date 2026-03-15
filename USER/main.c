#include "stm32f10x.h" 
#include "delay.h" 
#include "usart.h"
#include "timer.h"
#include "EC600M.h"
#include "sensor.h"
#include "led.h"
#include "lcd.h"
#include "lcd_init.h"
#include "key.h"
#include "beep.h"
#include <stdlib.h>
#include <stdio.h>
#include "rc522.h"
#include <string.h>


int main(void)
{
	vu8 key=0;
	delay_init();	    	 				//延时函数初始化	
	Usart1_Init(115200);			//下载口、调试端口
	Uart4_Init(115200);			 	//串口4接4G模块
	Uart5_Init(9600);			 		//串口5接RS485
	TIM3_Int_Init(999,7199);		//开启定时器3，计数100ms	
 	LED_Init();			//LED端口初始化
	KEY_Init();         //初始化与按键连接
	BEEP_Init();        //初始化蜂鸣器	
	BEEP=0;							//关闭蜂鸣器
	EC600M_RST_GPIO_Config();
	LCD_Init();					//LCD初始化 
	LED1_ON();					//关闭LED1
	int LED1 = 0;
	LED2_ON();					//关闭LED2
	int LED2 = 0;
	LED3_ON();					//关闭LED3
	int LED3 = 0;
	LCD_Fill(0,0,320,240,BLACK);//清屏
	
	char json_buffer[512];  // 分配足够大的缓冲区
	char uid_str[32];			//初始化UID
	
	LCD_ShowString(0,0,"4G",WHITE,BLACK,16,0);//显示字符串	
	LCD_ShowChinese(0+16,0,"初始化",WHITE,BLACK,16,0);
	Init_4G();//初始化4G模块
	MQTT_Init();	//MQTT初始化	
	RC522_Init();
   printf("RC522 Ready!\r\n");

   uint8_t ver = RC522_ReadRegister(RC522_REG_VERSION);
   printf("RC522 Version = 0x%02X\r\n", ver);
		// === RFID debug  ===
	printf("=== RC522 Debug ===\r\n");
	printf("Version    = 0x%02X\r\n", RC522_ReadRegister(0x37));
	printf("TxControl  = 0x%02X\r\n", RC522_ReadRegister(0x14));
	printf("TxASK      = 0x%02X\r\n", RC522_ReadRegister(0x15));
	printf("Mode       = 0x%02X\r\n", RC522_ReadRegister(0x11));
	printf("====================\r\n");
	// ==================================
	
	if(flag_EC600M_init_done)
	{
		LCD_ShowChinese(0+16,0,"已连接！",WHITE,BLACK,16,0);
	}
	else
	{
		LCD_ShowChinese(0+16,0,"初始化失败！",WHITE,BLACK,16,0);
	}
	LCD_ShowString(0,0+16*1,"MQTT:",WHITE,BLACK,16,0);//显示字符串
	LCD_ShowString(80,0+16*1,MQTT_SERVER_IP,WHITE,BLACK,16,0);//显示字符串
	LCD_ShowChinese(0,0+16*2,"发布主题：",WHITE,BLACK,16,0);
	LCD_ShowString(80,0+16*2,MQTT_PUBLISH_TOPIC,WHITE,BLACK,16,0);//显示字符串
	LCD_ShowChinese(0,0+16*3,"订阅主题：",WHITE,BLACK,16,0);
	LCD_ShowString(80,0+16*3,MQTT_SUBSCRIBE_TOPIC,WHITE,BLACK,16,0);//显示字符串	
	
	LCD_ShowChinese(0,16+16*4,"传感器数据：",WHITE,BLACK,16,0);
	LCD_ShowChinese(0,16+16*5,"温度：    ℃",WHITE,BLACK,16,0);
	LCD_ShowChinese(0,16+16*6,"湿度：    ％",WHITE,BLACK,16,0);
	
	LCD_ShowChinese(0,16*2+16*7,"受控设备状态：",WHITE,BLACK,16,0);

	while(1)
	{		
	if((Flag_EC600M_Usart_Receive) && (!Count_Timer3_value_UART4_receive_timeout))//如果串口4接收到数据且超时
   {
       Flag_EC600M_Usart_Receive=0;
		mqtt_process_at_command((char *)EC600M_USART_RX_BUF);
   }	
	SOIL_temperature_humidity_readdata();
   delay_ms(500);
	if((Flag_RS485_Usart_Receive) && (!Count_Timer3_value_UART5_receive_timeout))//如果串口5接收到数据且超时
   {
       Flag_RS485_Usart_Receive=0;
       SOIL_temperature_humidity_CRC16((unsigned char *)RS485_USART_RX_BUF);
   }
	printf("SOIL_temperature : %.2f ℃\r\n",SOIL_temperature);
	printf("SOIL_humidity : %.2f %%\r\n",SOIL_humidity);
	printf("BEEL: %d",BEEP);
	// 使用 sprintf 函数将 double 类型转换为字符串
	sprintf(SOIL_temperature_str, "%.1f", SOIL_temperature);
	sprintf(SOIL_humidity_str, "%.1f", SOIL_humidity);
	LCD_ShowString(0+48,16+80, (const uint8_t *)SOIL_temperature_str,WHITE,BLACK,16,0);
	LCD_ShowString(0+48,16+96,(const uint8_t *)SOIL_humidity_str,WHITE,BLACK,16,0);
		
	//获取当前LED状态
	if(LED1_IS_ON()) {
	LCD_ShowString(0,16*2+16*8,"LED1:ON  ",WHITE,BLACK,16,0);
		LED1 = 1;
	}else{
		LCD_ShowString(0,16*2+16*8,"LED1:OFF",WHITE,BLACK,16,0);
		LED1 = 0;
	}
	if(LED2_IS_ON()) {
	LCD_ShowString(0,16*2+16*9,"LED2:ON  ",WHITE,BLACK,16,0);
		LED2 = 1;
	}else{
		LCD_ShowString(0,16*2+16*9,"LED2:OFF",WHITE,BLACK,16,0);
		LED2 = 0;
	}
	if(LED3_IS_ON()) {
	LCD_ShowString(0,16*2+16*10,"LED3:ON  ",WHITE,BLACK,16,0);
	LED3 = 1;
	}else{
		LCD_ShowString(0,16*2+16*10,"LED3:OFF",WHITE,BLACK,16,0);
		LED3 = 0;
	}
	
		//获取当前BEEP状态
	if(BEEP_IS_ON()){
		LCD_ShowString(0,16*2+16*11,"BEEP:ON  ",WHITE,BLACK,16,0);
		}else{
		LCD_ShowString(0,16*2+16*11,"BEEP:OFF",WHITE,BLACK,16,0);
		}
	
		
		//温度阀值
		// device_mode = 1 才允许温度自动控制
	if(device_mode == 1)
	{
		if(SOIL_temperature >= auto_temp_threshold){
			LED3_ON();
			BEEP = 1;
		} else {
			LED3_OFF();
			BEEP = 0;
		}
	}


	
		
		//RFID读取UID
		uint8_t tagType[2];
		RC522_Card_t card;

		if (RC522_Request(PICC_REQIDL, tagType) == MI_OK)
		{
				printf("Find card! Type: %02X %02X\r\n", tagType[0], tagType[1]);

				if (RC522_Anticoll(&card) == MI_OK)
				{
						printf("UID: %02X %02X %02X %02X\r\n",
						card.uid[0], card.uid[1], card.uid[2], card.uid[3]);
					snprintf(uid_str, sizeof(uid_str), 
         "%02X %02X %02X %02X ",
         card.uid[0], card.uid[1], card.uid[2], card.uid[3]);
					LCD_ShowString(0,16*2+16*12,(u8*)uid_str,WHITE,BLACK,16,0);
					BEEP=1;
					delay_ms(1000);
					BEEP=0;
				}
		}
		else
		{
			LCD_ShowString(0,16*2+16*12,"RFID:No Card   ",WHITE,BLACK,16,0);
				printf("No Card\r\n");
		}
		
	// 使用snprintf（更安全，避免缓冲区溢出）
//	snprintf(json_buffer, sizeof(json_buffer), 
//		"{\"TEM\":%.1f,\"HUM\":%.1f,\"L1\":%d,\"L2\":%d,\"L3\":%d,\"BEEP\":%d,\"UID\":%s}",
//         SOIL_temperature, SOIL_humidity,LED1, LED2, LED3, BEEP, (uid_str[0] == '\0') ? "0" : uid_str);
	snprintf(json_buffer, sizeof(json_buffer),
    "[{\"id\":\"air_temperature\",\"value\":%.1f},"
    "{\"id\":\"air_humidity\",\"value\":%.1f},"
    "{\"id\":\"led1_state\",\"value\":%d},"
    "{\"id\":\"led2_state\",\"value\":%d},"
    "{\"id\":\"led3_state\",\"value\":%d},"
    "{\"id\":\"beep_state\",\"value\":%d},"
    "{\"id\":\"uid\",\"value\":\"%s\"]",
    SOIL_temperature, SOIL_humidity, LED1, LED2, LED3, BEEP, uid_str);
		
	memset(uid_str, 0, sizeof(uid_str)); //清空UID
	
	
	
   printf("土壤温湿度数据: %s\r\n", json_buffer);

	//按键设置
	key=KEY_Scan(0);	//得到键值
		if(key)
	{						   
		switch(key)
		{				 
			case KEY1_PRES:	//控制蜂鸣器响					
				BEEP=1;
				break;
			case KEY2_PRES:	//控制蜂鸣器不响
				BEEP=0;
				break;
			case KEY3_PRES:	//控制LED1翻转
				LED1_TOGGLE();
				break;				
			case KEY4_PRES:	//控制LED2翻转
				LED2_TOGGLE();
				break;				
			case KEY5_PRES:	//控制LED3翻转
				LED3_TOGGLE();
				//当按下按键 → 自动切换到手动模式
				break;				
			case KEY6_PRES:	//控制LED1、LED2、LED3翻转
				LED1_TOGGLE();
				LED2_TOGGLE();
				LED3_TOGGLE();
				break;				
//				//可修改为控制是否自动
//			if(device_mode == 1)
//			{
//				// 自动 → 关闭自动（切换到手动模式）
//				device_mode = 0;
//				printf("按键关闭自动模式（进入手动控制）\r\n");
//				LCD_ShowString(0, 16*2+16*13, "AUTO:OFF", WHITE, BLACK, 16, 0);
//			}
//			else
//			{
//				// 手动 → 开启自动（允许自动恢复控制）
//				device_mode = 1;
//				printf("按键开启自动模式\r\n");
//				LCD_ShowString(0, 16*2+16*13, "AUTO:ON ", WHITE, BLACK, 16, 0);
//			}
//			break;
		}
	}else delay_ms(10);
	
	if(Flag_timer_5S)//5S时间到
	{
		Flag_timer_5S=0;
		CLR_EC600M_BUF();   // 清空旧数据
		EC600M_Send_Data(json_buffer);//4G发送数据
   }

	SOIL_temperature = 0;
	SOIL_humidity = 0;
	
	}
	
}
