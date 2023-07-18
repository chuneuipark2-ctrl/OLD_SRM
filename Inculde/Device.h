#ifndef _DEVICE_H_
#define _DEVICE_H_

#include    "base.h"


#define		KEY_NONE			(0)
#define		KEY_ESC				(0x01)
#define		KEY_UP				(0x02)
#define		KEY_DN				(0x04)
#define		KEY_ENT				(0x08)
#define		KEY_UP_DN			(KEY_UP | KEY_DN)
#define		KEY_ESC_ENT		(KEY_ESC | KEY_ENT)
#define		KEY_ESC_UP		(KEY_ESC | KEY_UP)

extern  uint32_t    RX_HHT_KEY;

void    GotoXY (uint32_t X, uint32_t Y);
void WriteStringXY (uint32_t X, uint32_t Y, char * Str);
uint32_t    KeyScan (void);


extern int  SER_PutChar(int c);                               /* see Serial.c */


#endif


