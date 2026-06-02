/*!
*@file tmr_cap.c
*@brief Файл реализации функций драйвера таймера захвата частот
*/
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "../../common/mcu/ve1t/drivers/port.h"

#include "tmr_cap.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/
#define  FREQ_PRESCALER            80
/*!
*@def FREQ_SAMPLE
*@brief Частота тактирования таймера захвата, необходимая для расчета частоты вращения, Гц
*/
/* #define  FREQ_SAMPLE              16000000.0f */
/* #define  FREQ_SAMPLE              12800000.0f */
/* #define  FREQ_SAMPLE              6400000.0f */
#define  FREQ_SAMPLE              128000000 / FREQ_PRESCALER

/*!
*@def CALLS_CALC_FREQ_MAX_VAL
*@brief Максимальное значение счетчика вызовов функции расчета частоты
*Используется в случае низких входных частот и для определения \n
*отсутствия входнгой частоты \n
*Определяется исходя из частоты вызова функции расчета оборотов \n
*и минимальной измеряемой частоты входного сигнала \n \n
*/
#define  CALLS_CALC_FREQ_MAX_VAL        16

/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/
/*!
*@var static PORT_InitTypeDef TMR_CAP_PortInit
*@brief Структура для инициализации линий порта каналов таймера микроконтроллера
*/
static PORT_InitTypeDef TMR_CAP_PortInit;
/*!
*@var static TIMER_ChnInitTypeDef TMR_CAP_ChnInit
*@brief Структура для инициализации каналов таймера микроконтроллера
*/
static TIMER_ChnInitTypeDef TMR_CAP_ChnInit;
/*!
*@var static TIMER_ChnOutInitTypeDef TMR_CAP_ChnOutInit
*@brief Структура для инициализации выхода канала таймера микроконтроллера
*/
static TIMER_ChnOutInitTypeDef TMR_CAP_ChnOutInit;

/*!
*@var static int8_t ch_3_is_use
*@brief Признак использования данных из регистра захвата частот в 3-м канале таймера
*/
static int8_t ch_3_is_use = -1;
/*!
*@var static int8_t ch_4_is_use
*@brief Признак использования данных из регистра захвата частот в 4-м канале таймера
*/
static int8_t ch_4_is_use = -1;

/*!
*@var static tmr_cap_data cap_data_rpms[2]
*@brief Массив структур для накопления результатов захвата частот
*/
static tmr_cap_data cap_data_rpms[2];

/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/
/*!
*@fn static void TIMER_ChnStructInit(TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
*@brief Функция инициализации структуры настройки каналов таймера
*/
static void TIMER_ChnStructInit(TIMER_ChnInitTypeDef *TIMER_ChnInitStruct);
/*!
*@fn static void TIMER_ChnInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
*@brief Функция иницализации канала таймера
*/
static void TIMER_ChnInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct);
/*!
*@fn static void TIMER_ClearITPendingBit(MDR_TIMER_TypeDef* TIMERx, uint32_t Flags)
*@brief Функция сброса флагов таймера
*/
static void TIMER_ClearITPendingBit(MDR_TIMER_TypeDef* TIMERx, uint32_t Flags);
/*!
*@fn static void TIMER_Cmd(MDR_TIMER_TypeDef* TIMERx, FunctionalState NewState)
*@brief Функция смены состояния таймера
*/
static void TIMER_Cmd(MDR_TIMER_TypeDef* TIMERx, FunctionalState NewState);
/*!
*@fn static void TIMER_ITConfig(MDR_TIMER_TypeDef* TIMERx, uint32_t TIMER_IT, FunctionalState NewState)
*@brief Функция настройки прерываний таймера
*/
static void TIMER_ITConfig(MDR_TIMER_TypeDef* TIMERx, uint32_t TIMER_IT, FunctionalState NewState);
/*!
*@fn static uint32_t TIMER_GetChnCapture(MDR_TIMER_TypeDef* TIMERx, uint32_t Channel)
*@brief Функция получения результата захвата частоты каналом таймера
*/
static uint32_t TIMER_GetChnCapture(MDR_TIMER_TypeDef* TIMERx, uint32_t Channel);

/*!
*@fn static void tmr_cap_ch3_port_init(void)
*@brief Функция инициализации линий ввода/вывода порта 3-го канала 3-го таймера микроконтроллера
*/
static void tmr_cap_ch3_port_init(void);
/*!
*@fn static void tmr_cap_ch4_port_init(void)
*@brief Функция инициализации линий ввода/вывода порта 4-го канала 3-го таймера микроконтроллера
*/
static void tmr_cap_ch4_port_init(void);
/*!
*@fn static void tmr_cap_ch3_init(void)
*@brief Функция инициализации 3-го канала 3-го таймера микроконтроллера
*/
static void tmr_cap_ch3_init(void);
/*!
*@fn static void tmr_cap_ch4_init(void)
*@brief Функция инициализации 4-го канала 3-го таймера микроконтроллера
*/
static void tmr_cap_ch4_init(void);


