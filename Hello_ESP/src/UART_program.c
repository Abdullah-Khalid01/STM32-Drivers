

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "NVIC_interface.h"
#include "SYSTIC_interface.h"
#include "UART_interface.h"
#include "UART_private.h"
#include "UART_config.h"

#define THRESHOLD_VALUE		9000000

void (*UART_CallBackPtr)(void);

volatile uint8 Data_Received_int[150];

void MUART_voidInit(void)
{
	/* Variable To Store The Mantissa Value */
	uint32 Local_u32Mantissa = BAUD_RATE * 16;
	/* Variable To Store The Fraction Value */
	float Local_floatFraction = (SYSTEM_CLOCK%Local_u32Mantissa);

	Local_floatFraction = Local_floatFraction / (Local_u32Mantissa);
	Local_floatFraction = Local_floatFraction *16;
	Local_u32Mantissa = SYSTEM_CLOCK / Local_u32Mantissa;

	uint8 Local_u8FractionRound = Local_floatFraction - ((uint32)Local_floatFraction);

	if(Local_u8FractionRound >= 0.5)
	{
		Local_floatFraction++;
	}
	else
	{
		/* NO Operation */
	}

	UART1 -> BRR = (Local_u32Mantissa<<4) | ((uint8)Local_floatFraction);
	
	#if	TX_STATES == ENABLE
	SET_BIT((UART1-> CR1), 3);			/* Enabling Transmitter */
	#elif TX_STATES == DISABLE
	CLR_BIT((UART1-> CR1), 3);
	#endif

	#if	  RX_STATES == ENABLE
	SET_BIT((UART1-> CR1), 2);			/* Enabling Receiver */
	#elif RX_STATES == DISABLE
	CLR_BIT((UART1-> CR1), 2);
	#endif

	#if	  UART_STATES == ENABLE
	SET_BIT((UART1-> CR1), 13);			/* Enabling USART */
	#elif UART_STATES == DISABLE
	CLR_BIT((UART1-> CR1), 13);
	#endif
	
	#if   WORD_LENGTH == _8BITS			/* Select Word Length */
	CLR_BIT((UART1-> CR1), 12);
	#elif WORD_LENGTH == _9BITS
	SET_BIT((UART1-> CR1), 12);
	#endif

	#if   PARITY_STATE == DISABLE		/* Parity Enabled or Disabled */
	CLR_BIT((UART1-> CR1), 10);
	#elif PARITY_STATES == ENABLE
	SET_BIT((UART1-> CR1), 10);

		#if   PARITY_MODE == EVEN		/* Even or Odd Parity  */
		CLR_BIT((UART1-> CR1), 9);
		#elif PARITY_MODE == ODD
		SET_BIT((UART1-> CR1), 9);
		#endif
	#endif

		/* Different Interrupts Sate */
	#if   PARITY_ERROR_INTERRUPT == DISABLE
	CLR_BIT((UART1-> CR1), 8);
	#elif PARITY_ERROR_INTERRUPT == ENABLE
	SET_BIT((UART1-> CR1), 8);
	#endif

	#if   TRANS_COMPLETED_INTERRUPT == DISABLE
	CLR_BIT((UART1-> CR1), 6);
	#elif TRANS_COMPLETED_INTERRUPT == ENABLE
	SET_BIT((UART1-> CR1), 6);
	#endif

	#if   TRANS_DATA_REG_EMPTY_INTERRUPT == DISABLE
	CLR_BIT((UART1-> CR1), 7);
	#elif TRANS_DATA_REG_EMPTY_INTERRUPT == ENABLE
	SET_BIT((UART1-> CR1), 7);
	#endif

	#if   RECEIVED_DATA_INTERRUPT == DISABLE
	CLR_BIT((UART1-> CR1), 5);
	#elif RECEIVED_DATA_INTERRUPT == ENABLE
	SET_BIT((UART1-> CR1), 5);
	#endif

	#if   IDLE_LINE_DETECT_INTERRUPT == DISABLE
	CLR_BIT((UART1-> CR1), 4);
	#elif IDLE_LINE_DETECT_INTERRUPT == ENABLE
	SET_BIT((UART1-> CR1), 4);
	#endif

	/* Stop Bits Number */
	#if   STOP_BITS_NUM == ONE_BIT
	CLR_BIT((UART1-> CR2), 12);
	CLR_BIT((UART1-> CR2), 13);
	#elif STOP_BITS_NUM == HALF_BIT
	SET_BIT((UART1-> CR2), 12);
	CLR_BIT((UART1-> CR2), 13);
	#elif STOP_BITS_NUM == TWO_BITS
	CLR_BIT((UART1-> CR2), 12);
	SET_BIT((UART1-> CR2), 13);
	#elif STOP_BITS_NUM == ONE_HALF_BIT
	SET_BIT((UART1-> CR2), 12);
	SET_BIT((UART1-> CR2), 13);
	#endif

	/* Clock State */

	#if   CLOCK == DSIABLE
	CLR_BIT((UART1-> CR2), 11);
	#elif CLOCK == ENABLE
	SET_BIT((UART1-> CR2), 11);
	#endif

	/* Polarity Mode */
	#if   CLOCK_POLARITY == IDLE_LOW
	CLR_BIT((UART1-> CR2), 10);
	#elif CLOCK_POLARITY == IDLE_HIGH
	SET_BIT((UART1-> CR2), 10);
	#endif

	/* Polarity Mode */
	#if   CLOCK_PHASE == WRITE_FIRST
	SET_BIT((UART1-> CR2), 9);
	#elif CLOCK_PHASE == READ_FIRST
	CLR_BIT((UART1-> CR2), 9);
	#endif

	/* Clear Status Register */
	UART1 -> SR =0;
}

