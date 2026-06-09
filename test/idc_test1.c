/**
 * @file idc_test1.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test1.hpp"


extern uint8_t RcvBuffer[];
extern uint16_t RbPutP;
extern uint16_t RbGetP;
extern uint16_t virtual_pack_number;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


#define PRESET_1_CODE_IN_RcvBuffer(CODE, _GET_, _PUT_)  \
  RbGetP = _GET_;                                       \
  RbPutP = _PUT_;                                       \
  RcvBuffer[RbGetP] = CODE;

#define PRESET_2_CODE_IN_RcvBuffer(CODE, _GET_, _PUT_)  \
  RbGetP = _GET_;                                       \
  RbPutP = _PUT_;                                       \
  RcvBuffer[RbGetP] = START_OF_FRAME;                   \
  RcvBuffer[RbGetP+1] = CODE;


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//find_command

/**
 * @brief find_command_test_1 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка получения 4 байт
 * @param RbGetP = 0x04 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x06 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x55 - содержимое байта пакета START_OF_FRAME
 * @return result: Наличие ошибки
 */
void find_command_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = START_OF_FRAME; 
  PRESET_1_CODE_IN_RcvBuffer(code, 0x04, 0x06);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_2 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка получения 4 байт, Проверка получения 7 байт
 * @param RbGetP = 0x04 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x09 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x51 - содержимое байта пакета 
 * @return result: Наличие ошибки
 */
void find_command_test_2(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x51; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x04, 0x09);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_3 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка команды 0x51
 * @param RbGetP = 0x04 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x0F - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x51 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_3(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x51; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x04, 0x0F);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_4 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка получения 6 байт при коде команды 0x81 
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x05 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x81 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_4(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x81; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x05);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_5 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка команды 0x81
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x07 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x81 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_5(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x81; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x07);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_6 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка получения 8 байт при коде команды 0x80
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x07 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x80 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_6(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x80; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x07);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_7 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка команды 0x80
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x09 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x80 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_7(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x80; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x09);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_8 - ПТНУ286 Функция проверки команд от ИДК
 * @details Проверка обеспечения обработки команды от ИДК
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x09 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x56 - содержимое байта пакета
 * @return result: Наличие ошибки
 */
void find_command_test_8(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x56; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x09);

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(381);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////


/**
 * @brief find_command_test_9 - Проверка получения данных от ИДК 
 * @details Проверка определения доступности полного пакета на основе полученной длины
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x09 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x53 - содержимое байта пакета
 * @param RcvBuffer[0x02] = 0xFF - младший байт длины пакета
 * @param RcvBuffer[0x03] = 0xFF - старший байт длины пакета
 * @return result: Наличие ошибки
 */
void find_command_test_9(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x53; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x09);
  RcvBuffer[RbGetP+2] = 0xFF; // младший байт длины (Lenght)
  RcvBuffer[RbGetP+3] = 0xFF; // старший байт длины (Lenght)

  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  = error
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(382);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_10 - Проверка получения данных от ИДК 
 * @details Проверка прохождения проверки контрольной суммы для 0 и обработки команды
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x05 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x53 - содержимое байта пакета
 * @param RcvBuffer[0x02] = 0x02 - младший байт длины пакета
 * @param RcvBuffer[0x03] = 0x00 - старший байт длины пакета
 * @return result: Наличие ошибки
 */
void find_command_test_10(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x53; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x08);
  RcvBuffer[RbGetP+2] = 0x02; // младший байт длины (Lenght)
  RcvBuffer[RbGetP+3] = 0x00; // старший байт длины (Lenght)
  RcvBuffer[RbGetP+4] = 0x00; // младший байт контрольной суммы (CRC)
  RcvBuffer[RbGetP+5] = 0x00; // старший байт контрольной суммы (CRC)
    
  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 83; //  (CRC)
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(382);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_11 - Проверка получения данных от ИДК 
 * @details Проверка непрохождения сравнения контрольной суммы
 * @param RbGetP = 0x00 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x05 - указатель на помещаемый из приемника UART в буфер байт
 * @param code = 0x53 - содержимое байта пакета
 * @param RcvBuffer[0x02] = 0x00 - младший байт длины пакета
 * @param RcvBuffer[0x03] = 0x00 - старший байт длины пакета
 * @return result: Наличие ошибки
 */
void find_command_test_11(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t code = 0x53; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x00, 0x05);
  RcvBuffer[RbGetP+2] = 0x00; // младший байт длины (Lenght)
  RcvBuffer[RbGetP+3] = 0x00; // старший байт длины (Lenght)
  RcvBuffer[RbGetP+4] = 0x01; // младший байт контрольной суммы (CRC)
  RcvBuffer[RbGetP+5] = 0x00; // старший байт контрольной суммы (CRC)
    
  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0; //  (CRC)
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(382);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////


/**
 * @brief find_command_test_12 - Команды поступающие в БАРК от ИДК
 * @details Проверка формирования данных виртуального канала ИДК
 * @param RbGetP = 0x5 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x5 - указатель на помещаемый из приемника UART в буфер байт
 * @param virtual_pack_number = 1 - Номер очередного виртуального канала
 * @return virtual_pack_number: Номер очередного виртуального канала
 */
void find_command_test_12(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};
  uint16_t virtual_pack_number_s;

  //ARRANGE
  uint8_t code = 0x0; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x05, 0x05);
  virtual_pack_number = 1;
  virtual_pack_number_s = virtual_pack_number;
    
  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(383);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(virtual_pack_number, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}

/**
 * @brief find_command_test_13 - Команды поступающие в БАРК от ИДК
 * @details Проверка отсутстия действий при отсутствии данных
 * @param RbGetP = 0x5 - указатель на выбираемый байт данных в кольцевом буфере
 * @param RbPutP = 0x4 - указатель на помещаемый из приемника UART в буфер байт
 * @param virtual_pack_number = 1 - Номер очередного виртуального канала
 * @return virtual_pack_number: Номер очередного виртуального канала
 */
void find_command_test_13(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};
  uint16_t virtual_pack_number_s;

  //ARRANGE
  uint8_t code = 0x0; 
  PRESET_2_CODE_IN_RcvBuffer(code, 0x05, 0x04);
  virtual_pack_number = 1;
  virtual_pack_number_s = virtual_pack_number;
    
  //ACT
  result[0] = find_command();

  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(383);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(virtual_pack_number, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("find_command()", expected_result[0], result[0]);
  #endif

}
