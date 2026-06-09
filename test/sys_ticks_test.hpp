/**
 * @file sys_ticks_test.hpp
 * @brief Функция инициализации таймера для формирования системных тиков
 * 
 */
#ifndef	_SYSTICKS_TEST_HPP_
#define	_SYSTICKS_TEST_HPP_

#include "tests.hpp"


///////////////////////////////////////////////////////////////////////////////
//TESTED FUNCTION

///////////////////////////////////////////////////////////////////////////////
//
/** @brief  sys_ticks
 *         Функция инициализации таймера для формирования системных тиков
 * ----------------------------------------------------------------------------
 * Номер требования	  Тестируемая функция
 * ----------------------------------------------------------------------------
 * ПТНУ134            get_ms_value                             685
 * ПТНУ003            tmr_sys_ticks_init                       686
 * ПТНУ396            tmr_sys_ticks_post_irq_handler           687
 * ПТНУ183            wait                                     688
 * ----------------------------------------------------------------------------
 */
///////////////////////////////////////////////////////////////////////////////


extern volatile uint32_t ms_cnt;

///////////////////////////////////////////////////////////////////////////////

#define _PROJ_NAME_685     "vikm468332010"
#define _PTNU_NAME_685     "ПТНУ134"
#define _FUNC_NAME_685     "get_ms_value"

/** get_ms_value_test_1
 *  ПТНУ134            Функция выдачи значения миллисекунд
 *  ПО должно обеспечивать выдачу значения миллисекунд в соответствии с логикой:
 *  Вернуть значение ms_cnt
 */
static void get_ms_value_test_1(void); // Проверка ...

void sys_ticks_test_685(void)
{
#if !defined(coverageTest)
  RUN_TEST(get_ms_value_test_1);
#else
  get_ms_value_test_1();
#endif
}

//-----------------------------------------------------------------------------

#define _PROJ_NAME_686     "vikm468332010"
#define _PTNU_NAME_686     "ПТНУ003"
#define _FUNC_NAME_686     "tmr_sys_ticks_init"

/** tmr_sys_ticks_init_test_1
 *  ПТНУ003            Инициализация системного таймера
 *  ПО должно обеспечить работу системного таймера с частотой 1 мс соответствии с логикой:
 *  Разрешить тактирование таймера
 *  Установить делитель тактовой частоты таймера = 16
 *  Установить основание счета основного счетчика = 7999
 *  Разрешить прерывания по совпадению
 *  Разрешить счет вверх по TIM_CLK
 *  Снять флаг прерывания таймера
 *  Установить приоритет прерыванию = 1
 *  Включить прерывание таймера
 *  Описание:	В виду ошибки системного таймера – используется таймер периферии 
 *            в соответствии с «0011 Ошибка системного таймера» спецификации ошибки 
 *            в микроконтроллере 1986ВЕ1Т.
 *            Тактирование таймера производится в соответствии с разделом 23 
 *            «Таймеры общего назначения» спецификации 1986ВЕ1Т.

 */
static void tmr_sys_ticks_init_test_1(void);  // Проверка Инициализация системного таймера

void sys_ticks_test_686(void)
{
#if !defined(coverageTest)
  RUN_TEST(tmr_sys_ticks_init_test_1);
#else
  tmr_sys_ticks_init_test_1();
#endif
}


//-----------------------------------------------------------------------------

#define _PROJ_NAME_687     "vikm468332010"
#define _PTNU_NAME_687     "ПТНУ396"
#define _FUNC_NAME_687     "tmr_sys_ticks_post_irq_handler"

/** tmr_sys_ticks_post_irq_handler_test_1
 *  ПТНУ396            Функция пост-обработки прерываний системного таймера
 *  ПО должно обеспечивать пост-обработку прерывания от 2-го таймера в соответствии с логикой:
 *  Сформировать системные тики по прерываниям таймера, используемого в качестве системного

 */
static void tmr_sys_ticks_post_irq_handler_test_1(void);  // Проверка пост-обработки прерываний

void sys_ticks_test_687(void)
{
#if !defined(coverageTest)
  RUN_TEST(tmr_sys_ticks_post_irq_handler_test_1);
#else
  tmr_sys_ticks_post_irq_handler_test_1();
#endif
}


//-----------------------------------------------------------------------------

#define _PROJ_NAME_688     "vikm468332010"
#define _PTNU_NAME_688     "ПТНУ183"
#define _FUNC_NAME_688     "wait"

/** wait_test_1
 *  ПТНУ183  Функция формирования задержки кратной 1 мс
 *  ПО должно обеспечивать формирование задержки в соответствии с логикой:
 *  ЕСЛИ  : Прошло времени < задержка
 *  ТО    : Продолжить ожидание 
 *  ИНАЧЕ : Завершить выполнение
 */
static void wait_test_1(void); // Проверка формирования задержки

void sys_ticks_test_688(void)
{
#if !defined(coverageTest)
  RUN_TEST(wait_test_1);
#else
  wait_test_1();
#endif
}


///////////////////////////////////////////////////////////////////////////////

enum TESTED_PARAM {
  //STATE ----------------------
    MS_CNT  // значение счетчика sys_ticks
  , DELAY   // значение задержки счетчика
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
  ms_cnt = _TESTED(MS_CNT);
}
void update_tested_output_param() {

}

///////////////////////////////////////////////////////////////////////////////

/**
 * @brief Фейковая задержка
 * Замена исходной функции wait() по причине отсутствия системного таймера
 * и системных прерываний.
 * @param delay 
 */
void wait_FAKE(uint32_t delay)
{
	volatile uint32_t start = ms_cnt;
	uint32_t elapsed;
	
	do
	{
		elapsed = ms_cnt;
		elapsed -= start;
    if (elapsed >= delay) break;
    ms_cnt++;
	} while (true); // while (elapsed < delay);
}

#endif    // _SYS_TICKS_TEST_HPP_
