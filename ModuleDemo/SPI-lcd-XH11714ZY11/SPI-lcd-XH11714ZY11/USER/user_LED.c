/*
该文件主要是书写各种LED的模式



*/

#include "user_led.h"
#include "user_pwm.h"
#include "user_dmx512.h"

_DMXDATADUTY dmxColorDuty[20];
 u16 purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;
#define MAX_BRIGHTNESS_DUTY 84.00
#define MAX_BRIGHTNESS_DUTY_PWM_SET 840 //84.00*1000/100
uint16_t pwmDutySet;
_ColorParame colorParames;
//u16 auto_Step[32];//整个周期中，每个阶段切换的时间点。[0]=auto_Circle/32;[1]=2*[0];	[2]=3*[0]......
#define PWM_CYCLE_COUNTER 999
 enum LEDMode ledMode_c ;//LED显示模式

//void test(void)
u16 ledTimerTicks=0;
u16 ledTimerTicksTemp=0;

u16 colorTime=0;
u8 arryIndex=0;

u8 AutoColorParamSet(float cycle,u8 arryNum);
u8 AutoFadeParamSet(float cycle,u8 arryNum);
u8 AutoSundenParamSet(float cycle,u8 arryNum);
u8 AutoStrobeParamSet(float cycle);

void ledTimermS(void)
{
	ledTimerTicks++;
	if (ledTimerTicks>100)
	{
		ledTimerTicks=0;
	}
	
}
void ledTimerSoftInt(void)
{
	if (ledTimerTicksTemp!=ledTimerTicks)
	{
		ledTimerTicksTemp=ledTimerTicks;
		//----------------------------
		Colors();
	}
	
}
void test(void)
{
	//--AutoColor test----
	//AutoColorParamSet(45,32);//用于调试
	//AutoColor_9(500);

	//---AutoFade test---
	//AutoFadeParamSet(1.801,13);//用于调试
	//Auto_Fade_4(600);

	//-------------------
	//AutoSundenParamSet(4.72,34);//用于调试
	//Auto_sudden_7(800);

	//----------------------
	//AutoStrobeParamSet(2.09);//用于调试
	Auto_Strobe_9(800);

}
/*****
 * cycle:周期 < :S  满足条件：cycle*PWM_CYCLE_COUNTER <65536
 * arryNum: 颜色变化暂存器数组大小 0~32
*/
u8 AutoColorParamSet(float cycle,u8 arryNum)
{
	u8 i=0,y=0;
	float pwmDutySet;
	u16 pwmDutyCounter;
	// colorParames.auto_Circle=45000;
	// colorParames.ArryNum=32;
	colorParames.auto_Circle=cycle*PWM_CYCLE_COUNTER;
	colorParames.ArryNum=arryNum;

	//-----每个大周期中的 每个小阶段的切换时间点配置------
	for ( i = 0; i < colorParames.ArryNum; i++)
	{
		colorParames.auto_Step[i]=colorParames.auto_Circle/colorParames.ArryNum*i;
	}
	for ( y = 0; y < 6; y++)
	{
		for ( i = 0; i < colorParames.ArryNum; i++)
		{
			colorParames.autoColor_Arry[y][i]=0;
		}
	}
	
	//----每个切换阶段的颜色的占空比配置----u16 purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;--------------
	//---AutoColor------------------
	//------purple------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[0][5]=pwmDutyCounter;
	pwmDutySet=0.66;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[0][31]=pwmDutyCounter;

	//------a_color------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][4]=pwmDutyCounter;
	pwmDutySet=0.83;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][9]=pwmDutyCounter;
	pwmDutySet=0.83;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][12]=pwmDutyCounter;
	pwmDutySet=0.83;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][14]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][15]=pwmDutyCounter;
	
	pwmDutySet=0.72;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][18]=pwmDutyCounter;

	colorParames.autoColor_Arry[1][20]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][21]=pwmDutyCounter;

	colorParames.autoColor_Arry[1][23]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][24]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][25]=pwmDutyCounter;
	pwmDutySet=0.52;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[1][27]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][28]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][29]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][30]=pwmDutyCounter;
	colorParames.autoColor_Arry[1][31]=pwmDutyCounter;


	//------white------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[2][3]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][8]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[2][11]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][13]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][15]=pwmDutyCounter;

	pwmDutySet=0.32;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[2][17]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][19]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][20]=pwmDutyCounter;
	colorParames.autoColor_Arry[2][21]=pwmDutyCounter;

	colorParames.autoColor_Arry[2][23]=pwmDutyCounter;
	colorParames.autoColor_Arry[2][24]=pwmDutyCounter;
	pwmDutySet=0.52;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[2][25]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[2][27]=pwmDutyCounter;
	colorParames.autoColor_Arry[2][28]=pwmDutyCounter;
	colorParames.autoColor_Arry[2][29]=pwmDutyCounter;
	colorParames.autoColor_Arry[2][30]=pwmDutyCounter;
	pwmDutySet=0.65;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[2][31]=pwmDutyCounter;

	//------blue------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][2]=pwmDutyCounter;

	colorParames.autoColor_Arry[3][7]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[3][10]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[3][13]=pwmDutyCounter;
	colorParames.autoColor_Arry[3][14]=pwmDutyCounter;
	
	pwmDutySet=0.32;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][16]=pwmDutyCounter;

	pwmDutySet=0.72;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][19]=pwmDutyCounter;
	colorParames.autoColor_Arry[3][20]=pwmDutyCounter;

	colorParames.autoColor_Arry[3][22]=pwmDutyCounter;
	colorParames.autoColor_Arry[3][23]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[3][25]=pwmDutyCounter;
	pwmDutySet=0.32;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][26]=pwmDutyCounter;
	colorParames.autoColor_Arry[3][27]=pwmDutyCounter;

	pwmDutySet=0.52;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][29]=pwmDutyCounter;
	colorParames.autoColor_Arry[3][30]=pwmDutyCounter;
	pwmDutySet=0.52;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[3][31]=pwmDutyCounter;


	//------green------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[4][1]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[4][6]=pwmDutyCounter;

	colorParames.autoColor_Arry[4][10]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][11]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][12]=pwmDutyCounter;

	pwmDutySet=0.72;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[4][16]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][17]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][18]=pwmDutyCounter;

	colorParames.autoColor_Arry[4][22]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][23]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][24]=pwmDutyCounter;
	
	pwmDutySet=0.52;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[4][26]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][27]=pwmDutyCounter;
	colorParames.autoColor_Arry[4][28]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[4][30]=pwmDutyCounter;
	pwmDutySet=0.65;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[4][31]=pwmDutyCounter;

	//------red------------------------------------------------
	pwmDutySet=0.84;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[5][0]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][1]=0;
	colorParames.autoColor_Arry[5][2]=0;
	colorParames.autoColor_Arry[5][3]=0;
	colorParames.autoColor_Arry[5][4]=0;
	colorParames.autoColor_Arry[5][5]=0;

	colorParames.autoColor_Arry[5][6]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][7]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][8]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][9]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[5][10]=0;
	colorParames.autoColor_Arry[5][11]=0;
	colorParames.autoColor_Arry[5][12]=0;
	colorParames.autoColor_Arry[5][13]=0;
	colorParames.autoColor_Arry[5][14]=0;
	colorParames.autoColor_Arry[5][15]=0;

	pwmDutySet=0.725;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[5][16]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][17]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][18]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][19]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][20]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][21]=pwmDutyCounter;

	colorParames.autoColor_Arry[5][22]=0;
	colorParames.autoColor_Arry[5][23]=0;
	colorParames.autoColor_Arry[5][24]=0;
	colorParames.autoColor_Arry[5][25]=0;
	
	pwmDutySet=0.526;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[5][26]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][27]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][28]=pwmDutyCounter;
	colorParames.autoColor_Arry[5][29]=pwmDutyCounter;
	
	colorParames.autoColor_Arry[5][30]=0;
	
	pwmDutySet=0.655;
	pwmDutyCounter=pwmDutySet*PWM_CYCLE_COUNTER;
	colorParames.autoColor_Arry[5][31]=pwmDutyCounter;
	return 1;
}

