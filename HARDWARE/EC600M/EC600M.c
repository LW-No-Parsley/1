#include "EC600M.h"
#include "led.h"
#include "lcd.h"
#include "lcd_init.h"
#include "beep.h"
#include <string.h>

int device_mode = 0;            // 默认关闭自动控制
float auto_temp_threshold = 28; // 默认阀值，可自行设定


char IMEI_4G[17]; // IMEI码为15个字符，加上'\0'占16个字符
static char *strx = 0;  // 返回值指针判断
static volatile int cuntdelay = 0;
bool flag_EC600M_init_done = 0;

void EC600M_RST_GPIO_Config(void) 
{
    GPIO_InitTypeDef GPIO_InitStructure;
    // 开启 GPIOE 外设时钟
    RCC_APB2PeriphClockCmd(EC600M_RESET_GPIO_CLK, ENABLE);
    // 配置 GPIOE 的 Pin11 为推挽输出模式
    GPIO_InitStructure.GPIO_Pin = EC600M_RESET_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 速度 50MHz
    GPIO_Init(EC600M_RESET_GPIO_PORT, &GPIO_InitStructure);
}

void EC600M_RESET(void) {
    // 将复位引脚拉高（高电平）
    GPIO_SetBits(EC600M_RESET_GPIO_PORT, EC600M_RESET_GPIO_PIN);
    // 延时一段时间，确保模块响应
	delay_ms(50);
    // 将复位引脚拉低（低电平）
    GPIO_ResetBits(EC600M_RESET_GPIO_PORT, EC600M_RESET_GPIO_PIN);
	delay_ms(50);
}

// 初始化4G模块的函数
void Init_4G(void) {
    unsigned int i;
	//复位4G模块
	EC600M_RESET();	
	delay_ms(3000);
    // 测试4G模块
    EC600M_USART_TxStr(AT_COMMAND_TEST);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_TEST);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 获取SIM卡号
    EC600M_USART_TxStr(AT_COMMAND_CIMI);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_CIMI);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 激活网络
    EC600M_USART_TxStr(AT_COMMAND_CGATT);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_CGATT);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 查询激活状态
    EC600M_USART_TxStr(AT_COMMAND_CGATT_QUERY);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+CGATT: 1");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_CGATT_QUERY);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+CGATT: 1");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 获取PDP地址
    EC600M_USART_TxStr(AT_COMMAND_CGPADDR);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_CGPADDR);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 获取IMEI码
    EC600M_USART_TxStr(AT_COMMAND_GSN);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    if (strx) {
        for (i = 0; i < 15; i++) {
            IMEI_4G[i] = EC600M_USART_RX_BUF[9 + i];
        }
        IMEI_4G[15] = '\0';
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;
}

void MQTT_Init(void) {
    // 配置接收模式
    EC600M_USART_TxStr(AT_COMMAND_QMTCFG_RECV_MODE);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_QMTCFG_RECV_MODE);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 配置keepalive时间
    EC600M_USART_TxStr(AT_COMMAND_QMTCFG_KEEPALIVE);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_QMTCFG_KEEPALIVE);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"OK");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 开启MQTT服务器连接
    EC600M_USART_TxStr(AT_COMMAND_QMTOPEN);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTOPEN: 0,0");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_QMTOPEN);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTOPEN: 0,0");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 登录MQTT服务器
    EC600M_USART_TxStr(AT_COMMAND_QMTCONN);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTCONN: 0,0,0");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_QMTCONN);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTCONN: 0,0,0");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;
	
	 // 订阅指定的MQTT主题
    EC600M_USART_TxStr(AT_COMMAND_QMTSUB);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTSUB: 0");
    while (strx == NULL && cuntdelay < 50) {
        CLR_EC600M_BUF();
        EC600M_USART_TxStr(AT_COMMAND_QMTSUB);
        delay_ms(100);
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTSUB: 0");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 发布消息
    EC600M_USART_TxStr(AT_COMMAND_QMTPUB);
    delay_ms(100);
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)">");
    while (strx == NULL && cuntdelay < 50) {
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)">");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;

    // 发送测试消息
    EC600M_USART_TxStr("test99 Connection successful\r\n");
    EC600M_USART_TxChar(0x1A);//发送结束符
	
	delay_ms(500);
	 strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTPUB: 0,0,0");
    while (strx == NULL && cuntdelay < 50) {
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTPUB: 0,0,0");
		cuntdelay++;
    }
    CLR_EC600M_BUF();
	cuntdelay = 0;
	
	if (strx != NULL) {
            // 发送成功
			flag_EC600M_init_done = 1;
            USART1TxStr("4G连接成功\r\n");
        } else {
            // 发送失败
			flag_EC600M_init_done = 0;
            USART1TxStr("4G连接失败\r\n");
        }
}

