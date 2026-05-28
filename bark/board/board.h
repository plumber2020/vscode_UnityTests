
#ifndef	_BOARD_H_
#define _BOARD_H_

/*-----------------------------------------------------------------------------
            Заголовки
-----------------------------------------------------------------------------*/
#include "../common/common.h"									      /* Стандартные библиотеки и общие определения */
#include "../common/mcu/ve1t/core/MDR1986VE1T.h"    /* Keil::1986VE1T */
#include "../common/mcu/ve1t/drivers/port.h"        /* Для определений портов */


#if(0) //*** <<< Use Configuration Wizard in Context Menu >>> ***
#include "param_fix.h"


/*-----------------------------------------------------------------------------
            Типы
-----------------------------------------------------------------------------*/
typedef enum bxd_global_state
{
	BXD_GLOBAL_STATE_PING_ACT = 0,
	BXD_GLOBAL_STATE_SEND_SNP,
	BXD_GLOBAL_STATE_GET_SNP,
	BXD_GLOBAL_STATE_SEND_NRB,
	BXD_GLOBAL_STATE_GET_NRB,
	BXD_GLOBAL_STATE_MAX
}bxd_global_state_type;

typedef enum bxd_local_state
{
	BXD_LOCAL_STATE_NOT,
	BXD_LOCAL_STATE_IN_PROGRESS,
	BXD_LOCAL_STATE_COMPLETE,
	BXD_LOCAL_STATE_ERROR,
	BXD_LOCAL_STATE_MAX
}bxd_local_state_type;

typedef enum bxd_local_error
{
	NO_BHD_ERROR = 0x00,
	TIMOUT_BXD_ERROR,
	ERROR_MESSEGE,
	DATA_ERROR
}bxd_local_error_type;

typedef enum resetID_tag
{
	NORMAL_RESET = 0,
	WDT_RESET,
	HARD_FAULT_RESET,
	LOW_VOLT_RESET,
}resetID_type;

typedef enum bxd_match_status
{
	MATCH = 0x00,
	NO_MATCH = 0x01,
	IN_PROGRESS = 0x02
}bxd_match_status_type;
//typedef enum bxd_local_error
//{
//	NO_BHD_ERROR = 0,
////	RES,
//	BHD_ERROR = 1,
//}bxd_local_error_type;
//typedef enum bxd_transfer_state
//{
//	DONT_START,
//	STARTED,
//	ALL_COMPLITE,
//}

