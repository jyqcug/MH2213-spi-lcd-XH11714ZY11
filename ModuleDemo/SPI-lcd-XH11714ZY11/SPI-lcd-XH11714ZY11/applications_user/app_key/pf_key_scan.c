#include "pf_key_scan.h"

/*------------------------函数---------------------------*/
void KeySetHigh(uint8_t IOX, key_status_t *keyIO);
void IOReadInit(uint16_t IOy);
void IOSetInit(uint16_t IOx);
void Key5x5IO_Init(void);
void keyScanUpdateTask(void *p);
void KeyScan(void);
void keycb_Y1_5(void);

/*------------------------函数---------------------------*/

uint16_t IOarr[KEYIOMAX] =
{
    #if KEY25
    IOX1,IOX2,IOX3,IOX4,IOX5,IOY1,IOY2,IOY3,IOY4,IOY5,
    #elif KEY15
    IOX1,IOX2,IOX3,IOY1,IOY2,IOY3,IOY4,IOY5,
    #endif
};

uint8_t HnowIO = 0;

key_status_t key_status_list[KeyYnum * KeyXnum];
//extern void (*keycb_list[KeyYnum + 1])(key_status_t *cbKey);
extern void (*keycb_list_xy[KeyXnum][KeyYnum])(key_status_t *cbKey);

void IOReadInit(uint16_t IOy)
{
    gpio_set_die(IOy, 1);
    gpio_set_direction(IOy, 1);
    gpio_set_pull_up(IOy, 0);
    gpio_set_pull_down(IOy, 1);
}

void IOSetInit(uint16_t IOx)
{
    gpio_set_direction(IOx, 0);
    //keyIO_Write(IOarr[IOx], 1);
}

// 初始化IO
void Key5x5IO_Init(void)
{
    for (uint8_t i = 0; i < KeyXnum; i ++)
    {
        IOSetInit(IOarr[i]);
    }
    for (uint8_t j = KeyXnum; j < KEYIOMAX; j++)
    {
        IOReadInit(IOarr[j]);
    }
    for (uint8_t k = 0; k < KeyXnum; k++)
    {
        for (uint8_t l = 0; l < KeyYnum; l++)
        {
            key_status_list[k * 5 + l].key_tigger = 0;
            key_status_list[k * 5 + l].keyTig_vol = 1;
            key_status_list[k * 5 + l].key_stat = key_none;
            key_status_list[k * 5 + l].deb_time = key_debtime;
            key_status_list[k * 5 + l].key_short = key_short_d;
            key_status_list[k * 5 + l].key_long = key_long_d;
            key_status_list[k * 5 + l].key_tigway = key_way_down_up;
            key_status_list[k * 5 + l].key_io = IOarr[l + KeyXnum];
            key_status_list[k * 5 + l].nowIOY = l;
            key_status_list[k * 5 + l].nowIOX = k;
        }
    }
    //os_task_create(keyScanUpdateTask, NULL, 31, 1024 * 2, NULL, "keyScanUpdateTask");
}

uint8_t keyScanCnt = 0;
void keyScanUpdateTask(void *p)
{
    KeyScan();
    keycb_Y1_5();
//#if KeyOS_EN
//    while(1)
//    {
//        KeyScan();
//        keycb_Y1_5();
//        os_time_dly(1);
//    }
//#else
//    keyScanCnt ++;
//    if(keyScanCnt >= 10)
//    {
//        KeyScan();
//        //keycb_Y1_5();
//        keyScanCnt = 0;
//    }
//    #endif
}

void KeySetHigh(uint8_t IOX, key_status_t * keyIO)
{
    for (uint8_t i = 0; i < KeyXnum; i ++)
    {
        if(i != IOX)
        {
            keyIO_Write(IOarr[i], 0);
        }
    }
    keyIO_Write(IOarr[IOX], 1);
    keyIO->nowIOH = IOX;
}

