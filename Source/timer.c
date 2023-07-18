#include "base.h"


void Init_Timer( void )
{
    /* Setup SysTick Timer for 1 msec interrupts  */
 //   SysTick_Config(SystemFrequency / 1000);
}


uint32_t Elapsed (uint32_t time)
{
    if (SysTick_cnt >= time)
        return (SysTick_cnt - time);
    else                                 
        return ((0xffffffff - time) + SysTick_cnt+1);
}

u32 GetElapsed (u32 time1, u32 time2)
{
    if (time1 >= time2) return (time1 - time2);
    else                return ((0xffffffff-time2) + time1+1);
}


uint32_t GetTickCount(void)
{
    return SysTick_cnt;
}

void wait_ms ( u32 time )
{
    volatile u32 now = GetTickCount();
    
    while ( Elapsed(now) < time )
    {
        //WatchDog();
    }
}