#pragma push
#pragma pack(1)
/*!
*@struct TableOfDataAndStates
*@brief Внутренняя таблица данных и состояний
*Номера модулей - условные и никак не связаны с
*идентификаторами модулей
*/
typedef struct _TableOfDataAndStates
{
	/*----- Данные от модулей защиты -----*/
	uint8_t err_Nft_1;						/* Ошибки измерения оборотов свободной турбины в 1-м канале */
	uint8_t err_Nft_1_can;
	uint8_t cycleRow_Nft_1;
	float raw_Nft_1;						/* "Сырые" обороты свободной турбины 1-го канала (до ГДК) */
	float Nft_1;							/* Обороты свободной турбины 1-го канала (после ГДК) */
	uint8_t err_Nft_2;						/* Ошибки измерения оборотов свободной турбины во 2-м канале */
	uint8_t err_Nft_2_can;
	uint8_t cycleRow_Nft_2;
	float raw_Nft_2;						/* "Сырые" обороты свободной турбины 2-го канала (до ГДК) */
	float Nft_2;							/* Обороты свободной турбины 2-го канала (после ГДК) */
	float wrk_Nft;							/* Обороты свободной турбины, используемые в работе */
	uint8_t wrk_err_Nft;					/* Ошибки измерения оборотов свободной турбины, используемые в работе */
	
	uint8_t err_Ntk_adj_1;					/* Ошибки измерения оборотов турбокомпрессора соседнего двигателя */
	float Ntk_adj_1;						/* Обороты турбокомпрессора соседнего двигателя*/
	
	uint8_t err_Ntk_3;						/* Ошибки измерения оборотов свободной турбины от БАРК сос */
	uint8_t cycleRow_Ntk_3;
	
	uint8_t err_Nmr_1;						/* Ошибки измерения оборотов несущего винта в 1-м модуле защиты */
	float Nmr_1;							/* Обороты несущего винта от 1-го модуля защиты */
	uint8_t err_Nmr_2;						/* Ошибки измерения оборотов НВ во 2-м модуле защиты */
	float Nmr_2;							/* Обороты несущего винта от 2-го модуля защиты */
	float wrk_Nmr;							/* Обороты несущего винта, используемые в работе */
	uint8_t wrk_err_Nmr;					/* Ошибки измерения оборотов несущего винта, используемые в работе */
	
	uint8_t err_Nftr_1;						/* Ошибки измерения оборотов свободной турбины на входе в редуктор в 1-м модуле защиты */
	uint8_t err_Nftr_1_can;
	uint8_t cycleRow_Nftr_1;
	float Nftr_1;							/* Обороты свободной турбины на входе в редуктор от 1-го модуля защиты */
	uint8_t err_Nftr_2;						/* Ошибки измерения оборотов СТ на входе в редуктор во 2-м модуле защиты */
	uint8_t err_Nftr_2_can;
	uint8_t cycleRow_Nftr_2;
	float Nftr_2;							/* Обороты свободной турбины на входе в редуктор от 2-го модуля защиты */
	float wrk_Nftr;							/* Обороты свободной турбины на входе в редуктор, используемые в работе */
	uint8_t wrk_err_Nftr;					/* Ошибки измерения оборотов свободной турбины на входе в редуктор, используемые в работе */
	
	uint8_t err_Tg_1;						/* Ошибки измерения температуры газов 1-й термопарой */
	float Tg_1;								/* Температура газов, 1-я термопара */
	uint8_t err_Tg_2;						/* Ошибки канала измерения температуры газов 2-й термопарой */
	float Tg_2;								/* Температура газов, 2-я термопара */
	uint8_t err_Tg_3;						/* Ошибки канала измерения температуры газов 3-й термопарой */
	float Tg_3;								/* Температура газов, 3-я термопара */
	
	uint8_t err_Tg_4;						/* Ошибки измерения температуры газов 4-й термопарой */
	float Tg_4;								/* Температура газов, 4-я термопара */
	uint8_t err_Tg_5;						/* Ошибки канала измерения температуры газов 5-й термопарой */
	float Tg_5;								/* Температура газов, 5-я термопара */
	uint8_t err_Tg_6;						/* Ошибки канала измерения температуры газов 6-й термопарой */
	float Tg_6;								/* Температура газов, 6-я термопара */
	
	uint8_t err_Pk_1;						/* Ошибки измерения давления воздуха за турбокомпрессором в 1-м модуле защиты */
	float Pk_1;								/* Значение давления воздуха за турбокомпрессором от 1-го модуля защиты */
	uint8_t err_Pk_2;						/* Ошибки измерения давления воздуха за турбокомпрессором во 2-м модуле защиты */
	float Pk_2;								/* Значение давления воздуха за турбокомпрессором от 2-го модуля защиты */
	float wrk_Pk;							/* Значение давления воздуха за турбокомпрессором, используемое в работе */
	uint8_t wrk_err_Pk;						/* Ошибки измерения давления воздуха за турбокомпрессором, используемые в работе */
	
	float dPk_1;							/* Значение пульсационной составляющей давления воздуха за компрессором для ППЗ от 1-го модуля защиты */
	float dPk_2;							/* Значение пульсационной составляющей давления воздуха за компрессором для ППЗ от 2-го модуля защиты */
	float wrk_dPk;							/* Значение пульсационной составляющей давления воздуха за компрессором для ППЗ, используемое в работе */
	
	uint8_t err_Tbl_1;						/* Ошибки измерения температуры блока в 1-м модуле защиты */
	float Tbl_1;							/* Температура блока от 1-го модуля защиты */
	uint8_t err_Tbl_2;						/* Ошибки канала измерения температуры блока во 2-м модуле защиты */
	float Tbl_2;							/* Температура блока от 2-го модуля защиты */
	float wrk_Tbl;							/* Температура блока, используемая в работе */
	uint8_t wrk_err_Tbl;					/* Ошибки измерения температуры блока */

	uint8_t err_Usupply_1;					/* Ошибки измерения напряжения питания в 1-м модуле защиты */
	float Usupply_1;						/* Напряжение питания блока от 1-го модуля защиты */
	uint8_t err_Usupply_2;					/* Ошибки измерения напряжения питания во 2-м модуле защиты */
	float Usupply_2;						/* Напряжение питания блока от 2-го модуля защиты */
	
	uint8_t Pk1_rapriz_power;				/* Состояние цепи питания РАПРИЗа */
	uint8_t Pk2_rapriz_power;				/* Состояние цепи питания РАПРИЗа */
	
	uint8_t DS_power_MZ1;					/* Состояние цепи питания входных ДС */
	uint8_t DS_power_MZ2;					/* Состояние цепи питания входных ДС */
	
	bool k03_main, k03_reserv;
//	uint8_t err_Lskr_1;					/* Ошибки измерения первого канала угла скрутки */
//	uint8_t err_Lskr_2;					/* Ошибки измерения второго канала угла скрутки */
	
	
	/*----- Данные текущего модуля управления -----*/
	uint32_t
		/* Состояния датчиков оборотов */
		sensor_rpms_1_state:2,				/* Состояние 1-го датчика оборотов */
		sensor_rpms_2_state:2,				/* Состояние 2-го датчика оборотов */
		
//		flag_pwr_rapriz_on:1,				/* Признак включения/выключения питания РАПРИЗа */
		
		timeout_guard_main:1,				/* Таймаут ожидания данных основного модуля защиты */
		timeout_guard_reserve:1,			/* Таймаут ожидания данных резервного модуля защиты */
		timeout_main:1,						/* Таймаут ожидания данных от другого модуля управления */
		timeout_ctrl:1,						/* Таймаут ожидания данных от модуля контроля */
		
		work_regim:1;						/* Режим работы текущего модуля управления: 0 - основной, 1 - резервный. Используется при обмене по CAN */
		
	uint16_t pwr_statuses;					/* Прочитанные статусы питания */
	uint16_t d_inputs;						/* Прочитанные дискретные сигналы и команды */
	
	uint8_t rapriz_power;					/* Состояние цепи питания РАПРИЗа */
	uint8_t DS_power_MU1;					/* Состояние цепи питания входных ДС */
	uint8_t flag_pwr_rapriz_on;				/* Признак включения/выключения питания РАПРИЗа */
		
	/*float freq_rpm_1;*/						/* Частота в 1-м канале измерения оборотов (для отладки и ИДК) */
	/*float freq_rpm_2;*/						/* Частота во 2-м канале измерения оборотов (для отладки и ИДК) */
	
	float raw_Ntk_1;						/* "Сырые" (нефильтрованные по ГДК) обороты турбокомпрессора */
	float Ntk_1;							/* Обороты турбокомпрессора после ГДК */
	uint8_t err_Ntk_1;						/* Ошибки в канале измерения оборотов турбокомпрессора текущего модуля управления */
	uint8_t err_Ntk_1_check;
	uint8_t cycleRow_Ntk_1;
	float dNtk_req;
	
	/* Обороты свободной турбины измеряются в том же канале, что и Фикм */
	float raw_Nft_ctrl_1;					/* "Сырые" (нефильтрованные по ГДК) обороты свободной турбины текущего модуля управления */
	float Nft_ctrl_1;						/* Обороты свободной турбины после ГДК текущего модуля управления */
	uint8_t err_Nft_ctrl_1;					/* Ошибки в канале измерения оборотов свободной турбины текущего модуля управления */
	
	float Ftm_1;							/* Значение Фикм */
	uint8_t err_Ftm_1;						/* Ошибки в канале измерения Фикм */
	
	float Tair_in_main;						/* Температура воздуха на входе в двигатель (основной канал измерения) */
	float Tair_in;								//Итоговое значение с одного из каналов после ГДК
	uint8_t err_Tair_in_main;				/* Ошибки в основном канале измерения температуры воздуха на входе в двигатель */
//	float Tair_in_res;						/* Температура воздуха на входе в двигатель (резервный канал измерения) */
//	uint8_t err_Tair_in_res;				/* Ошибки в резервном канале измерения температуры воздуха на входе в двигатель */
	float Tair_in_wrk;						/* Температура воздуха на входе в двигатель (используется в работе) */
	uint8_t err_Tair_in_wrk;				/* Ошибки в резервном канале измерения температуры воздуха на входе в двигатель */
	
	float TLA_1;							/* Угол установки РУД */
	float TLA;								// Итоговое значение с одного из каналов после ГДК
	uint8_t err_TLA_1;						/* Ошибки в канале измерения угла РУД */
	float Acl_1;							/* Угол установки РОШ */
	uint8_t err_Acl_1;						/* Ошибки в канале измерения угла РОШ */
	
	float Pair_in_1;						/* Полное абсолютное давление воздуха на входе в двигатель */
	float Pair_in;							//Итоговое значение с одного из каналов после ГДК
	uint8_t err_Pair_in_1;					/* Ошибки в канале измерения полного абсолютного давления воздуха на входе в двигатель */
	
	float Ptm_1;							/* Давление ИКМ */
	uint8_t err_Ptm_1;						/* Ошибки в канале измерения давления ИКМ */
	
	float Ftm_in_1;							/* Значение Фикм */
	uint8_t err_Ftm_in_1;					/* Ошибки в канале измерения Фикм */
	uint8_t err_Ftm_in_1_check;
	uint8_t cycleRow_Ftm_in_1;
	
	float Poil_in_1;						/* Давление масла на входе в двигатель, получаемое по ARINC от бортовых систем */
	uint8_t err_Poil_in_1;					/* Ошибки получения давления масла на входе в двигатель */
	float Toil_out_1;						/* Температура масла на выходе из двигателя, получаемое по ARINC от бортовых систем */
	uint8_t err_Toil_out_1;					/* Ошибки получения температуры масла на выходе из двигателя */
	
	float Ntk_reduced_1;					/* Приведенное значение оборотов ТК */
	float Ntk_prog_1;						/* Программное значение оборотов ТК */
	float Ntk_max_1;						/* Максимальное значение оборотов ТК */

	float Nft_prog;							/* Программное значение оборотов СТ */
	
	float Tg_average_1;						/* Средняя температура газов, она же температура газов */
//	float Tg_derivative_1;					/* 1-я производная температуры газов */
	float Tg_max_1;							/* Максимальная температура газов */
	
	float Mkr_1;							/* Значение крутящего момента на выходном валу */
	float Mkr_max_1;						/* Максимальное значение крутящего момента на выходном валу */
	
	float Ldi_1;							/* Положение дозирующей иглы в агрегате насос-регулятора */
	uint8_t err_Ldi_1;						/* Ошибки в канале измерения положения дозироующей иглы в агрегате насос-регулятора */
	
	float Idk_1;							/* Ток управления ИМ Gt */
	uint8_t Idk_1_state;					/* Состояние токового канала */
	
	float Idk_can;							/* Ток управления ИМ Gt, полученный по CAN (для резервного МУ)*/

	float Gt_1;								/* Расход топлива */
	float Gt_required_1;					/* Требуемый расход топлива */
	float Gt_max_1;							/* Максимальный расход топлива */
	float Gt_min_1;							/* Минимальный расход топлива */
	
	float N_1;								/* Мощность */
	float N_max_1;							/* Максимальная мощность */
	
	float pwr_Supply_1;						/* 1-е напряжение питания */
	uint8_t err_pwr_Supply_1;				/* Состояние 1-го напряжения питания */
	float pwr_Supply_2;						/* 2-е напряжение питания */
	uint8_t err_pwr_Supply_2;				/* Состояние 2-го напряжения питания */
	
	/*----- Данные другого модуля управления -----*/
	float Tair_in_2;						/* Температура воздуха на входе в двигатель */
	uint8_t err_Tair_in_2;					/* Ошибки в канале измерения температуры воздуха на входе в двигатель */
	
//	float TLA_2;							/* Угол установки РУД */
//	uint8_t err_TLA_2;						/* Ошибки в канале измерения угла РУД */
	float Acl_2;							/* Угол установки РОШ */
	uint8_t err_Acl_2;						/* Ошибки в канале измерения угла РОШ */
	
	float Pair_in_2;						/* Полное абсолютное давление воздуха на входе в двигатель */
	uint8_t err_Pair_in_2;					/* Ошибки в канале измерения полного абсолютного давления воздуха на входе в двигатель */
	
	float Ntk_2;							/* Обороты турбокомпрессора после ГДК */
	uint8_t err_Ntk_2;						/* Ошибки в канале измерения оборотов ТК */
	uint8_t err_Ntk_2_can;
	uint8_t cycleRow_Ntk_2;
	
	/* Обороты свободной турбины измеряются в том же канале, что и Фикм */
	float raw_Nft_ctrl_2;					/* "Сырые" (нефильтрованные по ГДК) обороты свободной турбины другого модуля управления */
	float Nft_ctrl_2;						/* Обороты свободной турбины после ГДК другого модуля управления */
	uint8_t err_Nft_ctrl_2;					/* Ошибки в канале измерения оборотов свободной турбины другого модуля управления */
	
	float Ftm_2;							/* Значение Фикм */
	uint8_t err_Ftm_2;						/* Ошибки в канале измерения Фикм */
	
//	float Ptm_2;							/* Давление ИКМ */
//	uint8_t err_Ptm_2;						/* Ошибки в канале измерения давления ИКМ */
	
	float Ftm_in_2;							/* Значение Фикм */
	uint8_t err_Ftm_in_2;					/* Ошибки в канале измерения Фикм */
	uint8_t err_Ftm_in_2_can;
	uint8_t cycleRow_Ftm_in_2;
	
	float Ldi_2;							/* Положение дозирующей иглы в агрегате насос-регулятора */
	uint8_t err_Ldi_2;						/* Ошибки в канале измерения положения дозироующей иглы в агрегате насос-регулятора */
	
	float Idk_2;							/* Ток управления ИМ Gt */
	uint8_t Idk_2_state;					/* Состояние токового канала */
	
	float Poil_in_2;						/* Давление масла на входе в двигатель, получаемое по ARINC от бортовых систем */
	uint8_t err_Poil_in_2;					/* Ошибки получения давления масла на входе в двигатель */
	float Toil_out_2;						/* Температура масла на выходе из двигателя, получаемое по ARINC от бортовых систем */
	uint8_t err_Toil_out_2;					/* Ошибки получения температуры масла на выходе из двигателя */
	
	uint8_t DS_power_MU2;					/* Состояние цепи питания входных ДС */
	
	/*----- Данные модуля контроля-----*/
	float Poil_of;							/* Давление масла на входе маслофильтра от модуля контроля */
	uint8_t err_Poil_of;					/* Ошибки в канале измерения давления масла на входе маслофильтра */
	float Tfuel;							/* Температура топлива на входе топливного фильтра от модуля контроля */
	uint8_t err_Tfuel;						/* Ошибки в канале измерения температуры топлива на входе топливного фильтра */
	float X1tk;								/* Виброскорость турбокомпрессора в зоне переднего крепления от модуля контроля */
	uint8_t err_X1tk;						/* Ошибки в канале измерения виброскорости турбокомпрессора */
	float X1ft;								/* Виброскорость свободной турбины в зоне переднего крепления от модуля контроля */
	uint8_t err_X1ft;						/* Ошибки в канале измерения виброскорости свободной турбины */
	
	uint8_t Pmf_rapriz_power;				/* Состояние цепи питания РАПРИЗа */
	
	uint8_t DS_power_MK;					/* Состояние цепи питания входных ДС */
	
	float ctrl_i_out_ch_1;					/* Ток контроля 1-го токового канала */
	float ctrl_i_out_ch_2;					/* Ток контроля 2-го токового канала */
	
	float ctrl_u_out_ch_1;					/* Напряжение контроля 1-го токового канала */
	float ctrl_u_out_ch_2;					/* Напряжение контроля 2-го токового канала */
	
	int16_t  reserve1;
	int16_t  reserve2;
	int16_t  reserve3;
	int16_t  reserve4;
	int16_t  reserve5;
	int16_t  reserve6;
	int16_t  reserve7;
	int16_t  reserve8;
	int16_t  reserve9;
	int16_t  reserve10;
	int16_t  reserve11;
	int16_t  reserve12;
	int16_t  reserve13;
	int16_t  reserve14;
	int16_t  reserve15;
	
//	float Ntk;								/* Значения после ГДК */
//	float Nft;
//	float Nftr;
//	float Ptm;

	/* Рабочие параметры в модуле управления */
	float Pair_in_wrk;
	uint8_t err_Pair_in_wrk;
	
	/* Выходные параметры регулятора */
	float Y0;
//	float Tg0;
//	float Nft_req;
//	float Mkr_req;
//	float Ne_req;	
	
	//For ADC
	uint16_t adc_data_t_air_in_1;
	uint16_t adc_data_a_cl_1;
	uint16_t adc_data_P_air_in;
//	uint16_t adc_data_P_tm;
	uint16_t adc_data_a_cl_2;
	uint16_t adc_data_ctrl_ch_1;
	uint16_t adc_data_ctrl_ch_2;
	
	uint16_t main_guard_AZTK_AZST_flags;
	uint16_t reserve_guard_AZTK_AZST_flags;
	
	uint16_t main_AGFT_flags[5];
	uint16_t reserve_AGFT_flags[5];
	
	uint16_t enable_arinc_rx;
	uint8_t timer_20Hz;
	uint8_t timer_1s;
	bool AVRR_IDC;
	bool AVRR_test_flag;
	uint16_t AVRR_test_cnt;
	bool PPZ_IDC;
	bool K01_Imitation; //имитация отказа БАРк
	bxd_match_status_type snp_match;
	bxd_match_status_type optime_match;
	bool CheckAZST;
//	bxd_local_state_type bhd_local_state[5];
	bxd_global_state_type bxd_state;
	bxd_local_state_type optime_from_bhd;				// read NRB from BHD
	bxd_local_state_type snp_from_bhd;					// read SNP from BHD
	bxd_local_state_type optime_from_bark;				// write NRB in BHD
	bxd_local_state_type snp_from_bark;					// write SNP in BHD
	bxd_local_state_type temp_from_bxd;
	
	bxd_local_error_type err_optime_from_bhd;
	bxd_local_error_type err_snp_from_bhd;
	bxd_local_error_type err_optime_from_bark;
	bxd_local_error_type err_snp_from_bark;
	bxd_local_error_type err_temp_from_bxd;
	uint16_t t_bxd;
	
	uint16_t logs_lenght;
	uint16_t d_t;
	uint16_t pack_num;
	resetID_type resetID;
//	uint16_t d_t2;
	bool send_logs;
	
	bool Mkr_off;
	
//	bool IDK_OK;
//	bool HARD_FAULT;
	bool erase_logs;
	
	int16 Ne_Pk;
	//Углы скрутки
//	float Lskr1;
//	float Lskr2;
	// SDS1 сигналы
  uint8_t Ispr_KLS;   // бит 13,15
  uint8_t Ispr_inf;   // бит 12,14
  uint8_t dPtf_max_ARINC;    // бит 10,11
	
	//отказ матрицы СДС1
	bool otkaz_SDS1_flag;

}TableOfDataAndStates;
#pragma pop


