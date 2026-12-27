#include "stm32l0xx_hal.h"

#ifndef __SK6805_CONTROL__
#define __SK6805_CONTROL__

#define SK6805_LEDS                 2
#define SK6805_TIM_INSTANCE         htim22 
#define SK6805_TIM_CHANNEL          TIM_CHANNEL_2

#define SK6805_PULSE_PERIOD         19   // 1.25us
#define SK6805_T0H_PULSE            5    // 0.3125us 
#define SK6805_T1H_PULSE            10   // 0.625us

#define SK6805_RESET_PERIODS        64   // 80us 


typedef union 
{
    struct 
    {
        uint8_t g;
        uint8_t r;
        uint8_t b;
    } color;

    uint32_t data;
} sk6805_led_data;

extern sk6805_led_data SK6805_LED_DATA[ SK6805_LEDS ];
extern volatile uint8_t sk6805_tx_complete;
extern volatile uint16_t sk6805_tx_index;

void SK6805_Init( void );
void SK6805_ConfigureTimer( void );
void SK6805_SetColor( uint8_t index, uint8_t r, uint8_t g, uint8_t b );
void SK6805_Refresh( uint8_t async );
void SK6805_IRQHandler( void );

#endif 

