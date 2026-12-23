
#include <LPC21xx.H>
#include "header_nodeB.h"

CAN1 r1;

unsigned int temp;
unsigned int speed;
unsigned int fuel;

volatile unsigned int flag1;
volatile unsigned int flag2;
volatile unsigned int flag3;

int main(void)
{
    can1_init();

    uart0_init(9600);

    /* Configure output LEDs */
    IODIR0 |= (1 << 14) | (1 << 15) | (1 << 16);

    IOSET0 = (1 << 14) | (1 << 15) | (1 << 16);

    uart0_tx_string("Instrument Cluster Node B Started\r\n");

    while (1)
    {
        can1_rx(&r1);

        if (r1.id == 0x100 && r1.rtr == 0)
        {
            /* Extract received values */
            temp = r1.byteA & 0xFF;

            speed = (r1.byteA >> 8) & 0xFF;

            fuel = (r1.byteA >> 16) & 0xFF;

            flag1 = r1.byteB & 0xFF;

            flag2 = (r1.byteB >> 8) & 0xFF;

            flag3 = (r1.byteB >> 16) & 0xFF;

            /* Display temperature */
            uart0_tx_string("\r\nTemperature: ");
            uart0_tx_integer(temp);
            uart0_tx_string(" C\r\n");

            /* Display speed */
            uart0_tx_string("Speed: ");
            uart0_tx_integer(speed);
            uart0_tx_string(" kmph\r\n");

            /* Display fuel */
            uart0_tx_string("Fuel: ");
            uart0_tx_integer(fuel);
            uart0_tx_string(" %\r\n");

            /* Headlight status */
            if (flag1 == 1)
            {
                IOCLR0 = (1 << 14);
                uart0_tx_string("Headlight: ON\r\n");
            }
            else
            {
                IOSET0 = (1 << 14);
                uart0_tx_string("Headlight: OFF\r\n");
            }

            /* Indicator status */
            if (flag2 == 1)
            {
                IOCLR0 = (1 << 15);
                uart0_tx_string("Indicator: ON\r\n");
            }
            else
            {
                IOSET0 = (1 << 15);
                uart0_tx_string("Indicator: OFF\r\n");
            }

            /* Central lock status */
            if (flag3 == 1)
            {
                IOCLR0 = (1 << 16);
                uart0_tx_string("Central Lock: ON\r\n");
            }
            else
            {
                IOSET0 = (1 << 16);
                uart0_tx_string("Central Lock: OFF\r\n");
            }
        }
    }
}