void EC600M_Send_Data(char* data) 
{
    // 发送数据到MQTT
    EC600M_USART_TxStr(AT_COMMAND_QMTPUB);
    delay_ms(100);

    // 等待模块准备好接收数据
    strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)">");
    while (strx == NULL && cuntdelay < 50) {
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)">");
        cuntdelay++;
    }
    CLR_EC600M_BUF();
    cuntdelay = 0;
	
	 if (strx != NULL) {
    // 发送数据
    char safe[256];
    strncpy(safe, data, 255);
    safe[255] = 0;

    EC600M_USART_TxStr(safe);
    EC600M_USART_TxChar(0x1A); // 发送结束符
	
	delay_ms(200);
	 strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTPUB: 0,0,0");
    while (strx == NULL && cuntdelay < 50) {
        strx = strstr((const char*)EC600M_USART_RX_BUF, (const char*)"+QMTPUB: 0,0,0");
		cuntdelay++;
    }
    CLR_EC600M_BUF();
	cuntdelay = 0;
	
	if (strx != NULL) {
            // 发送成功
            USART1TxStr("数据发送成功\r\n");
        } else {
            // 发送失败
            USART1TxStr("数据发送失败\r\n");
        }
    } else {
        // 模块未准备好接收数据
        USART1TxStr("模块未准备好接收数据\r\n");
    }
}

void mqtt_process_at_command(char* command)
{
    // 1. 找到 JSON 起始位置（第一个 '['）
    char* json_start = strchr(command, '[');
    if(json_start == NULL){
        printf("未找到 JSON 数据\n");
        CLR_EC600M_BUF();
        return;
    }

    // 2. 提取 JSON（复制到临时缓冲区）
    char json_buf[256];
    strncpy(json_buf, json_start, sizeof(json_buf) - 1);
    json_buf[255] = '\0';

    // 3. 解析 id 字段
    char id[16] = {0};
    char* id_pos = strstr(json_buf, "\"id\"");
    if(id_pos){
        sscanf(id_pos, "\"id\":\"%15[^\"]\"", id);
    } else {
        printf("JSON 无 id 字段\n");
    }

    // 4. 解析 value 字段
    char value[8] = {0};
    char* value_pos = strstr(json_buf, "\"value\"");
    if(value_pos){
        sscanf(value_pos, "\"value\":\"%7[^\"]\"", value);
    } else {
        printf("JSON 无 value 字段\n");
    }

    // 5. 控制 LED
    if(strcmp(id, "led1") == 0){
        if(strcmp(value, "1") == 0){
            LED1_ON();
            LCD_ShowString(0,16*2+16*8,"LED1:ON ",WHITE,BLACK,16,0);
            printf("LED1亮\r\n");
        }else{
            LED1_OFF();
            LCD_ShowString(0,16*2+16*8,"LED1:OFF",WHITE,BLACK,16,0);
            printf("LED1灭\r\n");
        }
    }
    else if(strcmp(id, "led2") == 0){
        if(strcmp(value, "1") == 0){
            LED2_ON();
            LCD_ShowString(0,16*2+16*9,"LED2:ON ",WHITE,BLACK,16,0);
            printf("LED2亮\r\n");
        }else{
            LED2_OFF();
            LCD_ShowString(0,16*2+16*9,"LED2:OFF",WHITE,BLACK,16,0);
            printf("LED2灭\r\n");
        }
    }
    else if(strcmp(id, "led3") == 0){
        if(strcmp(value, "1") == 0){
            LED3_ON();
            LCD_ShowString(0,16*2+16*10,"LED3:ON ",WHITE,BLACK,16,0);
            printf("LED3亮\r\n");
        }else{
            LED3_OFF();
            LCD_ShowString(0,16*2+16*10,"LED3:OFF",WHITE,BLACK,16,0);
            printf("LED3灭\r\n");
        }
    }else if(strcmp(id, "beep") == 0){
        if(strcmp(value, "1") == 0){
            BEEP = 1;
            LCD_ShowString(0,16*2+16*11,"BEEP:ON  ",WHITE,BLACK,16,0);
            printf("BEEP响\r\n");
        }else{
            BEEP = 0;
            LCD_ShowString(0,16*2+16*11,"BEEP:OFF",WHITE,BLACK,16,0);
            printf("BEEP灭\r\n");
        }
    }else if(strcmp(id, "device") == 0){
        // value = 0 → 关闭自动
        if(strcmp(value, "0") == 0){
            device_mode = 0;
            printf("自动控制关闭\n");
        }
        // value = 1 → 开启自动
        else if(strcmp(value, "1") == 0){
            device_mode = 1;
            printf("自动控制开启\n");
            // 解析 tmp 阀值
            char* tmp_pos = strstr(json_buf, "\"tmp\"");
            if(tmp_pos){
                float tmp_v = 0;
                sscanf(tmp_pos, "\"tmp\":%f", &tmp_v);

                if(tmp_v > 0){
                    auto_temp_threshold = tmp_v;
                    printf("新的自动阀值为 %.2f\n", auto_temp_threshold);
                }
            }
        }
    }else{
        printf("未知的 id=%s\n", id);
    }

    CLR_EC600M_BUF();
}


