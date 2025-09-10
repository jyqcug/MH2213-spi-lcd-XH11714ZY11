#include "user_pwm.h"


extern RCC_ClocksTypeDef clocks;
	
void TIM_Configuration(void)
{
	// LED GBWA分别在time3 ch1 2 3 4； LED R 在tim4 ch4；LED_  BL P 在tim1 cha2 ch3
	
	
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	//--------TIME3 4 1 GPIO时钟 使能------------------------------
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3|RCC_APB1Periph_TIM4, ENABLE);	//使能定时器3 、4时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);//使能定时器1时钟
 	//RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA  | RCC_APB2Periph_AFIO, ENABLE);  //使能GPIO外设和AFIO复用功能模块时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO,ENABLE);//使能GPIO外设和AFIO复用功能模块时钟
	
	//GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_9|GPIO_Pin_10;
   //设置该引脚为复用输出功能,输出TIM3 CH1的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIO
   //设置该引脚为复用输出功能,输出TIM3 CH2的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIO
	
	
   //设置该引脚为复用输出功能,输出TIM1 CH2的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIO
   //设置该引脚为复用输出功能,输出TIM1 CH3的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIO
	
	
   //设置该引脚为复用输出功能,输出TIM3 CH3的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIO
   //设置该引脚为复用输出功能,输出TIM3 CH4的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIO
	
   //设置该引脚为复用输出功能,输出TIM4 CH4的PWM脉冲波形
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //TIM_CH2
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);//初始化GPIO
	
	
	
	
	//定时器初始化
	TIM_TimeBaseStructure.TIM_Period = 999; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler = clocks.PCLK1_Frequency*2/20000000 - 1; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位 定时器TIM3初始化
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位 定时器TIM3初始化
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位 定时器TIM3初始化
	
	//初始化 PWM模式	 
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;    
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;    
	TIM_OCInitStructure.TIM_Pulse = 999/5;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;
	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_Low;
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Set; 
	TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCIdleState_Reset;
	//---------------
	TIM_OC1Init(TIM3, &TIM_OCInitStructure); //初始化TIM3 Channel1 PWM模式	
	TIM_OCInitStructure.TIM_Pulse = 999/2;
	TIM_OC2Init(TIM3, &TIM_OCInitStructure); //初始化TIM3 Channel2 PWM模式	
	TIM_OCInitStructure.TIM_Pulse = 999/2;
	TIM_OC3Init(TIM3, &TIM_OCInitStructure); //初始化TIM3 Channel3 PWM模式	
	TIM_OCInitStructure.TIM_Pulse = 999/2;
	TIM_OC4Init(TIM3, &TIM_OCInitStructure); //初始化TIM3 Channel4 PWM模式	
	
	
	TIM_OCInitStructure.TIM_Pulse = 999/2;
	TIM_OC2Init(TIM1, &TIM_OCInitStructure); //初始化TIM1 Channel2 PWM模式	
	TIM_OC3Init(TIM1, &TIM_OCInitStructure); //初始化TIM1 Channel3 PWM模式	
	
	   
	TIM_OCInitStructure.TIM_Pulse = 999/5;
	TIM_OC4Init(TIM4, &TIM_OCInitStructure); //初始化TIM4 Channel4 PWM模式	
	
	//---------------------------------------
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);  //使能TIM3在CCR1上的预装载寄存器
	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);  //使能TIM3在CCR2上的预装载寄存器
	TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);  //使能TIM3在CCR3上的预装载寄存器
	TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);  //使能TIM3在CCR4上的预装载寄存器
	TIM_ARRPreloadConfig(TIM3, ENABLE); //使能TIMx在ARR上的预装载寄存器
	
	TIM_Cmd(TIM3, DISABLE);  //使能TIMx ENABLE 	关闭TIMx DISABLE
	TIM_CtrlPWMOutputs(TIM3, ENABLE);    //高级定时器TIME1 TIM8 主意打开 
	//---------------------------------------
	TIM_OC2PreloadConfig(TIM1, TIM_OCPreload_Enable);  //使能TIM3在CCR2上的预装载寄存器
	TIM_OC3PreloadConfig(TIM1, TIM_OCPreload_Enable);  //使能TIM3在CCR2上的预装载寄存器
	TIM_ARRPreloadConfig(TIM1, ENABLE); //使能TIMx在ARR上的预装载寄存器
	
	TIM_Cmd(TIM1, DISABLE);  //使能TIMx ENABLE 	关闭TIMx DISABLE	
	TIM_CtrlPWMOutputs(TIM1, ENABLE);    //高级定时器主意打开 
	//---------------------------------------
	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);  //使能TIM3在CCR2上的预装载寄存器
	TIM_ARRPreloadConfig(TIM4, ENABLE); //使能TIMx在ARR上的预装载寄存器
	
	TIM_Cmd(TIM4, DISABLE);  //使能TIMx ENABLE 	关闭TIMx DISABLE	
	TIM_CtrlPWMOutputs(TIM4, ENABLE);    //高级定时器主意打开 
	
	
	TIM_Cmd(TIM1, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
	TIM_Cmd(TIM4, ENABLE);//DISABLE

}
/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
G
*****************/
void setGLedLight(uint16_t lightValue)
{
	TIM_SetCompare1(TIM3,lightValue);
//	if(onOff)
//	{
//		TIM_Cmd(TIM3, ENABLE);
//	}
//	else
//	{
//		TIM_Cmd(TIM3, DISABLE);
//	}
	
}
/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
B
*****************/
void setBLedLight(uint16_t lightValue)
{
	TIM_SetCompare2(TIM3,lightValue);
//	if(onOff)
//	{
//		TIM_Cmd(TIM3, ENABLE);
//	}
//	else
//	{
//		TIM_Cmd(TIM3, DISABLE);
//	}
	
}
/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
W
*****************/
void setWLedLight(uint16_t lightValue)
{
	TIM_SetCompare3(TIM3,lightValue);
}
/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
A分别在time3 ch1 2 3 4；
*****************/
void setALedLight(uint16_t lightValue)
{
	TIM_SetCompare4(TIM3,lightValue);
}

/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
BL P 在tim1 cha2 ch3
*****************/
void setBLLedLight(uint16_t lightValue)
{
	TIM_SetCompare2(TIM1,lightValue);
}
/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
P 在tim1 cha2 ch3
*****************/
void setPLedLight(uint16_t lightValue)
{
	TIM_SetCompare3(TIM1,lightValue);
}

/***************
* uint16_t lightValue 0~999
uint8_t onOff 0/1;0:off,1:on 
R 在tim4 ch4；LED_  BL P 在tim1 cha2 ch3
*****************/
void setRLedLight(uint16_t lightValue)
{
	TIM_SetCompare4(TIM4,lightValue);
}



