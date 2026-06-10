/**
 * @file dac_test.hpp
 * @brief Функции тестирования ЦАП микроконтроллера
 */
#ifndef	_DAC_TEST_HPP_
#define	_DAC_TEST_HPP_

#include "tests.hpp"


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

/** @brief  DAC
 *          Функции инициализация и записи кода в ЦАП микроконтроллера
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция                     Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ006            dac_init                                288
 * ПТНУ267            dac_write_code                          289
 * ----------------------------------------------------------------------------
 */


#define _PROJ_NAME_288     "vikm468332010"
#define _PTNU_NAME_288     "ПТНУ006"
#define _FUNC_NAME_288     "dac_init"


/** DAC_test_288
 *  ПТНУ006            Инициализация ЦАП 
 *  ПО должно обеспечить инициализацию ЦАП микроконтроллера 1986ВЕ1Т соответствии с логикой:
 *      - Включить тактирование порта E
 *      - Включить тактирование ЦАП
 */
static void dac_init_test_1(void);  // Проверка Инициализация ЦАП 1
static void dac_init_test_2(void);  // Проверка Инициализация ЦАП 2

void DAC_test_288(void)
{
#if !defined(coverageTest)
  RUN_TEST(dac_init_test_1);
  RUN_TEST(dac_init_test_2);
#else
  dac_init_test_1();
  dac_init_test_2();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_289     "vikm468332010"
#define _PTNU_NAME_289     "ПТНУ267"
#define _FUNC_NAME_289     "dac_write_code"

/** DAC_test_289
 *  ПТНУ267            Функция записи кода в ЦАП микроконтроллера
 * ПО должно записывать код в ЦАП в регистр  DAC1_DATA/DAC2_DATA
 */
static void dac_write_code_test_1(void);  // Проверка записи кода в ЦАП_1
static void dac_write_code_test_2(void);  // Проверка записи кода в ЦАП_2

void DAC_test_289(void)
{
#if !defined(coverageTest)
  RUN_TEST(dac_write_code_test_1);
  RUN_TEST(dac_write_code_test_2);
#else
  dac_write_code_test_1();
  dac_write_code_test_2();
#endif
}


///////////////////////////////////////////////////////////////////////////////

enum TESTED_PARAM {
  //STATE ----------------------
    DAC_PortInit_PORT_Pin = 0     /* Номер пина */
  , DAC_PortInit_PORT_MODE        /* Режим работы порта */
  , DAC_DAC1_DATA                 /* Код уровня ЦАП */ 
  , DAC_DAC2_DATA                 /* Код уровня ЦАП */ 
  //INPUT ----------------------
  , DAC_CHANNEL                   /* Номер ЦАП */
  , DAC_CODE                      /* Записываемый код */
  //OUTPUT ---------------------
  , RST_PER_CLOCK
  //TOTAL ----------------------
  , TESTED_PARAM_SIZE
};

typedef uint32 _tested_param_t[TESTED_PARAM_SIZE];

static _tested_param_t _tested_param;
static void reset_tested_param();
static void setup_tested_param();
static void update_tested_output_param();

///////////////////////////////////////////////////////////////////////////////

void reset_tested_param() {
  memset(_tested_param, 0, sizeof(_tested_param_t)); 
}
void setup_tested_param() {
}
void update_tested_output_param() {
}



#endif  // _DAC_TEST_HPP_