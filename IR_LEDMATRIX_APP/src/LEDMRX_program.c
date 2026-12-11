/************************************************************/
/* Author		: Abdullah Khalid							*/
/* Date			: 5 May 2022							    */
/* Version		: V01										*/
/************************************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "GPIO_interface.h"
#include "SYSTIC_interface.h"

#include "LEDMRX_interface.h"
#include "LEDMRX_config.h"
#include "LEDMRX_private.h"

uint8 Copy_u8Frame[8];
uint8 HLEDMAT_u8CurrentIdx;
uint8* uin8Data;
uint8  u8ArrayLength;
uint32  u32Speed=25000;

void HLEDMRX_voidInit(void)
{
	MGPIO_voidSetPinDirection(LEDMRX_ROW0_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW1_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW2_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW3_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW4_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW5_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW6_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_ROW7_PIN,OUTPUT_SPEED_2MHZ_PP);
	
	MGPIO_voidSetPinDirection(LEDMRX_COL0_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL1_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL2_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL3_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL4_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL5_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL6_PIN,OUTPUT_SPEED_2MHZ_PP);
	MGPIO_voidSetPinDirection(LEDMRX_COL7_PIN,OUTPUT_SPEED_2MHZ_PP);
	
}

void HLEDMRX_voidDisplay(uint8* Copy_uint8Data)
{
	for(uint8 i=0; i<COLOUMNS_NUMBER;i++)
	{
		HLEDMRX_voidDisableAllCol();
		HLEDMRX_voidSetRowValue(Copy_uint8Data[i]);
		HLEDMRX_voidActivateCol(i);

		MSYSTICK_voidSetBusyWait(refresh_rate);
	}
	
}

static void HLEDMRX_voidDisableAllCol(void)
{
		MGPIO_voidSetPinValue(LEDMRX_COL0_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL1_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL2_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL3_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL4_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL5_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL6_PIN,GPIO_HIGH);
		MGPIO_voidSetPinValue(LEDMRX_COL7_PIN,GPIO_HIGH);
}

static void HLEDMRX_voidActivateCol(uint8 Copy_u8Col)
{
	/* Disable All Coloumns */


	switch(Copy_u8Col)
	{
	case 0: MGPIO_voidSetPinValue(LEDMRX_COL0_PIN,GPIO_LOW); break;
	case 1: MGPIO_voidSetPinValue(LEDMRX_COL1_PIN,GPIO_LOW); break;
	case 2: MGPIO_voidSetPinValue(LEDMRX_COL2_PIN,GPIO_LOW); break;
	case 3: MGPIO_voidSetPinValue(LEDMRX_COL3_PIN,GPIO_LOW); break;
	case 4: MGPIO_voidSetPinValue(LEDMRX_COL4_PIN,GPIO_LOW); break;
	case 5: MGPIO_voidSetPinValue(LEDMRX_COL5_PIN,GPIO_LOW); break;
	case 6: MGPIO_voidSetPinValue(LEDMRX_COL6_PIN,GPIO_LOW); break;
	case 7: MGPIO_voidSetPinValue(LEDMRX_COL7_PIN,GPIO_LOW); break;
	}
}

