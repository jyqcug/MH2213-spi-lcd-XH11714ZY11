#ifndef _UI_APP_H
#define _UI_APP_H

#include "lvgl.h"
#include "ui/ui/ui.h"
#include "stdint.h"
#include "asm/gpio.h"
#define BLio IO_PORTA_03
#define TEEnable 0


#if TEEnable
#define TEIO 
#else 
#define TEIO -1
#endif

void BLio_Init(void);

void ui_app_task_init(void);
#endif