/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/
/*!
*@fn static void TIMER_ChnStructInit(TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
*Производит инициализацию стуктуры настройки канала таймера \n
*значениями по умолчанию \n \n
*
*@param TIMER_ChnInitTypeDef *TIMER_ChnInitStruct - указатель на инициализируемую структуру настройки канала таймера
*@return нет
*/
static void TIMER_ChnStructInit(TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
{
  TIMER_ChnInitStruct->TIMER_CH_Number          = TIMER_CHANNEL1;
  TIMER_ChnInitStruct->TIMER_CH_Mode            = TIMER_CH_MODE_PWM;
  TIMER_ChnInitStruct->TIMER_CH_ETR_Ena         = DISABLE;
  TIMER_ChnInitStruct->TIMER_CH_ETR_Reset       = TIMER_CH_ETR_RESET_Disable;
  TIMER_ChnInitStruct->TIMER_CH_BRK_Reset       = TIMER_CH_BRK_RESET_Disable;
  TIMER_ChnInitStruct->TIMER_CH_REF_Format      = TIMER_CH_REF_Format0;
  TIMER_ChnInitStruct->TIMER_CH_Prescaler       = TIMER_CH_Prescaler_None;
  TIMER_ChnInitStruct->TIMER_CH_EventSource     = TIMER_CH_EvSrc_PE;
  TIMER_ChnInitStruct->TIMER_CH_FilterConf      = TIMER_Filter_1FF_at_TIMER_CLK;
  TIMER_ChnInitStruct->TIMER_CH_CCR_UpdateMode  = TIMER_CH_CCR_Update_Immediately;
  TIMER_ChnInitStruct->TIMER_CH_CCR1_Ena        = DISABLE;
  TIMER_ChnInitStruct->TIMER_CH_CCR1_EventSource = TIMER_CH_CCR1EvSrc_PE;
}

/*!
*@fn static void TIMER_ChnInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
*@param MDR_TIMER_TypeDef *TIMERx - указатель на используемый таймер
*@param const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct - указатель на структуру инициализации канала таймера
*@return нет
*/
static void TIMER_ChnInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnInitTypeDef *TIMER_ChnInitStruct)
{
  /* Локальные переменные */
  uint32_t tmpreg_CH_Number;
  uint32_t tmpreg_CH_CNTRL;
  uint32_t tmpreg_CH_CNTRL2;

  tmpreg_CH_CNTRL = TIMER_ChnInitStruct->TIMER_CH_Mode
          + TIMER_ChnInitStruct->TIMER_CH_ETR_Reset
          + TIMER_ChnInitStruct->TIMER_CH_BRK_Reset
          + TIMER_ChnInitStruct->TIMER_CH_REF_Format
          + (TIMER_ChnInitStruct->TIMER_CH_Prescaler << TIMER_CH_CNTRL_CHPSC_Pos)
          + TIMER_ChnInitStruct->TIMER_CH_EventSource
          + (TIMER_ChnInitStruct->TIMER_CH_FilterConf << TIMER_CH_CNTRL_CHFLTR_Pos);

  if (TIMER_ChnInitStruct->TIMER_CH_ETR_Ena != DISABLE)
  {
    tmpreg_CH_CNTRL += TIMER_CH_CNTRL_ETREN;
  }

  tmpreg_CH_Number = TIMER_ChnInitStruct->TIMER_CH_Number;

  *(&TIMERx->CH1_CNTRL + tmpreg_CH_Number) = tmpreg_CH_CNTRL;

  tmpreg_CH_CNTRL2 = TIMER_ChnInitStruct->TIMER_CH_CCR_UpdateMode
          + TIMER_ChnInitStruct->TIMER_CH_CCR1_EventSource;

  if (TIMER_ChnInitStruct->TIMER_CH_CCR1_Ena != DISABLE)
  {
    tmpreg_CH_CNTRL2 += TIMER_CH_CNTRL2_CCR1_EN;
  }

  *(&TIMERx->CH1_CNTRL2 + tmpreg_CH_Number) = tmpreg_CH_CNTRL2;
}

/*!
*@fn static void TIMER_ChnOutStructInit(TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct)
*Иницализирует структуру настройки выхода канала \n
*таймера значениями по умолчанию \n \n
*
*@param TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct - указатель на иницализируемую структуру
*@return
*/
static void TIMER_ChnOutStructInit(TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct)
{
  TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Polarity = TIMER_CHOPolarity_NonInverted;
  TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Source = TIMER_CH_OutSrc_Only_0;
  TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Mode = TIMER_CH_OutMode_Input;
  TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Polarity = TIMER_CHOPolarity_NonInverted;
  TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Source = TIMER_CH_OutSrc_Only_0;
  TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Mode = TIMER_CH_OutMode_Input;
  TIMER_ChnOutInitStruct->TIMER_CH_DTG_MainPrescaler = 0;
  TIMER_ChnOutInitStruct->TIMER_CH_DTG_AuxPrescaler = 0;
  TIMER_ChnOutInitStruct->TIMER_CH_DTG_ClockSource = TIMER_CH_DTG_ClkSrc_TIMER_CLK;
}

