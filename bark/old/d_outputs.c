/*!
*@file d_outputs.c
*@brief Файл реализации функций выдачи дискретных сигналов и команд
*/
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "d_inputs.h"
#include "msg_defs.h"
#include "drivers.h"

#include "d_outputs.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/
/*!
*@def DS_Tx
*@brief Заддержки для мигания (контроль обрывов)
*/
#define DS_T1	100
#define DS_T2	200
#define DS_T3	300
#define DS_T4	400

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
	uint16_t pwr_mask;								// Маска pwr_statuses и одновременнно Маска для блокирования канала
	Comand_ctrl_ptr_t pfun;						// Функция для включение (если есть)

	volatile tpOUT_CHANNEL *const pCTRL;	// Целевое значение своего канала
	volatile tpOUT_CHANNEL *const pOUT;		// Фактическое начение своего канала
	volatile tpOUT_CHANNEL *const pCTRL1;		// Целевое значение соседнего канала
	volatile tpOUT_CHANNEL *const pOUT1;	// фактическое значение соседнего канала
	volatile tpOUT_CHANNEL *const pCTRL_CAN; // Целевое значение от соседа
	uint16_t idkNum1, idkNum2;		// Номер для провеки по И1
	enBitMess MSG_ID1;
	enBitMess MSG_ID2;
	uint16_t cntMax;							// Задержка контроля
	bool Ctrl;                    // Разрешение моргание для контроля обрыва 
	uint16_t cnt;
}DS_obj_type;


/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/
extern volatile tpOUT OUT_can;
extern bool RightOut;

/*!
*@var extern volatile TableOfDataAndStates data_main_table
*@brief Главная таблица переменных
*/
extern volatile TableOfDataAndStates data_states_table;
/*!
*@var volatile TableOfLogicalSignals6thBlock Reserve1stBlock
*@brief резерв 1-й блок
*/
extern volatile TableOfReserve2ndBlock reserve_table_2;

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
* 			Больше нигде не используются
*/
#define  _2_CHANEL(DS) 	&OUT_can.##DS##, &OUT.##DS##,		&OUT_can.##DS##1,	&OUT.##DS##1,	&OUT_get_can.##DS##1
#define  _1_CHANEL(DS) 	&OUT_can.##DS##, &OUT.##DS##,		&alwaysOff, 			&alwaysOff, 	&alwaysOff
#define  _C_CHANEL(DS)  dummy_fun, _1_CHANEL(DS)
#define  _2C_CHANEL(DS) dummy_fun,  _2_CHANEL(DS)

// Два особенных канала
#define _IGN_CHANEL			&OUT_can.IGN, &OUT.IGN, &OUT_can.IGN1, &OUT.IGN1, &alwaysOff      
#define _IGN_R_CHANEL		&alwaysOff,		&OUT.IGN, &alwaysOff,		&OUT.IGN1, &OUT_get_can.IGN1

/*!
*@var static const DS_obj_type CommandArray[] 
*@brief Табляца для управления дискретами 
*/
static DS_obj_type CommandArray[] =  
{
// Код команды		PWR_MASK	Функция для управления	Указатели									I1	I2		MSG_ID1	MSG_ID2		cntMax	Ctrl
//МУ
	{_IGN_,					0x0001,		ingnition_ctrl_1,				_IGN_CHANEL, 							12,	15,		I_251,	I_252,		3},
	{_IM_OSGt_,  		0x0004,		main_sys_engine_ctrl, 	_2_CHANEL(IM_OSGt),				17,	10,		I_211,	I_212, 		7,			1},
	{_IM_OSGt_IND,	0x0020,		main_sys_ctrl,					_1_CHANEL(OSGT_On),				24, -1, 	I_441,	NULL_MSG,	3}, // OSTG_IND
	{_STG_ON_,			0x0008,		stg_ctrl,								_2_CHANEL(STG_ON),				16, 16, 	I_261,	NULL_MSG, 7}, // Косяк И1
	{_2KF_Off_,     0x0010,		grp_2f_3f_ctrl,					_2_CHANEL(SecondKF_Off), 	20, 21, 	I_241,	I_242,		3},
	{_ROTATES_,			0x0200,		rotates_ctrl, 					_2_CHANEL(ROTATES),       44, 26, 	I_431,  I_432,		0},	
	{_IGN_R,				0x0002,		ingnition_ctrl_2,				_IGN_R_CHANEL, 						99, -1, 	I_251,	I_252, 		3},
//МК
	{_ENG_FAIL_, 		0x0100,														_C_CHANEL(ENG_FAIL),			22, -1,		I_461,	NULL_MSG},
	{_OND25_,				0x0400,														_C_CHANEL(OEI),						25, -1,		I_451,	NULL_MSG},
	{_OGr_On_,			0x0800,														_C_CHANEL(OGr_On),				23, -1,		I_421,	NULL_MSG},
	{_BARK_,				0x1000,														_C_CHANEL(BARK),					46, -1,		I_501,	NULL_MSG},
	{_NEISP_,				0x2000,														_C_CHANEL(NEISP),					28, -1,		I_471,	NULL_MSG},																				
	{_DR_,					0x4000,														_C_CHANEL(DvigRab),				29, -1,		I_411,	NULL_MSG},
	{_Trenirovka_,	0x8000,														_C_CHANEL(Trenirovka),		30, -1,		I_491,	NULL_MSG},		
	{_RCC_power_, 	0x0000,														_C_CHANEL(RCC_Pwr),				-1, -1,		I_341,	NULL_MSG}, //Сломано
	{_BARK_UP_KEY_, 0x0000,														_C_CHANEL(BARK_UP_KEY),		31, -1,		I_481,	NULL_MSG}, //БАРК работа	
//МЗ
	{_ESK_,					0x0000,														_2C_CHANEL(ESK),					5,	11,		I_231,	I_232}// "ЭCK" (управляется в модулях защиты)
};


