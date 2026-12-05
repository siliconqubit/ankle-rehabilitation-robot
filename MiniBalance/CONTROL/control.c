#include "control.h"	
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/
int Balance_Pwm,Velocity_Pwm,Turn_Pwm;
u8 Flag_Target,Step=0;
u32 Flash_R_Count;
int Voltage_Temp,Voltage_Count,Voltage_All;
float Last_Position_A,Last_Position_B,Last_Position_C;
/***************************************************
**************************************************************************/
#define a            (0.14f)                   
#define b            (0.16f) 
#define h            (0.097f) 
#define L            (0.06f) 
/**************************************************************************
函数功能：运动数学模型
入口参数：X Y Z 三轴速度或者位置
返回  值：无
**************************************************************************/
void Kinematic_Analysis(int Px,int Py,int Pz)
{ 
	      float target_x,target_y,target_z;
	      float c,d,e;
	      target_x=(float)Px/1000;
				target_y=(float)Py/1000;
				target_z=(float)Pz/180*PI;
	      c=target_x-L;
				d=target_y-h;
	      e=sqrt(pow(d,2)+pow(c,2));  
		    Target_A   =acos((a*a+e*e-b*b)/2/a/e)+atan(d/c);
        Target_B   =Target_A-PI+acos((a*a+b*b-e*e)/2/a/b);
				Target_C   =-target_z;

				Target_A*=-RATIO;
				Target_B*=-RATIO;
				Target_C*=-RATIO;
}