/*!
*@fn static void TIMER_ChnOutInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct)
*@param MDR_TIMER_TypeDef *TIMERx - указатель на используемый таймер
*@param const TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct - указатель на структуру инициализации канала таймера
*@return нет
*/
static void TIMER_ChnOutInit(MDR_TIMER_TypeDef *TIMERx, const TIMER_ChnOutInitTypeDef *TIMER_ChnOutInitStruct)
{
  /* Локальные переменные */
  uint32_t tmpreg_CH_Number;
  uint32_t tmpreg_CH_CNTRL1;
  uint32_t tmpreg_CH_DTG;

  tmpreg_CH_CNTRL1 = (TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Polarity << TIMER_CH_CNTRL1_INV_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Source << TIMER_CH_CNTRL1_SELO_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_DirOut_Mode << TIMER_CH_CNTRL1_SELOE_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Polarity << TIMER_CH_CNTRL1_NINV_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Source << TIMER_CH_CNTRL1_NSELO_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_NegOut_Mode << TIMER_CH_CNTRL1_NSELOE_Pos);

  tmpreg_CH_Number = TIMER_ChnOutInitStruct->TIMER_CH_Number;

  *(&TIMERx->CH1_CNTRL1 + tmpreg_CH_Number) = tmpreg_CH_CNTRL1;

  tmpreg_CH_DTG = (TIMER_ChnOutInitStruct->TIMER_CH_DTG_MainPrescaler << TIMER_CH_DTG_Pos)
        + (TIMER_ChnOutInitStruct->TIMER_CH_DTG_AuxPrescaler << TIMER_CH_DTGX_Pos)
        + TIMER_ChnOutInitStruct->TIMER_CH_DTG_ClockSource;

  *(&TIMERx->CH1_DTG + tmpreg_CH_Number) = tmpreg_CH_DTG;
}

/*!
*@fn static void TIMER_ClearITPendingBit(MDR_TIMER_TypeDef* TIMERx, uint32_t Flags)
*@param MDR_TIMER_TypeDef* TIMERx - указатель на таймер, флаг которого сбрасывается
*@param uint32_t Flags - сбрасываемый флаг
*@return нет
*/
static void TIMER_ClearITPendingBit(MDR_TIMER_TypeDef* TIMERx, uint32_t Flags)
{
  TIMERx->STATUS = ~Flags;
}

/*!
*@fn static void TIMER_Cmd(MDR_TIMER_TypeDef* TIMERx, FunctionalState NewState)
*@param MDR_TIMER_TypeDef* TIMERx - указатель на таймер, состояние которого меняется
*@param FunctionalState NewState - новое состояние таймера
*@return нет
*/
static void TIMER_Cmd(MDR_TIMER_TypeDef* TIMERx, FunctionalState NewState)
{
  /* Локальные переменные */
  uint32_t tmpreg_CNTRL;

  tmpreg_CNTRL = TIMERx->CNTRL;

  if (NewState != DISABLE)
  {
    tmpreg_CNTRL |= TIMER_CNTRL_CNT_EN;
  }
  else
  {
    tmpreg_CNTRL &= ~TIMER_CNTRL_CNT_EN;
  }

  TIMERx->CNTRL = tmpreg_CNTRL;
}

/*!
*@fn static void TIMER_ITConfig(MDR_TIMER_TypeDef* TIMERx, uint32_t TIMER_IT, FunctionalState NewState)
*@param MDR_TIMER_TypeDef* TIMERx - указатель на таймер, прерывания которого настраиваются
*@param uint32_t TIMER_IT - настраиваемый источник прерываний
*@param FunctionalState NewState - новое состояние прерывания
*@return нет
*/
static void TIMER_ITConfig(MDR_TIMER_TypeDef* TIMERx, uint32_t TIMER_IT, FunctionalState NewState)
{
  /* Локальные переменные */
  uint32_t tmpreg_IE;

  tmpreg_IE = TIMERx->IE;

  if (NewState != DISABLE)
  {
    tmpreg_IE |= TIMER_IT;
  }
  else
  {
    tmpreg_IE &= ~TIMER_IT;
  }

  TIMERx->IE = tmpreg_IE;
}

/*!
*@fn static FlagStatus TIMER_GetFlagStatus(MDR_TIMER_TypeDef* TIMERx, uint32_t Flag)
*@param MDR_TIMER_TypeDef* TIMERx - указатель на таймер, состояние которого запрашивается
*@param uint32_t Flag - флаг, состояние которого запрашивается
*@return состояние флага таймера
*/
static FlagStatus TIMER_GetFlagStatus(MDR_TIMER_TypeDef* TIMERx, uint32_t Flag)
{
  /* Локальные переменные */
  FlagStatus bitstatus;

  if ((TIMERx->STATUS & Flag) == 0)
  {
    bitstatus = RESET;
  }
  else
  {
    bitstatus = SET;
  }

  return bitstatus;
}

