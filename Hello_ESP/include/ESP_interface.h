/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 23 JUL 2022                      */
/********************************************/

#ifndef ESP_INTERFACE_H
#define ESP_INTERFACE_H

void HESP_voidInit(void);

uint8 u8ESPValidateCmd(void);

void HESP_voidConnecttoWifi(uint8* Copy_u8SSID , uint8* Copy_u8Pass);

void HESP_voidConnectToServerTCP(uint8* Pointer_u8Domain , uint8* Pointer_u8Port);

uint8 HESP_u8ReceiveResponse(uint8* Pointer_u8WebName , uint8* Pointer_u8Length);

#endif
