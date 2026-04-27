#ifndef __TIMER_H
#define __TIMER_H

#include "stm32f10x.h"

// º¯ÊıÉùÃ÷
void Timer_Init(void);
void Timer_Start(void);
void Timer_Stop(void);
uint32_t Timer_GetValue(void);

#endif

