/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 17 JUL 2022                      */
/********************************************/

#ifndef UART_PRIVATE_H
#define UART_PRIVATE_H

typedef struct
{
	volatile uint32 SR;
	volatile uint32 DR;
	volatile uint32 BRR;
	volatile uint32 CR1;
	volatile uint32 CR2;
	volatile uint32 CR3;
	volatile uint32 GTPR;
}UART_Registers;

#define UART1	((volatile UART_Registers*)0x40013800)


#endif
