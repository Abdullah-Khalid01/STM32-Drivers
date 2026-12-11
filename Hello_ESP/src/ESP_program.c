/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 23 JUL 2022                      */
/********************************************/

#include "STD_TYPES.h"
#include "BIT_MATH.h"

#include "UART_interface.h"
#include "SYSTIC_interface.h"

#include "ESP_interface.h"
#include "ESP_private.h"
#include "ESP_config.h"

void HESP_voidInit(void)
{
		//MSYSTICK_voidSetBusyWait(3000000);
		MUART_voidTransmitSynch("AT+RST\r\n");
		/* Stop Echo */
		MSYSTICK_voidSetBusyWait(5000000);
		/*MUART_voidTransmitSynch("ATE0\r\n");
		MSYSTICK_voidSetBusyWait(4000000);
		//MUART_voidTransmitSynch("\r\n");
		/* Set Station Mode */
		MUART_voidTransmitSynch("AT+CWMODE=1\r\n");
}

void HESP_voidConnecttoWifi(uint8* Copy_u8SSID , uint8* Copy_u8Pass)
{

	uint8 Local_u8Result[100];
	sprintf (Local_u8Result ,"AT+CWJAP_CUR=\"%s\",\"%s\"\r\n",Copy_u8SSID , Copy_u8Pass );
	MUART_voidTransmitSynch(Local_u8Result);


		/* Connect to WIFI network */
		
		/*MUART_voidTransmitSynch("AT+CWJAP_CUR=\"");
		MUART_voidTransmitSynch(Copy_u8SSID);
		MUART_voidTransmitSynch("\",\"");
		MUART_voidTransmitSynch(Copy_u8Pass);
		MUART_voidTransmitSynch("\"\r\n");*/

}

void HESP_voidConnectToServerTCP(uint8* Pointer_u8Domain , uint8* Pointer_u8Port)
{
	uint8 Local_u8Result[100];
	sprintf (Local_u8Result ,"AT+CIPSTART=\"TCP\",\"%s\",%s\r\n" ,Pointer_u8Domain , Pointer_u8Port );
	MUART_voidTransmitSynch(Local_u8Result);
	/*uint8 Local_u8Result=0;
	
	while(Local_u8Result==0)
	{
		/* Connect to Server */
		
	/*	MUART_voidTransmitSynch("AT+CIPSTART= \"TCP\", \"");
		MUART_voidTransmitSynch(Pointer_u8Domain);
		MUART_voidTransmitSynch("\",");
		MUART_voidTransmitSynch(Pointer_u8Port);
		MUART_voidTransmitSynch("\r\n");
	/*	Local_u8Result = u8ESPValidateCmd();
	}*/
}

uint8 HESP_u8ReceiveResponse(uint8* Pointer_u8WebName , uint8* Pointer_u8Length)
{
	uint8 Local_u8Result[100];
	sprintf (Local_u8Result ,"AT+CIPSEND=%s\r\n" ,Pointer_u8Length );
	MUART_voidTransmitSynch(Local_u8Result);
		/* Request Data */
	/*MUART_voidTransmitSynch("AT+CIPSEND=");
	MUART_voidTransmitSynch(Pointer_u8Length);
	MUART_voidTransmitSynch("\r\n");*/
	MSYSTICK_voidSetBusyWait(4000000);

	sprintf (Local_u8Result ,"GET http://%s\r\n" ,Pointer_u8WebName );
	MUART_voidTransmitSynch(Local_u8Result);/*

	MUART_voidTransmitSynch("GET http://");
	MUART_voidTransmitSynch(Pointer_u8WebName);
	MUART_voidTransmitSynch("\r\n");*/

}

uint8 u8ESPValidateCmd(void)
{
	uint8 Local_u8Response[100] = {0};
	uint8 i=0;
	uint8 Dummy = 0;
	uint8 Result = 0;
	
	while(Dummy != 255)
	{
		Dummy = MUART_u8Receive();
		Local_u8Response[i] = Dummy;
		i++;
	}
	
	/* Check if ok */
	if ((Local_u8Response[0] == 'o' && Local_u8Response[1] == 'k') || (Local_u8Response[26] == 'o' && Local_u8Response[27] == 'k') || (Local_u8Response[8] == 'o' && Local_u8Response[9] == 'k') || (Local_u8Response[6] == 'o' && Local_u8Response[7] == 'k'))
	{
		Result = 1;
	}
	return Result;
}
