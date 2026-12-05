#include "sys.h"
#include "usart.h"
//////////////////////////////////////////////////////////////////////////////////
//如果使用ucos,则包括下面的头文件即可.
//#if SYSTEM_SUPPORT_OS
//#include "includes.h"                   //ucos 使用     
//#endif
//////////////////////////////////////////////////////////////////////////////////

extern long torq1,torq2,torq3;   //传感器扭矩值
extern u8 torqf;
//////////////////////////////////////////////////////////////////////////////////
//--------------crc 16jiaoyan---------------

u16 crc16(u8 *addr,u8 num)
{
	int i,j,temp;
	u16 crc=0xFFFF;	
	for(i=0;i<num;i++)
	{
		crc=crc^(*addr);
		for(j=0;j<8;j++)
		{
			temp=crc&0x0001;
			crc=crc>>1;
			if(temp)
			{
				crc=crc^0xA001;
			}
		}
		addr++;
	}
	return crc;
}

//////////////////////////////////////////////////////////////////
//加入以下代码,支持printf函数,而不需要选择use MicroLIB
#if 1
#pragma import(__use_no_semihosting)
//标准库需要的支持函数
struct __FILE
{
    int handle;

};

FILE __stdout;
//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
    x = x;
}
//重定义fputc函数
int fputc(int ch, FILE *f)
{
    while ((USART1->SR & 0X40) == 0); //循环发送,直到发送完毕
    USART1->DR = (u8) ch;
    return ch;
}
#endif

void MYUartInit(USART_TypeDef *uar_chx, u32 bound)
{
    USART_InitTypeDef USART_InitStructure;
    //USART2 初始化设置
    USART_InitStructure.USART_BaudRate = bound;//波特率设置
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
    USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
    USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx; //收发模式
    USART_Init(uar_chx, &USART_InitStructure); //初始化串口2

    USART_Cmd(uar_chx, ENABLE);  //使能串口 2
    USART_ClearFlag(uar_chx, USART_FLAG_TC);
    USART_ITConfig(uar_chx, USART_IT_RXNE, ENABLE);//开启接受中断
}

void NVIC_IRQn(int IRQx, int PPriority, int subPriority)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = IRQx;   // UART4接收
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PPriority;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = subPriority;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

//初始化IO 串口1
//bound:波特率
void Uart1Init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); //使能GPIOA时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE); //使能USART1时钟

    //串口1对应引脚复用映射
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1); //GPIOA9复用为USART1
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1); //GPIOA10复用为USART1

    //USART1端口配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; //GPIOA9与GPIOA10
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;   //速度50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure); //初始化PA9，PA10

    MYUartInit(USART1, bound);
    NVIC_IRQn(USART1_IRQn, 3, 3);
}


void USART1_IRQHandler(void)                    //串口1中断服务程序
{
    u8 Res;
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET) //接收中断(接收到的数据必须是0x0d 0x0a结尾)
    {
        Res = USART_ReceiveData(USART1); //(USART1->DR);  //读取接收到的数据

    }
}


void Uart1Print(char *str, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET) {} //等待发送结束
        USART_SendData(USART1, *str++); //发送数据
    }
}

//*****************************************************************************************
//
//  激光器接收串口2,3,4
//
//*****************************************************************************************
void Uart2Init(u32 bound)
{
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); //使能GPIO时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE); //使能USART时钟

    //串口对应引脚复用映射
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_USART2);
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_USART2);

    //端口配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  //速度50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    MYUartInit(USART2, bound);
    NVIC_IRQn(USART2_IRQn, 3, 3);
}

void USART2_IRQHandler(void)
{
    u8 res;
    if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) //接收到数据
    {
        res = USART_ReceiveData(USART2); //;读取接收到的数据USART2->DR
    }
}

void Uart2Print(char *str, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET) {} //等待发送结束
        USART_SendData(USART2, *str++); //发送数据
    }
}

void Uart3Init(u32 bound)
{
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE); //使能GPIOB时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);  //使能USART3时钟

    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_10; //GPIOB11和GPIOB10初始化
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;   //速度50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
    GPIO_Init(GPIOB, &GPIO_InitStructure); //初始化GPIOB11，和GPIOB10

    MYUartInit(USART3, bound);
    NVIC_IRQn(USART3_IRQn, 1, 2);
}

//串口中断服务程序
u8 rut3[9];
u8 u3ct=0;
u16 jiya;
long nuju;


