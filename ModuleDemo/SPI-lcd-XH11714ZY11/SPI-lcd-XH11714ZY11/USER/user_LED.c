/*
该文件主要是书写各种LED的模式



*/

#include "user_led.h"


#define MAX_BRIGHTNESS_DUTY 84.00
#define MAX_BRIGHTNESS_DUTY_PWM_SET 840 //84.00*1000/100
uint16_t pwmDutySet;

/****************************************************************************************************
									1_AutoColor
*****************************************************************************************************/

/*****
每个周期46.113s，
包括32中颜色 C6_1 + c5_2 + c5_3 + C5_4 c5_5 +C6_6 =6+10+10+5+1
每种样色持续1.441s
亮度应该是根据设定，
******/
void AutoColor_1(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	setPLedLight(0);//紫色
	setALedLight(0);//
	setWLedLight(0);//白色
	setBLedLight(0);//蓝色
	setGLedLight(0);//绿色
	setRLedLight(pwmDutySet);//红色
	
	
	setBLLedLight(998);//背光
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
}

/****************************************************************************************************
									2_AutoFade
*****************************************************************************************************/
//====================================================================
/*****
每个周期 20.405 秒s，
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_1(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 15.113 秒s，
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_2(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 11.097 秒s，
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_3(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 8.225 秒s，
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_4(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 6.042 秒s，
单色从暗到最亮时间：1.577s
单色从亮到灭 时间 1.557s
******/
void AutoFade_5(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 4.476 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_6(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 3.326 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_7(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 2.429 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_8(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

}

//====================================================================
/*****
每个周期 1.085 秒s，
单色从暗到最亮时间：
单色从亮到灭 时间 s
******/
void AutoFade_9(float brightNessDuty)
{
	if(brightNessDuty>99)brightNessDuty=99;
	pwmDutySet= brightNessDuty*999/100;
	
	
	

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

