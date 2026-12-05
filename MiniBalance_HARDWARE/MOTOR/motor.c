#include "motor.h"
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/








TIM_ICInitTypeDef  TIM5_ICInitStructure;

//定时器5通道1输入捕获配置
//arr：自动重装值(TIM2,TIM5是32位的!!)
//psc：时钟预分频数
void TIM5_CH1_Cap_Init(u32 arr,u16 psc)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM5,ENABLE);  	//TIM5时钟使能    
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); 	//使能PORTA时钟	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2; //GPIOA0
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;	//速度100MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN; //下拉
	GPIO_Init(GPIOA,&GPIO_InitStructure); //初始化PA0

	GPIO_PinAFConfig(GPIOA,GPIO_PinSource0,GPIO_AF_TIM5); //PA0复用位定时器5
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource1,GPIO_AF_TIM5); //PA0复用位定时器5
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource2,GPIO_AF_TIM5); //PA0复用位定时器5
  
	  
	TIM_TimeBaseStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period=arr;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM5,&TIM_TimeBaseStructure);
	

	//初始化TIM5输入捕获参数
	TIM5_ICInitStructure.TIM_Channel = TIM_Channel_1; //CC1S=01 	选择输入端 IC1映射到TI1上
  TIM5_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;	//上升沿捕获
  TIM5_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
  TIM5_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
  TIM5_ICInitStructure.TIM_ICFilter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
  TIM_ICInit(TIM5, &TIM5_ICInitStructure);		
	TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC1,ENABLE);//允许更新中断 ,允许CC1IE捕获中断	

  TIM5_ICInitStructure.TIM_Channel = TIM_Channel_2; //CC1S=01 	选择输入端 IC1映射到TI1上
  TIM5_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;	//上升沿捕获
  TIM5_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
  TIM5_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
  TIM5_ICInitStructure.TIM_ICFilter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
  TIM_ICInit(TIM5, &TIM5_ICInitStructure);
	TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC2,ENABLE);//允许更新中断 ,允许CC1IE捕获中断	
	
	TIM5_ICInitStructure.TIM_Channel = TIM_Channel_3; //CC1S=01 	选择输入端 IC1映射到TI1上
  TIM5_ICInitStructure.TIM_ICPolarity = TIM_ICPolarity_Rising;	//上升沿捕获
  TIM5_ICInitStructure.TIM_ICSelection = TIM_ICSelection_DirectTI; //映射到TI1上
  TIM5_ICInitStructure.TIM_ICPrescaler = TIM_ICPSC_DIV1;	 //配置输入分频,不分频 
  TIM5_ICInitStructure.TIM_ICFilter = 0x00;//IC1F=0000 配置输入滤波器 不滤波
  TIM_ICInit(TIM5, &TIM5_ICInitStructure);
	TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC3,ENABLE);//允许更新中断 ,允许CC1IE捕获中断
	
  TIM_Cmd(TIM5,ENABLE ); 	//使能定时器5

 
  NVIC_InitStructure.NVIC_IRQChannel = TIM5_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=3;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =3;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、
	
	
}
//捕获状态
//[7]:0,没有成功的捕获;1,成功捕获到一次.
//[6]:0,还没捕获到低电平;1,已经捕获到低电平了.
//[5:0]:捕获低电平后溢出的次数(对于32位定时器来说,1us计数器加1,溢出时间:4294秒)
u8  TIM5CH1_CAPTURE_STA=0;	//输入捕获状态		    				
u32	TIM5CH1_CAPTURE_VAL;	//输入捕获值(TIM2/TIM5是32位)
u8  TIM5CH2_CAPTURE_STA=0;	//输入捕获状态		    				
u32	TIM5CH2_CAPTURE_VAL;	//输入捕获值(TIM2/TIM5是32位)
u8  TIM5CH3_CAPTURE_STA=0;	//输入捕获状态		    				
u32	TIM5CH3_CAPTURE_VAL;	//输入捕获值(TIM2/TIM5是32位)
u32	TIM5CH1_UP,TIM5CH1_DOWN;
u32	TIM5CH2_UP,TIM5CH2_DOWN;
u32	TIM5CH3_UP,TIM5CH3_DOWN;
extern long angx,angy,angz;

