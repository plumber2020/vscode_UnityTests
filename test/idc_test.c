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
  RUN_TEST(idc_test_369_002);
  RUN_TEST(idc_test_369_003);
  RUN_TEST(idc_test_369_004);
  RUN_TEST(idc_test_369_005);
  
  RUN_TEST(idc_test_370_001);
  RUN_TEST(idc_test_370_002);
  RUN_TEST(idc_test_370_003);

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
  idc_test_369_002();
  idc_test_369_003();
  idc_test_369_004();
  idc_test_369_005();
  
  idc_test_370_001();
  idc_test_370_002();
  idc_test_370_003();
  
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

uint16_t create_idc_frame(
  uint8_t volatile* virtual_addr, uint8_t* real_addr, 
  uint16_t virtual_len, uint16_t real_len, uint16_t virt_pack_num);
void send_data_to_idc(uint16_t virt_pack_num);
uint16_t do_command(uint16_t RbGetP, uint16_t lenght);
void set_virtual_channel_data(uint8_t *src, uint16_t lenght, uint8_t pack_type);
void write_ram(uint16_t start, uint8_t *data, uint16_t lenght);

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

//запись 2-х битов поля размер в буфер RcvBuffer
#define PRESET_LENGTH_BUF(val)  \
  uint16_t length_buf = val;    \
	extern uint8_t RcvBuffer[];   \
  RcvBuffer[(buf-2)&(UART_RXD_SIZE-1)] = length_buf & 0xff; \
  RcvBuffer[(buf-1)&(UART_RXD_SIZE-1)] = length_buf >> 8; 