#pragma push
#pragma pack(1)
typedef struct _ColoringForBSK
{
	int16_t yellow_nk_max;					// максимальное значение частоты вращения ротора ТК (граница желтой зоны)
	int16_t red_nk_max;						// предельное максимальное значение частоты вращения ротора ТК (граница красной зоны)
	
	int16_t yellow_tg_max;					// максимальное значение температуры газов за СТ (граница желтой зоны)
	int16_t red_tg_max;						// предельное максимальное значение температуры газов за СТ (граница красной зоны)
	
	int16_t yellow_nst_max_up;				// максимальное значение частоты вращения ротора СТ (граница желтой верхней зоны)
	int16_t yellow_nst_max_down;			// минимальное значение частоты вращения ротора СТ (граница желтой нижней зоны)
	int16_t red_nst_max_up;					// предельное максимальное значение частоты вращения ротора СТ (граница красной верхней зоны)
	int16_t red_nst_max_down;				// предельное максимальное значение частоты вращения ротора СТ (граница красной нижней зоны)
	
	int16_t yellow_Mkr_max_up;				// предельное максимальное значение крутящего момента (граница желтой верхней зоны)
	int16_t yellow_Mkr_max_down;			// максимальное значение крутящего момента (граница желтой нижней зоны)
	int16_t red_Mkr_max_up;					// минимальное значение крутящего момента (граница красной верхней зоны)
	int16_t red_Mkr_max_down;				// предельное минимальное значение крутящего момента (граница красной нижней зоны)			
				
	int16_t yellow_Pin_oil_max_down;		// предельное максимальное значение избыточного давления масла на входе в двигатель (граница желтой нижней зоны)
	int16_t yellow_Pin_oil_max_up;			// максимальное значение избыточного давления масла на входе в двигатель (граница желтой верхней зоны)
	int16_t red_Pin_oil_max;				// минимальное предельное значение избыточного давления масла на входе в двигатель (граница красной зоны)
	
	int16_t yellow_t_oil_out_max_up;		// предельное максимальное значение температуры масла на выходе из двигателя (граница желтой верхней зоны)
	int16_t yellow_t_oil_out_max_down;		// предельное минимальное значение температуры масла на выходе из двигателя (граница желтой нижней зоны)
	int16_t red_t_oil_out_max_up;			// предельное значение температуры масла на выходе из двигателя (граница красной верхней зоны)
	int16_t red_t_oil_out_max_down;			// максимальное значение температуры масла на выходе из двигателя (граница красной нижней зоны)
}ColoringForBSK;
#pragma pop

