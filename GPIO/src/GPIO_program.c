/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V02                               */
/* Date   : 24 FEB 2022                      */       
/********************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "GPIO_interface.h"
#include "GPIO_private.h"

void MGPIO_voidWritePortValue(uint8 copy_uint8PORT , uint16 copy_uint16Value, uint8 copy_uint8Operation)
{
	/* The Different Between Two Cases Is Speed ---> BSSR Register Is Faster Than ODR */
	/* Check Operation To Select The Appropriate Register (Case WRITE_VALUE) */
	if(copy_uint8Operation == WRITE_VALUE)
	{
			/* Switch On Ports To Select Appropriate One */
	switch(copy_uint8PORT)
	 {
			/* Write On ODR Register Of Port (A) */
		case GPIOA:
			GPIOA_ODR = copy_uint16Value;
			break;
			/* Write On ODR Register Of Port (B) */
		case GPIOB:
			GPIOB_ODR = copy_uint16Value;
			break;
			/* Write On ODR Register Of Port (C) */
		case GPIOC:
			GPIOC_ODR = copy_uint16Value;
			break;
			/* Default Statement If All Other Statements Are Not True */
		default: break;
	 }
	}
	/* Check Operation To Select The Appropriate Register (Case SET_BITS) */
	else if(copy_uint8Operation == SET_BITS)
	{
			/* Switch On Ports To Select Appropriate One */
		switch(copy_uint8PORT)
			 {
			/* Write On ODR Register Of Port (A) */
				case GPIOA:
					GPIOA_BSR = copy_uint16Value;
					break;
			/* Write On ODR Register Of Port (B) */
				case GPIOB:
					GPIOB_BSR = copy_uint16Value;
					break;
			/* Write On ODR Register Of Port (C) */
				case GPIOC:
					GPIOC_BSR = copy_uint16Value;
					break;
			/* Default Statement If All Other Statements Are Not True */
				default: break;
			 }
	}
}

void MGPIO_voidSetPinDirection(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8MODE)
{
					/* Switch On Ports To Select Appropriate One */
	switch (copy_uint8PORT)
	{
					/* Write On CRL Register Of Port (A) To Select Appropriate Mode */
		case GPIOA:
					/* For Least Significant Bits */
				if(copy_uint8PIN <= 7)
				{
					GPIOA_CRL &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOA_CRL |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
					/* For Most Significant Bits */
				else if(copy_uint8PIN <= 15)
				{
					/* (-8) Because Bit number 8 Is (0) in CRH Register */
					copy_uint8PIN = copy_uint8PIN - 8;
					GPIOA_CRH &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOA_CRH |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				break;
		case GPIOB:
				if(copy_uint8PIN <= 7)
				{
					GPIOB_CRL &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOB_CRL |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				
				else if(copy_uint8PIN <= 15)
				{
					copy_uint8PIN = copy_uint8PIN - 8;
					GPIOB_CRH &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOB_CRH |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				break;
		case GPIOC:
				if(copy_uint8PIN <= 7)
				{
					GPIOC_CRL &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOC_CRL |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				
				else if(copy_uint8PIN <= 15)
				{
					copy_uint8PIN = copy_uint8PIN - 8;
					GPIOC_CRH &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOC_CRH |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				break;
				
				default: break;
	}
}
void MGPIO_voidSetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8Value)
{
					/* Switch On Ports To Select Appropriate One */
	switch (copy_uint8PORT)
	{
		case GPIOA:
					/* If The User Want To Write (1) Use BSSR For Faster Execution */
				if(copy_uint8Value == GPIO_HIGH && copy_uint8PIN <=15)
				{

					GPIOA_BSR = (1 << copy_uint8PIN);
				}
					/* If The User Want To Write (0) Use BRR For Faster Execution */
				else if(copy_uint8Value == GPIO_LOW && copy_uint8PIN <=15)
				{
					GPIOA_BRR = (1 << copy_uint8PIN );

				}
				break;
		case GPIOB:
				if(copy_uint8Value == GPIO_HIGH && copy_uint8PIN <=15)
				{
					GPIOB_BSR = (1 << copy_uint8PIN);
				}
				else if(copy_uint8Value == GPIO_LOW && copy_uint8PIN <=15)
				{
					GPIOB_BRR = (1 << copy_uint8PIN );
				}
				break;
		case GPIOC:
				if(copy_uint8Value == GPIO_HIGH && copy_uint8PIN <=15)
				{
					GPIOC_BSR = (1 << copy_uint8PIN);
				}
				else if(copy_uint8Value == GPIO_LOW && copy_uint8PIN <=15)
				{
					GPIOC_BRR = (1 << copy_uint8PIN );
				}
				break;	
				
				default: break;
	}			
}

uint8 MGPIO_voidGetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN)
{
				/* Define Variable To Carry The Required Bit Value */
	uint8 LOC_uint8Result=0;
				/* Switch On Ports To Select Appropriate One */
	switch(copy_uint8PORT)
	{
	case GPIOA:
				/* Use GET_BIT Macro To Read The Pin Value From IDR Register */
				LOC_uint8Result = GET_BIT(GPIOA_IDR , copy_uint8PIN);
				break;
	case GPIOB:
				LOC_uint8Result = GET_BIT(GPIOB_IDR , copy_uint8PIN);
				break;
	case GPIOC:
				LOC_uint8Result = GET_BIT(GPIOC_IDR , copy_uint8PIN);
				break;

	default:    break;
	}
				return LOC_uint8Result;
}

void MGPIO_voidLockPin(uint8 copy_uint8PORT , uint8 copy_uint8Pin , uint8 copy_uint8PinStatus)
{
			/* Switch On Ports To Select Appropriate One */
	switch (copy_uint8PORT)
	{
		case GPIOA:
			/* If The User Want To Lock The Pin */
		if (copy_uint8PinStatus == LOCK_PIN)
		{
			/* Set The Pin in LCK Register To Lock It until Next Restart */
			SET_BIT(GPIOA_LCK, copy_uint8Pin);
		}
			/* If The User Want To Unlock The Pin */
		if(copy_uint8PinStatus == UNLOCK_PIN)
		{
			/* Set The Pin in LCK Register To UnLock It */
			CLR_BIT(GPIOA_LCK, copy_uint8Pin);	
		}
		break;
		case GPIOB:
		if (copy_uint8PinStatus == LOCK_PIN)
		{
			SET_BIT(GPIOB_LCK, copy_uint8Pin);
		}
		if(copy_uint8PinStatus == UNLOCK_PIN)
		{
			CLR_BIT(GPIOB_LCK, copy_uint8Pin);	
		}
		break;
		case GPIOC:
		if (copy_uint8PinStatus == LOCK_PIN)
		{
			SET_BIT(GPIOC_LCK, copy_uint8Pin);
		}
		if(copy_uint8PinStatus == UNLOCK_PIN)
		{
			CLR_BIT(GPIOC_LCK, copy_uint8Pin);	
		}
		break;

		default: break;
	}
}
