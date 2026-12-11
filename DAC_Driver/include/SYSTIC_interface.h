/************************************************************************
 *	 Date   : Mar 29, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/



#ifndef SYSTIC_INTERFACE_H
#define	SYSTIC_INTERFACE_H

void MSYSTICK_voidInit(void);

void MSYSTICK_voidStartCounting(void);

void MSYSTICK_voidStopCounting(void);

void MSYSTICK_voidSetBusyWait(uint32 Copy_uint32Ticks);

void MSYSTICK_voidSetIntervalSingle(uint32 Copy_uint32Ticks, void (* Copy_ptr)(void));

void MSYSTICK_voidSetIntervalPeriodic(uint32 Copy_uint32Ticks, void (* Copy_ptr)(void));

uint32 MSYSTICK_uint32GetElapsedTime(void);

uint32 MSYSTICK_uint32GetRemainingTime(void);




#endif