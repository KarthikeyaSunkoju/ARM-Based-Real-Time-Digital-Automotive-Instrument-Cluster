
#include <LPC21xx.H>
#include "header_nodeB.h"

#define RBS ((C1GSR >> 0) & 1)

void can1_init(void)
{
    PINSEL1 |= (1 << 18);

    VPBDIV = 1;

    C1MOD = 1;

    AFMR = 0x02;

    C1BTR = 0x001C001D;

    C1MOD = 0;
}

void can1_rx(CAN1 *ptr)
{
    while (RBS == 0);

    ptr->id = C1RID;

    ptr->dlc = (C1RFS >> 16) & 0x0F;

    ptr->rtr = (C1RFS >> 30) & 1;

    if (ptr->rtr == 0)
    {
        ptr->byteA = C1RDA;
        ptr->byteB = C1RDB;
    }

    C1CMR = (1 << 2);
}
