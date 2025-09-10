
#include "ui_task.h"
#include "../uart_app/RS485_Pack.h"
#include "../app_key/key_data_manager.h"
#include "../uart_app/RS485_Master_test.h"
#include "../app_key/pf_key_scan.h"

DatMsg_t RDatMSG;
DatMsg_t WDatMSG = {
    .MSGLock = 1,
};
DatMsg_t UIData = {

    .MSGLock = 0,        //消息锁
    .reqStat = 0,        //请求状态  有请求时R和W, 1/0取反, 完成同步后R=W
    .nowStat = 0,        //当前状态  完成同步后取反, 未同步保留上一次同步结果
    .setFormula = 1,
    .nowFormula = 1,
    .PumpStat = {0},
    .nowFormulaCnt = 0,
    .SetYear = 2025,       // 年
    .SetMonth = 1,      // 月
    .SetDay = 1,        // 日
    .SetHours = 0,      // 时
    .SetMin = 0,        // 分
};
lv_obj_t *Global_PumpStatArrow_e[PumpMax + 1];
//
//
//
//
void task_UiParamInit(void)
{
    uint8_t i = 0;
    Global_PumpStatArrow_e[0] = ui_ImageScrMainPumpNumbAr1;
    Global_PumpStatArrow_e[1] = ui_ImageScrMainPumpNumbAr2;
    Global_PumpStatArrow_e[2] = ui_ImageScrMainPumpNumbAr3;
    Global_PumpStatArrow_e[3] = ui_ImageScrMainPumpNumbAr4;
    Global_PumpStatArrow_e[4] = ui_ImageScrMainPumpNumbAr5;
    Global_PumpStatArrow_e[5] = ui_ImageScrMainPumpNumbAr6;
    Global_PumpStatArrow_e[6] = ui_ImageScrMainPumpNumbArF;
}
//将UI数据更新至界面
void task_UpdateUiDatToUiTime(void)
{
    //时间更新至UI
}

uint8_t qsc = 0;
void task_UpdateUiDatToUiArrow(void)
{
    //printf("..");
    //printf("..");
    //printf("..");
    //static uint8_t lastPumpStat[PumpMax] = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff};
    //for (uint8_t x = 0; x < PumpMax; x++)
    //{
    //    if(lastPumpStat[x] != UIData.PumpStat[x])
    //    {
    //        lastPumpStat[x] = UIData.PumpStat[x];
    //        if (lastPumpStat[x] == 1)
    //        {
    //            printf("pump[%d] = 1\r\n", x);
    //            // 显示箭头
    //            lv_obj_clear_flag(Global_PumpStatArrow_e[x], LV_OBJ_FLAG_HIDDEN); /// Flags
    //        }
    //        else if (lastPumpStat[x] == 0)
    //        {
    //            printf("pump[%d] = 0\r\n", x);
    //            // 隐藏箭头
    //            lv_obj_add_flag(Global_PumpStatArrow_e[x], LV_OBJ_FLAG_HIDDEN); /// Flags
    //        }
    //    }
    //}
    //qsc ++;
    //if(qsc >= 5)
    //{
    //    for (uint8_t q = 0; q < PumpMax; q ++)
    //    {
    //        if (UIData.PumpStat[q] == 0)
    //        {
    //            //UIData.PumpStat[q] = 1;
    //        }
    //        else if (UIData.PumpStat[q] == 1)
    //        {
    //            //UIData.PumpStat[q] = 0;
    //        }
    //    }
    //    qsc = 0;
    //}
}

void task_UpdateUiDatToUiFormula(void)
{
    // 刷入程序运行次数到UI
    if (UIData.nowFormulaCnt >= 9999)
    {
        UIData.nowFormulaCnt = 9999;
    }
    // printf("nowFormulaCnt = %d\r\n", UIData.nowFormulaCnt);
    char strFormulaCnt[8];
    sprintf(strFormulaCnt, "Load:  %03d", UIData.nowFormulaCnt);
    lv_label_set_text(ui_LabelScrMainLoadNum, strFormulaCnt);
    // 刷入当前程序到UI
    char str[8];
    sprintf(str, "%02d", UIData.nowFormula);
    lv_label_set_text(ui_LabelScrMainFormulaNum, str);
}