/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/
/*!
*@fn static void d_outputs_ctrl(uint8_t num)
*@brief Фукнция управления дискретными сигналами из ИДК
*/
void d_outputs_ctrl(uint32_t num);

/*!
*@fn d_outputs_set(void)
*@brief функция для передачи данных из САУ или ИДК в Command_array
*/
void d_outputs_set(void);

// Функции для работы машины состояний
/*!
*@fn dDs_FALSE(uint16_t fcomandNum)
*@brief Требование от САУ на выключение
*/
void Ds_FALSE(uint16_t fcomandNum);

/*!
*@fn dDs_FALSE(uint16_t fcomandNum)
*@brief Оба канала выключены требование от САУ на включение
*/
void DsAllOff(uint16_t fcomandNum);

/*!
*@fn DsAllOn(uint16_t fcomandNum)
*@brief Оба канала включены требование от САУ на включение
*/
void DsAllOn(uint16_t fcomandNum);

/*!
*@fn Ds1on2off(uint16_t fcomandNum))
*@brief 1 вкл 2 выкл требование от САУ на включение
*/
void Ds1on2off(uint16_t fcomandNum);

/*!
*@fn Ds1on2off(uint16_t fcomandNum))
*@brief 1 выкл 2 вкл требование от САУ на включение
*/
void Ds1off2on(uint16_t fcomandNum);

/*!
*@var DS_state_ptr_t DS_state_table
*@brief Таблица функций для работы машины состояний
* Следующая запись DS_state_table[state1][state1](i) означает,что \n
* Первый канал (для дискрета под номером i в таблице CommandArray )
* находится в состоянии state1, а второй в state2    \n \n
*/
DS_state_ptr_t DS_state_table[2][2] =
{
	{DsAllOff,  Ds1off2on},
	{Ds1on2off, DsAllOn}
};

/*!
*@fn set_command(DS_obj_type fdc)
*@brief функция исполняющая команду fdc
*/
//void set_command(DS_obj_type fdc);
void set_command(DS_obj_type* fdc);
/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/

