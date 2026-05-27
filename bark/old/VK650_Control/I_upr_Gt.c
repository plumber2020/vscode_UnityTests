/*
	Главная функция управления расходом топлива электронной системы управления
	двигателем ВК-650В верхнего уровня для БАРК-5В.
*/

#include "I_upr_Gt.h"

#include "HLvl_data_const.h"
#include "NR650_DK_upr.h"
#include "local_funcs.h"

#include <math.h>

//-----------------------Объявления локальных констант-----------------------//

static const  float T0 = 288.15f;	// стандартная температура, К
static const float P0 = 1.0332f;	// стандартное давление, кгс/см2

static const float hp_to_W = 735.5f;	// коэффициент перевода л.с. в Вт
static const float kgs_to_N = 9.80665f;	// коэффициент перевода кгс в Н

// 100% частота вращения ВВ, об/с
static const float nvv0_rps = 5963.f/60;

// ограничение значения nк при делении на него в ф-и f_dross()
// (предохранитель от деления на нуль)
static const float nkpr_null = 0.1f;

// ограничение значения nст при делении на него при вычислении крутящего момента в I_upr_Gt()
// (предохранитель от деления на нуль)
static const float nst_null = 0.1f;

// ограничения значения производной от программы nк, 1/с
static const float dnk0dt_max =  0.1;
static const float dnk0dt_min = -0.1;

// ограничения значения производной от программы nст, 1/с
static const float dnst0dt_max =  0.05f;
static const float dnst0dt_min = -0.05f;

// ограничения рассогласований в звене синхронизации
static const float delta_nk_synchr_ogr = 0.05f;
static const float delta_Mkr_synchr_ogr = 10.f;	// кгс*м

// ограничение значения модуля производной от угла РОШ, град/с
static const float daROSHdt_max_abs = 50;

// порог включения программы nст для Стенда
static const float delta_nst0_Stend = 0.04f;

// предельное значение программы nк_min
static const float nk_min_up_lim = 0.7f;

// максимальный приведенный расход для программы Gт_min, кг/ч
static const float Gtpr_max__for__Gt_min = 80.f;

// коэффициенты поправки программы ограничения nк по Tвх и pвх
static const float kt_mg = 0.0932f;
static const float kp_mg = 9.196f;
static const float kt_max = 0.143f;

// ограничения параметров для обработки отказов
static const float Pk_max = 9.f;

static const float Tin_min = 273.15f - 60.f;
static const float Tin_max = 273.15f + 50.f;

static const float Pin_min = 0.4f;
static const float Pin_max = 1.20f;

static const float kpmax_deltap_x[] = {-0.1f, -0.05f,   0.f, 0.05f,  0.1f, 0.15f,  0.2f};
static const float kpmax_deltap_f[] = { 7.1f,  10.2f, 13.2f, 16.2f, 19.2f, 22.3f, 25.3f};
static const int kpmax_deltap_n = 7;

// коэффициенты линейной коррекции Gт розжига по давлению на входе в двигатель
const float a_corr_Fire_Pin = 3.1f;
const float b_corr_Fire_Pin = -2.2f;
//---------------------------------------------------------------------------//

//--------------------------Локальные функции--------------------------------//

// коэффициенты ограничителя nст
#ifndef WorkMode
#ifdef unityTest
float Kpnst_nkpr(float nkpr) 
#else
static float Kpnst_nkpr(float nkpr) 
#endif
{
	return lin_spline(nkpr, HLvl_data.Kpnst_nkpr_x, HLvl_data.Kpnst_nkpr_f, Kpnst_nkpr_n);
}
#endif

#ifndef WorkMode
#ifdef unityTest
float Kdnst_nkpr(float nkpr) 
#else
static float Kdnst_nkpr(float nkpr) 
#endif
{
	return lin_spline(nkpr, HLvl_data.Kdnst_nkpr_x, HLvl_data.Kdnst_nkpr_f, Kdnst_nkpr_n);
}
#endif

#ifndef WorkMode
#ifdef unityTest
float KaROSH_nkpr(float nkpr) 
#else
static float KaROSH_nkpr(float nkpr) 
#endif
{
	return lin_spline(nkpr, HLvl_data.KaROSH_nkpr_x, HLvl_data.KaROSH_nkpr_f, KaROSH_nkpr_n);
}
#endif

// коэффициенты синхронизации в ограничителе nст
#ifndef WorkMode
#ifdef unityTest
float Kpnksynchr_nkpr(float nkpr) 
#else
static float Kpnksynchr_nkpr(float nkpr) 
#endif
{
	return lin_spline(nkpr, HLvl_data.Kpnksynchr_nkpr_x, HLvl_data.Kpnksynchr_nkpr_f, Kpnksynchr_nkpr_n);
}
#endif

#ifndef WorkMode
#ifdef unityTest
float Kdnksynchr_nkpr(float nkpr)
#else
static float Kdnksynchr_nkpr(float nkpr) 
#endif 
{
	return lin_spline(nkpr, HLvl_data.Kdnksynchr_nkpr_x, HLvl_data.Kdnksynchr_nkpr_f, Kdnksynchr_nkpr_n);
}
#endif


#ifndef WorkMode
#ifdef unityTest
float KpMkrsynchr_nkpr(float nkpr) 
#else
static float KpMkrsynchr_nkpr(float nkpr) 
#endif  
{
	return lin_spline(nkpr, HLvl_data.KpMkrsynchr_nkpr_x, HLvl_data.KpMkrsynchr_nkpr_f, KpMkrsynchr_nkpr_n);
}
#endif

// коэффициенты ограничителя nк
#ifndef WorkMode
#ifdef unityTest
float Kpnk_nkpr(float nkpr) 
#else
static float Kpnk_nkpr(float nkpr) 
#endif  
{
	return lin_spline(nkpr, HLvl_data.Kpnk_nkpr_x, HLvl_data.Kpnk_nkpr_f, Kpnk_nkpr_n);
}
#endif


