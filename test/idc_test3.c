/**
 * @file idc_test3.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test3.hpp"


extern uint8_t RcvBuffer[];

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


#define PRESET_LENGTH_BUF(val)  \
  uint16_t length_buf = val;    \
  RcvBuffer[(buf-2)&(UART_RXD_SIZE-1)] = length_buf & 0xff; \
  RcvBuffer[(buf-1)&(UART_RXD_SIZE-1)] = length_buf >> 8; 

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//Check_SNP_size


/**
 * @brief Check_SNP_size_test_1
 * @details проверка размера СНП, произвольное стартовое положение в буфере        
 * @param buf = 0xf - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xf0d0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void Check_SNP_size_test_1(void)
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
 * @brief Check_SNP_size_test_2
 * @details проверка размера СНП, произвольное стартовое положение в буфере        
 * @param buf = 0x0fff - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xf0d0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void Check_SNP_size_test_2(void)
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
 * @brief Check_SNP_size_test_3
 * @details проверка размера СНП, несовпадающие значения          
 * @param buf = 0x00ff - позиция в буфере
 * @param length_snp = 0x00ff - размер СНП
 * @param length_buf = 0xf    - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void Check_SNP_size_test_3(void)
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
 * @brief Check_SNP_size_test_4
 * @details проверка размера СНП, несовпадающие значения
 * @param buf = 0xf0f0 - позиция в буфере
 * @param length_snp = 0x00ff - размер СНП
 * @param length_buf = 0xf    - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void Check_SNP_size_test_4(void)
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
 * @brief Check_SNP_size_test_5
 * @details проверка размера СНП, инвертированное по байтам значение          
 * @param buf = 0xfff - позиция в буфере
 * @param length_snp = 0xf0d0 - размер СНП
 * @param length_buf = 0xd0f0 - размер, записываемый в буфер
 * @return check_SNP_size(buf, length_snp): 1 - соответствие размера СНП размеру из буфера, 0 - несоответствие размеров
 */
void Check_SNP_size_test_5(void)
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
///////////////////////////////////////////////////////////////////////////////
//CheckCommand

extern const CMD_description CMDs[]; 

/**
 * @brief CheckCommand_test_1
 * @details проверка команд от ИДК
 * @param Cmd = 0x50 - произвольная команда
 * @param Len = 8    - произвольное длины команды
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void CheckCommand_test_1(void)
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
 * @brief CheckCommand_test_2
 * @details проверка команд от ИДК, недопустимая команда
 * @param Cmd_0 = 0x53 - недопустимая команда
 * @param Cmd_1 = 0x54 - недопустимая команда
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void CheckCommand_test_2(void)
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
 * @brief CheckCommand_test_3
 * @details проверка команд от ИДК, несовпадение данных с установленными значениями
 * @param Cmd = 0x50 - произвольная команда
 * @param Len = 1    - произвольное длины команды
 * @return CheckCommand(Cmd, Len): 1 - соответствие команде из буфера, 0 - несоответствие
 */
void CheckCommand_test_3(void)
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
///////////////////////////////////////////////////////////////////////////////
//do_command

#define PRESET_CODE_IN_RcvBuffer(CODE, A, B)            \
  RcvBuffer[(RbGetP+1) & (UART_RXD_SIZE - 1)] = CODE;   \
  RcvBuffer[(RbGetP+2)] = A;                            \
  RcvBuffer[(RbGetP+3)] = B;


/**
 * @brief do_command_test_1 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить команду запись параметров в ОЗУ
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x53 - код команды SET_RAM_DATA
 * @return result: Код команды
 */
void do_command_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = SET_RAM_DATA; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,1,0);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_2 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить команду запись параметров во FLASH и ОЗУ
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x53 - код команды SET_ROM_DATA
 * @return result: Код команды
 */
void do_command_test_2(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = SET_ROM_DATA; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,1,0);
  result[0] = do_command(RbGetP, lenght);
  PRESET_CODE_IN_RcvBuffer(code,0x8E,0x03);
  result[1] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  expected_result[1] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[1], result[1]);
  #endif

}

/**
 * @brief do_command_test_3 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить команду Выдача параметров настройки из ОЗУ
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x56 - код команды GET_RAM_DATA
 * @return result: Код команды
 */
void do_command_test_3(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = GET_RAM_DATA; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,1,0);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_4 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить команду Выдача параметров настройки из FLASH
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x57 - код команды GET_ROM_DATA
 * @return result: Код команды
 */
void do_command_test_4(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = GET_ROM_DATA; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,1,0);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_5 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить команду Выдача идентификатора устройства из ОЗУ
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x58 - код команды GET_DEV_NUMBER
 * @return result: Код команды
 */
void do_command_test_5(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = GET_DEV_NUMBER; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,0,0);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_6- ПТНУ290 Функция обработки команд от ИДК
 * @details Проверить выбор структур переменных
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code_1 = 0x59 - код команды VAR_GROUP_1
 * @param code_2 = 0x5960 - код команды VAR_GROUP_2
 * @return result: Код команды
 */
void do_command_test_6(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t  code_1 = VAR_GROUP_1; 
  uint8_t  code_2 = VAR_GROUP_2; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code_1,0,0);
  result[0] = do_command(RbGetP, lenght);
  PRESET_CODE_IN_RcvBuffer(code_2,0,0);
  result[1] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = VAR_GROUP_1;
  expected_result[1] = VAR_GROUP_2;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code_1, ",");
    PRINT_VALUE(code_2, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[1], result[1]);
  #endif

}

/**
 * @brief do_command_test_7 - ПТНУ290 Функция обработки команд от ИДК
 * @details Возврат кода команды
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0xFF - код команды
 * @return result: Код команды
 */
void do_command_test_7(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;    //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = 0xFF; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,0,0);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_8 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверка команды записи параметров в ОЗУ, прохождение проверки размера SNP
 * @param RbGetP = 0x4f - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code   = 0x53 - код команды SET_RAM_DATA
 * @return result: Код команды
 */
void do_command_test_8(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x4f;   //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code = SET_RAM_DATA; 

  //ACT
  PRESET_CODE_IN_RcvBuffer(code,0x8E,0x03);
  result[0] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
  #endif

}

/**
 * @brief do_command_test_9 - ПТНУ290 Функция обработки команд от ИДК
 * @details Проверка пустого кода команды, некорректного кода команды
 * @param RbGetP = 0x0 - указатель на выбираемый байт данных в кольцевом буфере
 * @param lenght = 0xf0d0 - длина данных в кольцевом буфере
 * @param code_1 = 0x0  - код пустого кода команды
 * @param code_2 = 0x55 - код некорректного кода команды
 * @return result: Код команды
 */
void do_command_test_9(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t RbGetP = 0x0;   //ввод
  uint16_t lenght = 0xf0d0; //ввод
  uint8_t code_empty = 0x0; // код пустого кода команды
  uint8_t code_wrong = 0x55; // код некорректного кода команды

  //ACT
  PRESET_CODE_IN_RcvBuffer(code_empty,0x0,0x0);
  result[0] = do_command(RbGetP, lenght);
  PRESET_CODE_IN_RcvBuffer(code_wrong,0x1,0x0);
  result[1] = do_command(RbGetP, lenght);

  //ASSERT
  expected_result[0] = code_empty;
  expected_result[1] = code_wrong;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(380);
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(code_empty, ",");
    PRINT_VALUE(code_wrong, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("do_command(RbGetP, lenght)", expected_result[1], result[1]);
  #endif

}
