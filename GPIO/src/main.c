/*
 * main.c
 *
 *  Created on: Mar 19, 2022
 *      Author: Abdullah
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "RCC_private.h"
#include "RCC_config.h"
#include "GPIO_interface.h"
#include "GPIO_private.h"
#include "GPIO_config.h"

void main(void)
{
		/* Initialize RCC Peripheral With HSE Clock */
		RCC_voidInitSysClock();
		/* Enable RCC FOR GPIOA */
		RCC_voidEnableClock(RCC_APB2 , 2);

		/* Enable RCC FOR GPIOB */
		RCC_voidEnableClock(RCC_APB2 , 3);

		/* Enable RCC FOR GPIOC */
		RCC_voidEnableClock(RCC_APB2 , 4);

		MGPIO_voidSetPinDirection(GPIOA,PIN0,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN1,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN2,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN3,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN4,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN5,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN6,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN7,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN8,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN9,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN10,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN11,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN12,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN13,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN14,OUTPUT_SPEED_10MHZ_PP);
		MGPIO_voidSetPinDirection(GPIOA,PIN15,OUTPUT_SPEED_10MHZ_PP);
		while(1)
		{
			/*MGPIO_voidSetPinValue(GPIOA,PIN0,GPIO_HIGH);
			MGPIO_voidSetPinValue(GPIOB,PIN1,GPIO_HIGH);
					for(uint16 i=0; i<500; i++)
							{
								for(uint16 j=0; j<500; j++)
								{
									asm("NOP");
								}
							}
			MGPIO_voidSetPinValue(GPIOA,PIN0,GPIO_LOW);
			MGPIO_voidSetPinValue(GPIOB,PIN1,GPIO_LOW);
			for(uint16 i=0; i<500; i++)
										{
											for(uint16 j=0; j<500; j++)
											{
												asm("NOP");
											}
										}*/
			MGPIO_voidWritePortValue(GPIOA,0x000000C4,SET_BITS);
			for(uint16 i=0; i<500; i++)
										{
											for(uint16 j=0; j<500; j++)
											{
												asm("NOP");
											}
										}
			MGPIO_voidWritePortValue(GPIOA,0x00000000,WRITE_VALUE);
			for(uint16 i=0; i<500; i++)
													{
														for(uint16 j=0; j<500; j++)
														{
															asm("NOP");
														}
													}

		}
}
