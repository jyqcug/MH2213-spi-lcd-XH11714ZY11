#ifndef _USER_DMX512_H
#define _USER_DMX512_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2203.h"
#include "mh2203_rcc.h"
#include "mh2203_tim.h"
#include "mh2203_usart.h"
#include "mh2203_gpio.h"
#include "misc.h"




// 定义DMX参数
#define DMX_MAX_CHANNELS 512 // 最大通道数
#define DMX_STARTCODE 0x00   // 标准DMX起始码

// 全局变量
extern u8 dmx_data[DMX_MAX_CHANNELS + 1]; // 存储通道数据的数组，索引0预留，通道1对应索引1，更直观。
extern u8  dmx_current_channel ;// 数据接收完成标志位
extern u8  dmx_received_flag ;// 当前接收到的通道计数器

void userDmx512UartInit(void);
#endif /*_USER_DMX512_H*/

