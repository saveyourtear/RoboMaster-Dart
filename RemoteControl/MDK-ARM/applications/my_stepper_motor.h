#ifndef MY_STEPPER_MOTOR_H
#define MY_STEPPER_MOTOR_H

#include "tim.h"
#include "bsp_uart.h"
#include "my_2006_motor.h"

extern TIM_HandleTypeDef htim2;

void Motor_PWM_MX_TIM2_Init(void);

void Motor1_pwm_Set(int motor1_n);
void Motor2_pwm_Set(int motor2_n);
void Motor3_pwm_Set(int motor3_n);
void Motor4_pwm_Set(int motor4_n);

void Motor1_enable(void);
void Motor2_enable(void);
void Motor3_enable(void);
void Motor4_enable(void);

void Motor1_disable(void);
void Motor2_disable(void);
void Motor3_disable(void);
void Motor4_disable(void);

void Motor1_course(char course_mod);
void Motor2_course(char course_mod);
void Motor3_course(char course_mod);
void Motor4_course(char course_mod);

void Step_Motor_Control(void);
void auto_aim_outpost(int yaw_pwmnum , int pit_pwmnum);
void auto_aim_base(int yaw_pwmnum , int pit_pwmnum);
#endif 
