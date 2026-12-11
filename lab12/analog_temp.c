#include "analog_temp.h"
#include "inc/tm4c123gh6pm.h"

void TempSensorInit(void) { 
    SYSCTL_RCGCADC_R |= 0x0001;
    SYSCTL_RCGC2_R |= 0x10;
    while (!(SYSCTL_PRGPIO_R & 0x10)) {}

    GPIO_PORTE_DIR_R &= ~0x04;
    GPIO_PORTE_AFSEL_R |= 0x04;
    GPIO_PORTE_DEN_R &= ~0x04;
    GPIO_PORTE_AMSEL_R |= 0x04;

    while (!(SYSCTL_PRADC_R & 0x0001)) {}
    ADC0_PC_R &= ~0xF;
    ADC0_PC_R |= 0x1;
    ADC0_SSPRI_R = 0x0123;
    ADC0_ACTSS_R &= ~0x0008;
    ADC0_EMUX_R &= ~0xF000;
    ADC0_SSMUX3_R &= ~0x000F;
    ADC0_SSMUX3_R += 1;
    ADC0_SSCTL3_R = 0x000E;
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

float ConvertToCel(uint32_t sample) {
    return (147.5 - ((75 * 3.3 * sample) / 4096));
}

void PrintTemp(float temperature) {
    int32_t integer = (int32_t)temperature;
    int32_t fraction = (int32_t)(temperature * 10.0f);
    fraction = fraction - (integer * 10);
    fraction *= fraction < 0 ? -1 : 1;
    UARTprintf("Temperature in C: %d.%d\n", integer, fraction);
}

void GetTemp(void) {
    GPIO_PORTF_DATA_R |= 0x02;           // Red LED ON

    uint32_t sample = ADC0In();          // Read ADC

    GPIO_PORTF_DATA_R &= ~0x02;          // Red LED OFF

    GPIO_PORTF_DATA_R |= 0x08;           // Green LED ON

    float temperature = ConvertToCel(sample);

    GPIO_PORTF_DATA_R &= ~0x08;          // Green LED OFF

    PrintTemp(temperature);
}