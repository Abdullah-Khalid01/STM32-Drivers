/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V03                               */
/* Date   : 28 FEB 2022                      */
/********************************************/

#ifndef GPIO_INTERFACE_H
#define GPIO_INTERFACE_H

#define GPIO_HIGH			1
#define	GPIO_LOW			0

#define LOCK_PIN			0
#define UNLOCK_PIN			1

#define WRITE_VALUE			0
#define SET_BITS			1
#define RESET_BITS			2

#define GPIOA				0
#define GPIOB				1
#define GPIOC				2

#define PIN0				0
#define PIN1				1
#define PIN2				2
#define PIN3				3
#define PIN4				4
#define PIN5				5
#define PIN6				6
#define PIN7				7
#define PIN8				8
#define PIN9				9
#define PIN10				10
#define PIN11				11
#define PIN12				12
#define PIN13				13
#define PIN14				14
#define PIN15				15

#define RCC_AHB				0
#define RCC_APB1			1
#define RCC_APB2			2

#define	INPUT_ANALOG				0b0000
#define	INPUT_FLOATING				0b0100
#define	INPUT_PULL_UP_DOWN			0b1000
				


#define	OUTPUT_SPEED_10MHZ_PP		0b0001
#define	OUTPUT_SPEED_10MHZ_OD		0b0101
#define	OUTPUT_SPEED_10MHZ_AFPP		0b1001
#define	OUTPUT_SPEED_10MHZ_AFOD		0b1101

#define	OUTPUT_SPEED_2MHZ_PP		0b0010
#define	OUTPUT_SPEED_2MHZ_OD		0b0110
#define	OUTPUT_SPEED_2MHZ_AFPP		0b1010
#define	OUTPUT_SPEED_2MHZ_AFOD		0b1110

#define	OUTPUT_SPEED_50MHZ_PP		0b0011
#define	OUTPUT_SPEED_50MHZ_OD		0b0111
#define	OUTPUT_SPEED_50MHZ_AFPP		0b1011
#define	OUTPUT_SPEED_50MHZ_AFOD		0b1111


void MGPIO_voidSetPinDirection(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8MODE);

void MGPIO_voidSetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN , uint8 copy_uint8Value);

void MGPIO_voidWritePortValue(uint8 copy_uint8PORT , uint16 copy_uint16Value);

uint8 MGPIO_voidGetPinValue(uint8 copy_uint8PORT , uint8 copy_uint8PIN);

void MGPIO_voidLockPin(uint8 copy_uint8PORT , uint8 copy_uint8Pin , uint8 copy_PinStatus);

void MGPIO_voidTogglePin(uint8 Copy_uint8Port , uint8 Copy_uint8Pin);


#endif
