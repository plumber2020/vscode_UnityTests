//
//  variables.h - EXTERN описания глобальных переменных
//
#ifndef _VARIABLES_H_
#define _VARIABLES_H_

//#include "../VK650_control/I_upr_Gt.h"
//#include "../../../../common/typedefs.h"

#include "typeDefs.h"
#include "maindefs.h"
// #include "narabotka.h"    //  для <tpNARAB  NARAB>
// #include "param.h"
// #include "paramtest.h"

#include "tabval.h"

//  величины по к-рым ведется управление двигателем
#pragma push
#pragma pack(1)
typedef struct
{
  int16  Nst,      //  по 2-м каналам Nст и 2-м каналам Nвв
      Nst_dat,    //  только по 2-м каналам Nст
      Ntk,      //  по 2-м своим каналам и Ntk3 из EXTERNAL
      Nnv,      //  по 1-у своему каналу и Nnv2 из EXTERNAL
      Nvv,      //  по 2-м своим каналам
      Nstr,
      Tg,        //  по 2-м своим каналам и Tg3  из EXTERNAL
      Tair,  //T5    //  по 1-у своему каналу и 2-м (Tair2 и Tair3) из EXTERNAL
      Tm_in,  //T2
      Tm_out,//7P NOT        
      Tfuel,  //T4
      Tcj,
      Pk,  // по 2 каналам P7,P8
//      Pt1, //
      Pair,  //P9    //  по 1-у своему каналу и 2-м (Pair2 и Pair3) из EXTERNAL
      Pm_in, 
      Pmf, //P2
      Pfuel, //Pт нр Р6
//      Pt2, 
//      Pikm,
      Lrud,
      Lnak,      //  по 2-м своим каналам
      Ldk,      //  по 2-м своим каналам
//      Lnv,      //  по 1-у своему каналу и Lnv2 из EXTERNAL
      Lskr1,    //  по 1-му каналу
      Lskr2,    //  по 2-му каналу
      Lskr,      //  по 2-м своим каналам
      DeltaP,  
      Lrosh,
      Lrosh_MU616, //положение датчика РОШ МУ-616
      X1tk,
      X1st;
//      Y3tk,
//      Y3st;
    //  параметры соседнего БАРК
  int16  Ntk_sos,    //  по 1-у своему каналу и Ntk_sos2 из EXTERNAL
      Tg_sos,      //  по 1-у своему каналу и Tg2_sos из EXTERNAL
      Nst_sos,
      Nvv_sos,
      Lrud_sos,
      Pk_sos,
//      Pok_sos,//7P NOT
      Ne_sos,
      Ne_max_sos,
      Mkr_sos;


  int16  bsk_speed,
      bsk_high,
      bsk_time;





  bool  MSKZ,
      ZAP_SOS,
      OST,
      START,
      CONS,// 7P NO
      RS_On,
      OSGt_On_sos,
            MSKZ_sos, // 7P 
//      POS_On,
//      SKV_On,
      TR_On,
      Nst_103,
      MG_On,
//      IN8, //Pt1_max,// 7P NO
//      Nvs_max,// 7P NO
      Vm_min,
      Contr1,
      Contr2,
//      Scobs1,
//      Scobs2,
      Nst_Up_2,
      Nst_Down_2,
      dPtf_max,
      CoolSpin, 
      RPM_Off,
      Synchron_Nk,
//      GDU,
      Nst_Up_1,
      Nst_Down_1,
      STEND,
      RIGHT,
      AZST_Control,
      AZST_Return,      
      Nst_Up,
      Nst_Down;
  bool  MG_sos,      
      TR_sos,    //  готовность соседя к ТР
//      SKV_bsk,
//      POS_bsk,
//      SHO_bsk,
//      PZU_bsk,
//      ShO_r,
      SHO_working; //ШО по которому работает все в БАРК (если ШО от БСК достоверно то берем от БСК, если нет то ШО расчетное)
//      POS_On_working; //рабочее ПОС вкл.: если стенд или нет приема от борта, то берем +27В, иначе берем от ARINC
      

}  tpINPUTS;
#pragma pop


