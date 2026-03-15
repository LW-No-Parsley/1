/**
 * @file    rc522.c
 * @brief   RC522 RFID?????????
 * @details ??STM32F103C8???
 * @author  Claude
 * @date    2025-04-10
 */
 
#include "rc522.h"
#include "stm32f10x.h"
#include <stdint.h>
 
/**
 * @brief  SPI??/??????
 * @param  data ??????
 * @return ??????
 */
static void SoftSPI_Delay(void)
{
    for(volatile int i=0; i<200; i++);
}

static uint8_t RC522_SPITransfer(uint8_t data)
{
    uint8_t received = 0;

    for (int i = 0; i < 8; i++)
    {
        // ?? MOSI ??(??????)
        if (data & 0x80)
            GPIO_SetBits(RC522_MOSI_PORT, RC522_MOSI_PIN);
        else
            GPIO_ResetBits(RC522_MOSI_PORT, RC522_MOSI_PIN);

        data <<= 1;

        // ????? —— ? MISO
        GPIO_SetBits(RC522_SCK_PORT, RC522_SCK_PIN);
        SoftSPI_Delay();

        received <<= 1;
        if (GPIO_ReadInputDataBit(RC522_MISO_PORT, RC522_MISO_PIN))
            received |= 1;

        // ????? —— ?? MOSI(???????)
        GPIO_ResetBits(RC522_SCK_PORT, RC522_SCK_PIN);
        SoftSPI_Delay();
    }

    return received;
}


 
/**
 * @brief  ???RC522??
 */
void RC522_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);

    // SCK / MOSI / CS / RST = ??
    GPIO_InitStructure.GPIO_Pin = RC522_CS_PIN | RC522_SCK_PIN |
                                  RC522_MOSI_PIN | RC522_RST_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    // MISO = ??
    GPIO_InitStructure.GPIO_Pin = RC522_MISO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOE, &GPIO_InitStructure);

    RC522_CS_HIGH();
    RC522_RST_HIGH();
    delay_ms(10);

    // ???
    RC522_Reset();

    // ******** ?????? ********
    RC522_WriteRegister(RC522_REG_TX_ASK, 0x40); // 100% ASK ????
    RC522_WriteRegister(RC522_REG_MODE, 0x3D);   // CRC ???
    RC522_SetRegisterBits(RC522_REG_TX_CONTROL, 0x03); // ???
    // ********************************

    delay_ms(5);
}

 
/**
 * @brief  ??RC522??
 */
void RC522_Reset(void)
{
    // ???
    RC522_RST_HIGH();
    delay_us(1);
    RC522_RST_LOW();
    delay_us(1);
    RC522_RST_HIGH();
    delay_us(1);
    
    // ???
    RC522_WriteRegister(RC522_REG_COMMAND, RC522_CMD_SOFT_RESET);
    
    // ??????
    delay_ms(50);
    
    // ??????
    RC522_WriteRegister(RC522_REG_MODE, 0x3D);
    
    // ???????
    RC522_WriteRegister(RC522_REG_CONTROL, 0x10);  // T0Control
    RC522_WriteRegister(RC522_REG_COM_IRQ, 0x00);  // ??????
    RC522_WriteRegister(RC522_REG_DIV_IRQ, 0x00);  // ????????
}
 
/**
 * @brief  ?RC522???????
 * @param  addr RC522?????
 * @param  val  ?????
 */
void RC522_WriteRegister(uint8_t addr, uint8_t val)
{
    // ?????0XXXXXX0????????0
    addr = (addr << 1) & 0x7E;
    
    RC522_CS_LOW();                // ??RC522
    RC522_SPITransfer(addr);       // ????
    RC522_SPITransfer(val);        // ????
    RC522_CS_HIGH();               // ????
}
 
/**
 * @brief  ?RC522???????
 * @param  addr RC522?????
 * @return ????????
 */
uint8_t RC522_ReadRegister(uint8_t addr)
{
    uint8_t val;
    
    // ?????1XXXXXX0????????1
    addr = ((addr << 1) & 0x7E) | 0x80;
    
    RC522_CS_LOW();                // ??RC522
    RC522_SPITransfer(addr);       // ????
    val = RC522_SPITransfer(0x00); // ????
    RC522_CS_HIGH();               // ????
    
    return val;
}
 
/**
 * @brief  ??RC522????
 * @param  addr RC522?????
 * @param  mask ???????
 */
void RC522_SetRegisterBits(uint8_t addr, uint8_t mask)
{
    uint8_t tmp;
    tmp = RC522_ReadRegister(addr);
    RC522_WriteRegister(addr, tmp | mask);
}
 
