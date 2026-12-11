/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V02                               */
/* Date   : 24 FEB 2022                      */       
/********************************************/


#ifndef GPIO_INTERFACE_H
#define GPIO_INTERFACE_H

/* For PORTS Select From:
 * GPIOA
 * GPIOB
 * GPIOC
 */

/* For PINS Select From :
 * PIN0
 * PIN1
 * PIN2
 * PIN3
 * PIN4
 * PIN5
 * PIN6
 * PIN7
 * PIN8
 * PIN9
 * PIN10
 * PIN11
 * PIN12
 * PIN13
 * PIN14
 * PIN15
 */

/* For Pin State Select Between:
 * GPIO_HIGH
 * GPIO_LOW
 */

/* Select Pin Mode ----> Choose From:
 *
 * For Output:
 *
 * OUTPUT_SPEED_10MHZ_PP
 * OUTPUT_SPEED_10MHZ_OD
 * OUTPUT_SPEED_10MHZ_AFPP
 * OUTPUT_SPEED_10MHZ_AFOD
 * OUTPUT_SPEED_2MHZ_PP
 * OUTPUT_SPEED_2MHZ_OD
 * OUTPUT_SPEED_2MHZ_AFPP
 * OUTPUT_SPEED_2MHZ_AFOD
 * OUTPUT_SPEED_50MHZ_PP
 * OUTPUT_SPEED_50MHZ_OD
 * OUTPUT_SPEED_50MHZ_AFPP
 * OUTPUT_SPEED_50MHZ_AFOD
 *
 * For Input:
 *
 * INPUT_ANALOG
 * INPUT_FLOATING
 * INPUT_PULL_UP_DOWN (It Depends On ODR Register Value)
 *
 */

void MGPIO_voidSetPinDirection(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8MODE);


/*****************************************************************************************
 *  Set Bit To (1) Or Clear Bit (0)
 *****************************************************************************************/
void MGPIO_voidSetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8Value);



/******************************************************************************************
 * Write Value On Port (Set and Clear) Or Set Bits Only, It Depends On Required Operation.
 * Use SET_BITS Mode For Faster Execution
 * For Operation Select Between (SET_BITS , WRITE_VALUE)
 ******************************************************************************************/
void MGPIO_voidWritePortValue(uint8 copy_uint8PORT , uint16 copy_uint16Value, uint8 copy_uint8Operation);

/******************************************************************************************
 *  Read Pin Value (0 Or 1)
 ******************************************************************************************/
uint8 MGPIO_voidGetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN);

/******************************************************************************************
 * Lock Pin To Prevent Change Of Pin Mode Until Next Restart
 * Choose Between (LOCK_PIN , UNLOCK_PIN)
 ******************************************************************************************/
void MGPIO_voidLockPin(uint8 copy_uint8PORT , uint8 copy_uint8Pin , uint8 copy_PinStatus);


#endif