//  параметры из INPUTS, которые пишутся во флэш
//#pragma push
//#pragma pack(1)
//typedef struct
//{
//  uint16  Nst,      //  по 2-м каналам Nст
//      Ntk,      //  по 2-м своим каналам и Ntk3 из EXTERNAL
//      Ntk_sos,  //  Ntk соседнего двигателя
//      Nnv,      //  по 1-у своему каналу и Nnv2 из EXTERNAL
//      Nvv;      //  по 2-м своим каналам
//  
//  int16 Tg1,      //  по 2-м своим каналам
//      Tg2,      //  от соседнего БАРК
//      Tair,      //T5    //  по 1-у своему каналу и 2-м (Tair2 и Tair3) из EXTERNAL
//      Tm_out;        
//      
//  uint16 Pair,  //P9    //  по 1-у своему каналу и 2-м (Pair2 и Pair3) из EXTERNAL
//      Pm_in,
//      Pk,
//      Pmf, //P2
//      Pfuel;
//  
//  int16 Lrud,
//  Gfuel,
//  Ldk;
//      
//  uint16 X1tk,
//      X1st,
//      Y3tk,
//      Y3st;

//}  tpINPUTS_FLASH;
//#pragma pop

#pragma push
#pragma pack(2)//4
typedef struct
{
      //  Аналоговые
              //  ( масштаб FREQ_SCALE = 100 )
  int16  Ntk_pr,      //  приведенная частота вращения ротора ТК (%)
      Ntk_prog,    //  программная частота вращения ротора ТК (%)
//  mix020      Ntk_MG,      //  частота вращения ротора ТК на режиме МГ (%)
      Ntk_max,    //  максимальная частота вращения ротора ТК (%)
      Ntk_pr_max,    //  максимальная приведенная частота вращения ротора ТК (%)
      //Ntk_min,    //  минимальная частота вращения ротора ТК (%)
      //Ntk_min_raw,    //  минимальная частота вращения ротора ТК (%) расчетная (без учета перестройки для ППЗ)      
      //Ntk_prev,    //  частота вращения ротора ТК на предыдущем шаге (%)
      //Ntk_req,    //  требуемая частота вращения ротора ТК (%)
      //Ntk_req_prev,  //  предыдущее значение требуемой частоты вращения ротора ТК (%)
      //Ntk_vzl,
      //Ntk_srednee,  //  
      //Ntk_F,
  
      dNtk;      //  производная частоты вращения ротора ТК "(%/c)
      //dNtk_srednee,  //  ~ 0.7dNtksred + 0.3 dNtk
      //dNtk_sos, //  производная частоты вращения ротора соседнего ТК "(%/c)
      //dNtk_max,    //  максимальная производная частоты вращения ротора ТК (%/c)
      //dNtk_req,    //  требуемая производная Nтк (%/c)
      //dNtk_req_prev;  //  предыдущее значение требуемой производной Nтк (%/c)
//      delta_Ntk;    //  Nтк - Nтк_сос (для синхронизации ) 

              //  ( масштаб FREQ_SCALE = 100 )
  int16  //Nst_max_sup,  //  sup максимальной частоты вращения ротора CТ (%)
      //Nst_max_inf,  //  inf максимальной частоты вращения ротора CТ (%)
      //Nst_prev,    //  предыдущее значение частоты вращения ротора СТ (%)
      //Nst_F,    //  осредненное значение частоты вращения ротора СТ (%) используемое в управлении
      //dNst,      //  производная частоты вращения ротора СТ (%/с)
      //dNst_srednee,
      Nst_prog_sup,  //  sup программной частоты вращения ротора CТ (%)
      Nst_prog_inf,  //  inf программной частоты вращения ротора CТ (%)
      Nst_prog,    //  программное значение частоты вращения ротора СТ (%)
      Nst_max,    //  максимальное значение частоты вращения ротора CТ (%)
      Porog_Nst_TR; // текущий порог отключения ТР
//      dNe_TR;        //дельтя Ne для ТР

              //  ( масштаб MOMENT_SCALE = 100 )
  int16  Mkr,      //  крутящий момента (кгс.м)
      //Mkr_prev,    //  предыдущее значение крутящего момента
      //dMkr,      //  производная Мкр
      //Mkr_4_r,
      Mkr_max;    //  максимальный крутящий момента (кгс.м)
      
      
            
              //  ( масштаб POWER_SCALE = 1 )
  int16  Ne,        //  мощность на валу, л.с.
      //Ne_max,      //  максимальная мощность на валу винта, л.с. 
//      Ne_OMP,
      //Ne_rasp,    // располагаемая мощность
//      Ne_r_MP,
//      Ne_r_Vz,
//      Ne_r_30,
//      Ne_r_2,
      Ne_4_r;
//      Ne_kosv_param ;

//              //  (  масштаб PRESS_SCALE =1000 )
//  int16  Pfuel_izb,    //  избыточное давление топлива
//      Pm_in_izb,    //  избыточное давление масла на входе в двигатель
//      Pm_in_izb_min,  //  минимальное избыточное давление масла на входе в двигатель
//      Pm_in_izb_max,  //  максимальное избыточное давление масла на входе в двигатель
//      Ppos_min;    //   минимальное давление в ПОС

              //  (  масштаб TEMP_SCALE =10 )    
  int16  //dTm_max,    //  максимальное рассогласование температуры масла на входе и выходе из двигателя
      Tg_max,      //  максимальная температура газов
//      Tg_sint_prev,  //  синтезированная температура газов (предыдущая)
//      dTg_sint,    //  производная Тг синт
//      Tg_kosv,
      Tg_prev,  //температура газов (предыдущая)
      dTg;
//      Tg_sint;    //  синтезированная температура газов
//  float  Ntkmin_Integr;    //  интегратор NtkMin

              //  (масштаб FUEL_SCALE=10)
  int16  //Greq,      //  требуемый расход топлива 
//      Gmin,      //  минимальный расход топлива
//      Gmax,      //  максимальный расход топлива 
//      Gmax1,      //  максимальный расход топлива ( таблица ) 
      Gfuel;      //  текущий расход топлива
      //Gt_kosv,    
      //Gfuel_dldt, //текущий раход топлива по показаниям датчика  положения ДИ
      //Gfuel_prev,
      //dGfuel;
//  float  G_Integr;    //  интегратор ПИД-регулятора Gтреб

//              //  (масштаб AMPER_SCALE=100)
//  int16  Idk_req,    //  требуемый ток для ДК 
////      Idk_mA_req,    //  требуемый ток для ДК (мА)
//      Inak_req;    //  требуемый ток для НАК 
////      Inak_mA_req;  //  требуемый ток для НАК (мА)
////      Inak_Integr; //интегратор регулятора НАК
  float  Idk_mA_req; 

  
//  int16  Kontur;      //  контур управления расходом топлива
  int16 CoolSpin_Ready; //5ВДД - 0- "ГотХП" готов,  1-"НеготХП МСКЗ", 2-"НеготХП ЭСК", 3-"НеготХП nтк", 4-"НеготХП РС", 5-"НеготХП К04"
  int16 Zapusk_Ready; //5ВДД -  0- "ГотЗап" готов,  1-"НеготЗап МСКЗ", 2-"НеготЗап ЭСК", 3-"НеготЗап nтк", 4-"НеготЗап РС", 5-"НеготЗап К04", 6- "НеготЗап И23(ОЭСК)", 7-"НеготЗап И25(ОЗаж)", 8-"НеготЗап нет МГ", 9-"НеготЗап Неисп", 10-"НеготЗап К03"
  //Дискретные    
  bool  EnableRPM;    // "Разрешение РПМ"  
  bool  IsRight;      // "Правый" определяется один раз при инициализации
  //float  K_Gfuel;    //  коррекция для дозатора из-за неравномерности Gт = f(Lдк)
  bool  IsInvertSHO;     // Признак необходимости инвертирования сигнала ШО
  bool  IsRazr_AVRR;     // Признак разрешения работы циклограммы АВРР
  bool  IsRazr_PPZ;     // Признак разрешения работы циклограммы ППЗ
  bool IsRazr_H31;    // Признак разрешения диагностики помпажа
  bool IsRazr_dtg_PPZ;  // Признак разрешения использования производной по tг в Н31 и ППЗ
  bool  IsK01_ifK44_Off;      // Признак отключения К01 по К44 (Неупр ДК)
  bool  IsIgnoreBHD;      // Признак игнорировать отсутствие БХД
  bool  IsStend; // Стенд по команде от ИДК
  bool  DR_2BARK_sos; //ДР для соседнего БАРК
  bool  IsMkr_srednii; //Признак по которому Мкр = (Мкр1 + Мкр)/2;
  bool Ready_To_TR;    //gotovnost k TR
  bool TR_was_blocked;    //byla blokirovka TR gpo provalu vinta
  float  k_Gt_Tfuel;
//  float  sqrt_Tair;    //  корень квадратный из tг

  int16  Mkr1;      //  крутящий момент 1-й канал (кгс.м)
  int16  Mkr2;      //  крутящий момент 2-й канал (кгс.м)
  int16  Ne1;      //  мощность на валу 1-й канал (л.с.)
  int16  Ne2;      //  мощность на валу 2-й канал (л.с.)
  
int16 freq_DR; //обороты, при которых выдается "ДР"

int8 Flags_Conn_BARK_sos_ch1; //Флаги CAN БАРК сос канал 1
int8 Flags_Conn_BARK_sos_ch2; //Флаги CAN БАРК сос канал 2
     
bool  fPPZ;   //флаг для снижения расхода на ППЗ  
bool  f_Test_ARINC_1_OK;   //флаг uspechnoi proverki kanala 1 ARINC   
bool  f_Test_ARINC_2_OK;   //флаг uspechnoi proverki kanala 2 ARINC
bool  f_Test_CAN_1_OK;   //флаг uspechnoi proverki vneshnego kanala 1 CAN   
bool  f_Test_CAN_2_OK;   //флаг uspechnoi proverki vneshnego kanala 2 CAN 
bool  f_Is_BHD_Connect;   //флаг nalichiya svyazi s BHD
int16 TimeAVRR;  //время работы АВРР и ЗАЖ
int16 Gt_start_UpLim,  //лимиты для Gt на запуске
      Gt_start_DownLim;
bool  ConsIsOver, //флаг окончания консервации      
      EmgStop; //флаг останова при включении питания 
//float I_prog,     //новый регулятор
//    Idk_new;
//int16 /*time_reg,*/   //время, через которое выключает регулятор при расхождении
//      Ntk_lim_reg,  //предел расхождения Нтк и Нтк прог для нового регулятора
//      delta_Ntk,  //расхождение между Нтк и Нтк прог
//      dNtk1,      //Производная по энному каналу Нтк
//      dn_AZTK,    //Значение ограничения производной Нтк
//      Gt0_ASR;  //Точка Жт0 для АСР
//      I_zn_begin; //Iзн начальный
      
//      dNst_new,   //Производная Нст
//      dNst_filt,
//      dAZST,        //Значение ограничения производной Нст
//      
//      dNst_new2,   //Производная Нст
//      dNst_filt2,
//      dAZST2;        //Значение ограничения производной Нст
      
//      dNst_newN,   //Производная Нст
//      dAZSTN;        //Значение ограничения производной Нст

//float dNst_smooth;  //Коэф. сглаживания для фильтра     
//float DK_bias; //Смещение ДК, чтобы учесть повешанный резистор
//int16 Ntk_zn;  //Нтк, после которого включается счет Iзн

//float dntk_protect, k_AZTK;  //Для dАЗТК
//bool  dAZTK_on, //вкл АЗТК по производной 
//      dAZST_on; //вкл АЗСТ по производной 
//bool  tg_on; //вкл регулятор тг
//float ntk_pr_fl;

int16 Ntk_2KF_max,
      Ntk_2KF_min; //Ntk включения 2 контура
//float duty_2KF; //Период 1 сигнала "2КФ откл"
//float non_duty_2KF; //Период 0 сигнала "2КФ откл"

float SecKF_t1_35mA; //Период выдачи максимального тока(расхода) в период заполнения второго коллектора
float SecKF_t2_Ign;  //Период выдачи зажигания в период заполнения второго коллектора
float Req_curr;     //Ток, который даем с открытием контура
//int16 num_of_cycles_2F;  //Кол-во циклов вкл/выкла 2КФ
float dk_treb; //пересчет из Жт треб в ДК треб
float /*test,*/
//      DK_conv,
      DKProg_conv;
float  Gfuel_f;
int   is_kind;
int16 O03_time;
bool IsCrossCtrlNtk;    //Признак разрешения использования фунции перекрестного контроля для каналов nтк
bool IsCrossCtrlNst;    //Признак разрешения использования фунции перекрестного контроля для каналов nст
//bool   _2KF_ON;
//----------------------65GG---------------------------------  
// FREQUENCY Npmgust,      //Nк уставки(Lруд) (по таблице Б4)
//          NcRez,        //Nк программное(Lруд,Pвх,Tвх) (Б4,Б5, Б6)
////      Nst_max,    //  Nст макс по Б10
//          NcBase,       //Значение Nк для определения "Двигатель работает"
////          NcompReduced, //Nк приведенная
//          NcompRedMean, //Сглаженное значение Nк прив
//        Nc_max,    //Максимальное значение Nк 
//         NcRed_max;  //Максимальное значение Nк прив 
        
 int16  Gtreb,      // требуемый расход топлива
        GT_pr;      // предельный расход топлива, кг/час *10 
        //G_Stat;     //статический расход топлива 
 int16 Gt_min;      //минимальный расход топлива
 int16 Ldi_MM;  //Положение ДИ по мат модели
//----------------------65GG---------------------------------  
}  tpDEFVAL;
#pragma pop

