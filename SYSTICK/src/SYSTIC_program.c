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



void MSYSTICK_voidInit(void)
{
	#if   	CLOCK == AHB 
	SET_BIT(SYSTIC_t -> STK_CTRL , 2);
	
	#elif 	CLOCK == AHB_8
	CLR_BIT(SYSTIC -> STK_CTRL , 2);
	
	#endif
	
	#if 	EXCEPTION_STATE == ON
	SET_BIT(SYSTIC -> STK_CTRL , 1);
	
	#elif	EXCEPTION_STATE == OFF 
	CLR_BIT(SYSTIC -> STK_CTRL , 1);
	
	#endif
	
	SYSTIC -> STK_LOAD=0;
}

void MSYSTICK_voidStartCounting(void)
{
	SET_BIT(SYSTIC -> STK_CTRL , 0);
}

void MSYSTICK_voidStopCounting(void)
{
	CLR_BIT(SYSTIC -> STK_CTRL , 0);

}

void MSYSTICK_voidSetDelay(uint16 Copy_uint16Delay_ms)
{
	/* Calculate Tick Time in micro Seconds */
	
	uint8 Local_uint8TickTime = (1000000 / CLOCK );
	
	/*Calculate Ticks Required */
	
	uint32 Local_uint32TicksNumber =((Copy_uint16Delay_ms / Local_uint8TickTime)	* 1000);
	
	/* Assign Ticks Number To Load Register */
	
	SYSTIC -> STK_LOAD = Local_uint32TicksNumber;
	
}
