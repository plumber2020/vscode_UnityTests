/**
 * @file coolspin_test.c
 * @brief Файл тестов цикграммы холодной прокрутки
 * 
 */
#include "coolspin_test.h"
#include "coolspin_test.hpp"


void coolspin_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(CoolSpin_test_226_001);
  RUN_TEST(CoolSpin_test_226_002);
  RUN_TEST(CoolSpin_test_226_003);
  RUN_TEST(CoolSpin_test_227_001);
  RUN_TEST(CoolSpin_test_227_002);
  RUN_TEST(CoolSpin_test_228_001);
  RUN_TEST(CoolSpin_test_228_002);
  RUN_TEST(CoolSpin_test_228_003);
  RUN_TEST(CoolSpin_test_229_001);
  RUN_TEST(CoolSpin_test_229_002);
  RUN_TEST(CoolSpin_test_229_003);
  RUN_TEST(CoolSpin_test_229_004);
#else
  CoolSpin_test_226_001();
  CoolSpin_test_226_002();
  CoolSpin_test_226_003();
  CoolSpin_test_227_001();
  CoolSpin_test_227_002();
  CoolSpin_test_228_001();
  CoolSpin_test_228_002();
  CoolSpin_test_228_003();
  CoolSpin_test_229_001();
  CoolSpin_test_229_002();
  CoolSpin_test_229_003();
  CoolSpin_test_229_004();
#endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION


/**
 * @brief   CoolSpin_test_226_001
 * @details Функция проверки инициализации ХП   
 * @param   EngState      = _COOL_INIT_   - Состояние двигателя и БАРК
 * @return  result        = _COOL_EXECUTE_
 */
void CoolSpin_test_226_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_INIT_;
  SETUP_TESTED();

  //ACT
  result[0] = CoolSpin_CntWrapperInit(); 

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_;
  PRINT_ONLY_TEST_ASSERT(UINT16);
  
  #if !defined(coverageTest)
    PRINT_TITLE(226);
    PRINT_PARAM(COOLSPIN_EngState,   ",");
    PRINT_PARAM(COOLSPIN_INPUTS_Ntk, ",");
    PRINT_PARAM(COOLSPIN_valid_Ntk,  ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("EngState", expected_result[0], result[0]);
  #endif
}

/**
 * @brief   CoolSpin_test_226_002
 * @details Функция проверки переходов ХП :
 *          состояний _ST_COOLSPIN_ | _COOL_EXECUTE_ остается неизменным в течении времении,
 *          соответтвующего накоплению внутреннего таймера cntTime < _time_(15)
 * @param   EngState          = _COOL_EXECUTE_  - Состояние двигателя и БАРК
 * @param   CoolSpin_CntWrapperGet()  = 0               - Счетчик времени холодной прокрутки
 * @return  result            = _COOL_EXECUTE_
 */
