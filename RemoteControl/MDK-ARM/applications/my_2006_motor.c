#include "my_2006_motor.h"


extern motor_measure_t motor_chassis[8];
extern rc_info_t rc;
extern int32_t initial_position2;
extern int32_t initial_position1;

int16_t ecd_count[2] = {0,0};
int16_t speed_set_0 = 0;
int16_t speed_set_1 = 0;
int16_t give_current_0 = 0;
int16_t give_current_1 = 0;
int32_t Target_Position_0 = 0;
int32_t Target_Position_1 = 0;



pid_struct_t pid_position_0;
pid_struct_t pid_speed_0;

pid_struct_t pid_position_1;
pid_struct_t pid_speed_1;

int32_t  Pch_To_Speed(int32_t Channel,int32_t Speed_Max)
{
	int32_t Speed=0;
	Speed=( Channel+660) * (Speed_Max +Speed_Max) / (660 +660) -Speed_Max;
	return Speed;
}



void Calc_Total_Angle(uint16_t i)
{
	
	
	if ((motor_chassis[i].ecd - motor_chassis[i].last_ecd> 4096))
    {
        ecd_count[i]--;
    }
  
   else if(motor_chassis[i].ecd - motor_chassis[i].last_ecd < -4096)
    {
        ecd_count[i]++;
    }
    motor_chassis[i].total_angle=ecd_count[i]*8192+motor_chassis[i].ecd;

}

float Calc_motor_count(float count)
{
	return count*8191*36;
}

void Bullets_Pushed_Control(void)
{
	
	

	
	
	
	//�������
	Calc_Total_Angle(0);            
	Calc_Total_Angle(1);
		
	if(rc.sw2==1&&rc.sw1==3) // Ħ���ֿ����� �������ͣת �ſ����ƶ���ҡ�˷������
	{
		
		speed_set_0 = Pch_To_Speed(rc.ch2,12000);
		
			give_current_0 = pid_calc(&pid_speed_0,speed_set_0,motor_chassis[0].speed_rpm );

		CAN_cmd_chassis(give_current_0,0,0,0);	
		
		
	}
	
	
	if(rc.sw2==2&&rc.sw1==3) //�Ҳ������²� ת��m2006
	{
		
		speed_set_0 = Pch_To_Speed(rc.ch2,12000);
		speed_set_1 = Pch_To_Speed(rc.ch4,10000);
		give_current_0 = pid_calc(&pid_speed_0,speed_set_0,motor_chassis[0].speed_rpm );
		give_current_1 = pid_calc(&pid_speed_1,speed_set_1,motor_chassis[1].speed_rpm);
		
		
		CAN_cmd_chassis(give_current_0,give_current_1,0,0);
		
		
	}
	
	
	
	
	
	
	if(rc.sw1==2&&rc.sw2==3) //�󲦸����²���������
	{
		
	if(  HAL_GPIO_ReadPin(key_GPIO_Port , key_Pin) == GPIO_PIN_SET)
	  {
		  CAN_cmd_chassis(0,0,0,0);
	  }else 
			{             
               if(motor_chassis[0].total_angle>=(initial_position1-300))
			      { 
							
						speed_set_1 = -5000;
		                give_current_1 = pid_calc(&pid_speed_1,speed_set_1,motor_chassis[1].speed_rpm);
		                 	
						
			      	    CAN_cmd_chassis(0,give_current_1,0,0);
		 
			      }else{
			               Target_Position_0 = initial_position1;
		                 speed_set_0 = pid_calc(&pid_position_0,Target_Position_0,motor_chassis[0].total_angle);
		                 give_current_0 = pid_calc(&pid_speed_0,speed_set_0,motor_chassis[0].speed_rpm);
		                 	
		                 CAN_cmd_chassis(give_current_0,0,0,0);
			           }
			}
						

	  }
		
	if(rc.sw1==3&&rc.sw2==3)
	{
		CAN_cmd_chassis(0,0,0,0);
	}
	
	 	

}

while(1){
	imu_get_data();
	if()
}