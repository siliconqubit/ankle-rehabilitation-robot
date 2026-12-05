#ifndef __MOTOR_H
#define __MOTOR_H
#include <sys.h>	 
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/

#define PWMC   TIM2->CCR3  
#define PWMB   TIM2->CCR2 
#define PWMA   TIM2->CCR1 

#define INC   PBout(2)  
#define INB   PCout(11)  
#define INA   PAout(6)  

#define LMA1   PCout(13) 
#define LMA2   PCout(14)
#define LMB1   PCout(1)
#define LMB2   PCout(2)
#define LMC1   PCout(0)
#define LMC2   PCout(15)



void PWM_Read_Init(u16 arr,u16 psc);
//void TIM2_IRQHandler(void);
//void TIM3_PWM_Init(u32 arr,u32 psc);
void TIM5_CH1_Cap_Init(u32 arr,u16 psc);
void TIM3_Init(u32 arr,u32 psc);
void TIM3_IRQHandler(void);
void Torq_Control(int16_t torqVaule, u8 motoID);
void Speed_Control(int16_t speedVaule, u8 motoID);
void Speed_Control2(float speedVaule);
void Angle_Control(int16_t angleVaule, u8 motoID);
void Angle_Control2(float angleVaule);
#endif
