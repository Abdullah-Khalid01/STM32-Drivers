/************************************************************/
/* Author		: Abdullah Khalid							*/
/* Date			: 5 May 2022								*/
/* Version		: V01										*/
/************************************************************/

#ifndef LEDMRX_INTERFACE_H
#define LEDMRX_INTERFACE_H

void HLEDMRX_voidInit(void);

void HLEDMRX_voidDisplay(uint8* Copy_uint8Data);

void HLEDMRX_voidShiftRight(uint8* Copy_uin8Data);

void HLEDMRX_voidShiftLeft(uint8* Copy_uin8Data);

//void HLEDMRX_voidDisplaySentence(uint8* Copy_uin8Data , uint8 Copy_u8ArrayLength);

void HLEDMRX_voidDisplaySentence(void);


/***********************************************************/




#endif
