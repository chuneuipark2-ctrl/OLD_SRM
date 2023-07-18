#ifndef _RTC_H_
#define _RTC_H_

#include "base.h"


void RTC_SetDateTime(RTC_DateTypeDef* RTC_Date, RTC_TimeTypeDef* RTC_Time);
void RTC_DateTimeShow(void);
void RTC_AlarmShow(void);
void InitRTC(void);


extern RTC_TimeTypeDef  RTC_TimeStructure;
extern RTC_DateTypeDef  RTC_DateStructure;


#endif


