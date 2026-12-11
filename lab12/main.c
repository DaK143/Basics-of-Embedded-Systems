#include "verify.h"
#include "analog_temp.h"
#include "inc/tm4c123gh6pm.h"

void RunMode(void);
void SleepMode(void);
void PortFInit(void);
void SysTickInit(void);
void Delay2s(void);

int main(void)
{
    PortFInit();
    TempSensorInit();

    BESGrader();

    //RunMode();
    SleepMode();

    return 0;
}

void RunMode(void)
{
    UARTprintf("Starting Run mode.\n");

    while (true)
    {
        Delay2s();
        GetTemp();
    }
}

void SleepMode(void)
{
    SysTickInit();

    UARTprintf("Starting Sleep mode.\n");

    __asm("    wfi\n");
}

void PortFInit(void)
{
    SYSCTL_RCGC2_R |= 0x20;

    while (!(SYSCTL_PRGPIO_R & 0x20))
    {
    }

    GPIO_PORTF_AMSEL_R &= ~0x0A;
    GPIO_PORTF_PCTL_R &= ~0x0000F0F0;
    GPIO_PORTF_DIR_R |= 0x0A;
    GPIO_PORTF_AFSEL_R &= ~0x0A;
    GPIO_PORTF_PUR_R &= ~0x0A;
    GPIO_PORTF_DEN_R |= 0x0A;
    GPIO_PORTF_DATA_R &= ~0x0A;
}

void SysTickInit(void)
{
    NVIC_ST_CTRL_R = 0;

    NVIC_ST_RELOAD_R = 8000000 - 1;

    NVIC_ST_CURRENT_R = 0;

    NVIC_SYS_PRI3_R =
        (NVIC_SYS_PRI3_R & 0x1FFFFFFF) | 0x40000000;

    NVIC_SYS_CTRL_R |= 0x02;

    NVIC_ST_CTRL_R = 0x03;
}

void Delay2s(void)
{
    for (volatile uint32_t i = 3200000; i > 0; i--)
    {
    }
}

void SysTickHandler(void)
{
    GetTemp();
}