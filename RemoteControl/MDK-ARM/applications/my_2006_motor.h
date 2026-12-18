#ifndef MY_2006_MOTOR_H
#define MY_2006_MOTOR_H

#include "stdint.h"
#include "CAN_receive.h"
#include "pid.h"
#include "bsp_uart.h"

int32_t  Pch_To_Speed(int32_t Channel,int32_t Speed_Max);
float Calc_motor_count(float count);
void Bullets_Pushed_Control(void);



#endif
