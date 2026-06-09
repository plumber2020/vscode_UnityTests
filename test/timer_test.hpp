/**
 * @file timer_test.hpp
 * @brief Тестирование таймеров
 * 
 */
#ifndef	_TIMER_TEST_HPP_
#define	_TIMER_TEST_HPP_

#include "tests.hpp"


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


#define _PROJ_NAME_689     "vikm468332010"
#define _PTNU_NAME_689     "ПТНУ263"
#define _FUNC_NAME_689     "IncrementTimers"


/** IncrementTimers_test_1
 *  ПТНУ263   Функция уменьшения активных таймеров
 *  ПО должно произвести уменьшение активных таймеров в соответствии с логикой:
 *  Уменьшить все активные таймеры
 */
static void IncrementTimers_test_1(void);  // Функция уменьшения активных таймеров

void timer_test_689(void)
{
#if !defined(coverageTest)
  RUN_TEST(IncrementTimers_test_1);
#else
  IncrementTimers_test_1();
#endif
}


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
