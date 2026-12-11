
#ifndef HDAC_INTERFACE_H
#define HDAC_INTERFACE_H

/* 1- Don't forget to enable clock for used PORT
** 2- initialize systick
** 3- This driver supports up to 13-Bits DAC only if your device has more bits you have to define it
** 4- Bits: From 0 To 12
*/



void HDAC_voidInitDAC(void);

void HDAC_voidSetDACValue(void);


#endif
