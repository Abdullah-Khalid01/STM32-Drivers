/************************************************************************
 *	 Date   : Mar 28, 2022
 *   Author : Abdullah Khalid
 * 	 Version: 01
 ************************************************************************/


#ifndef SCB_INTERFACE_H
#define SCB_INTERFACE_H

/* Options :
 * MNVIC_GROUP_4_SUB_0
 * MNVIC_GROUP_3_SUB_1
 * MNVIC_GROUP_2_SUB_2
 * MNVIC_GROUP_1_SUB_3
 * MNVIC_GROUP_0_SUB_4
 */
void MSCB_voidDetermineGroupSub(uint32 Copy_uint32GruopSubNumber);

#define MNVIC_GROUP_4_SUB_0	0x05FA0300
#define MNVIC_GROUP_3_SUB_1	0x05FA0400
#define MNVIC_GROUP_2_SUB_2	0x05FA0500
#define MNVIC_GROUP_1_SUB_3	0x05FA0600
#define MNVIC_GROUP_0_SUB_4	0x05FA0700

#endif
