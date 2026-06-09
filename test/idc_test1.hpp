/**
 * @file idc_test1.hpp
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#ifndef	_IDC_TEST1_HPP_
#define	_IDC_TEST1_HPP_

#include "idc_test.hpp"


/** @brief  idc
 *          Функция тестирования функций обмена с ИДК
 * ----------------------------------------------------------------------------
 * Номер требования	  Имя требования                          Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ286            Функция проверки команд от ИДК                      381
 * ПТНУ287            Проверка получения данных от ИДК                    382
 * ТВУ045.ТНУ001      Команды поступающие в БАРК от ИДК                   383
 * ----------------------------------------------------------------------------
 */


//-----------------------------------------------------------------------------

#define _PROJ_NAME_381     "vikm468332010"
#define _PTNU_NAME_381     "ПТНУ286"
#define _FUNC_NAME_381     "find_command"

/** idc_test_381
 *  ПТНУ286            Функция проверки команд от ИДК
 *  ПО должно обеспечивать проверку команд от ИДК в соответствии с логикой:
 *    Обеспечить проверку приема пакета в соответствии с ПТНУ287
 *    Обеспечить проверку команд от ИДК в соответствии с ПТНУ289
 *    Обработать команду от ИДК в соответствии с ПТНУ290
 */
static void find_command_test_1(void);  // Проверка получения 4 байт
static void find_command_test_2(void);  // Проверка получения 4 байт, Проверка получения 7 байт
static void find_command_test_3(void);  // Проверка команды 0x51
static void find_command_test_4(void);  // Проверка получения 6 байт при коде команды 0x81 
static void find_command_test_5(void);  // Проверка команды 0x81
static void find_command_test_6(void);  // Проверка получения 8 байт при коде команды 0x80
static void find_command_test_7(void);  // Проверка команды 0x80
static void find_command_test_8(void);  // Проверка обеспечения обработки команды от ИДК

void idc_test_381(void)
{
#if !defined(coverageTest)
  RUN_TEST(find_command_test_1);
  RUN_TEST(find_command_test_2);
  RUN_TEST(find_command_test_3);
  RUN_TEST(find_command_test_4);
  RUN_TEST(find_command_test_5);
  RUN_TEST(find_command_test_6);
  RUN_TEST(find_command_test_7);
  RUN_TEST(find_command_test_8);
#else
  find_command_test_1();
  find_command_test_2();
  find_command_test_3();
  find_command_test_4();
  find_command_test_5();
  find_command_test_6();
  find_command_test_7();
  find_command_test_8();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_382     "vikm468332010"
#define _PTNU_NAME_382     "ПТНУ287"
#define _FUNC_NAME_382     "find_command"

/** idc_test_382
 *  ПТНУ287            Проверка получения данных от ИДК
 *  ПО должно обеспечивать проверку получения данных от ИДК в соответствии с логикой:
 *    ЕСЛИ    Нет данных – не пришел пакет
 *    ТО      Сформировать данные виртуального канала ИДК в соответствии с ПТНУ288
 *    ИНАЧЕ   Ничего не делать
 */
static void find_command_test_9 (void);  // Проверка определения доступности полного пакета на основе полученной длины
static void find_command_test_10(void);  // Проверка прохождения проверки контрольной суммы для 0 и обработки команды
static void find_command_test_11(void);  // Проверка непрохождения сравнения контрольной суммы

void idc_test_382(void)
{
#if !defined(coverageTest)
  RUN_TEST(find_command_test_9 );
  RUN_TEST(find_command_test_10);
  RUN_TEST(find_command_test_11);
#else
  find_command_test_9 ();
  find_command_test_10();
  find_command_test_11();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_383     "vikm468332010"
#define _PTNU_NAME_383     "ТВУ045.ТНУ001"
#define _FUNC_NAME_383     "find_command"

/** idc_test_383
 *  ТВУ045.ТНУ001      Команды поступающие в БАРК от ИДК
 * 	ПО должно иметь возможность принимать команды data_states_table.K01_Imitation,
 *  Mkr_off и EmgStop от ИДК.
 */
static void find_command_test_12(void);  // Проверка формирования данных виртуального канала ИДК
static void find_command_test_13(void);  // Проверка отсутстия действий при отсутствии данных

void idc_test_383(void)
{
#if !defined(coverageTest)
  RUN_TEST(find_command_test_12);
  RUN_TEST(find_command_test_13);
#else
  find_command_test_12();
  find_command_test_13();
#endif
}


#endif // _IDC_TEST1_HPP_
