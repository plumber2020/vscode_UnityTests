/*!
*@file filters.c
*@brief Файл реализации функции фильтра скользящего среднего
*/

/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "filters.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/
#define	FLT_BANK_SIZE			91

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
*@var static float x[4]
*@brief Таблица предыдущих отсчетов входного сигнала
*/
static float x[3] = {0.0, 0.0, 0.0};
/*!
*@var static float y[4]
*@brief Таблица предыдущих отсчетов результата фильтрации
*/
static float y[2] = {0.0, 0.0};

/*!
*@var static iir_coefs coefs[96]
*@brief Массив коэффициентов фильтров
*/
static iir_coefs coefs[96];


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
*@fn uint16_t move_aver(move_aver_type *desc, uint16_t in)
*@param move_aver_type *desc - указатель на структуру параметров фильтра
*@param uint16_t in  - очередной отсчет параметра
*@return Результат фильтрации
*/
uint16_t move_aver(move_aver_type *desc, uint16_t in)
{
	/* Локальные переменные */
	uint16_t *arr = (uint16_t *)(desc + 1);
	
	desc->y = desc->y + (in - arr[desc->n]);
	arr[desc->n] = in;
	desc->n = (desc->n + 1) % desc->size;
	return desc->y / desc->size;
}

/*!
*@fn void move_aver_reset(move_aver_type *desc)
*@param move_aver_type *desc - указатель на структуру параметров фильтра
*@return нет
*/
void move_aver_reset(move_aver_type *desc)
{
	uint16_t *data = (uint16_t *)(desc + 1);
	desc->y = desc->n = 0;
	*data = 0;
}

/*!
*@fn uint16_t move_aver(f_move_aver_type *desc, float in)
*@param f_move_aver_type *desc - указатель на структуру параметров фильтра
*@param float in  - очередной отсчет параметра
*@return Результат фильтрации
*/
float f_move_aver(f_move_aver_type *desc, float in)
{
	/* Локальные переменные */
	float *arr = (float *)(desc + 1);
	
	desc->y = desc->y + (in - arr[desc->n]);
	arr[desc->n] = in;
	desc->n = (desc->n + 1) % desc->size;
	return desc->y / desc->size;
}

/*!
*@fn void f_move_aver_reset(f_move_aver_type *desc)
*@param f_move_aver_type *desc - указатель на структуру параметров фильтра
*@return нет
*/
void f_move_aver_reset(f_move_aver_type *desc)
{
	float *data = (float *)(desc + 1);
	desc->y = desc->n = 0;
	*data = 0;
}

/*!
*@fn uint16_t exp_move_aver(exp_move_aver_type *desc, uint16_t in)
*@param exp_move_aver_type *desc - указатель на структуру параметров фильтра
*@param uint16_t in  - очередной отсчет параметра
*@return Результат фильтрации
*/
uint16_t exp_move_aver(exp_move_aver_type *desc, uint16_t in)
{
	/* Локальные переменные */
	uint16_t *arr = (uint16_t *)(desc + 1);
	
	desc->y = (desc->y + (in - arr[desc->n])) * desc->k;
//	arr[desc->n] = in;
//	desc->n = (desc->n + 1) % desc->size;
	return desc->y;// / desc->size;
}

/*!
*@fn void exp_move_aver_reset(exp_move_aver_type *desc)
*@param exp_move_aver_type *desc - указатель на структуру параметров фильтра
*@return нет
*/
void exp_move_aver_reset(exp_move_aver_type *desc)
{
	uint16_t *data = (uint16_t *)(desc + 1);
	desc->y = desc->n = 0;
	*data = 0;
}

/*!
*@fn uint16_t exp_move_aver(move_aver_type *desc, float in)
*@param f_exp_move_aver_type *desc - указатель на структуру параметров фильтра
*@param float in  - очередной отсчет параметра
*@return Результат фильтрации
*/
float f_exp_move_aver(f_exp_move_aver_type *desc, float in)
{
	/* Локальные переменные */
	uint16_t *arr = (uint16_t *)(desc + 1);
	
	desc->y = (desc->y + (in - arr[desc->n])) * desc->k;
//	arr[desc->n] = in;
//	desc->n = (desc->n + 1) % desc->size;
	return desc->y;// / desc->size;
}

