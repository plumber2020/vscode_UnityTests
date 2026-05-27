/*!
*@file d_outputs.h
*@brief Файл объявлений функций выдачи дискретных сигналов и команд
*/

#ifndef _D_OUTPUTS_H_
#define	_D_OUTPUTS_H_

/*-----------------------------------------------------------------------------
            Заголовки
-----------------------------------------------------------------------------*/
#include "../../board.h"
#include "d_outs_defs.h"

/*-----------------------------------------------------------------------------
            Типы
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Определения
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Внешние переменные
-----------------------------------------------------------------------------*/
/*!
*@var extern volatile tpOUT OUT
*@brief Выходные дискретные сигналы и команды БАРК-5В
*/
extern volatile tpOUT OUT;

/*-----------------------------------------------------------------------------
            Глобальные функции
-----------------------------------------------------------------------------*/
/*!
*@fn void pwr_rapriz_on(void)
*@brief Функция включения и проверки питания РАПРИЗа
*/
void pwr_rapriz_on(void);
/*!
*@fn void set_command_ingnition_1(bool on_off)
*@brief Функция выдачи команды на включение/выключение ЗАЖ1
*/
void set_command_ingnition_1(bool on_off);
/*!
*@fn void set_command_ingnition_2(bool on_off)
*@brief Функция выдачи команды на включение/выключение ЗАЖ2
*/
void set_command_ingnition_2(bool on_off);
/*!
*@fn void set_command_stg(bool on_off)
*@brief Функция выдачи команды на включение/выключение СТГ
*/
void set_command_stg(bool on_off);
/*!
*@fn void set_command_main_system(bool on_off)
*@brief Функция выдачи команды на включение/выключение ОС Дв
*/
void set_command_main_system(bool on_off);
/*!
*@fn void set_command_2f_off(bool on_off)
*@brief Функция выдачи команды 2Ф откл
*/
void set_command_2f_off(bool on_off);
/*!
*@fn void set_command_ind_main_system(bool on_off)
*@brief Функция выдачи команды на включение/выключение табло "ОС"
*/
void set_command_ind_main_system(bool on_off);
/*!
*@fn void set_command_ind_rotates(bool on_off)
*@brief Функция выдачи команды на включение/выключение табло "Обороты"
*/
void set_command_ind_rotates(bool on_off);

/*!
*@fn void DSout_Set(int16_t DS, uint8_t Val)
*@brief Функция выдачи выходных дискретных сигналов и команд (из верхнего уровня)
*/
void DSout_Set(DSnum_type DS, bool Val);

bool DSout_Get(DSnum_type DS);

//void DSout_Set_Defval(void);

//#warning "НЕ ЗАБУДЬ УДАЛИТЬ ПОСЛЕ ОТЛАДКИ!!!"
/*!
*@fn void check_d_outputs(void)
*@brief Функция формирования выходных дискретных сигналов и команд
*/
void check_d_outputs(void);

/*!
*@fn void Get_keys_faults(void)
*@brief Функция формирования признаков отказа ключей
*/
void Get_keys_faults(void);

#endif		/* End of _D_OUTPUTS_H_ */