/*!
*@fn static uint32_t TIMER_GetChnCapture(MDR_TIMER_TypeDef* TIMERx, uint32_t Channel)
*@param MDR_TIMER_TypeDef* TIMERx - указатель на таймер, результат захвата в котором запрашивается
*@param uint32_t Channel - номер канала таймера, результат захвата в котором запрашивается
*@return результат захвата
*/
static uint32_t TIMER_GetChnCapture(MDR_TIMER_TypeDef* TIMERx, uint32_t Channel)
{
  /* Локальные переменные */
  __IO uint32_t *tmpreg_CCRx;
  uint32_t tmpreg;

  tmpreg_CCRx = &TIMERx->CCR1 + Channel;
  tmpreg = *tmpreg_CCRx;

  return tmpreg;
}

/*!
*@fn static void tmr_cap_ch3_port_init(void)
*TMR_CAP_PORT_ENABLE,TMR_CAP_IN_3 и TMR_CAP_PORT должны \n
*быть определены в файле board.h именно с такими именами \n \n
*
*@param нет
*@return нет
*/
static void tmr_cap_ch3_port_init(void)
{
  MDR_RST_CLK->PER_CLOCK |= TMR_CAP_PORT_ENABLE;
  TMR_CAP_PortInit.PORT_FUNC = TMR_CAP_PORT_FUNC;
  TMR_CAP_PortInit.PORT_OE = PORT_OE_IN;
  TMR_CAP_PortInit.PORT_MODE = PORT_MODE_DIGITAL;
  TMR_CAP_PortInit.PORT_Pin = TMR_CAP_IN_3;
  TMR_CAP_PortInit.PORT_SPEED = PORT_SPEED_MAXFAST;
  port_init(TMR_CAP_PORT, &TMR_CAP_PortInit);
}

/*!
*@fn static void tmr_cap_ch4_port_init(void)
*TMR_CAP_PORT_ENABLE,TMR_CAP_IN_4 и TMR_CAP_PORT должны \n
*быть определены в файле board.h именно с такими именами \n \n
*
*@param нет
*@return нет
*/
static void tmr_cap_ch4_port_init(void)
{
  MDR_RST_CLK->PER_CLOCK |= TMR_CAP_PORT_ENABLE;
  TMR_CAP_PortInit.PORT_FUNC = TMR_CAP_PORT_FUNC;
  TMR_CAP_PortInit.PORT_OE = PORT_OE_IN;
  TMR_CAP_PortInit.PORT_MODE = PORT_MODE_DIGITAL;
  TMR_CAP_PortInit.PORT_Pin = TMR_CAP_IN_4;
  TMR_CAP_PortInit.PORT_SPEED = PORT_SPEED_MAXFAST;
  port_init(TMR_CAP_PORT, &TMR_CAP_PortInit);
}

/*!
*@fn static void tmr_cap_ch3_init(void)
*TMR_CAP должен быть определен в файле board.h именно с таким именем
*
*@param нет
*@return нет
*/
static void tmr_cap_ch3_init(void)
{
  /* Сначала инициализирую порт канала таймера */
  tmr_cap_ch3_port_init();

  /* Инициализация 3-го канала таймера */
  TIMER_ChnStructInit(&TMR_CAP_ChnInit);
  /* Номер канала */
  TMR_CAP_ChnInit.TIMER_CH_Number = TIMER_CHANNEL3;
  /* Режим канала - захват */
  TMR_CAP_ChnInit.TIMER_CH_Mode = TIMER_CH_MODE_CAPTURE;
  /* Передний фронт импульса */
//  TMR_CAP_ChnInit.TIMER_CH_EventSource = TIMER_CH_EvSrc_PE;
  TMR_CAP_ChnInit.TIMER_CH_EventSource = TIMER_CH_EvSrc_NE;
  TIMER_ChnInit(TMR_CAP, &TMR_CAP_ChnInit);
  
  /* Инициализация выхода 3-го канала таймера */
  TIMER_ChnOutStructInit(&TMR_CAP_ChnOutInit);
  /* Номер канала */
  TMR_CAP_ChnOutInit.TIMER_CH_Number = TIMER_CHANNEL3;
  /* Прямой выход канала неинвертирован */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Polarity = TIMER_CHOPolarity_NonInverted;
  /* Прямой выход канала всега 0 */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Source = TIMER_CH_OutSrc_Only_0;
  /* Прямой выход канала является входом */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Mode = TIMER_CH_OutMode_Input;
  TIMER_ChnOutInit(TMR_CAP, &TMR_CAP_ChnOutInit);
}