#ifndef WorkMode
#ifdef unityTest
float  Kdnk_nkpr(float nkpr) 
#else
static float Kdnk_nkpr(float nkpr) 
#endif  
{
	return lin_spline(nkpr, HLvl_data.Kdnk_nkpr_x, HLvl_data.Kdnk_nkpr_f, Kdnk_nkpr_n);
}
#endif

// коэффициент коррекции программы производной nк
#ifndef WorkMode
#ifdef unityTest
float Korr_dnkdt0_nkpr(float nkpr) 
#else
static float Korr_dnkdt0_nkpr(float nkpr) 
#endif  
{
	return lin_spline(nkpr, HLvl_data.Korr_dnkdt0_nkpr_x, HLvl_data.Korr_dnkdt0_nkpr_f, Korr_dnkdt0_nkpr_n);
}
#endif

// коэффициент Kп ограничителя максимальной nк
#ifndef WorkMode
#ifdef unityTest
float kpmax_deltap(float delta_p) 
#else
static float kpmax_deltap(float delta_p)  
#endif  
{
	return lin_spline(delta_p, kpmax_deltap_x, kpmax_deltap_f, kpmax_deltap_n);
}
#endif

// коэффициент программы максимального расхода топлива
#ifndef WorkMode
#ifdef unityTest
float Kmax_nkpr(float nkpr)
#else
static float Kmax_nkpr(float nkpr)  
#endif  	
{
	return lin_spline(nkpr, HLvl_data.Kmax_nkpr_x, HLvl_data.Kmax_nkpr_f, Kmax_nkpr_n);
}
#endif

// коэффициент программы минимального расхода топлива
#ifndef WorkMode
#ifdef unityTest
float Kmin_nkpr(float nkpr) 
#else
static float Kmin_nkpr(float nkpr)  
#endif  
{	
	return lin_spline(nkpr, HLvl_data.Kmin_nkpr_x, HLvl_data.Kmin_nkpr_f, Kmin_nkpr_n);
}
#endif

// дроссельные характеристики
#ifndef WorkMode
#ifdef unityTest
float Gtpr_nkpr(float nkpr) 
#else
static float Gtpr_nkpr(float nkpr)  
#endif  
{
	return lin_spline(nkpr, HLvl_data.Gtpr_nkpr_x, HLvl_data.Gtpr_nkpr_f, Gtpr_nkpr_n);
}
#endif

#ifndef WorkMode
#ifdef unityTest
float pik_nkpr(float nkpr) 
#else
static float pik_nkpr(float nkpr)   
#endif   
{
	return lin_spline(nkpr, HLvl_data.pik_nkpr_x, HLvl_data.pik_nkpr_f, pik_nkpr_n);
}
#endif

// прямая характеристика ДК
#ifndef WorkMode
#ifdef unityTest
float Gt_Y_F(float Y) 
#else
static float Gt_Y_F(float Y)   
#endif  
{
	return lin_spline(Y, HLvl_data.Gt_Y_x, HLvl_data.Gt_Y_f, Gt_Y_n);
}
#endif

// обратная характеристика ДК
#ifndef WorkMode
#ifdef unityTest
float Y_Gt(float Gt) 
#else
static float Y_Gt(float Gt)   
#endif  
{
	return lin_spline(Gt, HLvl_data.Gt_Y_f, HLvl_data.Gt_Y_x, Gt_Y_n);
}
#endif

#ifndef WorkMode
#ifdef unityTest
float prog_Gt_aRUD(float aRUD) 
#else
static float prog_Gt_aRUD(float aRUD)  
#endif  
// программа регулирования расхода топлива по положению РУД 
{
	return lin_spline(aRUD, HLvl_data.prog_Gt_aRUD_x, HLvl_data.prog_Gt_aRUD_f, prog_Gt_aRUD_n);
}
#endif

// программа ограничения nк по положению РУД
#ifndef WorkMode
#ifdef unityTest
float prog_nk_aRUD(float aRUD, int OND)
#else
static float prog_nk_aRUD(float aRUD, int OND)  
#endif  
{
	return lin_spline(aRUD, HLvl_data.prog_nk_aRUD_x, HLvl_data.prog_nk_aRUD_f, prog_nk_aRUD_n) +
	(OND ? lin_spline(aRUD, HLvl_data.prog_nk_aRUD_x, HLvl_data.dnk_OND,        prog_nk_aRUD_n) : 0);
}
#endif

// программа ограничения nк
#ifndef WorkMode
#ifdef unityTest
float prog_nk(float aRUD, float Pin, float Tin, int MG, int OND, int Stend, int prog_Mkr_off)
#else
static float prog_nk(float aRUD, float Pin, float Tin, int MG, int OND, int Stend, int prog_Mkr_off) 
#endif  
{
	// ограничение максимальной nк
	const float nk_max_ogr = min_float(HLvl_data.prog_nkpr_const*sqrt(Tin/T0),
		OND ? HLvl_data.prog_nk_max_OND_const : HLvl_data.prog_nk_max_const);

	// ограничение на МГ
	const float nk_MG = HLvl_data.nk_MG + (Tin - T0)*kt_mg/100 + (P0 - Pin)*kp_mg/100;
	float nk_max, nk0;

	// МГ также ограничиваем снизу программой минимальной nк
	if (MG)
		 return max_float(nk_MG, min_float(HLvl_data.prog_nk_min_const, nk_min_up_lim));

 	// программа ограничения nк в Полете
	if (prog_Mkr_off)	// отказ или отключение программы ограничения Мкр
	{
		nk0 = OND ? HLvl_data.prog_nk_OND_const : HLvl_data.prog_nk_const;
		nk_max = min_float(nk0 + (Tin - T0)*kt_max/100 + (P0 - Pin)*kpmax_deltap(P0 - Pin)/100, nk_max_ogr);
	}
	else
		nk_max = nk_max_ogr;

	if (!Stend)
		return nk_max;
	else	// на Стенде программа ограничения nк по РУД
		return min_float(max_float(prog_nk_aRUD(aRUD, OND), nk_MG), nk_max);
}
#endif

