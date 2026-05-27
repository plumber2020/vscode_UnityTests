/*
	Главная функция управления расходом топлива электронной системы управления
	двигателем ВК-650В верхнего уровня для БАРК-5В.
*/

#ifndef _I_UPR_GT_H_
#define _I_UPR_GT_H_

// тип для индикации работающей программы управления
typedef enum {
	prog_upr_OFF = 0,
	ogr_nst = 1,
	ogr_nk,
	ogr_dnkdt,
	ogr_Tg,
	ogr_Gt_min,
	ogr_Gt_max,
	ogr_Mkr,
	ogr_Nst,
	ogr_nk_min,
	prog_Gt_Fire,
	prog_aRUD} prog_upr_type;

// тип для индикации синхронизации
typedef enum {
	synchr_off,
	synchr_nk,
	synchr_Mkr} synchr_type;

// Структура отказов БАРК
#ifndef ENGINE_MODEL_CPP_
#pragma push
#pragma pack(1)
#endif
typedef struct
{
	unsigned int
		otkaz_Y_DK:1,
	    otkaz_aRUD:1,
	      otkaz_nk:1,
	  otkaz_nk_sos:1,
	     otkaz_nnv:1,
	     otkaz_nst:1,
	 otkaz_nst_sos:1,
	     otkaz_Mkr:1,
	   otkaz_aROSH:1,
	      otkaz_Tg:1,
	      otkaz_Pk:1,
	     otkaz_Tin:1,
	     otkaz_Pin:1;
} otkaz_struct;
#ifndef ENGINE_MODEL_CPP_
#pragma pop
#endif

// Структура выходных параметров для функции I_upr_Gt()
#ifndef ENGINE_MODEL_CPP_
#pragma push
#pragma pack(1)
#endif
struct output_struct
{
	float Y0;	// требуемое положение ДК, ед
	float Gt;	// текущий расход топлива по характеристике ДК, кг/ч
	float Gt0;	// требуемый расход топлива, кг/ч
	float Gt_nst;	// расход топлива по программе ограничения nст, кг/ч
	float Gt_nk;	// расход топлива по программе ограничения nк, кг/ч
	float Gt_dnkdt;	// расход топлива по программе ограничения dnкdt, кг/ч
	float Gt_Tg;	// расход топлива по программе ограничения температуры газа, кг/ч
	float Gt_min;	// программа минимального расхода топлива (сброс), кг/ч
	float Gt_max;	// программа максимального расхода топлива (приёмистость), кг/ч
	float Gt_Mkr_Nst;	// расход топлива по программе ограничения крутящего момента или мощности, кг/ч
	float Gt_nk_min;	// расход топлива по программе ограничения минимальной nк, кг/ч
	float Gt_nk_max;	// расход топлива по программе ограничения максимальной nк, кг/ч
	float Gt_aRUD;	// расход топлива на дроссельном режиме, кг/ч

	float dGt_snchr;	// приращение расхода топлива от звена синхронизации, кг/ч
	int snchr_ind;	// индикатор работы синхронизации

	float nst0;	// программа ограничения nст
	float nk0;	// программа ограничения nк
	float nk0_max;	// программа ограничения максимальной nк
	float nk_min;	// программа ограничения минимальной nк
	float dnkdt0;	// программа ограничения производной nк
	float Tg0;	// программа ограничения температуры газа, К
	float Mkr0;	// программа ограничения крутящего момента, кгс*м
	float Nst0;	// программа ограничения мощности, л.с.

	float Mkr;	// крутящий момент, кгс*м

	float Izn_dtm;	// детерминированная часть тока центра ЗН, мА
	float Izn_npr;	// непредсказуемая часть тока центра ЗН, мА
	float Izn;	// суммарный ток центра ЗН, мА
	float Dzn;	// ширина зоны нечувствительности, мА

	prog_upr_type prg_tp;	// индикатор работающей программы управления
};
#ifndef ENGINE_MODEL_CPP_
#pragma pop
#endif

typedef struct output_struct output_type;

