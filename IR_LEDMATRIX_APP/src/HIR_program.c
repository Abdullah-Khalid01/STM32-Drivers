/************************************************************/
/* Author		: Abdullah Khalid							*/
/* Date			: 18 May 2022							    */
/* Version		: V01										*/
/************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "GPIO_interface.h"
#include "SYSTIC_interface.h"
#include "HIR_interface.h"
#include "HIR_private.h"
#include "HIR_config.h"

volatile uint32 u32FrameData[50] = {0};
volatile uint8 u8StartFlag=0;
volatile uint8 u8EdgeCounter=0;

volatile uint8 u8Data=0;


void HIR_voidInit(void)
{
	MGPIO_voidSetPinDirection(IR_OUTPIN_PORT_PIN ,INPUT_FLOATING); 	   /* Input A0 Floating		*/

}

void HIR_voidGetFrame(void)
{
	if(u8StartFlag==0)
	{
		/* Start Timer */
		MSYSTICK_voidSetIntervalSingle(500000,HIR_voidDetermineButton);
		u8StartFlag = 1;
	}
	else
	{
		u32FrameData[u8EdgeCounter] = MSYSTICK_uint32GetElapsedTime();
		MSYSTICK_voidSetIntervalSingle(500000,HIR_voidDetermineButton);
		u8EdgeCounter++;
	}
}

void HIR_voidDetermineButton(void)
{
	u8Data = 0;
	uint8 i=0;
	if((u32FrameData[0] >= 10000) && (u32FrameData[0] <= 14000))
	{
	for(i=0;i<8;i++)
	{
		if( (u32FrameData[i+17] >= 2000) && (u32FrameData[i+17] <=2300))
		{
			SET_BIT(u8Data,i);
		}
		else
		{
			CLR_BIT(u8Data,i);
		}
	}

	}
	else
	{

	}

	u8StartFlag=0;
	u32FrameData[0]=0;
	u8EdgeCounter=0;
}
