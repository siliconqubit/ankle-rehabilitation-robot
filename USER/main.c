#include "stm32f4xx.h"
#include "sys.h"  

//--------------功能介绍-----------------
//电机控制：CAN1（PA12-CTX/PA11-CRX）
//扭矩读取：RS485-UART3（PB10-TXD/PB11-RXD）
//角度读取：PWM-TIM5（PA0/PA1/PA2）
//上位机通讯：UART5（PC12-TX/PD2-RX）

//--------------------------------------

long torq1,torq2,torq3;   //传感器扭矩值
long angx, angy, angz;    //传感器角度值
u8 torqf;                 //扭矩读取标志

u8 xtd[4];
float xtt=12.5;
//--------------主函数-------------------
int main(void)
{
	
	
	u8 canbuf8[8];



	delay_init(168);                                                        //=====主频168M
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);                         //=====设置系统中断优先级分组2 
	Uart3Init(115200);                                                      //串口初始化波特率为115200
	Uart4Init(115200);                                                      //串口初始化波特率为115200
	CAN1_Mode_Init(CAN_SJW_1tq,CAN_BS2_6tq,CAN_BS1_7tq,6,CAN_Mode_Normal);  //CAN初始化环回模式,波特率1000Kbps
	canbuf8[0] = 0x91;
	CAN1_Send_Msg(canbuf8,8,0x001);
	TIM3_Init(50-1,8400-1);	                                              //主程序中断,定时器时钟84M，分频系数8400，所以84M/8400=10Khz的计数频率，计数5000次为500ms     
	TIM5_CH1_Cap_Init(0XFFFFFFFF,42-1);                                     //pwm角度读取以1Mhz的频率计数 （84-1）
	
	u8 canbuf[8];
	u8 qidong[1];
	
	
	
	
	
	
	

  while(1)
	{
		
		canbuf[0]=0x91;
//	  CAN1_Send_Msg(canbuf,8);
//		delay_ms(10);
//		FloatToByte(xtt, xtd);
//		
//		canbuf[0]=0x95;
//		canbuf[1]=0x43;
//		canbuf[2]=0x30;
//		canbuf[3]=0x10;
//		canbuf[4]=0x00;
//		canbuf[5]=0x00;
//		canbuf[6]=0x04;
//		canbuf[7]=0x00;
//		CAN1_Send_Msg(canbuf,8);

		senddt();
		delay_ms(10);
	}
}




