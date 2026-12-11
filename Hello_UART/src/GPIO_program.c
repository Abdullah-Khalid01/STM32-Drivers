/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V03                               */
/* Date   : 28 FEB 2022                      */
/********************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "GPIO_interface.h"
#include "GPIO_private.h"
#include "GPIO_config.h"

void MGPIO_voidWritePortValue(uint8 copy_uint8PORT , uint16 copy_uint16Value)
{
	switch(copy_uint8PORT)
	{
		case GPIOA:
			GPIOA_ODR = copy_uint16Value;
			break;
		case GPIOB:
			GPIOB_ODR = copy_uint16Value;
			break;
		case GPIOC:
			GPIOC_ODR = copy_uint16Value;
			break;
		default: break;
	}
}

void MGPIO_voidSetPinDirection(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8MODE)
{
	switch (copy_uint8PORT)
	{
		case GPIOA:
				if(copy_uint8PIN <= 7)
				{
					GPIOA_CRL &= ~((0b1111) << (copy_uint8PIN * 4)); 			//RESET
					GPIOA_CRL |=  ((copy_uint8MODE) << (copy_uint8PIN * 4));	//SET MODE
				}
				
				else if(copy_uint8PIN <= 15)
				{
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
	switch (copy_uint8PORT)
	{
		case GPIOA:
				if(copy_uint8Value == GPIO_HIGH && copy_uint8PIN <=15)
				{
					GPIOA_BSR = (1 << copy_uint8PIN);
				}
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
	uint8 LOC_uint8Result=0;
	switch(copy_uint8PORT)
	{
	case GPIOA:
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

void MGPIO_voidTogglePin(uint8 Copy_uint8Port , uint8 Copy_uint8Pin)
{
	switch(Copy_uint8Port)
	{
	case GPIOA:
		TOG_BIT(GPIOA_ODR,Copy_uint8Pin);
		break;
	case GPIOB:
		TOG_BIT(GPIOB_ODR,Copy_uint8Pin);
		break;
	case GPIOC:
		TOG_BIT(GPIOC_ODR,Copy_uint8Pin);
		break;

	default: break;
	}
}

void MGPIO_voidLockPin(uint8 copy_uint8PORT , uint8 copy_uint8Pin , uint8 copy_uint8PinStatus)
{
	switch (copy_uint8PORT)
	{
		case GPIOA:
		if (copy_uint8PinStatus == LOCK_PIN)
		{
			SET_BIT(GPIOA_LCK, copy_uint8Pin);
		}
		if(copy_uint8PinStatus == UNLOCK_PIN)
		{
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
