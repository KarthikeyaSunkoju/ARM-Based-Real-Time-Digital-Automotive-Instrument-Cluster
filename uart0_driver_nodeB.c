
#include <LPC21xx.H>
#include "header_nodeB.h"
#include <stdio.h>

#define THRE ((U0LSR >> 5) & 1)
#define RDR  (U0LSR & 1)

void uart0_init(unsigned int baud)
{
    unsigned int pclk;
    unsigned int result;

    int a[] = {15, 60, 30, 15, 15};

    pclk = a[VPBDIV] * 1000000;
    result = pclk / (16 * baud);

    PINSEL0 |= 0x05;

    U0LCR = 0x83;
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;
    U0LCR = 0x03;
}

void uart0_tx(unsigned char data)
{
    while (THRE == 0);

    U0THR = data;
}

void uart0_tx_string(char *ptr)
{
    while (*ptr)
    {
        uart0_tx(*ptr);
        ptr++;
    }
}

unsigned char uart0_rx(void)
{
    while (RDR == 0);

    return U0RBR;
}

void uart0_tx_integer(int num)
{
    char arr[12];

    sprintf(arr, "%d", num);
    uart0_tx_string(arr);
}

void uart0_tx_float(float num)
{
    char arr[16];

    sprintf(arr, "%.1f", num);
    uart0_tx_string(arr);
}
