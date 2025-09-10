#ifndef _USER_PWM_H
#define _USER_PWM_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "mh2203.h"
#include "mh2203_tim.h"


//D0~D5=PAWBGR
void TIM_Configuration(void);
void setRLedLight(uint16_t lightValue);
void setPLedLight(uint16_t lightValue);
void setALedLight(uint16_t lightValue);
void setWLedLight(uint16_t lightValue);
void setBLedLight(uint16_t lightValue);
void setGLedLight(uint16_t lightValue);
void setBLLedLight(uint16_t lightValue);
#endif /*_USER_PWM_H*/

