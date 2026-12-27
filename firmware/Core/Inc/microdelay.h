#include "stm32l0xx_hal.h"

#ifndef __MICRODELAY_CONTROL__
#define __MICRODELAY_CONTROL__

#define MICRODELAY_TIM_INSTANCE     htim6


void Microdelay_Init( void );
uint32_t Microdelay_GetTick( void );
void Microdelay_Wait( uint32_t units );
void Microdelay_IRQHandler( void );

#endif 
