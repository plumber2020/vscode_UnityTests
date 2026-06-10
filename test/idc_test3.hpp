/**
 * @file idc_test3.hpp
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#ifndef	_IDC_TEST3_HPP_
#define	_IDC_TEST3_HPP_

#include "idc_test.hpp"


///////////////////////////////////////////////////////////////////////////////
//
/** @brief  idc
 *          Функция тестирования функций обмена с ИДК
 * ----------------------------------------------------------------------------
 * Номер требования	  Имя требования                          Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ429            Функция проверки размера СНП                        369
 * ПТНУ289            Функция валидации команд от ИДК                     370
 * ПТНУ290            Функция обработки команд от ИДК                     380
 * ----------------------------------------------------------------------------
 */
///////////////////////////////////////////////////////////////////////////////


//-----------------------------------------------------------------------------

#define _PROJ_NAME_369     "vikm468332010"
#define _PTNU_NAME_369     "ПТНУ429"
#define _FUNC_NAME_369     "Check_SNP_size"

/** idc_test_369
 *  ПТНУ429            Функция проверки размера СНП
 *  ПО должно обеспечивать проверку размера СНП в соответствии с логикой:
 *    Обеспечить проверку размера СНП
 */
static void Check_SNP_size_test_1(void);  // проверка размера СНП, произвольное стартовое положение в буфере
static void Check_SNP_size_test_2(void);  // проверка размера СНП, произвольное стартовое положение в буфере
static void Check_SNP_size_test_3(void);  // проверка размера СНП, несовпадающие значения
static void Check_SNP_size_test_4(void);  // проверка размера СНП, несовпадающие значения
static void Check_SNP_size_test_5(void);  // проверка размера СНП, инвертированное по байтам значение

void idc_test_369(void)
{
#if !defined(coverageTest)
  RUN_TEST(Check_SNP_size_test_1);
  RUN_TEST(Check_SNP_size_test_2);
  RUN_TEST(Check_SNP_size_test_3);
  RUN_TEST(Check_SNP_size_test_4);
  RUN_TEST(Check_SNP_size_test_5);
#else
  Check_SNP_size_test_1();
  Check_SNP_size_test_2();
  Check_SNP_size_test_3();
  Check_SNP_size_test_4();
  Check_SNP_size_test_5();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_370     "vikm468332010"
#define _PTNU_NAME_370     "ПТНУ289"
#define _FUNC_NAME_370     "CheckCommand"

/** idc_test_370
 *  ПТНУ289            Функция валидации команд от ИДК
 *  ПО должно обеспечивать валидацию команд от ИДК в соответствии с логикой:
 *    Проверить особые данные без привязки к длине 
 *    Произвести поиск в массиве известных команд
 *    Проверить код команды
 *    Проверить длину данных
 *    Произвести обработку неизвестной команды
 */
static void CheckCommand_test_1(void);  // проверка команд от ИДК, произвольные данные
static void CheckCommand_test_2(void);  // проверка команд от ИДК, недопустимая команда
static void CheckCommand_test_3(void);  // проверка команд от ИДК, несовпадение данных с установленными значениями

void idc_test_370(void)
{
#if !defined(coverageTest)
  RUN_TEST(CheckCommand_test_1);
  RUN_TEST(CheckCommand_test_2);
  RUN_TEST(CheckCommand_test_3);
#else
  CheckCommand_test_1();
  CheckCommand_test_2();
  CheckCommand_test_3();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_380     "vikm468332010"
#define _PTNU_NAME_380     "ПТНУ290"
#define _FUNC_NAME_380     "do_command"

/** idc_test_380
 *  ПТНУ290            Функция обработки команд от ИДК  
 *  ПО должно обеспечивать обработку команд от ИДК в соответствии с логикой:
 *    Проверить команду запись параметров в ОЗУ
 *    Проверить команду запись параметров во FLASH и ОЗУ
 *    Проверить команду Выдача параметров настройки из ОЗУ
 *    Проверить команду Выдача параметров настройки из FLASH
 *    Проверить команду Выдача идентификатора устройства из ОЗУ
 *    Проверить выбор структур переменных
 *    Вернуть код команды
 */
static void do_command_test_1(void);  // Проверить команду запись параметров в ОЗУ
static void do_command_test_2(void);  // Проверить команду запись параметров во FLASH и ОЗУ
static void do_command_test_3(void);  // Проверить команду Выдача параметров настройки из ОЗУ
static void do_command_test_4(void);  // Проверить команду Выдача параметров настройки из FLASH
static void do_command_test_5(void);  // Проверить команду Выдача идентификатора устройства из ОЗУ
static void do_command_test_6(void);  // Проверить выбор структур переменных
static void do_command_test_7(void);  // Возврат кода команды
static void do_command_test_8(void);  // Проверка команды записи параметров в ОЗУ, прохождение проверки размера SNP
static void do_command_test_9(void);  // Проверка пустого кода команды, некорректного кода команды

void idc_test_380(void)
{
#if !defined(coverageTest)
  RUN_TEST(do_command_test_1);
  RUN_TEST(do_command_test_2);
  RUN_TEST(do_command_test_3);
  RUN_TEST(do_command_test_4);
  RUN_TEST(do_command_test_5);
  RUN_TEST(do_command_test_6);
  RUN_TEST(do_command_test_7);
  RUN_TEST(do_command_test_8);
  RUN_TEST(do_command_test_9);
#else
  do_command_test_1();
  do_command_test_2();
  do_command_test_3();
  do_command_test_4();
  do_command_test_5();
  do_command_test_6();
  do_command_test_7();
  do_command_test_8();
  do_command_test_9();
#endif
}

#endif // _IDC_TEST3_HPP_
