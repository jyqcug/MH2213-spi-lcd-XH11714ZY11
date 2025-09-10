#ifndef _UI_BEEP_H_
#define _UI_BEEP_H_
#include "asm/mcpwm.h"
#include "asm/clock.h"
#include "asm/gpio.h"

#define BEEP_IO IO_PORTA_01
void ui_beep_init(void);
void ui_beep_duty(uint16_t pval);
void ui_beep_KHz(uint16_t hz);
#endif

