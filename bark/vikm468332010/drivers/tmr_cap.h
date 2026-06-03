/*!
*@file tmr_cap.h
*@brief Файл объявлений функций драйвера таймера захвата частот
*/

#ifndef _TMR_CAP_H_
#define  _TMR_CAP_H_

/*-----------------------------------------------------------------------------
            Заголовки
-----------------------------------------------------------------------------*/
#include "../board.h"

/*-----------------------------------------------------------------------------
            Определения
-----------------------------------------------------------------------------*/
/*----- Номера каналов таймера -----*/
#define  TIMER_CHANNEL1                     ((uint32_t)0x0)
// #define  TIMER_CHANNEL2                  ((uint32_t)0x1)
#define  TIMER_CHANNEL3                     ((uint32_t)0x2)
#define  TIMER_CHANNEL4                     ((uint32_t)0x3)

/*----- Делитель для настройки тактирования таймера -----*/
#define  TIMER_HCLKdiv1                     ((uint32_t)0x0)
#define  TIMER_HCLKdiv2                     ((uint32_t)0x1)
#define  TIMER_HCLKdiv4                     ((uint32_t)0x2)
#define  TIMER_HCLKdiv8                     ((uint32_t)0x3)
#define  TIMER_HCLKdiv16                    ((uint32_t)0x4)
#define  TIMER_HCLKdiv32                    ((uint32_t)0x5)
#define  TIMER_HCLKdiv64                    ((uint32_t)0x6)
#define  TIMER_HCLKdiv128                   ((uint32_t)0x7)

/*----- Режим работы таймера -----*/
#define  TIMER_CH_MODE_PWM                  (((uint32_t)0x0) << TIMER_CH_CNTRL_CAP_NPWM_Pos)
#define  TIMER_CH_MODE_CAPTURE              (((uint32_t)0x1) << TIMER_CH_CNTRL_CAP_NPWM_Pos)

/*----- Режимы захвата частоты таймером -----*/
#define  TIMER_CH_EvSrc_PE                  (((uint32_t)0x0) << TIMER_CH_CNTRL_CHSEL_Pos)
#define  TIMER_CH_EvSrc_NE                  (((uint32_t)0x1) << TIMER_CH_CNTRL_CHSEL_Pos)
/* #define  TIMER_CH_EvSrc_PE_OC1           (((uint32_t)0x2) << TIMER_CH_CNTRL_CHSEL_Pos)
#define  TIMER_CH_EvSrc_PE_OC2              (((uint32_t)0x3) << TIMER_CH_CNTRL_CHSEL_Pos) */

/*----- Режим выхода таймера -----*/
#define  TIMER_CHOPolarity_NonInverted      ((uint32_t)0x0)
// #define  TIMER_CHOPolarity_Inverted      ((uint32_t)0x1)
#define  TIMER_CH_OutSrc_Only_0             ((uint32_t)0x0)
/* #define  TIMER_CH_OutSrc_Only_1          ((uint32_t)0x1)
#define  TIMER_CH_OutSrc_REF                ((uint32_t)0x2)
#define  TIMER_CH_OutSrc_DTG                ((uint32_t)0x3) */
#define  TIMER_CH_OutMode_Input             ((uint32_t)0x0)
/* #define  TIMER_CH_OutMode_Output         ((uint32_t)0x1)
#define  TIMER_CH_OutMode_REF_as_OE         ((uint32_t)0x2)
#define  TIMER_CH_OutMode_DTG_as_OE         ((uint32_t)0x3) */
#define  TIMER_CH_ETR_RESET_Disable         (((uint32_t)0x0) << TIMER_CH_CNTRL_ETREN_Pos)
//#define  TIMER_CH_ETR_RESET_Enable        (((uint32_t)0x1) << TIMER_CH_CNTRL_ETREN_Pos)
#define  TIMER_CH_BRK_RESET_Disable         (((uint32_t)0x0) << TIMER_CH_CNTRL_BRKEN_Pos)
//#define  TIMER_CH_BRK_RESET_Enable        (((uint32_t)0x1) << TIMER_CH_CNTRL_BRKEN_Pos)

