/**
 * @file coolspin_test.hpp
 * @brief Функция проверки холодной прокрутки
 * 
 */
#ifndef	_COOLSPIN_TEST_HPP_
#define	_COOLSPIN_TEST_HPP_

#include "tests.hpp"


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

/* CoolSpin_test
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция
 * ----------------------------------------------------------------------------
 * ПТНУ251            CoolSpin                              226
 * ТВУ206.ТНУ001      CoolSpin                              227
 * ТВУ206.ТНУ002      CoolSpin                              228
 * ТВУ207.ТНУ001      CoolSpin                              229
 * ----------------------------------------------------------------------------
 * 
 */
///////////////////////////////////////////////////////////////////////////////


//-----------------------------------------------------------------------------

#define _PROJ_NAME_226     "vikm468332010"
#define _PTNU_NAME_226     "ПТНУ251"
#define _FUNC_NAME_226     "CoolSpin"

/** CoolSpin_test_226
 *  ПТНУ251            Функция проверки ХП
 *  ПО должно произвести проверку состояния ХП в соответствии с логикой:
 *      Произвести проверку инициализации
 *      Произвести проверку ожидания завершения ХП
 */
static void CoolSpin_test_1(void); // Проверка EngState: _COOL_INIT_    ==> _COOL_EXECUTE_
static void CoolSpin_test_2(void); // Проверка EngState: _COOL_EXECUTE_ ==> _COOL_EXECUTE_
static void CoolSpin_test_3(void); // Проверка EngState: _COOL_EXECUTE_ ==> _COOL_EXECUTE_

