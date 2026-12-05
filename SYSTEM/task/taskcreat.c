//#include "sys.h"
//#include "taskcreat.h"	

////--------------------定义全局变量-------------------------
//xQueueHandle xQueueRx;                //传输数据队列
//xSemaphoreHandle xSemaphoreRecf;
//QueueHandle_t ADC_Queue;		          //传输ADC数据
//#define ADC_Q_Num  2		              //最多可以存储1组数据
//#define ADC_LEN   16



//static void AppTaskCreate (void);
//static TaskHandle_t xHandleTaskStart = NULL;
//static void Send_sbus_TaskStart(void *pvParameters);
//static void SliderTaskStart(void *pvParameters);
//static void M2006TaskStart(void *pvParameters);
//static void LockMotorTaskStart(void *pvParameters);
//static void DisplayTaskStart(void *pvParameters);



//extern int lmflag;
//extern u16 Yaogan[16];
//extern u16 StateV[16];
//extern int ta,tb,tc;
//extern u16 sliderlen[3];
//extern int anglex,angley;
//extern int SWmodes;
//extern u16 RoboHight;
//u16 RoboHight0;
//int NY1, NY2, NY3;
//int taj[10],tbj[10],tcj[10];
//extern int lgm,lgs;

///*
//*********************************************************************************************************
//*	函 数 名: non_linear_transition
//*	功能说明: 实现速度的非线性转换，使得M2006驱动电机在低速时随摇杆的变化改变较慢，在高速时变化较快
//*	形    参：从摇杆通道中读出的速度值
//*	返 回 值: 经过非线性变换的电机需求速度
//* Author: L
//*********************************************************************************************************
//*/
//int non_linear_transition(int x){
//	if (x<1400){
//	x=1400-((1400-x)*(1400-x)/600);
//	}
//	else{
//	x=1400+((1400-x)*(1400-x)/600);
//	}
//	return x;
//}

////----------------上锁电机子任务--------------------/
//static void LockMotorTaskStart(void *pvParameters)   
//{
//    while(1)
//    {
//			if(lmflag==1)
//			{
//				LMA1=0;LMA2=1;
//				LMB1=0;LMB2=1;
//				LMC1=0;LMC2=1;
//				vTaskDelay(1000);
//				lmflag=0;
//			}
//			else if(lmflag==2)
//			{
//				LMA1=1;LMA2=0;
//				LMB1=1;LMB2=0;
//				LMC1=1;LMC2=0;
//				vTaskDelay(1000);
//				lmflag=0;
//			}
//			else 
//			{
//				LMA1=0;LMA2=0;
//				LMB1=0;LMB2=0;
//				LMC1=0;LMC2=0;
//			}
//		}
//}

////----------------SBUS串口发送子任务--------------------/
//static void Send_sbus_TaskStart(void *pvParameters)   
//{
//    while(1)
//    {
////			decodedate(receiver_zhi,Yaogan);
////			send_sbus3(Yaogan);
////			delay_ms(2);
////			send_sbus1(StateV);
////			delay_ms(100);
//		}
//}

////----------------LCD显示子任务--------------------/
//static void DisplayTaskStart(void *pvParameters)   
//{
//    while(1)
//    {
//			Receive_display(Yaogan,StateV);
//			vTaskDelay(50);
//		}
//}

////----------------M2006驱动电机子任务--------------------/
//int tta,ttb,ttc,ttd;
//static void M2006TaskStart(void *pvParameters)   
//{
//    while(1)
//    {
////			if(SWmodes == 4)
////			{
////				static int i;
////				for( i=0; i<4; i++)
////				{	
////					if (Yaogan[5]<1580&&Yaogan[5]>1400){Yaogan[5]=1400;}
////					if (Yaogan[6]<1580&&Yaogan[6]>1400){Yaogan[6]=1400;}
////					if (Yaogan[7]<1580&&Yaogan[7]>1400){Yaogan[7]=1400;}
////					NY1=non_linear_transition(Yaogan[5]);
////					NY2=non_linear_transition(Yaogan[6]);
////					NY3=non_linear_transition(Yaogan[7]);
////					motor_pid[0].target = 10*(NY1-1400)+10*(NY2-1400)+ 5*(NY3-1400);		//target is the speed of motor
////					motor_pid[1].target = 10*(NY1-1400)- 0*(NY2-1400)-10*(NY3-1400);
////					motor_pid[2].target = 10*(NY1-1400)-10*(NY2-1400)+ 5*(NY3-1400);
////				
////					motor_pid[i].f_cal_pid(&motor_pid[i],moto_chassis[i].speed_rpm);    //根据设定值进行PID计算。
////				}
////				CAN1_SEND( motor_pid[0].output,motor_pid[1].output,motor_pid[2].output,motor_pid[3].output);                //CAN发送	
////				vTaskDelay(40);
////			}
////			else 
////			{
////				CAN1_SEND( 0,0,0,0);                //CAN发送	
////			}
////			CAN1_SEND( tta,ttb,ttc,ttd);
//			vTaskDelay(40);
//		}
//}