void MUART_voidTransmitSynch(uint8* arr)
{
	uint8 i=0;
		while(arr[i] != '\0')
		{
			UART1 -> DR = arr[i];
			/* wait till transmission is complete */
			while ((GET_BIT(UART1->SR ,6))==0);
			CLR_BIT( UART1 -> SR , 6 );
			i++;
			MSYSTICK_voidSetBusyWait(100);
		}
		MSYSTICK_voidSetBusyWait(1000);
		MSYSTICK_voidSetBusyWait(500);
}

uint8 MUART_u8Receive(void)
{
	uint8 Data=0;
	uint32 Local_u32TimeOut=0;
	CLR_BIT(UART1 -> SR , 5);
	while(((GET_BIT(UART1 -> SR , 5)) == 0) && (Local_u32TimeOut< THRESHOLD_VALUE))
	{
		Local_u32TimeOut++;
	}
	if(Local_u32TimeOut == THRESHOLD_VALUE)
	{
		Data=255;
	}
	else
	{
		Data = ((UART1 -> DR)) ;
	}

	return Data;
}

uint8* MUART_u8ReceiveString(void)
{
	static uint8 Local_u8ReceivedData[50];
	uint8 Local_u8DataCounter=0;
	uint8 Local_u8TempData=0;

	while((Local_u8TempData=MUART_u8Receive()) != 255)
	{
		Local_u8ReceivedData[Local_u8DataCounter] = Local_u8TempData;
		Local_u8DataCounter++;
	}
	if(Local_u8DataCounter>0) Local_u8ReceivedData[Local_u8DataCounter]='\0';
	return Local_u8ReceivedData;
}

void USART1_IRQHandler(void)
{
	if(GET_BIT(UART1 -> SR , 5))
	{
	static uint8 Data_Counter=0;
	if(UART1 -> DR !='\n')
	{
		Data_Received_int[Data_Counter]=UART1 -> DR;
		Data_Counter++;
	}
	else
	{
		Data_Counter=0;
	}

	CLR_BIT(UART1 -> SR , 5);
	}
	UART1 -> SR =0;
	//UART_CallBackPtr();
}
