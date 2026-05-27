//
//  timers.c - функции работы со счетчиками (таймерами)
//

#include "timers.h"

uint16 timer[TI_TOTAL];

void IncrementTimers(void)
{
  int16 i;
  for (i = 0; i < TI_TOTAL; i++)
  {
    if (timer[i] == 0)  continue;
    (timer[i])--;
  }
}