/*  mix20
typedef struct
{
// СТАРЫЕ НАЗВАНИЯ
  int16
      Ntk_sos,
      Nnv_sos,
      Ntk,
      Mkr_sos,    //  при отказа по Nвв д.б. INVALID_ANALOG_VALUE
      Pk_sos,
      Pair_bsk,
      Tair_bsk,
      Tg_sos,

// НОВЫЕ НАЗВАНИЯ
Ntk_sos2,  //  ARINC
Nnv2,    //  ARINC
Ntk3,    //  ARINC
Pair2,    //  БСК
Pair3,    //  ARINC
Tair2,    //  БСК
Tair3,    //  ARINC
Tg3;    //  ARINC
//
  int16  DS;
}  tpEXTERN;

extern tpEXTERN    EXTERN;
*/

//  данные получаемые по ARINC от БАРК сос и БСК
//  (при отказе данных от соседнего БАРК значение д.б. INVALID_ANALOG_VALUE)
#pragma push
#pragma pack(1)//4
typedef struct
{
  int16 Ntk,              // от соседнего БАРК
    Ntk_priv,            // от соседнего БАРК
    Ntk_sos,            // от соседнего БАРК
    Nnv,              // от соседнего БАРК
    Nvv,              // от соседнего БАРК
    Nst,              // от соседнего БАРК
    Mkr_sos,            // от соседнего БАРК
    Ne_sos,              // от соседнего БАРК
    Tg,                // от соседнего БАРК
//    Tg_sos,              // от соседнего БАРК
    Tair_bark,            // от соседнего БАРК
    Nst_prog_sos,          // Программа СТ соседнего БАРКа
    Pair_bark,            // от соседнего БАРК
    Pk_sos,              // от соседнего БАРК
    
//      tR_L_sos,  // Наработка Редуктора от соседа младшая
//      tR_H_sos,  // и старшая часть в секундах
//      tR2_L_sos,  // Наработка Редуктора от соседа младшая
//      tR2_H_sos,  // и старшая часть в секундах

    bsk_Tmout,            // от БСК
    bsk_Pm_in,            // от БСК

    bsk_Toil_out[2],        // от БСК Т масла на выходе [лев, пр]
    bsk_Poil_in[2],          // от БСК P масла на входе [лев, пр]
    bsk_Tair,            // от БСК
//    bsk_Pair,            // от БСК
//    bsk_Vpol,            // от БСК горизонтальная скорость полета
//      bsk_Habc,            // от БСК высота над поверхностью земли
    bsk_DS,              //  от БСК слово сигнальных сообщений
    bsk_DS_LineState[2],      // от БСК слово состояния линии связи
    bsk_DS_BSKState,        // от БСК слово исправности
//    bsk_DS_ControlWord1,      // от БСК контрольное слово 1
//    bsk_DS_ControlWord2,      // от БСК контрольное слово 2
    bsk_counter[2],
    Lnv,              // от соседнего БАРК
    Lrud_sos,             // от соседнего БАРК
    Gt_sos,
    t_fuel_in_sos;          // t_fuel_in от соседнего БАРК

  int16 speed_bsk,
    bsk_speed,
    bsk_high,  
    high_bsk;
  uint16  data_bsk,          // в формате ДДК
    bsk_time,
    time_bsk;            // в формате ДДК

  int16 DS_sos,
    DS_bsk;
  // Дискретные    
  bool CKB_bsk,            // CKB включен
    POS_bsk,            // ПОС включен
    Stend_bsk,            // Стенд включен
    GEAR_bsk,             // ШО включен
    TR_left,            // TR left
    Ready_To_TR_sos,/*TR_right,*/            // TR right
    Right_sos,            // Right_sos
    Os_Gt_sos,
    ESK_sos,
    Otkaz_BARK_sos,
    NEISP_sos,
    MG_sos,
    PPZ_sos,
    AVRR_sos,
    Pogasanie_KS_sos,
    Razr_OND_sos,
    Left_TR_right_sos,
    Left_TR_left_sos,
    Right_TR_right_sos,
    Right_TR_left_sos,
    Ogr_MAX_sos,
    Ogr_MIN_sos,
    EW_sos,
    Is_Fly_sos;
  // bool  AVRR;      // "ABPP"
  uint8 prog_upr_sos;
} tpEXTERNAL;
#pragma pop