/*----- Формат -----*/
#define  TIMER_CH_REF_Format0               (((uint32_t)0x0) << TIMER_CH_CNTRL_OCCM_Pos)
/* #define  TIMER_CH_REF_Format1            (((uint32_t)0x1) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format2               (((uint32_t)0x2) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format3               (((uint32_t)0x3) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format4               (((uint32_t)0x4) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format5               (((uint32_t)0x5) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format6               (((uint32_t)0x6) << TIMER_CH_CNTRL_OCCM_Pos)
#define  TIMER_CH_REF_Format7               (((uint32_t)0x7) << TIMER_CH_CNTRL_OCCM_Pos) */

/*----- Предделитель таймера -----*/
#define  TIMER_CH_Prescaler_None            ((uint32_t)0x0)
/* #define  TIMER_CH_Prescaler_div_2        ((uint32_t)0x1)
#define  TIMER_CH_Prescaler_div_4           ((uint32_t)0x2)
#define  TIMER_CH_Prescaler_div_8           ((uint32_t)0x3) */

/*----- Режим фильтрации -----*/
#define  TIMER_Filter_1FF_at_TIMER_CLK      ((uint32_t)0x0)
/* #define  TIMER_Filter_2FF_at_TIMER_CLK   ((uint32_t)0x1)
#define  TIMER_Filter_4FF_at_TIMER_CLK      ((uint32_t)0x2)
#define  TIMER_Filter_8FF_at_TIMER_CLK      ((uint32_t)0x3)
#define  TIMER_Filter_6FF_at_FTDS_div_2     ((uint32_t)0x4)
#define  TIMER_Filter_8FF_at_FTDS_div_2     ((uint32_t)0x5)
#define  TIMER_Filter_6FF_at_FTDS_div_4     ((uint32_t)0x6)
#define  TIMER_Filter_8FF_at_FTDS_div_4     ((uint32_t)0x7)
#define  TIMER_Filter_6FF_at_FTDS_div_8     ((uint32_t)0x8)
#define  TIMER_Filter_8FF_at_FTDS_div_8     ((uint32_t)0x9)
#define  TIMER_Filter_5FF_at_FTDS_div_16    ((uint32_t)0xA)
#define  TIMER_Filter_6FF_at_FTDS_div_16    ((uint32_t)0xB)
#define  TIMER_Filter_8FF_at_FTDS_div_16    ((uint32_t)0xC)
#define  TIMER_Filter_5FF_at_FTDS_div_32    ((uint32_t)0xD)
#define  TIMER_Filter_6FF_at_FTDS_div_32    ((uint32_t)0xE)
#define  TIMER_Filter_8FF_at_FTDS_div_32    ((uint32_t)0xF) */
#define  TIMER_ETR_Prescaler_None       (((uint32_t)0x0) << TIMER_BRKETR_CNTRL_ETR_PSC_Pos)
/* #define  TIMER_ETR_Prescaler_div_2   (((uint32_t)0x1) << TIMER_BRKETR_CNTRL_ETR_PSC_Pos)
#define  TIMER_ETR_Prescaler_div_4      (((uint32_t)0x2) << TIMER_BRKETR_CNTRL_ETR_PSC_Pos)
#define  TIMER_ETR_Prescaler_div_8      (((uint32_t)0x3) << TIMER_BRKETR_CNTRL_ETR_PSC_Pos) */
#define  TIMER_ETRPolarity_NonInverted  (((uint32_t)0x0) << TIMER_BRKETR_CNTRL_ETR_INV_Pos)
// #define  TIMER_ETRPolarity_Inverted  (((uint32_t)0x1) << TIMER_BRKETR_CNTRL_ETR_INV_Pos)
#define TIMER_BRKPolarity_NonInverted   (((uint32_t)0x0) << TIMER_BRKETR_CNTRL_BRK_INV_Pos)
// #define TIMER_BRKPolarity_Inverted   (((uint32_t)0x1) << TIMER_BRKETR_CNTRL_BRK_INV_Pos)