void CoolSpin_test_226(void)
{
#if !defined(coverageTest)
  RUN_TEST(CoolSpin_test_1);
  RUN_TEST(CoolSpin_test_2);
  RUN_TEST(CoolSpin_test_3);
#else
  CoolSpin_test_1();
  CoolSpin_test_2();
  CoolSpin_test_3();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_227     "vikm468332010"
#define _PTNU_NAME_227     "ТВУ206.ТНУ001"
#define _FUNC_NAME_227     "CoolSpin"

/** CoolSpin_test_227
 *  ТВУ206.ТНУ001      Снятие сигнала «ХП идет»
 */
static void CoolSpin_test_4(void);  // Проверка EngState: _COOL_INIT_ ==> _ST_BREAK_
static void CoolSpin_test_5(void);  // Проверка EngState: _COOL_INIT_ ==> _ST_STANDBY_

void CoolSpin_test_227(void)
{
#if !defined(coverageTest)
  RUN_TEST(CoolSpin_test_4);
  RUN_TEST(CoolSpin_test_5);
#else
  CoolSpin_test_4();
  CoolSpin_test_5();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_228     "vikm468332010"
#define _PTNU_NAME_228     "ТВУ206.ТНУ002"
#define _FUNC_NAME_228     "CoolSpin"

/** CoolSpin_test_228
 *  ТВУ206.ТНУ002 Cигнал «ХП идет» при снятии команды «ОС Дв»
 */
static void CoolSpin_test_6(void);  // Проверка EngState: _COOL_INIT_ ==> _ST_BREAK_
static void CoolSpin_test_7(void);  // Проверка EngState: _COOL_INIT_ ==> _ST_STANDBY_
static void CoolSpin_test_8(void);  // Проверка EngState: _COOL_INIT_ ==> _ST_STANDBY_

void CoolSpin_test_228(void)
{
#if !defined(coverageTest)
  RUN_TEST(CoolSpin_test_6);
  RUN_TEST(CoolSpin_test_7);
  RUN_TEST(CoolSpin_test_8);
#else
  CoolSpin_test_6();
  CoolSpin_test_7();
  CoolSpin_test_8();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_229     "vikm468332010"
#define _PTNU_NAME_229     "ТВУ207.ТНУ001"
#define _FUNC_NAME_229     "CoolSpin"

/** CoolSpin_test_229
 *  ТВУ207.ТНУ001 Выдача/снятие команды «СТГ Вкл» во время ХП
 */
static void CoolSpin_test_9 (void); // Проверка бит _STG_ON_: EngState = any            ==> 0
static void CoolSpin_test_10(void); // Проверка бит _STG_ON_: EngState = any            ==> 0
static void CoolSpin_test_11(void); // Проверка бит _STG_ON_: EngState = _COOL_INIT_    ==> 1
static void CoolSpin_test_12(void); // Проверка бит _STG_ON_: EngState = _COOL_EXECUTE_ ==> 0

void CoolSpin_test_229(void)
{
#if !defined(coverageTest)
  RUN_TEST(CoolSpin_test_9 );
  RUN_TEST(CoolSpin_test_10);
  RUN_TEST(CoolSpin_test_11);
  RUN_TEST(CoolSpin_test_12);
#else
  CoolSpin_test_9 ();
  CoolSpin_test_10();
  CoolSpin_test_11();
  CoolSpin_test_12();
#endif
}


///////////////////////////////////////////////////////////////////////////////

enum COOLSPIN_PARAM {
  //STATE ----------------------
    COOLSPIN_EngState = 0               /* Состояние двигателя и БАРК */
  //INPUT ----------------------
  , COOLSPIN_INPUTS_RS_On               /* Вкл РС (нет отказа) */
  , COOLSPIN_RS_Gt                      /* Флаг отказа основной системы Gt (нет отказа) */
  , COOLSPIN_OUT_ESK_value              /* Управление ЭСК основной канал */
  , COOLSPIN_MSG_K_04                   /* 10 Отказ прокрутки в ОС */
  , COOLSPIN_INPUTS_Ntk                 /* Величина Ntk по которой ведется управление двигателем */
  , COOLSPIN_valid_Ntk                  /* Валидность собственного датчика Ntk */
  //OUTPUT ---------------------
  , COOLSPIN_STG_ON_                    /* Включение СТГ */
  , COOLSPIN_IM_OSGt_                   /* ОС Gt основной канал (ОС Дв основной канал ) */
  , COOLSPIN_EngineMode                 /* Режим работы двигателя */  
  , COOLSPIN_MSG_O_09                   /* 4 Отказ СТГ на запуске */
  //TOTAL ----------------------
  , COOLSPIN_PARAM_SIZE
};

typedef uint16 _tested_param_t[COOLSPIN_PARAM_SIZE];

static _tested_param_t _tested_param;
static void reset_tested_param();
static void setup_tested_param();
static void update_tested_output_param();


///////////////////////////////////////////////////////////////////////////////

void reset_tested_param() {
  memset(_tested_param, 0, sizeof(_tested_param_t)); 
}

void setup_tested_param() {
  //INPUT ----------------------
  EngState              = _TESTED(COOLSPIN_EngState);
  INPUTS.RS_On          = _TESTED(COOLSPIN_INPUTS_RS_On);
  RS_Gt                 = _TESTED(COOLSPIN_RS_Gt);
  OUT.ESK.value         = _TESTED(COOLSPIN_OUT_ESK_value);
  if (_TESTED(COOLSPIN_MSG_K_04)) _SET_MSG_(K_04); else _CLR_MSG_(K_04);
  INPUTS.Ntk            = _TESTED(COOLSPIN_INPUTS_Ntk);
  valid.Ntk             = _TESTED(COOLSPIN_valid_Ntk);
  //OUTPUT ---------------------
  DSout_Set(_STG_ON_,   _TESTED(COOLSPIN_STG_ON_));
  DSout_Set(_IM_OSGt_,  _TESTED(COOLSPIN_IM_OSGt_));
  EngineMode            = _TESTED(COOLSPIN_EngineMode);
  if (_TESTED(COOLSPIN_MSG_O_09)) _SET_MSG_(O_09); else _CLR_MSG_(O_09);
}

void update_tested_output_param() {
  //OUTPUT ---------------------
  _TESTED(COOLSPIN_STG_ON_)     = DSout_Get(_STG_ON_);
  _TESTED(COOLSPIN_IM_OSGt_)    = DSout_Get(_IM_OSGt_);
  _TESTED(COOLSPIN_EngineMode)  = EngineMode;
  _TESTED(COOLSPIN_MSG_O_09)    = _GET_MSG_(O_09);
}

///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//
// ЗАМЕЧАНИЕ !!!
// Счетчик времени холодной прокрутки - локальный (аналог статического cntTime 
// в CoolSpin.c) (см. ниже 
// Следует обратить внимание, что cntTime считает количество проходок по 
// состоянию _COOL_EXECUTE_ однако функция имеет выход без изменения 
// состоянию _COOL_EXECUTE_ и счетчика cntTime, что может привести к возврату 
// в состояние с искаженным временем. Поэтому к cntTime стоит относить именно
// как к счетчику проходок, а не ко временинахождения в состоянии

// ЗАМЕЧАНИЕ !!!
// Если используем ключевое слово internal вместо statical (testDef.h), то
// это позволяет вытянуть место определения переменной в тестовый файл и
// управлят им здесь. В этом случае:
// 		- в функциях cntTime_RESET() и cntTime_INCREMENT() следует 
//			закомментировать внутренний код, поскольку эта переменная будет
//			выполнять свои функции непосредственно в основном тестируемом коде.


uint16 cntTime = 0;
static void cntTime_RESET()     { cntTime=0; }
static void cntTime_INCREMENT() { cntTime++; }


//Инициализация с переходом в _COOL_EXECUTE_ и сбросом cntTime
int16 CoolSpin_CntWrapperInit() { 
  cntTime_RESET();
  EngState = _ST_COOLSPIN_ | _COOL_INIT_; 
  return EngState = CoolSpin();
} 
//Проходка по состоянию _COOL_EXECUTE_
int16 CoolSpin_CntWrapperExecute() { 
	cntTime_INCREMENT();
  return EngState = CoolSpin();
}
//Повторение в цикле прохода по состоянию _COOL_EXECUTE_
int16 CoolSpin_CntWrapperRepeatUntil(uint16 THRESHOLD) { 
  int16 result;
  do { result = CoolSpin_CntWrapperExecute(); }
  while(cntTime < THRESHOLD); // имеем cntTime = THRESHOLD
  return result;
}


#endif // _COOLSPIN_TEST_HPP_
