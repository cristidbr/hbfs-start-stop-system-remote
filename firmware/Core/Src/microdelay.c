#include "board.h"
#include "microdelay.h"

extern TIM_HandleTypeDef MICRODELAY_TIM_INSTANCE;

volatile uint32_t microdelay_tick = 0x00;


void Microdelay_Init( void )
{
    HAL_TIM_Base_Start_IT( &MICRODELAY_TIM_INSTANCE );

    __HAL_TIM_ENABLE_IT( &MICRODELAY_TIM_INSTANCE, TIM_IT_UPDATE );
}

uint32_t Microdelay_GetTick( void )
{
    return microdelay_tick;
}

void Microdelay_Wait( uint32_t units )
{
    uint32_t limit = Microdelay_GetTick() + units;
    while( 0x01 )
    {
        if( Microdelay_GetTick() > limit )
        {
            return ;
        }

        __NOP();
    }
}

void Microdelay_IRQHandler( void )
{
    microdelay_tick ++;

    // run software PWMs
    Board_PWMCycle( microdelay_tick );
}