void USART3_IRQHandler(void)                    //串口2中断服务程序
{
   if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET) //接收到数据
	{
		u8 temp;
		static u8 count,last_data,last_last_data,Usart_ON_Count;
		u16 jytest;

		temp = USART_ReceiveData(USART3);
		if(temp==0x01&&u3ct==0)
		{	
			u3ct = 1;
			count = 0;
      rut3[0]=temp;			
		}
		else if(u3ct==1)
		{	
			rut3[count+1]=temp;     
			count++;                
			if(count==8)
			{
				u3ct=0;
				jiya = crc16(rut3,7);
				if(jiya == ((rut3[8]<<8)+rut3[7]) )    //rcr校验
				{
					nuju = (rut3[3]<<24)+(rut3[4]<<16)+(rut3[5]<<8)+ rut3[6]; //读取扭矩值
					if (torqf==1) {torq1=nuju;}
					else if (torqf==2) {torq2=nuju;}
					else if (torqf==3) {torq3=nuju;}
				}
				
				
			}
		}
		USART_ClearITPendingBit(USART3,USART_IT_RXNE);

   }
}

void Uart3Print(char *str, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        while (USART_GetFlagStatus(USART3, USART_FLAG_TC) == RESET) {} //等待发送结束
        USART_SendData(USART3, *str++); //发送数据
    }
}

/**************************实现函数**********************************************
*功    能:		usart4发送一个字节
*********************************************************************************/
void usart3_send(u8 data)
{
	USART3->DR = data;
	while((USART3->SR&0x40)==0);	
}

uint8_t data_send3[8];
int dtii=0;
void senddt(void)
{
	if(torqf==1)
	{
		data_send3[0] = 0x01;
		data_send3[1] = 0x03;
		data_send3[2] = 0x00;
		data_send3[3] = 0x50;
		data_send3[4] = 0x00;
		data_send3[5] = 0x02;
		data_send3[6] = 0xC4;
		data_send3[7] = 0x1A;
	}
	else if(torqf==2)
	{
		data_send3[0] = 0x01;
		data_send3[1] = 0x03;
		data_send3[2] = 0x02;
		data_send3[3] = 0x44;
		data_send3[4] = 0x00;
		data_send3[5] = 0x02;
		data_send3[6] = 0x85;
		data_send3[7] = 0xA6;
   }
	else if(torqf==3)
	{
		data_send3[0] = 0x01;
		data_send3[1] = 0x03;
		data_send3[2] = 0x04;
		data_send3[3] = 0x38;
		data_send3[4] = 0x00;
		data_send3[5] = 0x02;
		data_send3[6] = 0x44;
		data_send3[7] = 0xF6;
	}
	for (int dtii=0;dtii<8;dtii++)
	{usart3_send(data_send3[dtii]);}


}

void Uart4Init(u32 bound)
{
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); //使能GPIO时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE); //使能USART时钟

    //串口6对应引脚复用映射
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_UART4); //GPIO复用为USART
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource11, GPIO_AF_UART4); //GPIO复用为USART

    //硬件管脚配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;  //速度50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
    GPIO_Init(GPIOA, &GPIO_InitStructure); //初始化串口管脚

    MYUartInit(UART4, bound);
    NVIC_IRQn(UART4_IRQn, 3, 3);
}


//串口中断服务程序
void UART4_IRQHandler(void)                 //串口2中断服务程序
{
    u8 res;
    if (USART_GetITStatus(UART4, USART_IT_RXNE) != RESET) //接收到数据
    {
        res = USART_ReceiveData(UART4); //;读取接收到的数据USART2->DR
    }
}

void Uart4Print(char *str, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        while (USART_GetFlagStatus(UART4, USART_FLAG_TC) == RESET) {} //等待发送结束
        USART_SendData(UART4, *str++); //发送数据
    }
}

void Uart6Init(u32 bound)
{
    //GPIO端口设置
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE); //使能GPIO时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART6, ENABLE); //使能USART时钟

    //串口6对应引脚复用映射
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_USART6); //GPIO复用为USART
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource7, GPIO_AF_USART6); //GPIO复用为USART

    //硬件管脚配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;//复用功能
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;  //速度50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP; //推挽复用输出
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP; //上拉
    GPIO_Init(GPIOC, &GPIO_InitStructure); //初始化串口管脚

    MYUartInit(USART6, bound);
    USART_ITConfig(USART6, USART_IT_RXNE, ENABLE);//开启接受中断

    NVIC_IRQn(USART6_IRQn, 3, 3);
}


//串口中断服务程序
void USART6_IRQHandler(void)                    //串口5中断服务程序
{
    u8 res;
    if (USART_GetITStatus(USART6, USART_IT_RXNE) != RESET) //接收到数据
    {
        res = USART_ReceiveData(USART6); //;读取接收到的数据USART2->DR
    }
}


void Uart6Print(char *str, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        while (USART_GetFlagStatus(USART6, USART_FLAG_TC) == RESET) {} //等待发送结束
        USART_SendData(USART6, *str++); //发送数据
    }
}



