#include "STM32F401RBT6.h"
void SYS_TIMER_INIT(void);
void SYS_TIMER_INIT_IT(void);
void KM_Delay_ms(int x);
void KM_udelay(int x);
void KM_Delay_IT(int );
void KM_udelay_IT(int x);
void SysTick_Handler(void);
void KM_mdelay(int n);	 