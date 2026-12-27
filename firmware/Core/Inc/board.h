#include "stm32l0xx_hal.h"

#ifndef __BOARD_CONTROL__
#define __BOARD_CONTROL__

#define BOARD_LED_PORT      GPIOB 
#define BOARD_LED_PIN       GPIO_PIN_8 

#define LED_ON              HAL_GPIO_WritePin( BOARD_LED_PORT, BOARD_LED_PIN, GPIO_PIN_RESET )
#define LED_OFF             HAL_GPIO_WritePin( BOARD_LED_PORT, BOARD_LED_PIN, GPIO_PIN_SET )
#define LED_TOGGLE          HAL_GPIO_TogglePin( BOARD_LED_PORT, BOARD_LED_PIN )

#define POWER_HOLD_PORT     GPIOA 
#define POWER_HOLD_PIN      GPIO_PIN_5 

#define POWER_HOLD_ENABLE   HAL_GPIO_WritePin( POWER_HOLD_PORT, POWER_HOLD_PIN, GPIO_PIN_SET )
#define POWER_HOLD_DISABLE  HAL_GPIO_WritePin( POWER_HOLD_PORT, POWER_HOLD_PIN, GPIO_PIN_RESET )

#define POWER_RGBS_PORT     GPIOA 
#define POWER_RGBS_PIN      GPIO_PIN_8 

#define POWER_RGBS_ENABLE   HAL_GPIO_WritePin( POWER_RGBS_PORT, POWER_RGBS_PIN, GPIO_PIN_RESET )
#define POWER_RGBS_DISABLE  HAL_GPIO_WritePin( POWER_RGBS_PORT, POWER_RGBS_PIN, GPIO_PIN_SET )

#define START_RGB_R_PORT    GPIOB 
#define START_RGB_G_PORT    GPIOB 
#define START_RGB_B_PORT    GPIOB 

#define START_RGB_R_PIN     GPIO_PIN_5  
#define START_RGB_G_PIN     GPIO_PIN_7 
#define START_RGB_B_PIN     GPIO_PIN_6 

#define START_RGB_R_ON      HAL_GPIO_WritePin( START_RGB_R_PORT, START_RGB_R_PIN, GPIO_PIN_RESET )
#define START_RGB_G_ON      HAL_GPIO_WritePin( START_RGB_G_PORT, START_RGB_G_PIN, GPIO_PIN_RESET )
#define START_RGB_B_ON      HAL_GPIO_WritePin( START_RGB_B_PORT, START_RGB_B_PIN, GPIO_PIN_RESET )

#define START_RGB_R_OFF     HAL_GPIO_WritePin( START_RGB_R_PORT, START_RGB_R_PIN, GPIO_PIN_SET )
#define START_RGB_G_OFF     HAL_GPIO_WritePin( START_RGB_G_PORT, START_RGB_G_PIN, GPIO_PIN_SET )
#define START_RGB_B_OFF     HAL_GPIO_WritePin( START_RGB_B_PORT, START_RGB_B_PIN, GPIO_PIN_SET )

#define STOP_RGB_R_PORT     GPIOA
#define STOP_RGB_G_PORT     GPIOB 
#define STOP_RGB_B_PORT     GPIOB 

#define STOP_RGB_R_PIN      GPIO_PIN_15  
#define STOP_RGB_G_PIN      GPIO_PIN_4  
#define STOP_RGB_B_PIN      GPIO_PIN_3 

#define STOP_RGB_R_ON       HAL_GPIO_WritePin( STOP_RGB_R_PORT, STOP_RGB_R_PIN, GPIO_PIN_RESET )
#define STOP_RGB_G_ON       HAL_GPIO_WritePin( STOP_RGB_G_PORT, STOP_RGB_G_PIN, GPIO_PIN_RESET )
#define STOP_RGB_B_ON       HAL_GPIO_WritePin( STOP_RGB_B_PORT, STOP_RGB_B_PIN, GPIO_PIN_RESET )

#define STOP_RGB_R_OFF      HAL_GPIO_WritePin( STOP_RGB_R_PORT, STOP_RGB_R_PIN, GPIO_PIN_SET )
#define STOP_RGB_G_OFF      HAL_GPIO_WritePin( STOP_RGB_G_PORT, STOP_RGB_G_PIN, GPIO_PIN_SET )
#define STOP_RGB_B_OFF      HAL_GPIO_WritePin( STOP_RGB_B_PORT, STOP_RGB_B_PIN, GPIO_PIN_SET )

#define ADDRESS_B0_PORT      GPIOB 
#define ADDRESS_B1_PORT      GPIOB 
#define ADDRESS_B2_PORT      GPIOB 
#define ADDRESS_B3_PORT      GPIOA
#define ADDRESS_B4_PORT      GPIOA 

#define ADDRESS_B0_PIN       GPIO_PIN_2
#define ADDRESS_B1_PIN       GPIO_PIN_1 
#define ADDRESS_B2_PIN       GPIO_PIN_0 
#define ADDRESS_B3_PIN       GPIO_PIN_3
#define ADDRESS_B4_PIN       GPIO_PIN_4 

#define ADDRESS_B0_VALUE     (( ADDRESS_B0_PORT->IDR & ADDRESS_B0_PIN ) != 0x00 )
#define ADDRESS_B1_VALUE     (( ADDRESS_B1_PORT->IDR & ADDRESS_B1_PIN ) != 0x00 )
#define ADDRESS_B2_VALUE     (( ADDRESS_B2_PORT->IDR & ADDRESS_B2_PIN ) != 0x00 )
#define ADDRESS_B3_VALUE     (( ADDRESS_B3_PORT->IDR & ADDRESS_B3_PIN ) != 0x00 )
#define ADDRESS_B4_VALUE     (( ADDRESS_B4_PORT->IDR & ADDRESS_B4_PIN ) != 0x00 )

#define BOARD_AUTO_POWEROFF_CONFIRM       250UL 
#define BOARD_AUTO_POWEROFF_TIMEOUT       30000UL

extern uint8_t start_rgb_led_r;
extern uint8_t start_rgb_led_g;
extern uint8_t start_rgb_led_b;

extern uint8_t stop_rgb_led_r;
extern uint8_t stop_rgb_led_g;
extern uint8_t stop_rgb_led_b;

void Board_Init( void );
void Board_Loop( void );
void Board_PWMCycle( uint32_t count );
uint8_t Board_GetConfigAddress( void );

#endif
