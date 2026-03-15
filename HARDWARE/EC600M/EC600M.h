#ifndef __EC600M_H
#define __EC600M_H

#include "usart.h"
#include "delay.h"
#include "stdbool.h"

//定义4G模块复位引脚
#define EC600M_RESET_GPIO_PIN            		GPIO_Pin_11
#define EC600M_RESET_GPIO_PORT					GPIOE
#define EC600M_RESET_GPIO_CLK          		    RCC_APB2Periph_GPIOE

//定义4G模块串口
#define  EC600M_uart  												 4
#define  EC600M_USART_TxStr   								 UART4TxStr
#define  EC600M_USART_TxChar 								 UART4TxChar
#define  EC600M_USART_RX_BUF  	 						 UART4_RX_BUF
#define  EC600M_USART_REC_LEN  	 						 USART_REC_LEN
#define  Flag_EC600M_Usart_Receive  	  					 Flag_Uart4_Receive
#define  CLR_EC600M_BUF 	  									  CLR_Buf4

// 定义4G初始化AT命令
#define AT_COMMAND_TEST "AT\r\n"		//测试模块是否响应
#define AT_COMMAND_CIMI "AT+CIMI\r\n"		//获取SIM卡的IMSI号码
#define AT_COMMAND_CGATT "AT+CGATT=1\r\n"		//激活GPRS网络附着
#define AT_COMMAND_CGATT_QUERY "AT+CGATT?\r\n"		//查询当前的GPRS网络附着状态
#define AT_COMMAND_CGPADDR "AT+CGPADDR\r\n"			//获取当前的PDP地址（IP地址）
#define AT_COMMAND_GSN "AT+GSN\r\n"		//获取模块的IMEI号码

// 定义MQTT参数
#define MQTT_SERVER_IP "111.230.92.227"
#define MQTT_SERVER_PORT "1883"
#define MQTT_CLIENT_ID "S&D342V16QJ8OW1&385&34"
#define MQTT_USERNAME "admin"
#define MQTT_PASSWORD "admin123"
#define MQTT_PUBLISH_TOPIC "/385/D342V16QJ8OW1/property/post"
#define MQTT_SUBSCRIBE_TOPIC "/385/D342V16QJ8OW1/function/get"

// 定义MQTT相关命令
//配置MQTT接收模式为自动接收
#define AT_COMMAND_QMTCFG_RECV_MODE "AT+QMTCFG=\"recv/mode\",0,0,1\r\n"
//设置MQTT的keepalive时间（单位为秒)
#define AT_COMMAND_QMTCFG_KEEPALIVE "AT+QMTCFG=\"keepalive\",0,60\r\n"
//打开MQTT连接，连接到指定的MQTT服务器
#define AT_COMMAND_QMTOPEN "AT+QMTOPEN=0,\"" MQTT_SERVER_IP "\"," MQTT_SERVER_PORT "\r\n"
//连接到MQTT服务器，使用指定的客户端ID、用户名和密码
#define AT_COMMAND_QMTCONN "AT+QMTCONN=0,\"" MQTT_CLIENT_ID "\",\"" MQTT_USERNAME "\",\"" MQTT_PASSWORD "\"\r\n"
//发布消息到指定的MQTT主题
#define AT_COMMAND_QMTPUB "AT+QMTPUB=0,0,0,0,\"" MQTT_PUBLISH_TOPIC "\"\r\n"
//订阅指定的MQTT主题
#define AT_COMMAND_QMTSUB "AT+QMTSUB=0,1,\"" MQTT_SUBSCRIBE_TOPIC "\",0\r\n"

extern bool flag_EC600M_init_done;

// 初始化4G模块的函数
void EC600M_RST_GPIO_Config(void);
void EC600M_RESET(void);
void Init_4G(void);
void  MQTT_Init(void);
void EC600M_Send_Data(char* data);
void mqtt_process_at_command(char* command);

extern char IMEI_4G[17];	

extern int device_mode;              // 0 = 关闭自动控制, 1 = 开启自动控制
extern float auto_temp_threshold;    // 温度自动控制阀值



#endif
