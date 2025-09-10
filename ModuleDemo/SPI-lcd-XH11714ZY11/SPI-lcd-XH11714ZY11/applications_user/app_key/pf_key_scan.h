#ifndef _PF_KEY_SCAN_H
#define _PF_KEY_SCAN_H

#include "stdint.h"
#include "asm/gpio.h"
#include "asm/includes.h"


#define KEY25 1
#define KEY15 0





#if KEY25

#define KEYIOMAX 10
#define KEYNUMMAX 25
#define KeyYnum 5
#define KeyXnum 5
#define IOX1    IO_PORTG_00
#define IOX2    IO_PORTG_01
#define IOX3    IO_PORTG_02
#define IOX4    IO_PORTG_03
#define IOX5    IO_PORTG_04

#define IOY5    IO_PORTG_05
#define IOY4    IO_PORTG_06
#define IOY3    IO_PORTG_07
#define IOY2    IO_PORTG_08
#define IOY1    IO_PORTE_06

#elif KEY15
#define KEYIOMAX 8
#define KEYNUMMAX 15
#define KeyYnum 5
#define KeyXnum 3
#define IOX1 IO_PORTG_00
#define IOX2 IO_PORTG_01
#define IOX3 IO_PORTG_02

#define IOY1 IO_PORTG_03
#define IOY2 IO_PORTG_04
#define IOY3 IO_PORTG_05
#define IOY4 IO_PORTG_06
#define IOY5 IO_PORTG_07

#endif

#define key_num KeyYnum     // 按键数量
#define keycb_num KeyYnum   // 按键事件数量

#define key_short_d 3 // 短按时间: 扫描间隔 * key_short_d * 5 = 250 ms , 大于这个值小于长按视为短按
#define key_long_d 65 // 长按时间: 扫描间隔 * key_long_d * 5 , 65 大约1.1s
#define key_open_d 5  // 因为前面初始化太多, 开机的第一次长按要短一点
#define key_debtime 2 // 消抖时间: 扫描时间间隔 * key_debtime * 5 = 50ms  OS延迟:5的倍数
/*--------------------------------控制C文件使用的宏----------------------------------*/

typedef enum
{
    key_none,   // 按键无状态
    key_waitup, // 等待按键松开
    key_s,      // 按键长按
    key_l,      // 按键短按
    key_down,   // 按键按下
    key_up      // 按键弹起
} key_stat_e;

typedef enum
{
    key_way_none,    // 无特殊触发方式
    key_way_long,    // 到达一定时间直接触发
    key_way_down_up, // 只记录按下和松开
} key_tigway_e;

typedef enum
{
    key_now_none,
    key_now_short, // 短按
    key_now_long,  // 长按后松开
    key_now_down,  // 一直处于按住状态
    key_now_up     // 按键松开
} key_now_e;

typedef struct
{
    uint8_t keyTig_vol;      // 按键触发电平: 1 / 0
    uint8_t key_tigger;      // 按键触发状态(是否触发)
    uint32_t key_io;         // 按键使用的IO
    uint8_t key_H_cnt;       // 按键高电平时间
    uint8_t key_L_cnt;       // 按键低电平时间
    uint8_t deb_time;        // 消抖时间
    uint8_t key_short;       // 短按时间
    uint8_t key_long;        // 长按时间
    key_stat_e key_stat;     // 无/长/短 按状态
    key_tigway_e key_tigway; // 增加触发方式
    key_now_e key_now_stat;  // 按键当前状态
    uint8_t nowIOH;          // 矩阵按键X高电平引脚
    uint8_t nowIOX;          // 矩阵按键序号Xn;
    uint8_t nowIOY;          // 矩阵按键序号Yn;
} key_status_t;

#define keyScan_time 2 // 扫描时间间隔
//#define key_test 1
#define KeyOS_EN 1

#define keyIO_read(a) gpio_read(a)
#define keyIO_Write(a, b) gpio_write(a, b)
void Key5x5IO_Init(void);
void keyScanUpdateTask(void *p);

#endif

