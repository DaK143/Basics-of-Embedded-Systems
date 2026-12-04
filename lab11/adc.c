#include "adc.h"
#include "inc/tm4c123gh6pm.h"

void ADC0Init(void) { 
    SYSCTL_RCGCADC_R |= 0x0001;             
    SYSCTL_RCGC2_R |= 0x10;                 // 2) Activate Port E
    while (!(SYSCTL_PRGPIO_R & 0x10)) {}    // 3) Wait until ready

    GPIO_PORTE_DIR_R &= ~0x04;              // 4) Make PE2 input
    GPIO_PORTE_AFSEL_R |= 0x04;             // 5) Alternate function
    GPIO_PORTE_DEN_R &= ~0x04;              // 6) Disable digital I/O
    GPIO_PORTE_AMSEL_R |= 0x04;             // 7) Enable analog

    while (!(SYSCTL_PRADC_R & 0x0001)) {}
    ADC0_PC_R &= ~0xF;
    ADC0_PC_R |= 0x1;
    ADC0_SSPRI_R = 0x0123;
    ADC0_ACTSS_R &= ~0x0008;
    ADC0_EMUX_R &= ~0xF000;
    ADC0_SSMUX3_R &= ~0x000F;
    ADC0_SSMUX3_R += 1;
    ADC0_SSCTL3_R = 0x0006;
    ADC0_IM_R &= ~0x0008;
    ADC0_ACTSS_R |= 0x0008;
}

uint32_t ADC0In(void) { 
    ADC0_PSSI_R = 0x0008;
    while (!(ADC0_RIS_R & 0x08)) {}
    uint32_t result = ADC0_SSFIFO3_R & 0xFFF;
    ADC0_ISC_R = 0x0008;
    return result;
}