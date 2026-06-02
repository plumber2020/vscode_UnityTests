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
  RUN_TEST(f_inputs_test_320_001);
  RUN_TEST(f_inputs_test_320_002);
  RUN_TEST(f_inputs_test_321_001);
  RUN_TEST(f_inputs_test_321_002);
  RUN_TEST(f_inputs_test_321_003);
#else
  f_inputs_test_320_001();
  f_inputs_test_320_002();
  f_inputs_test_321_001();
  f_inputs_test_321_002();
  f_inputs_test_321_003();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief f_inputs_test_320_001
 * @details ПТНУ201 Функция расчета оборотов ТК
 *          Тестируем канал измерения оборотов турбокомпрессора, 
 *          1) в режиме "НЕиспользования" канала результирующее значение оборотов не меняется
 *          2) при использовании "НЕсуществующего" канала, значение оборотов по-дефолту равно 163.83
 * @param   m2PSS_ValParams_Ntk_ch_is_use  =-1      Канал измерения оборотов турбокомпрессора: использование канала : -1 - выключает канал, 1 - включает канал
 * @param   m2PSS_ValParams_Ntk_ch_channel = 1      Канал измерения оборотов турбокомпрессора: номер канала, к которому подключен датчик оборотов турбокомпрессора (от 1 до 4)
 * @return  data_states_table.Ntk_1 = 2000;         Обороты турбокомпрессора после ГДК
 * @return  data_states_table.Ntk_1 = 163.83;       Обороты турбокомпрессора после ГДК
 */
void f_inputs_test_320_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_ch_is_use ) =-1;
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
    PRINT_TITLE(320);
    PRINT_PARAM(m2PSS_ValParams_Ntk_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[1], result[1]);
  #endif
  

}

/**
 * @brief f_inputs_test_320_002
 * @details ПТНУ202 Расчет оборотов ТК
 *          Тестируем канал измерения оборотов турбокомпрессора, в режиме "использования" канала,
 *          результирующее значение оборотов:
 *          1) установлено значение в соответствии с расчетным rpms, согласно функции calc_freq(...) в tmr_cap.c
 *          2) установлено значение 0, в случае превышения расчетного rpms > 163.83
 * @param   m2PSS_ValParams_Ntk_ch_is_use  = 1     Канал измерения оборотов турбокомпрессора: использование канала : -1 - выключает канал, 1 - включает канал
 * @return  data_states_table.Ntk_1 = 100;         Обороты турбокомпрессора после ГДК
 * @return  data_states_table.Ntk_1 = 0;           Обороты турбокомпрессора после ГДК
 */
void f_inputs_test_320_002(void)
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
  expected_result[1] = 0;   // rpms > 163.83 ==> 0
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(320);
    PRINT_PARAM(m2PSS_ValParams_Ntk_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ntk_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_321_001
 * @details ПТНУ202 Функция расчета свободной турбины
 *          Тестируем Канал измерения оборотов свободной турбины, 
 *          1) в режиме "НЕиспользования" канала результирующее значение оборотов не меняется
 *          2) при использовании "НЕсуществующего" канала, значение оборотов по-дефолту равно 163.83
 * @param   m2PSS_ValParams_Ntk_Ftm_ch_is_use  =-1     Канал измерения оборотов свободной турбины и Фикм: использование канала : -1 - выключает канал, 1 - включает канал
 * @param   m2PSS_ValParams_Ntk_Ftm_ch_channel = 1     Канал измерения оборотов свободной турбины и Фикм: номер канала, к которому подключен датчик оборотов (от 1 до 4)
 * @return  data_states_table.Ftm_in_1 = 2000;         Обороты свободной турбины
 * @return  data_states_table.Ftm_in_1 = 163.83;       Обороты свободной турбины
 */
void f_inputs_test_321_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) =-1;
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
    PRINT_TITLE(321);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_321_002
 * @details ПТНУ202 Функция расчета свободной турбины
 *          Тестируем канал измерения оборотов турбокомпрессора, в режиме "использования" канала,
 *          результирующее значение оборотов:
 *          1) установлено значение в соответствии с расчетным rpms, согласно функции calc_freq(...) в tmr_cap.c
 *          2) установлено значение в соответствии с расчетным Fikm, согласно функции calc_freq(...) в tmr_cap.c
 * @param   m2PSS_ValParams_Ntk_Ftm_ch_is_use  = 1  Канал измерения оборотов свободной турбины и Фикм: использование канала : -1 - выключает канал, 1 - включает канал
 * @return  data_states_table.Ftm_in_1 = 100;       Обороты свободной турбины
 * @return  data_states_table.Ftm_1 = 1.0;          Обороты Фикм
 */
void f_inputs_test_321_002(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 1;
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000;
  data_states_table.Ftm_1    = 2000;

  //ACT
  calc_Nvv_Ftm();
  result[0] = data_states_table.Ftm_in_1; 
  result[1] = data_states_table.Ftm_1; 

  //ASSERT
  expected_result[0] = 100;   // rpms < 163.83 ==> rpms
  expected_result[1] = 1.0f;
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(321);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_in_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}

/**
 * @brief f_inputs_test_321_003
 * @details ПТНУ202 Функция расчета свободной турбины
 *          Тестируем канал измерения оборотов турбокомпрессора, в режиме "использования" канала,
 *          результирующее значение оборотов:
 *          1) установлено значение 0, в случае превышения расчетного rpms > 163.83
 *          2) установлено значение в соответствии с расчетным Fikm, согласно функции calc_freq(...) в tmr_cap.c
 * @param   m2PSS_ValParams_Ntk_Ftm_ch_is_use  = 0  Канал измерения оборотов свободной турбины и Фикм: использование канала : -1 - выключает канал, 1 - включает канал
 * @return  data_states_table.Ftm_in_1 = 100;       Обороты свободной турбины
 * @return  data_states_table.Ftm_1 = 0;            Обороты свободной турбины
 */
void f_inputs_test_321_003(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use ) = 1;
    _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel) = 2;
  SETUP_TESTED();
  data_states_table.Ftm_in_1 = 2000;
  data_states_table.Ftm_1    = 2000;

  //ACT
  calc_Nvv_Ftm();
  result[1] = data_states_table.Ftm_in_1; 
  result[1] = data_states_table.Ftm_1; 

  //ASSERT
  expected_result[1] = 0;     //rpms > 163.83 ==> 0
  expected_result[1] = 2.0f;
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(321);
    PRINT_PARAM(m2PSS_ValParams_Ntk_Ftm_ch_is_use, ":");
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("data_states_table.Ftm_in_1", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("data_states_table.Ftm_1", expected_result[1], result[1]);
  #endif
}
