#ifndef _USER_LED_H
#define _USER_LED_H

#include "user_pwm.h"
/*******************
 * 使用说明：
 * 文件包含：①：user_led.c.h    ②：user_pwm.c.h  ③：user_timer.h  
 * 共3 组文件 
 * 外设除了使用必要的PWM的定时器之外，还使用TIM2用于产生1mS的时钟。
 * 初始化如下：
 * TIM_Configuration();
 * TIM2_Configuration();
 * 其中软中断 ledTimerSoftInt();主要是来实现LED的PWM调节；在主函数中，保证1mS内可以循环到一次就可以；
 * 测试时，调用了test();来配置颜色
 * 
 * 
*/
//D0~D5=PAWBGR
// 定义一个名为 enum LEDMode 的枚举类型
enum LEDMode {
    AUTO_COLOR,    // 默认值为 0
    AUTO_FADE,   // 默认值为 1
    AUTO_SUNDDEN, // 默认值为 2
    AUTO_STROBE,  // 默认值为 3
    WIFI_MODE,    // 默认值为 4
    STATIC_MODE,  // 默认值为 5
                // 默认值为 6
};

// 使用 enum LEDMode 类型来声明变量
extern  enum LEDMode ledMode_c ;//LED显示模式

//定义个 pwm占空比变化 方向 的枚举
enum LEDpWMdIRECTION {
    DIRECTION_ADD,
    DIRECTION_DEC,
};

typedef struct  
{										    
	u16 autoFade_Arry[6][13];//autoFade 模式时，LED灯占空比
    u16 auto_Circle;	 
}_AutoFadeParame;

//------ bit0 ~ 7 : purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;
#define BIT_PURPLE_BIT0         (0x01U)
#define BIT_A_BIT1              (0x02U)
#define BIT_WHITE_BIT2          (0x04U)
#define BIT_BLUE_BIT3           (0x08U)
#define BIT_GREEN_BIT4          (0x10U)
#define BIT_RED_BIT5            (0x20U)
typedef struct  
{										    
	u16 autoColor_Arry[6][32];//AutoColor 模式时，LED灯32个阶段占空比；
    u16 autoFade_Arry[13];//autoFade 模式时，13个阶段需要开启的LED bit7~Bit0 ：- - G B W A R BL P ；
    u8 ArryNum;//每个中期中的阶段数量
    u16 auto_Circle;//整个周期长度
    u16 colorStep;//颜色渐变时，多长时间(mS)改变一次颜色强度
    u16 auto_Step[36];//整个周期中，每个阶段切换的时间点。[0]=auto_Circle/32;[1]=2*[0];	[2]=3*[0]......
    u8 colorPwmDutyDirection; //u8 purple_direct,a_direct,white_direct,blue_direct,green_direct, red_direct;
}_ColorParame;
void test(void);
extern u8 AutoColorParamSet(float cycle,u8 arryNum);
extern u8 AutoFadeParamSet(float cycle,u8 arryNum);
extern u8 AutoSundenParamSet(float cycle,u8 arryNum);
extern u8 AutoStrobeParamSet(float cycle);

//brightNessDuty//
typedef struct 
{
    u8 purple_color;
    u8 a_color;
    u8 white_color;
    u8 blue_color;
    u8 green_color;
    u8  red_color;

}_DMXDATADUTY;
//extern _DMXDATADUTY dmxColorDuty;
void ledTimermS(void);
void Colors(void);


// 一下用于颜色显示配置--float brightNessDuty 用于背光亮度，统一写800就行
//--
void AutoColor_1(float brightNessDuty); //T=46.113S
void AutoColor_2(float brightNessDuty);
void AutoColor_3(float brightNessDuty);
void AutoColor_4(float brightNessDuty);
void AutoColor_5(float brightNessDuty);
void AutoColor_6(float brightNessDuty);
void AutoColor_7(float brightNessDuty);
void AutoColor_8(float brightNessDuty);
void AutoColor_9(float brightNessDuty);

void Auto_Fade_1(float brightNessDuty);//T=20.405S
void Auto_Fade_2(float brightNessDuty);
void Auto_Fade_3(float brightNessDuty);
void Auto_Fade_4(float brightNessDuty);
void Auto_Fade_5(float brightNessDuty);
void Auto_Fade_6(float brightNessDuty);
void Auto_Fade_7(float brightNessDuty);
void Auto_Fade_8(float brightNessDuty);
void Auto_Fade_9(float brightNessDuty);

void Auto_sudden_2(float brightNessDuty);//T=53.347S
void Auto_sudden_3(float brightNessDuty);
void Auto_sudden_1(float brightNessDuty);
void Auto_sudden_4(float brightNessDuty);
void Auto_sudden_5(float brightNessDuty);
void Auto_sudden_6(float brightNessDuty);
void Auto_sudden_7(float brightNessDuty);
void Auto_sudden_8(float brightNessDuty);
void Auto_sudden_9(float brightNessDuty);

void Auto_Strobe_1(float brightNessDuty);//周期2.049S:  11mS 85%占空比
void Auto_Strobe_2(float brightNessDuty);//周期1.38S:  11mS 85%占空比
void Auto_Strobe_3(float brightNessDuty);//周期930 mS:  11mS 85%占空比
void Auto_Strobe_4(float brightNessDuty);//周期632mS:  11mS 85%占空比
void Auto_Strobe_5(float brightNessDuty);//周期426mS:  11mS 85%占空比
void Auto_Strobe_6(float brightNessDuty);//周期290mS:  11mS 85%占空比
void Auto_Strobe_7(float brightNessDuty);//周期195mS:  11mS 85%占空比
void Auto_Strobe_8(float brightNessDuty);//周期132mS:  11mS 85%占空比
void Auto_Strobe_9(float brightNessDuty);//周期91mS:    11mS 85%占空比

void wifi_mode(float brightNessDuty);

void static_color_1(float brightNessDuty);
void static_color_2(float brightNessDuty);
void static_color_3(float brightNessDuty);
void static_color_4(float brightNessDuty);
void static_color_5(float brightNessDuty);
void static_color_6(float brightNessDuty);
void static_color_7(float brightNessDuty);
void static_color_8(float brightNessDuty);
void static_color_9(float brightNessDuty);
void static_color_10(float brightNessDuty);
void static_color_11(float brightNessDuty);
void static_color_12(float brightNessDuty);
void static_color_13(float brightNessDuty);
void static_color_14(float brightNessDuty);
void static_color_15(float brightNessDuty);
void static_color_16(float brightNessDuty);
void static_color_17(float brightNessDuty);
void static_color_18(float brightNessDuty);
void static_color_19(float brightNessDuty);
void static_color_20(float brightNessDuty);
void static_color_21(float brightNessDuty);
void static_color_22(float brightNessDuty);
void static_color_23(float brightNessDuty);
void static_color_24(float brightNessDuty);
void static_color_25(float brightNessDuty);
void static_color_26(float brightNessDuty);
void static_color_27(float brightNessDuty);
void static_color_28(float brightNessDuty);
void static_color_29(float brightNessDuty);
void static_color_30(float brightNessDuty);
void static_color_31(float brightNessDuty);
void static_color_32(float brightNessDuty);


#endif /*_USER_PWM_H*/

