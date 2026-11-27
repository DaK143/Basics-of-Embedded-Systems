#include "piano.h"

// RESERVED VARIABLE - DO NOT USE
extern uint32_t gpio_porte_data;

void PianoInit(void) {
    volatile uint32_t delay;

    SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOE;
    delay = SYSCTL_RCGC2_R;
    (void)delay;

    // Disable analog
    GPIO_PORTE_AMSEL_R &= ~0x0F;

    // GPIO clear
    GPIO_PORTE_PCTL_R &= ~0x0000FFFF;

    // No alternate
    GPIO_PORTE_AFSEL_R &= ~0x0F;

    // PE0-3 in
    GPIO_PORTE_DIR_R &= ~0x0F;

    // Enable digital I/O on PE0-3
    GPIO_PORTE_DEN_R |= 0x0F;

    // INITIAL VALUES ALL 0
    GPIO_PORTE_DATA_R = 0;
}

uint32_t PianoInput(void) {
    return GPIO_PORTE_DATA_R & 0x0F;
}