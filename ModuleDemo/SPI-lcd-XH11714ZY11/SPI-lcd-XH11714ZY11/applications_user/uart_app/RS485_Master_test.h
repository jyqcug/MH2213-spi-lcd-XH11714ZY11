#ifndef _RS485_MASTER_TEST_H_
#define _RS485_MASTER_TEST_H_

#include "RS485_Pack.h"

typedef struct
{
    uint16_t rkeyWireCmd;
    uint16_t rkeyWireDeviceStat;
    uint16_t rkeySearchDevice;
    uint16_t rkeyConnectDevice;
    uint16_t rkeyControlDevice;
    uint16_t rPumpIO1Sig;
    uint16_t rPumpIO2Sig;
    uint16_t rPumpIO3Sig;
    uint16_t rPumpIO4Sig;
    uint16_t rPumpIO5Sig;
    uint16_t rPumpIO6Sig;
    uint16_t rPumpIOFSig;
    uint16_t rPumpIOAutoSig;
    uint16_t rNowformula;
    uint16_t rNowFormulaCnt;
    uint16_t rNowFormulaAllCnt;
    uint16_t rNowMode;

} washingType_t;

typedef struct
{
    uint16_t sensorAirWater;
    uint16_t sensorAirTemp;
    uint16_t sensorAirNoise;
    uint16_t sensorAirPM2_5;
    uint16_t sensorAirPM10;
    uint16_t sensorAirKpa;
    uint16_t sensorAirLux;

    /* data */
} Air_Data_t;




#define readParamCmd 0x01
#define readTimeCmd  0x02
//
//
//
//

#define sensorRegAirWater 0x05
#define sensorRegAirTemp 0x06
#define sensorRegAirNoise 0x07
#define sensorRegAirPM2_5 0x08
#define sensorRegAirPM10 0x09
#define sensorRegAirKpa 0x0a
#define sensorRegAirLux 0x0b
#define sensorRegAirMaxLen 0x08



#define keyWireCmd              0x0e
#define keyWireDeviceStatReq    0x0f     //即将要申请的状态
#define keyWireDeviceStatNow    0x10     //当前状态
#define keyCtrlDeviceStatReq    0x11     //控制设备状态请求  //0, 无状态. 1, 设置程序
#define keyCtrlDeviceStatNow    0x12     //当前设备状态     // 当前状态和请求状态相同, 说明同步完成
#define SetFormula              0x13     //手持器想要设置的程序
#define Nowformula              0x14     //当前运行的程序
#define NowFormulaCnt           0x15
#define NowFormulaAllCnt        0x16
#define NowMode                 0x17 
#define PumpIO1Sig              0x18
#define PumpIO2Sig              0x19
#define PumpIO3Sig              0x1a
#define PumpIO4Sig              0x1b
#define PumpIO5Sig              0x1c
#define PumpIO6Sig              0x1d
#define PumpIOFSig              0x1e
#define keyWireRegPumpMaxLen     17

#define getYearReg              0x30
#define getMonthReg             0x31
#define getDayReg               0x32
#define getHoursReg             0x33
#define getMinReg               0x34
#define getSecReg               0x35
#define TimeRegMaxLen           0x06

void AirDataReply_(slaveRS485_rx_t *ReplyData, slaveRS485_tx_t *sendData);
void AirDataWrite(slaveRS485_rx_t *writeData, slaveRS485_tx_t *sendData);
void washingReadData(rxRS485_0x03_t *PumpData);
void washing0x06Data(rxRS485_0x03_t *masterData);

#endif