#pragma push
#pragma pack(1)
//Таблица принимаемых данных от БСК
typedef struct _TableOfReceiveDatafromBSK
{
	float altitude;         				// Абс. барометрическая высота
	float speed;							// Ист. воздушная скорость
	float t_air;							// Температура наружного воздуха
	float	t_oil_left;						// Температура масла на выходе левого двигателя
	float	t_oil_right;					// Температура масла на выходе правого двигателя
	float	P_oil_left;						// Давление масла на входе левого двигателя
	float	P_oil_right;					// Давление масла на входе правого двигателя
	uint32_t counter;						// Счетчик
	float	P_air;							// Статическое давление
	
	uint32_t date_BSK;						// Год и месяц от БСК
	uint32_t time_BSK;						// Время от БСК
	
	uint32_t SDS1;							// ДС от БСК
}TableOfReceiveDatafromBSK;
#pragma pop

#pragma push
#pragma pack(1)
/*!
*@struct TableOfDataAndStates
*@brief Внутренняя таблица данных и состояний
*Номера модулей - условные и никак не связаны с
*идентификаторами модулей
*/
typedef struct _GTC_err_array
{
	uint8_t err_Ntk_1;						// Нтк1
	uint8_t err_Ntk_2;						// Нтк2
	uint8_t err_Nft_1;						// Нст1
	uint8_t err_Nft_2;						// Нст2
	uint8_t err_Ftm_in_1;					//Нвв1
	uint8_t err_Ftm_in_2;					// Нвв2
	uint8_t err_Nmr_1;						// Ннв
	uint8_t err_Ntk_adj_1;					// Нтк сос
	uint8_t err_Nftr_1;						// Нстр1
	uint8_t err_Nftr_2;						// Нстр2
	uint8_t err_Tg_1;						// Тг1
	uint8_t err_Tg_2;						// Тг2
	uint8_t err_Tg_3;						// Тг3
	uint8_t err_Tg_4;						// Тг4
	uint8_t err_Tg_5;						// Тг5
	uint8_t err_Tg_6;						// Тг6
	uint8_t err_Tg_7;						// Тг7
	uint8_t err_Tg_8;						// Тг8
	uint8_t err_Tair_in_main;				// Твх1
	uint8_t err_Tair_in_2;					// Твх2
	uint8_t err_Tfuel;						// Тт вх
	uint8_t err_TLA_1;						// РУД1
//	uint8_t err_TLA_2;						// РУД2
	uint8_t err_Ldi_1;						// Адк1
	uint8_t err_Ldi_2;						// Адк2
	uint8_t err_Pair_in_1;					// Рвх1
	uint8_t err_Pair_in_2;					// Рвх2
	uint8_t err_Pk_1;						// Рк1
	uint8_t err_Pk_2;						// Рк2
	uint8_t err_Poil_of;		  			// Рмф
	uint8_t err_Ftm_1; 	  					// Аскр1
	uint8_t err_Ftm_2;				  	  	// Аскр2	
	uint8_t err_Acl_1;						// Арош1
	uint8_t err_Acl_2;						// Арош2
}GTC_err_array;
#pragma pop