// программа ограничения производной nк
#ifndef WorkMode
#ifdef unityTest
float prog_dnkdt(int low_dnkdt_PPZ, int TR, float Pin, float nkpr)
#else
static float prog_dnkdt(int low_dnkdt_PPZ, int TR, float Pin, float nkpr)
#endif
{
	// при наличии сигнала low_dnkdt_PPZ домножаем на понижающий коэффициент
	// если low_dnkdt_PPZ отсутствует, то проверяем наличие сигнала TR
	// при наличии TR снижаем программу в два раза
	return lin_spline(nkpr, HLvl_data.prog_dnkdt_nkpr_x, HLvl_data.prog_dnkdt_nkpr_f, prog_dnkdt_nkpr_n)*Pin/P0*
	      (low_dnkdt_PPZ ? HLvl_data.K_dnkdt_PPZ : (TR ? 0.5f : 1));
}
#endif

// программа ограничения Tг
#ifndef WorkMode
#ifdef unityTest
float prog_Tg(int Start, int OND)
#else
static float prog_Tg(int Start, int OND)
#endif	
{
	if (Start)
		return HLvl_data.prog_Tg_Start_const;
	return OND ? HLvl_data.prog_Tg_OND_const : HLvl_data.prog_Tg_const;
}
#endif

// программа ограничения Mкр
#ifndef WorkMode
#ifdef unityTest
float prog_Mkr(int OND) 
#else
static float prog_Mkr(int OND) 
#endif
{
	return OND ? HLvl_data.prog_Mkr_OND_const : HLvl_data.prog_Mkr_const;
}
#endif

// программа ограничения Nст
#ifndef WorkMode
#ifdef unityTest
float prog_Nst(int OND, int TR)
#else
static float prog_Nst(int OND, int TR) 
#endif
{
	if (OND)
		return HLvl_data.prog_Nst_OND_const;
	if (TR)
		return HLvl_data.prog_Nst_TR_const;
	return HLvl_data.prog_Nst_const;
}
#endif

// статическая дроссельная функция
#ifndef WorkMode
#ifdef unityTest
float f_dross(float nkpr)
#else
static float f_dross(float nkpr)
#endif
{
	return Gtpr_nkpr(nkpr) / (pik_nkpr(nkpr) * ((nkpr < nkpr_null) ? nkpr_null : nkpr) * P0);
}
#endif

//---------------------------------------------------------------------------//

//---Прототипы функций приращения расхода топлива по программам управления---//

#ifdef workMode
static float dGt_nst(float nk, float nk_sos, float nst, float nst0, float Mkr, float Mkr_sos, float aROSH, float Pin, float Tin,
                     int Stend,
                     int OS_Gt_sos,
					 int MG_sos,
					 int otkaz_obmena,
                     synchr_type snchr_tp,
                     prog_upr_type prg_tp_sos,
                     output_type * const os);
static float dGt_nk(float nk, float nk0, float Pin, float Tin);
static float dGt_nk_max(float nk, float nk0_max, float Pin, float Tin);
static float dGt_dnkdt(float nk, float dnkdt0, float Pin, float Tin);
static float dGt_Tg(float Tg, float Tg0, float Pin, float Tin);
static float dGt_Mkr(float Mkr, float Mkr0);
static float dGt_nk_min(float nk, float nk_min, float Pin, float Tin);

#endif
static int dGt_nst__first_step = 1;	// флаг первого шага для функции dGt_nst()
static int dGt_nk__first_step = 1;	// флаг первого шага для функции dGt_nk()
static int dGt_nk_max__first_step = 1;	// флаг первого шага для функции dGt_nk_max()
static int dGt_dnkdt__first_step = 1;	// флаг первого шага для функции dGt_dnkdt()
static int dGt_Tg__first_step = 1;	// флаг первого шага для функции dGt_Tg()
static int dGt_nk_min__first_step = 1;	// флаг первого шага для функции dGt_nk_min()

//---------------------------------------------------------------------------//

//-----Определение главной функции управления расходом топлива I_upr_Gt()----//