/*!
*@fn void f_exp_move_aver_reset(f_move_aver_type *desc)
*@param f_exp_move_aver_type *desc - указатель на структуру параметров фильтра
*@return нет
*/
void f_exp_move_aver_reset(f_exp_move_aver_type *desc)
{
	float *data = (float *)(desc + 1);
	desc->y = desc->n = 0;
	*data = 0;
}

/*!
*@fn float iir_filter_proc(float sample, uint8_t flt_num)
*Фильтрация при помощи разностного уравнения
*
*@param float sample - очередной отсчет входного сигнала
*@param uint8_t flt_num - номер фильтра
*@return результат фильтрации
*/
float iir_filter_proc(float sample, uint8_t flt_num)
{
	/*Локальные переменные*/
	float res;

	/* Фильтр 2-го порядка */
	res = coefs[flt_num].b[0] * sample + coefs[flt_num].b[1] * x[0] + coefs[flt_num].b[2] * x[1] - coefs[flt_num].a[0] * y[0] - coefs[flt_num].a[1] * y[1];
	x[1] = x[0];
	x[0] = sample;
	y[1] = y[0];
	y[0] = res;
	
//	/* Фильтр 4-го порядка */
//	/* Фильтрация при помощи разностного уравнения */
//	res = coefs[flt_num].b[0] * sample + coefs[flt_num].b[1] * x[0] + coefs[flt_num].b[2] * x[1] + coefs[flt_num].b[3] * x[2] + coefs[flt_num].b[4] * x[3] 
//			- coefs[flt_num].a[0] * y[0] - coefs[flt_num].a[1] * y[1] - coefs[flt_num].a[2] * y[2] - coefs[flt_num].a[3] * y[3];
//	x[3] = x[2];
//	x[2] = x[1];
//	x[1] = x[0];
//	x[0] = sample;
//	y[3] = y[2];
//	y[2] = y[1];
//	y[1] = y[0];
//	y[0] = res;

	return res;
}

/*!
*@fn uint8_t filter_selector(int16_t freq)
*@param int16_t freq - частота для выбора фильтра
*@return номер фильтра
*/
uint8_t filter_selector(int16_t freq)
{
	/*Локальные переменные*/
	uint16_t i;
	uint8_t flt_num;
	
	for (i = 0; i < FLT_BANK_SIZE; i++)
	{
		if ((freq >= coefs[i].frq - 4) && (freq <= coefs[i].frq + 4))
		{
			flt_num = i;
			break;
		}
	}
	return flt_num;
}