/**
 * @brief idc_test_369_001
 * @details проверка размера СНП
 * 
 * @param buf = 0xf - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xf0d0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void idc_test_369_001(void)
{
  uint8 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t buf          = 0x000f;
  uint16_t lenght_snp   = 0xf0d0;
  PRESET_LENGTH_BUF(0xf0d0);
  
  //ACT
  result[0] = Check_SNP_size(buf, lenght_snp);

  //ASSERT
  expected_result[0] = 1; //- соответствие размера СНП размеру из буфера
  PRINT_ONLY_TEST_ASSERT(UINT8);

  #if !defined(coverageTest)
    PRINT_TITLE(369);
    PRINT_VALUE(buf, ",");
    PRINT_VALUE(lenght_snp, ",");
    PRINT_VALUE(length_buf, ":");
    TEST_ASSERT_EQUAL_UINT8(expected_result[0], result[0]);
    PRINT_RESULT("check_SNP_size(buf, length_snp)", expected_result[0], result[0]);
  #endif

}
/**
 * @brief idc_test_369_002
 * @details проверка размера СНП, произвольное стартовое положение в буфере
 *          
 * @param buf = 0x0fff - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xf0d0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void idc_test_369_002(void)
{
  uint8 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t buf          = 0x0fff;
  uint16_t lenght_snp   = 0xf0d0;
  PRESET_LENGTH_BUF(0xf0d0);

  //ACT
  result[0] = Check_SNP_size(buf, lenght_snp);

  //ASSERT
  expected_result[0] = 1; //- соответствие размера СНП размеру из буфера
  PRINT_ONLY_TEST_ASSERT(UINT8);

  #if !defined(coverageTest)
    PRINT_TITLE(369);
    PRINT_VALUE(buf, ",");
    PRINT_VALUE(lenght_snp, ",");
    PRINT_VALUE(length_buf, ":");
    TEST_ASSERT_EQUAL_UINT8(expected_result[0], result[0]);
    PRINT_RESULT("check_SNP_size(buf, length_snp)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief idc_test_369_003
 * @details проверка размера СНП, несовпадающие значения
 *          
 * @param buf = 0x00ff - позиция в буфере
 * @param length_snp = 0x00ff - размер СНП
 * @param length_buf = 0xf    - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void idc_test_369_003(void)
{
  uint8 result[2] = {0}, expected_result[2];

  //ARRANGE
  uint16_t buf          = 0x00ff;
  uint16_t lenght_snp   = 0x00ff;
  PRESET_LENGTH_BUF(0xf);

  //ACT
  result[0] = Check_SNP_size(buf, lenght_snp);

  //ASSERT
  expected_result[0] = 0; // - несоответствие размеров
  PRINT_ONLY_TEST_ASSERT(UINT8);

  #if !defined(coverageTest)
    PRINT_TITLE(369);
    PRINT_VALUE(buf, ",");
    PRINT_VALUE(lenght_snp, ",");
    PRINT_VALUE(length_buf, ":");
    TEST_ASSERT_EQUAL_UINT8(expected_result[0], result[0]);
    PRINT_RESULT("check_SNP_size(buf, length_snp)", expected_result[0], result[0]);
  #endif
}

/**
 * @brief idc_test_369_004
 * @details проверка размера СНП, несовпадающие значения, произвольное стартовое положение в буфере
 *          
 * @param buf = 0xf0f0 - позиция в буфере
 * @param length_snp = 0x00ff - размер СНП
 * @param length_buf = 0xf    - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void idc_test_369_004(void)
{
  uint8 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t buf          = 0xf0f0;
  uint16_t lenght_snp   = 0x00ff;
  PRESET_LENGTH_BUF(0xf);

  //ACT
  result[0] = Check_SNP_size(buf, lenght_snp);

  //ASSERT
  expected_result[0] = 0; // - несоответствие размеров
  PRINT_ONLY_TEST_ASSERT(UINT8);

  #if !defined(coverageTest)
    PRINT_TITLE(369);
    PRINT_VALUE(buf, ",");
    PRINT_VALUE(lenght_snp, ",");
    PRINT_VALUE(length_buf, ":");
    TEST_ASSERT_EQUAL_UINT8(expected_result[0], result[0]);
    PRINT_RESULT("check_SNP_size(buf, length_snp)", expected_result[0], result[0]);
  #endif
}

/**
 * @brief idc_test_369_005
 * @details проверка размера СНП, инвертированное по байтам значение
 *          
 * @param buf = 0xfff - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xd0f0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void idc_test_369_005(void)
{
  uint8 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t buf          = 0xfff;
  uint16_t lenght_snp   = 0xf0d0;
  PRESET_LENGTH_BUF(0xd0f0);

  //ACT
  result[0] = Check_SNP_size(buf, lenght_snp);

  //ASSERT
  expected_result[0] = 0; // - несоответствие размеров
  PRINT_ONLY_TEST_ASSERT(UINT8);

  #if !defined(coverageTest)
    PRINT_TITLE(369);
    PRINT_VALUE(buf, ",");
    PRINT_VALUE(lenght_snp, ",");
    PRINT_VALUE(length_buf, ":");
    TEST_ASSERT_EQUAL_UINT8(expected_result[0], result[0]);
    PRINT_RESULT("check_SNP_size(buf, length_snp)", expected_result[0], result[0]);
  #endif
}

///////////////////////////////////////////////////////////////////////////////

extern const CMD_description CMDs[]; 

/**
 * @brief idc_test_370_001
 * @details проверка команд от ИДК
 *          
 * @param Cmd = 0x50 - произвольная команда
 * @param Len = 8    - произвольное длины команды
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void idc_test_370_001(void)
{
  int result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t Cmd = 0x56;
  uint16_t Len = 0;

  //ACT
  result[0] = CheckCommand(Cmd, Len);

  //ASSERT
  expected_result[0] = 1;
  PRINT_ONLY_TEST_ASSERT(INT16);

  #if !defined(coverageTest)
    PRINT_TITLE(370);
    PRINT_VALUE(Cmd, ",");
    PRINT_VALUE(Len, ",");
    TEST_ASSERT_EQUAL_INT16(expected_result[0], result[0]);
    PRINT_RESULT("CheckCommand(Cmd, Len)", expected_result[0], result[0]);
  #endif
}

/**
 * @brief idc_test_370_002
 * @details проверка команд от ИДК, недопустимая команда
 *          
 * @param Cmd_0 = 0x53 - недопустимая команда
 * @param Cmd_1 = 0x54 - недопустимая команда
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void idc_test_370_002(void)
{
  int result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t Cmd_0 = 0x53, Cmd_1 = 0x54;
  uint16_t Len = 0;

  //ACT
  result[0] = CheckCommand(Cmd_0, Len);
  result[1] = CheckCommand(Cmd_1, Len);

  //ASSERT
  expected_result[0] = 0;
  expected_result[1] = 0;
  PRINT_ONLY_TEST_ASSERT(INT16);

  #if !defined(coverageTest)
    PRINT_TITLE(370);
    PRINT_VALUE(Cmd_0, ",");
    PRINT_VALUE(Cmd_1, ":");
    TEST_ASSERT_EQUAL_INT16(expected_result[0], result[0]);
    PRINT_RESULT("CheckCommand(Cmd, Len)", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_INT16(expected_result[1], result[1]);
    PRINT_RESULT("CheckCommand(Cmd, Len)", expected_result[1], result[1]);
  #endif
}

/**
 * @brief idc_test_370_003
 * @details проверка команд от ИДК, несовпадение данных с установленными значениями
 *          
 * @param Cmd = 0x50 - произвольная команда
 * @param Len = 1    - произвольное длины команды
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void idc_test_370_003(void)
{
  int result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t Cmd = 0x56;
  uint16_t Len = 1;

  //ACT
  result[0] = CheckCommand(Cmd, Len);

  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(INT16);

  #if !defined(coverageTest)
    PRINT_TITLE(370);
    PRINT_VALUE(Cmd, ",");
    PRINT_VALUE(Len, ",");
    TEST_ASSERT_EQUAL_INT16(expected_result[0], result[0]);
    PRINT_RESULT("CheckCommand(Cmd, Len)", expected_result[0], result[0]);
  #endif
}

///////////////////////////////////////////////////////////////////////////////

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
