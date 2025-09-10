#ifndef _UI_TASK_H_
#define _UI_TASK_H_

#include "ui_app.h"
#define PumpMax 7
#define UpDateUItime    10     //100毫秒更新一次UI数据(包括485->Rdat->UI)
#define SetMSGTimeLock  250       // UpDateUItime * SetMSGTimeLock 毫秒锁

typedef struct 
{
    uint8_t MSGLock;        // 消息锁
    uint16_t MSGTimeLock;   // 消息时间锁, 这个时间为0时才能读取485的数据
    uint8_t wireReqStat;    // 请求无线状态 (可以请求连接, 请求搜索等...)
    uint8_t wireNowStat;    // 当前无线状态
    uint8_t reqStat;        // 请求状态  有请求时R和W, 1/0取反, 完成同步后R=W
    uint8_t nowStat;        // 当前状态  完成同步后取反, 未同步保留上一次同步结果
    uint8_t setFormula;     // 想要设置的程序
    uint8_t nowFormula;     // 当前程序
    uint16_t nowFormulaCnt; 
    uint16_t allFormulaCnt;
    uint8_t PumpStat[PumpMax];
    uint16_t SetYear;       // 年
    uint16_t SetMonth;      // 月
    uint16_t SetDay;        // 日
    uint16_t SetHours;      // 时
    uint16_t SetMin;        // 分
    uint32_t msTime;        // 毫秒数, 更新心跳包隔10s, 这期间用毫秒数来增加当前时间
    /* data */
}DatMsg_t;

void task_Update485DataToRdData(void *dat);

void task_UpdateWdDataTo485Data(void *dat);
void task_PackageSetFormula(void);
void task_Pack0x06Handle(void *slaveData);
void task_lvglTime(lv_timer_t *p);
void task_uiFormulaAdd(void);
void task_uiFormulaDele(void);
void task_lvglCreateTimeTaskInit(void);
void task_uiFormulaOK(void);
void task_UpdateUiDatToUiArrow(void);
void task_UpdateUiDatToUiFormula(void);
#endif