void CoolSpin_test_226_002(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //------------------------------------------------------------
  // Проверка _COOL_EXECUTE_ ==> _COOL_EXECUTE_
  //------------------------------------------------------------

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
    _TESTED(COOLSPIN_INPUTS_Ntk) = 0;
    _TESTED(COOLSPIN_valid_Ntk)  = 0;
  SETUP_TESTED();

  //  ПРЕДВАРИТЕЛЬНО: 
  //  переходим в _COOL_EXECUTE_ со сборосом счетчика 
  CoolSpin_CntWrapperInit();

  //ACT
  result[0] = CoolSpin_CntWrapperRepeatUntil(_time_(15)-1);

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(226);
    PRINT_PARAM(COOLSPIN_EngState,   ",");
    PRINT_PARAM(COOLSPIN_INPUTS_Ntk, ",");
    PRINT_PARAM(COOLSPIN_valid_Ntk,  ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("EngState", expected_result[0], result[0]);
  #endif

}

/**
 * @brief   CoolSpin_test_226_003
 * @details Функция проверки переходов ХП :
 *          состояний _ST_COOLSPIN_ | _COOL_EXECUTE_ остается неизменным
 *          по истечении времении внутреннего таймера cntTime >= _time_(15),
 *          и при НЕвыполнении требуемых условий
 * @param   EngState          = _COOL_EXECUTE_  - Состояние двигателя и БАРК
 * @param   INPUTS.Ntk        < _freq_(5)       - Величина Ntk по которой ведется управление двигателем
 * @param   valid.Ntk         = 0               - Валидность собственного датчика Ntk
 * @param   cntTime           = 0               - Счетчик времени холодной прокрутки
 * @return  result            = _COOL_EXECUTE_
 */
void CoolSpin_test_226_003(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //------------------------------------------------------------
  // Проверка _COOL_EXECUTE_ ==> _COOL_EXECUTE_
  //------------------------------------------------------------

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
    _TESTED(COOLSPIN_INPUTS_Ntk) = _freq_(5);
    _TESTED(COOLSPIN_valid_Ntk)  = 1; // = VALID
  SETUP_TESTED();

  //  ПРЕДВАРИТЕЛЬНО:
  //  добегаем до последнего такта нахождения с _COOL_EXECUTE_
  CoolSpin_CntWrapperInit(); 
  CoolSpin_CntWrapperRepeatUntil(_time_(15)-1);
  //  ОСНОВНАЯ ЧАСТЬ: имеем cntTime = (_time_(15)-1)
  //  на следующем шаге можем проверять различные условия

  //ACT
  result[0] = CoolSpin_CntWrapperExecute(); //условия не выполены, остаемся в _COOL_EXECUTE_

  //------------------------------------------------------------
  
  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
    _TESTED(COOLSPIN_INPUTS_Ntk) = 0; // < _freq_(5)
    _TESTED(COOLSPIN_valid_Ntk)  = 0; //  = INVALID
  SETUP_TESTED();

  //ACT
  result[1] = CoolSpin_CntWrapperExecute(); //условия не выполены, остаемся в _COOL_EXECUTE_

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_;
  expected_result[1] = _ST_COOLSPIN_ | _COOL_EXECUTE_;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(226);
    PRINT_PARAM(COOLSPIN_EngState,   ",");
    PRINT_PARAM(COOLSPIN_INPUTS_Ntk, ",");
    PRINT_PARAM(COOLSPIN_valid_Ntk,  ":");
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("EngState", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("EngState", expected_result[1], result[1]);
  #endif
}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

/**
 * @brief   CoolSpin_test_227_001
 * @details Снятие сигнала «ХП идет» :
 *          состояний _ST_COOLSPIN_ | _COOL_EXECUTE_ переходит в состояние _ST_BREAK_
 *          по истечении времении внутреннего таймера cntTime >= _time_(15),
 *          и при выполнении требуемых условий
 * @param   EngState          = _COOL_EXECUTE_  - Состояние двигателя и БАРК
 * @param   INPUTS.Ntk        = _freq_(5)       - Величина Ntk по которой ведется управление двигателем
 * @param   valid.Ntk         = 1               - Валидность собственного датчика Ntk
 * @param   cntTime           = 0               - Счетчик времени холодной прокрутки
 * @return  result            = _ST_BREAK_
 * @return  MSG_O_09          = 1               - Сигнал "Отказ СТГ на запуске"
 */
void CoolSpin_test_227_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
    _TESTED(COOLSPIN_INPUTS_Ntk) = 0;
    _TESTED(COOLSPIN_valid_Ntk)  = 1;
  SETUP_TESTED();


  //  ПРЕДВАРИТЕЛЬНО:
  //  добегаем до последнего такта нахождения с _COOL_EXECUTE_
  CoolSpin_CntWrapperInit(); 
  CoolSpin_CntWrapperRepeatUntil(_time_(15)-1);
  //  ОСНОВНАЯ ЧАСТЬ: имеем cntTime = (_time_(15)-1)
  //  на следующем шаге можем проверять различные условия

  //ACT
  result[0] = CoolSpin_CntWrapperExecute(); //условия выполены, делаем переход в _ST_BREAK_
  result[1] = GET_TESTED(COOLSPIN_MSG_O_09);

  //ASSERT
  expected_result[0] = _ST_BREAK_;
  expected_result[1] = 1;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(227);
    PRINT_PARAM(COOLSPIN_EngState,   ",");              
    PRINT_PARAM(COOLSPIN_INPUTS_Ntk, ",");              
    PRINT_PARAM(COOLSPIN_valid_Ntk,  ":");              
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("EngState", expected_result[0], result[0]);                                     
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_RESULT("MSG_O_09", expected_result[1], result[1]);
  #endif

}

/**
 * @brief   CoolSpin_test_227_002
 * @details Снятие сигнала «ХП идет» :
 *          состояний _ST_COOLSPIN_ | _COOL_EXECUTE_ переходит в состояние _ST_STANDBY_
 *          по истечении времении внутреннего таймера cntTime >= _time_(20),
 *          и при выполнении требуемых условий
 * @param   EngState          = _COOL_EXECUTE_  - Состояние двигателя и БАРК
 * @param   INPUTS.Ntk        = 0               - Величина Ntk по которой ведется управление двигателем
 * @param   valid.Ntk         = 0               - Валидность собственного датчика Ntk
 * @param   cntTime           = 0               - Счетчик времени холодной прокрутки
 * @return  result            = _ST_STANDBY_
 * @return  MSG_O_09          = 1               - Сигнал "Отказ СТГ на запуске"
 */
void CoolSpin_test_227_002(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //------------------------------------------------------------
  // Проверка _COOL_EXECUTE_ ==> _ST_STANDBY_
  //------------------------------------------------------------

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
  SETUP_TESTED();

  //  ПРЕДВАРИТЕЛЬНО:
  //  добегаем до последнего такта нахождения с _COOL_EXECUTE_
  CoolSpin_CntWrapperInit(); 
  CoolSpin_CntWrapperRepeatUntil(_time_(20));
  //  ОСНОВНАЯ ЧАСТЬ: имеем cntTime = (_time_(20))
  //  на следующем шаге можем проверять различные условия

  //ACT
  result[0] = CoolSpin_CntWrapperExecute(); //делаем переход в _ST_STANDBY_

  //ASSERT
  expected_result[0] = _ST_STANDBY_;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(227);
    PRINT_PARAM(COOLSPIN_EngState,   ":");              
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("EngState", expected_result[0], result[0]);                                     
  #endif

}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////

#define PRINT_AND_TEST_COOLSPIN_228()                           \
    PRINT_TITLE(228);                                           \
    PRINT_PARAM(COOLSPIN_EngState,   ",");                      \
    PRINT_PARAM(COOLSPIN_INPUTS_RS_On, ",");                    \
    PRINT_PARAM(COOLSPIN_RS_Gt,  ":");                          \
    TEST_ASSERT_EQUAL_UINT16( expected_result[0], result[0]);   \
    PRINT_RESULT("EngState",  expected_result[0], result[0]);   \
    TEST_ASSERT_EQUAL_UINT16( expected_result[1], result[1]);   \
    PRINT_RESULT("_IM_OSGt_", expected_result[1], result[1]);   \


/**
 * @brief   CoolSpin_test_228_001
 * @details ТВУ206.ТНУ002 Cигнал «ХП идет» при снятии команды «ОС Дв»
 * 
 * @param   INPUTS.RS_On      = 0               - Вкл РС (нет отказа)
 * @param   RS_Gt             = 0               - Флаг отказа основной системы Gt (нет отказа)
 * @return  _IM_OSGt_         = 0               - ОС Gt основной канал (ОС Дв основной канал )
 */
void CoolSpin_test_228_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)      = _ST_COOLSPIN_ | _COOL_INIT_;
    _TESTED(COOLSPIN_INPUTS_RS_On)  = 0;
    _TESTED(COOLSPIN_RS_Gt)         = 0;
    _TESTED(COOLSPIN_IM_OSGt_)      = 0; //pre_inverted
  SETUP_TESTED();

  //ACT
  result[0] = CoolSpin_CntWrapperInit(); 
  result[1] = GET_TESTED(COOLSPIN_IM_OSGt_);

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_; //Cигнал «ХП идет»
  expected_result[1] = 1;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_AND_TEST_COOLSPIN_228();
  #endif
}

