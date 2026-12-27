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
    POWER_HOLD_DISABLE;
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
            POWER_HOLD_DISABLE;

            board_power_sample_ms = HAL_GetTick() + BOARD_AUTO_POWEROFF_CONFIRM;
            board_power_deactivated = 0x01;
        }
        // if not stopped enable hold  
        else 
        {
            POWER_HOLD_ENABLE;

            board_power_sample_ms = HAL_GetTick() + BOARD_AUTO_POWEROFF_TIMEOUT;
            board_power_deactivated = 0x00;
        }
    }
}

