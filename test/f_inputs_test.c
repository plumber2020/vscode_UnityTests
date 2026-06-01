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
  RUN_TEST(f_inputs_test_1_002);
  RUN_TEST(f_inputs_test_2_001);
  RUN_TEST(f_inputs_test_2_002);
  RUN_TEST(f_inputs_test_2_003);
#else
  f_inputs_test_1_001();
  f_inputs_test_1_002();
  f_inputs_test_2_001();
  f_inputs_test_2_002();
  f_inputs_test_2_003();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief f_inputs_test_1_001
 * @details ПТНУ201 Функция расчета оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_1_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_ch_is_use ) = 0;
    _TESTED(m2PSS_ValParams_Ntk_ch_channel) = 1;
  SETUP_TESTED();
  data_states_table.Ntk_1 = 2000; // Обороты турбокомпрессора после ГДК

  //ACT
  calc_Ntk();
  result[0] = data_states_table.Ntk_1; 

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_ch_channel) = 10; // Не существующий канал
  SETUP_TESTED();
  data_states_table.Ntk_1 = 2000; // Обороты турбокомпрессора после ГДК

  //ACT
  calc_Ntk();
  result[1] = data_states_table.Ntk_1; 

  //ASSERT
  expected_result[0] = 2000;      // не изменилось
  expected_result[1] = 163.83;    // rpms = 163.83
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    PRINT_PARAM(m2PSS_ValParams_Ntk_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[1], result[1]);
  #endif
  

}

/**
 * @brief f_inputs_test_1_002
 * @details ПТНУ201 Функция расчета оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_1_002(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_ch_channel) = 1;
  SETUP_TESTED();
  data_states_table.Ntk_1 = 2000; // Обороты турбокомпрессора после ГДК

  //ACT
  calc_Ntk();
  result[0] = data_states_table.Ntk_1; 

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_ch_channel) = 2;
  SETUP_TESTED();
  data_states_table.Ntk_1 = 2000; // Обороты турбокомпрессора после ГДК

  //ACT
  calc_Ntk();
  result[1] = data_states_table.Ntk_1; 

  //ASSERT
  expected_result[0] = 100; // rpms < 163.83 ==> rpms
  expected_result[1] = 0;   //rpms > 163.83 ==> 0
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    PRINT_PARAM(m2PSS_ValParams_Ntk_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_2_001
 * @details ПТНУ202 Расчет оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_2_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 0;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 1;
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000; // Значение Фикм
  data_states_table.Ftm_1    = 2000; // Значение Фикм

  //ACT
  calc_Nvv_Ftm();
  result[0] = data_states_table.Ftm_in_1; 

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 10; // Не существующий канал
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000; // Значение Фикм
  data_states_table.Ftm_1    = 2000; // Значение Фикм

  //ACT
  calc_Nvv_Ftm();
  result[1] = data_states_table.Ftm_in_1; 

  //ASSERT
  expected_result[0] = 2000;      // не изменилось
  expected_result[1] = 163.83;    // rpms = 163.83
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(2);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_2_002
 * @details ПТНУ202 Расчет оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_2_002(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 1;
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000; // Значение Фикм
  data_states_table.Ftm_1    = 2000; // Значение Фикм

  //ACT
  calc_Nvv_Ftm();
  result[0] = data_states_table.Ftm_in_1; 
  result[1] = data_states_table.Ftm_1; 

  //ASSERT
  expected_result[0] = 100;   // rpms < 163.83 ==> rpms
  expected_result[1] = 1.0f;
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(2);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_in_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_2_002
 * @details ПТНУ202 Расчет оборотов ТК
 * @param   
 * @return  
 */
void f_inputs_test_2_003(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 2;
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000; // Значение Фикм
  data_states_table.Ftm_1    = 2000; // Значение Фикм

  //ACT
  calc_Nvv_Ftm();
  result[1] = data_states_table.Ftm_in_1; 
  result[1] = data_states_table.Ftm_1; 

  //ASSERT
  expected_result[1] = 0;     //rpms > 163.83 ==> 0
  expected_result[1] = 2.0f;
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(2);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_in_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}
