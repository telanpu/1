#ifndef __CRC_MODBUS_H
#define __CRC_MODBUS_H

#include "stdint.h"


uint16_t CRC16_Modbus(uint8_t *pbuf, uint16_t length);

#endif