/*!
*@fn static void tmr_cap_ch4_init(void)
*TMR_CAP должен быть определен в файле board.h именно с таким именем
*
*@param нет
*@return нет
*/
static void tmr_cap_ch4_init(void)
{
  /* Сначала инициализирую порт канала таймера */
  tmr_cap_ch4_port_init();

  /* Инициализация 4-го канала таймера */
  TIMER_ChnStructInit(&TMR_CAP_ChnInit);
  /* Номер канала */
  TMR_CAP_ChnInit.TIMER_CH_Number = TIMER_CHANNEL4;
  /* Режим канала - захват */
  TMR_CAP_ChnInit.TIMER_CH_Mode = TIMER_CH_MODE_CAPTURE;
  /* Передний фронт импульса */
//  TMR_CAP_ChnInit.TIMER_CH_EventSource = TIMER_CH_EvSrc_PE;
  TMR_CAP_ChnInit.TIMER_CH_EventSource = TIMER_CH_EvSrc_NE;
  TIMER_ChnInit(TMR_CAP, &TMR_CAP_ChnInit);
  
  /* Инициализация выхода 4-го канала таймера */
  TIMER_ChnOutStructInit(&TMR_CAP_ChnOutInit);
  /* Номер канала */
  TMR_CAP_ChnOutInit.TIMER_CH_Number = TIMER_CHANNEL4;
  /* Прямой выход канала неинвертирован */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Polarity=TIMER_CHOPolarity_NonInverted;
  /* Прямой выход канала всега 0 */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Source = TIMER_CH_OutSrc_Only_0;
  /* Прямой выход канала является входом */
  TMR_CAP_ChnOutInit.TIMER_CH_DirOut_Mode = TIMER_CH_OutMode_Input;
  TIMER_ChnOutInit(TMR_CAP, &TMR_CAP_ChnOutInit);
}

/*------------------------------------------------------------------------------
        Глобальные функции
-------------------------------------------------------------------------------*/
/*!
*@fn void void settings_freq_channel(uint8_t ch_num, int8_t is_use, uint8_t z, int8_t flag_Lkr, float freq_100)
*ВНИМАНИЕ! ЭТА ФУНКЦИЯ ДОЛЖНА БЫТЬ ВЫЗВАНА ДО ВЫЗОВА \n
*ФУНКЦИИ ИНИЦИАЛИЗАЦИИ ТАЙМЕРА ЗАХВАТА ЧАСТОТ ВО ИЗБЕЖАНИЕ \n
*ПЕРЕПОЛНЕНИЯ БУФЕРОВ НАКОПЛЕНИЯ РЕЗУЛЬТАТОВ ЗАХВАТА И, КАК \n
*СЛЕДСТВИЕ, АВАРИЙНОГО ЗАВЕРШЕНИЯ РАБОТЫ ПО! \n \n
*
*@param uint8_t ch_num - номер канала
*@param int8_t is_use - признак использования (-1 - не используется, 1 - используется)
*@param uint8_t z -  число зубьев индуктора
*@param int8_t flag_Lkr - флаг запуска расчета угла скручивания (-1 -  выключает расчет, 1 - включает расчет)
*@param float freq_100 - частота, соответствующая 100% оборотов
*@return нет
*/
void settings_freq_channel(uint8_t ch_num, int8_t is_use, uint8_t z, int8_t flag_Lkr, float freq_100)
{
  /* Сохраняются признаки использования каналов.
  Сохранение признака использования
  канала нужно для предотвращения
  переполнения буферов, на случай
  если канал не используется в работе,
  но прерывания будут поступать. При
  нормальной работе буферы сбрасываются и
  позиция очередного элемента в буферах
  устанавливается на начало при перезапуске
  измерения */
  if(is_use != -1)
  {
    switch (ch_num)
    {
      case 3:
        ch_3_is_use = is_use;
        cap_data_rpms[0].freq_100 = freq_100;
        cap_data_rpms[0].flag_Lkr = flag_Lkr;
        cap_data_rpms[0].z = z;
        break;
      case 4:
        ch_4_is_use = is_use;
        cap_data_rpms[1].freq_100 = freq_100;
        cap_data_rpms[1].flag_Lkr = flag_Lkr;
        cap_data_rpms[1].z = z;
        break;
      default:
        break;
    }
  }
}