/**
 * @brief  ??RC522????
 * @param  addr RC522?????
 * @param  mask ???????
 */
void RC522_ClearRegisterBits(uint8_t addr, uint8_t mask)
{
    uint8_t tmp;
    tmp = RC522_ReadRegister(addr);
    RC522_WriteRegister(addr, tmp & (~mask));
}
 
/**
 * @brief  ??CRC???
 * @param  pInData ??????
 * @param  len     ????
 * @param  pOutData ??CRC????(2??)
 * @return ??????MI_OK????
 */
uint8_t RC522_CalculateCRC(uint8_t *pInData, uint8_t len, uint8_t *pOutData)
{
    uint8_t status, i, n;
    
    // ??CRC_IRQ????
    RC522_ClearRegisterBits(RC522_REG_DIV_IRQ, 0x04);
    
    // ??FIFO???
    RC522_SetRegisterBits(RC522_REG_FIFO_LEVEL, 0x80);
    
    // ?????FIFO
    for (i = 0; i < len; i++) {
        RC522_WriteRegister(RC522_REG_FIFO_DATA, *(pInData + i));
    }
    
    // ??CRC????
    RC522_WriteRegister(RC522_REG_COMMAND, RC522_CMD_CALC_CRC);
    
    // ??CRC????
    i = 0xFF;
    do {
        n = RC522_ReadRegister(RC522_REG_DIV_IRQ);
        i--;
    } while ((i != 0) && !(n & 0x04));  // CRCIrq = 1??????
    
    // ??CRC????
    if (i != 0) {
        pOutData[0] = RC522_ReadRegister(RC522_REG_CRC_RESULT_L);
        pOutData[1] = RC522_ReadRegister(RC522_REG_CRC_RESULT_H);
        status = MI_OK;
    } else {
        status = MI_ERR;
    }
    
    return status;
}
 
/**
 * @brief  ?????
 * @param  cmd      ??
 * @param  pInData  ??????
 * @param  inLen    ??????
 * @param  pOutData ???????
 * @param  pOutLen  ????????
 * @return ??????MI_OK????
 */
uint8_t RC522_CommunicateWithCard(uint8_t cmd, uint8_t *pInData, uint8_t inLen, uint8_t *pOutData, uint8_t *pOutLen)
{
    uint8_t status = MI_ERR;
    uint8_t irqEn = 0x00;
    uint8_t waitIRq = 0x00;
    uint8_t lastBits;
    uint8_t n;
    uint8_t i;
    
    switch (cmd) {
        case RC522_CMD_MF_AUTHENT:   // Mifare??
            irqEn = 0x12;            // ???????????
            waitIRq = 0x10;          // ??????
            break;
        case RC522_CMD_TRANSCEIVE:   // ???????
            irqEn = 0x77;            // ??????????????????
            waitIRq = 0x30;          // ???????????
            break;
        default:
            break;
    }
    
    // ??????
    RC522_WriteRegister(RC522_REG_COM_IE_N, irqEn | 0x80); // ??????
    
    // ??????
    RC522_ClearRegisterBits(RC522_REG_COM_IRQ, 0x80);      // ????????
    RC522_SetRegisterBits(RC522_REG_FIFO_LEVEL, 0x80);     // ??FIFO
    
    // ????
    RC522_WriteRegister(RC522_REG_COMMAND, RC522_CMD_IDLE);  // ??????
    
    // ?????FIFO
    for (i = 0; i < inLen; i++) {
        RC522_WriteRegister(RC522_REG_FIFO_DATA, pInData[i]);
    }
    
    // ????
    RC522_WriteRegister(RC522_REG_COMMAND, cmd);
    
    // ???????????????????
    if (cmd == RC522_CMD_TRANSCEIVE) {
        RC522_SetRegisterBits(RC522_REG_BIT_FRAMING, 0x80); // ??????
    }
    
    // ??????
    i = 2000; // ????????????????25ms
    do {
        n = RC522_ReadRegister(RC522_REG_COM_IRQ);
        i--;
    } while ((i != 0) && !(n & 0x01) && !(n & waitIRq)); // ??????
    
    // ?????
    RC522_ClearRegisterBits(RC522_REG_BIT_FRAMING, 0x80);
    
    // ????????
    if (i != 0) {
        // ?????????
        if (!(RC522_ReadRegister(RC522_REG_ERROR) & 0x1B)) {
            status = MI_OK;
            
            // ??????
            if (n & 0x08) {
                status = MI_ERR;
            }
            
            // ????????
            if (cmd == RC522_CMD_TRANSCEIVE) {
                n = RC522_ReadRegister(RC522_REG_FIFO_LEVEL);
                lastBits = RC522_ReadRegister(RC522_REG_CONTROL) & 0x07;
                
                if (lastBits) {
                    *pOutLen = (n - 1) * 8 + lastBits;
                } else {
                    *pOutLen = n * 8;
                }
                
                if (n == 0) {
                    n = 1;
                }
                
                if (n > 16) {
                    n = 16;
                }
                
                // ?FIFO??????
                for (i = 0; i < n; i++) {
                    pOutData[i] = RC522_ReadRegister(RC522_REG_FIFO_DATA);
                }
                
                // ???????????
                if (n == 0) {
                    status = MI_ERR;
                }
            }
        } else {
            status = MI_ERR;
        }
    }
    
    return status;
}
 
