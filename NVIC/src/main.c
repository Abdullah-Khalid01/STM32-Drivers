/*
 * main.c
 *
 *  Created on: Mar 27, 2022
 *      Author: Abdullah
 */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "NVIC_interface.h"
#include "SCB_interface.h"
#include "AFIO_interface.h"
#include "EXTI_interface.h"

void main(void)
{
	/* RCC Initialize */
	RCC_voidInitSysClock();

	/* Enable Clock For GPIOA */
	RCC_voidEnableClock(RCC_APB2,2);

	/* Set Pin2 on Port A as Output */
	MGPIO_voidSetPinDirection(GPIOA,PIN2,OUTPUT_SPEED_10MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN3,OUTPUT_SPEED_10MHZ_PP);

	/* Set Pin0 on Port A as Input */
	MGPIO_voidSetPinDirection(GPIOA,PIN0,INPUT_PULL_UP_DOWN);
	MGPIO_voidSetPinDirection(GPIOA,PIN1,INPUT_PULL_UP_DOWN);

	/* All Bits Represent Sub Priority No Groups */
	MSCB_voidDetermineGroupSub(MNVIC_GROUP_1_SUB_3);

	/* Assign Priority Values */
	MNVIC_voidSetPriority(EXTI0_ID,1,1,GROUP6);
	MNVIC_voidSetPriority(EXTI1_ID,1,0,GROUP6);

	/* Enable Interrupt EXTI0 */
	MNVIC_voidEnableInterrupt(EXTI0_ID);
	MNVIC_voidEnableInterrupt(EXTI1_ID);

	/* EXTI Initialize Rising Edge + Line0 */
	MEXTI_voidInit();
	MEXTI_voidSetSignalLatch(EXTI1,RISING);

	/* EXTI0 Enable */
	MEXTI_voidEnableEXTI(EXTI0);
	MEXTI_voidEnableEXTI(EXTI1);

	/* Select Port Line */
	MAFIO_voidSetEXTIConfiguration(EXTI0,EXTI_PORTA);
	MAFIO_voidSetEXTIConfiguration(EXTI1,EXTI_PORTA);

	while(1)
	{
		asm("NOP");
	}
}


void EXTI0_IRQHandler(void)
{
	while(MGPIO_voidGetPinValue(GPIOA,PIN0));
		static uint8 flag=0;

		if(flag==0)
		{
			MGPIO_voidSetPinValue(GPIOA,2,GPIO_HIGH);
			flag++;
		}

		else
		{
			MGPIO_voidSetPinValue(GPIOA,2,GPIO_LOW);
			flag=0;
		}
		MEXTI_voidClearInterruptFlag(EXTI0);


}
void EXTI1_IRQHandler(void)
{
	while(MGPIO_voidGetPinValue(GPIOA,PIN1));
		MGPIO_voidTogglePin(GPIOA,PIN3);
		asm("NOP");
		MEXTI_voidClearInterruptFlag(EXTI1);

}