/**************************************************************************
函数功能：所有的控制代码都在这里面
         5ms定时中断由MPU6050的INT引脚触发
         严格保证采样和数据处理的时间同步				 
**************************************************************************/
int EXTI15_10_IRQHandler(void) 
{    
	 if(INT==0)		
	{   
		   EXTI->PR=1<<15;                                                      //清除中断标志位   
		   Flag_Target=!Flag_Target;
			 	Key();                                        //===扫描按键状态 单击双击可以改变小车运行状态
				Position_A=-Read_Encoder(3);            	 		//===读取编码器的值
				Position_B=Read_Encoder(2);           		 		//===读取编码器的值
				Position_C=Read_Encoder(4);            	 	  	//===读取编码器的值
				Encoder_A=Position_A-Last_Position_A;         //===一介差分得到速度值
				Encoder_B=Position_B-Last_Position_B;         //===一介差分得到速度值
				Encoder_C=Position_C-Last_Position_C;         //===一介差分得到速度值
			 	if(Usart_Flag==0&&Usart_ON_Flag==1)  memcpy(rxbuf,Urxbuf,8*sizeof(u8));	//如果解锁了串口控制标志位，进入串口控制模式
				Get_Angle(Way_Angle);                                                   //===更新姿态	
				if(CAN_ON_Flag==1||Usart_ON_Flag==1) CAN_N_Usart_Control();          //接到串口或者CAN遥控解锁指令之后，使能CAN和串口控制输入
				                  if(Xianfu_XYZ())          //不超过运动范围且不在拖动示教模式下，执行运动学分析
				Kinematic_Analysis(Target_X,Target_Y,Target_Z); //根据给定坐标，解算出每个电机的位置
      
				Motor_A=Position_PID_A(Position_A,Target_A)>>5;//A电机位置控制
				Motor_B=Position_PID_B(Position_B,Target_B)>>5;//B电机位置控制
				Motor_C=-Position_PID_C(Position_C,Target_C)>>5;//C电机位置
        Count_Velocity();//速度同步设置
				if((Position_A-Position_B>-3120)&&myabs(Encoder_A)>myabs(Encoder_B))Motor_A=Motor_B;  //防止出现干扰
        
        Xianfu_Velocity(2*Max_Velocity,2*Max_Velocity,2*Max_Velocity); //速度限幅
				if(Turn_Off()==0)  	   //不存在异常
				Set_Pwm(Motor_A,Motor_B,Motor_C); //控制电机	
        Manipulator();//机械臂控制		
				Last_Position_A=Position_A;       //保存历史数据
				Last_Position_B=Position_B;				//保存历史数据
				Last_Position_C=Position_C;       //保存历史数据	
				Voltage_Temp=Get_battery_volt();		                                //=====读取电池电压		
				Voltage_Count++;                                                    //=====平均值计数器
				Voltage_All+=Voltage_Temp;                                          //=====多次采样累积
				if(Voltage_Count==100) Voltage=Voltage_All/100,Voltage_All=0,Voltage_Count=0;//=====求平均值		
        Led_Flash(100);                                                     //===LED闪烁;常规模式 1s改变一次指示灯的状态	
	}       	
	 return 0;	  
} 
/**************************************************************************
函数功能：赋值给PWM寄存器
入口参数：左轮PWM、右轮PWM
返回  值：无
**************************************************************************/
void Set_Pwm(int motor_a,int motor_b,int motor_c)
{
    int Final_Motor_A,Final_Motor_B,Final_Motor_C;
		if(motor_a<0)			    INA=1;   //电机A方向控制
		else 	             	  INA=0;
		if(motor_b<0)			    INB=0;   //电机B方向控制
		else 	             	  INB=1;
		if(motor_c<0)			    INC=1;   //电机C方向控制
		else 	                INC=0;
		Final_Motor_A=Linear_Conversion(motor_a);  //线性化
		Final_Motor_B=Linear_Conversion(motor_b);
		Final_Motor_C=Linear_Conversion(motor_c);

		Set_PWM_End(Final_Motor_A,Final_Motor_B,Final_Motor_C);  
}
/**************************************************************************
函数功能：对控制输出的PWM线性化,便于给系统寄存器赋值
入口参数：PWM
返回  值：线性化后的PWM
**************************************************************************/
u16  Linear_Conversion(int motor)
{ 
	 u32 temp;
   u16 Linear_Moto;
   temp=1000000/myabs(motor);   //1000000是经验值
	 if(temp>65535) Linear_Moto=65535;
	 else Linear_Moto=(u16)temp;
	 return Linear_Moto;
}	
/**************************************************************************
函数功能：位置PID控制过程中速度的设置
入口参数：幅值
返回  值：无
**************************************************************************/
void Xianfu_Velocity(float amplitude_A,float amplitude_B,float amplitude_C)
{	
    if(Motor_A<-amplitude_A) Motor_A=-amplitude_A;	//位置控制模式中，A电机的运行速度
		if(Motor_A>amplitude_A)  Motor_A=amplitude_A;	  //位置控制模式中，A电机的运行速度
	  if(Motor_B<-amplitude_B) Motor_B=-amplitude_B;	//位置控制模式中，B电机的运行速度
		if(Motor_B>amplitude_B)  Motor_B=amplitude_B;		//位置控制模式中，B电机的运行速度
	  if(Motor_C<-amplitude_C) Motor_C=-amplitude_C;	//位置控制模式中，C电机的运行速度
		if(Motor_C>amplitude_C)  Motor_C=amplitude_C;		//位置控制模式中，C电机的运行速度
}

/**************************************************************************
函数功能：限制输入范围
入口参数：无
返回  值：无
**************************************************************************/
u8 Xianfu_XYZ(void)
{	
	u8 temp;
	float S1,S2,B1,B2,B3;
	float Temp_Target_X,Temp_Target_Y;
	Temp_Target_X=(float)Target_X/1000-L;
	Temp_Target_Y=(float)Target_Y/1000-h;	
	if(Target_Y/1000<-0.11952f)
	{
			S1=Temp_Target_X*Temp_Target_X+(Temp_Target_Y+0.16f)*(Temp_Target_Y+0.16f);
		  S2=Temp_Target_Y*Temp_Target_Y+(-Temp_Target_X-0.14f)*(-Temp_Target_X-0.14f);
	    if(S1>0.0196f&&S2<0.0256f )		 temp=1; 
			else			temp=0; 
	}
	else
	{
	  B1=Temp_Target_X*Temp_Target_X+(Temp_Target_Y-0.14f)*(Temp_Target_Y-0.14f);
		B2=Temp_Target_X*Temp_Target_X+Temp_Target_Y*Temp_Target_Y;
	  B3=Temp_Target_X*Temp_Target_X+(Temp_Target_Y+0.16f)*(Temp_Target_Y+0.16f);
		if(B1>=0.0256f&&B2>=0.00391876f&&B3>=0.0196f&&B2<=0.07498287f)		 temp=1; 
		else			temp=0; 
	}
	return temp;
}

