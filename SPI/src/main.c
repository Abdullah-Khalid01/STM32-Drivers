/*
 * main.c
 *
 *  Created on: Jul 15, 2022
 *  Author: Abdullah
 */
#include "MACROS.h"

#include "TYPES.h"

#include "RCC_INTERFACE.h"
#include "GPIO_INTERFACE.h"
#include "SPI_INTERFACE.h"

void main(void)
{
	MRCC_VidInit();
	MRCC_VidEnablePeripheralClock(APB2_BUS,GPIOA_RCC);
	MRCC_VidEnablePeripheralClock(APB2_BUS,SPI1_RCC);

	MGPIO_VidSetPinDirection(GPIOA,PIN7,OUTPUT_SPEED_10MHZ_PP);
	MGPIO_VidSetPinDirection(GPIOA,PIN5,OUTPUT_SPEED_10MHZ_PP);
	MGPIO_VidSetPinDirection(GPIOA,PIN6,INPUT_FLOATING);
	MGPIO_VidSetPinDirection(GPIOA,PIN4,OUTPUT_SPEED_10MHZ_PP);

	//MGPIO_voidSetPinValue(GPIOA , PIN0 ,HIGH);

		/*Test */

	MGPIO_VidSetPinDirection(GPIOA , PIN1 , INPUT_PULLUP_PULLDOWN);
	MGPIO_VidSetPinValue(GPIOA , PIN1 , HIGH);
		MGPIO_VidSetPinDirection(GPIOA , PIN2 , OUTPUT_SPEED_10MHZ_PP);

		MSPI_VidInit();

		u8 Data=5;

	while(1)
	{

		if(MGPIO_u8GetPinValue(GPIOA, PIN1)==0)
				{
					while(MGPIO_u8GetPinValue(GPIOA, PIN1)==0);
					Data=MSPI1_VidSendDataU8(2);
				}
				if(Data == 1)
				{
				    MGPIO_voidTogglePin(GPIOA , 2);
					Data=50;
				}
			}

	}

