/**
 * @file idc_test.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test.hpp"
#include "idc_test1.hpp"

void idc_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(idc_test_369_001);
  RUN_TEST(idc_test_370_001);
  RUN_TEST(idc_test_371_001);
  RUN_TEST(idc_test_372_001);
  RUN_TEST(idc_test_373_001);
  RUN_TEST(idc_test_374_001);
  RUN_TEST(idc_test_375_001);
  RUN_TEST(idc_test_376_001);
  RUN_TEST(idc_test_377_001);
  RUN_TEST(idc_test_378_001);
  RUN_TEST(idc_test_379_001);
  RUN_TEST(idc_test_380_001);
  RUN_TEST(idc_test_381_001);
  RUN_TEST(idc_test_382_001);
  RUN_TEST(idc_test_383_001);
  RUN_TEST(idc_test_384_001);
  RUN_TEST(idc_test_385_001);
  RUN_TEST(idc_test_386_001);
  RUN_TEST(idc_test_387_001);
  RUN_TEST(idc_test_388_001);
#else
  idc_test_369_001();
  idc_test_370_001();
  idc_test_371_001();
  idc_test_372_001();
  idc_test_373_001();
  idc_test_374_001();
  idc_test_375_001();
  idc_test_376_001();
  idc_test_377_001();
  idc_test_378_001();
  idc_test_379_001();
  idc_test_380_001();
  idc_test_381_001();
  idc_test_382_001();
  idc_test_383_001();
  idc_test_384_001();
  idc_test_385_001();
  idc_test_386_001();
  idc_test_387_001();
  idc_test_388_001();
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

void idc_test_370_001(void) {}
void idc_test_371_001(void) {}
void idc_test_372_001(void) {}
void idc_test_373_001(void) {}
void idc_test_374_001(void) {}
void idc_test_375_001(void) {}
void idc_test_376_001(void) {}
void idc_test_377_001(void) {}
void idc_test_378_001(void) {}
void idc_test_379_001(void) {}
void idc_test_380_001(void) {}
void idc_test_381_001(void) {}
void idc_test_382_001(void) {}
void idc_test_383_001(void) {}
void idc_test_384_001(void) {}
void idc_test_385_001(void) {}
void idc_test_386_001(void) {}
void idc_test_387_001(void) {}
void idc_test_388_001(void) {}