//Флажки для отключения термопар из СНП
#pragma push
#pragma pack(1)
typedef struct _Tg_off_struct
{
	bool tg1;
	bool tg2;
	bool tg3;
	bool tg4;
	bool tg5;
	bool tg6;
}Tg_off_struct;
#pragma pop

/*!
*@enum SOFT_VER_type
*@brief Модели вертолетов
*/
typedef enum SOFT_VER_
{
	ANSAT = 0x01,
	Mi_34M1 = 0x02,
	Ka_226 = 0x03,
	REZ_MODEl = 0x04
}SOFT_VER_type;

/*-----------------------------------------------------------------------------
            Определения
-----------------------------------------------------------------------------*/
/*----- Используемые каналы АЦП микроконтроллера -----*/
/*!*@def ADC_PORT_PINS
*@brief Линии ввода/вывода порта АЦП микроконтроллера
*/											/*--tвх1--|--tвх2----|--Aрош----|---Pвх-----|---Pикм----|---MUX1----|---MUX2----*/
#define	ADC_PORT_PINS						PORT_Pin_7|/*PORT_Pin_8|*/PORT_Pin_9|PORT_Pin_10|PORT_Pin_11|PORT_Pin_12|PORT_Pin_13/*|PORT_Pin_14*/
/*!
*@def ADC_WORK_CHANNELS
*@brief Используемые каналы АЦП
*Используются каналы: 0, 2, 3, 4, 5, 6
*/
#define	ADC_WORK_CHANNELS					(((uint32_t)0x01) << 0) | \
											(((uint32_t)0x01) << 2) | \
											(((uint32_t)0x01) << 3) | \
											(((uint32_t)0x01) << 4) | \
											(((uint32_t)0x01) << 5)/* | \
											(((uint32_t)0x01) << 6) */