/*----- Режим обновления значений в регистрах таймера -----*/
#define  TIMER_CH_CCR_Update_Immediately  (((uint32_t)0x0) << TIMER_CH_CNTRL2_CCRRLD_Pos)
//#define  TIMER_CH_CCR_Update_On_CNT_eq_0    (((uint32_t)0x1) << TIMER_CH_CNTRL2_CCRRLD_Pos)

/*----- Выбор фронтов для текущего канала таймера -----*/
#define  TIMER_CH_CCR1EvSrc_PE          (((uint32_t)0x0) << TIMER_CH_CNTRL2_CHSEL1_Pos)
/* #define  TIMER_CH_CCR1EvSrc_NE       (((uint32_t)0x1) << TIMER_CH_CNTRL2_CHSEL1_Pos)
#define  TIMER_CH_CCR1EvSrc_NE_OC1      (((uint32_t)0x2) << TIMER_CH_CNTRL2_CHSEL1_Pos)
#define  TIMER_CH_CCR1EvSrc_NE_OC2      (((uint32_t)0x3) << TIMER_CH_CNTRL2_CHSEL1_Pos) */
#define  TIMER_CH_DTG_ClkSrc_TIMER_CLK  (((uint32_t)0x0) << TIMER_CH_DTG_EDTS_Pos)
//#define  TIMER_CH_DTG_ClkSrc_FDTS     (((uint32_t)0x1) << TIMER_CH_DTG_EDTS_Pos)

/*----- Режим счета таймера -----*/
#define  TIMER_CntDir_Up                (((uint32_t)0x0) << TIMER_CNTRL_DIR_Pos)
//#define  TIMER_CntDir_Dn              (((uint32_t)0x1) << TIMER_CNTRL_DIR_Pos)

/*----- Режим работы счетчиков таймера -----*/
#define  TIMER_CntMode_ClkFixedDir      (((uint32_t)0x0) << TIMER_CNTRL_CNT_MODE_Pos)
/* #define  TIMER_CntMode_ClkChangeDir  (((uint32_t)0x1) << TIMER_CNTRL_CNT_MODE_Pos)
#define  TIMER_CntMode_EvtFixedDir      (((uint32_t)0x2) << TIMER_CNTRL_CNT_MODE_Pos)
#define  TIMER_CntMode_EvtChangeDir     (((uint32_t)0x3) << TIMER_CNTRL_CNT_MODE_Pos) */

/*----- Источник событий таймера -----*/
#define  TIMER_EvSrc_None               (((uint32_t)0x0) << TIMER_CNTRL_EVENT_SEL_Pos)
/* #define  TIMER_EvSrc_TM1             (((uint32_t)0x1) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_TM2                (((uint32_t)0x2) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_TM3                (((uint32_t)0x3) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_CH1                (((uint32_t)0x4) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_CH2                (((uint32_t)0x5) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_CH3                (((uint32_t)0x6) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_CH4                (((uint32_t)0x7) << TIMER_CNTRL_EVENT_SEL_Pos)
#define  TIMER_EvSrc_ETR                (((uint32_t)0x8) << TIMER_CNTRL_EVENT_SEL_Pos) */

/*----- Сэмплирование -----*/
#define  TIMER_FDTS_TIMER_CLK_div_1     (((uint32_t)0x0) << TIMER_CNTRL_FDTS_Pos)
/* #define  TIMER_FDTS_TIMER_CLK_div_2      (((uint32_t)0x1) << TIMER_CNTRL_FDTS_Pos)
#define  TIMER_FDTS_TIMER_CLK_div_3      (((uint32_t)0x2) << TIMER_CNTRL_FDTS_Pos)
#define  TIMER_FDTS_TIMER_CLK_div_4      (((uint32_t)0x3) << TIMER_CNTRL_FDTS_Pos) */

