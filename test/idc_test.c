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

uint16_t create_idc_frame(uint8_t volatile* virtual_addr, uint8_t* real_addr, uint16_t virtual_len, uint16_t real_len, uint16_t virt_pack_num);
void send_data_to_idc(uint16_t virt_pack_num);
uint16_t do_command(uint16_t RbGetP, uint16_t lenght);
void set_virtual_channel_data(uint8_t *src, uint16_t lenght, uint8_t pack_type);
void write_ram(uint16_t start, uint8_t *data, uint16_t lenght);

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

  //ARRANGE
  uint8_t res;
  uint16_t buf;
  uint16_t lenght_snp;
  //ACT
  res = Check_SNP_size(buf, lenght_snp);
  //ASSERT
}

void idc_test_370_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  int res;
  uint16_t Cmd;
  uint16_t Len;
  //ACT
  res = CheckCommand(Cmd, Len);
  //ASSERT
}

void idc_test_371_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_373_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_374_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_375_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_376_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_377_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_378_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

void idc_test_379_001(void)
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
  res = create_idc_frame(virtual_addr, real_addr, virtual_len, real_len, virt_pack_num);
  //ASSERT
}

//-----------------------------------------------------------------------------

void idc_test_380_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t res;
  uint16_t RbGetP;
  uint16_t lenght;
  //ACT
  res = do_command(RbGetP, lenght);
  //ASSERT
}

void idc_test_381_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16 res;
  //ACT
  res = find_command();
  //ASSERT
}

void idc_test_382_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16 res;
  //ACT
  res = find_command();
  //ASSERT
}

void idc_test_383_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16 res;
  //ACT
  res = find_command();
  //ASSERT
}

void idc_test_384_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t virt_pack_num;
  //ACT
  send_data_to_idc(virt_pack_num);
  //ASSERT
}

void idc_test_385_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t *src;
  uint16_t lenght;
  uint8_t pack_type;
  //ACT
  set_virtual_channel_data(src, lenght, pack_type);
  //ASSERT
}

void idc_test_386_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  start_send_data_idc();
  //ASSERT
}

void idc_test_387_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t data;
  //ACT
  uart_post_irq_handler(data);
  //ASSERT
}

void idc_test_388_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t start; 
  uint8_t *data;
  uint16_t lenght;
  //ACT
  write_ram(start, data, lenght);
  //ASSERT
}