/*!
*@def ADC_CH_AIR_IN_1
*@brief Канал измерения температура воздуха на входе (основной)
*/
#define	ADC_CH_AIR_IN_1						((uint32_t)0x0)
/*!
*@def ADC_CH_CL
*@brief Канал измерения угла РОШ
*/
#define	ADC_CH_CL							((uint32_t)0x02)
/*!
*@def ADC_CH_P_AIR_IN
*@brief Канал измерения давления воздуха на входе
*/
#define	ADC_CH_P_AIR_IN						((uint32_t)0x03)
/*!
*@def ADC_CH_P_TM
*@brief Канал измерения давления масла в ИКМ
*/
#define	ADC_CH_P_TM							((uint32_t)0x04)
/*!
*@def ADC_CH_CTRL
*@brief Канал контроля аналоговых параметров
*/
#define	ADC_CH_CTRL							((uint32_t)0x05)

/*!
*@def ADC_DMA_NUM_OF_ELEMENTS
*@brief Количество измерений на канал преобразования АЦП
*/
#define	ADC_DMA_NUM_OF_ELEMENTS				8
/*!
*@def ADC_NUM_OF_CHANNELS
*@brief Количество задействованных каналов АЦП
*/
#define	ADC_NUM_OF_CHANNELS					5

/*-----Определения для настройки обмена по CAN-----*/
/*!
*@def CAN_1_PORT_CLK_ENABLE
*@brief разрешение тактирования порта 1-го канала CAN
*/
#define	CAN_1_PORT_CLK_ENABLE				RST_CLK_PCLK_PORTE;
/*!
*@def CAN_1_PORT
*@brief Порт линий приема/передачи CAN1
*/
#define	CAN_1_PORT							MDR_PORTE
/*!
*@def CAN_1_TXD
*@brief Линия передачи 1-го канала CAN
*/
#define	CAN_1_TXD							PORT_Pin_12
/*!
*@def CAN_1_TXD_PIN_FUNC
*@brief Функция порта линии передачи 1-го канала CAN
*/
#define	CAN_1_TXD_PIN_FUNC					PORT_FUNC_MAIN
/*!
*@def CAN_1_RXD
*@brief Линия приема 1-го канала CAN
*/
#define	CAN_1_RXD							PORT_Pin_11
/*!
*@def CAN_1_RXD_PIN_FUNC
*@brief Функция порта линии приема 1-го канала CAN
*/
#define	CAN_1_RXD_PIN_FUNC					PORT_FUNC_MAIN
/*!
*@def CAN_2_PORT_CLK_ENABLE
*@brief разрешение тактирования порта 2-го канала CAN
*/
#define	CAN_2_PORT_CLK_ENABLE				RST_CLK_PCLK_PORTE;
/*!
*@def CAN_2_PORT
*@brief Порт линий приема/передачи CAN2
*/
#define	CAN_2_PORT							MDR_PORTE
/*!
*@def CAN_2_TXD
*@brief Линия передачи 2-го канала CAN
*/
#define	CAN_2_TXD							PORT_Pin_14
/*!
*@def CAN_2_TXD_PIN_FUNC
*@brief Функция порта линии передачи 2-го канала CAN
*/
#define	CAN_2_TXD_PIN_FUNC					PORT_FUNC_MAIN
/*!
*@def CAN_2_RXD
*@brief Линия приема 2-го канала CAN
*/
#define	CAN_2_RXD							PORT_Pin_13
/*!
*@def CAN_2_RXD_PIN_FUNC
*@brief Функция порта линии приема 2-го канала CAN
*/
#define	CAN_2_RXD_PIN_FUNC					PORT_FUNC_MAIN

