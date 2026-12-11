/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 02
 ************************************************************************/

#ifndef NVIC_PRIVATE_H
#define NVIC_PRIVATE_H

/* Base Address : 0xE000E100 */

#define NVIC_ISER0		*((uint32*)0xE000E100) 			/* Enable External interrupts from 0 to 31      */
#define NVIC_ISER1		*((uint32*)0xE000E104) 			/* Enable External interrupts from 32 to 63     */

#define NVIC_ICER0		*((uint32*)0xE000E180) 			/* Disable External interrupts from 0 to 31     */
#define NVIC_ICER1		*((uint32*)0xE000E184) 			/* Disable External interrupts from 32 to 63    */

#define NVIC_ISPR0		*((uint32*)0xE000E200)		    /* Set Pending Flag For Testing & Debugging     */
#define NVIC_ISPR1		*((uint32*)0xE000E204) 			/* Set Pending Flag For Testing & Debugging     */

#define NVIC_ICPR0		*((uint32*)0xE000E280)		    /* Clear Pending Flag For Testing & Debugging   */
#define NVIC_ICPR1		*((uint32*)0xE000E284) 			/* Clear Pending Flag For Testing & Debugging   */

#define NVIC_IABR0		*((volatile uint32*)0xE000E300) /* Read Interrupt Status from 0 to 31           */
#define NVIC_IABR1		*((volatile uint32*)0xE000E304) /* Read Interrupt Status from 32 to 63          */

#define NVIC_IPR		 ((volatile uint8*)0xE000E400)  /* Accessed as an array 						*/
#endif
