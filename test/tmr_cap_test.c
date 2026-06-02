/**
 * @file tmr_cap_test.c
 * @brief Функция тестирования функций таймеров
 * 
 */
#include "tmr_cap_test.h"
#include "tmr_cap_test.hpp"


void tmr_cap_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(tmr_cap_test_690_001);
#else
  tmr_cap_test_690_001();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief tmr_cap_test_690_001
 * @details ПТНУ203    Функция расчета оборотов по результатам захвата
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_690_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  //ASSERT
}