// Возвращает ток управления (мА) на исполнительный
// механизм агрегата НР-650В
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
	output_type * const os)
{
	// флаг работы ограничителя nст - всегда работает на объекте, может быть отключен только на стенде
	const int ogr_nst_ON = HLvl_data.ogr_nst_ON || !Stend;

	// флаг работы ограничителя Mкр или ограничителя Nст
	const int ogr_Mkr_or_Nst_ON = (HLvl_data.ogr_Mkr_ON || HLvl_data.ogr_Nst_ON) && !Mkr_off && !otkz_s.otkaz_Mkr;

	// флаг работы ограничителя минимальной nк
	const int ogr_nk_min_ON = (HLvl_data.ogr_nk_min_ON && !Start && !MG);

	// коэффициент приведения
	float omega;

	// результирующий ток управления
	float I_upr;

	// вспомогательные переменные для селектора
	float Gt3 = 0, Gt2 = 0, Gt1 = 0;
	prog_upr_type prg_tp3, prg_tp2, prg_tp1;

	// крутящий момент для программы ограничения мощности
	float Mkr0_by_Nst0;

	// результирующий требуемый крутящий момент
	float Mkr0_res;

	// вспомогательная переменная для вывода составляющих тока центра ЗН
	Izn_type Izn_trans;

	// текущее расчётное значение расхода топлива по текущему положению ДК
	os->Gt = Gt_Y_F(Y);

	// обработка температуры на входе в двигатель
	if (otkz_s.otkaz_Tin)	// если зафиксирован отказ
		Tin = T0;	// предполагаем стандартную температуру
	else if (Tin < Tin_min)	// если формально отказа нет, но значение недостоверно мало
		Tin = Tin_min;	// предполагаем минимальную температуру (-60 C)
	else if (Tin > Tin_max) // если формально отказа нет, но значение недостоверно велико
		Tin = Tin_max;	// предполагаем максимальную температуру (+50 C)
	
	if (otkz_s.otkaz_aRUD)
		aRUD = 0;
	// теперь вычисляем коэффициент приведения
	omega = sqrt(Tin / T0);

	// обработка давления на входе в двигатель
	if (Start)
	{	// на запуске
		if (otkz_s.otkaz_Pin || (Pin < Pin_min))	// если зафиксирован отказ или значение недостоверно мало
			Pin = P0;	// предполагаем стандартное давление (для гарантированного запуска)
		else if (Pin > Pin_max)	// если формально отказа нет, но значение недостоверно велико
			Pin = Pin_max;	// предполагаем максимальное давление (для гарантированного запуска)
	}
	else
	{	// двигатель работает
		if (otkz_s.otkaz_Pin || (Pin < Pin_min) || (Pin > Pin_max))	// если зафиксирован отказ или значение недостоверно
			Pin = Pin_min;	// предполагаем минимальное давление (для гарантированно устойчивой работы регуляторов)
	}

	// программа максимального расхода топлива
	if (!otkz_s.otkaz_Pk)
	{
		// обработка давления за компрессором на случай нефиксированного отказа
		if (Pk < Pin)
			Pk = Pin;
		if (Pk > Pk_max)
			Pk = Pk_max;

		// если отказ Pк не зафиксирован - используем расприведение с учётом Pк и nк_пр
		os->Gt_max = Kmax_nkpr(nk / omega) * Pk * nk * f_dross(nk / omega);
	}
	else
		// если отказ Pк зафиксирован - используем расприведение только по nк_пр
		os->Gt_max = Kmax_nkpr(nk / omega) * Pin/P0 * omega * Gtpr_nkpr(nk / omega);

	// программа минимального расхода топлива (используем расприведение только по nк_пр)
	os->Gt_min = Pin/P0 * omega * min_float(Kmin_nkpr(nk / omega)*Gtpr_nkpr(nk / omega), Gtpr_max__for__Gt_min);

	// обработка отказа измерения угла РОШ
	if (otkz_s.otkaz_aROSH)
		aROSH = 0;

	// значения программ ограничения
	os->nst0 = nst0;
	os->nk0     = prog_nk(aRUD, Pin, Tin, MG, OND, Stend,                             0);
	os->nk0_max = prog_nk(aRUD, Pin, Tin,  0, OND,     0, (otkz_s.otkaz_Mkr || Mkr_off));
	os->nk_min = (HLvl_data.prog_nk_min_const < nk_min_up_lim) ? HLvl_data.prog_nk_min_const : nk_min_up_lim;
	os->dnkdt0 = prog_dnkdt(low_dnkdt_PPZ, TR, Pin, nk / omega);
	os->Tg0 = prog_Tg(Start, OND);
	os->Mkr0 = prog_Mkr(OND);
	os->Nst0 = prog_Nst(OND, TR);

	// выходной крутящий момент равен входному
	os->Mkr = Mkr;

	if (background_mode)
	{
		os->prg_tp = prog_upr_OFF;
		os->snchr_ind = 0;

		// при работе в фоновом режиме (когда состояние двигателя не запуск и не работа) обнуляем расходы контуров
		os->Gt0 = os->Gt_nst = os->Gt_nk = os->Gt_dnkdt = os->Gt_Tg = os->Gt_min = os->Gt_max = os->Gt_Mkr_Nst = os->Gt_nk_min = os->Gt_aRUD = 0;
		// и возвращаем нулевое значение тока
		return 0;
	}

	// вычисляем крутящий момент в кгс*м, соответствующий программе ограничения мощности
	Mkr0_by_Nst0 = os->Nst0 * hp_to_W / kgs_to_N / 2 / pifagor_number / nvv0_rps / max_float(nst, nst_null);

	// конечный требуемый момент (для отправки в регулятор)
	Mkr0_res = min_float(os->Mkr0, Mkr0_by_Nst0);

	// если программа Nст отключена и программа Mкр включена - берём значение для ограничителя момента
	if (!HLvl_data.ogr_Nst_ON && HLvl_data.ogr_Mkr_ON)
		Mkr0_res = os->Mkr0;
	// если программа Mкр отключена и программа Nст включена - берём значение для ограничителя мощности
	if (!HLvl_data.ogr_Mkr_ON && HLvl_data.ogr_Nst_ON)
		Mkr0_res = Mkr0_by_Nst0;

	// программа регулирования дроссельного режима
	os->Gt_aRUD = prog_Gt_aRUD(aRUD);

	// расход топлива по программе ограничения nст
	os->Gt_nst = os->Gt + dGt_nst(nk, nk_sos, nst, os->nst0, Mkr, Mkr_sos, aROSH, Pin, Tin, Stend, OS_Gt_sos, MG_sos, otkz_s.otkaz_nst_sos, snchr_tp, prg_tp_sos, os);

	// расход топлива по программе ограничения nк
	os->Gt_nk = os->Gt + dGt_nk(nk, os->nk0, Pin, Tin);

	// расход топлива по программе ограничения dnкdt
	os->Gt_dnkdt = os->Gt + dGt_dnkdt(nk, os->dnkdt0, Pin, Tin);

	// расход топлива по программе ограничения Tг
	os->Gt_Tg = os->Gt + dGt_Tg(Tg, os->Tg0, Pin, Tin);

	// расход топлива по программе ограничения крутящего момента или мощности
	os->Gt_Mkr_Nst = os->Gt + dGt_Mkr(Mkr, Mkr0_res);

	// расход топлива по программе ограничения минимальной nк
	os->Gt_nk_min = os->Gt + dGt_nk_min(nk, os->nk_min, Pin, Tin);

	// расход топлива по программе ограничения максимальной nк
	// необходим для корректной селекции
	os->Gt_nk_max = os->Gt + dGt_nk_max(nk, os->nk0_max, Pin, Tin);

	// на запуске исключаем расход топлива ниже Gt_min для ограничителя температуры
	if (Start)
		os->Gt_Tg = (os->Gt_Tg < os->Gt_min) ? os->Gt_min : os->Gt_Tg;

	// селектирование программ управления
	// Gt0 = min[Gt_nk_max, Gt_Tg, Gt_Mkr_Nst, Gt_max, max{min(Gt_nst, Gt_nk, Gt_dnkdt, Gt_rud), max(Gt_nk_min, Gt_min)}] 

	// максимальная программа минимального ограничения Gt3 = max(Gt_min, Gt_nk_min)
	if (
		(ogr_nk_min_ON) &&
		(os->Gt_nk_min >= os->Gt_min || !HLvl_data.ogr_Gt_min_ON))
	{
		// программа ограничения минимальной nк
		prg_tp3 = ogr_nk_min;
		Gt3 = os->Gt_nk_min;
	}
	else if (
		HLvl_data.ogr_Gt_min_ON)
	{
		// программа ограничения минимального расхода топлива
		prg_tp3 = ogr_Gt_min;
		Gt3 = os->Gt_min;
	}
	else // в случае отключения программ ogr_nk_min и ogr_Gt_min
		prg_tp3 = prog_upr_OFF;

	// Gt2 = min(Gt_nst, Gt_nk, Gt_dnkdt, Gt_aRUD)
	if (
		(ogr_nst_ON) &&
		(os->Gt_nst <= os->Gt_nk    || !HLvl_data.ogr_nk_ON) &&
		(os->Gt_nst <= os->Gt_dnkdt || !HLvl_data.ogr_dnkdt_ON) &&
		(os->Gt_nst <= os->Gt_aRUD  || !HLvl_data.prog_aRUD_ON))
	{
		// программа ограничения nст
		prg_tp2 = ogr_nst;
		Gt2 = os->Gt_nst;
	}
	else if (
		(HLvl_data.ogr_nk_ON) &&
		(os->Gt_nk <= os->Gt_dnkdt || !HLvl_data.ogr_dnkdt_ON) &&
		(os->Gt_nk <= os->Gt_aRUD  || !HLvl_data.prog_aRUD_ON))
	{
		// программа ограничения nк
		prg_tp2 = ogr_nk;
		Gt2 = os->Gt_nk;
	}
	else if (
		(HLvl_data.ogr_dnkdt_ON) &&
		(os->Gt_dnkdt <= os->Gt_aRUD || !HLvl_data.prog_aRUD_ON))
	{
		// программа ограничения dnкdt
		prg_tp2 = ogr_dnkdt;
		Gt2 = os->Gt_dnkdt;
	}
	else if (
		HLvl_data.prog_aRUD_ON)
	{
		// программа регулирования Gт(aРУД)
		prg_tp2 = prog_aRUD;
		Gt2 = os->Gt_aRUD;
	}
	else // в случае отключения программ ogr_nst, ogr_nk, ogr_dnkdt, prog_aRUD
		prg_tp2 = prog_upr_OFF;

	// Gt1 = max(Gt2, Gt3)
	if (
		(prg_tp2 != prog_upr_OFF) &&
		(Gt2 >= Gt3 || prg_tp3 == prog_upr_OFF))
	{
		prg_tp1 = prg_tp2;
		Gt1 = Gt2;
	}
	else if (
		prg_tp3 != prog_upr_OFF)
	{
		prg_tp1 = prg_tp3;
		Gt1 = Gt3;
	}
	else // в случае отключения всех программ для формирования prg_tp3 и prg_tp2
		prg_tp1 = prog_upr_OFF;

	// Gt0 = min(Gt_nk_max, Gt_Tg, Gt_max, Gt_Mkr_Nst, Gt1)
	if (
		(HLvl_data.ogr_nk_ON) &&
		(os->Gt_nk_max <= os->Gt_Tg      || !HLvl_data.ogr_Tg_ON) &&
		(os->Gt_nk_max <= os->Gt_max     || !HLvl_data.ogr_Gt_max_ON) &&
		(os->Gt_nk_max <= os->Gt_Mkr_Nst || !ogr_Mkr_or_Nst_ON) &&
		(os->Gt_nk_max <= Gt1            || prg_tp1 == prog_upr_OFF))
	{
		// программа ограничения максимальной nк
		os->prg_tp = ogr_nk;
		os->Gt0 = os->Gt_nk_max;
	}
	else if (
		(HLvl_data.ogr_Tg_ON) &&
		(os->Gt_Tg <= os->Gt_max     || !HLvl_data.ogr_Gt_max_ON) &&
		(os->Gt_Tg <= os->Gt_Mkr_Nst || !ogr_Mkr_or_Nst_ON) &&
		(os->Gt_Tg <= Gt1            || prg_tp1 == prog_upr_OFF))
	{
		// программа ограничения Tг
		os->prg_tp = ogr_Tg;
		os->Gt0 = os->Gt_Tg;
	}
	else if (
		(HLvl_data.ogr_Gt_max_ON) &&
		(os->Gt_max <= os->Gt_Mkr_Nst || !ogr_Mkr_or_Nst_ON) &&
		(os->Gt_max <= Gt1            || prg_tp1 == prog_upr_OFF))
	{
		// программа ограничения максимального расхода топлива
		os->prg_tp = ogr_Gt_max;
		os->Gt0 = os->Gt_max;
	}
	else if (
		(ogr_Mkr_or_Nst_ON) &&
		(os->Gt_Mkr_Nst <= Gt1 || prg_tp1 == prog_upr_OFF))
	{
		// программа ограничения Mкр или Nст

		// если включены и Mкр и Nст - значит работает программа с меньшим значением крутящего момента
		os->prg_tp = (os->Mkr0 < Mkr0_by_Nst0) ? ogr_Mkr : ogr_Nst;

		// если Nст отключена - значит работает Mкр
		if (!HLvl_data.ogr_Nst_ON)
			os->prg_tp = ogr_Mkr;
		// иначе если Mкр отключена - работает Nст
		if (!HLvl_data.ogr_Mkr_ON)
			os->prg_tp = ogr_Nst;

		os->Gt0 = os->Gt_Mkr_Nst;
	}
	else if (
		prg_tp1 != prog_upr_OFF)
	{
		// программа prg_tp1
		os->prg_tp = prg_tp1;
		os->Gt0 = Gt1;
	}
	else // в случае отключения всех программ
	{
		os->prg_tp = prog_upr_OFF;
		os->Gt0 = 0;
	}

	if (PPZ)	// при ППЗ программа минимального расхода включается в любом случае
	{
		os->prg_tp = ogr_Gt_min;
		os->Gt0 = os->Gt_min;
	}

	if ( // программа розжига КС только при наличии состояния "Запуск"
		(HLvl_data.prog_Gt_Fire_ON) &&
		(!Fire) &&
		(Start))
	{
		// программа расхода топлива розжига КС

		const float K_corr_Pin = a_corr_Fire_Pin*Pin + b_corr_Fire_Pin;

		os->prg_tp = prog_Gt_Fire;

		os->Gt0 =      K_corr_Pin *(HLvl_data.Gt_Fire_H0 + HLvl_data.K_Gt_Fire_H0*(Tin - T0)) +
		          (1 - K_corr_Pin)*(HLvl_data.Gt_Fire_H3 + HLvl_data.K_Gt_Fire_H3*(Tin - T0));
	}

	// оставляем индикатор работы синхронизации только если находимся под управлением регулятора nст
	os->snchr_ind = (os->prg_tp == ogr_nst) ? os->snchr_ind : 0;

	// требуемое положение ДК
	os->Y0 = Y_Gt(os->Gt0);

	// значение тока управления
	I_upr = I_upr_DK(Y, os->Y0, &Izn_trans);

	os->Izn_dtm = Izn_trans.Izn_dtm;
	os->Izn_npr = Izn_trans.Izn_npr;
	os->Izn = Izn_trans.Izn;
	os->Dzn = Izn_trans.Dzn;

	return I_upr;
}
//---------------------------------------------------------------------------//