// Прототип главной функции управления расходом топлива
// Возвращает ток управления (мА) на исполнительный
// механизм агрегата НР-650В
#ifdef __cplusplus
extern "C"
#endif
float I_upr_Gt(
	// входные параметры
	const int background_mode,	// флаг фонового режима (без расчёта требуемых расходов и тока)

	const float Y,	// текущее положение ДК, ед
				float aRUD,	// угол установки РУД, град
	const float nk,	// относительная частота вращения компрессора
	const float nk_sos,	// относительная частота вращения компрессора соседнего двигателя
	const float nst,	// относительная частота вращения СТ
	const float nst0,	// программа ограничения nст
	const float Mkr,	// крутящий момент, кгс*м
	const float Mkr_sos,	// крутящий момент соседнего двигателя, кгс*м
	      float aROSH,	// общий шаг несущего винта, град
	const float Tg,	// температура газа за СТ по термопаре, К
	      float Pk,	// давление за компресором, кгс/см^2
	      float Tin,	// температура на входе в двигатель, К
	      float Pin,	// давление на входе в двигатель, кгс/см^2

	const int Start,	// флаг режима запуска: 0 - не Запуск, !0 - Запуск
	const int Fire,	// флаг розжига КС: 0 - нет розжига, !0 - есть розжиг
	const int Stend,	// флаг "Стенд"
	const int MG,	// флаг малого газа
	const int OND,	// флаг режима ОНД
	const int TR,	// флаг режима "Тренировка"
	const int PPZ,	// флаг "ППЗ"
	const int low_dnkdt_PPZ,	// флаг снижения dnкdt при "ППЗ"
	const int Mkr_off,	// флаг отключения программы ограничения Mкр
	const int OS_Gt_sos,	// индикатор нахождения соседнего двигателя на основной системе
	const int MG_sos,	// флаг малого газа соседнего двигателя

	const synchr_type snchr_tp,	// индикатор типа синхронизации
	const prog_upr_type prg_tp_sos,	// программа управления соседнего двигателя

	const otkaz_struct otkz_s,	// структура отказов

	// выходные параметры
	output_type * const os
);

// Прототип функции включения флагов первого шага функций
// управления расходом топлива
#ifdef __cplusplus
extern "C"
#endif
void I_upr_Gt__first_step_flags_on(void);

#define unityMode	
	
#ifdef unityMode
	// коэффициенты ограничителя nст
float Kpnst_nkpr(float nkpr); 
float Kdnst_nkpr(float nkpr) ;
float KaROSH_nkpr(float nkpr) ;
	
// коэффициенты синхронизации в ограничителе nст
float Kpnksynchr_nkpr(float nkpr) ;
float Kdnksynchr_nkpr(float nkpr) ;
float KpMkrsynchr_nkpr(float nkpr) ;
	
// коэффициенты ограничителя nк
float Kpnk_nkpr(float nkpr) ;
float Kdnk_nkpr(float nkpr) ;
	
// коэффициент коррекции программы производной nк
float Korr_dnkdt0_nkpr(float nkpr) ;
	
// коэффициент Kп ограничителя максимальной nк
float kpmax_deltap(float delta_p) ;
	
// коэффициент программы максимального расхода топлива
float Kmax_nkpr(float nkpr) ;
	
// коэффициент программы минимального расхода топлива
float Kmin_nkpr(float nkpr) ;
	
// дроссельные характеристики
float Gtpr_nkpr(float nkpr) ;
float pik_nkpr(float nkpr) ;
	
// прямая характеристика ДК
float Gt_Y_F(float Y);
	
// обратная характеристика ДК
float Y_Gt(float Gt) ;
	
// программа регулирования расхода топлива по положению РУД
float prog_Gt_aRUD(float aRUD) ;
	
// программа ограничения nк по положению РУД
float prog_nk_aRUD(float aRUD, int OND);
	
// программа ограничения nк
float prog_nk(float aRUD, float Pin, float Tin, int MG, int OND, int Stend, int prog_Mkr_off);
	
// программа ограничения производной nк
float prog_dnkdt(int low_dnkdt_PPZ, int TR, float Pin, float nkpr);

// программа ограничения Tг
float prog_Tg(int Start, int OND) ;

// программа ограничения Mкр
float prog_Mkr(int OND) ;

// программа ограничения Nст
float prog_Nst(int OND, int TR);

// статическая дроссельная функция
float f_dross(float nkpr);

float dGt_nst(float nk, float nk_sos, float nst, float nst0, float Mkr, float Mkr_sos, float aROSH, float Pin, float Tin,
                     int Stend,
                     int OS_Gt_sos,
					 int MG_sos,
					 int otkaz_obmena,
                     synchr_type snchr_tp,
                     prog_upr_type prg_tp_sos,
                     output_type * const os);
										 
float dGt_nk(float nk, float nk0, float Pin, float Tin);

float dGt_nk_max(float nk, float nk0_max, float Pin, float Tin);

float dGt_dnkdt(float nk, float dnkdt0, float Pin, float Tin);

float dGt_Tg(float Tg, float Tg0, float Pin, float Tin);

float dGt_Mkr(float Mkr, float Mkr0);

float dGt_nk_min(float nk, float nk_min, float Pin, float Tin);
#endif

#endif
