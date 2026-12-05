#ifndef __DMA_H
#define __DMA_H	
#include "sys.h"
  /**************************************************************************
作者：平衡小车之家
我的淘宝小店：http://shop114407458.taobao.com/
**************************************************************************/

void Dma_Init(void);
void DMA_config(DMA_Stream_TypeDef *DMA_Streamx, u32 chx, u32 par, u32 mar, u16 ndtr);
void DMA2_Stream4_IRQHandler(void);
#endif 
