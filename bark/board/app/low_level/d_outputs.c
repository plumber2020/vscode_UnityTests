/*!
*@file d_outputs.c
*@brief Файл реализации функций выдачи дискретных сигналов и команд
*/

#include "msg_defs.h"
#include "d_outputs.h"

volatile tpOUT OUT;
volatile tpOUT OUT_can;
volatile tpOUT OUT_get_can;

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/
/*!
*@def DS_Tx
*@brief Заддержки для мигания (контроль обрывов)
*/
#define DS_T1  100
#define DS_T2  200
#define DS_T3  300
#define DS_T4  400

/*!
*@type Comand_ctrl_ptr_t
*@brief Указатель на функцию управления дискретом
*/
typedef void (*Comand_ctrl_ptr_t)(bool fstate);

/*!
*@type Comand_ctrl_ptr_t
*@brief Указатель на функцию машины состояний
*/
typedef void (*DS_state_ptr_t)(uint16_t fcomandNum);

/*!
*@struct DS_obj_type
*@brief Структура дискретного канала (верхний уровень)
*/
typedef struct DS_obj_tag
{
  DSnum_type num;
  uint16_t pwr_mask;        // Маска pwr_statuses и одновременнно Маска для блокирования канала
  Comand_ctrl_ptr_t pfun;   // Функция для включение (если есть)

  volatile tpOUT_CHANNEL *const pCTRL;  // Целевое значение своего канала
  volatile tpOUT_CHANNEL *const pOUT;   // Фактическое начение своего канала
  volatile tpOUT_CHANNEL *const pCTRL1; // Целевое значение соседнего канала
  volatile tpOUT_CHANNEL *const pOUT1;  // фактическое значение соседнего канала
  volatile tpOUT_CHANNEL *const pCTRL_CAN; // Целевое значение от соседа

  uint16_t idkNum1, idkNum2;    // Номер для провеки по И1
  enBitMess MSG_ID1;
  enBitMess MSG_ID2;
  uint16_t cntMax;              // Задержка контроля
  bool Ctrl;                    // Разрешение моргание для контроля обрыва 
  uint16_t cnt;
}
DS_obj_type;


/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/
// extern volatile tpOUT OUT_can;
extern bool RightOut;

/*!
*@var extern volatile TableOfDataAndStates data_main_table
*@brief Главная таблица переменных
*/
// extern volatile TableOfDataAndStates data_states_table;
/*!
*@var volatile TableOfLogicalSignals6thBlock Reserve1stBlock
*@brief резерв 1-й блок
*/
// extern volatile TableOfReserve2ndBlock reserve_table_2;


/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/

static uint8_t pwr_rapriz_from_IDK_P_in = false;
/*!
*@var tpOUT_CHANNEL alwaysOff 
*@brief Заглушка
*/
static tpOUT_CHANNEL alwaysOff = { 0, _OK_ };

/*!
*@var bool SauStateArr 
*@brief Массив управляющих сигналов от САУ
*/
bool SauStateArr[_DS_MAX_];

/*!
*@var bool SauStateArr 
*@brief Массив таймеров для мигания
*/
uint32_t TimeArr[_DS_MAX_];

void dummy_fun(bool fstate) { return;} // заглушка

/*!
*@def _x_CHANEL
*@brief Макросы для удобства заполнения массива  CommandArray \n
*       Больше нигде не используются
*/
#define  _2_CHANEL(DS)  &OUT_can.DS, &OUT.DS, &OUT_can.DS##1, &OUT.DS##1, &OUT_get_can.DS##1
#define  _1_CHANEL(DS)  &OUT_can.DS, &OUT.DS, &alwaysOff,     &alwaysOff, &alwaysOff
#define  _C_CHANEL(DS)  dummy_fun,      _1_CHANEL(DS)
#define  _2C_CHANEL(DS) dummy_fun,      _2_CHANEL(DS)

// Два особенных канала
#define _IGN_CHANEL      &OUT_can.IGN,  &OUT.IGN, &OUT_can.IGN1, &OUT.IGN1, &alwaysOff      
#define _IGN_R_CHANEL    &alwaysOff,    &OUT.IGN, &alwaysOff,    &OUT.IGN1, &OUT_get_can.IGN1

