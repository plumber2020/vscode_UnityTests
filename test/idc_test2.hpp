/**
 * @file idc_test2.hpp
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#ifndef	_IDC_TEST2_HPP_
#define	_IDC_TEST2_HPP_

#include "idc_test.hpp"


/** @brief  idc
 *          Функция тестирования функций обмена с ИДК
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция                     Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ292            send_data_to_idc                        384
 * ПТНУ288            set_virtual_channel_data                385
 * ПТНУ291            start_send_data_idc                     386
 * ПТНУ430            uart_post_irq_handler                   387
 * ПТНУ431            write_ram                               388
 * ----------------------------------------------------------------------------
 */


///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////


#define _PROJ_NAME_384     "vikm468332010"
#define _PTNU_NAME_384     "ПТНУ292"
#define _FUNC_NAME_384     "send_data_to_idc"

/** idc_test_384
 *  ПТНУ292            Функция выдачи данных в ИДК
 *  ПО должно обеспечивать выдачу данных в ИДК в соответствии с логикой:
 *    Инициализировать выходной поток в соответствии с ПТНУ293
 *    Вычислить из структуры значений данных и числа бит этих данных для передачи по RS в соответствии с ПТНУ294
 *    Выровнять нулями на границу байта в соответствии с ПТНУ299
 *    Создать пакет с данными для ИДК в соответствии с ПТНУ300
 *    Передать блок данных через UART при помощи DMA в соответствии с ПТНУ301
 */
static void send_data_to_idc_test_1(void);  // Проверка отправки данных с типом первой структуры группы переменных монторинга
static void send_data_to_idc_test_2(void);  // Проверка отправки данных с типом второй структуры группы переменных монторинга
static void send_data_to_idc_test_3(void);  // Проверка копирования при наличии пакетов
static void send_data_to_idc_test_4(void);  // Проверка внутренних вызовов функций

void idc_test_384(void)
{
#if !defined(coverageTest)
  RUN_TEST(send_data_to_idc_test_1);
  RUN_TEST(send_data_to_idc_test_2);
  RUN_TEST(send_data_to_idc_test_3);
  RUN_TEST(send_data_to_idc_test_4);
#else
  send_data_to_idc_test_1();
  send_data_to_idc_test_2();
  send_data_to_idc_test_3();
  send_data_to_idc_test_4();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_385     "vikm468332010"
#define _PTNU_NAME_385     "ПТНУ288"
#define _FUNC_NAME_385     "set_virtual_channel_data"

/** idc_test_385
 *  ПТНУ288            Функция формирования данных виртуального канала ИДК
 *  ПО должно обеспечивать проверку получения данных от ИДК в соответствии с логикой:
 *    Установить заголовок
 *    Установить тип пакета
 *    Установить длину пакета
 *    Установить адрес, с которого хранятся данные
 *    Установить КС в соответствии с ПТНУ069
 */
static void set_virtual_channel_data_test_1(void);  // Проверка заполнения пеараметров виртуального канала

void idc_test_385(void)
{
#if !defined(coverageTest)
  RUN_TEST(set_virtual_channel_data_test_1);
#else
  set_virtual_channel_data_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_386     "vikm468332010"
#define _PTNU_NAME_386     "ПТНУ291"
#define _FUNC_NAME_386     "start_send_data_idc"

/** idc_test_386
 *  ПТНУ291 Функция начала выдачи данных в ИДК
 *  ПО должно обеспечивать выдачу данных в ИДК в соответствии с логикой:
 *    Обеспечить выдачу данных в ИДК в соответствии с ПТНУ292
 */
static void start_send_data_idc_test_1(void);  // Функция начала выдачи данных в ИДК

void idc_test_386(void)
{
#if !defined(coverageTest)
  RUN_TEST(start_send_data_idc_test_1);
#else
  start_send_data_idc_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_387     "vikm468332010"
#define _PTNU_NAME_387     "ПТНУ430"
#define _FUNC_NAME_387     "uart_post_irq_handler"

/** idc_test_387
 *  ПТНУ430   Функция пост-обработки прерывания UART
 *  ПО должно обеспечивать обработку прерывания от UART в соответствии с логикой:
 *    Обеспечить сохранение полученных данных
 */
static void uart_post_irq_handler_test_1(void);  // Проверка обеспечения сохранения полученных данных из UART
static void uart_post_irq_handler_test_2(void);  // Проверка обеспечения сохранения полученных данных из UART

void idc_test_387(void)
{
#if !defined(coverageTest)
  RUN_TEST(uart_post_irq_handler_test_1);
  RUN_TEST(uart_post_irq_handler_test_2);
#else
  uart_post_irq_handler_test_1();
  uart_post_irq_handler_test_2();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_388     "vikm468332010"
#define _PTNU_NAME_388     "ПТНУ431"
#define _FUNC_NAME_388     "write_ram"

/** idc_test_388
 *  ПТНУ431   Функция записи данных от ИДК в ОЗУ 
 *  ПО должно обеспечивать запись данных от ИДК в ОЗУ в соответствии с логикой:
 *    Обеспечить сохранение полученных данных
 */
static void write_ram_test_1(void);  // Проверка записи данных от ИДК в ОЗУ посредством сверки буферов данных
static void write_ram_test_2(void);  // Проверка записи данных от ИДК в ОЗУ посредством сверки буферов данных

void idc_test_388(void)
{
#if !defined(coverageTest)
  RUN_TEST(write_ram_test_1);
  RUN_TEST(write_ram_test_2);
#else
  write_ram_test_1();
  write_ram_test_2();
#endif
}


#endif // _IDC_TEST2_HPP_
