/*
    Lab11 - ADC, slide potentiometer
*/

#include "verify.h"
#include "i2c_helper.h"
#include "ssd1306.h"
#include "adc.h"

#define NVIC_ST_CTRL_R     (*((volatile uint32_t *)0xE000E010))
#define NVIC_ST_RELOAD_R   (*((volatile uint32_t *)0xE000E014))
#define NVIC_ST_CURRENT_R  (*((volatile uint32_t *)0xE000E018))
#define NVIC_SYS_PRI3_R    (*((volatile uint32_t *)0xE000ED20))

// Calibration
#define A 1500
#define B 0

#define DISTANCE_LEN 8

void ConvertDistance(uint32_t num);
void SysTickInit(void);
void SysTickHandler(void);
void ConfigureDisplay(void);
void OLEDprint(const char* unit, const char* str);

char str[DISTANCE_LEN + 1];

volatile uint32_t distance = 0;
volatile uint32_t adc_data = 0;
volatile uint32_t flag = 0;

int main(void) {
    ADC0Init();
    SysTickInit();
    BESGrader();

    while (true) {
        if (flag == 1) {
            ConvertDistance(distance);

            UARTprintf("ADC: %u Distance ~ %s\n",
                       adc_data, str);

            flag = 0;
        }
    }
}

void ConvertDistance(uint32_t num) {
    if (num > 9999) {
        str[0] = '*';
        str[1] = '.';
        str[2] = '*';
        str[3] = '*';
        str[4] = '*';
    } else {
        str[0] = '0' + num / 1000;
        str[1] = '.';
        str[2] = '0' + (num / 100) % 10;
        str[3] = '0' + (num / 10) % 10;
        str[4] = '0' + num % 10;
    }

    str[5] = ' ';
    str[6] = 'c';
    str[7] = 'm';
    str[8] = '\0';
}

void SysTickInit(void) {
    NVIC_ST_CTRL_R = 0;
    NVIC_ST_RELOAD_R = 400000 - 1;
    NVIC_ST_CURRENT_R = 0;

    NVIC_SYS_PRI3_R =
        (NVIC_SYS_PRI3_R & 0x1FFFFFFF) | 0x40000000;

    NVIC_ST_CTRL_R = 0x07;
}

void SysTickHandler(void) {
    if (flag == 0) {
        adc_data = ADC0In();

        int32_t calibrated =
            (A * (int32_t)adc_data) / 1024 + B;

        if (calibrated < 0) {
            calibrated = 0;
        }

        distance = (uint32_t)calibrated;
        flag = 1;
    }
}

void ConfigureDisplay(void) {
    I2C3Config();
    DisplayInit();
}

void OLEDprint(const char* unit, const char* str_distance) {
    SetCursor(0, 0);
    DrawStr(unit);
    DrawStr(str_distance);
}