//--Определения функций приращения расхода топлива по программам управления--//

// регулятор nст
#ifndef WorkMode
#ifdef unityTest
float dGt_nst(float nk, float nk_sos, float nst, float nst0, float Mkr, float Mkr_sos, float aROSH, float Pin, float Tin,
                     int Stend,
                     int OS_Gt_sos,
					 int MG_sos,
					 int otkaz_obmena,
                     synchr_type snchr_tp,
                     prog_upr_type prg_tp_sos,
                     output_type * const os)
#else
static float dGt_nst(float nk, float nk_sos, float nst, float nst0, float Mkr, float Mkr_sos, float aROSH, float Pin, float Tin,
                     int Stend,
                     int OS_Gt_sos,
					 int MG_sos,
					 int otkaz_obmena,
                     synchr_type snchr_tp,
                     prog_upr_type prg_tp_sos,
                     output_type * const os)
#endif
{
	const float nkpr = nk/sqrt(Tin/T0);

	static float nst_last, nst0_last, dnstdt_f;
	static float nk_last, dnkdt_f;
	static float nk_sos_last, dnkdt_sos_f;
	static float aROSH_last, daROSHdt_f;

	float dGt_main, dGt_synchr_Mkr, dGt_synchr_nk;
	float delta_nk, delta_Mkr;
	float dnst0dt;

	// на Стенде берём постоянную стендовую программу nст
	if (Stend)
		nst0 = HLvl_data.prog_nst_Stend;

	if (dGt_nst__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения производных
		dnstdt_f = 0;
		nst_last = nst;
		nst0_last = nst0;

		dnkdt_f = 0;
		nk_last = nk;

		dnkdt_sos_f = 0;
		nk_sos_last = nk_sos;

		daROSHdt_f = 0;
		aROSH_last = aROSH;

		dGt_nst__first_step = 0;	// снимаем флаг первого шага
	}

	// значение фильтрованной производной nст
	dnstdt_f = dnstdt_f + tau / (tau + HLvl_data.Tf_dnstdt)*((nst - nst_last) / tau - dnstdt_f);

	nst_last = nst;	// запоминаем текущее значение nст

	// значение производной программы nст0
	dnst0dt = (nst0 - nst0_last)/tau;

	// ограничиваем dnst0dt на случай релейных перестроек
	if (dnst0dt > dnst0dt_max)
		dnst0dt = dnst0dt_max;
	if (dnst0dt < dnst0dt_min)
		dnst0dt = dnst0dt_min;

	nst0_last = nst0;	// запоминаем текущее значение nст0

	// значение фильтрованной производной nк
	dnkdt_f = dnkdt_f + tau / (tau + HLvl_data.Tf_dnkdt)*((nk - nk_last) / tau - dnkdt_f);

	nk_last = nk;	// запоминаем текущее значение nк

	// значение фильтрованной производной nк соседа
	dnkdt_sos_f = dnkdt_sos_f + tau / (tau + HLvl_data.Tf_dnkdt)*((nk_sos - nk_sos_last) / tau - dnkdt_sos_f);

	nk_sos_last = nk_sos;	// запоминаем текущее значение nк соседа

	// значение фильтрованной производной угла РОШ
	daROSHdt_f = daROSHdt_f + tau / (tau + HLvl_data.Tf_daROSHdt)*((aROSH - aROSH_last) / tau - daROSHdt_f);

	aROSH_last = aROSH;	// запоминаем текущее значение угла РОШ

	// ограничение производной угла РОШ
	if (daROSHdt_f >  daROSHdt_max_abs)
		daROSHdt_f =  daROSHdt_max_abs;
	if (daROSHdt_f < -daROSHdt_max_abs)
		daROSHdt_f = -daROSHdt_max_abs;

	// требуемое приращение расхода от основного регулятора
	dGt_main = scs_in_hr * tau * ( Kpnst_nkpr(nkpr)  * Pin/P0 * (nst0 - nst) +
	                               Kdnst_nkpr(nkpr)  * sqrt(Tin/T0) * (dnstdt_f - dnst0dt) +
	                               KaROSH_nkpr(nkpr) * Pin/P0 * sqrt(Tin/T0) * daROSHdt_f );

	// на Стенде штатно исключаем программу nст за счёт введения порога работы регулятора
	if (Stend && (nst < nst0 - delta_nst0_Stend))
		dGt_main = Gt_Y_F(HLvl_data.Ymax);

	// ограничиваем рассогласование Mкр с соседом
	delta_Mkr = Mkr_sos - Mkr;
	if (delta_Mkr >  delta_Mkr_synchr_ogr)
		delta_Mkr =  delta_Mkr_synchr_ogr;
	if (delta_Mkr < -delta_Mkr_synchr_ogr)
		delta_Mkr = -delta_Mkr_synchr_ogr;

	// требуемое приращение расхода для синхронизации по Mкр
	dGt_synchr_Mkr = scs_in_hr * tau * KpMkrsynchr_nkpr(nkpr) * sqrt(Tin/T0) * delta_Mkr;

	// ограничиваем рассогласование nк с соседом
	delta_nk = nk_sos - nk;
	if (delta_nk >  delta_nk_synchr_ogr)
		delta_nk =  delta_nk_synchr_ogr;
	if (delta_nk < -delta_nk_synchr_ogr)
		delta_nk = -delta_nk_synchr_ogr;

	// требуемое приращение расхода для синхронизации по nк
	dGt_synchr_nk = scs_in_hr * tau * ( Kpnksynchr_nkpr(nkpr) * Pin/P0 * delta_nk +
	                                    Kdnksynchr_nkpr(nkpr) * sqrt(Tin/T0) * (dnkdt_f - dnkdt_sos_f) );

	// условия включения\выключения синхронизации
	// синхронизация выключена, если:
	// (есть обмен и (|сосед не на программе ограничения nст| или |сосед не на основной системе| или |сосед на МГ|)) или
	// (нет обмена и nк_сос < nк_мг + 5%) или
	// (есть сигнал Стенд) или
	// (синхронизация отключена извне)
	if (
		 ( !otkaz_obmena && (prg_tp_sos != ogr_nst || !OS_Gt_sos || MG_sos) ) ||
		 (  otkaz_obmena && nk_sos < HLvl_data.nk_MG + delta_nk_synchr_ogr  ) ||
		 Stend ||
		 snchr_tp == synchr_off
	   )
	{
		// синхронизация отключена
		os->dGt_snchr = 0;
		os->snchr_ind = 0;
	}
	// синхронизация по Mкр включена, если:
	// есть обмен с БАРК соседа и включена синхронизации по Mкр
	else if (!otkaz_obmena && snchr_tp == synchr_Mkr)
	{
		// синхронизация по Mкр
		os->dGt_snchr = dGt_synchr_Mkr;
		os->snchr_ind = 2;
	}
	else
	{
		// синхронизация по nк
		os->dGt_snchr = dGt_synchr_nk;
		os->snchr_ind = 1;
	}

	// возвращаем приращение расхода топлива по программе ограничения nст
	return dGt_main + os->dGt_snchr;
}
#endif
/////////////////////////////////////////