/*----- Подключение внешней FLASH-памяти -----*/
/*!
*@def FLASH_SPI_TXD
*@brief Линия передачи данных по SPI в микросхему внешней памяти
*/
#define	FLASH_SPI_TXD						PORT_Pin_5/*PORT_Pin_6*/
/*!
*@def FLASH_TXD_PIN_FUNC
*@brief Функция линии передачи данных по SPI в микросхему внешней памяти
*/
#define	FLASH_TXD_PIN_FUNC					/*PORT_FUNC_OVERRID*/PORT_FUNC_ALTER
/*!
*@def FLASH_SPI_RXD
*@brief Линия приема данных по SPI от микросхемы внешней памяти
*/
#define	FLASH_SPI_RXD						PORT_Pin_6/*PORT_Pin_5*/
/*!
*@def FLASH_RXD_PIN_FUNC
*@brief Функция линии приема данных по SPI от микросхемы внешней памяти
*/
#define	FLASH_RXD_PIN_FUNC					/*PORT_FUNC_OVERRID*/PORT_FUNC_ALTER
/*!
*@def FLASH_SPI_SCK
*@brief Линия тактирования при обмене по SPI с микросхемой внешней памяти
*/
#define	FLASH_SPI_SCK						PORT_Pin_7
/*!
*@def FLASH_SCK_PIN_FUNC
*@brief Функция линии тактирования при обмене по SPI с микросхемой внешней памяти
*/
#define	FLASH_SCK_PIN_FUNC					PORT_FUNC_ALTER
/*!
*@def FLASH_SPI_CS
*@brief Линия выбора микросхемы внешней памяти
*/
#define	FLASH_SPI_CS						PORT_Pin_8
/*!
*@def FLASH_CHIP_RESET
*@brief Линия сброса микросхемы внешней памяти
*/
#define	FLASH_CHIP_RESET					PORT_Pin_15
/*!
*@def FLASH_SPI_PORT
*@brief Порт SPI для обмена с микросхемой внешней памяти
*/
#define	FLASH_SPI_PORT						MDR_PORTC
/*!
*@def FLASH_SPI_PORT
*@brief Порт для сброса микросхемы внешней памяти
*/
#define	FLASH_CHIP_RST_PORT					MDR_PORTD
/*!
*@def FLASH_PORT_CLK_ENABLE
*@brief Разрешение тактирования порта SPI, к которому подключения микросхема памяти
*/
#define	FLASH_PORT_CLK_ENABLE				RST_CLK_PCLK_PORTC | RST_CLK_PCLK_PORTD

