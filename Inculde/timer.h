#ifndef _TIMER_H_
#define _TIMER_H_

#include    "base.h"

void  Init_Timer   ( void );
uint32_t   Elapsed      (uint32_t time );
uint32_t   GetElapsed   (uint32_t time1, uint32_t time2);
uint32_t   GetTickCount (void);
void  wait_ms      ( uint32_t time );

#endif


