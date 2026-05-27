/*!
*@file coolspin_msg_defs.c
*@brief Файл реализации функций работы с битовыми сообщениями
*/
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "msg_defs.h"
#include "../ctrl_engine/Control/variables.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/

volatile uint32_t message[_SIZE_MSG_];


/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Глобальные функции
-------------------------------------------------------------------------------*/
/*!
*@fn void store_message_bit(enBitMess bit, uint8_t val)
*@param enBitMess bit - номер бита в массиве битовых сообщений
*@param uint8_t val - значение для записи
*@return нет
*/
void store_message_bit(enBitMess bit, uint8_t val)
{
  uint16_t L = bit >> 5;        // Индекс в массиве
  uint16_t Col = bit & 0x001F;    // Номер бита
  
  if (val != 0) message[L] |= 1 << Col;
  else message[L] &= ~(1 << Col);
}

/*!
*@fn void store_message_bool(enBitMess bit, bool val)
*@param enBitMess bit - номер бита в массиве битовых сообщений
*@param bool val - значение для записи ( true = 1, false = 0 )
*@return нет
*/
void store_message_bool(enBitMess bit, bool val)
{
  uint16_t L = bit >> 5;        // Индекс в массиве
  uint16_t Col = bit & 0x001F;    // Номер бита
  
  if (val) message[L] |= 1 << Col;
  else message[L] &= ~(1 << Col);
}

/*!
*@fn void store_message_boolX1(enBitMess bit, bool val)
*@param enBitMess bit - номер бита в массиве битовых сообщений
*@param bool val - значение для записи ( true = 1, false ничего не делать )
*@return нет
*/
void store_message_boolX1(enBitMess bit, bool val)
{
  uint16_t L = bit >> 5;        // Индекс в массиве
  uint16_t Col = bit & 0x001F;    // Номер бита
  
  if (val) message[L] |= 1 << Col;
}

/*!
*@fn bool load_message_bool( enBitMess bit )
*@param enBitMess bit - номер бита в массиве битовых сообщений
*@return bool - состояние бита, true == 1
*/
bool load_message_bool( enBitMess bit )
{
  uint16_t L = bit >> 5;        // Индекс в массиве
  uint16_t Col = bit & 0x001F;    // Номер бита
  
  return ( ( message[L] & ( 1 << Col ) ) != 0 );
}

