/*!
*@file f_inputs.c
*@brief Файл реализации функций чтения частотных входов
*/
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "drivers.h"
#include "../ctrl_engine/VK650_control/local_funcs.h"
#include "f_inputs.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/

#ifdef TESTING_UNITY
#define calc_freq TESTING_calc_freq
extern uint8_t TESTING_calc_freq(uint8_t ch_num, float *rpms, float *Lkr);
#endif

/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/
/*!
*@var extern volatile TableOfDataAndStates data_main_table
*@brief Главная таблица переменных
*/
extern volatile TableOfDataAndStates data_states_table;

/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/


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
*@fn void calc_Ntk(void)
*@param нет
*@return нет
*/
void calc_Ntk(void)
{
	/* Локальные переменные */
	float rpms;
	float Fikm;

	/* Канал используется */
	if (m2PSS.ValParams.Ntk_ch.is_use == 1)
	{
		if (calc_freq(m2PSS.ValParams.Ntk_ch.channel, &rpms, &Fikm))
		{
			if (rpms > 163.83)
			{
//				rpms = 163.83;
				rpms = 0.0;
			}
			data_states_table.raw_Ntk_1 = rpms;

			/* ГДК реализован в модели */
//			data_states_table.err_Ntk_1 = data_states_table.sensor_rpms_1_state;
			data_states_table.Ntk_1 = data_states_table.raw_Ntk_1;
		}
		else
			data_states_table.Ntk_1 = 163.83;
	}
}

#if(0)


/*!
*@fn void calc_Nvv_Ftm(void)
*@param нет
*@return нет
*/
void calc_Nvv_Ftm(void)
{
	/* Локальные переменные */
	float rpms;
	float Fikm;

	if (m2PSS.ValParams.Nft_Ftm_ch.is_use == 1)
	{
		if (calc_freq(m2PSS.ValParams.Nft_Ftm_ch.channel, &rpms, &Fikm))
		{
			if (rpms > 163.83)
			{
//				rpms = 163.83;
				rpms = 0.0;
			}
			data_states_table.Ftm_in_1 = rpms;
			data_states_table.Ftm_1 = Fikm;
//			data_states_table.err_Ftm_in_1 = FREQ_CH_ERR_OK;
		}
		else
			data_states_table.Ftm_in_1 = 163.83;
	}
}
#endif

