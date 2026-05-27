//
//  timers.h - объ¤влени¤ счетчиков (таймеров)
//
#ifndef _TIMERS_H_
#define _TIMERS_H_

#include "typeDefs.h"

enum TimerEnum
{
  TI_START,
  TI_APZ_TimeOut,
  TI_IGNavrr,
  TI_IGNapz,
  TI_IGNapz1,
  TI_duty_2KF,
  TI_non_duty_2KF,
  TI_H42,
  TI_H43,
  TI_RS_ON,
  TI_RS_OFF,
  TI_SecKF_35mA,
//  TI_SecKF_Ign,
  TI_TOTAL
};

extern uint16 timer[];

#define _SetTimeOut_(tid,time)  (timer[(tid)] = (time))
#define _IsTimeOut_(tid)        (timer[(tid)] == 0)
#define _GetTime_()             ((NumberTick+19)/40)

void IncrementTimers(void);

#endif
