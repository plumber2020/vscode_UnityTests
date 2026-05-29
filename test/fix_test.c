/**
 * @file  fix_test.c
 * @brief Функции обработки 8-битного беззнакового параметра
 * 
 */
#include "fix_test.h"
#include "fix_test.hpp"


void fix_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(fix_test_1_001);
  RUN_TEST(fix_test_2_001);
  RUN_TEST(fix_test_3_001);
  RUN_TEST(fix_test_4_001);
#else
  fix_test_1_001();
  fix_test_2_001();
  fix_test_3_001();
  fix_test_4_001();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief 
 * @details ПТНУ087 Чтение 8-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_1_001(void)
{
  uint16 result[2], expected_result[2];

  //ARRANGE
  RESET_TESTED();
  _TESTED(FIX_INIT)  = 1;
  _TESTED(FIX_READ)  = 2;
  SETUP_TESTED();

  //ACT
  result[0] = _TESTED(FIX_READ);

  //ASSERT
  expected_result[0] = 1;
  TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);

}

/**
 * @brief 
 * @details ПТНУ088 Чтение 16-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_2_001(void)
{
}

/**
 * @brief fix_test_3_001
 * @details ПТНУ089 Чтение 32-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_3_001(void)
{
}

/**
 * @brief fix_test_4_001
 * @details ПТНУ081 Копирование параметров типа float
 * @param   
 * @return  
 */
void fix_test_4_001(void)
{
}
