/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V02                               */
/* Date   : 19 FEB 2022                      */       
/********************************************/
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "RCC_private.h"
#include "RCC_config.h"


void RCC_voidInitSysClock(void)
{
	#if 	RCC_CLOCK_TYPE == RCC_HSE_CRYSTAL
	
	RCC_CR   = 0x00010000;	/* Enable Crystal HSE WITHOUT BYPASS */
	RCC_CFGR = 0x00000001;
	
	#elif 	RCC_CLOCK_TYPE == RCC_HSE_RC
	
	RCC_CR   = 0x00050000;	/* Enable RC HSE WITH BYPASS */
	RCC_CFGR = 0x00000001;
	
	#elif 	RCC_CLOCK_TYPE == RCC_HSI
	
	RCC_CR  = 0x00000081;	/* Enable HSI + Trimming =0 */
	RCC_CFGR= 0x00000000;
	
	#elif 	RCC_CLOCK_TYPE == RCC_PLL
		
		RCC_CR = 0x01000000;
		#if RCC_PLL_INPUT == RCC_PLL_IN_HSI_DIV_2
		RCC_CFGR = 0x00000002;
		#elif RCC_PLL_INPUT == RCC_PLL_IN_HSE_DIV_2
		RCC_CFGR = 0x00030002;
		
		#elif RCC_PLL_INPUT == RCC_PLL_IN_HSE
		RCC_CFGR = 0x00010002;
		
		#endif
		
		#if RCC_PLL_MUL_VAL == 2
		RCC__CFGR |= 0x00000000;
		#elif RCC_PLL_MUL_VAL == 3
		RCC__CFGR |= 0x00040000;
		#elif RCC_PLL_MUL_VAL == 4
		RCC__CFGR |= 0x00080000;
		#elif RCC_PLL_MUL_VAL == 5
		RCC__CFGR |= 0x000C0000;
		#elif RCC_PLL_MUL_VAL == 6
		RCC__CFGR |= 0x00100000;
		#elif RCC_PLL_MUL_VAL == 7
		RCC__CFGR |= 0x00140000;
		#elif RCC_PLL_MUL_VAL == 8
		RCC__CFGR |= 0x00180000;
		#elif RCC_PLL_MUL_VAL == 9
		RCC__CFGR |= 0x001C0000;
		#elif RCC_PLL_MUL_VAL == 10
		RCC__CFGR |= 0x00200000;
		#elif RCC_PLL_MUL_VAL == 11
		RCC__CFGR |= 0x00240000;
		#elif RCC_PLL_MUL_VAL == 12
		RCC__CFGR |= 0x00280000;
		#elif RCC_PLL_MUL_VAL == 13
		RCC__CFGR |= 0x002C0000;
		#elif RCC_PLL_MUL_VAL == 14
		RCC__CFGR |= 0x00300000;
		#elif RCC_PLL_MUL_VAL == 15
		RCC__CFGR |= 0x00340000;
		#elif RCC_PLL_MUL_VAL == 16
		RCC__CFGR |= 0x00380000;
		#endif
		
	#else 
		#error("You chosed Wrong Clock type")
	#endif
	
}


void RCC_voidEnableClock(uint8 Copy_uint8BusId, uint8 Copy_uint8PerId)
{
	if(Copy_uint8PerId <=31)
	{
		switch (Copy_uint8BusId)
		{
			case RCC_AHB 	: SET_BIT(RCC_AHBENR,Copy_uint8PerId) ;	break;
			case RCC_APB1	: SET_BIT(RCC_APB1ENR,Copy_uint8PerId);	break;
			case RCC_APB2	: SET_BIT(RCC_APB2ENR,Copy_uint8PerId); break;
			//default			: /* Return Error */ 					break;
		}
		
	}
	else
	{
		/* Return Error */
	}
	
	
	
}

void RCC_voidDisableClock(uint8 Copy_uint8BusId, uint8 Copy_uint8PerId)
{
	if(Copy_uint8PerId <=31)
	{
		switch (Copy_uint8BusId)
		{
			case RCC_AHB 	: CLR_BIT(RCC_AHBENR,Copy_uint8PerId) ;	break;
			case RCC_APB1	: CLR_BIT(RCC_APB1ENR,Copy_uint8PerId);	break;
			case RCC_APB2	: CLR_BIT(RCC_APB2ENR,Copy_uint8PerId); break;
			//default			: /* Return Error */ 					break;
		}
		
	}
	else
	{
		/* Return Error */
	}
	
	
	
}