// 更新中间数据至UI数据
void task_UpdateRdDataToUIParam(void)
{
    if (RDatMSG.MSGLock == 1)
    {
        // 将当前的RdData数据写入UI数据, 如果两边存放的"程序" 不一致, 检查数据是否完成同步
        // 完成同步后写入RdData

        UIData.wireReqStat = RDatMSG.wireReqStat;
        UIData.wireNowStat = RDatMSG.wireNowStat;
        //阻塞时间 == 0,  信号板和主屏内的参数同步完成,  手持器没有发送请求
        //printf("timeLock=%d, req=%d, Wreq=%d\r\n", UIData.MSGTimeLock, RDatMSG.reqStat, WDatMSG.reqStat);
        if (UIData.MSGTimeLock == 0 && RDatMSG.reqStat == 1 && WDatMSG.reqStat == 0)
        {
            //UIData.setFormula = RDatMSG.setFormula;
            UIData.nowFormula = RDatMSG.nowFormula;
            //UIData.reqStat = RDatMSG.reqStat;
            //UIData.nowStat = RDatMSG.nowStat;
        }
        if (UIData.nowFormula > 15)
        {
            UIData.nowFormula = 15;
        }
        if (UIData.setFormula > 15)
        {
            UIData.setFormula = 15;
        }
        if (UIData.nowFormula < 1)
        {
            UIData.nowFormula = 1;
        }
        if (UIData.setFormula < 1)
        {
            UIData.setFormula = 1;
        }
        UIData.nowFormulaCnt = RDatMSG.nowFormulaCnt;
        UIData.allFormulaCnt = RDatMSG.allFormulaCnt;
        for (uint8_t i = 0; i < PumpMax; i++)
        {
            UIData.PumpStat[i] = RDatMSG.PumpStat[i];
        }
        RDatMSG.MSGLock = 0;
    }
    if (UIData.MSGTimeLock > 0)
    {
        UIData.MSGTimeLock --;
        // MSGTimeLock 减少
    }
}

void task_UpdateUIParamToWdData(void)
{
    if (WDatMSG.MSGLock == 1)
    {
        //如果UI为请求状态
        if (UIData.reqStat == 1)
        {
            printf("2. UiReq->Wdat\r\n");
            WDatMSG.reqStat = 1;
            WDatMSG.nowStat = 0;
            UIData.reqStat = 0;
            //将UI设置好的程序向信号板发送
        }
        WDatMSG.setFormula = UIData.setFormula; // 设置好程序, 准备下发
        WDatMSG.MSGLock = 0;
    }
}

void task_Update485DataToRdData(void *dat)
{
    if (RDatMSG.MSGLock == 0)
    {
        uint16_t *tempDat = dat;
        if((tempDat[0]) == readParamCmd)
        {
            /*
                [0]  当前命令
                [1]  433无线请求状态
                [2]  433无线当前状态
                [3]  信号板选择程序请求状态
                [4]  信号板选择程序当前状态
                [5]  请求设置该程序
                [6]  当前运行的程序
                [7]  当前程序运行次数
                [8]  所有程序运行次数
                [9]  洗衣机模式
            */
            RDatMSG.wireReqStat = tempDat[1];
            RDatMSG.wireNowStat = tempDat[2];
            RDatMSG.reqStat = tempDat[3];
            RDatMSG.nowStat = tempDat[4];
            RDatMSG.setFormula = tempDat[5];
            RDatMSG.nowFormula = tempDat[6];
            RDatMSG.nowFormulaCnt = tempDat[7];
            RDatMSG.allFormulaCnt = tempDat[8];
            printf("ReqStat = %d\r\n", tempDat[3]);
            printf("..");
            // printf("get RDat: tempDat[7] = %d\r\n",tempDat[7]);

            for (uint8_t i = 0; i < PumpMax; i++)
            {
                RDatMSG.PumpStat[i] = tempDat[10 + i];
            }

        }
        RDatMSG.MSGLock = 1;
    }
}
// 更新中间数据"WdData"至485数据
void task_UpdateWdDataTo485Data(void *dat)
{
    if (WDatMSG.MSGLock == 0)
    {
        WDatMSG.MSGLock = 1;
    }
}
uint8_t task_GetWdDataSetFormula(void)
{
    return WDatMSG.setFormula;
}