////----------------滑块电机子任务--------------------/
//int ti;
//int tas,tbs,tcs;
//int ta0,tb0,tc0,tae,tbe,tce;
//static void SliderTaskStart(void *pvParameters)   //LCD屏显示子任务
//{
//	ta=8000;
//	tb=8000;
//	tc=8000;
//	ta0=8000;
//	tb0=8000;
//	tc0=8000;

//    while(1)
//    {
//			if (lgs == 1)
//			{
//				if (lgm == 1){ta=1500;tb=1500;tc=1500;}
//				else if (lgm == 2){ta=4000;tb=4000;tc=4000;}
//				else if (lgm == 4){ta=12000;tb=12000;tc=12000;}
//				else if (lgm == 3)
//				{
//					if(RoboHight<10){RoboHight=RoboHight0;}
//					else{RoboHight0=RoboHight;}
//			
//					if(RoboHight>=2000){ta = 12000;tb = 12000;tc = 12000;}
//					else if(RoboHight>=450)
//					{
//						ta = sliderlen[0];
//						tb = sliderlen[1];
//						tc = sliderlen[2];
//						tas = 0;
//						tbs = 0;
//						tcs = 0;
//						for(ti=0;ti<9;ti++)
//						{
//							taj[ti]=taj[ti+1];
//							tbj[ti]=tbj[ti+1];
//							tcj[ti]=tcj[ti+1];
//							tas = tas + 0.09*taj[ti];
//							tbs = tbs + 0.09*tbj[ti];
//							tcs = tcs + 0.09*tcj[ti];
//						}
//						ta = tas + 0.18*ta;
//						tb = tbs + 0.18*tb;
//						tc = tcs + 0.18*tc;
//						taj[9] = ta;
//						tbj[9] = tb;
//						tcj[9] = tc;
//					}			
//					if(ta<=3000){ta = 3000;} else if(ta>=12000){ta = 12000;}
//					if(tb<=3000){tb = 3000;} else if(tb>=12000){tb = 12000;}
//					if(tc<=3000){tc = 3000;} else if(tc>=12000){tc = 12000;}	
//				}		
//				else {ta=4000;tb=4000;tc=4000;}
//				tae=ta-ta0;
//				tbe=tb-tb0;
//				tce=tc-tc0;
//				if((tae<=200)&&(tae>=-200)){ta=ta0;}else{ta0=ta;}
//				if((tbe<=200)&&(tbe>=-200)){tb=tb0;}else{tb0=tb;}
//				if((tce<=200)&&(tce>=-200)){tc=tc0;}else{tc0=tc;}
//			
//				pid_cal(ta,tb,tc);
//				vTaskDelay(40);
//			}
//			else if (lgs == 4){Set_Pwm(6000,6000,6000);}
//			else if (lgs == 3){Set_Pwm(0,0,0);}
//			else if (lgs == 2){Set_Pwm(-6000,-6000,-6000);}
//			
//		}
//}


///*
//*********************************************************************************************************
//*	函 数 名: AppTaskCreate
//*	功能说明: 创建应用任务
//*	形    参：无
//*	返 回 值: 无
//*********************************************************************************************************
//*/
//static void AppTaskCreate (void)
//{
//	ADC_Queue = xQueueCreate(ADC_Q_Num, ADC_LEN * sizeof(u16));
////	xTaskCreate( LockMotorTaskStart,     		/* 任务函数  */
////                 "LockMotorTaskStart",   		/* 任务名    */
////                 512,            		/* 任务栈大小，单位word，也就是4字节 */
////                 NULL,           		/* 任务参数  */
////                 4,              		/* 任务优先级*/
////                 &xHandleTaskStart );   /* 任务句柄  */
//	xTaskCreate( SliderTaskStart,     		/* 任务函数  */
//                 "SliderTaskStart",   		/* 任务名    */
//                 512,            		/* 任务栈大小，单位word，也就是4字节 */
//                 NULL,           		/* 任务参数  */
//                 5,              		/* 任务优先级*/
//                 &xHandleTaskStart );   /* 任务句柄  */
//	xTaskCreate( M2006TaskStart,     		/* 任务函数  */
//                 "M2006TaskStart",   		/* 任务名    */
//                 512,            		/* 任务栈大小，单位word，也就是4字节 */
//                 NULL,           		/* 任务参数  */
//                 6,              		/* 任务优先级*/
//                 &xHandleTaskStart );   /* 任务句柄  */
////	xTaskCreate( DisplayTaskStart,     		/* 任务函数  */
////                 "DisplayTaskStart",   		/* 任务名    */
////                 512,            		/* 任务栈大小，单位word，也就是4字节 */
////                 NULL,           		/* 任务参数  */
////                 7,              		/* 任务优先级*/
////                 &xHandleTaskStart );   /* 任务句柄  */
//}

//void task_init(void)
//{
//		  /* 创建任务 */
//	   AppTaskCreate();
//	
//    /* 启动调度，开始执行任务 */
//     vTaskStartScheduler();
//	
//}
//	