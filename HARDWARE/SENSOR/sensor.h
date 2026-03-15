#ifndef __SENSOR_H
#define __SENSOR_H

#include "usart.h"

//定义RS485串口
#define  RS485_uart  												 5
#define  RS485_USART_TxStr   								 UART5TxStr
#define  RS485_USART_TxChar 								 UART5TxChar
#define  RS485_USART_TxData_hex						 UART5TxData_hex
#define  RS485_USART_RX_BUF  	 						 UART5_RX_BUF
#define  RS485_USART_REC_LEN  	 						 USART_REC_LEN
#define  Flag_RS485_Usart_Receive  	  					 Flag_Uart5_Receive
#define  CLR_RS485_USART_BUF 	  				  	 	CLR_Buf5

// 声明全局变量
extern double SOIL_temperature;
extern double SOIL_humidity;
extern char SOIL_temperature_str[16];
extern char SOIL_humidity_str[16];

void SOIL_temperature_humidity_readdata(void);
void SOIL_temperature_humidity_CRC16(unsigned char* data);

unsigned short GetQuickCRC16(unsigned char * pBuffer, int Length);


#endif
