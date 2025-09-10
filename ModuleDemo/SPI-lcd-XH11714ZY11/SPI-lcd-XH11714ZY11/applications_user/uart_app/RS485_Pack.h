#ifndef _RS485_PACK_H_
#define _RS485_PACK_H_


#include "RS485_api.h"


#define RS485_Write_Str(a, b) uart_key_write(a, b)

// 485命令
#if 1
#define slaveAddr1 0x02
#define slaveAddr2 0x02
#define slaveAddr3 0x03

#define slaveCMDReadReg 0x03
#define slaveCMDWriteReg 0x06

#define masterCMDReadReg  0x03
#define masterCMDWriteReg 0x06


#endif

#define RS485_DATA_SIZE RX_DATA_LEN

typedef struct
{
    uint8_t DeviceAddr;
    uint8_t DeviceCmd;
    uint16_t DeviceReg;
    uint16_t DeviceRegLen;
    uint8_t crch;
    uint8_t crcl;
    uint8_t nodeNum;
    struct slaveRS485_rx_t *nextNode_t;
} slaveRS485_rx_t;

typedef struct
{
    uint8_t DeviceAddr;
    uint8_t DeviceCmd;
    uint8_t DeviceLen;
    uint8_t *data;
    uint16_t crc;
    // struct slaveRS485_tx_t * nextNode_t;

} slaveRS485_tx_t;

typedef struct
{
    uint8_t DeviceAddr;
    uint8_t DeviceCmd;
    uint8_t DeivceLen;
    uint8_t *data;
    uint8_t crch;
    uint8_t crcl;
    uint8_t nodeNum;
    struct rxRS485_0x03_t *nextNode_t;
    /* data */
} rxRS485_0x03_t;

typedef struct
{
    uint8_t DeviceAddr;
    uint8_t DeviceCmd;
    uint16_t reg;
    uint16_t reglen;
    /* data */
} txRS485_0x03_t;

uint16_t rs485_crc(uint8_t *data, uint16_t length);
void freerxRS485List(rxRS485_0x03_t *head);
//
//
/*master*/
void masterRS485_set0x03_data(uint8_t addr, uint8_t cmd, uint16_t reg, uint16_t len);
void masterRS485_send_0x03(uint8_t *data);
void masterRS485_send_0x06(uint8_t addr, uint8_t cmd, uint16_t reg, uint16_t len);
void masterRS485_send_0x06__(uint8_t *data);
void masterRS485_read_0x03(uint8_t *data);
void allocMasterRS485CmdData(rxRS485_0x03_t *masterData);
void masterRS485_RX_SEND_TEST(void);
void masterRS485_RX_TEST(void);
//
//
/*slave*/
void slaveRS485_set0x03_data(uint8_t addr, uint8_t cmd, uint16_t len, uint8_t *data);
void slaveRS485_set0x06_data(uint8_t addr, uint8_t cmd, uint16_t len, uint8_t *data);
void slaveRS485_send_0x03(slaveRS485_tx_t *slaveRS485_Send);
void slaveRS485_read_0x03(uint8_t *data);
void allocSlaveRS485CmdData(slaveRS485_rx_t *slaveData);
void allocSlaveRS485RegData(slaveRS485_rx_t *slaveData);
void writeSlaveRS485RegData(slaveRS485_rx_t *slaveData);
void slaveRS485_RX_SEND_TEST(void);

#endif

