#ifndef _USER_PWM_H
#define _USER_PWM_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2203.h"
#include "mh2203_tim.h"


//D0~D5=    P---   ---A--------   W------   B----------   G------   R-------   === 
//在    tim1_ch3    time3_ch4   time3_ch3   time3_ch2   time3_ch1   time4_ch4      
//GBWA分别在time3 ch1 2 3 4； LED R 在tim4 ch4；LED_  BL P 在tim1 cha2 ch3
//u16 purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;
void TIM_Configuration(void);
void setRLedLight(uint16_t lightValue);
void setPLedLight(uint16_t lightValue);
void setALedLight(uint16_t lightValue);
void setWLedLight(uint16_t lightValue);
void setBLedLight(uint16_t lightValue);
void setGLedLight(uint16_t lightValue);
void setBLLedLight(uint16_t lightValue);
#endif /*_USER_PWM_H*/

