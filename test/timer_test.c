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
  RUN_TEST(timer_test_1_001);
#else
  timer_test_1_001();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief 
 * @details Функция проверки инициализации ХП   
 * @param   EngState      = _COOL_INIT_   - Состояние двигателя и БАРК
 * @return  result        = _COOL_EXECUTE_
 */
void timer_test_1_001(void)
{
  uint16 result[2], expected_result[2];

  //ARRANGE
  RESET_TESTED();
    _TESTED(TIMER_INDX)  = TI_START;
    _TESTED(TIMER_INIT)  = 1;
  SETUP_TESTED();

  //ACT
  _SetTimeOut_(_TESTED(TIMER_INDX),_TESTED(TIMER_INIT));

  //Инкрементирование активных таймеров
  IncrementTimers();
  result[0]          = timer[(_TESTED(TIMER_INDX))]; 
  expected_result[0] = _TESTED(TIMER_INIT)-1;
  
  //Инкрементирование НЕактивных таймеров (таймер уменьшился до нуля)
  IncrementTimers();
  result[1]          = timer[(_TESTED(TIMER_INIT))]; 
  expected_result[1] = 0;

  //ASSERT

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    PRINT_PARAM(TIMER_INDX, ",");
    PRINT_PARAM(TIMER_INIT, ",");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_uRESULT("Active timer[0]", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_uRESULT("Not active timer[0]", expected_result[1], result[1]);
  #endif
}
