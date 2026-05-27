/*!
*@file filters.h
*@brief Файл объявления функций фильтров
*/

#ifndef _FILTERS_H_
#define	_FILTERS_H_

/*-----------------------------------------------------------------------------
            Заголовки
-----------------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>

/*-----------------------------------------------------------------------------
            Типы
-----------------------------------------------------------------------------*/
/*!
*@struct move_aver_type
*@brief Структура параметров фильтра скользящего среднего для uint32
*/
typedef struct _move_aver_type
{
	uint8_t size;				/* Размер буфера для фильтра (не более 255) */
	uint8_t n;					/* Позиция очередного элемента в буфере */
	uint16_t y;					/* Результат фильтрации */
}move_aver_type;

/*!
*@struct f_move_aver_type
*@brief Структура параметров фильтра скользящего среднего для float
*/
typedef struct _f_move_aver_type
{
	uint8_t size;				/* Размер буфера для фильтра (не более 255) */
	uint8_t n;					/* Позиция очередного элемента в буфере */
	float y;					/* Результат фильтрации */
}f_move_aver_type;

/*!
*@struct exp_move_aver
*@brief Структура параметров экспоненциального фильтра скользящего среднего для uint32_t
*/
typedef struct _exp_move_aver_type
{
	uint8_t size;				/* Размер буфера для фильтра (не более 255) */
	uint8_t n;					/* Позиция очередного элемента в буфере */
	float k;					/* Коэффициент фильтрации (0.0 - 1.0)*/
	uint16_t y;					/* Результат фильтрации */
}exp_move_aver_type;

/*!
*@struct f_exp_move_aver
*@brief Структура параметров экспоненциального фильтра скользящего среднего для float
*/
typedef struct _f_exp_move_aver_type
{
	uint8_t size;				/* Размер буфера для фильтра (не более 255) */
	uint8_t n;					/* Позиция очередного элемента в буфере */
	float k;					/* Коэффициент фильтрации (0.0 - 1.0)*/
	float y;					/* Результат фильтрации */
}f_exp_move_aver_type;

/*!
*@struct iir_coefs
*@brief Струкутра коэффициентов БИХ-фильтра
*/
typedef struct _iir_coefs
{
	uint16_t frq;				/* Центральная частота фильтра */
	float a[2];
	float b[3];
}iir_coefs;

/*-----------------------------------------------------------------------------
            Определения
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Внешние переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Глобальные функции
-----------------------------------------------------------------------------*/
/*!
*@fn uint16_t move_aver(move_aver_type *desc, uint16_t in)
*@brief Функция фильтра скользящего среднего для uint16
*/
uint16_t move_aver(move_aver_type *desc, uint16_t in);
/*!
*@fn void move_aver_reset(move_aver_type *desc)
*@brief Функция сброса фильтра скользящего среднего для uint16
*/
void move_aver_reset(move_aver_type *desc);
/*!
*@fn float f_move_aver(f_move_aver_type *desc, float in)
*@brief Функция фильтра скользящего среднего для uint16
*/
float f_move_aver(f_move_aver_type *desc, float in);
/*!
*@fn void f_move_aver_reset(move_aver_type *desc)
*@brief Функция сброса фильтра скользящего среднего для uint16
*/
void f_move_aver_reset(f_move_aver_type *desc);

/*!
*@fn uint16_t exp_move_aver(exp_move_aver_type *desc, uint16_t in)
*@brief Функция фильтра экспоненциального скользящего среднего для uint16_t
*/
uint16_t exp_move_aver(exp_move_aver_type *desc, uint16_t in);
/*!
*@fn void exp_move_aver_reset(exp_move_aver_type *desc)
*@brief Функция сброса фильтра экспоненциального скользящего среднего для uint16
*/
void exp_move_aver_reset(exp_move_aver_type *desc);
/*!
*@fn uint16_t f_exp_move_aver(f_exp_move_aver_type *desc, float in)
*@brief Функция фильтра экспоненциального скользящего среднего для float
*/
float f_exp_move_aver(f_exp_move_aver_type *desc, float in);
/*!
*@fn void f_exp_move_aver_reset(f_exp_move_aver_type *desc)
*@brief Функция сброса фильтра экспоненциального скользящего среднего для float
*/
void f_exp_move_aver_reset(f_exp_move_aver_type *desc);

