#include "user_timer.h"


extern RCC_ClocksTypeDef clocks;

/********************************
配置timer10为定时器

*********************************/
void TIM10_Configuration(void)
{
	// LED GBWA分别在time3 ch1 2 3 4； LED R 在tim4 ch4；LED_  BL P 在tim1 cha2 ch3
	//
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	NVIC_InitTypeDef NVIC_InitStructure;
	
	//--------TIME3 4 1 GPIO时钟 使能------------------------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM10,ENABLE);//使能定时器1时钟
	
	
	//定时器初始化
	TIM_TimeBaseStructure.TIM_Period = 999; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler = clocks.PCLK1_Frequency*2/20000000 - 1; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM10, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位 定时器TIM3初始化
	
	TIM_ITConfig(TIM10,TIM_IT_Update,ENABLE ); //使能指定的TIM3中断,允许更新中断
	
	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_TIM10_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_Cmd(TIM10, ENABLE);  //使能TIMx
	
}


void TIM1_UP_TIM10_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM10, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
	{
		TIM_ClearITPendingBit(TIM10, TIM_IT_Update);  //清除TIMx更新中断标志 
		
		if(GPIO_ReadOutputDataBit(GPIOA,GPIO_Pin_0) == SET)
		{
			GPIO_ResetBits(GPIOB, GPIO_Pin_3);
		}
		else
		{
			GPIO_SetBits(GPIOB, GPIO_Pin_3);
		}

//		PRINTF_LOG("%s\n",__FUNCTION__);
	}
	
}