/*!
*@fn void tmr_cap_init(void)
*Таймер микроконтроллера инициализируется для \n
*работы в режиме захвата. \n
*TMR_CAP должен быть определен в файле board.h \n
*именно с таким именем \n \n
*
*
*@param нет
*@return нет
*/
void tmr_cap_init(void)
{
  /* Локальные переменные */
//  TIMER_CntInitTypeDef TMR_Init;        /* Структура данных для инициализации таймера */
  uint16_t PrescalerValue;          /* Предделитель таймера */
  uint16_t i;
  uint32_t tmpreg;
  uint32_t TIMER_BRG;
  uint32_t tmpreg_CNTRL;
  uint32_t tmpreg_BRKETR_CNTRL;

  MDR_RST_CLK->PER_CLOCK |= TMR_CAP_ENABLE;    /* Разрешение тактирования таймера */
  
  /* Сброс настроект таймера */
  TMR_CAP->CNTRL = 0;
  TMR_CAP->CNT = 0;
  TMR_CAP->PSG = 0;
  TMR_CAP->ARR = 0;

  TMR_CAP->CH1_CNTRL = 0;
  TMR_CAP->CH2_CNTRL = 0;
  TMR_CAP->CH3_CNTRL = 0;
  TMR_CAP->CH4_CNTRL = 0;
  TMR_CAP->CH1_CNTRL1 = 0;
  TMR_CAP->CH2_CNTRL1 = 0;
  TMR_CAP->CH3_CNTRL1 = 0;
  TMR_CAP->CH4_CNTRL1 = 0;
  TMR_CAP->CH1_CNTRL2 = 0;
  TMR_CAP->CH2_CNTRL2 = 0;
  TMR_CAP->CH3_CNTRL2 = 0;
  TMR_CAP->CH4_CNTRL2 = 0;

  TMR_CAP->CCR1 = 0;
  TMR_CAP->CCR2 = 0;
  TMR_CAP->CCR3 = 0;
  TMR_CAP->CCR4 = 0;
  TMR_CAP->CCR11 = 0;
  TMR_CAP->CCR21 = 0;
  TMR_CAP->CCR31 = 0;
  TMR_CAP->CCR41 = 0;
  TMR_CAP->CH1_DTG = 0;
  TMR_CAP->CH2_DTG = 0;
  TMR_CAP->CH3_DTG = 0;
  TMR_CAP->CH4_DTG = 0;
  TMR_CAP->BRKETR_CNTRL = 0;
  TMR_CAP->STATUS = 0;
  TMR_CAP->IE = 0;
  TMR_CAP->DMA_RE = 0;
  TMR_CAP->DMA_REChx[0] = TMR_CAP->DMA_REChx[1] =
      TMR_CAP->DMA_REChx[2] = TMR_CAP->DMA_REChx[3] = 0;
  
  /* Настройка тактирования таймера захвата частот */
  TIMER_BRG = TIMER_HCLKdiv1;
  if(TMR_CAP == MDR_TIMER4)
    tmpreg = MDR_RST_CLK->UART_CLOCK;
  else
    tmpreg = MDR_RST_CLK->TIM_CLOCK;
  
  if (TMR_CAP == MDR_TIMER1)
  {
    tmpreg &= ~RST_CLK_TIM_CLOCK_TIM1_BRG_Msk;
    tmpreg |= TIMER_BRG << RST_CLK_TIM_CLOCK_TIM1_BRG_Pos;
    tmpreg |= RST_CLK_TIM_CLOCK_TIM1_CLK_EN;
  }
  else
  {
    if (TMR_CAP == MDR_TIMER2)
    {
      tmpreg &= ~RST_CLK_TIM_CLOCK_TIM2_BRG_Msk;
      tmpreg |= TIMER_BRG << RST_CLK_TIM_CLOCK_TIM2_BRG_Pos;
      tmpreg |= RST_CLK_TIM_CLOCK_TIM2_CLK_EN;
    }
    else
    {
      if (TMR_CAP == MDR_TIMER3)
      {
        tmpreg &= ~RST_CLK_TIM_CLOCK_TIM3_BRG_Msk;
        tmpreg |= TIMER_BRG << RST_CLK_TIM_CLOCK_TIM3_BRG_Pos;
        tmpreg |= RST_CLK_TIM_CLOCK_TIM3_CLK_EN;
      }
      else
      {
        if(TMR_CAP == MDR_TIMER4)
        {
          tmpreg &= ~RST_CLK_UART_CLOCK_TIM4_BRG_Msk;
          tmpreg |= TIMER_BRG << RST_CLK_UART_CLOCK_TIM4_BRG_Pos;
          tmpreg |= RST_CLK_UART_CLOCK_TIM4_CLK_EN;
        }
      }
    }
  }

  if(TMR_CAP == MDR_TIMER4)
    MDR_RST_CLK->UART_CLOCK = tmpreg;
  else
    MDR_RST_CLK->TIM_CLOCK = tmpreg;
  
  /* PrescalerValue = 19; */            /* Дает опорную частоту таймера 6,4 МГц */
  /* PrescalerValue = 9; */              /* Дает опорную частоту таймера 12,8 МГц */
  /* PrescalerValue = 1; */            /* Дает опорную частоту таймера 64 МГц */
  
  PrescalerValue = FREQ_PRESCALER - 1;

  TMR_CAP->CNT = 0x0;
  TMR_CAP->PSG = PrescalerValue;
  TMR_CAP->ARR = 0xFFFFFF;

  /* Новые параметры для регитсра CNTRL */
  tmpreg_CNTRL = TIMER_CntMode_ClkFixedDir
        + TIMER_CntDir_Up
        + TIMER_EvSrc_None
        + TIMER_FDTS_TIMER_CLK_div_1
        + TIMER_ARR_Update_Immediately;

  TMR_CAP->CNTRL = tmpreg_CNTRL;

  tmpreg_BRKETR_CNTRL = (TIMER_Filter_1FF_at_TIMER_CLK << TIMER_BRKETR_CNTRL_ETR_FILTER_Pos)
            + TIMER_ETR_Prescaler_None
            + TIMER_ETRPolarity_NonInverted
            + TIMER_BRKPolarity_NonInverted;

  TMR_CAP->BRKETR_CNTRL = tmpreg_BRKETR_CNTRL;
  
  NVIC_SetPriority(TMR_CAP_IRQn, 0);
  NVIC_ClearPendingIRQ(TMR_CAP_IRQn);
  NVIC_EnableIRQ(TMR_CAP_IRQn);
  
  /* Теперь инициализируются каналы
  таймера для захвата частот */
  if (ch_3_is_use)
  {
    tmr_cap_ch3_init();
    cap_data_rpms[0].cnt = -1;
    cap_data_rpms[0].calls_cnt = 0;
    for (i = 0; i < TMR_CAP_BUFF_SIZE; i++)
    {
      cap_data_rpms[0].cap_data[i] = 0;
    }
    cap_data_rpms[0].flag_over = false;
  }
  if (ch_4_is_use)
  {
    tmr_cap_ch4_init();
    cap_data_rpms[1].cnt = -1;
    cap_data_rpms[1].calls_cnt = 0;
    for (i = 0; i < TMR_CAP_BUFF_SIZE; i++)
    {
      cap_data_rpms[1].cap_data[i] = 0;
    }
    cap_data_rpms[1].flag_over = false;
  }
  restart_caption();
}

