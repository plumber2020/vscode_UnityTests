/**
 * @file dac_test.c
 * @brief Функции тестирования ЦАП
 */
#include "dac_test.h"
#include "dac_test.hpp"


void dac_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(DAC_test_288_001);
  RUN_TEST(DAC_test_288_002);
  RUN_TEST(DAC_test_289_001);
  RUN_TEST(DAC_test_289_002);
#else
  DAC_test_288_001();
  DAC_test_288_002();
  DAC_test_289_001();
  DAC_test_289_002();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief   DAC_test_288_001
 * @details Инициализация ЦАП 1 
 * @param   DAC_CHANNEL             = 1             Номер канала ЦАП
 * @param   DAC_CODE                = 100           Входное значение ЦАП
 * @return  MDR_DAC->DAC1_DATA      = 100           Регистр уровня ЦАП_1
 * @return  MDR_RST_CLK->PER_CLOCK  = 0x00204.0000  Регистр тактирования ЦАП и порта E
 */
void DAC_test_288_001(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};
  MOCK_DEFINE(RST_CLK);
  MOCK_DEFINE(PORTE);
  MOCK_DEFINE(DAC);

  //ARRANGE
  RESET_TESTED();
    _TESTED(DAC_CHANNEL) = 1;
    _TESTED(DAC_CODE)    = 100;
    _TESTED(RST_PER_CLOCK) = (1UL << 18) | (1UL << 25);
  SETUP_TESTED();

  //ACT
  dac_init(_TESTED(DAC_CHANNEL), _TESTED(DAC_CODE));
  result[0] = MDR_DAC->DAC1_DATA; 
  result[1] = MDR_RST_CLK->PER_CLOCK; 

  //ASSERT
  expected_result[0] = _TESTED(DAC_CODE);
  expected_result[1] = _TESTED(RST_PER_CLOCK);
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(288);
    PRINT_PARAM(DAC_CHANNEL, ",");
    PRINT_PARAM(DAC_CODE, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("MDR_DAC->DAC1_DATA", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[1], result[1]);
    PRINT_RESULT("MDR_RST_CLK->PER_CLOCK", expected_result[1], result[1]);
  #endif
}

/**
 * @brief   DAC_test_288_002
 * @details Инициализация ЦАП 2 
 * @param   DAC_CHANNEL             = 2             Номер канала ЦАП
 * @param   DAC_CODE                = 100           Входное значение ЦАП
 * @return  MDR_DAC->DAC2_DATA      = 100           Регистр уровня ЦАП_2
 * @return  MDR_RST_CLK->PER_CLOCK  = 0x00204.0000  Регистр тактирования ЦАП и порта E
 */
void DAC_test_288_002(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};
  MOCK_DEFINE(RST_CLK);
  MOCK_DEFINE(PORTE);
  MOCK_DEFINE(DAC);

  //ARRANGE
  RESET_TESTED();
    _TESTED(DAC_CHANNEL) = 2;
    _TESTED(DAC_CODE)    = 100;
    _TESTED(RST_PER_CLOCK) = (1UL << 18) | (1UL << 25);
  SETUP_TESTED();

  //ACT
  dac_init(_TESTED(DAC_CHANNEL), _TESTED(DAC_CODE));
  result[0] = MDR_DAC->DAC2_DATA; 
  result[1] = MDR_RST_CLK->PER_CLOCK; 

  //ASSERT
  expected_result[0] = _TESTED(DAC_CODE);
  expected_result[1] = _TESTED(RST_PER_CLOCK);
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(288);
    PRINT_PARAM(DAC_CHANNEL, ",");
    PRINT_PARAM(DAC_CODE, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("MDR_DAC->DAC2_DATA", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[1], result[1]);
    PRINT_RESULT("MDR_RST_CLK->PER_CLOCK", expected_result[1], result[1]);
  #endif
}

/**
 * @brief   DAC_test_289_001
 * @details Функция записи кода в ЦАП микроконтроллера
 * @param   DAC_CHANNEL         = 1       Номер канала ЦАП
 * @param   DAC_CODE            = 100     Входное значение ЦАП
 * @return  MDR_DAC->DAC1_DATA  = 100     Регистр уровня ЦАП_1
 */
void DAC_test_289_001(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};
  MOCK_DEFINE(DAC);

  //ARRANGE
  RESET_TESTED();
    _TESTED(DAC_CHANNEL) = 1;
    _TESTED(DAC_CODE)    = 100;
  SETUP_TESTED();

  //ACT
  dac_write_code(_TESTED(DAC_CHANNEL), _TESTED(DAC_CODE));
  result[0] = MDR_DAC->DAC1_DATA; 

  //ASSERT
  expected_result[0] = 100;
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(289);
    PRINT_PARAM(DAC_CHANNEL, ",");
    PRINT_PARAM(DAC_CODE, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("MDR_DAC->DAC1_DATA", expected_result[0], result[0]);
  #endif
}

/**
 * @brief   DAC_test_289_002
 * @details Функция записи кода в ЦАП микроконтроллера
 * @param   DAC_CHANNEL         = 2       Номер канала ЦАП
 * @param   DAC_CODE            = 100     Входное значение ЦАП
 * @return  MDR_DAC->DAC2_DATA  = 100     Регистр уровня ЦАП_2
 */
void DAC_test_289_002(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};
  MOCK_DEFINE(DAC);

  //ARRANGE
  RESET_TESTED();
    _TESTED(DAC_CHANNEL) = 2;
    _TESTED(DAC_CODE)    = 100;
  SETUP_TESTED();

  //ACT
  dac_write_code(_TESTED(DAC_CHANNEL), _TESTED(DAC_CODE));
  result[0] = MDR_DAC->DAC2_DATA; 

  //ASSERT
  expected_result[0] = 100;
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(289);
    PRINT_PARAM(DAC_CHANNEL, ",");
    PRINT_PARAM(DAC_CODE, ",");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("MDR_DAC->DAC2_DATA", expected_result[0], result[0]);
  #endif
}