extern tpEXTERNAL EXTERNAL;

#pragma push
#pragma pack(2)//4
typedef struct
{
  int16
      Ntk,
      Ntk_sos,
      Ntk_pr,
      Nst,
      Nst_dat,
      Nnv,
      Nvv,
      Nstr,
      Pk,
      Pair,
      Pm_in,
      Pmf,
      Pfuel,
      Tg,
      Tair,
      Tm_in,
      Tm_out,
      Tfuel,
      Tcj,
      Lrud,
      DeltaP,
      Lnv,
      Ldk,
      Lskr,
      Lrosh;
//      Tair_bsk,
//      Pair_bsk,
//      Tair_sos,
//      Pair_sos,
//      vibrY3;
}  tpvalid;    //  валидность собственных датчиков
#pragma pop


//#pragma push
//#pragma pack(1)
//typedef struct
//{
//  int16
//      Ntk,
//      Ntk_sos,    
//      Nst,
//      Pk,
//      Gt,
//      Pair,
//      Tg,
//      Tair,
//      Lrud,
//      Lnv,
//      Ne,
//      Lnak;
//}  tpval_Mod;    
//#pragma pop

//extern tpval_Mod    val_Mod;

// Достоверность вычисляемых переменных
#pragma push
#pragma pack(1)
typedef struct
{int16
      ShO_r,
      Ne,
      BB;  
}  tpDopFault;
#pragma pop

