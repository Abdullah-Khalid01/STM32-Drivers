/************************************************************************
 *	 Date   : May 7, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 02
 ************************************************************************/
 
 #include "STD_TYPES.h"
 #include "BIT_MATH.h"
 
 #include "EXTI_interface.h"
 #include "EXTI_config.h"
 #include "EXTI_private.h"
 

 
 void MEXTI_voidInit()
 {
	  #if   EXTI_MODE == RISING
	  SET_BIT(EXTI -> RTSR , EXTI_LINE);
	  #elif EXTI_MODE == FALLING
	  SET_BIT(EXTI -> FTSR , EXTI_LINE);
	  #elif EXTI_MODE == ON_CHANGE
	  SET_BIT(EXTI -> RTSR , EXTI_LINE);
	  SET_BIT(EXTI -> FTSR , EXTI_LINE);
	  
	  #else
		  #error "Wrong Mode and Line Choics"
	  #endif
	  
	  /* Disable Interrupts */
	  EXTI -> IMR = 0;
 }
 
 void MEXTI_voidEnableEXTI(uint8 copy_uint8Line)
 {
	 SET_BIT(EXTI -> IMR , copy_uint8Line);
 }
 
 void MEXTI_voidDisableEXTI(uint8 copy_uint8Line)
 {
	 CLR_BIT(EXTI -> IMR , copy_uint8Line);
 }
 
 void MEXTI_voidSwTrig(uint8 copy_uint8Line)
 {
	 SET_BIT(EXTI -> SWIER , copy_uint8Line);
 }
 
 void MEXTI_voidSetSignalLatch(uint8 copy_uint8Line , uint8 copy_uint8Mode)
 {
	 switch(copy_uint8Mode)
	 {
		 case RISING	:
		 SET_BIT(EXTI -> RTSR , copy_uint8Line); /* copy_uint8Line NOT EXTI_LINE */
		 break;
		 
		 case FALLING	:
		 SET_BIT(EXTI -> FTSR , copy_uint8Line);
		 break;
		 
		 case ON_CHANGE	:
		 SET_BIT(EXTI -> RTSR , copy_uint8Line);
		 SET_BIT(EXTI -> FTSR , copy_uint8Line);
		 break;
		 
		 default: break;
	 }
 }
 void MEXTI_voidClearInterruptFlag(uint8 Copy_uint8EXTI)
 {
	 SET_BIT(EXTI ->PR,Copy_uint8EXTI);
 }
 
  void MEXTI_voidSetCallBack(void(*ptr)(void))
  {
	  EXTI0_CallBack = ptr;
  }
  
 void EXTI0_IRQHandler(void)
 {
	 EXTI0_CallBack();
	 MEXTI_voidClearInterruptFlag(0);
 }
