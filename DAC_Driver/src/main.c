/*
 * main.c
 *
 *  Created on: Jul 6, 2022
 *      Author: Abdullah
 */


#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "SYSTIC_interface.h"

#include "HDAC_interface.h"


void main(void)
{
	/* Initialize RCC */
	RCC_voidInitSysClock();
	/* Enable Clock for PORTA */
	RCC_voidEnableClock(RCC_APB2,GPIOA_BUS);
	/* Initialize DAC */
	HDAC_voidInitDAC();
	/* Initialize Systick with 1MHZ Clock */
	MSYSTICK_voidInit();
	/* Set periodic systick interrupt at 125 us (The time required to process one] sample) */
	MSYSTICK_voidSetIntervalPeriodic(125,HDAC_voidSetDACValue);
	while(1)
	{

	}
}
