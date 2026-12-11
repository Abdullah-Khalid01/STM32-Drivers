/************************************************************************
 *	 Date   : May 7, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 02
 ************************************************************************/

 #ifndef EXTI_INTERFACE_H
 #define EXTI_INTERFACE_H
 
 void MEXTI_voidInit();
 
 void MEXTI_voidEnableEXTI(uint8 copy_uint8Line);
 
 void MEXTI_voidDisableEXTI(uint8 copy_uint8Line);
 
 void MEXTI_voidSwTrig(uint8 copy_uint8Line);
 
 void MEXTI_voidClearInterruptFlag(uint8 Copy_uint8EXTI);

 void MEXTI_voidSetSignalLatch(uint8 copy_uint8Line , uint8 copy_uint8Mode);
 
 void MEXTI_voidSetCallBack(void(*ptr)(void));

#define			RISING		 0
#define			FALLING		 1
#define			ON_CHANGE	 2

 #endif
