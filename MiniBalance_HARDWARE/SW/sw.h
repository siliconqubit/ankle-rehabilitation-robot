#ifndef __SW_H
#define __SW_H
#include <sys.h>	 


//#define SWA1   PAout(1) 
//#define SWA2   PCout(3)
//#define SWB1   PAout(4)
//#define SWB2   PAout(7)
//#define SWC1   PCout(4)
//#define SWC2   PCout(5)

#define SWA1 PBin(1)
#define SWA2 PBin(0)
#define SWB1 PCin(5)
#define SWB2 PCin(4)
#define SWC1 PAin(7)
#define SWC2 PCin(3)

void SwInit(void);
void EXTI3_IRQHandler(void);
void EXTI4_IRQHandler(void);
void EXTI0_IRQHandler(void);
void EXTI1_IRQHandler(void);
void EXTI9_5_IRQHandler(void); 
void SwGpioInit(void);

#endif
