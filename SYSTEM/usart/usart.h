#ifndef __USART_H
#define __USART_H
#include "stdio.h"
#include "stm32f4xx_conf.h"
#include "sys.h"
//////////////////////////////////////////////////////////////////////////////////
//本程序只供学习使用，未经作者许可，不得用于其它任何用途
//Mini STM32开发板
//串口1初始化
//正点原子@ALIENTEK
//技术论坛:www.openedv.csom
//修改日期:2011/6/14
//版本：V1.4
//版权所有，盗版必究。
//Copyright(C) 正点原子 2009-2019
//All rights reserved


#define USART_REC_LEN           200     //定义最大接收字节数 200
#define EN_USART1_RX            1       //使能（1）/禁止（0）串口1接收

void Uart1Init(u32 bound);
void Uart2Init(u32 bound);
void Uart3Init(u32 bound);
void Uart4Init(u32 bound);
void Uart6Init(u32 bound);
void Uart1Print(char *str, int len);
void Uart2Print(char *str, int len);
void Uart3Print(char *str, int len);
void Uart4Print(char *str, int len);
void Uart6Print(char *str, int len);

void usart3_send(u8 data);
void senddt(void);
u16 crc16(u8 *addr,u8 num);

#endif