/*!
*@fn void tmr_cap_post_irq_handle(void)
*@param нет
*@return нет
*/
void tmr_cap_post_irq_handler(void)
{
  /* Событие захвата в 3-м канале */
  if (TIMER_GetFlagStatus(TMR_CAP, TIMER_STATUS_CCR_CAP_CH3))
  {
    if (ch_3_is_use == 1)
    {
      cap_data_rpms[0].cnt++;
      if (cap_data_rpms[0].cnt >= TMR_CAP_BUFF_SIZE)
      {
        cap_data_rpms[0].cnt = 0;
        cap_data_rpms[0].flag_over = true;
      }
      else
        cap_data_rpms[0].cap_data[cap_data_rpms[0].cnt] = TIMER_GetChnCapture(TMR_CAP, TIMER_CHANNEL3);
    }
    TIMER_ClearITPendingBit(TMR_CAP, TIMER_STATUS_CCR_CAP_CH3);
  }
  /* Событие захвата в 4-м канале */
  if (TIMER_GetFlagStatus(TMR_CAP, TIMER_STATUS_CCR_CAP_CH4))
  {
    if (ch_4_is_use == 1)
    {
      cap_data_rpms[1].cnt++;
      if (cap_data_rpms[1].cnt >= TMR_CAP_BUFF_SIZE)
      {
        cap_data_rpms[1].cnt = 0;
        cap_data_rpms[1].flag_over = true;
      }
      else
        cap_data_rpms[1].cap_data[cap_data_rpms[1].cnt] = TIMER_GetChnCapture(TMR_CAP, TIMER_CHANNEL4);
    }
    TIMER_ClearITPendingBit(TMR_CAP, TIMER_STATUS_CCR_CAP_CH4);
  }
}

/*!
*@fn void stop_caption(void)
*@param нет
*@return нет
*/
void stop_caption(void)
{
  TIMER_Cmd(TMR_CAP, DISABLE);
  TIMER_ITConfig(TMR_CAP, (TIMER_STATUS_CCR_CAP_CH3 | TIMER_STATUS_CCR_CAP_CH4), DISABLE);
}

/*!
*@fn void restart_caption(void)
*@param нет
*@return нет
*/
void restart_caption(void)
{
  /* Локальные переменные */
  uint16_t i;
  
  /* Сброс основного счетчика таймера
  Предотвращает переполнение при
  захвате частот */
  TMR_CAP->CNT = 0x0;
  /* Производится сброс приемных буферов и установка
  позиции в приемных буферах на начало */
  for (i = 0; i < TMR_CAP_BUFF_SIZE; i++)
  {
    cap_data_rpms[0].cap_data[i] = 0;
    cap_data_rpms[1].cap_data[i] = 0;
  }
  cap_data_rpms[0].cnt = -1;
  cap_data_rpms[1].cnt = -1;
  cap_data_rpms[0].flag_over = false;
  cap_data_rpms[1].flag_over = false;
  TIMER_ITConfig(TMR_CAP, (TIMER_STATUS_CCR_CAP_CH3 | TIMER_STATUS_CCR_CAP_CH4), ENABLE);
  TIMER_Cmd(TMR_CAP, ENABLE);
}

