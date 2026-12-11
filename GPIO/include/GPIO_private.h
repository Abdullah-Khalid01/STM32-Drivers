/************************************************/
/* Author : Abdullah Khalid                    */
/* Version: V02                               */
/* Date   : 24 FEB 2022                      */       
/********************************************/

#ifndef GPIO_PRIVATE_H
#define GPIO_PRIVATE_H


#define GPIO_HIGH			1
#define	GPIO_LOW			0

#define LOCK_PIN			0
#define UNLOCK_PIN			1

#define WRITE_VALUE			0
#define SET_BITS			1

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

					/* BASE ADDRESSES FOR PORTA, B, and C */
#define GPIOA_BASE_ADDRESS		0x40010800
#define GPIOB_BASE_ADDRESS		0x40010C00
#define GPIOC_BASE_ADDRESS		0x40011000

					/* REGISTERS ADDRESSES FOR PORTA */
#define GPIOA_CRL				*((uint32*)(GPIOA_BASE_ADDRESS + 0x00))
#define GPIOA_CRH				*((uint32*)(GPIOA_BASE_ADDRESS + 0x04))
#define GPIOA_IDR				*((uint32*)(GPIOA_BASE_ADDRESS + 0x08))
#define GPIOA_ODR				*((uint32*)(GPIOA_BASE_ADDRESS + 0x0C))
#define GPIOA_BSR				*((uint32*)(GPIOA_BASE_ADDRESS + 0x10))
#define GPIOA_BRR				*((uint32*)(GPIOA_BASE_ADDRESS + 0x14))
#define GPIOA_LCK				*((uint32*)(GPIOA_BASE_ADDRESS + 0x18))

					/* REGISTERS ADDRESSES FOR PORTB */
#define GPIOB_CRL				*((uint32*)(GPIOB_BASE_ADDRESS + 0x00))
#define GPIOB_CRH				*((uint32*)(GPIOB_BASE_ADDRESS + 0x04))
#define GPIOB_IDR				*((uint32*)(GPIOB_BASE_ADDRESS + 0x08))
#define GPIOB_ODR				*((uint32*)(GPIOB_BASE_ADDRESS + 0x0C))
#define GPIOB_BSR				*((uint32*)(GPIOB_BASE_ADDRESS + 0x10))
#define GPIOB_BRR				*((uint32*)(GPIOB_BASE_ADDRESS + 0x14))
#define GPIOB_LCK				*((uint32*)(GPIOB_BASE_ADDRESS + 0x18))

					/* REGISTERS ADDRESSES FOR PORTC */
#define GPIOC_CRL				*((uint32*)(GPIOC_BASE_ADDRESS + 0x00))
#define GPIOC_CRH				*((uint32*)(GPIOC_BASE_ADDRESS + 0x04))
#define GPIOC_IDR				*((uint32*)(GPIOC_BASE_ADDRESS + 0x08))
#define GPIOC_ODR				*((uint32*)(GPIOC_BASE_ADDRESS + 0x0C))
#define GPIOC_BSR				*((uint32*)(GPIOC_BASE_ADDRESS + 0x10))
#define GPIOC_BRR				*((uint32*)(GPIOC_BASE_ADDRESS + 0x14))
#define GPIOC_LCK				*((uint32*)(GPIOC_BASE_ADDRESS + 0x18))


#endif
