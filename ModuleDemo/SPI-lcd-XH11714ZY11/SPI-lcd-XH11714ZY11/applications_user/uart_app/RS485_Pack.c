#include "RS485_Pack.h"
#include "RS485_Master_test.h"

txRS485_0x03_t txRS485_0x03;
rxRS485_0x03_t rxRS485_0x03 = {
    .nextNode_t = NULL,
};
slaveRS485_rx_t slaveRS485_rx = {
    .nextNode_t = NULL,
};
slaveRS485_tx_t slaveRS485_tx = {
    //.nextNode_t = NULL,
};

uint16_t rs485_crc(uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFF; // CRC 初始值
    uint16_t crch = 0;
    uint16_t crcl = 0;
    for (uint16_t i = 0; i < length; i++)
    {
        crc ^= (uint16_t)data[i]; // 按字节异或
        for (uint8_t j = 0; j < 8; j++)
        {
            if (crc & 0x0001)
            {                  // 如果最低位是 1
                crc >>= 1;     // 右移 1 位
                crc ^= 0xA001; // 与多项式 0xA001（0x8005 的位反转）异或
            }
            else
            {
                crc >>= 1; // 直接右移 1 位
            }
        }
    }
    crch = crc << 8 & 0xff00;
    crcl = crc >> 8 & 0xff;
    crc = crch | crcl;
    return crc;
}

void freerxRS485List(rxRS485_0x03_t *head)
{
    rxRS485_0x03_t *current = head->nextNode_t;
    rxRS485_0x03_t *next;
    while (current != NULL)
    {
        // printf("clear_node\r\n");
        next = current->nextNode_t; // 先保存下一个节点
       vPortFree(current->data);
       vPortFree(current); // 释放当前节点
        current = next; // 移动到下一个节点
    }
    head->nextNode_t = current;
}

void masterRS485_set0x03_data(uint8_t addr, uint8_t cmd, uint16_t reg, uint16_t len)
{
    txRS485_0x03.DeviceAddr = addr;
    txRS485_0x03.DeviceCmd = cmd;
    txRS485_0x03.reg = reg;
    txRS485_0x03.reglen = len;
}

void masterRS485_send_0x03(uint8_t *data)
{
    uint8_t send_data[8] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01};

    memcpy(((uint8_t *)send_data), data, 6);
    uint16_t send_crc = rs485_crc(data, 6);
    send_data[6] = send_crc >> 8 & 0xff;
    send_data[7] = send_crc & 0xff;
    RS485_Write_Str((uint8_t *)send_data, 8);
}

