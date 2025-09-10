#include "RS485_Master_test.h"
#include "../ui_app/ui_task.h"
Air_Data_t globalAir_Data;
washingType_t gloWashing_t;
extern DatMsg_t RDatMSG;
extern DatMsg_t WDatMSG;

void AirDataReply_(slaveRS485_rx_t *ReplyData, slaveRS485_tx_t *sendData)
{
    uint8_t allLen = ReplyData->DeviceRegLen * 2; // 有效数据+ 头帧 + 校验
    uint8_t *tempData = (uint8_t *)pvPortMalloc(allLen);

    for (uint8_t i = 0; i < allLen; i++)
    {
        *(tempData + i) = *((uint8_t *)(&globalAir_Data) + i);
    }
    slaveRS485_set0x03_data(ReplyData->DeviceAddr, ReplyData->DeviceCmd, ReplyData->DeviceRegLen * 2, (uint8_t *)tempData);
    slaveRS485_send_0x03(sendData);
   vPortFree(tempData);
}

void AirDataWrite(slaveRS485_rx_t *writeData, slaveRS485_tx_t *sendData)
{
    uint16_t tempreg = writeData->DeviceReg;
    uint16_t tempdata = writeData->DeviceRegLen;
    uint8_t tempLen = 4;
    uint8_t *tempwrite = (uint8_t *)pvPortMalloc(tempLen);

    *((uint16_t *)(&globalAir_Data) + tempreg) = tempdata;
    *(tempwrite) = writeData->DeviceReg >> 8;
    *(tempwrite + 1) = writeData->DeviceReg & 0xff;
    *(tempwrite + 2) = writeData->DeviceRegLen >> 8;
    *(tempwrite + 3) = writeData->DeviceReg & 0xff;
    slaveRS485_set0x06_data(writeData->DeviceAddr, writeData->DeviceCmd, tempLen, (uint8_t *)tempwrite);
    slaveRS485_send_0x03(sendData);
   vPortFree(tempwrite);
}


void washingDataReply_(slaveRS485_rx_t *ReplyData, slaveRS485_tx_t *sendData)
{
    uint8_t allLen = ReplyData->DeviceRegLen * 2; // 有效数据+ 头帧 + 校验
    uint8_t *tempData = (uint8_t *)pvPortMalloc(allLen);

    for (uint8_t i = 0; i < allLen; i++)
    {
        *(tempData + i) = *((uint8_t *)(&globalAir_Data) + i);
    }
    slaveRS485_set0x03_data(ReplyData->DeviceAddr, ReplyData->DeviceCmd, ReplyData->DeviceRegLen * 2, (uint8_t *)tempData);
    slaveRS485_send_0x03(sendData);
   vPortFree(tempData);
}

void washingDataWrite(slaveRS485_rx_t *writeData, slaveRS485_tx_t *sendData)
{
    uint16_t tempreg = writeData->DeviceReg;
    uint16_t tempdata = writeData->DeviceRegLen;
    uint8_t tempLen = 4;
    uint8_t *tempwrite = (uint8_t *)pvPortMalloc(tempLen);

    *((uint16_t *)(&globalAir_Data) + tempreg) = tempdata;
    *(tempwrite) = writeData->DeviceReg >> 8;
    *(tempwrite + 1) = writeData->DeviceReg & 0xff;
    *(tempwrite + 2) = writeData->DeviceRegLen >> 8;
    *(tempwrite + 3) = writeData->DeviceReg & 0xff;
    slaveRS485_set0x06_data(writeData->DeviceAddr, writeData->DeviceCmd, tempLen, (uint8_t *)tempwrite);
    slaveRS485_send_0x03(sendData);
   vPortFree(tempwrite);
}

void washingReadData(rxRS485_0x03_t *PumpData)
{
    uint8_t allLen = PumpData->DeivceLen;
    uint8_t *src = PumpData->data;
    uint16_t *dst = (uint16_t *)&gloWashing_t;
    // 方法1: 手动调整字节序
    for (uint8_t i = 0; i < allLen / 2; i++)
    {
        // 假设src中的数据是大端序排列（高字节在前）
        dst[i] = (src[i * 2] << 8) | src[i * 2 + 1];
    }
    task_Update485DataToRdData((uint16_t *)&gloWashing_t);
}

void washing0x06Data(rxRS485_0x03_t *masterData)
{
    task_Pack0x06Handle(masterData);
}
