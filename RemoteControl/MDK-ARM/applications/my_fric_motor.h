#ifndef MY_FRIC_MOTOR_H
#define MY_FRIC_MOTOR_H

#include "main.h"
#include "bsp_uart.h"
#include "tim.h"

void Fric_Motor_Control(void);
void PWM_SetDuty(TIM_HandleTypeDef *tim,uint32_t tim_channel,float duty);

#endif
