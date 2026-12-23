
#ifndef HEADER_NODEB_H
#define HEADER_NODEB_H

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

/* UART0 functions */
void uart0_init(u32 baud);
void uart0_tx(u8 data);
u8 uart0_rx(void);
void uart0_tx_string(char *ptr);
void uart0_tx_integer(s32 num);
void uart0_tx_float(float num);

/* CAN1 message structure */
typedef struct CAN1_MSG
{
    u32 id;
    u32 byteA;
    u32 byteB;
    u8 rtr;
    u8 dlc;
    u8 ff;
} CAN1;

/* CAN1 functions */
void can1_init(void);
void can1_rx(CAN1 *ptr);

#endif
