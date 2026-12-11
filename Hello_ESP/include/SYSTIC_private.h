/************************************************************************
 *	 Date   : Mar 29, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#ifndef SYSTIC_PRIVATE_H
#define SYSTIC_PRIVATE_H

#define 	AHB						1
#define 	AHB_8					3

#define     MSTK_SINGLE_INTERVAL    2
#define     MSTK_PERIOD_INTERVAL    4




typedef struct
{
	volatile uint32 STK_CTRL;
	volatile uint32 STK_LOAD;
	volatile uint32 STK_VAL;
	volatile uint32 STK_CALIB;
}SYSTIC_t;

#define	SYSTICK ((volatile SYSTIC_t*)0xE000E010)


#endif