#include <stdint.h>
#include <stdbool.h>
#include "inc/tm4c123gh6pm.h"

#include "i2c_helper.h"
#include "ssd1306.h"
#include "game_logic.h"

/*
    \brief Initializes PF0 and PF4 as switch inputs
           and PF3 as LED and buzzer output.
    \param None
    \return None
*/
void PortFInit(void) {

    // Enable Port F clock
    SYSCTL_RCGC2_R |= 0x20;

    // Wait until Port F is ready
    while (!(SYSCTL_PRGPIO_R & 0x20)) {}

    // Unlock PF0
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x19;

    // Disable analog functionality
    GPIO_PORTF_AMSEL_R &= ~0x19;

    // Configure pins as GPIO
    GPIO_PORTF_PCTL_R &= ~0x000FF00F;
    GPIO_PORTF_AFSEL_R &= ~0x19;

    // PF0 and PF4 as inputs
    GPIO_PORTF_DIR_R &= ~0x11;

    // PF3 as output
    GPIO_PORTF_DIR_R |= 0x08;

    // Enable pull-up resistors for switches
    GPIO_PORTF_PUR_R |= 0x11;

    // Enable digital functionality
    GPIO_PORTF_DEN_R |= 0x19;

    // Initially turn off LED and buzzer
    GPIO_PORTF_DATA_R &= ~0x08;
}

/*
    \brief Initializes SysTick periodic interrupts.
    \param None
    \return None
*/
void SysTickInit(void) {

    // Disable SysTick during initialization
    NVIC_ST_CTRL_R = 0;

    // No sound initially
    NVIC_ST_RELOAD_R = 0;

    // Clear current value
    NVIC_ST_CURRENT_R = 0;

    // Set interrupt priority to 0
    NVIC_SYS_PRI3_R &= ~0xE0000000;

    // Enable SysTick, interrupts and core clock
    NVIC_ST_CTRL_R = 0x07;
}

int main(void) {

    PortFInit();
    SysTickInit();
    I2C3Config();
    DisplayInit();
    GameLoop();

    return 0;
}