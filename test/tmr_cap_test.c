/**
 * @file tmr_cap_test.c
 * @brief Функция тестирования функций таймеров
 * 
 */
#include "tmr_cap_test.h"
#include "tmr_cap_test.hpp"
#include "tmr_cap_test1.hpp"


void tmr_cap_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(tmr_cap_test_690_001);
    RUN_TEST(tmr_cap_test_691_001);
    RUN_TEST(tmr_cap_test_692_001);
    RUN_TEST(tmr_cap_test_693_001);
    RUN_TEST(tmr_cap_test_694_001);
    RUN_TEST(tmr_cap_test_695_001);
    RUN_TEST(tmr_cap_test_696_001);
    RUN_TEST(tmr_cap_test_697_001);
    RUN_TEST(tmr_cap_test_698_001);
    RUN_TEST(tmr_cap_test_699_001);
    RUN_TEST(tmr_cap_test_700_001);
    RUN_TEST(tmr_cap_test_701_001);
    RUN_TEST(tmr_cap_test_702_001);
    RUN_TEST(tmr_cap_test_703_001);
    RUN_TEST(tmr_cap_test_704_001);
    RUN_TEST(tmr_cap_test_705_001);
    RUN_TEST(tmr_cap_test_706_001);
    RUN_TEST(tmr_cap_test_707_001);
    RUN_TEST(tmr_cap_test_708_001);
    RUN_TEST(tmr_cap_test_709_001);
    RUN_TEST(tmr_cap_test_710_001);
#else
    tmr_cap_test_690_001();
    tmr_cap_test_691_001();
    tmr_cap_test_692_001();
    tmr_cap_test_693_001();
    tmr_cap_test_694_001();
    tmr_cap_test_695_001();
    tmr_cap_test_696_001();
    tmr_cap_test_697_001();
    tmr_cap_test_698_001();
    tmr_cap_test_699_001();
    tmr_cap_test_700_001();
    tmr_cap_test_701_001();
    tmr_cap_test_702_001();
    tmr_cap_test_703_001();
    tmr_cap_test_704_001();
    tmr_cap_test_705_001();
    tmr_cap_test_706_001();
    tmr_cap_test_707_001();
    tmr_cap_test_708_001();
    tmr_cap_test_709_001();
    tmr_cap_test_710_001();
#endif
}



///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief tmr_cap_test_690_001
 * @details ПТНУ203    Функция расчета оборотов по результатам захвата
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_690_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t res;
  uint8_t ch_num;
  float rpms;
  float Lkr;
  //ACT
  res = calc_freq(ch_num, &rpms, &Lkr);
  //ASSERT

}

