#ifndef __LCD_INIT_H
#define __LCD_INIT_H

#include "sys.h"

// 定义LCD引脚宏
#define LCD_PEN_PIN								GPIO_Pin_10
#define LCD_GPIO_PORT_PEN					GPIOD
#define LCD_CS2_PIN									GPIO_Pin_11
#define LCD_GPIO_PORT_CS2					GPIOD
#define LCD_CS1_PIN									GPIO_Pin_12
#define LCD_GPIO_PORT_CS1					GPIOD
#define LCD_MISO_PIN								GPIO_Pin_13
#define LCD_GPIO_PORT_MISO				GPIOD
#define LCD_BLK_PIN									GPIO_Pin_14
#define LCD_GPIO_PORT_BLK					GPIOD
#define LCD_DC_PIN									GPIO_Pin_15
#define LCD_GPIO_PORT_DC						GPIOD
#define LCD_RES_PIN									GPIO_Pin_6
#define LCD_GPIO_PORT_RES					GPIOC
#define LCD_MOSI_PIN								GPIO_Pin_7
#define LCD_GPIO_PORT_MOSI				GPIOC
#define LCD_CLK_PIN									GPIO_Pin_8
#define LCD_GPIO_PORT_CLK					GPIOC

#define USE_HORIZONTAL 3  //设置横屏或者竖屏显示 0或1为竖屏 2或3为横屏

#if USE_HORIZONTAL==0||USE_HORIZONTAL==1
#define LCD_W 240
#define LCD_H 320

#else
#define LCD_W 320
#define LCD_H 240
#endif

//-----------------LCD端口定义---------------- 
#define LCD_SCLK_Clr() GPIO_ResetBits(LCD_GPIO_PORT_CLK,LCD_CLK_PIN)//SCL=SCLK
#define LCD_SCLK_Set() GPIO_SetBits(LCD_GPIO_PORT_CLK,LCD_CLK_PIN)
#define LCD_MOSI_Clr() GPIO_ResetBits(LCD_GPIO_PORT_MOSI,LCD_MOSI_PIN)//SDA=MOSI
#define LCD_MOSI_Set() GPIO_SetBits(LCD_GPIO_PORT_MOSI,LCD_MOSI_PIN)
#define LCD_RES_Clr()  GPIO_ResetBits(LCD_GPIO_PORT_RES,LCD_RES_PIN)//RES
#define LCD_RES_Set()  GPIO_SetBits(LCD_GPIO_PORT_RES,LCD_RES_PIN)
#define LCD_DC_Clr()   GPIO_ResetBits(LCD_GPIO_PORT_DC,LCD_DC_PIN)//DC
#define LCD_DC_Set()   GPIO_SetBits(LCD_GPIO_PORT_DC,LCD_DC_PIN)
#define LCD_BLK_Clr()  GPIO_ResetBits(LCD_GPIO_PORT_BLK,LCD_BLK_PIN)//BLK
#define LCD_BLK_Set()  GPIO_SetBits(LCD_GPIO_PORT_BLK,LCD_BLK_PIN)
#define LCD_CS_Clr()   GPIO_ResetBits(LCD_GPIO_PORT_CS1,LCD_CS1_PIN)//CS1
#define LCD_CS_Set()   GPIO_SetBits(LCD_GPIO_PORT_CS1,LCD_CS1_PIN)

void LCD_GPIO_Init(void);//初始化GPIO
void LCD_Writ_Bus(u8 dat);//模拟SPI时序
void LCD_WR_DATA8(u8 dat);//写入一个字节
void LCD_WR_DATA(u16 dat);//写入两个字节
void LCD_WR_REG(u8 dat);//写入一个指令
void LCD_Address_Set(u16 x1,u16 y1,u16 x2,u16 y2);//设置坐标函数
void LCD_Init(void);//LCD初始化
#endif




