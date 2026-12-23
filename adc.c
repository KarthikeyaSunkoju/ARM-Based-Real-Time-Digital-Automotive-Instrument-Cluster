
#include <LPC21xx.H>
#include "header_nodeA.h"

#define DONE ((ADDR >> 31) & 1)

void adc_init(void)
{
    PINSEL1 = 0x15440001;
    ADCR = 0x00200400;
}

unsigned int adc_read(unsigned int ch_num)
{
    unsigned int result = 0;

    ADCR &= ~0xFFFFFF00;
    ADCR |= (1 << ch_num);
    ADCR |= (1 << 24);

    while (DONE == 0);

    result = (ADDR >> 6) & 0x3FF;

    ADCR &= ~(1 << 24);
    ADCR &= ~(1 << ch_num);

    return result;
}
