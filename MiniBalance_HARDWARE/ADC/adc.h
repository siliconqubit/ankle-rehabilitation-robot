#ifndef __ADC_H
#define __ADC_H	
#include "sys.h"
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/
#define Battery_Ch 5
void Adc_Init(void);
u16 Get_Adc(u8 ch);
void Get_yaogan_volt(int zhi[16]);   
void MYDMA_Config(DMA_Stream_TypeDef *DMA_Streamx, u32 chx, u32 par, u32 mar, u16 ndtr);
void adc_filter(u16 zhip[16],u16 adzhi[16]);
#endif 