/*!
*@fn uint8_t pack_message_4(enBitMess bit3, enBitMess bit2, enBitMess bit1, enBitMess bit0)
*@param enBitMess bit0, bit1, bit2, bit3 - индексы собираемых сообщений
*@return uint8_t - собранные сообщения
*/
uint8_t pack_message_4(enBitMess bit3, enBitMess bit2, enBitMess bit1, enBitMess bit0)
{
  uint8_t ret, i, j[4];
  
  ret = 0;
  j[0] = (uint8_t) bit0;
  j[1] = (uint8_t) bit1;
  j[2] = (uint8_t) bit2;
  j[3] = (uint8_t) bit3;
  for ( i = 0; i < 4; i++ )
  {
    if ( j[i] != enTOTAL_MSG )
    {
      ret |= _GGG_MSG_( j[i], i );
    }
  }
  return ret;
}
/*!
*@fn uint8_t pack_message_8(enBitMess bit7, enBitMess bit6, enBitMess bit5, enBitMess bit4, 
* enBitMess bit3, enBitMess bit2, enBitMess bit1, enBitMess bit0)
*@param enBitMess bit0, bit1, bit2, bit3, bit4, bit5, bit6, bit7  - индексы собираемых сообщений
*@return uint8_t - собранные сообщения
*/
uint8_t pack_message_8(enBitMess bit7, enBitMess bit6, enBitMess bit5, enBitMess bit4, 
            enBitMess bit3, enBitMess bit2, enBitMess bit1, enBitMess bit0)
{
  uint8_t a, b, ret;
  
  a = pack_message_4( bit3, bit2, bit1, bit0 );
  b = pack_message_4( bit7, bit6, bit5, bit4 );
  ret = ( ( b << 4 ) | a );
  return ret;
}
/*!
*@fn uint16_t pack_message_16( enBitMess bit15, enBitMess bit14, enBitMess bit13, enBitMess bit12,
* enBitMess bit11, enBitMess bit10, enBitMess bit9,  enBitMess bit8,  enBitMess bit7,  enBitMess bit6,
* enBitMess bit5,  enBitMess bit4,  enBitMess bit3,  enBitMess bit2,  enBitMess bit1,  enBitMess bit0 )
*@param enBitMess bit0, bit1, bit2, bit3, bit4, bit5, bit6, bit7, bit8, bit9, bit10, bit11, bit12,
* bit13, bit14, bit15  - индексы собираемых сообщений
*@return uint16_t - собранные сообщения
*/
uint16_t pack_message_16( enBitMess bit15, enBitMess bit14, enBitMess bit13, enBitMess bit12,
            enBitMess bit11, enBitMess bit10, enBitMess bit9,  enBitMess bit8,
            enBitMess bit7,  enBitMess bit6,  enBitMess bit5,  enBitMess bit4,
            enBitMess bit3,  enBitMess bit2,  enBitMess bit1,  enBitMess bit0 )
{
  uint8_t a, b;
  uint16_t ret;
  
  a = pack_message_8( bit7,  bit6,  bit5,  bit4,  bit3,  bit2,  bit1, bit0 );
  b = pack_message_8( bit15, bit14, bit13, bit12, bit11, bit10, bit9, bit8 );
  ret = ( ( b << 8 ) | a );
  return ret;
}
/*!
*@fn uint8_t pack_bool_8( bool bit0, bool bit1, bool bit2, bool bit3, bool bit4, bool bit5, bool bit6, bool bit7 )
*@param enBitMess bit0, bit1, bit2, bit3, bit4, bit5, bit6, bit7  - собираемые условия
*@return uint8_t - собранные условия
*/
uint8_t pack_bool_8( bool bit0, bool bit1, bool bit2, bool bit3, bool bit4, bool bit5, bool bit6, bool bit7 )
{
  bool j[8];
  uint8_t ret, i;
  
  ret = 0;
  j[0] = bit0;
  j[1] = bit1;
  j[2] = bit2;
  j[3] = bit3;
  j[4] = bit4;
  j[5] = bit5;
  j[6] = bit6;
  j[7] = bit7;
  for ( i = 0; i < 8; i++ )
  {
    if ( j[i] )
    {
      ret |= 1 << i;
    }
  }
  return ret;
}
/*!
*@fn void store_msg_mdl_bool( enReady cs_mask, enReady es_mask, enBitMess msg_bit, bool cond )
*@param enReady cs_mask - маска для DEFVAL.CoolSpin_Ready
*@param enReady es_mask - маска для DEFVAL.Zapusk_Ready
*@param enBitMess msg_bit - индекс сообщения
*@param bool cond - условие установки (иначе - снятия)
*@return нет
*/
void store_msg_mdl_bool( enReady cs_mask, enReady es_mask, enBitMess msg_bit, bool cond )
{
  extern tpDEFVAL  DEFVAL;
  uint16_t L = msg_bit >> 5;        // Индекс в массиве
  uint16_t Col = msg_bit & 0x001F;    // Номер бита
  
  if ( cond )
  {
    message[L]        |= 1 << Col;
    DEFVAL.CoolSpin_Ready  |= cs_mask;
    DEFVAL.Zapusk_Ready    |= es_mask;
  }
  else
  {
    message[L]        &= ~(1 << Col);
    DEFVAL.CoolSpin_Ready  &= ~cs_mask;
    DEFVAL.Zapusk_Ready    &= ~es_mask;
  }
}