/*!
*@fn uint8_t calc_freq(uint8_t ch_num, float *rpms, float *Lkr)
*Производит расчет периода частоты вращения для последующего расчета оборотов \n
*Число зубьев индуктора и флаг запуска расчета угла скручивания задаются через СНП \n
*Результат расчета угла скручивания возвращается через @a float *Lkr \n \n
*
*
*@param uint8_t ch_num - номер канала для расчета периода частоты вращения
*@param float *Lkr - указатель на возвращаемое расчитанное значение угла скручивания
*@return 0 - расчет невозможен, 1 - расчет произведег успешно
*/
uint8_t calc_freq(uint8_t ch_num, float *rpms, float *Lkr)
{
  /* Локальные переменные */
  float period;
  uint16_t i;
  uint16_t k;
  float tmp_rpms;
  
  /* Переменные для расчета угла скручивания */
  uint8_t l;
  uint32_t summ, summ2, tmp2;  
  uint32_t sort_arr_period[/* 32 */TMR_CAP_BUFF_SIZE];
  uint32_t buff;  
  float skvaj, L_nv;
  uint16_t ANGLE_Mkr;
  bool swapped;
  
  if (cap_data_rpms[ch_num - 3].flag_over)
  {
    *Lkr = 0.0;
    *rpms = 0.0;
    return 0;
  }
  
  /* Число событий захвата больше числа зубьев индуктора */
  if (cap_data_rpms[ch_num - 3].cnt > cap_data_rpms[ch_num - 3].z)
  {
    /* Расчет числа полных оборотов вала. Кратно числу зубьев
    индуктора. Результат д.б. целым числом  */
    i = cap_data_rpms[ch_num - 3].cnt / cap_data_rpms[ch_num - 3].z;
    /* Расчет кол-ва используемых накопленых отсчетов */
    k = i * cap_data_rpms[ch_num - 3].z;
    /* Расчет периода*/
    period = ((float)(cap_data_rpms[ch_num - 3].cap_data[k] - cap_data_rpms[ch_num - 3].cap_data[0])) / k;
    /* Расчет оборотов (с защитой от деления на 0) */
    if (period != 0)
    {
      /* Расчет частоты */
      tmp_rpms = (FREQ_SAMPLE / period);
      /* Расчет оборотов в процентах */
      cap_data_rpms[ch_num - 3].rpms = (((float)tmp_rpms * 100.0f) / cap_data_rpms[ch_num - 3].freq_100);
    }
    
    /* Расчет угла скручивания (при необходимости) */
    if (cap_data_rpms[ch_num - 3].flag_Lkr == 1)
    {
      /* Считаем градусы между зубами */
      ANGLE_Mkr = 360 / cap_data_rpms[ch_num - 3].z;
    
      /* Расчет периодов для сортировки */
      for (l = 0; l < cap_data_rpms[ch_num - 3].z; l++)
      {
        /* sort_arr_period[l] = arr_period[l]; */
        sort_arr_period[l] = (cap_data_rpms[ch_num - 3].cap_data[l + 1] - cap_data_rpms[ch_num - 3].cap_data[l]);
      }
      
      l = cap_data_rpms[ch_num - 3].z;
      /* Сортировка */
      while (l--)
      {
        swapped = false;
        for (i = 0; i < l; i++)
        {
          if (sort_arr_period[i] > sort_arr_period[i + 1])
          {
            tmp2 = sort_arr_period[i + 1];
            sort_arr_period[i + 1] = sort_arr_period[i];
            sort_arr_period[i] = tmp2;
            swapped = true;
          }
        }
        if (swapped == false)
        {
          break;
        }
      }
      
      summ = 0;
      summ2 = 0;
      /* Считаем сумму меньших периодов */
      for (l = 0; l < cap_data_rpms[ch_num - 3].z / 2; l++)
      {
        summ += sort_arr_period[l];
      }
    
      /* Считаем сумму всех периодов */
      for (l = 0; l < cap_data_rpms[ch_num - 3].z; l++)
      {
        summ2 += sort_arr_period[l];
      }
    
      /* Считаем соотношение меньших периодов ко всем периодам */
      /* Проверка на 0 для исключения деления на 0 */
      if (summ2 != 0)
      {
        skvaj = (float)summ / (float)summ2;
      }
      else
      {
        skvaj = (float)summ;
      }
      
      /* Пересчет в градусы */
      L_nv = ANGLE_Mkr / 2 - ANGLE_Mkr * skvaj;
    }
    /* Угол скручивания не расчитывается */
    else
    {
      L_nv = 0.0;
    }
  }
  /* На входе частота достаточно низкая или входной сигнал отсутствует */
  else if (cap_data_rpms[ch_num - 3].cnt <= cap_data_rpms[ch_num - 3].z)
  {
    /* Расчет возможен */
    if (cap_data_rpms[ch_num - 3].cnt >= 1)
    {
      /* Расчет периода*/
      period = ((float)(cap_data_rpms[ch_num - 3].cap_data[1] - cap_data_rpms[ch_num - 3].cap_data[0]));
      /* Расчет оборотов */
      if (period != 0)
      {
        /* Расчет частоты */
        tmp_rpms = (FREQ_SAMPLE / period);
        /* Расчет оборотов в процентах */
        cap_data_rpms[ch_num - 3].rpms = (((float)tmp_rpms * 100.0f) / cap_data_rpms[ch_num - 3].freq_100);
      }
    }
    else
    {
      if (cap_data_rpms[ch_num - 3].calls_cnt > CALLS_CALC_FREQ_MAX_VAL)
      {
        cap_data_rpms[ch_num - 3].rpms = 0.0;
      }
      else
      {
        cap_data_rpms[ch_num - 3].calls_cnt++;
      }
    }
    L_nv = 0.0;
  }
  
  *Lkr = L_nv;
  *rpms = cap_data_rpms[ch_num - 3].rpms;
  
  return 1; //cap_data_rpms[ch_num - 3].rpms;
}