/*!
*@var static const DS_obj_type CommandArray[] 
*@brief Табляца для управления дискретами 
*/
static DS_obj_type CommandArray[] =  
{
  #if(1)
// Код команды    PWR_MASK  Функция для управления  Указатели        I1  I2    MSG_ID1  MSG_ID2    cntMax  Ctrl
//МУ
  {_IGN_,         0x0001,    dummy_fun,   _IGN_CHANEL,               12,  15,   I_251,  I_252,     3},
  {_IM_OSGt_,     0x0004,    dummy_fun,   _2_CHANEL(IM_OSGt),        17,  10,   I_211,  I_212,     7,      1},
  {_IM_OSGt_IND,  0x0020,    dummy_fun,   _1_CHANEL(OSGT_On),        24, -1,    I_441,  NULL_MSG,  3}, // OSTG_IND
  {_STG_ON_,      0x0008,    dummy_fun,   _2_CHANEL(STG_ON),         16, 16,    I_261,  NULL_MSG,  7}, // Косяк И1
  {_2KF_Off_,     0x0010,    dummy_fun,   _2_CHANEL(SecondKF_Off),   20, 21,    I_241,  I_242,     3},
  {_ROTATES_,     0x0200,    dummy_fun,   _2_CHANEL(ROTATES),        44, 26,    I_431,  I_432,     0},  
  {_IGN_R,        0x0002,    dummy_fun,   _IGN_R_CHANEL,             99, -1,    I_251,  I_252,     3},
//МК
  {_ENG_FAIL_,    0x0100,                 _C_CHANEL(ENG_FAIL),       22, -1,    I_461,  NULL_MSG},
  {_OND25_,       0x0400,                 _C_CHANEL(OEI),            25, -1,    I_451,  NULL_MSG},
  {_OGr_On_,      0x0800,                 _C_CHANEL(OGr_On),         23, -1,    I_421,  NULL_MSG},
  {_BARK_,        0x1000,                 _C_CHANEL(BARK),           46, -1,    I_501,  NULL_MSG},
  {_NEISP_,       0x2000,                 _C_CHANEL(NEISP),          28, -1,    I_471,  NULL_MSG},                                        
  {_DR_,          0x4000,                 _C_CHANEL(DvigRab),        29, -1,    I_411,  NULL_MSG},
  {_Trenirovka_,  0x8000,                 _C_CHANEL(Trenirovka),     30, -1,    I_491,  NULL_MSG},    
  {_RCC_power_,   0x0000,                 _C_CHANEL(RCC_Pwr),        -1, -1,    I_341,  NULL_MSG}, //Сломано
  {_BARK_UP_KEY_, 0x0000,                 _C_CHANEL(BARK_UP_KEY),    31, -1,    I_481,  NULL_MSG}, //БАРК работа  
//МЗ
  {_ESK_,         0x0000,                 _2C_CHANEL(ESK),           5,  11,    I_231,  I_232}, // "ЭCK" (управляется в модулях защиты)
  #endif
};

/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/

/*!
*@fn void DSout_Set(int16_t DS, uint8_t Val)
*@param int16_t DS - номер сигнала
*@param uint8_t Val - 1 - включить сигнал, 0 - выключить сигнал
*@return нет
*/
void DSout_Set(DSnum_type DS, bool Val)
{
  uint8_t i;
  if (DS == _IM_OSGt_) SauStateArr[_IM_OSGt_IND] = Val;
  SauStateArr[DS] = Val;
}

bool DSout_Get(DSnum_type DS)
{
  return SauStateArr[DS];
  // uint8_t i;
  // for(i = 0; i < sizeof(CommandArray)/sizeof(DS_obj_type); i++) // Проверить sizeof
  // {
  //   if ( DS == CommandArray[i].num)
  //     return CommandArray[i].pOUT->value || CommandArray[i].pOUT1->value;
  // }
  // return false;
}