/*!
*@def FLASH_SPI_CH
*@brief Канал SPI, по которому ведется обмен с микросхемой внешней FLASH-памяти
*/
#define	FLASH_SPI_CH						MDR_SSP1
/*!
*@def FLASH_SPI_ENABLE
*@brief Разрешение тактирования модуля SPI
*/
#define	FLASH_SPI_ENABLE					(1UL << 8)

#define unityTest

// <h> Ввод версии структуры
// <o> Версия 1-ой структуры <1-4294967295>	
#define VER_SNP_1 1535405493 //1531855402
// <o> Версия 2-ой структуры <1-4294967295>	
#define VER_SNP_2 1535405493 //1531472654
// <o> Версия 3-ой структуры <1-4294967295>	
#define VER_SNP_3 1546367644
// </h>

// <h> Распределение памяти флешки
// <o> Номер первого блока с наработками <1-1000>
#define START_BLOCK_NARAB 2
// <o> Номер последнего блока с наработками <1-1000>
#define END_BLOCK_NARAB 99
// <o> Номер первого блока с Логами первой структуры <1-1000>
#define START_BLOCK_LOGS 100
// <o> Номер последнего блока с Логами первой структуры <1-1000>
#define END_BLOCK_LOGS 1000
// </h>

// <c1> Версия для Visual Studio?
// <i>	ENGINE_MODEL_CPP_
//#define ENGINE_MODEL_CPP_
// </c>

// <c1> Иcпользовать БХД
// <i> USE_BXD
#define USE_BXD
// </c>

// <c1> Логировать 1-ую структуру?
// <i>	LOGS_VAR_GRP1
#define LOGS_VAR_GRP1
// </c>

// <c1> Выключить main_model?
// <i> TURN_OFF_MAIN_MODEL
//#define NURN_OFF_MAIN_MODEL
// </c>

// <c1> Включить сторожевой таймер
// <i> USE_WDT
#define USE_WDT
// </c>

/*-----------------------------------------------------------------------------
            Внешние переменные
-----------------------------------------------------------------------------*/
/*!
*@var extern Main_PSS_Engine_Struct_type m1PSS
*@brief 1-я часть СНП текущего модуля управления
*/
extern Main_PSS_Engine_Struct_type m1PSS;
/*!
*@var extern Main_PSS_Calibrate_Struct_type m2PSS
*@brief 2-я часть СНП текущего модуля управления
*/
extern Main_PSS_Calibrate_Struct_type m2PSS;


/*-----------------------------------------------------------------------------
            Глобальные функции
-----------------------------------------------------------------------------*/

#endif //*** <<< end of configuration section >>>    ***
#endif /* End of _BOARD_H_ */