/**
 * @brief   CoolSpin_test_228_002
 * @details ТВУ206.ТНУ002 Cигнал «ХП идет» при снятии команды «ОС Дв»
 * 
 * @param   INPUTS.RS_On      = 1               - Вкл РС (нет отказа)
 * @param   RS_Gt             = 0               - Флаг отказа основной системы Gt (нет отказа)
 * @return  _IM_OSGt_         = 0               - ОС Gt основной канал (ОС Дв основной канал )
 */
void CoolSpin_test_228_002(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};
  
  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)      = _ST_COOLSPIN_ | _COOL_INIT_;
    _TESTED(COOLSPIN_INPUTS_RS_On)  = 1;
    _TESTED(COOLSPIN_RS_Gt)         = 0;
    _TESTED(COOLSPIN_IM_OSGt_)      = 1; //pre_inverted
  SETUP_TESTED();

  //ACT
  result[0] = CoolSpin_CntWrapperInit(); 
  result[1] = GET_TESTED(COOLSPIN_IM_OSGt_);

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_; //Cигнал «ХП идет»
  expected_result[1] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_AND_TEST_COOLSPIN_228();
  #endif
}

/**
 * @brief   CoolSpin_test_228_003
 * @details ТВУ206.ТНУ002 Cигнал «ХП идет» при снятии команды «ОС Дв»
 * 
 * @param   INPUTS.RS_On      = 0  - Вкл РС (нет отказа)
 * @param   RS_Gt             = 0  - Флаг отказа основной системы Gt (нет отказа)
 * @return  _IM_OSGt_         = 0  - ОС Gt основной канал (ОС Дв основной канал )
 */