// void mqtt_process_at_command(char* command) 
// {	
// 	 // 构建接收到led1_on消息的完整字符串
//     char led1_on_cmd[64];
//     snprintf(led1_on_cmd, sizeof(led1_on_cmd), "+QMTRECV: 0,0,\"%s\",7,\"led1_on\"", MQTT_SUBSCRIBE_TOPIC);
//     // 构建接收到led1_off消息的完整字符串
//     char led1_off_cmd[64];
//     snprintf(led1_off_cmd, sizeof(led1_off_cmd), "+QMTRECV: 0,0,\"%s\",8,\"led1_off\"", MQTT_SUBSCRIBE_TOPIC);
	
// 	// 构建接收到led2_on消息的完整字符串
//     char led2_on_cmd[64];
//     snprintf(led2_on_cmd, sizeof(led2_on_cmd), "+QMTRECV: 0,0,\"%s\",7,\"led2_on\"", MQTT_SUBSCRIBE_TOPIC);
//     // 构建接收到led2_off消息的完整字符串
//     char led2_off_cmd[64];
//     snprintf(led2_off_cmd, sizeof(led2_off_cmd), "+QMTRECV: 0,0,\"%s\",8,\"led2_off\"", MQTT_SUBSCRIBE_TOPIC);

// 	// 构建接收到led3_on消息的完整字符串
//     char led3_on_cmd[64];
//     snprintf(led3_on_cmd, sizeof(led3_on_cmd), "+QMTRECV: 0,0,\"%s\",7,\"led3_on\"", MQTT_SUBSCRIBE_TOPIC);

//     // 构建接收到led3_off消息的完整字符串
//     char led3_off_cmd[64];
//     snprintf(led3_off_cmd, sizeof(led3_off_cmd), "+QMTRECV: 0,0,\"%s\",8,\"led3_off\"", MQTT_SUBSCRIBE_TOPIC);
	
// 	// 检查是否接收到命令
//     if (strstr((const char*)command, (const char*)led1_on_cmd) != NULL) 	//接收到数据
// 	{
// 		LED1_ON();		
// 		LCD_ShowString(0,16*2+16*8,"LED1:ON ",WHITE,BLACK,16,0);
// 		printf("LED1亮\r\n");
// 	}
// 	else if (strstr((const char*)command, (const char*)led1_off_cmd) != NULL) 	//接收到数据
// 	{
// 		LED1_OFF();
// 		LCD_ShowString(0,16*2+16*8,"LED1:OFF",WHITE,BLACK,16,0);
// 		printf("LED1灭\r\n");
// 	}
// 	else if (strstr((const char*)command, (const char*)led2_on_cmd) != NULL) 	//接收到数据
// 	{
// 		LED2_ON();
// 		LCD_ShowString(0,16*2+16*9,"LED2:ON ",WHITE,BLACK,16,0);
// 		printf("LED2亮\r\n");
// 	}
// 	else if (strstr((const char*)command, (const char*)led2_off_cmd) != NULL) 	//接收到数据
// 	{
// 		LED2_OFF();
// 		LCD_ShowString(0,16*2+16*9,"LED2:OFF",WHITE,BLACK,16,0);
// 		printf("LED2灭\r\n");
// 	}
// 		else if (strstr((const char*)command, (const char*)led3_on_cmd) != NULL) 	//接收到数据
// 	{
// 		LED3_ON();
// 		LCD_ShowString(0,16*2+16*10,"LED3:ON ",WHITE,BLACK,16,0);
// 		printf("LED3亮\r\n");
// 	}
// 	else if (strstr((const char*)command, (const char*)led3_off_cmd) != NULL) 	//接收到数据
// 	{
// 		LED3_OFF();
// 		LCD_ShowString(0,16*2+16*10,"LED3:OFF",WHITE,BLACK,16,0);
// 		printf("LED3灭\r\n");
// 	}
	
// 	// 清除USART接收缓冲区
// 	CLR_EC600M_BUF();
// }