void masterRS485_read_0x03(uint8_t *data)
{
    uint8_t index_num = 0;
    uint16_t compcrc = 0;
    uint16_t readcrc = 0;
    uint8_t tempNodeNum;
    rxRS485_0x03_t *temprxRS485_0x03;
    uint16_t maxI = 0;

    // 进来之前先清除所有节点

    freerxRS485List(&rxRS485_0x03);
    uint8_t *tempRevice = getRS485_RXBUF();
    for (uint8_t i = 0; i < RS485_DATA_SIZE; i++)
    {
        if ((data[i + 1] == slaveCMDReadReg || data[i + 1] == slaveCMDWriteReg) && data[i] == slaveAddr1)
        {
            if (data[i + 1] == slaveCMDReadReg && i + data[i + 2] < RS485_DATA_SIZE)
            {
                compcrc = rs485_crc((uint8_t *)(data + i), data[i + 2] + 3);
                readcrc = (uint16_t)(data[i + data[i + 2] + 3]) << 8 | (uint16_t)(data[i + data[i + 2] + 4]);
                printf("\r\n compcrc = %x, readcrc = %x, readLen = %d\r\n", compcrc, readcrc, data[i + 2]);
                if (compcrc == readcrc)
                {
                    //// 校验成功, 开始拆包
                    temprxRS485_0x03 = (rxRS485_0x03_t *)pvPortMalloc(sizeof(rxRS485_0x03_t)); // 创建新节点
                    temprxRS485_0x03->nextNode_t = rxRS485_0x03.nextNode_t;              // 新建节点指向旧节点
                               
                    temprxRS485_0x03->DeviceAddr = data[i];
                    temprxRS485_0x03->DeviceCmd = data[i + 1];
                    temprxRS485_0x03->DeivceLen = data[i + 2];
                    if(data[i + 2] > 0)
                    {
                        uint8_t *tempDataq = (uint8_t *)pvPortMalloc(data[i + 2]);
                        for (uint8_t j = 0; j < data[i + 2]; j++)
                        {
                            tempDataq[j] = data[i + 3 + j];
                        }
                        temprxRS485_0x03->data = tempDataq;

                        if (tempNodeNum + 1 <= 20)
                        {
                            rxRS485_0x03.nextNode_t = temprxRS485_0x03; // 头指针指向新节点
                            temprxRS485_0x03->nodeNum = tempNodeNum + 1;
                        }
                        else
                        {
                            if (temprxRS485_0x03 != NULL)
                            {
                                vPortFree(tempDataq);
                                vPortFree(temprxRS485_0x03);
                            }
                        }
                    }
                    else 
                    {
                        vPortFree(temprxRS485_0x03);
                    }
                }
            }
            else if(data[i + 1] == slaveCMDWriteReg && (i + 7 < RS485_DATA_SIZE))
            {
                compcrc = rs485_crc((uint8_t *)(data + i), 6);
                readcrc = (uint16_t)(data[i + 6]) << 8 | (uint16_t)(data[i + 7]);
                printf("W: compcrc = %x, readcrc = %x", compcrc, readcrc);
                if (compcrc == readcrc)
                {
                    temprxRS485_0x03 = (rxRS485_0x03_t *)pvPortMalloc(sizeof(rxRS485_0x03_t));    // 创建新节点
                    temprxRS485_0x03->nextNode_t = rxRS485_0x03.nextNode_t;                       // 新建节点指向旧节点

                    temprxRS485_0x03->DeviceAddr = data[i];                                               // 获取设备地址
                    temprxRS485_0x03->DeviceCmd = data[i + 1];                                                    // 获取命令
                    uint8_t *tempDatax = (uint8_t *)pvPortMalloc(4);
                    for (uint8_t c = 0; c < 4; c ++)
                    {
                        tempDatax[c] = data[i + 2 + c];
                    }
                    temprxRS485_0x03->data = tempDatax;
                    if (tempNodeNum + 1 <= 20)
                    {
                        rxRS485_0x03.nextNode_t = temprxRS485_0x03; // 头指针指向新节点
                        temprxRS485_0x03->nodeNum = tempNodeNum + 1;
                    }
                    else
                    {
                        if (temprxRS485_0x03 != NULL)
                        {
                           vPortFree(tempDatax);
                           vPortFree(temprxRS485_0x03);
                        }
                    }
                }
            }
        }
    }

    clearRS485_RXBUF(RS485_DATA_SIZE - 1);
    //memset(tempRevice, 0, sizeof(tempRevice));
}

void masterRS485_send_0x06(uint8_t addr, uint8_t cmd, uint16_t reg, uint16_t len)
{
    txRS485_0x03.DeviceAddr = addr;
    txRS485_0x03.DeviceCmd = cmd;
    txRS485_0x03.reg = reg;
    txRS485_0x03.reglen = len;
}

void masterRS485_send_0x06__(uint8_t *data)
{
    uint8_t send_data[8] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01};

    memcpy(((uint8_t *)send_data), data, 6);
    uint16_t send_crc = rs485_crc(data, 6);
    send_data[6] = send_crc >> 8 & 0xff;
    send_data[7] = send_crc & 0xff;
    RS485_Write_Str((uint8_t *)send_data, 8);
}