void CoolSpin_test_228_003(void)
{
  uint16 result[2], expected_result[2];
  
  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)      = _ST_COOLSPIN_ | _COOL_INIT_;
    _TESTED(COOLSPIN_INPUTS_RS_On)  = 0;
    _TESTED(COOLSPIN_RS_Gt)         = 1;
    _TESTED(COOLSPIN_IM_OSGt_)      = 1; //pre_inverted
  SETUP_TESTED();

  //ACT
  result[0] = CoolSpin_CntWrapperInit(); 
  result[1] = GET_TESTED(COOLSPIN_IM_OSGt_);

  //ASSERT
  expected_result[0] = _ST_COOLSPIN_ | _COOL_EXECUTE_; //Cигнал «ХП идет»
  expected_result[1] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_AND_TEST_COOLSPIN_228();
  #endif

}


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////


/**
 * @brief   CoolSpin_test_229_001
 * @details ТВУ207.ТНУ001 Выдача/снятие команды «СТГ Вкл» во время ХП
 * 
 * @param   OUT.ESK.value     = 1               - Управление ЭСК основной канал
 * @param   K_04              = 0               - 10 Отказ прокрутки в ОС
 * @return  _STG_ON_          = 0               - Включение СТГ
 */
void CoolSpin_test_229_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_OUT_ESK_value) = 1;
    _TESTED(COOLSPIN_MSG_K_04)      = 0;
    _TESTED(COOLSPIN_STG_ON_)       = 1; //pre_inverted
  SETUP_TESTED();

  //ACT
  CoolSpin_CntWrapperInit(); 
  result[0] = GET_TESTED(COOLSPIN_STG_ON_);

  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(229);
    PRINT_PARAM(COOLSPIN_OUT_ESK_value, ",");           
    PRINT_PARAM(COOLSPIN_MSG_K_04,  ":");               
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("_STG_ON_", expected_result[0], result[0]);
  #endif

}


/**
 * @brief   CoolSpin_test_229_002
 * @details ТВУ207.ТНУ001 Выдача/снятие команды «СТГ Вкл» во время ХП
 * 
 * @param   OUT.ESK.value     = 0               - Управление ЭСК основной канал
 * @param   K_04              = 1               - 10 Отказ прокрутки в ОС
 * @return  _STG_ON_          = 0               - Включение СТГ
 */
