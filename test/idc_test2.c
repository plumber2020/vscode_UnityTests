/**
 * @file idc_test2.c
 * @brief Функция тестирования функций обмена с ИДК
 * 
 */
#include "idc_test.h"
#include "idc_test2.hpp"


///////////////////////////////////////////////////////////////////////////////
//extern

extern uint8_t RcvBuffer[];
extern uint16_t RbPutP;
extern uint16_t RbGetP;
extern uint16_t virtual_pack_number;

extern bool DMA_free;
extern volatile uint8_t type_of_pkg;
extern volatile TableOfDataAndStates data_main_table; //???
extern VirtualPackageHeader vph;

/** 
 * Mock-Функции при тестирования функций обмена с ИДК
 * ----------------------------------------------------------------------------
 * Номер требования	  Mock-функция                  Тестирование согласно ПТНУ
 * ----------------------------------------------------------------------------
 * ПТНУ292            BitIoRewind                             ПТНУ293
 * ПТНУ292            PackBlock                               ПТНУ294
 * ПТНУ292            BitOutFlush                             ПТНУ299
 * ПТНУ292            xmt_block                               ПТНУ301
 * ----------------------------------------------------------------------------
 */
#include "idc_mock.h"

static bool flag_mock_BitIoRewind = 0;
static bool flag_mock_PackBlock = 0;
static bool flag_mock_BitOutFlush = 0;
static bool flag_mock_xmt_block = 0;

void BitIoRewind ( void ) { flag_mock_BitIoRewind = 1; }
void PackBlock (void *b, MONSTR_t *Desc) { flag_mock_BitIoRewind = 1; }
void BitOutFlush ( void ) { flag_mock_BitOutFlush = 1; }
bool xmt_block(void *data, uint16_t data_size) { flag_mock_BitIoRewind = 1; return 0; }


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief send_data_to_idc_test_1 - ПТНУ292            Функция выдачи данных в ИДК
 * @details Проверка отправки данных с типом первой структуры группы переменных монторинга
 * @param type_of_pkg = 0x59 - номер, соответствующий первой структуре группы переменных монторинга
 * @param virt_pack_num = 0x00 - Номер виртуального канала
 * @return result: поле num_of_str главной таблицы данных
 */
void send_data_to_idc_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  DMA_free = true;
  type_of_pkg = VAR_GROUP_1;
  uint16_t virt_pack_num = 0x00;

  //ACT
  send_data_to_idc(virt_pack_num);
//  result[0] = data_main_table.num_of_str;  //???
  DMA_free = true;

  //ASSERT
  expected_result[0] = 0x59; // (MONSTR_t *)monstr1
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(384);
    PRINT_VALUE(type_of_pkg, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("data_main_table.num_of_str", expected_result[0], result[0]);
  #endif

}

/**
 * @brief send_data_to_idc_test_2 - ПТНУ292            Функция выдачи данных в ИДК
 * @details Проверка отправки данных с типом второй структуры группы переменных монторинга
 * @param type_of_pkg = 0x60 - номер, соответствующий второй структуре группы переменных монторинга
 * @param virt_pack_num = 0x00 - Номер виртуального канала
 * @return result: поле num_of_str главной таблицы данных
 */
void send_data_to_idc_test_2(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  DMA_free = true;
  type_of_pkg = VAR_GROUP_2;
  uint16_t virt_pack_num = 0x00;

  //ACT
  send_data_to_idc(virt_pack_num);
//  result[0] = data_main_table.num_of_str;  //???
  DMA_free = true;

  //ASSERT
  expected_result[0] = 0x60; // (MONSTR_t *)monstr2
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(384);
    PRINT_VALUE(type_of_pkg, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("data_main_table.num_of_str", expected_result[0], result[0]);
  #endif

}

/**
 * @brief send_data_to_idc_test_3 - ПТНУ292            Функция выдачи данных в ИДК
 * @details Проверка копирования при наличии пакетов
 * @param type_of_pkg = 0x60 - номер, соответствующий второй структуре группы переменных монторинга
 * @param virt_pack_num = 0x01 - Номер виртуального канала
 * @return result: поле num_of_str главной таблицы данных
 */
void send_data_to_idc_test_3(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  DMA_free = true;
  type_of_pkg = VAR_GROUP_2;
  uint16_t virt_pack_num = 0x01;

  //ACT
  send_data_to_idc(virt_pack_num);
  //result[0] = data_main_table.num_of_str;  //???
  DMA_free = true;

  //ASSERT
  expected_result[0] = 0x60; // (MONSTR_t *)monstr2
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(384);
    PRINT_VALUE(type_of_pkg, ",");
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("data_main_table.num_of_str", expected_result[0], result[0]);
  #endif

}

/**
 * @brief send_data_to_idc_test_4 - ПТНУ292  Функция выдачи данных в ИДК
 * @details Проверка внутренних вызовов функций в соответствии с
 *          ПТНУ293, ПТНУ294, ПТНУ299, ПТНУ300, ПТНУ301
 * @param   virt_pack_num = 0x01 - Номер виртуального канала
 * @return  result - 0x1F - все вызовы функций выполнены
 */
void send_data_to_idc_test_4(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};
  
  flag_mock_BitIoRewind = 0;
  flag_mock_PackBlock   = 0;
  flag_mock_BitOutFlush = 0;
  flag_mock_xmt_block   = 0;

  bool flag_mock_create_idc_frame = 0;

  //ARRANGE
  DMA_free = true;
  type_of_pkg = VAR_GROUP_2;
  uint16_t virt_pack_num = 1;

  //ACT
  send_data_to_idc(virt_pack_num);
  flag_mock_create_idc_frame = (virt_pack_num == 2);
  result[0] =  flag_mock_BitIoRewind << 0
            || flag_mock_PackBlock   << 1
            || flag_mock_BitOutFlush << 2
            || flag_mock_create_idc_frame << 3
            || flag_mock_xmt_block   << 4;

  //ASSERT
  expected_result[0] = 0x1F; // все единицы
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(384);
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("result", expected_result[0], result[0]);
  #endif

}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

