#include "ui_beep.h"

struct pwm_platform_data pwm_p_data;
void ui_beep_init(void)
{
    pwm_p_data.pwm_aligned_mode = pwm_edge_aligned; // 边沿对齐
    pwm_p_data.pwm_ch_num = pwm_ch0;                // 通道号
    pwm_p_data.frequency = 3000;                    // 1KHz
    pwm_p_data.duty = 5000;                         // 占空比50%
    pwm_p_data.h_pin = BEEP_IO;                 // 任意引脚
    pwm_p_data.l_pin = -1;                          // 任意引脚,不需要就填-1
    pwm_p_data.complementary_en = 0;                // 两个引脚的波形, 0: 同步,  1: 互补，互补波形的占空比体现在H引脚上
    mcpwm_init(&pwm_p_data);
}



void ui_beep_KHz(uint16_t hz)
{
    pwm_p_data.frequency = hz; // 1KHz 
    mcpwm_init(&pwm_p_data);
}

void ui_beep_duty(uint16_t pval)
{
    pwm_p_data.duty = pval; // 占空比50%
    mcpwm_init(&pwm_p_data);
}