/**
 * @brief  ????
 * @param  reqMode  ????(PICC_REQIDL?PICC_REQALL)
 * @param  pTagType ????(2??)
 * @return ??????MI_OK????
 */
uint8_t RC522_Request(uint8_t reqMode, uint8_t *pTagType)
{
    uint8_t status;
    uint8_t data_to_send[1];
    uint8_t recv_data[16];
    uint8_t recv_bits;
    
    // ??MIFARECrypto1On?
    RC522_ClearRegisterBits(RC522_REG_STATUS2, 0x08);
    
    // ?????????
    RC522_WriteRegister(RC522_REG_BIT_FRAMING, 0x07);  // 7?
    
    // ??????
    data_to_send[0] = reqMode;
    
    // ??????
    status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, data_to_send, 1, recv_data, &recv_bits);
    
    // ????????????????
    if ((status == MI_OK) && (recv_bits == 0x10)) {
        *pTagType = recv_data[0];
        *(pTagType + 1) = recv_data[1];
    } else {
        status = MI_ERR;
    }
    
    return status;
}
 
/**
 * @brief  ?????
 * @param  pCard RC522_Card_t??????????????
 * @return ??????MI_OK????
 */
uint8_t RC522_Anticoll(RC522_Card_t *pCard)
{
    uint8_t status;
    uint8_t i, check_sum = 0;
    uint8_t serial_in[2];
    uint8_t serial_out[16];
    uint8_t recv_bits;
    
    // ??MIFARECrypto1On?
    RC522_ClearRegisterBits(RC522_REG_STATUS2, 0x08);
    
    // ??BitFraming??????CRC??????
    RC522_WriteRegister(RC522_REG_BIT_FRAMING, 0x00);
    
    // ???????
    serial_in[0] = PICC_ANTICOLL;  // ?????
    serial_in[1] = 0x20;           // NVB - 0x20???????????
    
    // ???????
    status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, serial_in, 2, serial_out, &recv_bits);
    
    // ??????
    if (status == MI_OK) {
        // ??????????UID
        if (recv_bits >= 0x28){
            // ?????
            for (i = 0; i < 4; i++) {
                pCard->uid[i] = serial_out[i];
                check_sum ^= serial_out[i];  // ????
            }
            
            // ?????????
            if (check_sum != serial_out[4]) {
                status = MI_ERR;
            }
        } else {
            status = MI_ERR;
        }
    }
    
    return status;
}
 
/**
 * @brief  ????
 * @param  pCard RC522_Card_t??????????UID??
 * @return ??????MI_OK????
 */
uint8_t RC522_SelectTag(RC522_Card_t *pCard)
{
    uint8_t status;
    uint8_t i;
    uint8_t buffer[9];
    uint8_t recv_data[16];
    uint8_t recv_bits;
    
    // ????????
    buffer[0] = PICC_SElECTTAG;  // ??????
    buffer[1] = 0x70;            // NVB - 0x70??7?????
    
    // ??UID??????
    for (i = 0; i < 4; i++) {
        buffer[i+2] = pCard->uid[i];
    }
    
    // ?????BCC
    buffer[6] = buffer[2] ^ buffer[3] ^ buffer[4] ^ buffer[5]; // BCC??
    
    // ??CRC
    status = RC522_CalculateCRC(buffer, 7, &buffer[7]);
    
    if (status == MI_OK) {
        // ????????
        status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, buffer, 9, recv_data, &recv_bits);
        
        // ???????????SAK
        if ((status == MI_OK) && (recv_bits == 0x08)) {
            pCard->sak = recv_data[0];  // ??SAK?
            return recv_data[0];
        } else {
            return 0;
        }
    }
    
    return 0;
}
 
/**
 * @brief  ??????
 * @param  authMode ????(PICC_AUTHENT1A?PICC_AUTHENT1B)
 * @param  blockAddr ???
 * @param  pKey     ??(6??)
 * @param  pCard    ????
 * @return ??????MI_OK????
 */