void CoolSpin_test_229_002(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_OUT_ESK_value) = 0;
    _TESTED(COOLSPIN_MSG_K_04)      = 1;
    _TESTED(COOLSPIN_STG_ON_)       = 1; //pre_inverted
  SETUP_TESTED();

  //ACT
  CoolSpin_CntWrapperInit(); 
  result[0] = GET_TESTED(COOLSPIN_STG_ON_);
  
  //ASSERT
  expected_result[0] = 0;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(229);
    PRINT_PARAM(COOLSPIN_OUT_ESK_value, ",");           
    PRINT_PARAM(COOLSPIN_MSG_K_04,  ":");               
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_RESULT("_STG_ON_", expected_result[0], result[0]);
  #endif

}

/**
 * @brief   CoolSpin_test_229_003
 * @details ТВУ207.ТНУ001 Выдача/снятие команды «СТГ Вкл» во время ХП
 * 
 * @param   EngState          = _COOL_INIT_     - Состояние двигателя и БАРК
 * @param   cntTime           = 0               - Счетчик времени холодной прокрутки
 * @return  _STG_ON_          = 1               - Включение СТГ
 */
void CoolSpin_test_229_003(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_INIT_;
    _TESTED(COOLSPIN_STG_ON_)    = 0; //pre_inverted
    _TESTED(COOLSPIN_EngineMode) = 0; //pre_inverted
  SETUP_TESTED();

  //ACT
  CoolSpin_CntWrapperInit(); 
  result[0] = GET_TESTED(COOLSPIN_STG_ON_);
  result[1] = GET_TESTED(COOLSPIN_EngineMode);

  //------------------------------------------------------------
  
  //ASSERT
  expected_result[0] = 1;
  expected_result[1] = _EM_COOLSPIN;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(229);
    PRINT_PARAM(COOLSPIN_EngState,   ",");
    TEST_ASSERT_EQUAL_UINT16(   expected_result[0], result[0]);
    PRINT_RESULT("_STG_ON_",    expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(   expected_result[1], result[1]);
    PRINT_RESULT("EngineMode",  expected_result[1], result[1]);
  #endif

}

/**
 * @brief   CoolSpin_test_229_004
 * @details ТВУ207.ТНУ001 Выдача/снятие команды «СТГ Вкл» во время ХП
 * 
 * @param   EngState          = _COOL_EXECUTE_  - Состояние двигателя и БАРК
 * @param   cntTime           = _time_(20)      - Счетчик времени холодной прокрутки
 * @return  _STG_ON_          = 0               - Выключение СТГ
 * @return  EngineMode        = _EM_NOMODE      - Останов Дв
 */
void CoolSpin_test_229_004(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //------------------------------------------------------------
  // Проверка _STG_ON_ ==> 0
  //------------------------------------------------------------

  //ARRANGE
  RESET_TESTED();
    _TESTED(COOLSPIN_EngState)   = _ST_COOLSPIN_ | _COOL_EXECUTE_;
    _TESTED(COOLSPIN_STG_ON_)    = 1; //pre_inverted
    _TESTED(COOLSPIN_EngineMode) = 1; //pre_inverted
  SETUP_TESTED();

  //  ПРЕДВАРИТЕЛЬНО:
  //  добегаем до последнего такта нахождения с _COOL_EXECUTE_
  CoolSpin_CntWrapperInit(); 
  CoolSpin_CntWrapperRepeatUntil(_time_(20));
  //  ОСНОВНАЯ ЧАСТЬ: имеем cntTime = (_time_(20))
  //  на следующем шаге можем проверять различные условия

  //ACT
  CoolSpin_CntWrapperExecute(); 
  result[0] = GET_TESTED(COOLSPIN_STG_ON_);
  result[1] = GET_TESTED(COOLSPIN_EngineMode);

  //------------------------------------------------------------
  
  //ASSERT
  expected_result[0] = 0;
  expected_result[1] = _EM_NOMODE;
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(229);
    PRINT_PARAM(COOLSPIN_EngState,   ",");
    TEST_ASSERT_EQUAL_UINT16(   expected_result[0], result[0]);
    PRINT_RESULT("_STG_ON_",    expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(   expected_result[1], result[1]);
    PRINT_RESULT("EngineMode",  expected_result[1], result[1]);
  #endif

}
