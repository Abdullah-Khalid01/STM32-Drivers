/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 02
 ************************************************************************/
#ifndef NVIC_INTERFACE_H
#define NVIC_INTERFACE_H

void MNVIC_voidEnableInterrupt(uint8 Copy_uint8IntNumber);
void MNVIC_voidDisableInterrupt(uint8 Copy_uint8IntNumber);
void MNVIC_voidSetPendingFlag(uint8 Copy_uint8IntNumber);
void MNVIC_voidClearPendingFlag(uint8 Copy_uint8IntNumber);
uint8 MNVIC_uint8GetActiveFlag(uint8 Copy_uint8IntNumber);
void MNVIC_voidSetPriority(sint8 copy_sint8InterruptID, uint8 copy_uint8GroupPriority, uint8 copy_uint8SubPriority, uint32 copy_uint32GroupNumber);


#define GROUP3	0x05FA0300	/* 4 Bits for group (IPR) =>> Group     */
#define GROUP4	0x05FA0400	/* 3 Bits for group and 1 bits for Sub  */
#define GROUP5	0x05FA0500	/* 2 Bits for group and 2 bits for Sub  */
#define GROUP6	0x05FA0600	/* 1 Bits for group and 3 bits for Sub  */
#define GROUP7	0x05FA0700	/* No bits for group and 4 bits for Sub */

#define EXTI0			0
#define EXTI1			1
#define EXTI2			2
#define EXTI3			3
#define EXTI4			4
#define EXTI5			5
#define EXTI6			6
#define EXTI7			7
#define EXTI8			8
#define EXTI9			9
#define EXTI10			10
#define EXTI11			11
#define EXTI12			12
#define EXTI13			13
#define EXTI14			14
#define EXTI15			15

#define EXTI0_ID		6
#define EXTI1_ID		7
#define EXTI2_ID		8
#define EXTI3_ID		9
#define EXTI4_ID		10
#define EXTI5_9_ID		23
#define EXTI10_15_ID	40

#define USART1_ID		37




#endif
