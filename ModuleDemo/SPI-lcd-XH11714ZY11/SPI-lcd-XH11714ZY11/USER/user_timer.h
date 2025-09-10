#ifndef _USER_TIMER_H
#define _USER_TIMER_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2203.h"
#include "mh2203_tim.h"



extern u8 seconds ;

//D0~D5=PAWBGR~~~
void TIM10_Configuration(void);
void TIM2_Configuration(void);
void remoterDec(void);//Ôö¼ÓÒ£¿ØÆ÷½âÎö







#endif /*_USER_TIMER_H*/