void allocMasterRS485CmdData(rxRS485_0x03_t *masterData)
{
    rxRS485_0x03_t *head = masterData;
    rxRS485_0x03_t *next = masterData->nextNode_t;

    while (next != NULL)
    {
        head = next;             // 头指针指向下一个节点
        next = head->nextNode_t; // 下一个节点指向下下个节点
        if (head->DeviceCmd == masterCMDReadReg)
        {
            washingReadData(head);
        }
        else if (head->DeviceCmd == masterCMDWriteReg)
        {
            washing0x06Data(head);
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
void slaveRS485_set0x03_data(uint8_t addr, uint8_t cmd, uint16_t len, uint8_t *data)
{
    slaveRS485_tx.DeviceAddr = addr;
    slaveRS485_tx.DeviceCmd = cmd;
    slaveRS485_tx.DeviceLen = len;
    uint8_t *tempData = (uint8_t *)pvPortMalloc(len + 3);
    slaveRS485_tx.data = data;
    *(tempData) = addr;
    *(tempData + 1) = cmd;
    *(tempData + 2) = len;
    for (uint8_t i = 0 + 3; i < len + 3; i++)
    {
        *(tempData + i) = *(data + i - 3);
    }
    slaveRS485_tx.crc = rs485_crc((uint8_t *)tempData, len + 3);
}
void slaveRS485_send_0x03(slaveRS485_tx_t *slaveRS485_Send)
{
    uint8_t all_len = 3 + slaveRS485_Send->DeviceLen + 2;
    uint8_t *send_data = (uint8_t *)pvPortMalloc(all_len); // 总长度: 3字节设备信息, 2字节校验, n字节数据
    send_data[0] = slaveRS485_Send->DeviceAddr;      // 设备地址
    send_data[1] = slaveRS485_Send->DeviceCmd;       // 功能码
    send_data[2] = slaveRS485_Send->DeviceLen;       // 数据长度
    memcpy(((uint8_t *)(send_data + 3)), slaveRS485_Send->data, slaveRS485_Send->DeviceLen * 2);
    send_data[all_len - 2] = slaveRS485_Send->crc >> 8;
    send_data[all_len - 1] = slaveRS485_Send->crc & 0xff;

    RS485_Write_Str((uint8_t *)send_data, all_len);
   vPortFree(send_data);
}
void slaveRS485_read_0x03(uint8_t *data)
{
    uint8_t index_num = 0;
    uint16_t compcrc = 0;
    uint16_t readcrc = 0;
    uint8_t tempNodeNum;
    uint8_t *tempRevice = getRS485_RXBUF();
    slaveRS485_rx_t *tempSlaveRS485_rx;
    // 进来之前先清除所有节点

    freerxRS485List(&rxRS485_0x03);
    for (uint8_t i = 0; i < RS485_DATA_SIZE; i++)
    {
        if (data[i] == slaveCMDReadReg && data[i - 1] == slaveAddr1)
        {
            compcrc = rs485_crc((uint8_t *)(data + i - 1), 6);
            readcrc = (uint16_t)(data[i + 5]) << 8 | (uint16_t)(data[i + 6]);
            if (compcrc == readcrc)
            {
                if (tempSlaveRS485_rx != NULL)
                {
                    tempNodeNum = tempSlaveRS485_rx->nodeNum; // 获取当前节点序号
                }
                else if (tempSlaveRS485_rx == NULL)
                {
                    tempNodeNum = 0;
                }
                tempSlaveRS485_rx = (rxRS485_0x03_t *)pvPortMalloc(sizeof(rxRS485_0x03_t)); // 创建新节点
                tempSlaveRS485_rx->nextNode_t = rxRS485_0x03.nextNode_t;              // 新建节点指向旧节点
                rxRS485_0x03.nextNode_t = tempSlaveRS485_rx;                          // 头指针指向新节点

                tempSlaveRS485_rx->DeviceAddr = data[i - 1];                                              // 获取设备地址
                tempSlaveRS485_rx->DeviceCmd = data[i];                                                   // 获取命令
                tempSlaveRS485_rx->DeviceReg = (uint16_t)(data[i + 1] << 8) | (uint16_t)(data[i + 2]);    // 获取目标寄存器地址
                tempSlaveRS485_rx->DeviceRegLen = (uint16_t)(data[i + 3] << 8) | (uint16_t)(data[i + 4]); // 获取寄存器长度
                tempSlaveRS485_rx->crch = data[i + 5];
                tempSlaveRS485_rx->crcl = data[i + 6];

                tempSlaveRS485_rx->nodeNum = tempNodeNum + 1;
            }
        }
    }
    memset(tempRevice, 0, sizeof(tempRevice));
   vPortFree(tempRevice);
}
void slaveRS485_set0x06_data(uint8_t addr, uint8_t cmd, uint16_t len, uint8_t *data)
{
    slaveRS485_tx.DeviceAddr = addr;
    slaveRS485_tx.DeviceCmd = cmd;
    slaveRS485_tx.DeviceLen = len;
    uint8_t *tempData = (uint8_t *)pvPortMalloc(len + 3);
    slaveRS485_tx.data = data;
    *(tempData) = addr;
    *(tempData + 1) = cmd;
    *(tempData + 2) = len;
    for (uint8_t i = 0 + 3; i < len + 3; i++)
    {
        *(tempData + i) = *(data + i - 3);
    }
    slaveRS485_tx.crc = rs485_crc((uint8_t *)tempData, len + 3);
}

// 分配从机数据(根据功能码)
void allocSlaveRS485CmdData(slaveRS485_rx_t *slaveData)
{
    slaveRS485_rx_t *head = slaveData;
    slaveRS485_rx_t *next = slaveData->nextNode_t;

    while (next != NULL)
    {
        head = next;             // 头指针指向下一个节点
        next = head->nextNode_t; // 下一个节点指向下下个节点
        switch (head->DeviceCmd)
        {
        case slaveCMDReadReg: // 0x03
            allocSlaveRS485RegData(head);
            break;
        case slaveCMDWriteReg:
            writeSlaveRS485RegData(head);

            break;

        default:
            break;
        }
    }
}

void allocSlaveRS485RegData(slaveRS485_rx_t *slaveData)
{
    uint16_t reglen = slaveData->DeviceReg + slaveData->DeviceRegLen;
    if (reglen >= sensorRegAirWater && reglen <= sensorRegAirWater + sensorRegAirMaxLen)
    {
        AirDataReply_(slaveData, &slaveRS485_tx);
    }
    else if (reglen < sensorRegAirWater || reglen > sensorRegAirWater + sensorRegAirMaxLen)
    {
        // 回复错误信息, 直接回复DeviceRegLen * 2 个 0x00
        // uint8_t tempData[slaveData->DeviceRegLen * 2] = {0x00};
        uint8_t *tempData = (uint8_t *)pvPortMalloc(slaveData->DeviceRegLen * 2);
        slaveRS485_set0x03_data(slaveData->DeviceAddr, slaveData->DeviceCmd, slaveData->DeviceRegLen * 2, (uint8_t *)tempData);
        slaveRS485_send_0x03(&slaveRS485_tx);
       vPortFree(tempData);
    }
}

void writeSlaveRS485RegData(slaveRS485_rx_t *slaveData)
{
    uint16_t reglen = slaveData->DeviceReg;
    if (reglen >= sensorRegAirWater && reglen <= sensorRegAirLux)
    {
        AirDataWrite(slaveData, &slaveRS485_tx);
    }
    else if (reglen < sensorRegAirWater || reglen > sensorRegAirLux)
    {
        uint8_t *tempData = (uint8_t *)pvPortMalloc(slaveData->DeviceRegLen * 2);
        slaveRS485_set0x03_data(slaveData->DeviceAddr, slaveData->DeviceCmd, slaveData->DeviceRegLen * 2, (uint8_t *)tempData);
        slaveRS485_send_0x03(&slaveRS485_tx);
       vPortFree(tempData);
    }
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
void masterRS485_RX_SEND_TEST(void)
{
    uint8_t send_data_test[6] = {0x02, 0x03, 0x00, keyWireCmd, 0x00, keyWireRegPumpMaxLen};
    // RS485_Write_Str((uint8_t *)send_data_test, 6);
    masterRS485_send_0x03(send_data_test);
    //if (getRS485_RXf() == 1)
    //{
    //    setRS485_RXf(0);
    //    uint8_t *tempRevice = getRS485_RXBUF();
    //    masterRS485_read_0x03(tempRevice); // 解包, 传入RX链表
    //    allocMasterRS485CmdData(&rxRS485_0x03);
    //    //vPortFree(tempRevice);
    //}
    //task_PackageSetFormula();
}

void masterRS485_RX_TEST(void)
{
    uint8_t send_dat[6] = {0x02, 0x03, 0x00, keyWireCmd, 0x00, keyWireRegPumpMaxLen};
    // RS485_Write_Str((uint8_t *)send_data_test, 6);
    masterRS485_send_0x03(send_dat);
    if (getRS485_RXf() == 1)
    {
        setRS485_RXf(0);
        uint8_t *tempRevice = getRS485_RXBUF();
        masterRS485_read_0x03(tempRevice); // 解包, 传入RX链表
        allocMasterRS485CmdData(&rxRS485_0x03);
        //vPortFree(tempRevice);
    }
    task_PackageSetFormula();
}

void slaveRS485_RX_SEND_TEST(void)
{
    //if (getRS485_RXf() == 1)
    //{
    //    uint8_t *tempRevice = getRS485_RXBUF();
    //    slaveRS485_read_0x03(tempRevice);       // 解包
    //    allocSlaveRS485CmdData(&slaveRS485_rx); // 分配功能码
    //   vPortFree(tempRevice);
    //    setRS485_RXf(0);
    //}
}
