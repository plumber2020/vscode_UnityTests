/**
 * @file idc_test.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test.hpp"


void idc_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(idc_test_369_001);
#else
  idc_test_369_001();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief idc_test_369_001
 * @details Функция проверки размера СНП
 *          
 * @param   
 * @param   
 * @return  
 * @return  
 */
void idc_test_369_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};
  // uint16 timer_init = 1;

  // //ARRANGE
  // RESET_TESTED();
  //   _TESTED(TIMER_INDX)  = TI_START;
  //   _TESTED(TIMER_INIT)  = timer_init;
  // SETUP_TESTED();

  // //ACT
  // _SetTimeOut_(_TESTED(TIMER_INDX),_TESTED(TIMER_INIT));

  // //Инкрементирование активных таймеров
  // IncrementTimers();
  // result[0]          = timer[(_TESTED(TIMER_INDX))]; 
  
  // //Инкрементирование НЕактивных таймеров (таймер уменьшился до нуля)
  // IncrementTimers();
  // result[1]          = timer[(_TESTED(TIMER_INIT))]; 

  // //ASSERT
  // expected_result[0] = timer_init - 1;
  // expected_result[1] = 0;
  // PRINT_ONLY_TEST_ASSERT(UINT16);
  
  // #if !defined(coverageTest)
  //   PRINT_TITLE(1);
  //   PRINT_PARAM(TIMER_INDX, ",");
  //   PRINT_PARAM(TIMER_INIT, ",");
  //   TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
  //   PRINT_RESULT("Active timer[0]", expected_result[0], result[0]);
  //   TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
  //   PRINT_RESULT("Not active timer[0]", expected_result[1], result[1]);
  // #endif
}
