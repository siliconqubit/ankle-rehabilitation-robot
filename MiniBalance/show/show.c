#include "show.h"
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/
unsigned char i;          //计数变量
unsigned char Send_Count; //串口需要发送的数据个数
float Vol;
/**************************************************************************
函数功能：OLED显示
入口参数：无
返回  值：无
**************************************************************************/
void oled_show(void)
{
	                      OLED_ShowString(00,0,"Volta");
		                      OLED_ShowString(58,0,".");
		                      OLED_ShowString(80,0,"V");
		                      OLED_ShowNumber(45,0,Voltage/100,2,12);
		                      OLED_ShowNumber(68,0,Voltage%100,2,12);
		 if(Voltage%100<10) 	OLED_ShowNumber(62,0,0,2,12);
			OLED_ShowString(00,10,"V");
	
	    if(Flag_Stop==0)    OLED_ShowString(100,0,"O-N");
	    else                OLED_ShowString(100,0,"OFF"); 
		 OLED_ShowString(0,10,"BA"); 	
  	if( Pitch<0)				  OLED_ShowString(15,10,"-"),
		                      OLED_ShowNumber(20,10,-Pitch,3,12);
		else                 	OLED_ShowString(15,10,"+"),
		                      OLED_ShowNumber(20,10, Pitch,3,12); 
		
		 OLED_ShowString(40,10,"UD"); 	
  	if( Roll<0)				 	  OLED_ShowString(55,10,"-"),
		                      OLED_ShowNumber(60,10,-Roll,3,12);
		else                 	OLED_ShowString(55,10,"+"),
		                    	OLED_ShowNumber(60,10, Roll,3,12); 
		
		 OLED_ShowString(85,10,"Z"); 	
  	if( gyro[2]<0)			  OLED_ShowString(95,10,"-"),
		                      OLED_ShowNumber(100,10,-gyro[2],4,12);
		else                 	OLED_ShowString(95,10,"+"),
		                      OLED_ShowNumber(100,10, gyro[2],4,12); 	
	
	//=============第3行显示电机A的状态=======================//	
		  if( Target_A<0)		  OLED_ShowString(00,20,"-"),
		                      OLED_ShowNumber(15,20,-Target_A,6,12);
		else                 	OLED_ShowString(0,20,"+"),
		                      OLED_ShowNumber(15,20, Target_A,6,12); 
		
		if( Position_A<0)		  OLED_ShowString(70,20,"-"),
		                      OLED_ShowNumber(90,20,-Position_A,6,12);
		else                 	OLED_ShowString(70,20,"+"),
		                      OLED_ShowNumber(90,20, Position_A,6,12);
 			//=============第4行显示电机B的状态=======================//	
		  if( Target_B<0)		OLED_ShowString(00,30,"-"),
		                      OLED_ShowNumber(15,30,-Target_B,6,12);
		else                 	OLED_ShowString(0,30,"+"),
		                      OLED_ShowNumber(15,30, Target_B,6,12); 
		
		if( Position_B<0)		OLED_ShowString(70,30,"-"),
		                      OLED_ShowNumber(90,30,-Position_B,6,12);
		else                 	OLED_ShowString(70,30,"+"),
		                      OLED_ShowNumber(90,30, Position_B,6,12);	
			//=============第5行显示电机C的状态=======================//	
		  if( Target_C<0)		OLED_ShowString(00,40,"-"),
		                      OLED_ShowNumber(15,40,-Target_C,6,12);
		else                 	OLED_ShowString(0,40,"+"),
		                      OLED_ShowNumber(15,40, Target_C,6,12); 
		
		if( Position_C<0)			OLED_ShowString(70,40,"-"),
		                      OLED_ShowNumber(90,40,-Position_C,6,12);
		else                 	OLED_ShowString(70,40,"+"),
		                      OLED_ShowNumber(90,40, Position_C,6,12);
		
		OLED_ShowString(00,50,"X");	OLED_ShowNumber(7,50, Target_X,4,12);	
		OLED_ShowString(37,50,"Y");	OLED_ShowNumber(44,50, Target_Y,4,12);
		OLED_ShowString(74,50,"Z");	OLED_ShowNumber(84,50, Target_Z,4,12);
         if(Menu==1)	OLED_ShowString(114,50,"A");
		else if(Menu==2)	OLED_ShowString(114,50,"B");
		else if(Menu==3)	OLED_ShowString(114,50,"C");
		else if(Menu==4)	OLED_ShowString(114,50,"D");
		OLED_ShowNumber(120,50, Manipulator_Flag,1,12);
//		//=============刷新=======================//
		OLED_Refresh_Gram();	
	}
