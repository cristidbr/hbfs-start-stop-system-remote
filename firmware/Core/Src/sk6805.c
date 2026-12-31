#include "sk6805.h"
#include "board.h"


extern TIM_HandleTypeDef SK6805_TIM_INSTANCE;

sk6805_led_data SK6805_LED_DATA[ SK6805_LEDS ];
volatile uint16_t sk6805_tx_index;
volatile uint8_t sk6805_tx_complete;


void SK6805_Init( void )
{
    sk6805_tx_complete = 0x01;
    sk6805_tx_index = 0x00;

    SK6805_ConfigureTimer();
}

void SK6805_ConfigureTimer( void )
{
    __HAL_TIM_SET_PRESCALER( &SK6805_TIM_INSTANCE, 0 );
    __HAL_TIM_SET_AUTORELOAD( &SK6805_TIM_INSTANCE, 19 );
    __HAL_TIM_SET_COUNTER( &SK6805_TIM_INSTANCE, 0 );

    __HAL_TIM_SET_COMPARE( &SK6805_TIM_INSTANCE, SK6805_TIM_CHANNEL, 0x00 );

    HAL_TIM_Base_Start_IT( &SK6805_TIM_INSTANCE );
}

void SK6805_SetColor( uint8_t index, uint8_t r, uint8_t g, uint8_t b )
{
    SK6805_LED_DATA[ index ].color.r = r;
    SK6805_LED_DATA[ index ].color.g = g;
    SK6805_LED_DATA[ index ].color.b = b;
    
    if( index == 0x00 )
    {
        start_rgb_led_r = r >> 4;
        start_rgb_led_g = g >> 4;
        start_rgb_led_b = b >> 4;
    }
    else if( index == 0x01 )
    {
        stop_rgb_led_r = r >> 4;
        stop_rgb_led_g = g >> 4;
        stop_rgb_led_b = b >> 4;
    }
}

void SK6805_Refresh( uint8_t async )
{
    SK6805_ConfigureTimer();

    sk6805_tx_complete = 0x00;
    sk6805_tx_index = 0x00;

    __HAL_TIM_ENABLE_IT( &SK6805_TIM_INSTANCE, TIM_IT_UPDATE );

    if( async )
    {
        return;
    }

    while( !sk6805_tx_complete )
    {
        __NOP();
    }
} 

void SK6805_IRQHandler( void )
{
    if( sk6805_tx_complete )
    {
        __HAL_TIM_DISABLE_IT( &SK6805_TIM_INSTANCE, TIM_IT_UPDATE );
        return ;
    }

    uint8_t led_index = sk6805_tx_index / 24;

    // send reset pulse
    if( led_index >= SK6805_LEDS ) 
    {
        __HAL_TIM_SET_COMPARE( &SK6805_TIM_INSTANCE, SK6805_TIM_CHANNEL, 0x00 );
        uint16_t r_period = sk6805_tx_index - ( 24 * SK6805_LEDS );

        if( r_period > SK6805_RESET_PERIODS )
        {
            __HAL_TIM_DISABLE_IT( &SK6805_TIM_INSTANCE, TIM_IT_UPDATE );
            sk6805_tx_complete = 0x01;

            return ;
        }

        sk6805_tx_index ++;

        return ;
    }

    uint32_t led_value = SK6805_LED_DATA[ led_index ].data;
    uint8_t bit_index = sk6805_tx_index % 24;
    uint8_t bit_value = ( led_value >> bit_index ) & 0x01;

    __HAL_TIM_SET_COMPARE( 
        &SK6805_TIM_INSTANCE, SK6805_TIM_CHANNEL, 
        bit_value ? SK6805_T1H_PULSE : SK6805_T0H_PULSE 
    );

    sk6805_tx_index ++;
}
