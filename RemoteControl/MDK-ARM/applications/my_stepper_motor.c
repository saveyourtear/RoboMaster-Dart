#include "my_stepper_motor.h"
#include "bsp_imu.h"
#include "my_fric_motor.h"

/*
		    ENA		PUL		DIR
Motor1		PF1	I1	PD13 G	PF0  I2
Motor2		PE5	J1	PD14 F	PE4  J2      F��pwm�������
Motor3		PE6	K1	PD15 E	PE12 K2  


*/
/* ============================== ����������崥����ʱ����ʼ�� ============================== */
extern imu_t              imu;
extern rc_info_t    rc;
extern int motor1_PWM_num;
extern int motor3_PWM_num;


TIM_OC_InitTypeDef Motor_PWM_sConfigOC = {0};

/* ============================== ��������������� ============================== */

void Motor1_pwm_Set(int motor1_n)
{ 
   Motor_PWM_sConfigOC.Pulse = motor1_n;                                         //ռ�ձ�����
   HAL_TIM_PWM_ConfigChannel(&htim4, &Motor_PWM_sConfigOC, TIM_CHANNEL_2);
}
void Motor2_pwm_Set(int motor2_n)
{
   Motor_PWM_sConfigOC.Pulse = motor2_n;
   HAL_TIM_PWM_ConfigChannel(&htim4, &Motor_PWM_sConfigOC, TIM_CHANNEL_3);
}
void Motor3_pwm_Set(int motor3_n)
{
   Motor_PWM_sConfigOC.Pulse = motor3_n;
   HAL_TIM_PWM_ConfigChannel(&htim4, &Motor_PWM_sConfigOC, TIM_CHANNEL_4);
}

/* ============================== �������ʹ��/ʧ�� ============================== */

void Motor1_enable(void)			// ���1ʹ��
{
	HAL_GPIO_WritePin(ENA1_GPIO_Port, ENA1_Pin, GPIO_PIN_SET);
}
void Motor2_enable(void)			// ���2ʹ��
{
	HAL_GPIO_WritePin(ENA2_GPIO_Port, ENA2_Pin, GPIO_PIN_SET);
}
void Motor3_enable(void)			// ���3ʹ��
{
	HAL_GPIO_WritePin(ENA3_GPIO_Port, ENA3_Pin, GPIO_PIN_SET);
}


void Motor1_disable(void)			// ���1ʧ��
{
	HAL_GPIO_WritePin(ENA1_GPIO_Port, ENA1_Pin, GPIO_PIN_RESET);
}
void Motor2_disable(void)			// ���2ʧ��
{
	HAL_GPIO_WritePin(ENA2_GPIO_Port, ENA2_Pin, GPIO_PIN_RESET);
}
void Motor3_disable(void)			// ���3ʧ��
{
	HAL_GPIO_WritePin(ENA3_GPIO_Port, ENA3_Pin, GPIO_PIN_RESET);
}


/* ============================== �������������� ============================== */

void Motor1_course(char course_mod)			// ���1�ı䷽��
{
	if(course_mod == 1){HAL_GPIO_WritePin(DIR1_GPIO_Port,DIR1_Pin,GPIO_PIN_SET);}		// ��ת
	else if(course_mod == 0){HAL_GPIO_WritePin(DIR1_GPIO_Port, DIR1_Pin, GPIO_PIN_RESET);}			// ��ת
}
void Motor2_course(char course_mod)			// ���2�ı䷽��
{
	if(course_mod == 1){HAL_GPIO_WritePin(DIR2_GPIO_Port,DIR2_Pin, GPIO_PIN_SET);}
	else if(course_mod == 0){HAL_GPIO_WritePin(DIR2_GPIO_Port,DIR2_Pin, GPIO_PIN_RESET);}
}
void Motor3_course(char course_mod)			// ���3�ı䷽��
{
	if(course_mod == 1){HAL_GPIO_WritePin(DIR3_GPIO_Port,DIR3_Pin, GPIO_PIN_SET);}
	else if(course_mod == 0){HAL_GPIO_WritePin(DIR3_GPIO_Port,DIR3_Pin, GPIO_PIN_RESET);}
}
	void Step_Motor_Control(void)
{	   
	
		if(rc.sw1==3)//   ����󲦸˲����м� 	�������ֹͣת��
		{
			HAL_TIM_PWM_Stop_IT(&htim4, TIM_CHANNEL_2);		// ֹͣ���PWM
			HAL_TIM_PWM_Stop_IT(&htim4, TIM_CHANNEL_4);		// ֹͣ���PWM
			
		}
		
		if(rc.sw1==1)// ����󲦸˲����ϱ� 	�����������ת��
		{
			

			if(rc.ch1>0) //��ҡ���Ҳ� �ײ������ת
			{				
				 HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);
			
				 Motor1_course(1);
			}
			if(rc.ch1<0) //��ҡ����
			{
				 HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);	
	
				 Motor1_course(0);
			}
			if(rc.ch3>0) //��ҡ�����Ҳ� �����������ת��
			{			
				 HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);	
				
				 Motor3_course(1);
			}
			if(rc.ch3<-5) //��ҡ������ �����������ת��
			{
				 HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);	
				
				 Motor3_course(0);
			}
		}
		
		
		if(rc.sw1==3&&rc.sw2==3)// ���˶������м� �������ʧ��
		{
			Motor1_disable();			// ���1ʧ��
			Motor2_disable();			// ���2ʧ��
			Motor3_disable();			// ���3ʧ��
		}
	}



void auto_aim_outpost(int yaw_pwmnum, int pit_pwmnum)                     //ǰ��վ�Զ���׼ ��ƫ6.5 ����15897.4m �߶�1410mm
{
	
	static int flag_1 = 0;
	if(flag_1 == 0)
	{
	
		motor1_PWM_num = 0;
	  motor3_PWM_num = 0;
		flag_1 = 1;
	}
	
    if(motor1_PWM_num < yaw_pwmnum)
    {
    HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);
    Motor3_course(1);
    }
   
    
   if(motor3_PWM_num < pit_pwmnum)
   	
   {
   HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);
   Motor1_course(0);
   }

	
}

void auto_aim_base(int yaw_pwmnum , int pit_pwmnum)                      //�����Զ���׼ ��ƫ7.3 ����25422.1m  
{
	
	static int flag_2 = 0;
	if(flag_2 == 0)
	{
		motor1_PWM_num = 0;
	    motor3_PWM_num = 0;
		flag_2 = 1;
	}
	    if(motor1_PWM_num < yaw_pwmnum)
	    {
	    HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_4);
	    Motor3_course(0);
	    }
        
	    if(motor3_PWM_num < pit_pwmnum)
	    {
	    HAL_TIM_PWM_Start_IT(&htim4, TIM_CHANNEL_2);
	    Motor1_course(0);
	    }
    
}