void task_SetWdDataReq(uint8_t i)
{
    if (WDatMSG.MSGLock == 0)
    {
        printf("4. WdMSG->req = 0\r\n");
        WDatMSG.reqStat = i;
        WDatMSG.MSGLock = 1;
    }
}

uint8_t task_GetWdDataReq(void)
{
    return WDatMSG.reqStat;
}

uint8_t task_PackageCnt = 0;
void task_PackageSetFormula(void)
{
    if (WDatMSG.MSGLock == 0)
    {
        if (WDatMSG.reqStat == 1)
        {
            printf("3. Uireq->Wdat->485 = %d\r\n", WDatMSG.setFormula);
            os_time_dly(40);
            uint8_t sendData[6] = {0};
            sendData[0] = 0x02;
            sendData[1] = 0x06;
            sendData[2] = 0x00;
            sendData[3] = SetFormula;
            sendData[4] = 0;
            sendData[5] = WDatMSG.setFormula;
            masterRS485_send_0x06__(sendData);
        }
        WDatMSG.MSGLock = 1;
    }
}
void task_Pack0x06Handle(void *slaveData)
{
    rxRS485_0x03_t *slaveD = slaveData;
    uint16_t reg = slaveD->data[1];
    if (reg == SetFormula)
    {
        task_SetWdDataReq(0);//发送完成
    }
}

void task_uiFormulaAdd(void)
{
    UIData.setFormula = UIData.setFormula + 1;
    UIData.nowFormula = UIData.nowFormula + 1;
    if (UIData.nowFormula > 15)
    {
        UIData.nowFormula = 15;
    }
    if (UIData.setFormula > 15)
    {
        UIData.setFormula = 15;
    }
    if(UIData.setFormula != UIData.nowFormula)
    {
        UIData.setFormula = UIData.nowFormula;
    }
    UIData.MSGTimeLock = SetMSGTimeLock;
    printf("1. UIreq ++\r\n");
    // 程序序号+1
    // 直接设置UI数据
    // 将UiData 设为 请求同步状态
}

void task_uiFormulaDele(void)
{
    UIData.setFormula = UIData.setFormula - 1;
    UIData.nowFormula = UIData.nowFormula - 1;
    if (UIData.nowFormula < 1)
    {
        UIData.nowFormula = 1;
    }
    if (UIData.setFormula < 1)
    {
        UIData.setFormula = 1;
    }
    if (UIData.setFormula != UIData.nowFormula)
    {
        UIData.setFormula = UIData.nowFormula;
    }
    UIData.MSGTimeLock = SetMSGTimeLock;
    printf("1. UIreq --\r\n");
    printf("..");
    printf("..");
    printf("..");
    printf("..");
    //printf("..");
}
void task_uiFormulaOK(void)
{
    UIData.reqStat = 1;
    UIData.MSGTimeLock = SetMSGTimeLock;
}

void task_lvglTime(lv_timer_t *p)
{
    task_UpdateRdDataToUIParam(); // 定时更新读取到的485数据到中间数据
    task_UpdateUIParamToWdData(); // 定时将要发送的数据包刷入WDat
    //printf("UIData.reqStat = %d\r\n", UIData.reqStat);
}
void UiTimeCreate(lv_timer_t *p)
{
    task_UpdateUiDatToUiArrow();
    task_UpdateUiDatToUiFormula();
}

void task_lvglCreateTimeTaskInit(void)
{
    task_UiParamInit();
    lv_timer_t *timerUiUpdate = lv_timer_create(task_lvglTime, UpDateUItime, NULL);
    lv_timer_t *timerUiArrow = lv_timer_create(UiTimeCreate, 100, NULL);
    testlvgl_keypad_init();
    keyPanelInit();
}