/**************************************************************************
函数功能：按键修改运行状态 
入口参数：无
返回  值：无
**************************************************************************/
void Key(void)
{	
		u8 temp;
	 static u8 count;
	float Step=10,Threshold_Angle=10,Threshold_Gyro=600;
	temp=click(); //其他按键检查
	     if(temp==1)		Flag_Stop=!Flag_Stop;//单击控制小车的启停///S按键 
  else if(temp==5)	///Menu 
		{
			if(Menu++==4) Menu=1;
		}		
	else	if(temp==2)	//++
		{
						if(Menu==1)  Target_X+=Step;
			else	if(Menu==2)  Target_Y+=Step;
			else  if(Menu==3)  Target_Z+=Step;
			else  if(Menu==4)  Manipulator_Flag++;
			      if(Manipulator_Flag>3)Manipulator_Flag=1;
		}		
  else if(temp==4)	//--
		{
						if(Menu==1)  Target_X-=Step;
			else	if(Menu==2)  Target_Y-=Step;
			else  if(Menu==3)  Target_Z-=Step;
			else  if(Menu==4)  Manipulator_Flag--;
			if(Manipulator_Flag<1)Manipulator_Flag=3;
		}
   if(++count==10)	
	 {		 
			 if(KEY_X==0)	//姿态感应控制
			 {
				if(Pitch>Threshold_Angle)Target_X+=Step/5;
				if(Pitch<-Threshold_Angle)Target_X-=Step/5;	
				 
				if(Roll>Threshold_Angle)Target_Y+=Step/5;
				if(Roll<-Threshold_Angle)Target_Y-=Step/5;	
				 
				if(gyro[2]>Threshold_Gyro&&myabs(Pitch)<Threshold_Angle&&myabs(Roll)<Threshold_Angle)Target_Z+=Step/2;
				if(gyro[2]<-Threshold_Gyro&&myabs(Pitch)<Threshold_Angle&&myabs(Roll)<Threshold_Angle)Target_Z-=Step/2;	
				 
			 }
		count=0; //计数器清零
	 }
		if(Target_Y<16)Target_Y=16;   //运动范围控制
		if(Target_X<-340)Target_X=-340;
		if(Target_Z>0)Target_Z=0;
}

/**************************************************************************
函数功能：异常关闭电机
入口参数：倾角和电压
返回  值：1：异常  0：正常
**************************************************************************/
u8 Turn_Off(void)
{
	    u8 temp;
			if(1==Flag_Stop)					 //===Flag_Stop置1关闭电机
			{	                                                
      temp=1;      
			Motor_A=0;
			Motor_B=0;
			Motor_C=0;
      ST=0;			  //电机失能	
      }
			else
      temp=0,
			ST=1;
      return temp;			
}
	