/**
 * @brief tmr_cap_test_691_001
 * @details ПТНУ204   Расчет частоты по результатам захвата
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_691_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t res;
  uint8_t ch_num;
  float rpms;
  float Lkr;
  //ACT
  res = calc_freq(ch_num, &rpms, &Lkr);
  //ASSERT

}

/**
 * @brief tmr_cap_test_692_001
 * @details ПТНУ205    Расчет оборотов в процентах
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_692_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t res;
  uint8_t ch_num;
  float rpms;
  float Lkr;
  //ACT
  res = calc_freq(ch_num, &rpms, &Lkr);
  //ASSERT

}

/**
 * @brief tmr_cap_test_693_001
 * @details ПТНУ073    Функция перезапуска таймера захвата частот.
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_693_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  restart_caption();
  //ASSERT
}

/**
 * @brief tmr_cap_test_694_001
 * @details ПТНУ071    Функция настройки использования каналов определения оборотов
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_694_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  uint8_t ch_num;
  int8_t is_use;
  uint8_t z;
  int8_t flag_Lkr;
  float freq_100;
  //ACT
  settings_freq_channel(ch_num,  is_use,  z,  flag_Lkr,  freq_100);
  //ASSERT
}

/**
 * @brief tmr_cap_test_695_001
 * @details ПТНУ129    Остановка таймера захвата частот
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_695_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  stop_caption();
  //ASSERT
}

/**
 * @brief tmr_cap_test_696_001
 * @details ПТНУ445    Функция инициализации канала таймера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_696_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  MDR_TIMER_TypeDef *TIMERx;
  const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct;
  //ACT
  TIMER_ChnInit(TIMERx, TIMER_ChnInitStruct);
  //ASSERT
}

/**
 * @brief tmr_cap_test_697_001
 * @details ПТНУ447    Функция инициализации выхода канала таймера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_697_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  MDR_TIMER_TypeDef *TIMERx;
  const TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct;
  //ACT
  TIMER_ChnOutInit(TIMERx, TIMER_ChnOutInitStruct);
  //ASSERT
}

/**
 * @brief tmr_cap_test_698_001
 * @details ПТНУ446    Функция инициализации структуры настройки выхода канала таймера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_698_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct;
  //ACT
  TIMER_ChnOutStructInit(TIMER_ChnOutInitStruct);
  //ASSERT
}

/**
 * @brief tmr_cap_test_699_001
 * @details ПТНУ444    Функция инициализации структуры настройки канала таймера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_699_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  TIMER_ChnInitTypeDef *TIMER_ChnInitStruct;
  //ACT
  TIMER_ChnStructInit(TIMER_ChnInitStruct);
  //ASSERT
}

/**
 * @brief tmr_cap_test_700_001
 * @details ПТНУ450    Функция сброса флага прерывания таймера захвата частот
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_700_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  MDR_TIMER_TypeDef* TIMERx;
  uint32_t Flags;
  //ACT
  TIMER_ClearITPendingBit(TIMERx, Flags);
  //ASSERT
}

/**
 * @brief tmr_cap_test_701_001
 * @details ПТНУ075    Функция смены состояния таймера.
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_701_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  MDR_TIMER_TypeDef* TIMERx;
  FunctionalState NewState;
  //ACT
  TIMER_Cmd(TIMERx, NewState);
  //ASSERT
}

/**
 * @brief tmr_cap_test_702_001
 * @details ПТНУ451    Функция получения результата захвата частоты каналом таймера захвата частот
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_702_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  uint32_t res;
  MDR_TIMER_TypeDef* TIMERx;
  uint32_t Channel;
  //ACT
  res = TIMER_GetChnCapture(TIMERx, Channel);
  //ASSERT
}

/**
 * @brief tmr_cap_test_703_001
 * @details ПТНУ452    Функция состояния таймера захвата частот
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_703_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  FlagStatus res;
  MDR_TIMER_TypeDef* TIMERx;
  uint32_t Flag;
  //ACT
  res = TIMER_GetFlagStatus(TIMERx, Flag);
  //ASSERT
}

/**
 * @brief tmr_cap_test_704_001
 * @details ПТНУ074    Функция настройки прерываний таймера.
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_704_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  MDR_TIMER_TypeDef* TIMERx;
  uint32_t TIMER_IT;
  FunctionalState NewState;
  //ACT
  TIMER_ITConfig(TIMERx, TIMER_IT, NewState);
  //ASSERT
}

/**
 * @brief tmr_cap_test_705_001
 * @details ПТНУ442    Функция инициализации 3-го канала 3-го таймера микроконтроллера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_705_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_ch3_init();
  //ASSERT
}

/**
 * @brief tmr_cap_test_706_001
 * @details ПТНУ443    Функция инициализации линий ввода/вывода 3-го канала 3-го таймера микроконтроллера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_706_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_ch3_port_init();
  //ASSERT
}

/**
 * @brief tmr_cap_test_707_001
 * @details ПТНУ448    Функция инициализации 4-го канала 3-го таймера микроконтроллера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_707_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_ch4_init();
  //ASSERT
}

/**
 * @brief tmr_cap_test_708_001
 * @details ПТНУ449    Функция инициализации линий ввода/вывода 4-го канала 3-го таймера микроконтроллера
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_708_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_ch4_port_init();
  //ASSERT
}

/**
 * @brief tmr_cap_test_709_001
 * @details ПТНУ072    Инициализация таймера захвата частот.
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_709_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_init();
  //ASSERT
}

/**
 * @brief tmr_cap_test_710_001
 * @details ПТНУ398    Функция пост-обработки таймера захвата частот
 * @param   
 * @param   
 * @return  
 * @return  
 */
void tmr_cap_test_710_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE
  //ACT
  tmr_cap_post_irq_handler();
  //ASSERT
}