uint8_t RC522_Auth(uint8_t authMode, uint8_t blockAddr, uint8_t *pKey, RC522_Card_t *pCard)
{
    uint8_t status;
    uint8_t buffer[12];
    uint8_t recv_data[16];
    uint8_t recv_bits;
    
    // ??????
    buffer[0] = authMode;      // ????(A?B)
    buffer[1] = blockAddr;     // ???
    
    // ??????????
    for (uint8_t i = 0; i < 6; i++) {
        buffer[i+2] = *(pKey+i);
    }
    
    // ????UID??????
    for (uint8_t i = 0; i < 4; i++) {
        buffer[i+8] = pCard->uid[i];
    }
    
    // ??????
    status = RC522_CommunicateWithCard(RC522_CMD_MF_AUTHENT, buffer, 12, recv_data, &recv_bits);
    
    // ??MIFARECrypto1On?????
    if ((status != MI_OK) || !(RC522_ReadRegister(RC522_REG_STATUS2) & 0x08)) {
        status = MI_ERR;
    }
    
    return status;
}
 
/**
 * @brief  ?????
 * @param  blockAddr ???
 * @param  pData    ?????(16??)
 * @return ??????MI_OK????
 */
uint8_t RC522_ReadBlock(uint8_t blockAddr, uint8_t *pData)
{
    uint8_t status;
    uint8_t buffer[4];
    uint8_t recv_bits;
    
    // ??????
    buffer[0] = PICC_READ;      // ????
    buffer[1] = blockAddr;      // ???
    
    // ??CRC
    status = RC522_CalculateCRC(buffer, 2, &buffer[2]);
    
    if (status == MI_OK) {
        // ??????
        status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, buffer, 4, pData, &recv_bits);
        
        // ??????????
        if ((status != MI_OK) || (recv_bits != 0x90)) {
            status = MI_ERR;
        }
    }
    
    return status;
}
 
/**
 * @brief  ?????
 * @param  blockAddr ???
 * @param  pData    ??????(16??)
 * @return ??????MI_OK????
 */
uint8_t RC522_WriteBlock(uint8_t blockAddr, uint8_t *pData)
{
    uint8_t status;
    uint8_t buffer[18];
    uint8_t recv_data[16];
    uint8_t recv_bits;
    
    // ??????
    buffer[0] = PICC_WRITE;     // ????
    buffer[1] = blockAddr;      // ???
    
    // ??CRC
    status = RC522_CalculateCRC(buffer, 2, &buffer[2]);
    
    if (status == MI_OK) {
        // ??????
        status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, buffer, 4, recv_data, &recv_bits);
        
        // ??????????????(ACK)
        if ((status == MI_OK) && (recv_bits == 4) && ((recv_data[0] & 0x0F) == 0x0A)) {
            // ??????16?????CRC
            for (uint8_t i = 0; i < 16; i++) {
                buffer[i] = *(pData+i);
            }
            
            // ??CRC
            status = RC522_CalculateCRC(buffer, 16, &buffer[16]);
            
            if (status == MI_OK) {
                // ????
                status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, buffer, 18, recv_data, &recv_bits);
                
                // ????????(ACK)
                if ((status != MI_OK) || (recv_bits != 4) || ((recv_data[0] & 0x0F) != 0x0A)) {
                    status = MI_ERR;
                }
            }
        } else {
            status = MI_ERR;
        }
    }
    
    return status;
}
 
/**
 * @brief  ??????
 * @return ?????
 */
uint8_t RC522_Halt(void)
{
    uint8_t status;
    uint8_t buffer[4];
    uint8_t recv_data[16];
    uint8_t recv_bits;
    
    // ??????
    buffer[0] = PICC_HALT;      // ????
    buffer[1] = 0;              // ???0
    
    // ??CRC
    status = RC522_CalculateCRC(buffer, 2, &buffer[2]);
    
    if (status == MI_OK) {
        // ??????
        status = RC522_CommunicateWithCard(RC522_CMD_TRANSCEIVE, buffer, 4, recv_data, &recv_bits);
    }
    
    // ?????????????????????????????
    
    return status;
}
 
/**
 * @brief  ??RC522??
 */
void RC522_AntennaOff(void)
{
    // ????????????
    RC522_ClearRegisterBits(RC522_REG_TX_CONTROL, 0x03);
}
 
/**
 * @brief  ??RC522??
 */
void RC522_AntennaOn(void)
{
    uint8_t value;
    
    // ?????
    value = RC522_ReadRegister(RC522_REG_TX_CONTROL);
    
    // ???????????
    if (!(value & 0x03)) {
        RC522_SetRegisterBits(RC522_REG_TX_CONTROL, 0x03);
    }
}
 