/**************************************************************************
函数功能：获取角度 三种算法经过我们的调校，都非常理想 
入口参数：获取角度的算法 1：DMP  2：卡尔曼 3：互补滤波
返回  值：无
**************************************************************************/
void Get_Angle(u8 way)
{ 
	    if(way==1)                           //===DMP的读取在数据采集中断读取，严格遵循时序要求
			Read_DMP();                      //===读取加速度、角速度、倾角	
}
/**************************************************************************
函数功能：绝对值函数
入口参数：int
返回  值：unsigned int
**************************************************************************/
int myabs(int input_temp)
{ 		   
	  int temp;
		if(input_temp<0)  temp=-input_temp;  
	  else temp=input_temp;
	  return temp;
}
/**************************************************************************
函数功能：位置式PID控制器
入口参数：编码器测量位置信息，目标位置
返回  值：电机PWM
根据位置式离散PID公式 
pwm=Kp*e(k)+Ki*∑e(k)+Kd[e（k）-e(k-1)]
e(k)代表本次偏差 
e(k-1)代表上一次的偏差  
∑e(k)代表e(k)以及之前的偏差的累积和;其中k为1,2,,k;
pwm代表输出
**************************************************************************/
int Position_PID_A (int Encoder,int Target)
{ 	
	 static float Bias,Pwm,Integral_bias,Last_Bias;
	 Bias=Encoder-Target;                                  //计算偏差
	 Integral_bias+=Bias;	                                 //求出偏差的积分
	 Pwm=Position_KP*Bias+Position_KI*Integral_bias+Position_KD*(Bias-Last_Bias);       //位置式PID控制器
	 Last_Bias=Bias;                                       //保存上一次偏差 
	 return Pwm;                                           //增量输出
}
int Position_PID_B (int Encoder,int Target)
{ 	
	 static float Bias,Pwm,Integral_bias,Last_Bias;
	 Bias=Encoder-Target;                                  //计算偏差
	 Integral_bias+=Bias;	                                 //求出偏差的积分
	 Pwm=Position_KP*Bias+Position_KI*Integral_bias+Position_KD*(Bias-Last_Bias);       //位置式PID控制器
	 Last_Bias=Bias;                                       //保存上一次偏差 
	 return Pwm;                                           //增量输出
}
int Position_PID_C (int Encoder,int Target)
{ 	
	 static float Bias,Pwm,Integral_bias,Last_Bias;
	 Bias=Encoder-Target;                                  //计算偏差
	 Integral_bias+=Bias;	                                 //求出偏差的积分
	 Pwm=Position_KP*Bias+Position_KI*Integral_bias+Position_KD*(Bias-Last_Bias);       //位置式PID控制器
	 Last_Bias=Bias;                                       //保存上一次偏差 
	 return Pwm;                                           //增量输出
}
/***************************************************uos***********************
函数功能：每个电机位置控制过程速度计算
入口参数：无
返回  值：无
**************************************************************************/
void Count_Velocity(void)
{
  static double Last_Target_A=0,Last_Target_B=0,Divider=1;
	double Bias_A,Bias_B;
	Bias_A=(Target_A-Last_Target_A);  //求X轴位移量
	Bias_B=(Target_B-Last_Target_B);	//求Y轴位移量
//	Bias_C=(Target_C-Last_Target_C);	//求Z轴位移量

	if(Bias_A!=0||Bias_B!=0)
	{
		Divider=sqrt(Bias_A*Bias_A+Bias_B*Bias_B);
		Rate_A=myabs(Bias_A);
		Rate_B=myabs(Bias_B);
		//Rate_C=myabs(Bias_C);
	}
	Xianfu_Velocity(Rate_A*RC_Velocity/Divider,Rate_B*RC_Velocity/Divider,RC_Velocity); 
	Last_Target_A=Target_A;   //保存X轴上一次的位置信息，便于调用
	Last_Target_B=Target_B;   //保存Y轴上一次的位置信息，便于调用
	//Last_Target_C=Target_C;   //保存Z轴上一次的位置信息，便于调用
}

/**************************************************************************
函数功能：接收CAN或者串口控制指令进行处理
入口参数：无
返回  值：无
**************************************************************************/
void CAN_N_Usart_Control(void)
{
	 Target_X=rxbuf[0]*256+rxbuf[1];
	 Target_Y=rxbuf[2]*256+rxbuf[3];	
	 Target_Z=-(rxbuf[4]*256+rxbuf[5]);	
	 RC_Velocity=(rxbuf[6]&0x0f)*256+rxbuf[7];	
	Manipulator_Flag=rxbuf[6]>>4;
	
}
/**************************************************************************
函数功能：接收CAN或者串口控制指令进行处理
入口参数：无
返回  值：无
**************************************************************************/
void Manipulator(void)
{
	 if(1==Manipulator_Flag)
	 {
		 AIN1=0;  //A电磁阀 关闭
		 AIN2=0;
		 BIN1=0;  //B吸气泵关闭
		 BIN2=0;
		 CIN1=0;   //C充气泵 关闭
		 CIN2=0; 
	 }
	 if(2==Manipulator_Flag)  //充气
	 {
		 AIN1=1;  //A电磁阀 打开
		 AIN2=0;
		 BIN1=0;  //B吸气泵 关闭
		 BIN2=0;
		 CIN1=1;   //C充气泵 打开
		 CIN2=0;
	 }	
	 if(3==Manipulator_Flag) //吸气
	 {
		 AIN1=0;  //A电磁阀 关闭
		 AIN2=0;
		 BIN1=1;  //B吸气泵 打开
		 BIN2=0;
		 CIN1=0;   //C充气泵 关闭
		 CIN2=0; 
	 }	  
}