#pragma push
#pragma pack(1)
typedef struct
{
  uint8  vers[4];
  uint16  nBlock;
  uint32  id; 
    unsigned char name_ver[4];
   unsigned char number[10];
}  tpVersionInfo;
#pragma pop
/*
typedef struct VersionInfo_tag
 {
  unsigned char name[4];
  int16         time;
  int32         id; 
  unsigned char name_ver[4];
  unsigned char namber[10];
 }VersionInfo;
*/
//#pragma push
//#pragma pack(1)
//typedef struct 
//{
//  int16
//    Tair,    //  частота вращения ротора компрессора, 1-й канал
//    Tfuel,    //  частота вращения ротора свободной турбины,1 -й канал
//    Tm_in,    //  частота вращения несущего винта (НВ)
//    Tm_out,  //  частота вращения ротора компрессора соседнего двигателя,
//    T_DTV,    //  температура газов перед СТ, 1-й канал
//    Tcj,    //  внутренняя температура блока
//    Lnv,
//    Lnak,
//    Lnv_from_Lrud,
//    DeltaP;
//  
//  bool StatePPZ;
//}  tpForKPA;
//#pragma pop

// Признак Синхронизации 
//typedef enum
//{
//  _Sync_No_  =  0,    //  Нет синхронизации
//  _Sync_Tg_  =  0x0001,    //  Синхронизация по Тг 
//  _Sync_Mkr_  =  0x0002,    //  Синхронизация по Mкр
//  _Sync_Ntk_  =  0x0004    //  Синхронизация по Ntk 
//}  enSynchron;

