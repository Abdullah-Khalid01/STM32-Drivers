/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 7 JUL 2022                       */
/********************************************/

#ifndef DMA_CONFIG_H
#define DMA_CONFIG_H

#define CHANNEL1_ID 									ENABLE

#define CHANNEL1_MODE									MEM2MEM
#define CHANNEL1_PRIORITY								VERY_HIGH
#define CHANNEL1_MEMORY_SIZE							_32BITS
#define CHANNEL1_PERIPHERAL_SIZE						_32BITS
#define CHANNEL1_CIRCULAR_MODE							DISABLE
#define CHANNEL1_PINC_STATE								ENABLE
#define CHANNEL1_MINC_STATE								ENABLE
//#define	CHANNEL1_DIRECTION								READ_MEMORY
#define CHANNEL1_TRANSFER_COMPLETE_INTERRUPT			ENABLE
#define CHANNEL1_HALF_TRANSFER_COMPLETE_INTERRUPT		DISABLE
#define CHANNEL1_ERROR_INTERRUPT						DISABLE



#define ENABLE				1
#define DISABLE				0

#define MEM2MEM				0
#define MEM2PER				1
#define PER2MEM				2

#define LOW					0
#define MEDIUM				1
#define HIGH				2
#define VERY_HIGH			3

#define _8BITS				0
#define _16BITS				1
#define _32BITS				2

#define READ_MEMORY			0
#define READ_PERIPHERAL		1


#endif
