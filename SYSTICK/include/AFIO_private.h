/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/
#ifndef AFIO_PRIVATE_H
#define AFIO_PRIVATE_H

typedef struct
{
	uint32 EVCR;
	uint32 MAPR;
	uint32 EXTICR[4];
	uint32 MAPR2;
}AFIO_t;

#define AFIO ((volatile AFIO_t*) 0x40010000)


#endif