//extern enSynchron Synchron;



/*
typedef struct
{
  int16
      //dTm_max,
      //Nst_Nnv,
      //Ntk_Tair,
      //Pfuel_izb;
      Pm_in_izb;
}  tpf_valid;
*/

//extern tpForKPA A_ForKPA;
//extern tpINPUTS_FLASH INPUTS_FLASH; //параметры из INPUTS, которые пишутся во флэш

//extern synchr_type synchr;


extern tpINPUTS    INPUTS;
extern tpDEFVAL    DEFVAL;
extern tpvalid    valid;
extern tpDopFault DopFault;
//extern tpf_valid  f_valid;
//extern tpKPA    KPA;

extern tpVersionInfo  IDmake;
//extern uint16 Cpu1PMOVer;
//extern uint16 Cpu2PMOVer;

//extern tpfnvalid  fnvalid;

extern uint16
      EngState, EngStateNext ;    //  состояние двигателя и БАРК

      
extern enEngineWork    EngineWork;    //  флаг двигатель работает
extern int16      EngineWork_sos;

//extern enVRWork    VR29Work;    //  флаг главный редуктор ВР-29 работает
//extern enVRWork    UR28Work[];    //  флаг левый(0)/правый(1) редуктор УР-28 работает

//      FlyMode;    //  полетные режимы

extern uint32
      NumberTick;    //  текущий тик (=0.025 с)
//      NumTick4KPA;  //  тик для вывода в КПА

extern bool
      RS_Gt,      //  флаг отказа основной системы Gt
//      RS_NAK,      //  флаг отказа основной системы NAK
//7p      goodIM,        //  исправность ИМ по сигналу Контр1 (1 - исправны, 0 - нет)
//      Fault_DK,    //  Отказ управления топливом (Ldk и ИМ Gt)
//      Fault_NAK,    //  Отказ управления НАК (Lnak и ИМ НАК)
      DisableControl;  //  запрет контроля ГДК
//      faultCAN;  //  Отказ обмена по CAN с CPU2
//      RightOut;    //  управление от ИДК (true)


extern enFLASHstate
      FLASHstate;    //  состояние флеш (отказ СНП, изменение СНП) бывшее DefaultFLASH (FailureFLASH)

extern enEngineMode
      EngineMode;    //  режим работы двигателя (включая полетные)