/**
 * @brief set_virtual_channel_data_test_1 ПТНУ288  Функция формирования данных виртуального канала ИДК
 * @details Проверка заполнения пеараметров виртуального канала
 * @param src[0] = 0xF - начало передаваемых на виртуальном канале данных
 * @param length = 0xFF - размер передаваемых данных
 * @param package_type = 0xF - тип передаваемого на виртуальном канале пакета
 * @return result: заголовок структуры для хранения данных для дополнительных пакетов
 * @return result: тип структуры для хранения данных для дополнительных пакетов
 * @return result: длина структуры для хранения данных для дополнительных пакетов
 * @return result: адрес данных структуры для хранения данных для дополнительных пакетов
 * @return result: контрольная сумма структуры для хранения данных для дополнительных пакетов
 */
void set_virtual_channel_data_test_1(void)
{
  uint32_t result[5] = {0}, expected_result[5] = {0};

  //ARRANGE
  uint8_t src[] = { 0x0F };
  uint16_t lenght = 0xFF;
  uint8_t package_type = 0xF;

  //ACT
  set_virtual_channel_data(src,lenght,package_type);
  result[0] = vph.header;
  result[1] = vph.type;
  result[2] = vph.lenght;
  result[3] = (uint32_t)vph.DataAddress;
  result[4] = vph.CRC;

  //ASSERT
		expected_result[0] = START_OF_FRAME;  // 0x55
		expected_result[1] = package_type;    // 0x0F
		expected_result[2] = lenght;          // 0xFF
		expected_result[3] = (uint32_t)src;   // source address
		expected_result[4] = crc16(0, src, lenght); // crc
    PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(385);
    PRINT_VALUE(src[0], ",");
    PRINT_VALUE(lenght, ",");
    PRINT_VALUE(package_type, ":");
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_xRESULT("vph.header", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT32(   expected_result[1], result[1]);
    PRINT_xRESULT("vph.type",   expected_result[1], result[1]);
    TEST_ASSERT_EQUAL_UINT32(   expected_result[2], result[2]);
    PRINT_xRESULT("vph.lenght", expected_result[2], result[2]);
    TEST_ASSERT_EQUAL_UINT32(   expected_result[3], result[3]);
    PRINT_xRESULT("vph.DataAddress", expected_result[3], result[3]);
    TEST_ASSERT_EQUAL_UINT32(   expected_result[4], result[4]);
    PRINT_xRESULT("vph.CRC",    expected_result[4], result[4]);
  #endif

}

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

/**
 * @brief start_send_data_idc_test_1 - ПТНУ291 Функция начала выдачи данных в ИДК
 * @details Проверка внутренних вызовов функций в соответствии с ПТНУ292
 * @param   virt_pack_num = 0x01 - Номер виртуального канала
 * @return  result - 0x1F - все вызовы функций выполнены
 */
void start_send_data_idc_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  flag_mock_BitIoRewind = 0;
  flag_mock_PackBlock   = 0;
  flag_mock_BitOutFlush = 0;
  flag_mock_xmt_block   = 0;

  bool flag_mock_create_idc_frame = 0;

  //ARRANGE
  DMA_free = true;
  type_of_pkg = VAR_GROUP_2;
  uint16_t virt_pack_num = 1;

  //ACT
  start_send_data_idc();
  flag_mock_create_idc_frame = (virt_pack_num == 2);
  result[0] =  flag_mock_BitIoRewind << 0
            || flag_mock_PackBlock   << 1
            || flag_mock_BitOutFlush << 2
            || flag_mock_create_idc_frame << 3
            || flag_mock_xmt_block   << 4;

  //ASSERT
  expected_result[0] = 0x1F; // все единицы
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(384);
    PRINT_VALUE(virt_pack_num, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("result", expected_result[0], result[0]);
  #endif

}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

/**
 * @brief uart_post_irq_handler_test_1 - ПТНУ430   Функция пост-обработки прерывания UART
 * @details Проверка обеспечения сохранения полученных данных из UART
 * @param data = 0xF0 - принятый по UART байт данных
 * @param RbPutP = 0x0FFF - указатель на помещаемый из приемника UART в буфер байт
 * @param RbGetP = 0x0000 - Указатель на выбираемый из буфера в канал байт
 * @return RbPutP: указатель на помещаемый из приемника UART в буфер байт
 */
void uart_post_irq_handler_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t data = 0xF0;
  RbPutP = 0x0FFF;
  RbGetP = 0x0000;

  //ACT
  uart_post_irq_handler(data);
  result[0] = RbPutP;
  
  //ASSERT
  expected_result[0] = 0x0FFF;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  RbPutP = 0x0FFF; //восстановление значения для PRINT
  #if !defined(coverageTest)
    PRINT_TITLE(387);
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(data, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("RbPutP", expected_result[0], result[0]);
  #endif

}

/**
 * @brief uart_post_irq_handler_test_2 - ПТНУ430   Функция пост-обработки прерывания UART
 * @details Проверка обеспечения сохранения полученных данных из UART
 * @param data = 0xF0 - принятый по UART байт данных
 * @param RbPutP = 0x00FF - указатель на помещаемый из приемника UART в буфер байт
 * @param RbGetP = 0x0000 - Указатель на выбираемый из буфера в канал байт
 * @return RbPutP: указатель на помещаемый из приемника UART в буфер байт
 */
void uart_post_irq_handler_test_2(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t data = 0xF0;
  RbPutP = 0x00FF;
  RbGetP = 0x0000;

  //ACT
  uart_post_irq_handler(data);
  result[0] = RbPutP;
  
  //ASSERT
  expected_result[0] = 0x0100;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  RbPutP = 0x00FF; //восстановление значения для PRINT
  #if !defined(coverageTest)
    PRINT_TITLE(387);
    PRINT_VALUE(RbPutP, ",");
    PRINT_VALUE(RbGetP, ",");
    PRINT_VALUE(data, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("RbPutP", expected_result[0], result[0]);
  #endif

}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

static bool equal_to_RcvBuffer(uint16_t start, uint8_t *data, uint16_t n) { 
  for (uint8_t i=0;i<n;i++)
    if (data[i] != RcvBuffer[start+i]) return false;
  return true;
}

/**
 * @brief write_ram_test_1 - ПТНУ431  Функция записи данных от ИДК в ОЗУ 
 * @details Проверка записи данных от ИДК в ОЗУ посредством сверки буферов данных
 * @param start = 0 - начало записываемых данных в RcvBuffer
 * @param *data - указатель на область ОЗУ, в которую записываются данные, указывает на начало массива с соответствующей длиной
 * @param lenght = 10 - длина записываемых данных
 * @return result: контрольная сумма скопированных данных
 */
void write_ram_test_1(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t start = 0; 
  uint8_t  data[10] = {0};
  uint16_t lenght = 10;

  //ACT
  write_ram(start, data, lenght);
  result[0] = equal_to_RcvBuffer(start, data, lenght);

  //ASSERT
  expected_result[0] = 1; // true
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(388);
    PRINT_VALUE(start, ",");
    PRINT_VALUE((uint32_t)data, ",");
    PRINT_VALUE(lenght, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("result", expected_result[0], result[0]);
  #endif

}

/**
 * @brief write_ram_test_2 - ПТНУ431  Функция записи данных от ИДК в ОЗУ 
 * @details Проверка записи данных от ИДК в ОЗУ посредством сверки буферов данных
 * @param start = 0 - начало записываемых данных в RcvBuffer
 * @param *data - указатель на область ОЗУ, в которую записываются данные, указывает на начало массива с соответствующей длиной
 * @param lenght = 20 - длина записываемых данных
 * @return result: контрольная сумма скопированных данных
 */
void write_ram_test_2(void)
{
  uint16_t result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint16_t start = 0; 
  uint8_t  data[10] = {0};
  uint16_t lenght = 20;

  //ACT
  write_ram(start, data, lenght);
  result[0] = equal_to_RcvBuffer(start, data, lenght);

  //ASSERT
  expected_result[0] = 1; // true
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(388);
    PRINT_VALUE(start, ",");
    PRINT_VALUE((uint32_t)data, ",");
    PRINT_VALUE(lenght, ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_xRESULT("result", expected_result[0], result[0]);
  #endif

}
