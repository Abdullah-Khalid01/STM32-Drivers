/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 7 JUL 2022                       */
/********************************************/

#ifndef DMA_INTERFACE_H
#define DMA_INTERFACE_H

void MDMA_voidInitChannel(void);

void MDMA_voidStartChannel(uint32 Copy_Pu32SourceAdress, uint32 Copy_Pu32DestinationAdress, uint16 Copy_u16BlockLength);

void MDMA_void_ChannelOneClearInterruptFlag(void);

void MDMA_voidSetCallBack(void (*ptr)(void));

#endif
