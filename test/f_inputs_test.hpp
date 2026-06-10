/**
 * @file  f_inputs_test.hpp
 * @brief Функция расчета оборотов ТК
 * 
 */
#ifndef	_FINPUTS_TEST_HPP_
#define	_FINPUTS_TEST_HPP_

#include "tests.hpp"


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

/** @brief  f_inputs
 *          Функция расчета оборотов ТК
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция                     Порядковый номер
 * ----------------------------------------------------------------------------
 * ПТНУ201            calc_Ntk                                320
 * ПТНУ202	          calc_Ntk                                321
 * ----------------------------------------------------------------------------
 */


#define _PROJ_NAME_320     "vikm468332010"
#define _PTNU_NAME_320     "ПТНУ201"
#define _FUNC_NAME_320     "calc_Ntk"


/** f_inputs_test_320
 *  ПТНУ201 Функция расчета оборотов ТК
 *  ПО должно обеспечивать расчет оборотов ТК в соответствии с логикой:
 *    ЕСЛИ    Канал используется
 *    ТО      Обеспечить расчет в соответствии с ПТНУ202
 *    ИНАЧЕ   Ничего не делать
 */
static void calc_Ntk_test_1(void);  // Тестируем канал измерения оборотов турбокомпрессора в режиме "НЕиспользования" канала
static void calc_Ntk_test_2(void);  // Тестируем канал измерения оборотов турбокомпрессора в режиме "использования" канала

void f_inputs_test_320(void)
{
#if !defined(coverageTest)
  RUN_TEST(calc_Ntk_test_1);
  RUN_TEST(calc_Ntk_test_2);
#else
  calc_Ntk_test_1();
  calc_Ntk_test_2();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_321     "vikm468332010"
#define _PTNU_NAME_321     "ПТНУ202"
#define _FUNC_NAME_321     "calc_Ntk"

/** f_inputs_test_321
 *  ПТНУ202 Расчет оборотов ТК
 *  ПО должно обеспечивать расчет оборотов ТК в соответствии с логикой:
 *    ЕСЛИ    Обороты рассчитанные в соответствии с ПТНУ203-205 > 163.83
 *    ТО      Обороты рассчитанные в соответствии с ПТНУ203-205 = 0
 *    ИНАЧЕ   Сохранить обороты рассчитанные по ПТНУ203-205
 */
static void calc_Ntk_test_3(void);
static void calc_Ntk_test_4(void);
static void calc_Ntk_test_5(void);

void f_inputs_test_321(void)
{
#if !defined(coverageTest)
  RUN_TEST(calc_Ntk_test_3);
  RUN_TEST(calc_Ntk_test_4);
  RUN_TEST(calc_Ntk_test_5);
#else
  calc_Ntk_test_3();
  calc_Ntk_test_4();
  calc_Ntk_test_5();
#endif
}


///////////////////////////////////////////////////////////////////////////////

enum TESTED_PARAM {
  //STATE ----------------------
    m2PSS_ValParams_Ntk_ch_is_use = 0     // Канал измерения оборотов турбокомпрессора: использование канала : -1 - выключает канал, 1 - включает канал
  , m2PSS_ValParams_Ntk_ch_channel        // Канал измерения оборотов турбокомпрессора: номер канала, к которому подключен датчик оборотов турбокомпрессора (от 1 до 4)
  , m2PSS_ValParams_Ntk_Ftm_ch_is_use     // Канал измерения оборотов свободной турбины и Фикм: использование канала : -1 - выключает канал, 1 - включает канал
  , m2PSS_ValParams_Ntk_Ftm_ch_channel    // Канал измерения оборотов свободной турбины и Фикм: номер канала, к которому подключен датчик оборотов (от 1 до 4)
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

#ifdef ENGINE_MODEL_CPP_
	volatile TableOfDataAndStates data_states_table; //defined in main.c
	Main_PSS_Calibrate_Struct_type m2PSS;
#endif


void reset_tested_param() {
  memset(_tested_param, 0, sizeof(_tested_param_t)); 
}
void setup_tested_param() {
  m2PSS.ValParams.Ntk_ch.is_use      = _TESTED(m2PSS_ValParams_Ntk_ch_is_use );
  m2PSS.ValParams.Ntk_ch.channel     = _TESTED(m2PSS_ValParams_Ntk_ch_channel);
  m2PSS.ValParams.Nft_Ftm_ch.is_use  = _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_is_use );
  m2PSS.ValParams.Nft_Ftm_ch.channel = _TESTED(m2PSS_ValParams_Ntk_Ftm_ch_channel);
}
void update_tested_output_param() {
}


/*-----------------------------------------------------------------------------
            Тестовые заглушки функции
-----------------------------------------------------------------------------*/

// ЗАМЕНА calc_freq(...) в tmr_cap.c ------------------------------------------
// Требуемое действие : 
// return 0 - расчет невозможен, 1 - расчет произведег успешно
// ---------------------------------------------------------------------------
// *@fn uint8_t calc_freq(uint8_t ch_num, float *rpms, float *Lkr)
// *@param ch_num - номер канала
// *@param rpms - указатель на переменную для расчета частоты
// *@param Lkr - указатель на переменную для расчета коэффициента передачи
// *@return 0 - расчет невозможен, 1 - расчет произведег успешно
uint8_t TESTING_calc_freq(uint8_t ch_num, float *rpms, float *Lkr) 
{
  switch (ch_num) {
    case 1: *rpms = 100;  *Lkr = 1.0f; break;
    case 2: *rpms = 1000; *Lkr = 2.0f; break;
    default: return 0;
  }
  return 1;
}

#endif  // _FINPUTS_TEST_HPP_
