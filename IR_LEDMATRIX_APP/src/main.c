/*
 * main.c
 *
 *  Created on: May 18, 2022
 *      Author: Abdullah
 */


#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "NVIC_interface.h"
#include "EXTI_interface.h"
#include "SYSTIC_interface.h"
#include "LEDMRX_interface.h"
#include "HIR_interface.h"

uint8 Name2_space[35] = {124, 18, 18, 18, 124, 0, 124, 84, 84, 56, 0, 0, 124, 68, 56, 0, 124, 64, 124, 0, 124, 64, 0, 124, 64, 0, 124, 18, 18, 124,0,0,0,0,0};

extern uint8* uin8Data;
extern uint8  u8ArrayLength;
extern uint32  u32Speed;

extern volatile uint8 u8Data;

void main(void)
{
	/* Initialize RCC */
	RCC_voidInitSysClock();
	/* Enable Clock For GPIOA & GPIOB */
	RCC_voidEnableClock(RCC_APB2,2);
	RCC_voidEnableClock(RCC_APB2,3);
	/* Assign a function to callback function of EXTI0 */
	MEXTI_voidSetCallBack(HIR_voidGetFrame);
	/* Initialize EXTI0 */
	MEXTI_voidInit();
	/* Enable Interrupt for EXTI0 */
	MNVIC_voidEnableInterrupt(EXTI0_ID);
	MEXTI_voidEnableEXTI(0);

	/* Initialize Systick */
	MSYSTICK_voidInit();
	/* Initialize LED Matrix */
	HLEDMRX_voidInit();
	/* Initialize IR */
	HIR_voidInit();

	MGPIO_voidSetPinDirection(GPIOA, PIN1 , OUTPUT_SPEED_2MHZ_PP); /* A1 Output PP "RED" */
	MGPIO_voidSetPinDirection(GPIOA, PIN2 , OUTPUT_SPEED_2MHZ_PP); /* A2 Output PP "GREEN" */
	MGPIO_voidSetPinDirection(GPIOA, PIN3 , OUTPUT_SPEED_2MHZ_PP); /* A3 Output PP "BLUE" */

	u8ArrayLength=35;
	uin8Data = Name2_space;
	while(1)
	{
		switch(u8Data)
		{
		case PAUSE_PLAY_BUTTON:
				HLEDMRX_voidDisplaySentence();
				u8Data=0;
			break;

		case POWER_BUTTON:
			HLEDMRX_voidDisplay(uin8Data);
			//u8Data=0;
			break;

		case NINE_BUTTON:
			u32Speed = 20000;
			HLEDMRX_voidDisplaySentence();
			u8Data=0;
			break;

		case SEVEN_BUTTON:
			 u32Speed = 50000;
			 HLEDMRX_voidDisplaySentence();
			 u8Data=0;
			 break;

		case ONE_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN1,GPIO_HIGH);
			break;
		case TWO_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN1,GPIO_LOW);
			break;
		case THREE_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN2,GPIO_HIGH);
			break;
		case FOUR_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN2,GPIO_LOW);
			break;
		case FIVE_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN3,GPIO_HIGH);
			break;
		case SIX_BUTTON:
			MGPIO_voidSetPinValue(GPIOA,PIN3,GPIO_LOW);
			break;
		}
	}


}

