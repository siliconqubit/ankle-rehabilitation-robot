#include "usartx.h"
//  /**************************************************************************
//作者：平衡小车之家
//我的淘宝小店：http://shop114407458.taobao.com/
//**************************************************************************/
//int uart5_on_flag;
//u8 temp5_zhi[15];
//extern u16 sliderlen[3];
//extern int anglex,angley;
//extern u16 RoboHight;

///**************************实现函数**********************************************
//*功    能:		usart4发送一个字节
//*********************************************************************************/
//void usart3_send(u8 data)
//{
//	USART3->DR = data;
//	while((USART3->SR&0x40)==0);	
//}
///**************************************************************************
//函数功能：串口3初始化
//入口参数： bound:波特率
//返回  值：无
//**************************************************************************/
//void uart3_init(u32 bound)
//{  	 
//	GPIO_InitTypeDef GPIO_InitStructure;
//	USART_InitTypeDef USART_InitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
//	
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE); //使能GPIOB时钟
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);//使能USART3时钟
// 
//	//串口3对应引脚复用映射
//	GPIO_PinAFConfig(GPIOB,GPIO_PinSource10,GPIO_AF_USART3); //GPIOB10复用为USART3
//	GPIO_PinAFConfig(GPIOB,GPIO_PinSource11,GPIO_AF_USART3); //GPIOB11复用为USART3
//	
//	//端口配置
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; //GPIOB10与GPIOB11
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
//	GPIO_Init(GPIOB,&GPIO_InitStructure); //初始化PC10 C11

//   //USART3初始化设置
//	USART_InitStructure.USART_BaudRate = bound;//波特率设置
//	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
//	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
//	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
//	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
//	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
//  USART_Init(USART3, &USART_InitStructure); //初始化串口
//	
//  USART_Cmd(USART3, ENABLE);  //使能串口
//	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//开启相关中断

//	//Usart NVIC 配置
//  NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;//串口中断通道
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=0;//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;		//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、

//}

///**************************************************************************
//函数功能：串口3接收中断
//入口参数：无
//返回  值：无
//**************************************************************************/
//u8 rut3[8];
//u8 u3ct=0;
////int USART3_IRQHandler(void)
////{	
//	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) //接收到数据
//	{
//		u8 temp;
//		static u8 count,last_data,last_last_data,Usart_ON_Count;

//		temp = USART_ReceiveData(USART3);
//		if(temp==0x01&&u3ct==0)
//		{	
//			u3ct = 1;
//			count = 0;
//      rut3[0]=temp;			
//		}
//		else if(u3ct==1)
//		{	
//			rut3[count+1]=temp;     
//			count++;                
//			if(count==7)u3ct=0;
//		}
//   }
////return 0;	
////}


//uint8_t data_send3[8];
//int dtii=0;
//void senddt(void)
//{
//	data_send3[0] = 0x01;
//	data_send3[1] = 0x03;
//	data_send3[2] = 0x00;
//	data_send3[3] = 0x50;
//	data_send3[4] = 0x00;
//	data_send3[5] = 0x02;
//	data_send3[6] = 0xC4;
//	data_send3[7] = 0x1A;
//	for (int dtii=0;dtii<8;dtii++)
//	{usart3_send(data_send3[dtii]);}
//}






///**************************实现函数**********************************************
//*功    能:		usart5发送一个字节
//*********************************************************************************/
//void uart5_send(u8 data)
//{
//	UART5->DR = data;
//	while((UART5->SR&0x40)==0);	
//}
///**************************************************************************
//函数功能：串口3初始化
//入口参数： bound:波特率
//返回  值：无
//**************************************************************************/
//void uart5_init(u32 bound)
//{  	 
//	GPIO_InitTypeDef GPIO_InitStructure;
//	USART_InitTypeDef USART_InitStructure;
//	NVIC_InitTypeDef NVIC_InitStructure;
//	
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE); //使能GPIOC时钟
//	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD,ENABLE); //使能GPIOC时钟
//	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5,ENABLE);//使能USART3时钟
// 
//	//串口3对应引脚复用映射
//	GPIO_PinAFConfig(GPIOC,GPIO_PinSource12,GPIO_AF_UART5); //GPIOC10复用为USART3
//	GPIO_PinAFConfig(GPIOD,GPIO_PinSource2,GPIO_AF_UART5); //GPIOC11复用为USART3
//	
//	//端口配置
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; //GPIOC12
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
//	GPIO_Init(GPIOC,&GPIO_InitStructure); //初始化PC12
//	
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2; //GPIOC12
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	//速度50MHz
//	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //
//	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
//	GPIO_Init(GPIOD,&GPIO_InitStructure); //初始化PC12

