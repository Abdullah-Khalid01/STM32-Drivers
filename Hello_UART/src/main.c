/*
 * main.c
 *
 *  Created on: Jul 17, 2022
 *      Author: Abdullah
 */


#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "UART_interface.h"


void main(void)
{
	/* Init RCC */
	RCC_voidInitSysClock();
	/* Enable Clock For GPIOA & UART1 */
	RCC_voidEnableClock(RCC_APB2,GPIOA_BUS);
	RCC_voidEnableClock(RCC_APB2,14);

	/* Set TX and Rx Directions */
	MGPIO_voidSetPinDirection(GPIOA, PIN9 ,OUTPUT_SPEED_2MHZ_AFPP); /* TX */
	MGPIO_voidSetPinDirection(GPIOA, PIN10 ,INPUT_FLOATING);		/* RX */

	/* Set Direction For Pin 0 To power Led */

	MGPIO_voidSetPinDirection(GPIOA, PIN0 ,OUTPUT_SPEED_10MHZ_PP);
	/* Init UART1 */
	MUART_voidInit();

	uint8* Received_Data;
	MUART_voidTransmitSynch("Hello");
	while(1)
	{

		Received_Data = MUART_u8ReceiveString();
		if(strcmp("on",Received_Data)==0)
		{
			MGPIO_voidSetPinValue(GPIOA,PIN0,GPIO_HIGH);
			MUART_voidTransmitSynch("Led On");
		}
		else
		{
			MGPIO_voidSetPinValue(GPIOA,PIN0,GPIO_LOW);
		}

	}
}