// регулятор nк
#ifndef WorkMode
#ifdef unityTest
float dGt_nk(float nk, float nk0, float Pin, float Tin)
#else
static float dGt_nk(float nk, float nk0, float Pin, float Tin)
#endif
{
	const float nkpr = nk/sqrt(Tin/T0);

	static float nk_last, nk0_last;
	static float dnkdt_f, dnk0dt;

	if (dGt_nk__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения фильтрованных производных
		dnkdt_f = 0;
		nk_last = nk;
		nk0_last = nk0;

		dGt_nk__first_step = 0;	// снимаем флаг первого шага
	}

	// значение производной программы nк0
	dnk0dt = (nk0 - nk0_last)/tau;

	// ограничиваем dnk0dt на случай релейных перестроек
	if (dnk0dt > dnk0dt_max)
		dnk0dt = dnk0dt_max;
	if (dnk0dt < dnk0dt_min)
		dnk0dt = dnk0dt_min;

	nk0_last = nk0;	// запоминаем текущее значение nк0

	// значение фильтрованной производной
	dnkdt_f = dnkdt_f + tau / (tau + HLvl_data.Tf_dnkdt)*((nk - nk_last) / tau - dnkdt_f);

	nk_last = nk;	// запоминаем текущее значение nк

	// возвращаем приращение расхода топлива по программе ограничения nк
	return scs_in_hr * tau * ( Kpnk_nkpr(nkpr) * Pin/P0 * (nk0 - nk) +
	                           Kdnk_nkpr(nkpr) * sqrt(Tin/T0) * (dnkdt_f - dnk0dt) );
}
#endif
/////////////////////////////////////////

