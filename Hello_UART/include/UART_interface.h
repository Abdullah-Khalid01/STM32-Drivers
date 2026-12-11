/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 17 JUL 2022                      */
/********************************************/


#ifndef UART_INTERFACE_H
#define UART_INTERFACE_H

void MUART_voidInit(void);

void MUART_voidTransmitSynch(uint8 arr[]);

uint8* MUART_u8ReceiveString(void);

uint8 MUART_u8Receive(void);

#endif