static void HLEDMRX_voidSetRowValue(uint8 Copy_uint8Value)
{
	uint8 Local_u8BitVal[8];
	for(uint8 i=0; i<ROWS_NUMBER; i++)
	{
		Local_u8BitVal[i] = GET_BIT(Copy_uint8Value,i);
	}
	MGPIO_voidSetPinValue(LEDMRX_ROW0_PIN,Local_u8BitVal[0]);
	MGPIO_voidSetPinValue(LEDMRX_ROW1_PIN,Local_u8BitVal[1]);
	MGPIO_voidSetPinValue(LEDMRX_ROW2_PIN,Local_u8BitVal[2]);
	MGPIO_voidSetPinValue(LEDMRX_ROW3_PIN,Local_u8BitVal[3]);
	MGPIO_voidSetPinValue(LEDMRX_ROW4_PIN,Local_u8BitVal[4]);
	MGPIO_voidSetPinValue(LEDMRX_ROW5_PIN,Local_u8BitVal[5]);
	MGPIO_voidSetPinValue(LEDMRX_ROW6_PIN,Local_u8BitVal[6]);
	MGPIO_voidSetPinValue(LEDMRX_ROW7_PIN,Local_u8BitVal[7]);

}
/*
void HLEDMRX_voidShiftRight(uint8* Copy_uin8Data)
{
		uint8 arr[8]={0};//8

	  for(uint8 i=0;i<13;i++)//13
	  {
		  if(i<8)
		  {
			   for(uint8 j=i;j>0;j--)
			   {

				 arr[j-1]=arr[j] + arr[j-1];
				 arr[j] = arr[j-1] - arr[j];
				 arr[j-1] = arr[j-1] - arr[j];
			   }

			   arr[0]=Copy_uin8Data[i];
		  }
		  else
		  {
			//  arr[i-5]=0;

			  for(uint8 j=7;j>0;j--)//7
			  {

				  arr[j]= arr[j-1];
			  }
		  }


	  HLEDMRX_voidDisplay(arr);
	  HLEDMRX_voidDisableAllCol();
	  MSYSTICK_voidSetBusyWait(50000);

	  }
	/*  for(uint8 i=8;i>0;i--)
	   {
	   for(uint8 j=i-1;j>0;j--)
	   {

		   Copy_uin8Data[j]=Copy_uin8Data[j-1];
	   	/* The Problem is Changing in the Original Value, So we may need a copy of the original array */

	/*   }
	   Copy_uin8Data[0] = 0;
	   HLEDMRX_voidDisplay(Copy_uin8Data);
	   MSYSTICK_voidSetBusyWait(1000000);
	   }
}

/*
void HLEDMRX_voidShiftLeft(uint8* Copy_uin8Data)
{
	uint8 Local_u8arr[30];//8
	for(uint8 x=0;x<30;x++)//8
		{
		Local_u8arr[x] = Copy_uin8Data[x];
		}
	HLEDMRX_voidDisplay(Local_u8arr);
	MSYSTICK_voidSetBusyWait(700000);
	uint8 Local_u8Temp=0;
	 for(uint8 i=0;i<8;i++)//8
		  {
		 Local_u8Temp = Local_u8arr[0];
		  	  for(uint8 j=0;j<8;j++)//8
		  	  {
		  		  if(j<7)//7
		  		  {
		  			  Local_u8arr[j] = Local_u8arr[j+1];
		  		  }
		  		  if(j==7)//7
		  		  {
		  			  Local_u8arr[7]=0;//7

		  		  }
		  	  }

		  	HLEDMRX_voidDisplay(Local_u8arr);
		  	MSYSTICK_voidSetBusyWait(50000);
		  }

}*/


void HLEDMRX_voidDisplaySentence(void)
{
	uint8 Local_u8Counter=0;

	uint8 Local2_u8Arr[u8ArrayLength];

	for(uint8 j=0;j<u8ArrayLength;j++)//
		{
			/* Start Display From Right Side of Led Matrix */
			Local2_u8Arr[u8ArrayLength-1] = uin8Data[Local_u8Counter];//
			/* Display Single Frame */
			HLEDMRX_voidDisplay(Local2_u8Arr);
			/* Clear The Screen For the Next Frame */
			HLEDMRX_voidDisableAllCol();
			/* Delay Between Frames (Controls Speed of Text being display */
			MSYSTICK_voidSetBusyWait(u32Speed);
			/* Move To Next Element (Next Frame */
			Local_u8Counter++;
			/* Shift the whole array to left */
			for(uint8 i=0;i<u8ArrayLength;i++)//
			{
				if(i<u8ArrayLength-1) Local2_u8Arr[i] = Local2_u8Arr[i+1]; //i<7
			}


		}

			/* Repeat */
			MSYSTICK_voidSetIntervalPeriodic(3000,HLEDMRX_voidDisplaySentence);

}

