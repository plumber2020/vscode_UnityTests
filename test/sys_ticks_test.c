/**
 * @file sys_ticks_test.c
 * @brief Функции тестирования модуля sys_ticks
 */
#include "sys_ticks_test.h"
#include "sys_ticks_test.hpp"


void sys_ticks_MAIN(void)
{
  sys_ticks_test_685();
  sys_ticks_test_686();
  sys_ticks_test_687();
  sys_ticks_test_688();
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief   get_ms_value_test_1
 * @details Функция выдачи значения миллисекунд
 * @param   MS_CNT  = 100   Произвольное установленное значение счетчика sys_ticks
 * @return  ms_cnt  = 100   Текущее значение счетчика sys_ticks
 */
void get_ms_value_test_1(void) 
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(MS_CNT) = 100;
  SETUP_TESTED();

  //ACT
  result[0] = get_ms_value();

  //ASSERT
  expected_result[0] = _TESTED(MS_CNT);
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(685);
    PRINT_PARAM(MS_CNT, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("ms_cnt", expected_result[0], result[0]);
  #endif
}

//-----------------------------------------------------------------------------

/**
 * @brief   tmr_sys_ticks_init_test_1
 * @details Инициализация системного таймера
 * @param   
 * @return  
 */
void tmr_sys_ticks_init_test_1(void) 
{
  TEST_IGNORE_MESSAGE("NO HARDWARE TESTS");
}

//-----------------------------------------------------------------------------

/**
 * @brief   tmr_sys_ticks_post_irq_handler_test_1
 * @details Функция пост-обработки прерываний системного таймера
 * @param   MS_CNT  = 100   Произвольное установленное значение счетчика sys_ticks
 * @return  ms_cnt  = 101   Текущее значение счетчика sys_ticks после пост-обработки
 */
void tmr_sys_ticks_post_irq_handler_test_1(void) 
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(MS_CNT) = 100;
  SETUP_TESTED();

  //ACT
	tmr_sys_ticks_post_irq_handler();
  result[0] = get_ms_value();

  //ASSERT
  expected_result[0] = _TESTED(MS_CNT) + 1;
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(687);
    PRINT_PARAM(MS_CNT, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("ms_cnt", expected_result[0], result[0]);
  #endif
}

//-----------------------------------------------------------------------------

/**
 * @brief   wait_test_1
 * @details Функция формирования задержки кратной 1 мс
 * @param   MS_CNT  = 100   Произвольное установленное значение счетчика sys_ticks
 * @param   DELAY   = 10    Значение задержки счетчика sys_ticks
 * @return  ms_cnt  = 200   Текущее значение счетчика sys_ticks после задержки
 */
void wait_test_1(void) 
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(MS_CNT) = 100;
    _TESTED(DELAY) = 100;
  SETUP_TESTED();

  //ACT
  wait_FAKE(_TESTED(DELAY)); 
  result[0] = get_ms_value();

  //ASSERT
  expected_result[0] = _TESTED(MS_CNT) + _TESTED(DELAY);
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(688);
    PRINT_PARAM(MS_CNT, ","); 
    PRINT_PARAM(DELAY, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("ms_cnt", expected_result[0], result[0]);
  #endif
}
