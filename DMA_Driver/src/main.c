/*
 * main.c
 *
 *  Created on: Jul 7, 2022
 *  Author: Abdullah
 */
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include"RCC_interface.h"
#include "NVIC_interface.h"
#include "DMA_interface.h"


void main(void)
{
	uint32 Arr1[1000]={0};
	uint32 Arr2[1000];
	uint32 Arr3[1000]={0};
	uint32 Arr4[1000];

	/* Initialize RCC */
	RCC_voidInitSysClock();

	/* Enable RCC for DMA */
	RCC_voidEnableClock(RCC_AHB,0);
	/* Initialize DMA */
	MDMA_voidInitChannel();
	/* MNVIC Interrupt Enable ---------> 11 */
	MNVIC_voidEnableInterrupt(11);
	/* Set Call Back if any other action is required */
	MDMA_voidSetCallBack(MDMA_void_ChannelOneClearInterruptFlag);
	/* Start DMA with 3 parameters (Arr1 , Arr2 , 1000)  */
	MDMA_voidStartChannel(Arr1,Arr2,1000);
	/* The processor start copying */

		for (uint16 i=0; i<1000;i++)
		{
			Arr4[i] = Arr3[i];
			asm("NOP");
		}

	while(1)
	{
	}

}
