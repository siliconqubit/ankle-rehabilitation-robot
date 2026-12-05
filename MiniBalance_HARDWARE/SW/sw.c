//#include "sw.h"



//extern int sld_flag; 
//extern int swa,swb,swc;

//void SwGpioInit(void)
//{
//	GPIO_InitTypeDef GPIO_InitStructure;

//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
//	GPIO_Init(GPIOC, &GPIO_InitStructure);
//	
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
//	
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_4;
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
//	GPIO_Init(GPIOA, &GPIO_InitStructure);
//}

//void SwInit(void)
//{
//	EXTI_InitTypeDef EXTI_InitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
////	GPIO_InitTypeDef GPIO_InitStructure;

////	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
////	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
////	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);//注意要打开SYSCFG时钟


//	
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOC,EXTI_PinSource3); //yingshe
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOC,EXTI_PinSource4); //yingshe
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOC,EXTI_PinSource5); //yingshe
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB,EXTI_PinSource0); //yingshe
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB,EXTI_PinSource1); //yingshe
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOA,EXTI_PinSource7); //yingshe
//		
//	EXTI_InitStructure.EXTI_Line = EXTI_Line3;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	EXTI_InitStructure.EXTI_Line = EXTI_Line4;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	EXTI_InitStructure.EXTI_Line = EXTI_Line5;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	EXTI_InitStructure.EXTI_Line = EXTI_Line0;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	EXTI_InitStructure.EXTI_Line = EXTI_Line1;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	EXTI_InitStructure.EXTI_Line = EXTI_Line7;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt; 
//  EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  
//  EXTI_Init(&EXTI_InitStructure);
//	
//	
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI4_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI0_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn; 
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x01; 
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
//	NVIC_Init(&NVIC_InitStructure); 
//}





//void EXTI0_IRQHandler(void) 
//{ 
//  if(EXTI_GetITStatus(EXTI_Line0) != RESET) 
//	{
//     EXTI_ClearITPendingBit(EXTI_Line0);
//		if (sld_flag == 1)
//		{
//			TIM3 -> CNT = 0xC8E8;	
//			PWMA=0;
//			INA=1;
//			swa=2;
//		}
//	}
//}

//void EXTI1_IRQHandler(void) 
//{ 
//  if(EXTI_GetITStatus(EXTI_Line1) != RESET) 
//	{
//     EXTI_ClearITPendingBit(EXTI_Line1);
//		if (sld_flag == 1)
//		{
//			TIM3 -> CNT = 8572;
//			PWMA=0;
//			INA=1;
//			swa=1;
//		}
//	}
//}

//void EXTI3_IRQHandler(void) 
//{ 
//  if(EXTI_GetITStatus(EXTI_Line3) != RESET) 
//	{
//     EXTI_ClearITPendingBit(EXTI_Line3);
//		if (sld_flag == 1)
//		{
//			TIM5 -> CNT = 0xC8E8;
//			PWMC=0;
//			INC=1;
//			swc=2;
//		}			
//	}
//}

//void EXTI4_IRQHandler(void) 
//{ 
//  if(EXTI_GetITStatus(EXTI_Line4) != RESET) 
//	{
//     EXTI_ClearITPendingBit(EXTI_Line4);
//		if (sld_flag == 1)
//		{
//			TIM4 -> CNT = 0xC8E8;	
//			PWMB=0;
//			INB=1;
//			swb=2;
//		}
//	}
//}

//void EXTI9_5_IRQHandler(void) 
//{ 
//  if(EXTI_GetITStatus(EXTI_Line5) != RESET) 
//	{
//    EXTI_ClearITPendingBit(EXTI_Line5);
//		if (sld_flag == 1)
//		{
//			TIM4 -> CNT = 8572;
//			PWMB=0;
//			INB=1;
//			swb=1;
//		}			
//	}
//	if(EXTI_GetITStatus(EXTI_Line7) != RESET) 
//	{
//    EXTI_ClearITPendingBit(EXTI_Line7);
//		if (sld_flag == 1)
//		{
//			TIM5 -> CNT = 8572;	
//			PWMC=0;
//			INC=1;
//			swc=1;
//		}			
//	}
//}
