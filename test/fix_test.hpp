/**
 * @file fix_test.hpp
 * @brief Функции обработки 8-битного беззнакового параметра
 * 
 */
#ifndef	_FIX_TEST_HPP_
#define	_FIX_TEST_HPP_

#include "tests.hpp"


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

/** @brief  FIX
 *          Функции обработки 8-битного беззнакового параметра
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция                     Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ087            getByPtr_8U                             322
 * ПТНУ088            getByPtr_16U                            323
 * ПТНУ089            getByPtr_32U                            324
 * ПТНУ081            getByPtrF                               325
 * ----------------------------------------------------------------------------
 */


#define _PROJ_NAME_322     "vikm468332010"
#define _PTNU_NAME_322     "ПТНУ087"
#define _FUNC_NAME_322     "getByPtr_8U"


/** getByPtr_test_1
 *  ПТНУ087 Чтение 8-битного беззнакового параметра
 *  ПО должно обеспечивать чтение 8-битного беззнакового параметра 
 *  в соответствии с логикой:
 *      Выполнить чтение 8-битного беззнакового параметра из памяти с учетом
 *      возможного отсутствия выравнивания 
 */
static void getByPtr_test_1(void);  // Чтение 8-битного беззнакового параметра

void fix_test_322(void)
{
#if !defined(coverageTest)
  RUN_TEST(getByPtr_test_1);
#else
  getByPtr_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_323     "vikm468332010"
#define _PTNU_NAME_323     "ПТНУ088"
#define _FUNC_NAME_323     "getByPtr_16U"

/** getByPtr_16U_test_1
 *  ПТНУ088 Чтение 16-битного беззнакового параметра
 *  ПО должно обеспечивать чтение 16-битного беззнакового параметра 
 *  в соответствии с логикой: 
 *      Выполнить чтение 16-битного беззнакового параметра из памяти
 *      Выполнить чтение 16-битного беззнакового параметра из памяти с учетом
 *      возможного отсутствия выравнивания
 */
static void getByPtr_16U_test_1(void);  // Чтение 16-битного беззнакового параметра

void fix_test_323(void)
{
#if !defined(coverageTest)
  RUN_TEST(getByPtr_16U_test_1);
#else
  getByPtr_16U_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_324     "vikm468332010"
#define _PTNU_NAME_324     "ПТНУ089"
#define _FUNC_NAME_324     "getByPtr_32U"

/** getByPtr_32U_test_1
 *  ПТНУ089 Чтение 32-битного беззнакового параметра
 *  ПО должно обеспечивать чтение 32-битного беззнакового параметра 
 *  в соответствии с логикой: 
 *      Выполнить чтение 32-битного беззнакового параметра из памяти
 *      Выполнить чтение 32-битного беззнакового параметра из памяти с учетом
 *      возможного отсутствия выравнивания
 */
static void getByPtr_32U_test_1(void);  // Чтение 32-битного беззнакового параметра

void fix_test_324(void)
{
#if !defined(coverageTest)
  RUN_TEST(getByPtr_32U_test_1);
#else
  getByPtr_32U_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_325     "vikm468332010"
#define _PTNU_NAME_325     "ПТНУ081"
#define _FUNC_NAME_325     "getByPtrF"

/** getByPtrF_test_1
 *  ПТНУ081 Копирование параметров типа float
 *  ПО должно выполнять копирование с учетом выравнивания данных и преобразования
 *  формата в соответствии с логикой:
 *      Копировать параметры с учетом выравнивания данных и преобразования
 *      формата
 */
static void getByPtrF_test_1(void);  // Чтение 16-битного беззнакового параметра

void fix_test_325(void)
{
#if !defined(coverageTest)
  RUN_TEST(getByPtrF_test_1);
#else
  getByPtrF_test_1();
#endif
}


///////////////////////////////////////////////////////////////////////////////

enum TESTED_PARAM {
  //STATE ----------------------
    FIX_VALUE  = 0      /* Значение теста */
  , FIX_VALUE_PTR       /* Значение указателя для значения теста */
  //INPUT ----------------------
  //OUTPUT ---------------------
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



#endif  // _FIX_TEST_HPP_