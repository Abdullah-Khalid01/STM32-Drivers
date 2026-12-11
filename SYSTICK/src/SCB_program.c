/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#include "STD_TYPES.h"
#include "BIT_MATH.h"


#include "SCB_interface.h"
#include "SCB_private.h"
#include "SCB_config.h"



void MSCB_voidDetermineGroupSub(uint32 Copy_uint32GruopSubNumber)
{
	CLR_BIT(SCB_AIRCR,8);
	CLR_BIT(SCB_AIRCR,9);
	CLR_BIT(SCB_AIRCR,10);
	SCB_AIRCR |= Copy_uint32GruopSubNumber;
}
