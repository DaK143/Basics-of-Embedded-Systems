#include "sound.h"
#include "dac.h"

// RESERVED VARIABLE - DO NOT USE
extern uint32_t nvic_st_reload;

const uint32_t sinewave[] = {
    7, 8, 9, 10, 11, 12, 13, 14,
    15, 15, 15, 14, 13, 12, 11, 10,
    9, 8, 7, 6, 5, 4, 3, 2,
    1, 1, 1, 2, 3, 4, 5, 6
};
uint32_t i = 0;

void SoundInit(void) {
    // Disable SysTick during setup
    NVIC_ST_CTRL_R = 0;

    // Reload value is 0
    NVIC_ST_RELOAD_R = 0;

    // Any write to current clears it
    NVIC_ST_CURRENT_R = 0;

    // Priority 1
    NVIC_SYS_PRI3_R =
        (NVIC_SYS_PRI3_R & 0x1FFFFFFF) | 0x20000000;

    // Enable SysTick with core clock and interrupts
    NVIC_ST_CTRL_R = 0x07;
}

void SoundPlay(uint32_t period) {
    NVIC_ST_RELOAD_R = period - 1;
}

void SysTickHandler(void) {
    DACOut(sinewave[i]);
    i = (i + 1) % 32;
}

uint32_t ChooseNote(uint32_t input) {
    switch (input) {
        case 0x01:
            return 956; // C

        case 0x02:
            return 851; // D

        case 0x04:
            return 758; // E

        case 0x08:
            return 638; // G

        default:
            return 1;   // No sound
    }
}