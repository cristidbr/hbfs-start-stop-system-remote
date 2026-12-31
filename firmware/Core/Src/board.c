#include "board.h"
#include "main.h"

uint8_t board_power_deactivated = 0x00;
uint32_t board_power_sample_ms = 0x00;

uint8_t start_rgb_led_r = 0x00;
uint8_t start_rgb_led_g = 0x00;
uint8_t start_rgb_led_b = 0x00;

uint8_t stop_rgb_led_r = 0x00;
uint8_t stop_rgb_led_g = 0x00;
uint8_t stop_rgb_led_b = 0x00;


void Board_Init( void )
{
    // resample to confirm power up
    Board_PowerHold_Enable();

    board_power_deactivated = 0x01;
    board_power_sample_ms = HAL_GetTick() + BOARD_AUTO_POWEROFF_CONFIRM;

    // initial state
    LED_OFF;
    POWER_RGBS_DISABLE;

    START_RGB_R_OFF;
    START_RGB_G_OFF;
    START_RGB_B_OFF;

    STOP_RGB_R_OFF;
    STOP_RGB_G_OFF;
    STOP_RGB_B_OFF;
}


void Board_Loop( void )
{
    // power hold control
    if( HAL_GetTick() > board_power_sample_ms )
    {
        // power off if no touch
        if( ! board_power_deactivated )
        {
            Board_PowerHold_Disable();

            board_power_sample_ms = HAL_GetTick() + BOARD_AUTO_POWEROFF_CONFIRM;
            board_power_deactivated = 0x01;
        }
        // if not stopped enable hold  
        else 
        {
            Board_PowerHold_Enable();

            board_power_sample_ms = HAL_GetTick() + BOARD_AUTO_POWEROFF_TIMEOUT;
            board_power_deactivated = 0x00;
        }
    }
}

void Board_PWMCycle( uint32_t count )
{
    uint8_t value = count % 16;

    if( value >= start_rgb_led_r ) START_RGB_R_OFF;
    else START_RGB_R_ON;

    if( value >= start_rgb_led_g ) START_RGB_G_OFF;
    else START_RGB_G_ON;

    if( value >= start_rgb_led_b ) START_RGB_B_OFF;
    else START_RGB_B_ON;

    if( value >= stop_rgb_led_r ) STOP_RGB_R_OFF;
    else STOP_RGB_R_ON;

    if( value >= stop_rgb_led_g ) STOP_RGB_G_OFF;
    else STOP_RGB_G_ON;

    if( value >= stop_rgb_led_b ) STOP_RGB_B_OFF;
    else STOP_RGB_B_ON;
}

uint8_t Board_GetConfigAddress( void )
{
    return ( ADDRESS_B0_VALUE ? 0x01 : 0x00 ) |
        ( ADDRESS_B1_VALUE << 0x01 ) | 
        ( ADDRESS_B2_VALUE << 0x02 ) | 
        ( ADDRESS_B3_VALUE << 0x03 ) | 
        ( ADDRESS_B4_VALUE << 0x04 );
}

void Board_PowerHold_Enable( void )
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    POWER_HOLD_ENABLE;

    GPIO_InitStruct.Pin = POWER_HOLD_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init( POWER_HOLD_PORT, &GPIO_InitStruct );
}

void Board_PowerHold_Disable( void )
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = POWER_HOLD_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init( POWER_HOLD_PORT, &GPIO_InitStruct );
}
