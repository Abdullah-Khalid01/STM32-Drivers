/************************************************************************
 *	 Date   : Mar 29, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#ifndef SYSTIC_PRIVATE_H
#define SYSTIC_PRIVATE_H

#define 	ON 		0
#define		OFF		1





typedef struct
{
	uint32 STK_CTRL;
	uint32 STK_LOAD;
	uint32 STK_VAL;
	volatile uint32 STK_CALIB;
}SYSTIC_t;

#define		SYSTIC		 ((volatile SYSTIC_t*)0xE000E010)


#endif
