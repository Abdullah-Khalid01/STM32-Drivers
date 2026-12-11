/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/
#ifndef EXTI_PRIVATE_H
#define EXTI_PRIVATE_H

typedef struct
{
	 uint32 IMR;
	 uint32 EMR;
	 uint32 RTSR;
	 uint32 FTSR;
	 uint32 SWIER;
	 uint32 PR;

}EXTI_t;


#define EXTI ((volatile EXTI_t*) 0x40010400 )

#define 		LINE0		 0
#define 		LINE1		 1
#define 		LINE2		 2
#define 		LINE3		 3
#define 		LINE4		 4
#define 		LINE5		 5
#define 		LINE6		 6
#define 		LINE7		 7
#define 		LINE8		 8
#define 		LINE9		 9
#define 		LINE10		 10
#define 		LINE11		 11
#define 		LINE12		 12
#define 		LINE13		 13
#define 		LINE14		 14
#define 		LINE15		 15



#endif