/*----- Режим обновления счетчиков таймера -----*/
#define  TIMER_ARR_Update_Immediately   (((uint32_t)0x0) << TIMER_CNTRL_ARRB_EN_Pos)
//#define  TIMER_ARR_Update_On_CNT_Overflow  (((uint32_t)0x1) << TIMER_CNTRL_ARRB_EN_Pos)

/*----- Флаги состояния таймера -----*/
#define  TIMER_STATUS_CNT_ZERO          (((uint32_t)0x1) << 0)
#define  TIMER_STATUS_CNT_ARR           (((uint32_t)0x1) << 1)
#define  TIMER_STATUS_ETR_RISING_EDGE   (((uint32_t)0x1) << 2)
#define  TIMER_STATUS_ETR_FALLING_EDGE  (((uint32_t)0x1) << 3)
#define  TIMER_STATUS_BRK               (((uint32_t)0x1) << 4)
#define  TIMER_STATUS_CCR_CAP_CH1       (((uint32_t)0x1) << 5)
#define  TIMER_STATUS_CCR_CAP_CH2       (((uint32_t)0x1) << 6)
#define  TIMER_STATUS_CCR_CAP_CH3       (((uint32_t)0x1) << 7)
#define  TIMER_STATUS_CCR_CAP_CH4       (((uint32_t)0x1) << 8)
#define  TIMER_STATUS_CCR_REF_CH1       (((uint32_t)0x1) << 9)
#define  TIMER_STATUS_CCR_REF_CH2       (((uint32_t)0x1) << 10)
#define  TIMER_STATUS_CCR_REF_CH3       (((uint32_t)0x1) << 11)
#define  TIMER_STATUS_CCR_REF_CH4       (((uint32_t)0x1) << 12)
#define  TIMER_STATUS_CCR_CAP1_CH1      (((uint32_t)0x1) << 13)
#define  TIMER_STATUS_CCR_CAP1_CH2      (((uint32_t)0x1) << 14)
#define  TIMER_STATUS_CCR_CAP1_CH3      (((uint32_t)0x1) << 15)
#define  TIMER_STATUS_CCR_CAP1_CH4      (((uint32_t)0x1) << 16)

/*!
*@def TMR_CAP_BUFF_SIZE
*@brief Размер буфера накопления данных в каналах захвата частот
*/
#define TMR_CAP_BUFF_SIZE           576 // 256

/*-----Определения для настройки порта захвата частот-----*/
/*!
*@def TMR_CAP_IN_3
*@brief 3-й вход для захвата частоты таймером микроконтроллера
*/
#define TMR_CAP_IN_3                PORT_Pin_4
/*!
*@def TMR_CAP_IN_4
*@brief 4-й вход для захвата частоты таймером микроконтроллера
*/
#define TMR_CAP_IN_4                PORT_Pin_6
/*!
*@def TMR_CAP_PORT_FUNC
*@brief Функция порта захвата частоты таймером микроконтроллера
*/
#define TMR_CAP_PORT_FUNC           PORT_FUNC_OVERRID
/*!
*@def TMR_CAP_PORT
*@brief Порт ввода/вывода для захвата частот таймером микроконтроллера
*/
#define TMR_CAP_PORT                MDR_PORTB
/*!
*@def TMR_CAP_PORT_ENABLE
*@brief Разрешение тактирования порта ввода/вывода таймера
*/
#define TMR_CAP_PORT_ENABLE         RST_CLK_PCLK_PORTB
/*!
*@def TMR_CAP_BUFF_MAX_ZISE
*@brief Максимальный размер буфера с результатами измерения частот
*/
#define TMR_CAP_BUFF_MAX_ZISE       16

/*-----Определения для настройки захвата частот-----*/
/*!
*@def TMR_CAP
*@brief Таймер, используемый для захвата частот
*/
#define TMR_CAP                     MDR_TIMER3
/*!
*@def TMR_CAP_ENABLE
*@brief Разрешение тактирования таймера, используемого для захвата частот
*/
#define TMR_CAP_ENABLE              (1UL << 16)
/*!
*@def TMR_SYS_TICKS_IRQn
*@brief Номер прерывания таймера захвата частот
*/
#define TMR_CAP_IRQn                TIMER3_IRQn

