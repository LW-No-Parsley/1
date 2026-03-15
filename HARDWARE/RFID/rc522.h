/**
 * @file    rc522.h
 * @brief   RC522 RFID模块驱动程序头文件
 * @details 用于STM32F103C8单片机
 * @author  Claude
 * @date    2025-04-10
 */
 
#ifndef RC522_H
#define RC522_H
 
#include "stm32f10x.h"
#include <stdint.h>
 
/* RC522引脚定义 */
#define RC522_CS_PORT       GPIOE
#define RC522_CS_PIN        GPIO_Pin_2

#define RC522_SCK_PORT      GPIOE
#define RC522_SCK_PIN       GPIO_Pin_3

#define RC522_MOSI_PORT     GPIOE
#define RC522_MOSI_PIN      GPIO_Pin_4

#define RC522_MISO_PORT     GPIOE
#define RC522_MISO_PIN      GPIO_Pin_5

#define RC522_RST_PORT      GPIOE
#define RC522_RST_PIN       GPIO_Pin_6
// --- CS ?? ---
#define RC522_CS_LOW()     GPIO_ResetBits(RC522_CS_PORT, RC522_CS_PIN)
#define RC522_CS_HIGH()    GPIO_SetBits(RC522_CS_PORT, RC522_CS_PIN)

// --- RST ?? ---
#define RC522_RST_LOW()    GPIO_ResetBits(RC522_RST_PORT, RC522_RST_PIN)
#define RC522_RST_HIGH()   GPIO_SetBits(RC522_RST_PORT, RC522_RST_PIN)

/* RC522寄存器定义 */
#define RC522_REG_COMMAND         0x01
#define RC522_REG_COM_IE_N        0x02
#define RC522_REG_DIV_IE_N        0x03
#define RC522_REG_COM_IRQ         0x04
#define RC522_REG_DIV_IRQ         0x05
#define RC522_REG_ERROR           0x06
#define RC522_REG_STATUS1         0x07
#define RC522_REG_STATUS2         0x08
#define RC522_REG_FIFO_DATA       0x09
#define RC522_REG_FIFO_LEVEL      0x0A
#define RC522_REG_CONTROL         0x0C
#define RC522_REG_BIT_FRAMING     0x0D
#define RC522_REG_COLL            0x0E
#define RC522_REG_MODE            0x11
#define RC522_REG_TX_MODE         0x12
#define RC522_REG_RX_MODE         0x13
#define RC522_REG_TX_CONTROL      0x14
#define RC522_REG_TX_ASK          0x15
#define RC522_REG_CRC_RESULT_H    0x21
#define RC522_REG_CRC_RESULT_L    0x22
#define RC522_REG_MOD_WIDTH       0x24
#define RC522_REG_TYPE_B          0x25
#define RC522_REG_SERIAL_SPEED    0x26
#define RC522_REG_VERSION         0x37
 
/* RC522命令定义 */
#define RC522_CMD_IDLE            0x00    // 取消当前命令
#define RC522_CMD_MEM             0x01    // 存储数据到FIFO缓冲区
#define RC522_CMD_GENERATE_RANDOM 0x02    // 生成随机数
#define RC522_CMD_CALC_CRC        0x03    // CRC计算
#define RC522_CMD_TRANSMIT        0x04    // 数据传输
#define RC522_CMD_NO_CMD_CHANGE   0x07    // 无命令改变
#define RC522_CMD_RECEIVE         0x08    // 接收数据
#define RC522_CMD_TRANSCEIVE      0x0C    // 发送并接收数据
#define RC522_CMD_MF_AUTHENT      0x0E    // Mifare认证
#define RC522_CMD_SOFT_RESET      0x0F    // 软复位
 
/* Mifare命令 */
#define PICC_REQIDL               0x26    // 寻找未进入休眠状态的卡
#define PICC_REQALL               0x52    // 寻找所有卡
#define PICC_ANTICOLL             0x93    // 防冲撞
#define PICC_SElECTTAG            0x93    // 选择卡
#define PICC_AUTHENT1A            0x60    // 认证密钥A
#define PICC_AUTHENT1B            0x61    // 认证密钥B
#define PICC_READ                 0x30    // 读块
#define PICC_WRITE                0xA0    // 写块
#define PICC_DECREMENT            0xC0    // 扣款
#define PICC_INCREMENT            0xC1    // 充值
#define PICC_RESTORE              0xC2    // 将块中的数据传输到缓冲区
#define PICC_TRANSFER             0xB0    // 保存缓冲区中的数据
#define PICC_HALT                 0x50    // 休眠
 