/*!
*@fn static void d_outputs_ctrl(uint8_t num)
*@brief Фукнция управления дискретными сигналами из ИДК
*@param uint8_t num - номер включаемого дискрета по И1
*@return нет
*/
void d_outputs_ctrl(uint32_t num)
{
	uint8_t i;
	
	for (i = 0; i < sizeof(CommandArray)/sizeof(DS_obj_type); i++)
	{
		CommandArray[i].pCTRL->value = CommandArray[i].idkNum1 == num;
		CommandArray[i].pCTRL1->value = CommandArray[i].idkNum2 == num;
	}
	
	pwr_rapriz_from_IDK_P_in = (num == 32);//(num & 0x02000000) >> 25;
	reserve_table_2.signals.Rapriz_Pk1_power = (num == 34);//(num & 0x04000000) >> 26;
	reserve_table_2.signals.Rapriz_Pk2_power = (num == 43);//(num & 0x08000000) >> 27;
	reserve_table_2.signals.Rapriz_Pmf_power = (num == 40);//(num & 0x10000000) >> 28;
	reserve_table_2.signals.CC_power = (num == 19);//(num & 0x20000000) >> 29;
	reserve_table_2.signals.Rapriz_MU2_POWER = (num == 33);//(num & 0x40000000) >> 30;
	
	//Питание ДС
	reserve_table_2.signals.Power_DS_MU1 = (num == 35);//num & 0x00000001;
	reserve_table_2.signals.Power_DS_MU2 = (num == 36);//(num & 0x00000002) >> 1;
	reserve_table_2.signals.Power_DS_MZ1 = (num == 38);//(num & 0x00000040) >> 6;
	reserve_table_2.signals.Power_DS_MZ2 = (num == 39);//(num & 0x00000080) >> 7;
	reserve_table_2.signals.Power_DS_MK = (num == 37);//(num & 0x00000100) >> 8;
}

/*!
*@fn void d_outputs_set(void)
*@brief Функция передающая управляющие сигналы 
*       из ИДК или САУ в CommandArray
*				От сюда вызывается машина сотояний
*/
void d_outputs_set(void)
{
	uint32_t DS_mask;
	uint8_t i;
	switch (m1PSS.strVariable.select_helicopter)
	{
		case ANSAT:				// АНСАТ
			DS_mask = m1PSS.Heli_settings.ANSAT.InputDS;
			break;
		case Mi_34M1:				// Ми-34М1
			DS_mask = m1PSS.Heli_settings.Mi_34.InputDS;
			break;
		case Ka_226:				// Ка-226
			DS_mask = m1PSS.Heli_settings.Ka_226.InputDS;
			break;
		case REZ_MODEl:				// Резерв
			DS_mask = m1PSS.Heli_settings.New_Heli.InputDS;
			break;
		default:			// АНСАТ
			DS_mask = m1PSS.Heli_settings.ANSAT.InputDS;
			break;
	}
	if (m1PSS.flash_IDK.RightOut)
	{
		d_outputs_ctrl(m1PSS.outIDK.TestOuts);
		return;
	}
	
	for(i = 0; i < sizeof(CommandArray)/sizeof(DS_obj_type); i++) // Проверить sizeof
	{
		if( CommandArray[i].pwr_mask & DS_mask)
		{
			CommandArray[i].pOUT->fault = _Z_STATE_;
			CommandArray[i].pOUT1->fault = _Z_STATE_;
			continue;
		}
		store_message_bit(CommandArray[i].MSG_ID2, CommandArray[i].pOUT1->fault & 0x3);
		store_message_bit(CommandArray[i].MSG_ID1, CommandArray[i].pOUT->fault & 0x3);
		if(SauStateArr[CommandArray[i].num])
			DS_state_table[CommandArray[i].pCTRL->value][CommandArray[i].pCTRL1->value](i); // Машина состояний
		else
			Ds_FALSE(i); // Выключаем
	}
}

/*!
*@fn void set_command(DS_obj_type fdc)
*@brief Исполняем команду
*@param DS_obj_type fdc - структура дискрета
*/
void set_command(DS_obj_type* fdc)
{
	uint16_t i;
	uint16_t status;
	bool on_off;
	
	if(fdc->pOUT->fault == _KZ_)
		return;
	
	on_off = fdc->pCTRL->value || fdc->pCTRL_CAN->value; // Для основного по pCTRL для резерва по pCTRL_CAN
	
	if(fdc->pOUT->fault == _OBR_ && fdc->num == _IM_OSGt_)
		on_off = false;
	
	fdc->pfun(on_off);
	if(!on_off)
	{
		read_pwr_status();
		#ifndef ENGINE_MODEL_CPP_
		status = data_states_table.pwr_statuses & fdc->pwr_mask;
		#else
		status = 0x00;
		#endif
		if (status)
		{
	//		fdc->cnt++;
	//		cnt++;
			if(fdc->cnt >= fdc->cntMax)
			{
				SET_DS_STATE_FAULT(fdc->pOUT->fault, _OBR_);
			}
			else
				fdc->cnt++;
		}
		else
		{
			fdc->pOUT->fault = _OK_;
			fdc->cnt = 0;
		}
		fdc->pOUT->value = _DS_OFF_;
	}
	else
	{
		for (i = 0; i < 1000; i++);
		read_pwr_status();

#ifndef ENGINE_MODEL_CPP_
		status = data_states_table.pwr_statuses & fdc->pwr_mask;
#else
		status = 0x1;
#endif
		/* К/З при выполнении */
		if (status == 0)
		{
			fdc->pOUT->value = _DS_OFF_;
			SET_DS_STATE_FAULT(fdc->pOUT->fault, _KZ_);
			fdc->pfun(false);
		}
		else
		{
			fdc->pOUT->value = _DS_ON_;
			fdc->pOUT->fault = _OK_;
		}
	}
}

