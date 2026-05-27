#ifndef	_TIMER_TEST_HPP_
#define	_TIMER_TEST_HPP_

#include "app/ctrl_engine/Control/mainDefs.h"
#include "app/ctrl_engine/Control/variables.h"
#include "../../low_level/msg_defs.h"
#include "../../low_level/d_outputs.h"
#include "../common/mcu/ve1t/drivers/port.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

///////////////////////////////////////////////////////////////////////////////
//
/** @brief  timer
 *          Функция уменьшения активных таймеров
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция
 * ----------------------------------------------------------------------------
 * ПТНУ263            IncrementTimers
 * ----------------------------------------------------------------------------
 */
///////////////////////////////////////////////////////////////////////////////

#include "app/ctrl_engine/Control/timers.h"

#define _PROJ_NAME_1     "vikm468332010"
#define _PTNU_NAME_1     "ПТНУ263"
#define _FUNC_NAME_1     "IncrementTimers"


/** Timer_test_1
 *  ПТНУ263   Функция уменьшения активных таймеров
 *  ПО должно произвести уменьшение активных таймеров в соответствии с логикой:
 *  Уменьшить все активные таймеры
 */
static void timer_test_1_001(void);  // Функция уменьшения активных таймеров

///////////////////////////////////////////////////////////////////////////////

enum TESTED_PARAM {
  //STATE ----------------------
    TIMER_INDX  // Индекс таймера
  , TIMER_INIT  // Инициализация таймера
  //TOTAL ----------------------
  , TESTED_PARAM_SIZE
};

typedef uint16 _tested_param_t[TESTED_PARAM_SIZE];

static _tested_param_t _tested_param;
static void reset_tested_param();
static void setup_tested_param();
static void update_tested_output_param();

///////////////////////////////////////////////////////////////////////////////

void reset_tested_param() {
  memset(_tested_param, 0, sizeof(_tested_param_t)); 
}
void setup_tested_param() {
}
void update_tested_output_param() {
}



#endif // _TIMER_TEST_HPP_