extern uint16 
        KPA_EngineMode;    //  режим работы двигателя (включая полетные) для КПА

      //  состояния для определения Nст макс
typedef enum
{
  _mode_MG    = 0,  //  ожидание, запуск, МГ
//  _mode_RLN,        //  Руление
  _mode_FLY,        //  Полет
//  _mode_toRLN,      //  переход на Руление
  _mode_toFLY      //  переход в Полет
} enMode_Nst_max;

extern enMode_Nst_max    mode_Nst_max;  //  для расчета Nст макс на запуске, МГ и ПОЛЕТ и переходах между ними

//  Признаки режимов
typedef enum
{
  _MG_    = 0x0000,    //  ожидание, запуск, МГ
  _RLN_    = 0x0001,    //  руление
  _FLY_    = 0x0002    //  полет
}  enMgRlnFly;

extern enMgRlnFly  MgRlnFly;  //  режимы Мг, Руление, Полет

//-----------------65GG-----------------------------
// вспомогательная структура для заполнения X из М
#pragma push
#pragma pack(1)
typedef struct typeTable_tag
  {
    int16 arg;  // входной табличный параметр
    int16 val;  // выходной табличный параметр
    int32 koeff;  // коэффициент 
  } typeTable;  
#pragma pop


//#pragma push
//#pragma pack(1)
typedef struct
{
  uint32  t_COMMON;    // общая наработка двигателя, тик                         0
  uint32  t_COMMON_ONLY_MIN;
  
  uint32  t_RPM2_5;    // общее время наработки на режиме РПМ 2.5, тик            1

  uint32  t_RPM30;    // общая наработка на режиме РПМ-30, тик                   2

  uint32  t_VZL;      // общее время работы на взлетном режиме, тик              3
  uint32  t_VZL_ONLY_MIN;
  
  uint32  t_MP;      // общее время работы на режиме МП, тик                      4
  uint32  t_MP_ONLY_MIN;
  uint32  t_ONDMP;      // общее время работы на режиме МП, тик   пока резерв    5

  uint32  t_BARK;      // общее время нахождения БАРК под питанием, тик          6
  
  uint32 n_BARK;      // наработка БАРК, тик                                    7
  
  uint32 t_RUNOUT; // время выбега                                              8
  
  uint32 t_START; // время запуска                                              9
  
  uint32 t_REGIM; // наработка на режиме                                        10
  
  uint32  n_OnBARK;    // количество включений БАРК                              11
  
  uint32  n_CYCLE;    // количество циклов работы (циклическая наработка)        12
//  uint8  t_START[20];  // последние 20 времен запуска, сек
//  uint8  t_RUNOUT[20];  // последние 20 времен выбега ротора ТК, сек

  uint32  n_RPM2_5;    // количество выходов на режим РПМ-2.5                    13
  uint32  n_RPM30;    // количество выходов на режим РПМ-30                      14
  uint32  n_ONDMP;    // количество выходов на режим ОНД МП                      15
  uint32  n_START;    // количество циклов запуска                              16
  uint32  n_RES;

  

//  uint16  addrTrend;    // новый адрес записи точки тренда
//  uint32  t_LAST_TREND;  // время последней записи тренда (наработка)

}  tpNARAB;
//#pragma pop
extern tpNARAB    NARAB;
//-------------------------------------------------------------------------
// структура настроечных параметров для функции управления расходом топлива
//#pragma push
//#pragma pack(1)
//typedef struct fuelcontrol
//   {

//   typeTable B2_1[TABLE_SIZE(M.x9.Pr6.Ncpr6)];//Прил.Б2 (Штатный режим)
//   typeTable B2_2[TABLE_SIZE(M.x9.Pr6.Ncpr6)];//Прил.Б2 (После ППЗ)
//   typeTable B3[TABLE_SIZE(M.x9.Pr7.Ncpr7)];  //Прил.Б3 (Ограничен. G_max)
//   typeTable B4[TABLE_SIZE(M.x9.Pr12.Lrud12)];//Прил.Б4 (nтк(Lруд))
//   typeTable B5[TABLE_SIZE(M.x9.PrB5.LrudB5)];//Прил.Б5 (kt(Lруд))
//   typeTable B6[TABLE_SIZE(M.x9.PrB6.LrudB6)];//Прил.Б6 (kp(Lруд))
//   typeTable B7[TABLE_SIZE(M.x9.PrB7.LrudB7)];//Прил.Б7 (nтк_max(Lруд))
//   typeTable B8[TABLE_SIZE(M.x9.B8.Lrud_B8)]; //Прил.Б8 (tг_max(Lруд))      
////   typeTable B9[TABLE_SIZE(M.x9.B9.U_B9)];   //Прил.Б9 (Gfuel(Lдк))
////   typeTable B10[TABLE_SIZE(M.x9.B10.Lrud_B10)];   //Прил.Б10 (Nст max(Lруд))
//  
///*
//      FREQUENCY  Ncpr6[6];     // реперные точки Пкпр Приложение 6 
//      int32      NcPin6_1[6];  // реперные точки Пк/Рвх  Приложение 6  
//      int32      NcPin6_2[6];  // реперные точки Пк/Рвх  Приложение 6 
//      int32      Beta6_1[5];   // 
//      int32      Beta6_2[5];   //

