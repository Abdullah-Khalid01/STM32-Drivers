/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V01                               */
/* Date   : 19 FEB 2022                      */       
/********************************************/
#ifndef _RCC_INTERFACE_H
#define _RCC_INTERFACE_H



void RCC_voidInitSysClock(void);
void RCC_voidDisableClock(uint8 Copy_uint8BusId, uint8 Copy_uint8PerId); /* For BusId choose from (RCC_AHB , RCC_APB1 , RCC_APB2 ) */
void RCC_voidEnableClock(uint8 Copy_uint8BusId, uint8 Copy_uint8PerId);  /* For BusId choose from (RCC_AHB , RCC_APB1 , RCC_APB2 ) */

#define RCC_AHB		0
#define RCC_APB1	1
#define RCC_APB2	2

#define GPIOA_BUS	2
#define GPIOB_BUS	3


#endif