void KeyScan(void)
{
    #if KEY25
    for (uint8_t i = 0; i < KeyXnum * KeyYnum; i++)
    {
        KeySetHigh(HnowIO, &(key_status_list[i]));                                                               // 可能会出现电平抖动, 如果出现电平抖动识别不灵敏, 就要把IO电平设置独立到上面
        if (key_status_list[i].key_stat == key_waitup && (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) && (key_status_list[i].nowIOH == key_status_list[i].nowIOX)) // 等待松开
        {
            key_status_list[i].key_L_cnt++;
            if (key_status_list[i].key_L_cnt >= key_status_list[i].deb_time)
            {
                key_status_list[i].key_stat = key_none;
                key_status_list[i].key_now_stat = key_now_none;
                key_status_list[i].key_L_cnt = 0;
#if key_test
                printf("waitup_ok");
#endif
            }
        }
        // 一: 等待触发阶段
        if (key_status_list[i].key_stat == key_none && (key_status_list[i].nowIOH == key_status_list[i].nowIOX)) // 未触发
        {
#if key_test
            //printf("tig:%d\r\n", key_status_list[i].key_tigger);
#endif
            if (key_status_list[i].key_tigger == 0)
            {                                                                               // 按键触发:
                if (keyIO_read(key_status_list[i].key_io) == key_status_list[i].keyTig_vol) // 按下
                {
#if key_test
                    printf("pre:%d\r\n", key_status_list[i].key_H_cnt);
#endif
                    if (key_status_list[i].key_H_cnt >= key_status_list[i].deb_time)
                    {
                        key_status_list[i].key_tigger = 1;
                        key_status_list[i].key_stat = key_down;
                        key_status_list[i].key_L_cnt = 0;
                        key_status_list[i].key_H_cnt = 0;
                        key_status_list[i].key_tigger = 0;
#if key_test
                        printf("dly->tig:%d\r\n", key_status_list[i].key_tigger);
#endif
                    }
                    key_status_list[i].key_H_cnt++;
#if key_test
                    printf("H:key_h = %d\r\n", key_status_list[i].key_H_cnt);
#endif
                }
                else if (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) // 松开或发生非按下电压
                {
                    if (key_status_list[i].key_H_cnt < 1)
                    {
                        key_status_list[i].key_H_cnt = 1;
                    }
                    key_status_list[i].key_H_cnt--;
                }
            }
            else if (key_status_list[i].key_tigger == 1)
            {
                if (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) // 松开
                {
                    key_status_list[i].key_L_cnt++;
                    key_status_list[i].key_H_cnt > 1 ? key_status_list[i].key_H_cnt-- : (void)0;
                    if (key_status_list[i].key_L_cnt >= key_status_list[i].deb_time) // 按键松开
                    {
                        key_status_list[i].key_L_cnt = 0;
                        key_status_list[i].key_H_cnt = 0;
                        key_status_list[i].key_tigger = 0;
                    }
                }
            } 
        }
    }
#elif KEY15

    for (uint8_t i = 0; i < key_num; i++)
    {
        KeySetHigh(HnowIO, &(key_status_list[i]));  //可能会出现电平抖动, 如果出现电平抖动识别不灵敏, 就要把IO电平设置独立到上面
        if (key_status_list[i].key_stat == key_waitup && (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol)) // 等待松开
        {
            key_status_list[i].key_L_cnt++;
            if (key_status_list[i].key_L_cnt >= key_status_list[i].deb_time)
            {
                key_status_list[i].key_stat = key_none;
                key_status_list[i].key_now_stat = key_now_none;
                key_status_list[i].key_L_cnt = 0;
            #if key_test
                printf("waitup_ok");
            #endif
            }
        }
        // 一: 等待触发阶段
        if (key_status_list[i].key_stat == key_none) // 未触发
        {
            #if key_test
            printf("消抖标志:%d\r\n", key_status_list[i].key_tigger);
            #endif
            if (key_status_list[i].key_tigger == 0)
            {                                                                               // 按键触发:
                if (keyIO_read(key_status_list[i].key_io) == key_status_list[i].keyTig_vol) // 按下
                {
#if key_test
                    printf("按下,消抖值:%d\r\n", key_status_list[i].key_H_cnt);
#endif
                    if (key_status_list[i].key_H_cnt >= key_status_list[i].deb_time)
                    {
                        key_status_list[i].key_H_cnt = 1;
                        key_status_list[i].key_tigger = 1;
#if key_test
                        printf("消抖完成,开始确认按键状态:%d\r\n", key_status_list[i].key_tigger);
#endif
                    }
                    key_status_list[i].key_H_cnt++;
#if key_test
                    printf("H:key_h = %d\r\n", key_status_list[i].key_H_cnt);
#endif
                }
                else if (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) // 松开或发生非按下电压
                {
                    if (key_status_list[i].key_H_cnt < 1)
                    {
                        key_status_list[i].key_H_cnt = 1;
                    }
                    key_status_list[i].key_H_cnt--;
                }
            }
            else if (key_status_list[i].key_tigger == 1) // 按住
            {
#if key_test
                printf("消抖完成\r\n");
#endif
                if (keyIO_read(key_status_list[i].key_io) == key_status_list[i].keyTig_vol) // 按住
                {
#if key_test
                    printf("确认按住,等待:松开/按住/长按松开\r\n");
#endif
                    key_status_list[i].key_H_cnt++;
                    key_status_list[i].key_L_cnt > 1 ? key_status_list[i].key_L_cnt-- : (void)0;
                    if (key_status_list[i].key_H_cnt >= key_status_list[i].key_long && key_status_list[i].key_tigway == key_way_long)
                    { // 前面判断按键长按时间, 后面判断是否开启长按直接触发
// 长按
#if key_test
                        printf("按住,到达一定时间上传:按住\r\n");
#endif
                        key_status_list[i].key_stat = key_l;
                        key_status_list[i].key_L_cnt = 0;
                        key_status_list[i].key_H_cnt = 0;
                        key_status_list[i].key_tigger = 0;
                    }
                    if (key_status_list[i].key_H_cnt >= key_status_list[i].key_short && key_status_list[i].key_tigway == key_way_down_up)
                    {
#if key_test
                        printf("按下,到达一定时间上传:按下\r\n");
#endif
                        key_status_list[i].key_stat = key_down;
                        key_status_list[i].key_L_cnt = 0;
                        key_status_list[i].key_H_cnt = 0;
                        key_status_list[i].key_tigger = 0;
                    }
                }
                else if (keyIO_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) // 松开
                {
#if key_test
                    printf("确认按下:松开\r\n");
#endif
                    key_status_list[i].key_L_cnt++;
                    key_status_list[i].key_H_cnt > 1 ? key_status_list[i].key_H_cnt-- : (void)0;
                    if (key_status_list[i].key_L_cnt >= key_status_list[i].deb_time) // 按键松开
                    {
                        if (key_status_list[i].key_H_cnt >= key_status_list[i].key_short && key_status_list[i].key_H_cnt < key_status_list[i].key_long)
                        {
                            // 短按
                            key_status_list[i].key_stat = key_s;
                        }
                        else if (key_status_list[i].key_H_cnt >= key_status_list[i].key_long)
                        {
                            // 长按
                            key_status_list[i].key_stat = key_l;
                        }
#if key_test
                        printf("按键触发,长/短按\r\n");
#endif
                        key_status_list[i].key_L_cnt = 0;
                        key_status_list[i].key_H_cnt = 0;
                        key_status_list[i].key_tigger = 0;
                    }
                }
#if key_test
                printf("T:kh=%d,kl=%d\r\n", key_status_list[i].key_H_cnt, key_status_list[i].key_L_cnt);
#endif
            }
        }
    }
#endif

    HnowIO ++;
    if (HnowIO == KeyXnum)
    {
        HnowIO = 0;
    }
}