// регулятор nк_max
#ifndef WorkMode
#ifdef unityTest
float dGt_nk_max(float nk, float nk0_max, float Pin, float Tin)
#else
static float dGt_nk_max(float nk, float nk0_max, float Pin, float Tin)
#endif
{
	const float nkpr = nk/sqrt(Tin/T0);

	static float nk_last, dnkdt_f;

	if (dGt_nk_max__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения фильтрованных производных
		dnkdt_f = 0;
		nk_last = nk;

		dGt_nk_max__first_step = 0;	// снимаем флаг первого шага
	}

	// значение фильтрованной производной
	dnkdt_f = dnkdt_f + tau / (tau + HLvl_data.Tf_dnkdt)*((nk - nk_last) / tau - dnkdt_f);

	nk_last = nk;	// запоминаем текущее значение nк

	// возвращаем приращение расхода топлива по программе ограничения максимальной nк
	return scs_in_hr * tau * ( Kpnk_nkpr(nkpr) * Pin/P0 * (nk0_max - nk) +
	                           Kdnk_nkpr(nkpr) * sqrt(Tin/T0) * dnkdt_f );
}
#endif
/////////////////////////////////////////

// регулятор производной nк
#ifndef WorkMode
#ifdef unityTest
float dGt_dnkdt(float nk, float dnkdt0, float Pin, float Tin)
#else
static float dGt_dnkdt(float nk, float dnkdt0, float Pin, float Tin)
#endif
{
	const float nkpr = nk/sqrt(Tin/T0);

	static float nk_last, dnkdt_f, dnkdt_f_last;
	float d2nkdt2;

	if (dGt_dnkdt__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения фильтрованных производных
		dnkdt_f = 0;
		nk_last = nk;
		dnkdt_f_last = 0;

		dGt_dnkdt__first_step = 0;	// снимаем флаг первого шага
	}

	// значение фильтрованной производной
	dnkdt_f = dnkdt_f + tau / (tau + HLvl_data.Tf_dnkdt_prog_dnkdt)*((nk - nk_last) / tau - dnkdt_f);

	// значение второй производной
	d2nkdt2 = (dnkdt_f - dnkdt_f_last) / tau;

	nk_last = nk;	// запоминаем текущее значение nк
	dnkdt_f_last = dnkdt_f;	// запоминаем текущее значение производной nк

	// если производная ниже значения delta_dnkdt_Kp*Pin/P0 - то принципиально исключаем регулятор из работы
	if (dnkdt_f < dnkdt0 - HLvl_data.delta_dnkdt_Kp*Pin/P0)
		return Gt_Y_F(HLvl_data.Ymax);

	// возвращаем приращение расхода топлива по программе ограничения проризводной nк
	return scs_in_hr * tau * Pin/P0 *
	       (
	        HLvl_data.Kp_dnkdt * (dnkdt0*Korr_dnkdt0_nkpr(nkpr) - dnkdt_f) *
	        ((1 - bell_func((dnkdt_f - dnkdt0*Korr_dnkdt0_nkpr(nkpr))/HLvl_data.delta_dnkdt_Kp))*HLvl_data.Kp_dnkdt_Gain + 1)
	        +
	        HLvl_data.Kd_dnkdt * d2nkdt2
	       );
}
#endif
/////////////////////////////////////////