/*-----------------------------------------------------------------------------
            Типы
-----------------------------------------------------------------------------*/
/*!
*@struct TIMER_ChnInitTypeDef
*@brief Структура настроек для инициализации канала таймера
*/
typedef struct
{
  uint16_t TIMER_CH_Number;
  uint16_t TIMER_CH_Mode;
  uint16_t TIMER_CH_ETR_Ena;
  uint16_t TIMER_CH_ETR_Reset;
  uint16_t TIMER_CH_BRK_Reset;
  uint16_t TIMER_CH_REF_Format;
  uint16_t TIMER_CH_Prescaler;
  uint16_t TIMER_CH_EventSource;
  uint16_t TIMER_CH_FilterConf;
  uint16_t TIMER_CH_CCR_UpdateMode;
  uint16_t TIMER_CH_CCR1_Ena;
  uint16_t TIMER_CH_CCR1_EventSource;
} TIMER_ChnInitTypeDef;

/*!
*@struct
*@brief Структура инициализации выхода канала таймера
*/
typedef struct
{
  uint16_t TIMER_CH_Number;
  uint16_t TIMER_CH_DirOut_Polarity;
  uint16_t TIMER_CH_DirOut_Source;
  uint16_t TIMER_CH_DirOut_Mode;
  uint16_t TIMER_CH_NegOut_Polarity;
  uint16_t TIMER_CH_NegOut_Source;
  uint16_t TIMER_CH_NegOut_Mode;
  uint16_t TIMER_CH_DTG_MainPrescaler;
  uint16_t TIMER_CH_DTG_AuxPrescaler;
  uint16_t TIMER_CH_DTG_ClockSource;
} TIMER_ChnOutInitTypeDef;

/*!
*@struct tmr_cap_data
*@brief Структура для хранения результатов захвата частот в каналах таймера
*/
typedef struct _tmr_cap_data
{
  uint32_t cap_data[TMR_CAP_BUFF_SIZE];      /* Буфер для хранения результатов захвата */
  int16_t cnt;              /* Счетчик событий захвата */
  float freq_100;           /* Частота, соответствующая 100% оборотов */
  int8_t flag_Lkr;          /* Флаг запуска расчета угла скручивания (-1 -  выключает расчет, 1 - включает расчет) */
  uint8_t z;                /* Число зубьев индуктора */
  uint16_t calls_cnt;       /* Счетчик вызовов функции расчета при низких частотах */
  float rpms;               /* Расчитанное значение оборотов в процентах */
  bool flag_over;           /* Флаг переполнения буфера результатов захвата */
} tmr_cap_data;

/*-----------------------------------------------------------------------------
            Внешние переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Глобальные функции
-----------------------------------------------------------------------------*/
/*!
*@fn void settings_freq_channel(uint8_t ch_num, int8_t is_use, uint8_t z, int8_t flag_Lkr, float freq_100)
*@brief Функция настройки использования каналов определения оборотов
*/
void settings_freq_channel(uint8_t ch_num, int8_t is_use, uint8_t z, int8_t flag_Lkr, float freq_100);
/*!
*@\fn void tmr_cap_init(void)
*@brief Функция инициализации таймера/счетчика микроконтроллера для захвата частот
*/
void tmr_cap_init(void);
/*!
*@fn void tmr_cap_post_irq_handler(void)
*@brief Функция обработки прерывания таймера захвата частот микроконтроллера
*/
void tmr_cap_post_irq_handler(void);
/*!
*@fn void stop_caption(void)
*@brief Функция остановки захвата
*/
void stop_caption(void);
/*!
*@fn void restart_caption(void)
*@brief Функция перезапуска захвата
*/
void restart_caption(void);

/*!
*@fn uint8_t calc_freq(uint8_t ch_num, float *rpms, float *Lkr)
*@brief Функция расчета оборотов по результатам захвата
*/
uint8_t calc_freq(uint8_t ch_num, float *rpms, float *Lkr);


#endif    /* End of _TMR_CAP_H_ */
