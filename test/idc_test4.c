/**
 * @file idc_test4.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test4.hpp"
//#include "../bark/vikm468332010/app/idc/idc.h"
#include "assert.h"

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
uint8_t* buff_create(uint8_t* real_addr, uint16_t real_len) {
  for (int8_t i = 0; i < real_len; i++) { *(real_addr + i) = (0x11 * i)&0xff; }
  return real_addr;
}
uint16_t buff_crc(uint8_t* _addr, uint16_t _len) {
  uint16_t crc = 0;
  for (int8_t i = 4/*TITLE_LEN*/; i<_len - 2/*CRC_LEN*/; i++) 
    crc += *(_addr + i);
  return crc;
}

#define REAL_BUFF_CREATE(LEN)                                      \
  uint8_t  real_ch[LEN];                                           \
  uint16_t real_len = LEN;                                         \
  uint8_t* real_addr = buff_create(real_ch, real_len);

#define VIRT_BUFF_CREATE(LEN)                                      \
  uint8_t  virt_ch[LEN];                                           \
  uint16_t virtual_len = LEN;                                      \
  uint8_t* virtual_addr = buff_create(virt_ch, virtual_len);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief create_idc_frame_test_1  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных, получить номер следующего блока пакета
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x12 - размер структуры пакета виртуального канала
 * @param real_len = 0x8 - размер структуры пакета основного канала
 * @param virt_pack_num = 2 - номер блока пакета виртуального канала (начиная с 0)
 * @return 3 Номер следующего блока пакета виртуального канала (либо следующий, либо 0, если пакет передан)
 */
void create_idc_frame_test_1(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x8);  // ==> real_addr,    real_len
  VIRT_BUFF_CREATE(0x12); // ==> virtual_addr, virtual_len
  uint16_t virt_pack_num = 2;
  assert(real_len > 6);   // ограничение на минимальный размер пакета

  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = 3;
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_pVALUE(virtual_addr, ",");
    PRINT_pVALUE(real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE(real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("result", expected_result[0], result[0]);
  #endif

}

/**
 * @brief create_idc_frame_test_2  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных, получить 0 - пакет передан
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x1 - размер структуры пакета виртуального канала
 * @param real_len = 0x8 - размер структуры пакета основного канала
 * @param virt_pack_num = 2 - номер блока пакета виртуального канала (начиная с 0)
 * @return 0 пакет передан
 */
void create_idc_frame_test_2(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x8);  // ==> real_addr,    real_len
  VIRT_BUFF_CREATE(0x01); // ==> virtual_addr, virtual_len
  uint16_t virt_pack_num = 2;
  assert(real_len > 6);   // ограничение на минимальный размер пакета

  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_pVALUE(virtual_addr, ",");
    PRINT_pVALUE(real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE(real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("result", expected_result[0], result[0]);
  #endif

}

/**
 * @brief create_idc_frame_test_3  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных, проверка верности заголовка пакета
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x1 - размер структуры пакета виртуального канала
 * @param real_len = 0xF - размер структуры пакета основного канала
 * @param virt_pack_num = 2 - номер блока пакета виртуального канала (начиная с 0)
 * @return result: последовательность первых 4-х байт пакета
 */
void create_idc_frame_test_3(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x0F); // ==> real_addr,    real_len
  VIRT_BUFF_CREATE(0x01); // ==> virtual_addr, virtual_len
  uint16_t virt_pack_num = 2;
  assert(real_len > 6);   // ограничение на минимальный размер пакета

  //ACT
  create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  result[0] = *(uint32_t*)real_addr; 

  //ASSERT
  uint16 _len = real_len - 6; 
  expected_result[0]   
      = ((uint8_t)START_OF_FRAME << 0) 
      + ((uint8_t)TYPE_OF_FRAME  << 8) 
      + (((uint8_t)(_len>>8))    <<16)
      + (((uint8_t)_len)         <<24);

  PRINT_ONLY_TEST_ASSERT(UINT32);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_pVALUE(virtual_addr, ",");
    PRINT_pVALUE(real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE(real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_RESULT("result", expected_result[0], result[0]);
  #endif

}

/**
 * @brief create_idc_frame_test_4  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных, проверка контрольной суммы
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x12 - размер структуры пакета виртуального канала
 * @param real_len = 0x16 - размер структуры пакета основного канала
 * @param virt_pack_num = 2 - номер блока пакета виртуального канала (начиная с 0)
 * @return result: контрольная сумма пакета
 */
void create_idc_frame_test_4(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x16); // ==> real_addr,    real_len
  VIRT_BUFF_CREATE(0x12); // ==> virtual_addr, virtual_len
  uint16_t virt_pack_num = 2;
  assert(real_len > 6);   // ограничение на минимальный размер пакета

  //ACT
  create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  result[0] 
      = ( *(real_addr + real_len - 1)<<8 )
      + ( *(real_addr + real_len - 2)<<0 );

  //ASSERT
  expected_result[0] = buff_crc(real_addr, real_len);
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_pVALUE(virtual_addr, ",");
    PRINT_pVALUE(real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE(real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("result", expected_result[0], result[0]);
  #endif

}

/**
 * @brief create_idc_frame_test_5  - ПТНУ300    Функция создания пакета с данными для ИДК
 * @details Сформировать заголовок пакета данных, 0 - номер блока пакета виртуального канала
 * @param virtual_addr - адрес структуры виртуального канала
 * @param real_addr    - адрес структуры пакета основного канала
 * @param virtual_len = 0x12 - размер структуры пакета виртуального канала
 * @param real_len = 0x16 - размер структуры пакета основного канала
 * @param virt_pack_num = 0 - номер блока пакета виртуального канала (начиная с 0)
 * @return result[1:0]: [заголовок пакета виртуального канала, 0 пакет передан]
 */
void create_idc_frame_test_5(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  REAL_BUFF_CREATE(0x16); // ==> real_addr,    real_len
  VIRT_BUFF_CREATE(0x12); // ==> virtual_addr, virtual_len
  uint16_t virt_pack_num = 0;
  assert(real_len > 6); // ограничение на минимальный размер пакета

  //ACT
  result[0] = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  uint8_t* ptr = real_addr + real_len - 8; /* на конец пакета - (6 байт -виртуальный + 2 -CRC) */
  uint8_t  len = 6;
  mem_cpy(result + 2, ptr, len); 

  //ASSERT
  extern uint8_t *p_vph; //Указатель на заголовок пакета виртуального канала
  mem_cpy(expected_result + 2, p_vph, 6); 

  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(371);
    PRINT_pVALUE(virtual_addr, ",");
    PRINT_pVALUE(real_addr, ",");
    PRINT_VALUE(virtual_len, ",");
    PRINT_VALUE(real_len, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("result", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("result", expected_result[1], result[1]);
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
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
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

}