/*!
*@fn void iir_init(void)
*@param нет
*@return нет
*/
void iir_init(void)
{
	/* По результатам исследований берем
	фильтр Чебышева 1-го рода 2-го порядка
	При расчетах использована частота
	дискретизации 12128кГц */
	coefs[0].frq = 300;
	coefs[0].a[0] = -1.9476;
	coefs[0].a[1] = 0.9714;
	coefs[0].b[0] = 0.0143;
	coefs[0].b[1] = 0.0;
	coefs[0].b[2] = -0.0143;

	coefs[1].frq = 308;
	coefs[1].a[0] = -1.9464;
	coefs[1].a[1] = 0.9714;
	coefs[1].b[0] = 0.0143;
	coefs[1].b[1] = 0.0;
	coefs[1].b[2] = -0.0143;
	
	coefs[2].frq = 316;
	coefs[2].a[0] = -1.9450;
	coefs[2].a[1] = 0.9714;
	coefs[2].b[0] = 0.0143;
	coefs[2].b[1] = 0.0;
	coefs[2].b[2] = -0.0143;
	
	coefs[3].frq = 324;
	coefs[3].a[0] = -1.9437;
	coefs[3].a[1] = 0.9714;
	coefs[3].b[0] = 0.0143;
	coefs[3].b[1] = 0.0;
	coefs[3].b[2] = -0.0143;
	
	coefs[4].frq = 332;
	coefs[4].a[0] = -1.9423;
	coefs[4].a[1] = 0.9714;
	coefs[4].b[0] = 0.0143;
	coefs[4].b[1] = 0.0;
	coefs[4].b[2] = -0.0143;
		
	coefs[5].frq = 340;
	coefs[5].a[0] = -1.9409;
	coefs[5].a[1] = 0.9714;
	coefs[5].b[0] = 0.0143;
	coefs[5].b[1] = 0.0;
	coefs[5].b[2] = -0.0143;
	
	coefs[6].frq = 348;
	coefs[6].a[0] = -1.9394;
	coefs[6].a[1] = 0.9714;
	coefs[6].b[0] = 0.0143;
	coefs[6].b[1] = 0.0;
	coefs[6].b[2] = -0.0143;
	
	coefs[7].frq = 356;
	coefs[7].a[0] = -1.9379;
	coefs[7].a[1] = 0.9714;
	coefs[7].b[0] = 0.0143;
	coefs[7].b[1] = 0.0;
	coefs[7].b[2] = -0.0143;
	
	coefs[8].frq = 364;
	coefs[8].a[0] = -1.9364;
	coefs[8].a[1] = 0.9714;
	coefs[8].b[0] = 0.0143;
	coefs[8].b[1] = 0.0;
	coefs[8].b[2] = -0.0143;
	
	coefs[9].frq = 372;
	coefs[9].a[0] = -1.9349;
	coefs[9].a[1] = 0.9714;
	coefs[9].b[0] = 0.0143;
	coefs[9].b[1] = 0.0;
	coefs[9].b[2] = -0.0143;
	
	coefs[10].frq = 380;
	coefs[10].a[0] = -1.9333;
	coefs[10].a[1] = 0.9714;
	coefs[10].b[0] = 0.0143;
	coefs[10].b[1] = 0.0;
	coefs[10].b[2] = -0.0143;
	
	coefs[11].frq = 388;
	coefs[11].a[0] = -1.9317;
	coefs[11].a[1] = 0.9714;
	coefs[11].b[0] = 0.0143;
	coefs[11].b[1] = 0.0;
	coefs[11].b[2] = -0.0143;
	
	coefs[12].frq = 396;
	coefs[12].a[0] = -1.9301;
	coefs[12].a[1] = 0.9714;
	coefs[12].b[0] = 0.0143;
	coefs[12].b[1] = 0.0;
	coefs[12].b[2] = -0.0143;
	
	coefs[13].frq = 404;
	coefs[13].a[0] = -1.9284;
	coefs[13].a[1] = 0.9714;
	coefs[13].b[0] = 0.0143;
	coefs[13].b[1] = 0.0;
	coefs[13].b[2] = -0.0143;
	
	coefs[14].frq = 412;
	coefs[14].a[0] = -1.9267;
	coefs[14].a[1] = 0.9714;
	coefs[14].b[0] = 0.0143;
	coefs[14].b[1] = 0.0;
	coefs[14].b[2] = -0.0143;
	
	coefs[15].frq = 420;
	coefs[15].a[0] = -1.9249;
	coefs[15].a[1] = 0.9714;
	coefs[15].b[0] = 0.0143;
	coefs[15].b[1] = 0.0;
	coefs[15].b[2] = -0.0143;
	
	coefs[16].frq = 428;
	coefs[16].a[0] = -1.9231;
	coefs[16].a[1] = 0.9714;
	coefs[16].b[0] = 0.0143;
	coefs[16].b[1] = 0.0;
	coefs[16].b[2] = -0.0143;
	
	coefs[17].frq = 436;
	coefs[17].a[0] = -1.9213;
	coefs[17].a[1] = 0.9714;
	coefs[17].b[0] = 0.0143;
	coefs[17].b[1] = 0.0;
	coefs[17].b[2] = -0.0143;
	
	coefs[18].frq = 444;
	coefs[18].a[0] = -1.9195;
	coefs[18].a[1] = 0.9714;
	coefs[18].b[0] = 0.0143;
	coefs[18].b[1] = 0.0;
	coefs[18].b[2] = -0.0143;
	
	coefs[19].frq = 452;
	coefs[19].a[0] = -1.9176;
	coefs[19].a[1] = 0.9714;
	coefs[19].b[0] = 0.0143;
	coefs[19].b[1] = 0.0;
	coefs[19].b[2] = -0.0143;
	
	coefs[20].frq = 460;
	coefs[20].a[0] = -1.9157;
	coefs[20].a[1] = 0.9714;
	coefs[20].b[0] = 0.0143;
	coefs[20].b[1] = 0.0;
	coefs[20].b[2] = -0.0143;
	
	coefs[21].frq = 468;
	coefs[21].a[0] = -1.9137;
	coefs[21].a[1] = 0.9714;
	coefs[21].b[0] = 0.0143;
	coefs[21].b[1] = 0.0;
	coefs[21].b[2] = -0.0143;
	
	coefs[22].frq = 476;
	coefs[22].a[0] = -1.9118;
	coefs[22].a[1] = 0.9714;
	coefs[22].b[0] = 0.0143;
	coefs[22].b[1] = 0.0;
	coefs[22].b[2] = -0.0143;
	
	coefs[23].frq = 484;
	coefs[23].a[0] = -1.9097;
	coefs[23].a[1] = 0.9714;
	coefs[23].b[0] = 0.0143;
	coefs[23].b[1] = 0.0;
	coefs[23].b[2] = -0.0143;
	
	coefs[24].frq = 492;
	coefs[24].a[0] = -1.9077;
	coefs[24].a[1] = 0.9714;
	coefs[24].b[0] = 0.0143;
	coefs[24].b[1] = 0.0;
	coefs[24].b[2] = -0.0143;
	
	coefs[25].frq = 500;
	coefs[25].a[0] = -1.9056;
	coefs[25].a[1] = 0.9714;
	coefs[25].b[0] = 0.0143;
	coefs[25].b[1] = 0.0;
	coefs[25].b[2] = -0.0143;
	
	coefs[26].frq = 508;
	coefs[26].a[0] = -1.9035;
	coefs[26].a[1] = 0.9714;
	coefs[26].b[0] = 0.0143;
	coefs[26].b[1] = 0.0;
	coefs[26].b[2] = -0.0143;
	
	coefs[27].frq = 516;
	coefs[27].a[0] = -1.9014;
	coefs[27].a[1] = 0.9714;
	coefs[27].b[0] = 0.0143;
	coefs[27].b[1] = 0.0;
	coefs[27].b[2] = -0.0143;
	
	coefs[28].frq = 524;
	coefs[28].a[0] = -1.8992;
	coefs[28].a[1] = 0.9714;
	coefs[28].b[0] = 0.0143;
	coefs[28].b[1] = 0.0;
	coefs[28].b[2] = -0.0143;
	
	coefs[29].frq = 532;
	coefs[29].a[0] = -1.8970;
	coefs[29].a[1] = 0.9714;
	coefs[29].b[0] = 0.0143;
	coefs[29].b[1] = 0.0;
	coefs[29].b[2] = -0.0143;
	
	coefs[30].frq = 540;
	coefs[30].a[0] = -1.8945;
	coefs[30].a[1] = 0.9714;
	coefs[30].b[0] = 0.0143;
	coefs[30].b[1] = 0.0;
	coefs[30].b[2] = -0.0143;
	
	coefs[31].frq = 548;
	coefs[31].a[0] = -1.8925;
	coefs[31].a[1] = 0.9714;
	coefs[31].b[0] = 0.0143;
	coefs[31].b[1] = 0.0;
	coefs[31].b[2] = -0.0143;

	coefs[32].frq = 556;
	coefs[32].a[0] = -1.8902;
	coefs[32].a[1] = 0.9714;
	coefs[32].b[0] = 0.0143;
	coefs[32].b[1] = 0.0;
	coefs[32].b[2] = -0.0143;
	
	coefs[33].frq = 564;
	coefs[33].a[0] = -1.8878;
	coefs[33].a[1] = 0.9714;
	coefs[33].b[0] = 0.0143;
	coefs[33].b[1] = 0.0;
	coefs[33].b[2] = -0.0143;
	
	coefs[34].frq = 572;
	coefs[34].a[0] = -1.8855;
	coefs[34].a[1] = 0.9714;
	coefs[34].b[0] = 0.0143;
	coefs[34].b[1] = 0.0;
	coefs[34].b[2] = -0.0143;
	
	coefs[35].frq = 580;
	coefs[35].a[0] = -1.8831;
	coefs[35].a[1] = 0.9714;
	coefs[35].b[0] = 0.0143;
	coefs[35].b[1] = 0.0;
	coefs[35].b[2] = -0.0143;
	
	coefs[36].frq = 588;
	coefs[36].a[0] = -1.8806;
	coefs[36].a[1] = 0.9714;
	coefs[36].b[0] = 0.0143;
	coefs[36].b[1] = 0.0;
	coefs[36].b[2] = -0.0143;
	
	coefs[37].frq = 596;
	coefs[37].a[0] = -1.9213;
	coefs[37].a[1] = 0.9714;
	coefs[37].b[0] = 0.0143;
	coefs[37].b[1] = 0.0;
	coefs[37].b[2] = -0.0143;
	
	coefs[38].frq = 604;
	coefs[38].a[0] = -1.8757;
	coefs[38].a[1] = 0.9714;
	coefs[38].b[0] = 0.0143;
	coefs[38].b[1] = 0.0;
	coefs[38].b[2] = -0.0143;
		
	coefs[39].frq = 612;
	coefs[39].a[0] = -1.8731;
	coefs[39].a[1] = 0.9714;
	coefs[39].b[0] = 0.0143;
	coefs[39].b[1] = 0.0;
	coefs[39].b[2] = -0.0143;
		
	coefs[40].frq = 620;
	coefs[40].a[0] = -1.8706;
	coefs[40].a[1] = 0.9714;
	coefs[40].b[0] = 0.0143;
	coefs[40].b[1] = 0.0;
	coefs[40].b[2] = -0.0143;
		
	coefs[41].frq = 628;
	coefs[41].a[0] = -1.8680;
	coefs[41].a[1] = 0.9714;
	coefs[41].b[0] = 0.0143;
	coefs[41].b[1] = 0.0;
	coefs[41].b[2] = -0.0143;
		
	coefs[42].frq = 636;
	coefs[42].a[0] = -1.8653;
	coefs[42].a[1] = 0.9714;
	coefs[42].b[0] = 0.0143;
	coefs[42].b[1] = 0.0;
	coefs[42].b[2] = -0.0143;
		
	coefs[43].frq = 644;
	coefs[43].a[0] = -1.8627;
	coefs[43].a[1] = 0.9714;
	coefs[43].b[0] = 0.0143;
	coefs[43].b[1] = 0.0;
	coefs[43].b[2] = -0.0143;
		
	coefs[44].frq = 652;
	coefs[44].a[0] = -1.8600;
	coefs[44].a[1] = 0.9714;
	coefs[44].b[0] = 0.0143;
	coefs[44].b[1] = 0.0;
	coefs[44].b[2] = -0.0143;
	
	coefs[45].frq = 660;
	coefs[45].a[0] = -1.8573;
	coefs[45].a[1] = 0.9714;
	coefs[45].b[0] = 0.0143;
	coefs[45].b[1] = 0.0;
	coefs[45].b[2] = -0.0143;
	
	coefs[46].frq = 668;
	coefs[46].a[0] = -1.8545;
	coefs[46].a[1] = 0.9714;
	coefs[46].b[0] = 0.0143;
	coefs[46].b[1] = 0.0;
	coefs[46].b[2] = -0.0143;
	
	coefs[47].frq = 676;
	coefs[47].a[0] = -1.8517;
	coefs[47].a[1] = 0.9714;
	coefs[47].b[0] = 0.0143;
	coefs[47].b[1] = 0.0;
	coefs[47].b[2] = -0.0143;
	
	coefs[48].frq = 684;
	coefs[48].a[0] = -1.8489;
	coefs[48].a[1] = 0.9714;
	coefs[48].b[0] = 0.0143;
	coefs[48].b[1] = 0.0;
	coefs[48].b[2] = -0.0143;
	
	coefs[49].frq = 692;
	coefs[49].a[0] = -1.8461;
	coefs[49].a[1] = 0.9714;
	coefs[49].b[0] = 0.0143;
	coefs[49].b[1] = 0.0;
	coefs[49].b[2] = -0.0143;
	
	coefs[50].frq = 700;
	coefs[50].a[0] = -1.8432;
	coefs[50].a[1] = 0.9714;
	coefs[50].b[0] = 0.0143;
	coefs[50].b[1] = 0.0;
	coefs[50].b[2] = -0.0143;
	
	coefs[51].frq = 708;
	coefs[51].a[0] = -1.8403;
	coefs[51].a[1] = 0.9714;
	coefs[51].b[0] = 0.0143;
	coefs[51].b[1] = 0.0;
	coefs[51].b[2] = -0.0143;
	
	coefs[52].frq = 716;
	coefs[52].a[0] = -1.8373;
	coefs[52].a[1] = 0.9714;
	coefs[52].b[0] = 0.0143;
	coefs[52].b[1] = 0.0;
	coefs[52].b[2] = -0.0143;
	
	coefs[53].frq = 724;
	coefs[53].a[0] = -1.8343;
	coefs[53].a[1] = 0.9714;
	coefs[53].b[0] = 0.0143;
	coefs[53].b[1] = 0.0;
	coefs[53].b[2] = -0.0143;
	
	coefs[54].frq = 732;
	coefs[54].a[0] = -1.8313;
	coefs[54].a[1] = 0.9714;
	coefs[54].b[0] = 0.0143;
	coefs[54].b[1] = 0.0;
	coefs[54].b[2] = -0.0143;
	
	coefs[55].frq = 740;
	coefs[55].a[0] = -1.8283;
	coefs[55].a[1] = 0.9714;
	coefs[55].b[0] = 0.0143;
	coefs[55].b[1] = 0.0;
	coefs[55].b[2] = -0.0143;
	
	coefs[56].frq = 748;
	coefs[56].a[0] = -1.8252;
	coefs[56].a[1] = 0.9714;
	coefs[56].b[0] = 0.0143;
	coefs[56].b[1] = 0.0;
	coefs[56].b[2] = -0.0143;
	
	coefs[57].frq = 756;
	coefs[57].a[0] = -1.8221;
	coefs[57].a[1] = 0.9714;
	coefs[57].b[0] = 0.0143;
	coefs[57].b[1] = 0.0;
	coefs[57].b[2] = -0.0143;
	
	coefs[58].frq = 764;
	coefs[58].a[0] = -1.8190;
	coefs[58].a[1] = 0.9714;
	coefs[58].b[0] = 0.0143;
	coefs[58].b[1] = 0.0;
	coefs[58].b[2] = -0.0143;
	
	coefs[59].frq = 772;
	coefs[59].a[0] = -1.8158;
	coefs[59].a[1] = 0.9714;
	coefs[59].b[0] = 0.0143;
	coefs[59].b[1] = 0.0;
	coefs[59].b[2] = -0.0143;
	
	coefs[60].frq = 780;
	coefs[60].a[0] = -1.8126;
	coefs[60].a[1] = 0.9714;
	coefs[60].b[0] = 0.0143;
	coefs[60].b[1] = 0.0;
	coefs[60].b[2] = -0.0143;
	
	coefs[61].frq = 788;
	coefs[61].a[0] = -1.8094;
	coefs[61].a[1] = 0.9714;
	coefs[61].b[0] = 0.0143;
	coefs[61].b[1] = 0.0;
	coefs[61].b[2] = -0.0143;
	
	coefs[62].frq = 796;
	coefs[62].a[0] = -1.8061;
	coefs[62].a[1] = 0.9714;
	coefs[62].b[0] = 0.0143;
	coefs[62].b[1] = 0.0;
	coefs[62].b[2] = -0.0143;
	
	coefs[63].frq = 804;
	coefs[63].a[0] = -1.8023;
	coefs[63].a[1] = 0.9714;
	coefs[63].b[0] = 0.0143;
	coefs[63].b[1] = 0.0;
	coefs[63].b[2] = -0.0143;
	
	coefs[64].frq = 812;
	coefs[64].a[0] = -1.7995;
	coefs[64].a[1] = 0.9714;
	coefs[64].b[0] = 0.0143;
	coefs[64].b[1] = 0.0;
	coefs[64].b[2] = -0.0143;
	
	coefs[65].frq = 820;
	coefs[65].a[0] = -1.7962;
	coefs[65].a[1] = 0.9714;
	coefs[65].b[0] = 0.0143;
	coefs[65].b[1] = 0.0;
	coefs[65].b[2] = -0.0143;
	
	coefs[66].frq = 828;
	coefs[66].a[0] = -1.7928;
	coefs[66].a[1] = 0.9714;
	coefs[66].b[0] = 0.0143;
	coefs[66].b[1] = 0.0;
	coefs[66].b[2] = -0.0143;
	
	coefs[67].frq = 836;
	coefs[67].a[0] = -1.7894;
	coefs[67].a[1] = 0.9714;
	coefs[67].b[0] = 0.0143;
	coefs[67].b[1] = 0.0;
	coefs[67].b[2] = -0.0143;
	
	coefs[68].frq = 844;
	coefs[68].a[0] = -1.7859;
	coefs[68].a[1] = 0.9714;
	coefs[68].b[0] = 0.0143;
	coefs[68].b[1] = 0.0;
	coefs[68].b[2] = -0.0143;
	
	coefs[69].frq = 852;
	coefs[69].a[0] = -1.7824;
	coefs[69].a[1] = 0.9714;
	coefs[69].b[0] = 0.0143;
	coefs[69].b[1] = 0.0;
	coefs[69].b[2] = -0.0143;
	
	coefs[70].frq = 860;
	coefs[70].a[0] = -1.7789;
	coefs[70].a[1] = 0.9714;
	coefs[70].b[0] = 0.0143;
	coefs[70].b[1] = 0.0;
	coefs[70].b[2] = -0.0143;
	
	coefs[71].frq = 868;
	coefs[71].a[0] = -1.7754;
	coefs[71].a[1] = 0.9714;
	coefs[71].b[0] = 0.0143;
	coefs[71].b[1] = 0.0;
	coefs[71].b[2] = -0.0143;
	
	coefs[72].frq = 876;
	coefs[72].a[0] = -1.7718;
	coefs[72].a[1] = 0.9714;
	coefs[72].b[0] = 0.0143;
	coefs[72].b[1] = 0.0;
	coefs[72].b[2] = -0.0143;
	
	coefs[73].frq = 884;
	coefs[73].a[0] = -1.7682;
	coefs[73].a[1] = 0.9714;
	coefs[73].b[0] = 0.0143;
	coefs[73].b[1] = 0.0;
	coefs[73].b[2] = -0.0143;
	
	coefs[74].frq = 892;
	coefs[74].a[0] = -1.7646;
	coefs[74].a[1] = 0.9714;
	coefs[74].b[0] = 0.0143;
	coefs[74].b[1] = 0.0;
	coefs[74].b[2] = -0.0143;
	
	coefs[75].frq = 900;
	coefs[75].a[0] = -1.7610;
	coefs[75].a[1] = 0.9714;
	coefs[75].b[0] = 0.0143;
	coefs[75].b[1] = 0.0;
	coefs[75].b[2] = -0.0143;
	
	coefs[76].frq = 908;
	coefs[76].a[0] = -1.7573;
	coefs[76].a[1] = 0.9714;
	coefs[76].b[0] = 0.0143;
	coefs[76].b[1] = 0.0;
	coefs[76].b[2] = -0.0143;
	
	coefs[77].frq = 916;
	coefs[77].a[0] = -1.7535;
	coefs[77].a[1] = 0.9714;
	coefs[77].b[0] = 0.0143;
	coefs[77].b[1] = 0.0;
	coefs[77].b[2] = -0.0143;
	
	coefs[78].frq = 924;
	coefs[78].a[0] = -1.7498;
	coefs[78].a[1] = 0.9714;
	coefs[78].b[0] = 0.0143;
	coefs[78].b[1] = 0.0;
	coefs[78].b[2] = -0.0143;
	
	coefs[79].frq = 932;
	coefs[79].a[0] = -1.7460;
	coefs[79].a[1] = 0.9714;
	coefs[79].b[0] = 0.0143;
	coefs[79].b[1] = 0.0;
	coefs[79].b[2] = -0.0143;
	
	coefs[80].frq = 940;
	coefs[80].a[0] = -1.7422;
	coefs[80].a[1] = 0.9714;
	coefs[80].b[0] = 0.0143;
	coefs[80].b[1] = 0.0;
	coefs[80].b[2] = -0.0143;
	
	coefs[81].frq = 948;
	coefs[81].a[0] = -1.7384;
	coefs[81].a[1] = 0.9714;
	coefs[81].b[0] = 0.0143;
	coefs[81].b[1] = 0.0;
	coefs[81].b[2] = -0.0143;
	
	coefs[82].frq = 956;
	coefs[82].a[0] = -1.7345;
	coefs[82].a[1] = 0.9714;
	coefs[82].b[0] = 0.0143;
	coefs[82].b[1] = 0.0;
	coefs[82].b[2] = -0.0143;
	
	coefs[83].frq = 964;
	coefs[83].a[0] = -1.7306;
	coefs[83].a[1] = 0.9714;
	coefs[83].b[0] = 0.0143;
	coefs[83].b[1] = 0.0;
	coefs[83].b[2] = -0.0143;
	
	coefs[84].frq = 972;
	coefs[84].a[0] = -1.7267;
	coefs[84].a[1] = 0.9714;
	coefs[84].b[0] = 0.0143;
	coefs[84].b[1] = 0.0;
	coefs[84].b[2] = -0.0143;
	
	coefs[85].frq = 980;
	coefs[85].a[0] = -1.7227;
	coefs[85].a[1] = 0.9714;
	coefs[85].b[0] = 0.0143;
	coefs[85].b[1] = 0.0;
	coefs[85].b[2] = -0.0143;
	
	coefs[86].frq = 988;
	coefs[86].a[0] = -1.7187;
	coefs[86].a[1] = 0.9714;
	coefs[86].b[0] = 0.0143;
	coefs[86].b[1] = 0.0;
	coefs[86].b[2] = -0.0143;
	
	coefs[87].frq = 996;
	coefs[87].a[0] = -1.7147;
	coefs[87].a[1] = 0.9714;
	coefs[87].b[0] = 0.0143;
	coefs[87].b[1] = 0.0;
	coefs[87].b[2] = -0.0143;
	
	coefs[88].frq = 1004;
	coefs[88].a[0] = -1.7107;
	coefs[88].a[1] = 0.9714;
	coefs[88].b[0] = 0.0143;
	coefs[88].b[1] = 0.0;
	coefs[88].b[2] = -0.0143;
	
	coefs[89].frq = 1012;
	coefs[89].a[0] = -1.7066;
	coefs[89].a[1] = 0.9714;
	coefs[89].b[0] = 0.0143;
	coefs[89].b[1] = 0.0;
	coefs[89].b[2] = -0.0143;
	
	coefs[90].frq = 1020;
	coefs[90].a[0] = -1.7025;
	coefs[90].a[1] = 0.9714;
	coefs[90].b[0] = 0.0143;
	coefs[90].b[1] = 0.0;
	coefs[90].b[2] = -0.0143;
}
