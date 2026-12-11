/*
 * main.c
 *
 *  Created on: Aug 6, 2022
 *      Author: Abdullah
 */

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "RCC_interface.h"
#include "GPIO_interface.h"
#include "NVIC_interface.h"
#include "UART_interface.h"
#include "ESP_interface.h"

extern volatile uint8 Data_Received_int[150];

void main(void)
{
		/* Init RCC */
		RCC_voidInitSysClock();
		/* Enable Clock For GPIOA & UART1 */
		RCC_voidEnableClock(RCC_APB2,GPIOA_BUS);
		RCC_voidEnableClock(RCC_APB2,14);

		/* Set TX and Rx Directions */
		MGPIO_voidSetPinDirection(GPIOA, PIN9 ,OUTPUT_SPEED_2MHZ_AFPP); /* TX */
		MGPIO_voidSetPinDirection(GPIOA, PIN10 ,INPUT_FLOATING);		/* RX */

		/* Set Direction For Pin 0 To power Led */

		MGPIO_voidSetPinDirection(GPIOA, PIN0 ,OUTPUT_SPEED_10MHZ_PP);

		/* Enable UART1 Interrupt */
		MNVIC_voidEnableInterrupt(USART1_ID);
		/* Init UART1 */
		MUART_voidInit();
		/* Init ESP */
		/*HESP_voidInit();
		MSYSTICK_voidSetBusyWait(8000000);
		/* Connect To WIFI Network */
		MSYSTICK_voidSetBusyWait(3000000);
		HESP_voidConnecttoWifi("Androidap","111112222");
		MSYSTICK_voidSetBusyWait(10000000);
		HESP_voidConnectToServerTCP("162.253.155.226","80");
		MSYSTICK_voidSetBusyWait(10000000);
		HESP_u8ReceiveResponse("Abdullaharm.freevar.com/status.txt","47");
		MSYSTICK_voidSetBusyWait(10000000);
		if(Data_Received_int[7]==1) MGPIO_voidSetPinValue(GPIOA,PIN0,GPIO_HIGH);
	while(1)
	{

	}
}
