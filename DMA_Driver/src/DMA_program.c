
#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "DMA_interface.h"
#include "DMA_private.h"
#include "DMA_config.h"

static void (*DMA_CallBack)(void) = NULL ;

void MDMA_voidInitChannel(void)
{
	/*
		1- Mem to Mem
		2- Very High Priority
		3- Source Size , Destination Size = 32 bit
		4- MINC , PINC activated
		5- No circular
		6- direction : 
		7- Transfer interrupt enable
	*/
		#if CHANNEL1_ID == ENABLE
		//DMA -> Channel[0].CCR = 0x00007AC2; /* Why work only with read from peripheral, although I use Mem 2 Mem */
			#if CHANNEL1_MODE == MEM2MEM
				SET_BIT(DMA->Channel[0].CCR,14);
				CLR_BIT(DMA->Channel[0].CCR,4);
			#elif CHANNEL1_MODE == PER2MEM
				CLR_BIT(DMA->Channel[0].CCR,14);
				CLR_BIT(DMA->Channel[0].CCR,4);
			#elif CHANNEL1_MODE == MEM2PER
				CLR_BIT(DMA->Channel[0].CCR,14);
				SET_BIT(DMA->Channel[0].CCR,4);
			#endif

			#if CHANNEL1_PRIORITY == VERY_HIGH
				SET_BIT(DMA->Channel[0].CCR,12);
				SET_BIT(DMA->Channel[0].CCR,13);
			#elif CHANNEL1_PRIORITY == HIGH
				CLR_BIT(DMA->Channel[0].CCR,12);
				SET_BIT(DMA->Channel[0].CCR,13);
			#elif CHANNEL1_PRIORITY == MEDIUM
				SET_BIT(DMA->Channel[0].CCR,12);
				CLR_BIT(DMA->Channel[0].CCR,13);
			#elif CHANNEL1_PRIORITY == LOW
				CLR_BIT(DMA->Channel[0].CCR,12);
				CLR_BIT(DMA->Channel[0].CCR,13);

			#endif

			#if CHANNEL1_MEMORY_SIZE == _8BITS
				CLR_BIT(DMA->Channel[0].CCR,10);
				CLR_BIT(DMA->Channel[0].CCR,11);
			#elif CHANNEL1_MEMORY_SIZE == _16BITS
				SET_BIT(DMA->Channel[0].CCR,10);
				CLR_BIT(DMA->Channel[0].CCR,11);
			#elif CHANNEL1_MEMORY_SIZE == _32BITS
				CLR_BIT(DMA->Channel[0].CCR,10);
				SET_BIT(DMA->Channel[0].CCR,11);

			#endif

			#if CHANNEL1_PERIPHERAL_SIZE == _8BITS
				CLR_BIT(DMA->Channel[0].CCR,8);
				CLR_BIT(DMA->Channel[0].CCR,9);
			#elif CHANNEL1_PERIPHERAL_SIZE == _16BITS
				SET_BIT(DMA->Channel[0].CCR,8);
				CLR_BIT(DMA->Channel[0].CCR,9);
			#elif CHANNEL1_PERIPHERAL_SIZE == _32BITS
				CLR_BIT(DMA->Channel[0].CCR,8);
				SET_BIT(DMA->Channel[0].CCR,9);

			#endif

			#if   CHANNEL1_CIRCULAR_MODE == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,5);
			#elif CHANNEL1_CIRCULAR_MODE == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,5);
			#endif

			#if	  CHANNEL1_PINC_STATE == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,6);
			#elif CHANNEL1_PINC_STATE == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,6);
			#endif

			#if	  CHANNEL1_MINC_STATE == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,7);
			#elif CHANNEL1_MINC_STATE == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,7);
			#endif

			#if   CHANNEL1_TRANSFER_COMPLETE_INTERRUPT == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,1);
			#elif CHANNEL1_TRANSFER_COMPLETE_INTERRUPT == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,1);
			#endif

			#if   CHANNEL1_HALF_TRANSFER_COMPLETE_INTERRUPT == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,2);
			#elif CHANNEL1_HALF_TRANSFER_COMPLETE_INTERRUPT == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,2);
			#endif

			#if   CHANNEL1_ERROR_INTERRUPT == ENABLE
				  SET_BIT(DMA->Channel[0].CCR,3);
			#elif CHANNEL1_ERROR_INTERRUPT == DISABLE
				  CLR_BIT(DMA->Channel[0].CCR,3);
			#endif

		#endif
}

void MDMA_voidStartChannel(uint32 Copy_Pu32SourceAdress, uint32 Copy_Pu32DestinationAdress, uint16 Copy_u16BlockLength)
{
	/* Make Sure Channel is Disabled */
	
	CLR_BIT(DMA ->Channel[0].CCR,0);
	
	/* Write The Address */
	
	DMA -> Channel[0].CPAR =  Copy_Pu32SourceAdress;
	
	DMA -> Channel[0].CMAR =  Copy_Pu32DestinationAdress;
	
	/* Block Length */
	
	DMA -> Channel[0].CNDTR = Copy_u16BlockLength;
	
	/* Make Sure Channel is Disabled */
	
	SET_BIT(DMA ->Channel[0].CCR,0);	
}

void MDMA_void_ChannelOneClearInterruptFlag(void)
{
	SET_BIT(DMA -> IFCR , 0);
	SET_BIT(DMA->IFCR,1);
}

void MDMA_voidSetCallBack(void (*ptr)(void))
{
	DMA_CallBack = ptr ;
}

void DMA1_Channel1_IRQHandler(void)
{
		/* Clear Flags (GIF & Transfer complete flag) */
		MDMA_void_ChannelOneClearInterruptFlag();
		/* if any other action is required */
		DMA_CallBack();
}
