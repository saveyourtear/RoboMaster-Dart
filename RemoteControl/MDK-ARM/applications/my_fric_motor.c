#include "my_fric_motor.h"

/*
CH1 PA0  S
CH2 PA1  T
CH3 PA2  U
CH4 PA3  V


*/


extern rc_info_t rc;

void PWM_SetDuty(TIM_HandleTypeDef *tim,uint32_t tim_channel,float duty){  //设置PWM占空比
	
	switch(tim_channel){	
		case TIM_CHANNEL_1: tim->Instance->CCR1 = (PWM_RESOLUTION*duty) - 1;break;
		case TIM_CHANNEL_2: tim->Instance->CCR2 = (PWM_RESOLUTION*duty) - 1;break;
		case TIM_CHANNEL_3: tim->Instance->CCR3 = (PWM_RESOLUTION*duty) - 1;break;
		case TIM_CHANNEL_4: tim->Instance->CCR4 = (PWM_RESOLUTION*duty) - 1;break;
	}
	
}

void Fric_Motor_Control(void)
{
	if(rc.sw2==3)// 如果右拨杆拨到中间 摩擦轮电机开始校准
		{

			PWM_SetDuty(&htim2,TIM_CHANNEL_1,0.05);		
			PWM_SetDuty(&htim2,TIM_CHANNEL_2,0.05);
			PWM_SetDuty(&htim2,TIM_CHANNEL_3,0.05);		
			PWM_SetDuty(&htim2,TIM_CHANNEL_4,0.05);
		}
		
		if(rc.sw2==1)// 如果右拨杆拨到上边 摩擦轮电机开始旋转  摩擦轮占空比 0.26——0.31
		{

			
			PWM_SetDuty(&htim2,TIM_CHANNEL_1,0.0910);			
			PWM_SetDuty(&htim2,TIM_CHANNEL_2,0.0910);
			PWM_SetDuty(&htim2,TIM_CHANNEL_3,0.0910);			
			PWM_SetDuty(&htim2,TIM_CHANNEL_4,0.0910);
		}                                    
}