/* 错误码 */
#define MI_OK                     0
#define MI_NOTAGERR               1
#define MI_ERR                    2
 
/* 定义卡类型结构体 */
typedef struct {
    uint8_t uid[4];               // 卡片UID
    uint8_t sak;                  // 卡片类型标识
} RC522_Card_t;
 
/**
 * @brief   初始化RC522模块
 * @details 配置SPI接口和GPIO引脚，初始化RC522模块
 * @return  无
 */
void RC522_Init(void);
 
/**
 * @brief   重置RC522模块
 * @details 通过硬件复位引脚和软件复位命令重置RC522
 * @return  无
 */
void RC522_Reset(void);
 
/**
 * @brief   向RC522寄存器写入数据
 * @param   addr RC522寄存器地址
 * @param   val  要写入的值
 * @return  无
 */
void RC522_WriteRegister(uint8_t addr, uint8_t val);
 
/**
 * @brief   从RC522寄存器读取数据
 * @param   addr RC522寄存器地址
 * @return  读取到的寄存器值
 */
uint8_t RC522_ReadRegister(uint8_t addr);
 
/**
 * @brief   设置RC522寄存器位
 * @param   addr RC522寄存器地址
 * @param   mask 要设置的位掩码
 * @return  无
 */
void RC522_SetRegisterBits(uint8_t addr, uint8_t mask);
 
/**
 * @brief   清除RC522寄存器位
 * @param   addr RC522寄存器地址
 * @param   mask 要清除的位掩码
 * @return  无
 */
void RC522_ClearRegisterBits(uint8_t addr, uint8_t mask);
 
/**
 * @brief   计算CRC校验码
 * @param   pInData 输入数据指针
 * @param   len     数据长度
 * @param   pOutData 输出CRC结果指针(2字节)
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_CalculateCRC(uint8_t *pInData, uint8_t len, uint8_t *pOutData);
 
/**
 * @brief   与卡片通信
 * @details 发送命令并接收卡片响应
 * @param   cmd      命令
 * @param   pInData  要发送的数据
 * @param   inLen    发送数据长度
 * @param   pOutData 接收数据缓冲区
 * @param   pOutLen  接收数据长度指针
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_CommunicateWithCard(uint8_t cmd, uint8_t *pInData, uint8_t inLen, uint8_t *pOutData, uint8_t *pOutLen);
 
/**
 * @brief   请求卡片
 * @details 寻找卡片并返回卡片类型
 * @param   reqMode  请求模式(PICC_REQIDL或PICC_REQALL)
 * @param   pTagType 卡片类型(2字节)
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_Request(uint8_t reqMode, uint8_t *pTagType);
 
/**
 * @brief   防冲撞检测
 * @details 读取卡片序列号
 * @param   pCard RC522_Card_t结构体指针，用于存储卡片信息
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_Anticoll(RC522_Card_t *pCard);
 
/**
 * @brief   选择卡片
 * @details 选择指定UID的卡片进行后续操作
 * @param   pCard RC522_Card_t结构体指针，包含卡片UID信息
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_SelectTag(RC522_Card_t *pCard);
 
/**
 * @brief   验证卡片密钥
 * @param   authMode 认证模式(PICC_AUTHENT1A或PICC_AUTHENT1B)
 * @param   blockAddr 块地址
 * @param   pKey     密钥(6字节)
 * @param   pCard    卡片信息
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_Auth(uint8_t authMode, uint8_t blockAddr, uint8_t *pKey, RC522_Card_t *pCard);
 
/**
 * @brief   读取数据块
 * @param   blockAddr 块地址
 * @param   pData    数据缓冲区(16字节)
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_ReadBlock(uint8_t blockAddr, uint8_t *pData);
 
/**
 * @brief   写入数据块
 * @param   blockAddr 块地址
 * @param   pData    要写入的数据(16字节)
 * @return  执行状态码，MI_OK表示成功
 */
uint8_t RC522_WriteBlock(uint8_t blockAddr, uint8_t *pData);
 
/**
 * @brief   中止卡片通信
 * @details 使卡片进入休眠状态
 * @return  执行状态码
 */
uint8_t RC522_Halt(void);
 
/**
 * @brief   关闭RC522天线
 * @return  无
 */
void RC522_AntennaOff(void);
 
/**
 * @brief   开启RC522天线
 * @return  无
 */
void RC522_AntennaOn(void);
 
#endif /* RC522_H */
