#ifndef __CAN_H
#define __CAN_H	 
#include "sys.h"	    

void FloatToByte(float floatNum,u8* byteoutputy);

//CAN1接收RX0中断使能
#define CAN1_RX0_INT_ENABLE	1		//0,不使能;1,使能.								    
										 							 				    
void CAN1_Mode_Init(u8 tsjw,u8 tbs2,u8 tbs1,u16 brp,u8 mode);//CAN初始化
 
u8 CAN1_Send_Msg(u8* msg,u8 len, uint32_t mid);						//发送数据

u8 CAN1_Receive_Msg(u8 *buf);							//接收数据
#endif
















