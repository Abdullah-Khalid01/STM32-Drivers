/************************************************************************
 *	 Date   : Mar 29, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/



#include "STD_TYPES.h"
#include "BIT_MATH.h"


#include "SYSTIC_interface.h"
#include "SYSTIC_private.h"
#include "SYSTIC_config.h"

/* Create Call_Back Global Variable */
#define NULL ((void *)0)
static void (*MSTK_CallBack)(void)=NULL;	

/* Create Interval Mode Variable */

static uint8 MSTK_uint8IntervalMode=0;


void MSYSTICK_voidInit(void)
{
	#if 	CLOCK == AHB
	SET_BIT(SYSTICK -> STK_CTRL, 2); /* Set The Clock Source Bit to Select AHB Clock */
	#elif	CLOCK == AHB_8
	CLR_BIT(SYSTICK -> STK_CTRL, 2); /* Clear The Clock Source Bit to Select AHB/8 Clock */	
	#endif
	
	CLR_BIT(SYSTICK -> STK_CTRL, 1); /* Disable Interrupt From Peripheral */
}

void MSYSTICK_voidStartCounting(void)
{
	SET_BIT(SYSTICK -> STK_CTRL, 0); /* Set The Enable Bit to Start counting */
}

void MSYSTICK_voidStopCounting(void)
{
	CLR_BIT(SYSTICK -> STK_CTRL, 0); /* Clear The Enable Bit to Stop counting */
	//CLR_BIT(SYSTICK -> STK_CTRL, 1); /* Disable Interrupt From Peripheral */
	
	SYSTICK -> STK_LOAD=0;			 /* Re-Initialize The Timer */
	SYSTICK -> STK_VAL=0;
	
}

void MSYSTICK_voidSetBusyWait(uint32 Copy_uint32Ticks)
{
	uint8 Local_uint8ClearFlag = GET_BIT(SYSTICK -> STK_CTRL, 16);
	/* Disable Interrupt From Peripheral */
	CLR_BIT(SYSTICK -> STK_CTRL, 1); 
	
	/* Load Required Ticks Value */
	SYSTICK -> STK_LOAD = Copy_uint32Ticks;
	
	/* Start Timer */
	MSYSTICK_voidStartCounting();

	/* Wait Till Counting Finish */
	while(!(GET_BIT(SYSTICK -> STK_CTRL,16)));
	
	/* Stop Timer */
	MSYSTICK_voidStopCounting();
	
}

void MSYSTICK_voidSetIntervalSingle(uint32 Copy_uint32Ticks, void (* Copy_ptr)(void))
{
	/*Re-Initialize Systic */
	MSYSTICK_voidStopCounting();
	/* Enable Interrupt */
	SET_BIT(SYSTICK -> STK_CTRL, 1);
	
	/* Load Required Ticks Value */
	SYSTICK -> STK_LOAD = Copy_uint32Ticks;
	
	/* Assign The Function Address To The Global CallBack Variable */
	MSTK_CallBack = Copy_ptr;
	
	/* Change Mode to Single */
	MSTK_uint8IntervalMode = MSTK_SINGLE_INTERVAL;
	
	/* Start Timer */
	MSYSTICK_voidStartCounting();
}

void MSYSTICK_voidSetIntervalPeriodic(uint32 Copy_uint32Ticks, void (* Copy_ptr)(void))
{
	/* Enable Interrupt */
	SET_BIT(SYSTICK -> STK_CTRL, 1);
	
	/* Load Required Ticks Value */
	SYSTICK -> STK_LOAD = Copy_uint32Ticks;
	
	/* Assign The Function Address To The Global CallBack Variable */
	MSTK_CallBack = Copy_ptr;
	
	/* Change Mode to Periodic */
	MSTK_uint8IntervalMode = MSTK_PERIOD_INTERVAL;
	
	/* Start Timer */
	MSYSTICK_voidStartCounting();
}

uint32 MSYSTICK_uint32GetElapsedTime(void)
{
	uint32 Local_uint32ElapsedTicks = 0;
	
	Local_uint32ElapsedTicks = (SYSTICK -> STK_LOAD) - (SYSTICK -> STK_VAL);
	
	return Local_uint32ElapsedTicks;
}

uint32 MSYSTICK_uint32GetRemainingTime(void)
{
	uint32 Local_uint32RemainingTicks = 0;
	
	Local_uint32RemainingTicks = SYSTICK -> STK_VAL;
	
	return Local_uint32RemainingTicks;
}
void SysTick_Handler(void)
{	
	/* Create Variable to Read Interrupt Flag and Clear It */
	uint8 Local_uint8ClearFlag=0;
	/* If Single Mode Activiated Stop The Timer */
	if(MSTK_uint8IntervalMode == MSTK_SINGLE_INTERVAL)
	{
		MSYSTICK_voidStopCounting();
	}
	/* Execute the CallBack Function */
	
	MSTK_CallBack();
	
	/* Clear The Interrupt Flag */
	
	Local_uint8ClearFlag = GET_BIT(SYSTICK -> STK_CTRL, 16);
	
	
	
}