//      FREQUENCY  Ncpr7[7];     // реперные точки Пкпр Приложение 7
//      int32      GT7[7];       // реперные точки К Приложение 7
//      int32      Beta7[6];     //


//      ANGLE      Lrud12[4];   // реперные точки положения РУД Приложение 12  
//      FREQUENCY  Ncrez12[4];// реперные точки Пк рез Приложение 12
//      int32      Beta12[3];
//    


//      ANGLE      Lrud_B8[4];  // реперные точки положения РУД Графика Б8
//      TEMP       Tg_B8[4];    // реперные точки Tгаза_макс. Графика Б8
//      int32      Beta_B8[3];

//      int16      Gt_B9[7];       // реперные точки График Б9
//      int16      U_B9[7]; 
//      int32      Beta_B9[6];

//*/
//      TIME       ToutAPZ;      // время переходного режима после АПЗ
//      int16      ddNc_min,
//                 ddNc_max,
//                 G_fuel_START, // требуемый расход топлива на запуске, кг/час*10
//                 G_fuel_APZ;   // требуемый расход топлива при АПЗ,  - " -
//      MOMENT     Mkr_max;      // максимальный крутящий момент 
//      int16      Ifuel_Max,    // максимальный положительный ток, мА*100
//                 Ifuel_Min;    // максимальный отрицательный ток, мА*100
//// коэффициенты для вычисления расхода топлива по положению дозирующего крана
//      int32      Ldk1;
//      int16      Ldk2;
//      int32      Fuel_K1,      // множитель для 1 предсказателя дозатора
//                 Fuel_K2;      // множитель для 2 предсказателя дозатора
//      int32      Ku_di;        // дифференциальный коэффициент усиления
//// коэффициенты для вычисления управления расходом топлива
//      int16      Nk_Int_Min,
//                 Nk_Int_Max;
//      FREQUENCY  Nkpr_Max;
//      int16      dNc_Lo1,
//                 dNc_Lo2,
//                 Gt_Min;
//// коэффициенты ПИД-регулятора
//      int16      Ntk_K1,
//                 Ntk_K1_min,
//                 Ntk_K1_max,
//                 Ntk_K2,
//                 Ntk_K2_min,
//                 Ntk_K2_max,
//                 Ntk_K3,
//                 Ntk_K3_min,
//                 Ntk_K3_max,
//         Nst_k1,    //  2007
//         Nst_k2,    //  2007
//                 T_k1,
//                 T_k1_min,
//                 T_k1_max,
//                 T_k2,
//                 T_k3,
//                 T_k4;
//} fuelcontrol;
//#pragma pop

//
// структура дополнительных настроек входов CPU2
/*
#pragma push
#pragma pack(1)
typedef struct in_tune
        {
           int16 K;   // дополнительный коэффициент усиления (2**13)
           int16 S;   // смещение в канале
           int16 A;   // параметр сглаживания  (2**13)
        } in_tune;
#pragma pop
      */  
//        
//typedef struct in_CPU2
//        {
//           in_tune Tcj,
//                   Vib1,
//                   Vib2,
//                   Vib3,
//                   Vib4,
//                   Vib5;
//         } in_CPU2;
//              
// структура коэффициентов для расчета объемного и весового расхода топлива
        /*
#pragma push
#pragma pack(1)        
typedef struct fuelconsumption
        {
           int16 F[10],
                 A[10],
                 B[10],
                 C[10],
                 D[10],
                 K1[10],
                 K2[10],
                 Lt,
                 Gf;
        } fuelconsumption;
#pragma pop
        */
//        
//#pragma push
//#pragma pack(1)
//typedef struct data_flash
//  {
//      start_value X3;
//       controlnak X8;
//       fuelcontrol X9;
////       in_CPU2  inTune_CPU2;
////       fuelconsumption QT;
//  } data_flash;
//#pragma pop
 
  extern struct data_flash X;
//-----------------65GG-----------------------------

#endif
