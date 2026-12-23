
#include <LPC21xx.H>
#include "header_nodeA.h"

volatile unsigned int tx_flag1 = 0;
volatile unsigned int tx_flag2 = 0;
volatile unsigned int tx_flag3 = 0;

/* EINT1 ISR */
void EINT1_ISR(void) __irq
{
    tx_flag1 ^= 1;

    if (tx_flag1)
        IOCLR0 = (1 << 17);
    else
        IOSET0 = (1 << 17);

    EXTINT = (1 << 1);
    VICVectAddr = 0;
}

/* EINT2 ISR */
void EINT2_ISR(void) __irq
{
    tx_flag2 ^= 1;

    if (tx_flag2)
        IOCLR0 = (1 << 18);
    else
        IOSET0 = (1 << 18);

    EXTINT = (1 << 2);
    VICVectAddr = 0;
}

/* EINT0 ISR */
void EINT0_ISR(void) __irq
{
    tx_flag3 ^= 1;

    if (tx_flag3)
        IOCLR0 = (1 << 19);
    else
        IOSET0 = (1 << 19);

    EXTINT = (1 << 0);
    VICVectAddr = 0;
}

/* External interrupt pin configuration */
void enit0_init(void)
{
    /* EINT1 - P0.14 */
    PINSEL0 &= ~(3 << 28);
    PINSEL0 |=  (2 << 28);

    /* EINT2 - P0.15 */
    PINSEL0 &= ~(3 << 30);
    PINSEL0 |=  (2 << 30);

    /* EINT0 - P0.16 */
    PINSEL1 &= ~(3 << 0);
    PINSEL1 |=  (1 << 0);

    EXTMODE = 0x07;
    EXTPOLAR = 0x00;
    EXTINT = 0x07;
}

/* VIC configuration */
void config_vic_eint(void)
{
    VICIntSelect = 0;

    VICVectAddr0 = (unsigned int)EINT0_ISR;
    VICVectCntl0 = (1 << 5) | 14;

    VICVectAddr1 = (unsigned int)EINT1_ISR;
    VICVectCntl1 = (1 << 5) | 15;

    VICVectAddr2 = (unsigned int)EINT2_ISR;
    VICVectCntl2 = (1 << 5) | 16;

    VICIntEnable |= (1 << 14) | (1 << 15) | (1 << 16);
}