// регулятор Tг
float dGt_Tg(float Tg, float Tg0, float Pin, float Tin)
{
	static float Tg_last, dTgdt_f;

	if (dGt_Tg__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения фильтрованных производных
		dTgdt_f = 0;
		Tg_last = Tg;

		dGt_Tg__first_step = 0;	// снимаем флаг первого шага
	}

	// значение фильтрованной производной
	dTgdt_f = dTgdt_f + tau / (tau + HLvl_data.Tf_dTgdt)*((Tg - Tg_last) / tau - dTgdt_f);

	Tg_last = Tg;	// запоминаем текущее значение Tг

	// возвращаем приращение расхода топлива по программе ограничения Tг
	return scs_in_hr * tau * Pin/P0 * sqrt(T0/Tin) *
	       (
	        HLvl_data.Kp_Tg * (Tg0 - Tg) * ((1 - bell_func((Tg0 - Tg)/HLvl_data.delta_Tg_KpKd))*HLvl_data.Kp_Tg_Gain + 1)
	        +
	        HLvl_data.Kd_Tg * dTgdt_f    *  bell_func((Tg0 - Tg)/HLvl_data.delta_Tg_KpKd)
	       );
}
/////////////////////////////////////////

// регулятор Mкр
#ifndef WorkMode
#ifdef unityTest
float dGt_Mkr(float Mkr, float Mkr0)
#else
static float dGt_Mkr(float Mkr, float Mkr0)
#endif
{
	return scs_in_hr * tau * HLvl_data.Kp_Mkr * (Mkr0 - Mkr) *
	        ((1 - bell_func((Mkr0 - Mkr)/HLvl_data.Kp_Mkr_delta))*HLvl_data.Kp_Mkr_Gain + 1);
}
#endif
/////////////////////////////////////////

// регулятор nк_min
#ifndef WorkMode
#ifdef unityTest
float dGt_nk_min(float nk, float nk_min, float Pin, float Tin)
#else
static float dGt_nk_min(float nk, float nk_min, float Pin, float Tin)
#endif
{
	static float nk_last, dnkdt_f;

	if (dGt_nk_min__first_step)
	{
		// на первом шаге
		// обеспечиваем нулевые значения фильтрованных производных
		dnkdt_f = 0;
		nk_last = nk;

		dGt_nk_min__first_step = 0;	// снимаем флаг первого шага
	}

	// значение фильтрованной производной
	dnkdt_f = dnkdt_f + tau / (tau + HLvl_data.Tf_dnkdt)*((nk - nk_last) / tau - dnkdt_f);

	nk_last = nk;	// запоминаем текущее значение nк

	// если nк выше (prog_nk_min_const + delta_nk_min_off) - то принципиально исключаем регулятор из работы
	if (nk > (nk_min + HLvl_data.delta_nk_min_off))
		return -Gt_Y_F(HLvl_data.Ymax);

	// возвращаем приращение расхода топлива по программе ограничения минимального nк
	return scs_in_hr * tau * ( HLvl_data.Kpnk_min * Pin/P0 * (nk_min - nk) +
	                           HLvl_data.Kdnk_min * sqrt(Tin/T0) * dnkdt_f );
}
#endif
//---------------------------------------------------------------------------//

// Определение функции включения флагов первого шага функций
// управления расходом топлива
void I_upr_Gt__first_step_flags_on(void)
{
	dGt_nst__first_step = 1;
	dGt_nk__first_step = 1;
	dGt_nk_max__first_step = 1;
	dGt_dnkdt__first_step = 1;
	dGt_Tg__first_step = 1;
	dGt_nk_min__first_step = 1;

	NR650_DK_upr__first_step_flags_on();
}
