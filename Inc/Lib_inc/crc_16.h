#ifndef CRC_16_H
#define CRC_16_H

#include "stdint.h"

uint16_t crc16_ccitt(uint8_t *q, uint16_t len);

unsigned short N_CRC16(const unsigned char *puchMsg, unsigned short  usDataLen );

uint16_t CRC16_Modbus(uint8_t *pbuf,uint16_t length);
#endif

