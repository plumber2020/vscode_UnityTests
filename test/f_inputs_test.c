#if(0)
/**
 * @file  f_inputs_test.c
 * @brief Функция расчета оборотов ТК
 * 
 */
#include "f_inputs_test.h"
#include "f_inputs_test.hpp"


void f_inputs_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(f_inputs_test_1_001);
  RUN_TEST(f_inputs_test_2_001);
#else
  f_inputs_test_1_001();
  f_inputs_test_2_001();
#endif
}

//!!! volatile TableOfDataAndStates data_states_table; //defined in main.c

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief fix_test_1_001
 * @details ПТНУ201 Функция расчета оборотов ТК
 * @param   
 * @return  
 */
void fix_test_1_001(void)
{
}

/**
 * @brief f_inputs_test_2_001
 * @details ПТНУ202 Расчет оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_2_001(void)
{
}

#endif
