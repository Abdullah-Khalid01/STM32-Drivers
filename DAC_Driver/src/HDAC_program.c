/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V03                               */
/* Date   : 5 JUL 2022                       */
/********************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "GPIO_interface.h"
#include "HDAC_interface.h"
#include "HDAC_config.h"
#include "HDAC_private.h"

/* This file contains the array of the audio */
#include "file.h"


volatile uint16 Array_Counter=0;

void HDAC_voidInitDAC(void)
{
	MGPIO_voidSetPinDirection(GPIOA,PIN0,OUTPUT_SPEED_2MHZ_PP); /* our sampling rate is 8KHz, the 2MHz is more than enough */
	MGPIO_voidSetPinDirection(GPIOA,PIN1,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN2,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN3,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN4,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN5,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN6,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(GPIOA,PIN7,OUTPUT_SPEED_2MHZ_PP);
	
	#if DAC_BITS_NUMBER   >= 8
	MGPIO_voidSetPinDirection(BIT8_PORT,BIT8_PIN,OUTPUT_SPEED_2MHZ_PP);
	
	#elif DAC_BITS_NUMBER >= 9
	MGPIO_voidSetPinDirection(BIT9_PORT,BIT9_PIN,OUTPUT_SPEED_2MHZ_PP);
	
	#elif DAC_BITS_NUMBER >= 10
	MGPIO_voidSetPinDirection(BIT10_PORT,BIT10_PIN,OUTPUT_SPEED_2MHZ_PP);
	#elif DAC_BITS_NUMBER >= 11
	MGPIO_voidSetPinDirection(BIT11_PORT,BIT11_PIN,OUTPUT_SPEED_2MHZ_PP);
	#elif DAC_BITS_NUMBER >= 12
	MGPIO_voidSetPinDirection(BIT12_PORT,BIT12_PIN,OUTPUT_SPEED_2MHZ_PP);
	#endif
}

void HDAC_voidSetDACValue(void)
{
	
	/* Why do I get some noise ,when setting bit by bit.
	MGPIO_voidSetPinValue(BIT0_PORT,BIT0_PIN,GET_BIT(Amareen_raw[Array_Counter],0));
	MGPIO_voidSetPinValue(BIT1_PORT,BIT1_PIN,GET_BIT(Amareen_raw[Array_Counter],1));
	MGPIO_voidSetPinValue(BIT2_PORT,BIT2_PIN,GET_BIT(Amareen_raw[Array_Counter],2));
	MGPIO_voidSetPinValue(BIT3_PORT,BIT3_PIN,GET_BIT(Amareen_raw[Array_Counter],3));
	MGPIO_voidSetPinValue(BIT4_PORT,BIT4_PIN,GET_BIT(Amareen_raw[Array_Counter],4));
	MGPIO_voidSetPinValue(BIT5_PORT,BIT5_PIN,GET_BIT(Amareen_raw[Array_Counter],5));
	MGPIO_voidSetPinValue(BIT6_PORT,BIT6_PIN,GET_BIT(Amareen_raw[Array_Counter],6));
	MGPIO_voidSetPinValue(BIT7_PORT,BIT7_PIN,GET_BIT(Amareen_raw[Array_Counter],7));*/
	MGPIO_voidWritePortValue(GPIOA,Amareen_raw[Array_Counter]);

	#if DAC_BITS_NUMBER   >= 8
	MGPIO_voidSetPinValue(BIT8_PORT,BIT8_PIN,GET_BIT(Amareen_raw[Array_Counter],8));
	
	#elif DAC_BITS_NUMBER >= 9
	MGPIO_voidSetPinValue(BIT9_PORT,BIT9_PIN,GET_BIT(Amareen_raw[Array_Counter],9));
	
	#elif DAC_BITS_NUMBER >= 10
	MGPIO_voidSetPinValue(BIT10_PORT,BIT10_PIN,GET_BIT(Amareen_raw[Array_Counter],10));
	#elif DAC_BITS_NUMBER >= 11
	MGPIO_voidSetPinValue(BIT11_PORT,BIT11_PIN,GET_BIT(Amareen_raw[Array_Counter],11));
	#elif DAC_BITS_NUMBER >= 12
	MGPIO_voidSetPinValue(BIT12_PORT,BIT12_PIN,GET_BIT(Amareen_raw[Array_Counter],12));
	#endif
	
	Array_Counter++;
	
	if(Array_Counter == ARRAY_SIZE)
	{
		Array_Counter =0;
	}
}