//定时器5中断服务程序	 
void TIM5_IRQHandler(void)
{ 		    

 	if((TIM5CH1_CAPTURE_STA&0X80)==0)//还未成功捕获	
	{
		if(TIM_GetITStatus(TIM5, TIM_IT_CC1) != RESET)//捕获1发生捕获事件
		{	
			if(TIM5CH1_CAPTURE_STA&0X40)		//捕获到一个下降沿 		
			{	  			
				TIM5CH1_CAPTURE_STA|=0X80;		//标记成功捕获到一次高电平脉宽
				TIM5CH1_DOWN = TIM_GetCapture1(TIM5);//获取当前的捕获值.
				if(TIM5CH1_DOWN >= TIM5CH1_UP)
				{TIM5CH1_CAPTURE_VAL = TIM5CH1_DOWN - TIM5CH1_UP;}
				else
				{TIM5CH1_CAPTURE_VAL = 0XFFFFFFFF + TIM5CH1_DOWN - TIM5CH1_UP;}
	 			TIM_OC1PolarityConfig(TIM5,TIM_ICPolarity_Rising); //CC1P=0 设置为上升沿捕获
			}else  								//还未开始,第一次捕获上升沿
			{
				TIM5CH1_CAPTURE_STA=0;			//清空
				TIM5CH1_CAPTURE_VAL=0;
				TIM5CH1_UP = TIM_GetCapture1(TIM5);
				TIM5CH1_CAPTURE_STA|=0X40;		//标记捕获到了上升沿
	 			TIM_OC1PolarityConfig(TIM5,TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
			}	
	    TIM_ClearFlag(TIM5, TIM_FLAG_CC1);
		}			     	    					   
 	}//----------------------------------------1
	
	if((TIM5CH2_CAPTURE_STA&0X80)==0)//还未成功捕获	
	{
		if(TIM_GetITStatus(TIM5, TIM_IT_CC2) != RESET)//捕获1发生捕获事件
		{	
			if(TIM5CH2_CAPTURE_STA&0X40)		//捕获到一个下降沿 		
			{	  			
				TIM5CH2_CAPTURE_STA|=0X80;		//标记成功捕获到一次高电平脉宽
				TIM5CH2_DOWN = TIM_GetCapture2(TIM5);//获取当前的捕获值.
				if(TIM5CH2_DOWN >= TIM5CH2_UP)
				{TIM5CH2_CAPTURE_VAL = TIM5CH2_DOWN - TIM5CH2_UP;}
				else
				{TIM5CH2_CAPTURE_VAL = 0XFFFFFFFF + TIM5CH2_DOWN - TIM5CH2_UP;}
	 			TIM_OC2PolarityConfig(TIM5,TIM_ICPolarity_Rising); //CC1P=0 设置为上升沿捕获
			}else  								//还未开始,第一次捕获上升沿
			{
				TIM5CH2_CAPTURE_STA=0;			//清空
				TIM5CH2_CAPTURE_VAL=0;
				TIM5CH2_UP = TIM_GetCapture2(TIM5);
				TIM5CH2_CAPTURE_STA|=0X40;		//标记捕获到了上升沿
	 			TIM_OC2PolarityConfig(TIM5,TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
			}	
	    TIM_ClearFlag(TIM5, TIM_FLAG_CC2);
		}			     	    					   
 	}//----------------------------------------2

	if((TIM5CH3_CAPTURE_STA&0X80)==0)//还未成功捕获	
	{
		if(TIM_GetITStatus(TIM5, TIM_IT_CC3) != RESET)//捕获1发生捕获事件
		{	
			if(TIM5CH3_CAPTURE_STA&0X40)		//捕获到一个下降沿 		
			{	  			
				TIM5CH3_CAPTURE_STA|=0X80;		//标记成功捕获到一次高电平脉宽
				TIM5CH3_DOWN = TIM_GetCapture3(TIM5);//获取当前的捕获值.
				if(TIM5CH3_DOWN >= TIM5CH3_UP)
				{TIM5CH3_CAPTURE_VAL = TIM5CH3_DOWN - TIM5CH3_UP;}
				else
				{TIM5CH3_CAPTURE_VAL = 0XFFFFFFFF + TIM5CH3_DOWN - TIM5CH3_UP;}
	 			TIM_OC3PolarityConfig(TIM5,TIM_ICPolarity_Rising); //CC1P=0 设置为上升沿捕获
			}else  								//还未开始,第一次捕获上升沿
			{
				TIM5CH3_CAPTURE_STA=0;			//清空
				TIM5CH3_CAPTURE_VAL=0;
				TIM5CH3_UP = TIM_GetCapture3(TIM5);
				TIM5CH3_CAPTURE_STA|=0X40;		//标记捕获到了上升沿
	 			TIM_OC3PolarityConfig(TIM5,TIM_ICPolarity_Falling);		//CC1P=1 设置为下降沿捕获
			}	
	    TIM_ClearFlag(TIM5, TIM_FLAG_CC3);
		}			     	    					   
 	}//----------------------------------------3
	
	
	if(TIM5CH1_CAPTURE_STA&0X80)
	{
		if(TIM5CH1_CAPTURE_VAL>2600)
		{TIM5CH1_CAPTURE_STA = 0;}
		else
		{
			angz = TIM5CH1_CAPTURE_VAL;
			TIM5CH1_CAPTURE_STA = 0;
		}
	}
	
	if(TIM5CH2_CAPTURE_STA&0X80)
	{
		if(TIM5CH2_CAPTURE_VAL>2600)
		{TIM5CH2_CAPTURE_STA = 0;}
		else
		{
			angy = TIM5CH2_CAPTURE_VAL;
			TIM5CH2_CAPTURE_STA = 0;
		}
	}
	
	if(TIM5CH3_CAPTURE_STA&0X80)
	{
		if(TIM5CH3_CAPTURE_VAL>4000)
		{TIM5CH3_CAPTURE_STA = 0;}
		else
		{
			angx = TIM5CH3_CAPTURE_VAL;
			TIM5CH3_CAPTURE_STA = 0;
		}
	}
}
//----------------------------------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------------------------------
void Torq_Control(int16_t torqVaule, u8 motoID)
{
	u8 canbuf8[8];
	u8 canbuf2[2];
	u8 ieee4[4];
	float torzhi;
	if(motoID==1)
	{
		canbuf2[0] = torqVaule;
		canbuf2[1] = torqVaule>>8;
		CAN1_Send_Msg(canbuf2,2,0x531);
	}
	else if(motoID==2)
	{
		canbuf8[0] = 0x91;
		CAN1_Send_Msg(canbuf8,8,0x001);
		torzhi=torqVaule/100;
		FloatToByte(torzhi, ieee4);
		canbuf8[0] = 0x95;
		canbuf8[1] = ieee4[0];
		canbuf8[2] = ieee4[1];
		canbuf8[3] = ieee4[2];
		canbuf8[4] = ieee4[3];
		canbuf8[5] = 0x32;
		canbuf8[6] = 0x00;
		canbuf8[7] = 0x00;
		CAN1_Send_Msg(canbuf8,8,0x001);
		
	}
	else if(motoID==3)
	{
		canbuf2[0] = torqVaule;
		canbuf2[1] = torqVaule>>8;
		CAN1_Send_Msg(canbuf2,2,0x532);
	}
}

void Speed_Control(int16_t speedVaule, u8 motoID)
{
	u8 canbuf2[2];
	canbuf2[0] = speedVaule;
	canbuf2[1] = speedVaule>>8;
		if(motoID==1)
	{
		CAN1_Send_Msg(canbuf2,2,0x541);
	}
	else if(motoID==3)
	{
		CAN1_Send_Msg(canbuf2,2,0x542);
	}
}
void Speed_Control2(float speedVaule)
{
	u8 canbuf8[8];
	u8 ieee4[4];

	FloatToByte(speedVaule, ieee4);
	canbuf8[0] = 0x94;
	canbuf8[1] = ieee4[0];
	canbuf8[2] = ieee4[1];
	canbuf8[3] = ieee4[2];
	canbuf8[4] = ieee4[3];
	canbuf8[5] = 0x32;
	canbuf8[6] = 0x00;
	canbuf8[7] = 0x00;
	CAN1_Send_Msg(canbuf8,8,0x001);
	
}
void Angle_Control(int16_t angleVaule, u8 motoID)
{
	u8 canbuf8[8];
	u8 canbuf2[2];
	u8 ieee4[4];
	float anglezhi;
	
	if(motoID==1)
	{
		
	}
	else if(motoID==2)
	{
		canbuf8[0] = 0x91;
		CAN1_Send_Msg(canbuf8,8,0x001);
		anglezhi = angleVaule/100;
		FloatToByte(anglezhi, ieee4);
		canbuf8[0] = 0x95;
		canbuf8[1] = ieee4[0];
		canbuf8[2] = ieee4[1];
		canbuf8[3] = ieee4[2];
		canbuf8[4] = ieee4[3];
		canbuf8[5] = 0x32;
		canbuf8[6] = 0x04;
		canbuf8[7] = 0x00;
		CAN1_Send_Msg(canbuf8,8,0x001);
	}
	else if(motoID==3)
	{
		
	}
}
void Angle_Control2(float angleVaule)
{
	u8 canbuf8[8];
	u8 ieee4[4];

	FloatToByte(angleVaule, ieee4);
	canbuf8[0] = 0x95;
	canbuf8[1] = ieee4[0];
	canbuf8[2] = ieee4[1];
	canbuf8[3] = ieee4[2];
	canbuf8[4] = ieee4[3];
	canbuf8[5] = 0x32;
	canbuf8[6] = 0x00;
	canbuf8[7] = 0x00;
	CAN1_Send_Msg(canbuf8,8,0x001);

}


//----------------------------------------------------------------------------------------------------------------
u8 u3f=1;
//-----------------------------------------------------主程序中断-----------------------------------------------------------
void TIM3_Init(u32 arr,u32 psc)
{		 					 
	//此部分需手动修改IO口设置
	

	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);  	//TIM14时钟使能    
	  
	TIM_TimeBaseStructure.TIM_Prescaler=psc;  //定时器分频
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up; //向上计数模式
	TIM_TimeBaseStructure.TIM_Period=arr;   //自动重装载值
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1; 
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseStructure);//初始化定时器3
	
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE); //允许定时器3更新中断
	TIM_Cmd(TIM3,ENABLE); //使能定时器3
	
	NVIC_InitStructure.NVIC_IRQChannel=TIM3_IRQn;         //定时器3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0x01; //抢占优先级1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority=0x01; //子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd=ENABLE;
	NVIC_Init(&NVIC_InitStructure);
 
										  
}  