/*----------Функции для работы машины состояний-------------------------------*/
void Ds_FALSE(uint16_t fcomandNum)
{
	CommandArray[fcomandNum].pCTRL->value = _DS_OFF_;
	CommandArray[fcomandNum].pCTRL1->value = _DS_OFF_;
	TimeArr[fcomandNum] = 0;
	//CommandArray[fcomandNum].t = 0;
	return;
}

void DsAllOff(uint16_t fcomandNum)
{
	CommandArray[fcomandNum].pCTRL->value = _DS_ON_;
	CommandArray[fcomandNum].pCTRL1->value = _DS_ON_;
	return;
}

void DsAllOn(uint16_t fcomandNum)
{
	bool error;
	uint32_t t; 
	if(!CommandArray[fcomandNum].Ctrl)
		return;
	
	error = ((CommandArray[fcomandNum].pCTRL->value		!= CommandArray[fcomandNum].pOUT->value) ||
				   (CommandArray[fcomandNum].pCTRL1->value	!= CommandArray[fcomandNum].pOUT1->value));
	if(error)
		return;
	
	t = TimeArr[fcomandNum]++;
	//t = CommandArray[fcomandNum].t++;
	if(t >= DS_T3)
	{
		CommandArray[fcomandNum].pCTRL->value = _DS_OFF_;
		CommandArray[fcomandNum].pCTRL1->value = _DS_ON_;
	}
	if(t >= DS_T1 && t < DS_T2)
	{
		CommandArray[fcomandNum].pCTRL->value = _DS_ON_;
		CommandArray[fcomandNum].pCTRL1->value = _DS_OFF_;
	}

	return;
}

void Ds1on2off(uint16_t fcomandNum)
{
	bool error;
	
	if(!CommandArray[fcomandNum].Ctrl)
		return;
	
	error = (CommandArray[fcomandNum].pCTRL->value != CommandArray[fcomandNum].pOUT->value);
	
	if(TimeArr[fcomandNum]++ >= DS_T2 || error )
		CommandArray[fcomandNum].pCTRL1->value = _DS_ON_;
	return;
}

void Ds1off2on( uint16_t fcomandNum)
{
	bool error;
	
	if(!CommandArray[fcomandNum].Ctrl)
		return;
	
	error = (CommandArray[fcomandNum].pCTRL1->value != CommandArray[fcomandNum].pOUT1->value);
	
	if(TimeArr[fcomandNum]++ >= DS_T4 || error)
	{
		CommandArray[fcomandNum].pCTRL->value = _DS_ON_;
		TimeArr[fcomandNum] = 0;
	}
	return;
}
/*----------Функции для работы машины состояний-------------------------------*/

/*------------------------------------------------------------------------------
        Глобальные функции

-------------------------------------------------------------------------------*/
/*!
*@fn void check_d_outputs_(void)
*@brief Функция формирования выходных дискретных сигналов и команд
*/
void check_d_outputs(void)
{
	DSnum_type i;
	// Проверяем состояние ключей, check_d_outputs вызывается перед моделью, так что перед
	// формированием выходных сигналов как раз и заполняем признаки отказа
//	Get_keys_faults();

	/* Команды от ИДК */
	d_outputs_set();
	
	for(i = _IGN_+1; i < _IGN_R; i++)
		set_command(CommandArray+i);
	
	if (!m2PSS.ModulesLocation.Main_1_Location.rci)
		set_command(CommandArray+_IGN_);
	else
		set_command(CommandArray+_IGN_R);

}

