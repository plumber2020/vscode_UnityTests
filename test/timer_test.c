/**
 * @file timer_test.c
 * @brief Функции тестирования таймеров
 * 
 */
#include "timer_test.h"
#include "timer_test.hpp"


void timer_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(timer_test_689_001);
#else
  timer_test_689_001();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief timer_test_689_001
 * @details Функция уменьшения активных таймеров
 *          
 * @param   TIMER_INDX    = TI_START  - Индекс выбранного таймера (enum TimerEnum)TI_START = 0
 * @param   TIMER_INIT    = 1         - Состояние инициализации (старта) таймера
 *                                      (0 - таймер не активен, 1 - таймер активен)  
 * @return  result        = Результат уменьшения активного таймера должен быть 
 *                          на 1 меньше чем перед применением инкрементирования
 * @return  result        = Результат уменьшения НЕактивного таймеров должен быть 
 *                          остаться 0
 */
void timer_test_689_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};
  uint16 timer_init = 1;

  //ARRANGE
  RESET_TESTED();
    _TESTED(TIMER_INDX)  = TI_START;
    _TESTED(TIMER_INIT)  = timer_init;
  SETUP_TESTED();

  //ACT
  _SetTimeOut_(_TESTED(TIMER_INDX),_TESTED(TIMER_INIT));

  //Инкрементирование активных таймеров
  IncrementTimers();
  result[0]          = timer[(_TESTED(TIMER_INDX))]; 
  
  //Инкрементирование НЕактивных таймеров (таймер уменьшился до нуля)
  IncrementTimers();
  result[1]          = timer[(_TESTED(TIMER_INIT))]; 

  //ASSERT
  expected_result[0] = timer_init - 1;
  expected_result[1] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(689);
    PRINT_PARAM(TIMER_INDX, ",");
    PRINT_PARAM(TIMER_INIT, ",");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("Active timer[0]", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("Not active timer[0]", expected_result[1], result[1]);
  #endif
}