void keycb_Y1_5(void)
{
    for (uint8_t i = 0; i < KeyYnum * KeyXnum; i ++)
    {
        if (key_status_list[i].key_stat == key_down && key_status_list[i].nowIOH == key_status_list[i].nowIOX) // 按下
        {
            key_status_list[i].key_stat = key_none;
            key_status_list[i].key_tigger = 0;
            key_status_list[i].key_now_stat = key_now_down;
            //printf("pre----------:x=%d,y=%d,stat=%d,keyIO=%d,IOH=%d\r\n", key_status_list[i].nowIOX, key_status_list[i].nowIOY, key_status_list[i].key_now_stat, key_status_list[i].key_io, key_status_list[i].nowIOH);
            keycb_list_xy[key_status_list[i].nowIOX][key_status_list[i].nowIOY](&key_status_list[i]);
 #if key_test
            printf("--------------------------------------------key_down----------\r\n");
 #endif
        }
        else if (key_status_list[i].key_stat == key_none && (gpio_read(key_status_list[i].key_io) != key_status_list[i].keyTig_vol) && key_status_list[i].nowIOH == key_status_list[i].nowIOX) // 松开
        {
            key_status_list[i].key_stat = key_none;
            key_status_list[i].key_now_stat = key_now_none;
            keycb_list_xy[key_status_list[i].nowIOX][key_status_list[i].nowIOY](&key_status_list[i]);
#if key_test
            // printf("--------------------------------------------key_none----------\r\n");
 #endif
        }
    }
}