u8 autoFadeIndex;
/************
 * cycle:周期 < :S  满足条件：cycle*PWM_CYCLE_COUNTER <65536
*/
u8 AutoFadeParamSet(float cycle,u8 arryNum)
{
	u8 i=0,y=0;
	colorParames.auto_Circle=cycle*PWM_CYCLE_COUNTER;
	colorParames.ArryNum=arryNum;
	colorParames.colorStep= (cycle*10)/arryNum;//(cycle*1000)/arryNum/100;
	//-----每个大周期中的 每个小阶段的切换时间点配置------
	for ( i = 0; i < colorParames.ArryNum; i++)
	{
		colorParames.auto_Step[i]=colorParames.auto_Circle/colorParames.ArryNum*i;
	}
	//---初始化时，需要首先配置红色LED得占空比为 84% --------
	ledMode_c=AUTO_FADE;
	//purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;
	red_ccr=840;
	autoFadeIndex=0;
	//-----------
	colorParames.autoFade_Arry[0]= (BIT_RED_BIT5|BIT_GREEN_BIT4);
	colorParames.autoFade_Arry[1]= (BIT_GREEN_BIT4|BIT_BLUE_BIT3);
	colorParames.autoFade_Arry[2]= (BIT_BLUE_BIT3|BIT_WHITE_BIT2);
	colorParames.autoFade_Arry[3]= (BIT_WHITE_BIT2|BIT_A_BIT1);
	colorParames.autoFade_Arry[4]= (BIT_A_BIT1|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[5]= (BIT_PURPLE_BIT0|BIT_RED_BIT5|BIT_GREEN_BIT4);
	colorParames.autoFade_Arry[6]= (BIT_RED_BIT5|BIT_GREEN_BIT4|BIT_BLUE_BIT3|BIT_WHITE_BIT2);
	colorParames.autoFade_Arry[7]= (BIT_BLUE_BIT3|BIT_WHITE_BIT2|BIT_A_BIT1|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[8]= (BIT_RED_BIT5|BIT_GREEN_BIT4|BIT_A_BIT1|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[9]= (BIT_RED_BIT5|BIT_GREEN_BIT4|BIT_WHITE_BIT2|BIT_A_BIT1|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[10]= (BIT_RED_BIT5|BIT_WHITE_BIT2|BIT_A_BIT1|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[11]= (BIT_BLUE_BIT3|BIT_PURPLE_BIT0);
	colorParames.autoFade_Arry[12]= (BIT_RED_BIT5|BIT_BLUE_BIT3|BIT_PURPLE_BIT0);
	// colorParames.autoFade_Arry[13]= (BIT_RED_BIT5|BIT_GREEN_BIT4);
	// colorParames.autoFade_Arry[14]= (BIT_RED_BIT5|BIT_GREEN_BIT4);

}
u8 AutoSundenParamSet(float cycle,u8 arryNum)
{u8 i=0,y=0;
	colorParames.auto_Circle=cycle*PWM_CYCLE_COUNTER;
	colorParames.ArryNum=arryNum;
	colorParames.colorStep= (cycle*10)/arryNum;//(cycle*1000)/arryNum/100;
	//-----每个大周期中的 每个小阶段的切换时间点配置------
	for ( i = 0; i < colorParames.ArryNum; i++)
	{
		colorParames.auto_Step[i]=colorParames.auto_Circle/colorParames.ArryNum*i;
	}
	ledMode_c=AUTO_SUNDDEN;
	autoFadeIndex=0;

}
u8 AutoStrobeParamSet(float cycle)
{u8 i=0,y=0;
	colorParames.auto_Circle=cycle*1000;//mS
	//-----每个大周期中的 每个小阶段的切换时间点配置------
	ledMode_c=AUTO_STROBE;
	autoFadeIndex=0;

}
/****************************************************************************************************
									colors 每次变化时，颜色占空比
采用AutoColor_Arry[6][32]来储存每个时期的颜色占空比
*****************************************************************************************************/
void Colors(void)
{
	int i;
	colorTime++;
	if (colorTime>colorParames.auto_Circle)
	{
		colorTime=0;
		arryIndex=0;
	}
	#if 1
	switch (ledMode_c)
	{
	case AUTO_COLOR:
		if (colorTime==colorParames.auto_Step[arryIndex])
		{
			purple_ccr = colorParames.autoColor_Arry[0][arryIndex];
			a_ccr = colorParames.autoColor_Arry[1][arryIndex];
			white_ccr = colorParames.autoColor_Arry[2][arryIndex];
			blue_ccr = colorParames.autoColor_Arry[3][arryIndex];
			green_ccr = colorParames.autoColor_Arry[4][arryIndex];
			red_ccr = colorParames.autoColor_Arry[5][arryIndex];
			arryIndex++;
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;
		}
		break;
	
	case AUTO_FADE:
		if (colorTime>=colorParames.colorStep)
		{
			colorTime=0;

			//---------------------
			switch (autoFadeIndex)
			{
				case 0:
				
					//----off------------
					purple_ccr=0;
					a_ccr=0;
					white_ccr=0;
					blue_ccr=0;
					//green_ccr=0;
					//red_ccr=0;
					//-----else--------------
					if (red_ccr>27)
					{
						red_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						blue_ccr=19;
					}
					
					if (green_ccr<832)
					{
						green_ccr+=8;
					}

					break;
				case 1:
					//----off------------
					purple_ccr=0;
					a_ccr=0;
					white_ccr=0;
					//blue_ccr=0;
					//green_ccr=0;
					red_ccr=0;
					if (green_ccr>27)
					{
						green_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						white_ccr=19;
					}
					
					if (blue_ccr<832)
					{
						blue_ccr+=8;
					}
					break;
				case 2:
					//----off------------
					purple_ccr=0;
					a_ccr=0;
					//white_ccr=0;
					//blue_ccr=0;
					green_ccr=0;
					red_ccr=0;
					if (blue_ccr>27)
					{
						blue_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						a_ccr=19;
					}
					
					if (white_ccr<832)
					{
						white_ccr+=8;
					}
					break;
				case 3:
					//----off------------
					purple_ccr=0;
					//a_ccr=0;
					//white_ccr=0;
					blue_ccr=0;
					green_ccr=0;
					red_ccr=0;


					if (white_ccr>27)
					{
						white_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						purple_ccr=19;
					}
					
					if (a_ccr<832)
					{
						a_ccr+=8;
					}
					break;
				case 4:
					//----off------------
					//purple_ccr=0;
					//a_ccr=0;
					white_ccr=0;
					blue_ccr=0;
					green_ccr=0;
					red_ccr=0;

					if (a_ccr>27)
					{
						a_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						red_ccr=19;
						green_ccr=19;
					}
					
					if (purple_ccr<832)
					{
						purple_ccr+=8;
					}
					break;
				case 5://ok
					//----off------------
					//purple_ccr=0;
					a_ccr=0;
					white_ccr=0;
					blue_ccr=0;
					//green_ccr=0;
					//red_ccr=0;

					if (purple_ccr>27)
					{
						purple_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						blue_ccr=19;
						white_ccr=19;
					}
					
					if (green_ccr<832)
					{
						green_ccr+=8;
						red_ccr+=8;
					}
					break;
				case 6://ok
					//----off------------
					purple_ccr=0;
					a_ccr=0;
					//white_ccr=0;
					//blue_ccr=0;
					//green_ccr=0;
					//red_ccr=0;

					if (green_ccr>27)
					{
						green_ccr-=8;
						red_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						purple_ccr=19;
						a_ccr=19;
					}
					
					if (blue_ccr<832)
					{
						blue_ccr+=8;
						white_ccr+=8;
					}
					break;
				case 7://ok
					//----off------------
					//purple_ccr=0;
					//a_ccr=0;
					//white_ccr=0;
					//blue_ccr=0;
					green_ccr=0;
					red_ccr=0;

					if (white_ccr>27)
					{
						white_ccr-=8;
						blue_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						green_ccr=19;
						red_ccr=19;
					}
					
					if (purple_ccr<832)
					{
						purple_ccr+=8;
						a_ccr+=8;
					}
					break;
				case 8://ok
					//----off------------
					//purple_ccr=0;
					//a_ccr=0;
					white_ccr=0;
					blue_ccr=0;
					//green_ccr=0;
					//red_ccr=0;

					// if (purple_ccr>27)
					// {
					// 	purple_ccr-=8;
					// 	a_ccr-=8;
					// }
					// else
					// {
					// 	autoFadeIndex++;
					// 	purple_ccr=19;//ok
					// 	a_ccr=840;
					// 	white_ccr=19;
					// }
					//a_ccr=840;
					if (red_ccr<832)
					{
						red_ccr+=8;
						green_ccr+=8;
					}
					else
					{
						autoFadeIndex++;
						purple_ccr=19;//ok
						a_ccr=840;
						white_ccr=19;
					}
					break;
				case 9://ok
					//----off------------
					//purple_ccr=0;
					//a_ccr=0;
					//white_ccr=0;
					blue_ccr=0;
					//green_ccr=0;
					//red_ccr=0;

					if (green_ccr>27)
					{
						green_ccr-=8;
						//red_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						//red_ccr=84;
					}
					red_ccr=840;

					if (white_ccr<832)
					{
						white_ccr+=8;
						//a_ccr+=8;
						purple_ccr+=8;
					}
					break;
				case 10://ok
					//----off------------
					//purple_ccr=0;
					//a_ccr=0;
					//white_ccr=0;
					blue_ccr=0;
					green_ccr=0;
					//red_ccr=0;

					if (white_ccr>27)
					{
						white_ccr-=8;
						a_ccr-=8;
						purple_ccr-=8;
						red_ccr-=8;
					}
					else
					{
						autoFadeIndex++;
						purple_ccr=19;
						blue_ccr=19;
					}
					
					// if (red_ccr<832)
					// {
					// 	red_ccr+=8;
					// }
					break;
				case 11://ok
					//----off------------
					//purple_ccr=0;
					a_ccr=0;
					white_ccr=0;
					//blue_ccr=0;
					green_ccr=0;
					red_ccr=0;

					// if (red_ccr>27)
					// {
					// 	red_ccr-=8;
					// }
					// else
					// {
					// 	autoFadeIndex++;
					// 	red_ccr=19;
					// }
					
					if (blue_ccr<832)
					{
						blue_ccr+=8;
						purple_ccr+=8;
					}
					else
					{
						autoFadeIndex++;
						red_ccr=19;
					}
					
					break;
				case 12://ok
					//----off------------
					//purple_ccr=0;
					a_ccr=0;
					white_ccr=0;
					//blue_ccr=0;
					green_ccr=0;
					//red_ccr=0;

					if (purple_ccr>27)
					{
						purple_ccr-=8;
						blue_ccr-=8;
					}
					else
					{
						autoFadeIndex=0;
						green_ccr=19;
					}
					
					if (red_ccr<832)
					{
						red_ccr+=8;
					}

					break;
				case 13:
					/* code */
					break;
				
				default:
				autoFadeIndex=0;green_ccr=19;red_ccr=840;
				break;
			
			}
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;

		}
		#if 0
		if (colorTime<=colorParames.auto_Step[arryIndex+1])
		{
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_PURPLE_BIT0)
			{
				// if(colorParames.colorPwmDutyDirection&BIT_PURPLE_BIT0)//false:add;true：dec
				// {
				// 	if (purple_ccr<840)
				// 	{
				// 		purple_ccr++;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection |=BIT_PURPLE_BIT0;
				// 	}
					
				// }
				// else
				// {
				// 	if (purple_ccr>0)
				// 	{
				// 		purple_ccr--;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection &=(~BIT_PURPLE_BIT0);
				// 	}
					
				// }

			}
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_A_BIT1)
			{
				// if(colorParames.colorPwmDutyDirection&BIT_A_BIT1)//false:add;true：dec
				// {
				// 	if (a_ccr<840)
				// 	{
				// 		a_ccr++;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection |=BIT_A_BIT1;
				// 	}
					
				// }
				// else
				// {
				// 	if (a_ccr>0)
				// 	{
				// 		a_ccr--;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection &=(~BIT_A_BIT1);
				// 	}
					
				// }

			}
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_WHITE_BIT2)
			{
				// if(colorParames.colorPwmDutyDirection&BIT_WHITE_BIT2)//false:add;true：dec
				// {
				// 	if (white_ccr<840)
				// 	{
				// 		white_ccr++;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection |=BIT_WHITE_BIT2;
				// 	}
					
				// }
				// else
				// {
				// 	if (white_ccr>0)
				// 	{
				// 		white_ccr--;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection &=(~BIT_WHITE_BIT2);
				// 	}
					
				// }

			}
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_BLUE_BIT3)
			{
				// if(colorParames.colorPwmDutyDirection&BIT_BLUE_BIT3)//false:add;true：dec
				// {
				// 	if (blue_ccr<840)
				// 	{
				// 		blue_ccr++;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection |=BIT_BLUE_BIT3;
				// 	}
					
				// }
				// else
				// {
				// 	if (blue_ccr>0)
				// 	{
				// 		blue_ccr--;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection &=(~BIT_BLUE_BIT3);
				// 	}
					
				// }

			}
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_GREEN_BIT4)
			{
				// if(colorParames.colorPwmDutyDirection&BIT_GREEN_BIT4)//false:add;true：dec
				// {
				// 	if (green_ccr<840)
				// 	{
				// 		green_ccr++;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection |=BIT_GREEN_BIT4;
				// 	}
					
				// }
				// else
				// {
				// 	if (green_ccr>0)
				// 	{
				// 		green_ccr--;
				// 	}
				// 	else
				// 	{
				// 		colorParames.colorPwmDutyDirection &=(~BIT_GREEN_BIT4);
				// 	}
					
				// }
				
			}
			if ((colorParames.autoFade_Arry[arryIndex])&BIT_RED_BIT5)
			{
				if(colorParames.colorPwmDutyDirection&BIT_RED_BIT5)//false:add;true：dec
				{
					if (red_ccr<18)red_ccr=18;
					if (red_ccr<832)
					{
						red_ccr+=8;
					}
					else
					{
						colorParames.colorPwmDutyDirection &=(~BIT_RED_BIT5);
					}
					
				}
				else
				{
					if (red_ccr>27)
					{
						red_ccr-=8;
					}
					else
					{
						colorParames.colorPwmDutyDirection |=BIT_RED_BIT5;
					}
				}
			}
			else
			red_ccr=0;
			
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;
			if (colorTime==colorParames.auto_Step[arryIndex+1])arryIndex++;
		}
		#endif
		break;
	
	case AUTO_SUNDDEN:
		if (colorTime>=colorParames.colorStep)
		{
			colorTime=0;
			//--------------------------
			switch (autoFadeIndex)
			{
			case 0:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (red_ccr>27)
				// {
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	blue_ccr=19;
				// }
				
				if (red_ccr<832)
				{
					red_ccr+=8;
					a_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 1:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (red_ccr>27)
				{
					red_ccr-=8;
					a_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					green_ccr=19;
				}
				
				// if (red_ccr<832)
				// {
				// 	red_ccr+=8;
				// 	a_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 2:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (red_ccr>27)
				// {
				// 	red_ccr-=8;
				// 	a_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	green_ccr=19;
				// }
				
				if (green_ccr<832)
				{
					green_ccr+=8;
					a_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 3:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (green_ccr>27)
				{
					green_ccr-=8;
					a_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					blue_ccr=19;
				}
				
				// if (green_ccr<832)
				// {
				// 	green_ccr+=8;
				// 	a_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 4:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (green_ccr>27)
				// {
				// 	green_ccr-=8;
				// 	a_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	blue_ccr=19;
				// }
				
				if (blue_ccr<832)
				{
					blue_ccr+=8;
					a_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 5:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (blue_ccr>27)
				{
					blue_ccr-=8;
					a_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
				}
				
				// if (blue_ccr<832)
				// {
				// 	blue_ccr+=8;
				// 	a_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 6:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (blue_ccr>27)
				// {
				// 	blue_ccr-=8;
				// 	a_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					white_ccr+=8;
					a_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 7:
				//----off------------
				purple_ccr=0;
				//a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					a_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					red_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	white_ccr+=8;
				// 	a_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 8:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	a_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	red_ccr=19;
				// }
				
				if (red_ccr<832)
				{
					red_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 9:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (red_ccr>27)
				{
					red_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					green_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	white_ccr+=8;
				// 	a_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 10:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (red_ccr>27)
				// {
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	green_ccr=19;
				// }
				
				if (green_ccr<832)
				{
					green_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 11:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (green_ccr>27)
				{
					green_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					blue_ccr=19;
				}
				
				// if (green_ccr<832)
				// {
				// 	green_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 12:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (green_ccr>27)
				// {
				// 	green_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	blue_ccr=19;
				// }
				
				if (blue_ccr<832)
				{
					blue_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 13:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (blue_ccr>27)
				{
					blue_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
				}
				
				// if (blue_ccr<832)
				// {
				// 	blue_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 14:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (blue_ccr>27)
				// {
				// 	blue_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					white_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 15:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					red_ccr=19;
					green_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	white_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 16:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	red_ccr=19;
				// 	green_ccr=19;
				// }
				
				if (green_ccr<832)
				{
					green_ccr+=8;
					red_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 17:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (green_ccr>27)
				{
					green_ccr-=8;
					red_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					blue_ccr=19;
					red_ccr=19;
				}
				
				// if (green_ccr<832)
				// {
				// 	green_ccr+=8;
				// 	red_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 18:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (red_ccr>27)
				// {
				// 	green_ccr-=8;
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	blue_ccr=19;
				// 	red_ccr=19;
				// }
				
				if (red_ccr<832)
				{
					blue_ccr+=8;
					red_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 19:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (red_ccr>27)
				{
					blue_ccr-=8;
					red_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					blue_ccr=19;
					green_ccr=19;
				}
				
				// if (red_ccr<832)
				// {
				// 	blue_ccr+=8;
				// 	red_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 20:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (red_ccr>27)
				// {
				// 	blue_ccr-=8;
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	blue_ccr=19;
				// 	green_ccr=19;
				// }
				
				if (green_ccr<832)
				{
					green_ccr+=8;
					blue_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 21:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				//blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (green_ccr>27)
				{
					green_ccr-=8;
					blue_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					red_ccr=19;
				}
				
				// if (green_ccr<832)
				// {
				// 	green_ccr+=8;
				// 	blue_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 22:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (green_ccr>27)
				// {
				// 	green_ccr-=8;
				// 	blue_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	red_ccr=19;
				// }
				
				if (red_ccr<832)
				{
					red_ccr+=8;
					white_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 23:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					red_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					green_ccr=19;
				}
				
				// if (red_ccr<832)
				// {
				// 	red_ccr+=8;
				// 	white_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 24:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	green_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					green_ccr+=8;
					white_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 25:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					blue_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					green_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	green_ccr+=8;
				// 	white_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 26:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	green_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	green_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					blue_ccr+=8;
					white_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 27:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					blue_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					//green_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	blue_ccr+=8;
				// 	white_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 28:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	blue_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	//green_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					//blue_ccr+=8;
					white_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 29:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					//blue_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					blue_ccr=19;
					red_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	//blue_ccr+=8;
				// 	white_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 30:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	//blue_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	blue_ccr=19;
				// 	red_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					white_ccr+=8;
					blue_ccr+=8;
					red_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 31:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				green_ccr=0;
				//red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					blue_ccr-=8;
					red_ccr-=8;
				}
				else
				{
					autoFadeIndex++;
					white_ccr=19;
					blue_ccr=19;
					green_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	white_ccr+=8;
				// 	blue_ccr+=8;
				// 	red_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			case 32:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				// if (white_ccr>27)
				// {
				// 	white_ccr-=8;
				// 	blue_ccr-=8;
				// 	red_ccr-=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// 	white_ccr=19;
				// 	blue_ccr=19;
				// 	green_ccr=19;
				// }
				
				if (white_ccr<832)
				{
					white_ccr+=8;
					blue_ccr+=8;
					green_ccr+=8;
				}
				else
				{
					autoFadeIndex++;
				}
				
				break;
			case 33:
				//----off------------
				purple_ccr=0;
				a_ccr=0;
				//white_ccr=0;
				//blue_ccr=0;
				//green_ccr=0;
				red_ccr=0;
				//-----else--------------

				if (white_ccr>27)
				{
					white_ccr-=8;
					blue_ccr-=8;
					green_ccr-=8;
				}
				else
				{
					autoFadeIndex=0;
					a_ccr=19;
					red_ccr=19;
				}
				
				// if (white_ccr<832)
				// {
				// 	white_ccr+=8;
				// 	blue_ccr+=8;
				// 	green_ccr+=8;
				// }
				// else
				// {
				// 	autoFadeIndex++;
				// }
				
				break;
			
			default:autoFadeIndex=0;
				break;
			}
			
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;
		}
		break;
	case AUTO_STROBE:
		if (colorTime==0)
		{
			//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0.85*PWM_CYCLE_COUNTER;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------
				
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;

		}
		else if (colorTime==11)
		{
			//----off------------
				purple_ccr=0;
				a_ccr=0;
				white_ccr=0;
				blue_ccr=0;
				green_ccr=0;
				red_ccr=0;
				//-----else--------------
				
			TIM1->CCR3=purple_ccr;
			TIM3->CCR4=a_ccr;
			TIM3->CCR3=white_ccr;
			TIM3->CCR2=blue_ccr;
			TIM3->CCR1=green_ccr;
			TIM4->CCR4=red_ccr;
		}
		
		
		break;
	case WIFI_MODE:
			if (dmx_received_flag==1)
			{
				//dmxColorDuty = &dmx_data;
				for ( i = 0; i < 20; i++)
				{
				dmxColorDuty[i].purple_color=dmx_data[i*6];
				dmxColorDuty[i].a_color=dmx_data[i*6+1];
				dmxColorDuty[i].white_color=dmx_data[i*6+2];
				dmxColorDuty[i].blue_color=dmx_data[i*6+3];
				dmxColorDuty[i].green_color=dmx_data[i*6+4];
				dmxColorDuty[i].red_color=dmx_data[i*6+5];
				}
				
				purple_ccr=dmxColorDuty[0].purple_color *84;
				a_ccr=dmxColorDuty[0].a_color*84;
				white_ccr=dmxColorDuty[0].white_color*84;
				blue_ccr=dmxColorDuty[0].blue_color*84;
				green_ccr=dmxColorDuty[0].green_color*84;
				red_ccr=dmxColorDuty[0].red_color*84;
				TIM1->CCR3=purple_ccr;
				TIM3->CCR4=a_ccr;
				TIM3->CCR3=white_ccr;
				TIM3->CCR2=blue_ccr;
				TIM3->CCR1=green_ccr;
				TIM4->CCR4=red_ccr;
			}
			
			
		break;
	default:
		break;
	}

	
	#else
	//----------------------------------------
	if (colorTime==colorParames.auto_Step[0])
	{
		purple_ccr = colorParames.autoColor_Arry[0][0];
		a_ccr = colorParames.autoColor_Arry[1][0];
		white_ccr = colorParames.autoColor_Arry[2][0];
		blue_ccr = colorParames.autoColor_Arry[3][0];
		green_ccr = colorParames.autoColor_Arry[4][0];
		red_ccr = colorParames.autoColor_Arry[5][0];
	}
	else if (colorTime==colorParames.auto_Step[1])
	{
		red_ccr = colorParames.autoColor_Arry[5][1];
	}
	else if (colorTime==colorParames.auto_Step[2])
	{
		red_ccr = colorParames.autoColor_Arry[5][2];
	}
	else if (colorTime==colorParames.auto_Step[3])
	{
		red_ccr = colorParames.autoColor_Arry[5][3];
	}
	else if (colorTime==colorParames.auto_Step[4])
	{
		red_ccr = colorParames.autoColor_Arry[5][4];
	}
	else if (colorTime==colorParames.auto_Step[5])
	{
		red_ccr = colorParames.autoColor_Arry[5][5];
	}
	else if (colorTime==colorParames.auto_Step[6])
	{
		red_ccr = colorParames.autoColor_Arry[5][6];
	}
	else if (colorTime==colorParames.auto_Step[7])
	{
		red_ccr = colorParames.autoColor_Arry[5][7];
	}
	else if (colorTime==colorParames.auto_Step[8])
	{
		red_ccr = colorParames.autoColor_Arry[5][8];
	}
	else if (colorTime==colorParames.auto_Step[9])
	{
		red_ccr = colorParames.autoColor_Arry[5][9];
	}
	else if (colorTime==colorParames.auto_Step[10])
	{
		red_ccr = colorParames.autoColor_Arry[5][10];
	}
	else if (colorTime==colorParames.auto_Step[11])
	{
		red_ccr = colorParames.autoColor_Arry[5][11];
	}
	else if (colorTime==colorParames.auto_Step[12])
	{
		red_ccr = colorParames.autoColor_Arry[5][12];
	}
	else if (colorTime==colorParames.auto_Step[13])
	{
		red_ccr = colorParames.autoColor_Arry[5][13];
	}
	else if (colorTime==colorParames.auto_Step[14])
	{
		red_ccr = colorParames.autoColor_Arry[5][14];
	}
	else if (colorTime==colorParames.auto_Step[15])
	{
		red_ccr = colorParames.autoColor_Arry[5][15];
	}
	else if (colorTime==colorParames.auto_Step[16])
	{
		red_ccr = colorParames.autoColor_Arry[5][16];
	}
	else if (colorTime==colorParames.auto_Step[17])
	{
		red_ccr = colorParames.autoColor_Arry[5][17];
	}
	else if (colorTime==colorParames.auto_Step[18])
	{
		red_ccr = colorParames.autoColor_Arry[5][18];
	}
	else if (colorTime==colorParames.auto_Step[19])
	{
		red_ccr = colorParames.autoColor_Arry[5][19];
	}
	else if (colorTime==colorParames.auto_Step[20])
	{
		red_ccr = colorParames.autoColor_Arry[5][20];
	}
	else if (colorTime==colorParames.auto_Step[21])
	{
		red_ccr = colorParames.autoColor_Arry[5][21];
	}
	else if (colorTime==colorParames.auto_Step[22])
	{
		red_ccr = colorParames.autoColor_Arry[5][22];
	}
	else if (colorTime==colorParames.auto_Step[23])
	{
		red_ccr = colorParames.autoColor_Arry[5][23];
	}
	else if (colorTime==colorParames.auto_Step[24])
	{
		red_ccr = colorParames.autoColor_Arry[5][24];
	}
	else if (colorTime==colorParames.auto_Step[25])
	{
		red_ccr = colorParames.autoColor_Arry[5][25];
	}
	else if (colorTime==colorParames.auto_Step[26])
	{
		red_ccr = colorParames.autoColor_Arry[5][26];
	}
	else if (colorTime==colorParames.auto_Step[27])
	{
		red_ccr = colorParames.autoColor_Arry[5][27];
	}
	else if (colorTime==colorParames.auto_Step[28])
	{
		red_ccr = colorParames.autoColor_Arry[5][28];
	}
	else if (colorTime==colorParames.auto_Step[29])
	{
		red_ccr = colorParames.autoColor_Arry[5][29];
	}
	else if (colorTime==colorParames.auto_Step[30])
	{
		red_ccr = colorParames.autoColor_Arry[5][30];
	}
	else if (colorTime==colorParames.auto_Step[31])
	{
		red_ccr = colorParames.autoColor_Arry[5][31];
	}
//D0~D5=    P---   ---A--------   W------   B----------   G------   R-------   === 
//在    tim1_ch3    time3_ch4   time3_ch3   time3_ch2   time3_ch1   time4_ch4      
//GBWA分别在time3 ch1 2 3 4； LED R 在tim4 ch4；LED_  BL P 在tim1 cha2 ch3
//u16 purple_ccr,a_ccr,white_ccr,blue_ccr,green_ccr, red_ccr;
	TIM1->CCR3=purple_ccr;
	TIM3->CCR4=a_ccr;
	TIM3->CCR3=white_ccr;
	TIM3->CCR2=blue_ccr;
	TIM3->CCR1=green_ccr;
	TIM4->CCR4=red_ccr;
	#endif

	//--------------------------
	//colorTime++;
}
/*****
每个周期46.113s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续1.441s
亮度应该是根据设定，
******/
void AutoColor_1(float brightNessDuty)
{
	#if 0
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(pwmDutySet);//红色
	#endif
	setBLLedLight(998);//背光

	AutoColorParamSet(46,32);
}

/*****
每个周期32.8秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续1.024s
亮度应该是根据设定，
******/
void AutoColor_2(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(32,32);
}

/*****
每个周期23.072秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续721mS
亮度应该是根据设定，
******/
void AutoColor_3(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(23,32);
}

/*****
每个周期 16.4 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  513 mS
亮度应该是根据设定，
******/
void AutoColor_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(16.4,32);
}
/*****
每个周期 11.552 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  360.96 mS
亮度应该是根据设定，
******/
void AutoColor_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(11.5,32);
}

/*****
每个周期 8.224 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  256.9 mS
亮度应该是根据设定，
******/
void AutoColor_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(8.224,32);
}

/*****
每个周期 5.792 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  181 mS
亮度应该是根据设定，
******/
void AutoColor_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(5.792,32);
}

/*****
每个周期 4.128 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  128.997 mS
亮度应该是根据设定，
******/
void AutoColor_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(4.128,32);
}

/*****
每个周期 2.912 秒s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续  90.984 mS
亮度应该是根据设定，
******/
void AutoColor_9(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	setBLLedLight(998);//背光

	
	AutoColorParamSet(2.912,32);
}

/****************************************************************************************************
									2_AutoFade 
颜色13中变化，每种变化时，添加的颜色占空比从0~85%渐变，本来的颜色从85%~0渐变化
变化快慢由周期决定
采用 AutoFade_Arry[6][13],来储存每个时间的颜色占空比
采用 AutoFade_Circle 来设定周期每个周期分成13段；
*****************************************************************************************************/
//====================================================================
/*****
每个周期 20.405 秒s，20.8
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_1(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(21,13);
	

}

//====================================================================
/*****
每个周期 15.113 秒s，15.6
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_2(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(16,13);
	

}

//====================================================================
/*****
每个周期 11.097 秒s，10.4
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_3(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(11,13);
	

}

//====================================================================
/*****
每个周期 8.225 秒s，7.8
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(8,13);
	

}

//====================================================================
/*****
每个周期 6.042 秒s，6.5
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(7,13);
	

}

//====================================================================
/*****
每个周期 4.476 秒s，5.1
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(5.2,13);
	

}

//====================================================================
/*****
每个周期 3.326 秒s，3.9
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(4.0,13);
	

}

//====================================================================
/*****
每个周期 2.429 秒s，2.6
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(2.7,13);
	

}

//====================================================================
/*****
每个周期 1.801 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_9(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoFadeParamSet(1.8,13);
	

}


/****************************************************************************************************
									3.Auto_sudden
*****************************************************************************************************/

//====================================================================
/*****
每个周期 53.347 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_1(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(54,34);
	

}
//====================================================================
/*****
每个周期 39.543 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_2(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(39,34);
	

}

//====================================================================
/*****
每个周期 29.039 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_3(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(29,34);
	

}

//====================================================================
/*****
每个周期 21.512 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(22,34);
	

}

//====================================================================
/*****
每个周期 15.81 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(16,34);
	

}

//====================================================================
/*****
每个周期 11.73 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(12,34);
	

}

//====================================================================
/*****
每个周期 8.704 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(8.7,34);
	

}

//====================================================================
/*****
每个周期 6.342 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(6.5,34);
	

}

//====================================================================
/*****
每个周期 4.726 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void Auto_sudden_9(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoSundenParamSet(4.75,34);
	

}












/****************************************************************************************************
									4.Auto_Strobe  D3 led
*****************************************************************************************************/

//====================================================================
/*****
每个周期 2.049 秒s，
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_1(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	AutoStrobeParamSet(2.049);

}

//====================================================================
/*****
每个周期 1.381 秒s，
全亮 ：11.993mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_2(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(1.381);
	

}

//====================================================================
/*****
每个周期 931.028mS    
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_3(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(931);
	

}

//====================================================================
/*****
每个周期 634.019  mS
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(634);
	

}

//====================================================================
/*****
每个周期 427.951  mS
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 291.518 mS
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(291);
	

}

//====================================================================
/*****
每个周期 197.004mS，
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	AutoStrobeParamSet(197);

}
/*****
每个周期 134.004mS，
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(134);
	

}
/*****
每个周期 91.004mS，
全亮 ：11.982mS  D3
单色从亮到灭 时间 s
******/
void Auto_Strobe_9(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	AutoStrobeParamSet(91);
	

}






//====================================================================
/*********
D0~D5=PAWBGR
**********/
void static_color_1(float brightNessDuty)
{
//	if(brightNessDuty>99)brightNessDuty=99;
//	pwmDutySet= brightNessDuty*999/100;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//红色
	
	
	setBLLedLight(998);//背光
}
/*********
D0~D5=PAWBGR
**********/
void static_color_2(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_3(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}
/*********
D0~D5=PAWBGR
**********/
void static_color_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}
/*********
D0~D5=PAWBGR
**********/
void static_color_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}
/*********
D0~D5=PAWBGR
**********/
void static_color_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(brightNessDuty);//绿色
	setRLedLight(brightNessDuty);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/4);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_9(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_10(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_11(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/2);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_12(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/4);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_13(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/8);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_14(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/4);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_15(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET/2);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_16(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(MAX_BRIGHTNESS_DUTY_PWM_SET);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_17(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(32.8*10);//蓝色
	setGLedLight(72.5*10);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_18(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(328);//白色
	setBLedLight(0);//蓝色
	setGLedLight(725);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_19(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(725);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_20(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(328);//白色
	setBLedLight(725);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_21(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(0);//白色
	setBLedLight(725);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_22(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(328);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(725);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_23(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(328);//白色
	setBLedLight(725);//蓝色
	setGLedLight(725);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_24(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(0);//白色
	setBLedLight(725);//蓝色
	setGLedLight(725);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_25(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(328);//白色
	setBLedLight(0);//蓝色
	setGLedLight(725);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_26(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(725);//
	setWLedLight(328);//白色
	setBLedLight(725);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_27(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(528);//白色
	setBLedLight(328);//蓝色
	setGLedLight(528);//绿色
	setRLedLight(528);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_28(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(528);//
	setWLedLight(0);//白色
	setBLedLight(328);//蓝色
	setGLedLight(528);//绿色
	setRLedLight(528);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_29(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(528);//
	setWLedLight(528);//白色
	setBLedLight(0);//蓝色
	setGLedLight(528);//绿色
	setRLedLight(528);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_30(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(528);//
	setWLedLight(528);//白色
	setBLedLight(528);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(528);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_31(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(0);//紫色
	setALedLight(528);//
	setWLedLight(528);//白色
	setBLedLight(528);//蓝色
	setGLedLight(528);//绿色
	setRLedLight(0);//红色
	
	
	setBLLedLight(998);//背光
}

/*********
D0~D5=PAWBGR
**********/
void static_color_32(float brightNessDuty)
{
	//if(brightNessDuty>99)brightNessDuty=99;
	setPLedLight(MAX_BRIGHTNESS_DUTY);//紫色
	setALedLight(MAX_BRIGHTNESS_DUTY);//
	setWLedLight(MAX_BRIGHTNESS_DUTY);//白色
	setBLedLight(MAX_BRIGHTNESS_DUTY);//蓝色
	setGLedLight(MAX_BRIGHTNESS_DUTY);//绿色
	setRLedLight(MAX_BRIGHTNESS_DUTY);//红色
	
	
	setBLLedLight(998);//背光
}