extern u8 torqf;
long angzhiZ=975;
long angzhiY=600;
long angzhiX=3150;
float angey;
int16_t angex,angez;
//定时器3中断服务函数
void TIM3_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM3,TIM_IT_Update)==SET) //溢出中断
	{
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC1,DISABLE);
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC2,DISABLE);
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC3,DISABLE);
		
		if(u3f==1)
		{
			torqf=1;
			senddt();
			u3f=2;
			if(angzhiZ<550){angzhiZ=550;}
			if(angzhiZ>1500){angzhiZ=1500;}
			angez = 2*(angz-angzhiZ);
			Speed_Control(angez,1);

		}
		else if(u3f==2)
		{
			torqf=2;
			senddt();
			u3f=3;
			
			if(angzhiY<300){angzhiY=300;}
			if(angzhiY>1550){angzhiY=1550;}
			angey = (angy-angzhiY)*0.01;
			Speed_Control2(angey);
		}
		else if(u3f==3)
		{
			torqf=3;
			senddt();
			u3f=1;
			if(angzhiX<2600){angzhiX=2600;}
			if(angzhiX>3800){angzhiX=3800;}
			angex = 2*(angx-angzhiX);
			Speed_Control(angex,3);
			
		}
		
		
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC1,ENABLE);
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC2,ENABLE);
		TIM_ITConfig(TIM5,TIM_IT_Update|TIM_IT_CC3,ENABLE);

	}
	TIM_ClearITPendingBit(TIM3,TIM_IT_Update);  //清除中断标志位
}
