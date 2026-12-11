/************************************************************************
 *	 Date   : Mar 12, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "NVIC_interface.h"
#include "NVIC_private.h"
#include "NVIC_config.h"


void MNVIC_voidEnableInterrupt(uint8 Copy_uint8IntNumber)
{
	if (Copy_uint8IntNumber <=31)
	{
		NVIC_ISER0 = (1 << Copy_uint8IntNumber);
	}
	else if(Copy_uint8IntNumber <=59)
	{
		Copy_uint8IntNumber -= 32; /* Bits from 32 to 59 are represented in ISER1 from 0 to 27 */
		NVIC_ISER1 = (1 << Copy_uint8IntNumber);
	}
	else
	{
		/* Return Error */
	}
}

void MNVIC_voidDisableInterrupt(uint8 Copy_uint8IntNumber)
{
	if (Copy_uint8IntNumber <=31)
	{
		NVIC_ICER0 = (1 << Copy_uint8IntNumber);
	}
	else if(Copy_uint8IntNumber <=59)
	{
		Copy_uint8IntNumber -= 32; /* Bits from 32 to 59 are represented in ISER1 from 0 to 27 */
		NVIC_ICER1 = (1 << Copy_uint8IntNumber);
	}
	else
	{
		/* Return Error */
	}
}

void MNVIC_voidSetPendingFlag(uint8 Copy_uint8IntNumber)
{
	if (Copy_uint8IntNumber <=31)
			{
				NVIC_ISPR0 = (1 << Copy_uint8IntNumber);
			}
			else if(Copy_uint8IntNumber <=59)
			{
				Copy_uint8IntNumber -= 32; /* Bits from 32 to 59 are represented in ISER1 from 0 to 27 */
				NVIC_ISPR1 = (1 << Copy_uint8IntNumber);
			}
			else
			{
				/* Return Error */
			}
}

void MNVIC_voidClearPendingFlag(uint8 Copy_uint8IntNumber)
{
	if (Copy_uint8IntNumber <=31)
			{
				NVIC_ICPR0 = (1 << Copy_uint8IntNumber);
			}
			else if(Copy_uint8IntNumber <=59)
			{
				Copy_uint8IntNumber -= 32; /* Bits from 32 to 59 are represented in ISER1 from 0 to 27 */
				NVIC_ICPR1 = (1 << Copy_uint8IntNumber);
			}
			else
			{
				/* Return Error */
			}
}

uint8 MNVIC_uint8GetActiveFlag(uint8 Copy_uint8IntNumber)
{
	uint8 Local_uint8Result ;
	if (Copy_uint8IntNumber <=31)
			{
				Local_uint8Result = GET_BIT(NVIC_IABR0,Copy_uint8IntNumber);
			}
			else if(Copy_uint8IntNumber <=59)
			{
				Copy_uint8IntNumber -= 32; /* Bits from 32 to 59 are represented in ISER1 from 0 to 27 */
				Local_uint8Result = GET_BIT(NVIC_IABR1,Copy_uint8IntNumber);
			}
			else
			{
				/* Return Error */
			}

			return Local_uint8Result;
}

void MNVIC_voidSetPriority(sint8 copy_sint8InterruptID, uint8 copy_uint8GroupPriority, uint8 copy_uint8SubPriority, uint32 copy_uint32GroupNumber)
{
	uint8 Local_uint8Priority = copy_uint8SubPriority | (copy_uint8GroupPriority << ((copy_uint32GroupNumber - 0x05FA0300) / 256));
	
	/* Core Peripheral */
		
	/* External Peripheral */
	if(copy_sint8InterruptID >= 0)
	{
		NVIC_IPR[copy_sint8InterruptID] = (Local_uint8Priority << 4);
	}
}