//   //USART3初始化设置
//	USART_InitStructure.USART_BaudRate = bound;//波特率设置
//	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
//	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
//	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
//	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
//	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
//  USART_Init(UART5, &USART_InitStructure); //初始化串口
//	
//  USART_Cmd(UART5, ENABLE);  //使能串口
//	USART_ITConfig(UART5, USART_IT_RXNE, ENABLE);//开启相关中断

//	//Usart NVIC 配置
//  NVIC_InitStructure.NVIC_IRQChannel = UART5_IRQn;//串口中断通道
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority =1;		//子优先级
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
//	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器、

//}

///**************************************************************************
//函数功能：串口5接收中断
//入口参数：无
//返回  值：无
//**************************************************************************/
//u8 xxx;
//int UART5_IRQHandler(void)
//{	
//	u8 res;
//	if(USART_GetITStatus(UART5, USART_IT_RXNE) != RESET) //接收到数据
//	{	    
//		u8 temp;
//		static u8 count;
//		USART_ClearITPendingBit(UART5,USART_IT_RXNE);
//		xxx = USART_ReceiveData(UART5);
//		if(uart5_on_flag == 0)
//		{
//			temp = USART_ReceiveData(UART5);
//			if (temp == 0xff)
//			{
//				temp5_zhi[0] = temp;
//				uart5_on_flag = 1;
//				count++;
//			}
//		}
//		else if (uart5_on_flag == 1)
//		{
//			if(count<15)
//			{temp5_zhi[count]=USART_ReceiveData(UART5);count++;}
//			if(count==15)
//			{count=0;uart5_on_flag=2;}
//		}
//		else if (uart5_on_flag == 2)
//		{
//			if((temp5_zhi[14]==0xee)&(temp5_zhi[13]==0xee))
//			{
//				sliderlen[0] = ((temp5_zhi[1]<<8)|temp5_zhi[2])*10;
//				sliderlen[1] = ((temp5_zhi[3]<<8)|temp5_zhi[4])*10;
//				sliderlen[2] = ((temp5_zhi[5]<<8)|temp5_zhi[6])*10;
//				anglex = (temp5_zhi[7]<<8)|temp5_zhi[8];
//				angley = (temp5_zhi[9]<<8)|temp5_zhi[10];
//				if (anglex>32768){anglex = anglex-65536;}
//				if (angley>32768){angley = angley-65536;}
//				RoboHight = (temp5_zhi[11]<<8)|temp5_zhi[12];
//			}
//			uart5_on_flag = 0;
//			send_sld(TIM3 -> CNT,TIM4 -> CNT,TIM5 -> CNT);
//		}
//		
//   }
//return 0;	
//}


//int dti;
//uint8_t data_send[9];
//void send_sld(u16 a1,u16 b1,u16 c1)
//{
//	data_send[0]=0x0F;
//	data_send[1] = (uint8_t) ((a1 & 0xff00)>>8);
//	data_send[2] = (uint8_t) (a1 & 0x00FF);
//	data_send[3] = (uint8_t) ((b1 & 0xff00)>>8);
//	data_send[4] = (uint8_t) (b1 & 0x00FF);
//	data_send[5] = (uint8_t) ((c1 & 0xff00)>>8);
//	data_send[6] = (uint8_t) (c1 & 0x00FF);
//	data_send[7] = 0xee;
//	data_send[8] = 0xee;
//	for (dti=0;dti<9;dti++)
//	{uart5_send(data_send[dti]);}
//}
