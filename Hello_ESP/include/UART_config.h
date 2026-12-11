/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 17 JUL 2022                      */
/********************************************/


#ifndef UART_CONFIG_H
#define UART_CONFIG_H

#define BAUD_RATE								115200

#define SYSTEM_CLOCK							8000000

/* (ENABLE or DISABLE) */
#define TX_STATES								ENABLE

/* (ENABLE or DISABLE) */
#define RX_STATES								ENABLE

/* (ENABLE or DISABLE) */
#define UART_STATES								ENABLE

/* ( _8BITS or _9BITS) */
#define WORD_LENGTH								_8BITS

/* (ENABLE or DISABLE) */
#define PARITY_STATE							DISABLE

/* EVEN or ODD */
#define PARITY_MODE								EVEN

/* (ENABLE or DISABLE) */
#define PARITY_ERROR_INTERRUPT					DISABLE

/* (ENABLE or DISABLE) */
#define TRANS_COMPLETED_INTERRUPT				DISABLE

/* (ENABLE or DISABLE) */
#define TRANS_DATA_REG_EMPTY_INTERRUPT			DISABLE

/* (ENABLE or DISABLE) */
#define RECEIVED_DATA_INTERRUPT					ENABLE

/* (ENABLE or DISABLE) */
#define IDLE_LINE_DETECT_INTERRUPT				DSIABLE

/* Select (ONE_BIT or HALF_BIT or ONE_HALF_BIT or TWO_BITS) */
#define STOP_BITS_NUM							ONE_BIT

/* (ENABLE or DISABLE) */
#define	CLOCK									DSIABLE

/* Polarity Mode ( IDLE_LOW or IDLE_HIGH ) */
#define CLOCK_POLARITY							IDLE_LOW

/* Phase Mode ( WRITE_FIRST or READ_FIRST ) */
#define CLOCK_PHASE								READ_FIRST


#define _8BITS									8
#define _9BITS									9

#define	ENABLE									0
#define DISABLE									1

#define EVEN									2
#define ODD										3

#define HALF_BIT								4
#define ONE_BIT									5
#define ONE_HALF_BIT							6
#define TWO_BITS								7

#define IDLE_LOW								10
#define IDLE_HIGH								11

#define WRITE_FIRST								12
#define READ_FIRST								13

#endif
