/************************************************************************
 *	 Date   : Mar 29, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#ifndef SYSTICK_CONFIG_H
#define SYSTICK_CONFIG_H

#define		AHB		8000000				/* Depends on the clock of your system	*/
#define		AHB_8	1000000		



#define CLOCK					AHB_8	/* Choose between (AHB , AHB_8) 
										 * Note: AHB_8 indicates that AHB clock divided by 8
										 */
										 
										 
#define EXCEPTION_STATE			ON		/* Choose between ( ON , OFF ) */				 


#endif