/*!
*@fn float iir_filter_proc(float sample, uint8_t flt_num)
*@brief БИХ-фильтр
*/
float iir_filter_proc(float sample, uint8_t flt_num);
/*!
*@fn uint8_t filter_selector(int16_t freq)
*@brief Функция выбора фильтра из банка фильтров
*/
uint8_t filter_selector(int16_t freq);

/*!
*@fn void iir_init(void)
*@brief Функция инициализации банка фильтров
*/
void iir_init(void);

/*-----------------------------------------------------------------------------
            Определения 2
-----------------------------------------------------------------------------*/
/*!
*@def DECLARE_MOVE_AVER_FILTER
*@brief Объявление фильтра скользящего среднего для uint16
*/
#define	DECLARE_MOVE_AVER_FILTER(name, size)			\
static struct											\
{														\
	move_aver_type desc;								\
	uint16_t arr[size];									\
}name##_struct = {size}
/*!
*@def CALL_MOVE_AVER_FILTER
*@brief Вызов фильтра скользящего среднего для uint16
*/
#define	CALL_MOVE_AVER_FILTER(name, val)				\
move_aver((move_aver_type *)&name##_struct, val)
/*!
*@def RESET_MOVE_AVER_FILTER(name)
*@brief Сброс фильтра скользящего среднего для uint16
*/
#define RESET_MOVE_FILTER(name)           				\
move_aver_reset((move_aver_type *)&name##_struct)

/*!
*@def DECLARE_F_MOVE_AVER_FILTER
*@brief Объявление фильтра скользящего среднего для float
*/
#define	DECLARE_F_MOVE_AVER_FILTER(name, size)			\
static struct											\
{														\
	f_move_aver_type desc;								\
	float arr[size];									\
}name##_struct = {size}
/*!
*@def CALL_F_MOVE_AVER_FILTER
*@brief Вызов фильтра скользящего среднего для float
*/
#define	CALL_F_MOVE_AVER_FILTER(name, val)				\
f_move_aver((f_move_aver_type *)&name##_struct, val)
/*!
*@def RESET_F_MOVE_AVER_FILTER(name)
*@brief Сброс фильтра скользящего среднего для uint16
*/
#define RESET_F_MOVE_FILTER(name)           			\
f_move_aver_reset((f_move_aver_type *)&name##_struct)

/*!
*@def DECLARE_EXP_MOVE_AVER_FILTER
*@brief Объявление фильтра экспоненциального скользящего среднего для uint16
*/
#define	DECLARE_EXP_MOVE_AVER_FILTER(name, size, k)		\
static struct											\
{														\
	exp_move_aver_type desc.k = k;						\
	uint16_t arr[size];									\
}name##_struct = {size}
/*!
*@def CALL_EXP_MOVE_AVER_FILTER
*@brief Вызов фильтра экспоненциального скользящего среднего для uint16
*/
#define	CALL_EXP_MOVE_AVER_FILTER(name, val)			\
exp_move_aver((exp_move_aver_type *)&name##_struct, val)
/*!
*@def RESET_EXP_MOVE_AVER_FILTER(name)
*@brief Сброс фильтра экспоненциального скользящего среднего для uint16
*/
#define RESET_EXP_MOVE_FILTER(name)           			\
exp_move_aver_reset((exp_move_aver_type *)&name##_struct)

/*!
*@def DECLARE_F_EXP_MOVE_AVER_FILTER
*@brief Объявление фильтра экспоненциального скользящего среднего для float
*/
#define	DECLARE_F_EXP_MOVE_AVER_FILTER(name, size, k)	\
static struct											\
{														\
	exp_move_aver_type desc.k = k;						\
	float arr[size];									\
}name##_struct = {size}
/*!
*@def CALL_EXP_MOVE_AVER_FILTER
*@brief Вызов фильтра экспоненциального скользящего среднего для float
*/
#define	CALL_F_EXP_MOVE_AVER_FILTER(name, val)			\
f_exp_move_aver((f_exp_move_aver_type *)&name##_struct, val)
/*!
*@def RESET_EXP_MOVE_AVER_FILTER(name)
*@brief Сброс фильтра экспоненциального скользящего среднего для float
*/
#define RESET_F_EXP_MOVE_FILTER(name)           		\
f_exp_move_aver_reset((f_exp_move_aver_type *)&name##_struct)


#endif		/* End of _FILTERS_H_ */
