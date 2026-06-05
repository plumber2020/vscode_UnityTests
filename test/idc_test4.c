/**
 * @file idc_test4.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test4.hpp"
#include "../bark/vikm468332010/app/idc/idc.h"

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
uint8_t* buff_create(uint8_t* real_addr, uint16_t real_len) {
  for (int8_t i = 0; i < real_len; i++) { *(real_addr + i) = (0x11 * i)&0xff; }
  return real_addr;
}

#define REAL_BUFF_CREATE(LEN)                                      \
  uint8_t  real_ch[LEN];                                           \
  uint16_t real_len = LEN;                                         \
  uint8_t* real_addr = buff_create(real_ch, real_len);

#define VIRT_BUFF_CREATE(LEN)                                      \
  uint8_t  virt_ch[LEN];                                           \
  uint16_t virt_len = LEN;                                         \
  uint8_t* virt_addr = buff_create(virt_ch, virt_len);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief idc_test_371_001  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x12 - размер структуры пакета виртуального канала
 * @param real_len = 0x8 - размер структуры пакета основного канала
 * @param virt_pack_num = 0x2 - номер блока пакета виртуального канала (начиная с 0)
 * @return Номер следующего блока пакета виртуального канала (либо следующий, либо 0, если пакет передан)
 */
void idc_test_371_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x8);
  VIRT_BUFF_CREATE(0x12);
  uint16_t virt_pack_num = 0x2;

  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = 3;
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_VALUE(virtual_addr, ",");
    PRINT_VALUE((uint32_t)real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE((uint32_t)real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("result", expected_result[0], result[0]);
  #endif

}

//-----------------------------------------------------------------------------

void idc_test_372_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t res;
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_373_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_374_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_375_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_376_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_377_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_378_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}

void idc_test_379_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t volatile* virtual_addr;
  uint8_t* real_addr;
  uint16_t virtual_len;
  uint16_t real_len;
  uint16_t virt_pack_num;
  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = ???;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}
