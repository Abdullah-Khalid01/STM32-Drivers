/*
 * main.c
 *
 *  Created on: Mar 29, 2022
 *      Author: Abdullah
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "NVIC_interface.h"
#include "SYSTIC_interface.h"



void main(void)
{
	/* Initialize RCC */
	RCC_voidInitSysClock();
	/* Enable Clock For GPIOA */
	RCC_voidEnableClock(RCC_APB2,2);
	/* Set PIN0 - PIN7 in PortA as Output */
	MGPIO_voidSetPinDirection(GPIOA , PIN0 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN1 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN2 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN3 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN4 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN5 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN6 , OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA , PIN7 , OUTPUT_SPEED_10MHZ_PP);
	/* Initialize SYSTICK */
	MSYSTICK_voidInit();
	/* Determine Delay Value */
	MSYSTICK_voidSetDelay(200);
	/* Start SYSTICK */
	MSYSTICK_voidStartCounting();
	while(1)
	{

	}
}

void SysTick_Handler(void)
{
	static uint8 i=0;
	static uint8 flag=0;
	static sint8 mid_a=3;
	static uint8 mid_b=4;
	static uint8 scenario=0;
			if(scenario<64)
			{
				if(i<=7 && flag==0)
								{
									MGPIO_voidTogglePin(GPIOA , i);
									i++;
								}
								else if (i==8 || (i<=7 && i>=0))
								{
									flag=1;
									i-=1;
									MGPIO_voidTogglePin(GPIOA , i);
								}
								if(i==0)
								{
									flag=0;
								}
			}
			if(scenario>=64 && scenario<96)
			{
				MGPIO_voidTogglePin(GPIOA , mid_a--);
				MGPIO_voidTogglePin(GPIOA , mid_b++);

			}
			scenario++;
			if(mid_a<0 && mid_b>7)
			{
				mid_a=3;
				mid_b=4;
			}
			if(scenario>=96 && scenario<112)
			{
				MSYSTICK_voidStopCounting();
				MSYSTICK_voidSetDelay(500);
				MSYSTICK_voidStartCounting();
				MGPIO_voidTogglePin(GPIOA ,0);
				MGPIO_voidTogglePin(GPIOA ,1);
				MGPIO_voidTogglePin(GPIOA ,2);
				MGPIO_voidTogglePin(GPIOA ,3);
				MGPIO_voidTogglePin(GPIOA ,4);
				MGPIO_voidTogglePin(GPIOA ,5);
				MGPIO_voidTogglePin(GPIOA ,6);
				MGPIO_voidTogglePin(GPIOA ,7);
			}






			if(scenario==112)
			{
				scenario=0;
				MSYSTICK_voidStopCounting();
				MSYSTICK_voidSetDelay(200);
				MSYSTICK_voidStartCounting();
			}




}