/*!
*@fn void Get_keys_faults(void)
*@param нет
*@return нет
*/
//void Get_keys_faults(void)
//{
//	// Для ПК пока сообщения
//	OUT_can.ENG_FAIL.fault = _GET_MSG_(I_461);
//	OUT_can.OEI.fault = _GET_MSG_(I_451);
//	OUT_can.OGr_On.fault = _GET_MSG_(I_421);
//	OUT_can.BARK.fault = _GET_MSG_(I_501);
//	OUT_can.NEISP.fault = _GET_MSG_(I_471);
//	OUT_can.DvigRab.fault = _GET_MSG_(I_411);
//	OUT_can.Trenirovka.fault = _GET_MSG_(I_491);
//	OUT_can.ESK.fault = _GET_MSG_(I_231);
//	OUT_can.ESK1.fault = _GET_MSG_(I_232);
//}

/*!
*@fn void DSout_Set(int16_t DS, uint8_t Val)
*@param int16_t DS - номер сигнала
*@param uint8_t Val - 1 - включить сигнал, 0 - выключить сигнал
*@return нет
*/
void DSout_Set(DSnum_type DS, bool Val)
{
	uint8_t i;
	if (m2PSS.ModulesLocation.Main_1_Location.rci)
		return;
	if (DS == _IM_OSGt_)
		SauStateArr[_IM_OSGt_IND] = Val;
	SauStateArr[DS] = Val;
}

bool DSout_Get(DSnum_type DS)
{
	uint8_t i;
	for(i = 0; i < sizeof(CommandArray)/sizeof(DS_obj_type); i++) // Проверить sizeof
	{
		if ( DS == CommandArray[i].num)
			return CommandArray[i].pOUT->value || CommandArray[i].pOUT1->value;
	}
	return false;
}
/*!
*@fn void pwr_rapriz_on(void)
*@param нет
*@return нет
*/
void pwr_rapriz_on(void)
{
	/* Локальные переменные */
	uint16_t i;
	uint16_t status_1;
	static uint8_t cnt = 0;
	
	/* Питание выключено */
	if (((m2PSS.ModulesLocation.Main_1_Location.rci == 0 && ((!RightOut && !data_states_table.flag_pwr_rapriz_on) || (RightOut && pwr_rapriz_from_IDK_P_in))) 
		|| (m2PSS.ModulesLocation.Main_1_Location.rci == 1 && ((!RightOut && !data_states_table.flag_pwr_rapriz_on) || (RightOut && reserve_table_2.signals.Rapriz_MU2_POWER))))
		&& data_states_table.rapriz_power != POWER_ERR_SHORT
		)
	{
		/* 1-е чтение статуса питания РАПРИЗа */
		/* Включение питания */
		rapriz_pwr_ctrl(true);
		for (i = 0; i < 2000; i++);
		data_states_table.rapriz_power = POWER_ERR_OK;
		/* Питание остается включенным */
		data_states_table.flag_pwr_rapriz_on = SIGNAL_ON;
	}
	/* Питание включено - проверка К/З на землю */
	else
	{
		/* Контроль от ИДК */
		if(RightOut && ((!pwr_rapriz_from_IDK_P_in && m2PSS.ModulesLocation.Main_1_Location.rci == 0) 
			|| (!reserve_table_2.signals.Rapriz_MU2_POWER && m2PSS.ModulesLocation.Main_1_Location.rci == 1)))
		{
			rapriz_pwr_ctrl(false);
			read_pwr_status();

#ifndef ENGINE_MODEL_CPP_
			status_1 = data_states_table.pwr_statuses & 0x100;
#else
			status_1 = 0x00;
#endif

			/* Обрыв в цепи питания */
			if (status_1 == 0x100)
			{
				cnt++;
				if(cnt >= 3)
				{
					data_states_table.rapriz_power = POWER_ERR_BREAK;
				}
			}
			else
			{
				data_states_table.rapriz_power = POWER_ERR_OK;
				cnt = 0;
			}
			data_states_table.flag_pwr_rapriz_on = SIGNAL_OFF;
		}
		else
		{
			read_pwr_status();

#ifndef ENGINE_MODEL_CPP_
			status_1 = data_states_table.pwr_statuses&0x100;
#else
			status_1 = 0x1;
#endif
			if (status_1 == 0x0)
			{
				/* Признак отказа ключа питания РАПРИЗа */
				data_states_table.rapriz_power = POWER_ERR_SHORT;
				/* Отключение питание РАПРИЗа */
				rapriz_pwr_ctrl(false);
				data_states_table.flag_pwr_rapriz_on = SIGNAL_OFF;
			}
			else
			{
				data_states_table.rapriz_power = POWER_ERR_OK;
			}
		}
	}
}