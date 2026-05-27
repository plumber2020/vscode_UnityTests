#ifndef _VARIABLES_H_
#define _VARIABLES_H_

#include "typeDefs.h"
#include "mainDefs.h"


////////////////////////////////////////////////////////////////////////////////////////
// INPUTS
//  величины по к-рым ведется управление двигателем
#pragma push
#pragma pack(1)
typedef struct
{
  int16  
        Nst,        //  по 2-м каналам Nст и 2-м каналам Nвв
        Nst_dat,    //  только по 2-м каналам Nст
        Ntk,        //  по 2-м своим каналам и Ntk3 из EXTERNAL
        Nnv,        //  по 1-у своему каналу и Nnv2 из EXTERNAL
        Nvv,        //  по 2-м своим каналам
        Nstr,
        Tg,         //  по 2-м своим каналам и Tg3  из EXTERNAL
        Tair,       //T5    //  по 1-у своему каналу и 2-м (Tair2 и Tair3) из EXTERNAL
        Tm_in,      //T2
        Tm_out,     //7P NOT        
        Tfuel,      //T4
        Tcj,
        Pk,         // по 2 каналам P7,P8
//      Pt1,        //
        Pair,       //P9    //  по 1-у своему каналу и 2-м (Pair2 и Pair3) из EXTERNAL
        Pm_in, 
        Pmf,        //P2
        Pfuel,      //Pт нр Р6
//      Pt2, 
//      Pikm,
        Lrud,
        Lnak,       //  по 2-м своим каналам
        Ldk,        //  по 2-м своим каналам
//      Lnv,        //  по 1-у своему каналу и Lnv2 из EXTERNAL
        Lskr1,      //  по 1-му каналу
        Lskr2,      //  по 2-му каналу
        Lskr,       //  по 2-м своим каналам
        DeltaP,  
        Lrosh,
        Lrosh_MU616, //положение датчика РОШ МУ-616
        X1tk,
        X1st;
//      Y3tk,
//      Y3st;

  //  параметры соседнего БАРК
  int16  Ntk_sos,   //  по 1-у своему каналу и Ntk_sos2 из EXTERNAL
        Tg_sos,     //  по 1-у своему каналу и Tg2_sos из EXTERNAL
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
        SHO_working;    //ШО по которому работает все в БАРК (если ШО от БСК достоверно то берем от БСК, если нет то ШО расчетное)
//      POS_On_working; //рабочее ПОС вкл.: если стенд или нет приема от борта, то берем +27В, иначе берем от ARINC
}  
tpINPUTS;
#pragma pop

///////////////////////////////////////////////////////////////////////////////
// DEFVAL

#pragma push
#pragma pack(2)//4
typedef struct
{
//  Аналоговые
//  ( масштаб FREQ_SCALE = 100 )
  int16 Ntk_pr,           //  приведенная частота вращения ротора ТК (%)
        Ntk_prog,         //  программная частота вращения ротора ТК (%)
//      Ntk_MG,           //  частота вращения ротора ТК на режиме МГ (%)
        Ntk_max,          //  максимальная частота вращения ротора ТК (%)
        Ntk_pr_max,       //  максимальная приведенная частота вращения ротора ТК (%)
//      Ntk_min,          //  минимальная частота вращения ротора ТК (%)
//      Ntk_min_raw,      //  минимальная частота вращения ротора ТК (%) расчетная (без учета перестройки для ППЗ)      
//      Ntk_prev,         //  частота вращения ротора ТК на предыдущем шаге (%)
//      Ntk_req,          //  требуемая частота вращения ротора ТК (%)
//      Ntk_req_prev,     //  предыдущее значение требуемой частоты вращения ротора ТК (%)
//      Ntk_vzl,
//      Ntk_srednee,      //  
//      Ntk_F,
  
        dNtk;             //  производная частоты вращения ротора ТК "(%/c)
//      dNtk_srednee,     //  ~ 0.7dNtksred + 0.3 dNtk
//      dNtk_sos,         //  производная частоты вращения ротора соседнего ТК "(%/c)
//      dNtk_max,         //  максимальная производная частоты вращения ротора ТК (%/c)
//      dNtk_req,         //  требуемая производная Nтк (%/c)
//      dNtk_req_prev;    //  предыдущее значение требуемой производной Nтк (%/c)
//      delta_Ntk;        //  Nтк - Nтк_сос (для синхронизации ) 

  //  ( масштаб FREQ_SCALE = 100 )
  int16  //Nst_max_sup,   //  sup максимальной частоты вращения ротора CТ (%)
//      Nst_max_inf,      //  inf максимальной частоты вращения ротора CТ (%)
//      Nst_prev,         //  предыдущее значение частоты вращения ротора СТ (%)
//      Nst_F,            //  осредненное значение частоты вращения ротора СТ (%) используемое в управлении
//      dNst,             //  производная частоты вращения ротора СТ (%/с)
//      dNst_srednee,
        Nst_prog_sup,     //  sup программной частоты вращения ротора CТ (%)
        Nst_prog_inf,     //  inf программной частоты вращения ротора CТ (%)
        Nst_prog,         //  программное значение частоты вращения ротора СТ (%)
        Nst_max,          //  максимальное значение частоты вращения ротора CТ (%)
        Porog_Nst_TR;     // текущий порог отключения ТР
//      dNe_TR;           // дельтя Ne для ТР

  //  ( масштаб MOMENT_SCALE = 100 )
  int16 Mkr,              //  крутящий момента (кгс.м)
//      Mkr_prev,         //  предыдущее значение крутящего момента
//      dMkr,             //  производная Мкр
//      Mkr_4_r,
        Mkr_max;          //  максимальный крутящий момента (кгс.м)
            
  //  ( масштаб POWER_SCALE = 1 )
  int16 Ne,               //  мощность на валу, л.с.
//      Ne_max,           //  максимальная мощность на валу винта, л.с. 
//      Ne_OMP,
//      Ne_rasp,          // располагаемая мощность
//      Ne_r_MP,
//      Ne_r_Vz,
//      Ne_r_30,
//      Ne_r_2,
        Ne_4_r;
//      Ne_kosv_param ;

// ( масштаб PRESS_SCALE =1000 )
//int16 Pfuel_izb,        //  избыточное давление топлива
//      Pm_in_izb,        //  избыточное давление масла на входе в двигатель
//      Pm_in_izb_min,    //  минимальное избыточное давление масла на входе в двигатель
//      Pm_in_izb_max,    //  максимальное избыточное давление масла на входе в двигатель
//      Ppos_min;         //   минимальное давление в ПОС

  //  (  масштаб TEMP_SCALE =10 )    
  int16  //dTm_max,       //  максимальное рассогласование температуры масла на входе и выходе из двигателя
        Tg_max,           //  максимальная температура газов
//      Tg_sint_prev,     //  синтезированная температура газов (предыдущая)
//      dTg_sint,         //  производная Тг синт
//      Tg_kosv,
        Tg_prev,          //температура газов (предыдущая)
        dTg;
//      Tg_sint;          //  синтезированная температура газов

  //float  Ntkmin_Integr; //  интегратор NtkMin

// (масштаб FUEL_SCALE=10)
  int16 
//      Greq,             //  требуемый расход топлива 
//      Gmin,             //  минимальный расход топлива
//      Gmax,             //  максимальный расход топлива 
//      Gmax1,            //  максимальный расход топлива ( таблица ) 
        Gfuel;            //  текущий расход топлива
//      Gt_kosv,    
//      Gfuel_dldt,       //текущий раход топлива по показаниям датчика  положения ДИ
//      Gfuel_prev,
//      dGfuel;

// float G_Integr;        // интегратор ПИД-регулятора Gтреб

//  (масштаб AMPER_SCALE=100)
//int16 Idk_req,          // требуемый ток для ДК 
//      Idk_mA_req,       // требуемый ток для ДК (мА)
//      Inak_req;         // требуемый ток для НАК 
//      Inak_mA_req;      // требуемый ток для НАК (мА)
//      Inak_Integr;      // интегратор регулятора НАК
  float  Idk_mA_req; 

  
//  int16  Kontur;        //  контур управления расходом топлива
  int16 CoolSpin_Ready;   //5ВДД - 0- "ГотХП" готов,  1-"НеготХП МСКЗ", 2-"НеготХП ЭСК", 3-"НеготХП nтк", 4-"НеготХП РС", 5-"НеготХП К04"
  int16 Zapusk_Ready;     //5ВДД -  0- "ГотЗап" готов,  1-"НеготЗап МСКЗ", 2-"НеготЗап ЭСК", 3-"НеготЗап nтк", 4-"НеготЗап РС", 5-"НеготЗап К04", 6- "НеготЗап И23(ОЭСК)", 7-"НеготЗап И25(ОЗаж)", 8-"НеготЗап нет МГ", 9-"НеготЗап Неисп", 10-"НеготЗап К03"
  //Дискретные    
  bool  EnableRPM;        // "Разрешение РПМ"  
  bool  IsRight;          // "Правый" определяется один раз при инициализации
  //float  K_Gfuel;       //  коррекция для дозатора из-за неравномерности Gт = f(Lдк)
  bool  IsInvertSHO;      // Признак необходимости инвертирования сигнала ШО
  bool  IsRazr_AVRR;      // Признак разрешения работы циклограммы АВРР
  bool  IsRazr_PPZ;       // Признак разрешения работы циклограммы ППЗ
  bool  IsRazr_H31;       // Признак разрешения диагностики помпажа
  bool  IsRazr_dtg_PPZ;   // Признак разрешения использования производной по tг в Н31 и ППЗ
  bool  IsK01_ifK44_Off;  // Признак отключения К01 по К44 (Неупр ДК)
  bool  IsIgnoreBHD;      // Признак игнорировать отсутствие БХД
  bool  IsStend;          // Стенд по команде от ИДК
  bool  DR_2BARK_sos;     //ДР для соседнего БАРК
  bool  IsMkr_srednii;    //Признак по которому Мкр = (Мкр1 + Мкр)/2;
  bool  Ready_To_TR;      //gotovnost k TR
  bool  TR_was_blocked;   //byla blokirovka TR gpo provalu vinta
  float k_Gt_Tfuel;
//  float  sqrt_Tair;     //  корень квадратный из tг

  int16  Mkr1;            //  крутящий момент 1-й канал (кгс.м)
  int16  Mkr2;            //  крутящий момент 2-й канал (кгс.м)
  int16  Ne1;             //  мощность на валу 1-й канал (л.с.)
  int16  Ne2;             //  мощность на валу 2-й канал (л.с.)
  
  int16 freq_DR; //обороты, при которых выдается "ДР"

  int8 Flags_Conn_BARK_sos_ch1; //Флаги CAN БАРК сос канал 1
  int8 Flags_Conn_BARK_sos_ch2; //Флаги CAN БАРК сос канал 2
      
  bool  fPPZ;               //флаг для снижения расхода на ППЗ  
  bool  f_Test_ARINC_1_OK;  //флаг uspechnoi proverki kanala 1 ARINC   
  bool  f_Test_ARINC_2_OK;  //флаг uspechnoi proverki kanala 2 ARINC
  bool  f_Test_CAN_1_OK;    //флаг uspechnoi proverki vneshnego kanala 1 CAN   
  bool  f_Test_CAN_2_OK;    //флаг uspechnoi proverki vneshnego kanala 2 CAN 
  bool  f_Is_BHD_Connect;   //флаг nalichiya svyazi s BHD
  int16 TimeAVRR;           //время работы АВРР и ЗАЖ
  int16 Gt_start_UpLim,     //лимиты для Gt на запуске
        Gt_start_DownLim;
  bool  ConsIsOver,         //флаг окончания консервации      
        EmgStop;            //флаг останова при включении питания 

  int16 Ntk_2KF_max,
        Ntk_2KF_min;        //Ntk включения 2 контура
  //float duty_2KF;         //Период 1 сигнала "2КФ откл"
  //float non_duty_2KF;     //Период 0 сигнала "2КФ откл"

  float SecKF_t1_35mA;      //Период выдачи максимального тока(расхода) в период заполнения второго коллектора
  float SecKF_t2_Ign;       //Период выдачи зажигания в период заполнения второго коллектора
  float Req_curr;           //Ток, который даем с открытием контура
  //int16 num_of_cycles_2F; //Кол-во циклов вкл/выкла 2КФ
  float dk_treb;            //пересчет из Жт треб в ДК треб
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
// FREQUENCY Npmgust,     //Nк уставки(Lруд) (по таблице Б4)
//          NcRez,        //Nк программное(Lруд,Pвх,Tвх) (Б4,Б5, Б6)
////        Nst_max,      //  Nст макс по Б10
//          NcBase,       //Значение Nк для определения "Двигатель работает"
////        NcompReduced, //Nк приведенная
//          NcompRedMean, //Сглаженное значение Nк прив
//          Nc_max,       //Максимальное значение Nк 
//          NcRed_max;    //Максимальное значение Nк прив 
        
  int16  Gtreb,           // требуемый расход топлива
        GT_pr;            // предельный расход топлива, кг/час *10 
        //G_Stat;         //статический расход топлива 
  int16 Gt_min;           //минимальный расход топлива
  int16 Ldi_MM;           //Положение ДИ по мат модели
//----------------------65GG---------------------------------  
}  
tpDEFVAL;
#pragma pop

///////////////////////////////////////////////////////////////////////////////
// EXTERNAL

//  данные получаемые по ARINC от БАРК сос и БСК
//  (при отказе данных от соседнего БАРК значение д.б. INVALID_ANALOG_VALUE)
#pragma push
#pragma pack(1)//4
typedef struct
{
  int16 Ntk,              // от соседнего БАРК
        Ntk_priv,         // от соседнего БАРК
        Ntk_sos,          // от соседнего БАРК
        Nnv,              // от соседнего БАРК
        Nvv,              // от соседнего БАРК
        Nst,              // от соседнего БАРК
        Mkr_sos,          // от соседнего БАРК
        Ne_sos,           // от соседнего БАРК
        Tg,               // от соседнего БАРК
//      Tg_sos,           // от соседнего БАРК
        Tair_bark,        // от соседнего БАРК
        Nst_prog_sos,     // Программа СТ соседнего БАРКа
        Pair_bark,        // от соседнего БАРК
        Pk_sos,           // от соседнего БАРК
    
//      tR_L_sos,  // Наработка Редуктора от соседа младшая
//      tR_H_sos,  // и старшая часть в секундах
//      tR2_L_sos,  // Наработка Редуктора от соседа младшая
//      tR2_H_sos,  // и старшая часть в секундах

        bsk_Tmout,          // от БСК
        bsk_Pm_in,          // от БСК

        bsk_Toil_out[2],    // от БСК Т масла на выходе [лев, пр]
        bsk_Poil_in[2],     // от БСК P масла на входе [лев, пр]
        bsk_Tair,           // от БСК
//      bsk_Pair,           // от БСК
//      bsk_Vpol,           // от БСК горизонтальная скорость полета
//      bsk_Habc,           // от БСК высота над поверхностью земли
        bsk_DS,             //  от БСК слово сигнальных сообщений
        bsk_DS_LineState[2],// от БСК слово состояния линии связи
        bsk_DS_BSKState,    // от БСК слово исправности
//      bsk_DS_ControlWord1,// от БСК контрольное слово 1
//      bsk_DS_ControlWord2,// от БСК контрольное слово 2
        bsk_counter[2],
        Lnv,                // от соседнего БАРК
        Lrud_sos,           // от соседнего БАРК
        Gt_sos,
        t_fuel_in_sos;      // t_fuel_in от соседнего БАРК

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
  bool CKB_bsk,             // CKB включен
        POS_bsk,            // ПОС включен
        Stend_bsk,          // Стенд включен
        GEAR_bsk,           // ШО включен
        TR_left,            // TR left
        Ready_To_TR_sos,    // TR right
        Right_sos,          // Right_sos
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

//bool  AVRR;               // "ABPP"
  uint8 prog_upr_sos;

} 
tpEXTERNAL;
#pragma pop

extern tpEXTERNAL EXTERNAL;

///////////////////////////////////////////////////////////////////////////////
//VALID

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
} 
tpvalid;    //  валидность собственных датчиков
#pragma pop

///////////////////////////////////////////////////////////////////////////////
//EXTERNAL

extern tpINPUTS INPUTS;
extern tpDEFVAL DEFVAL;
extern tpvalid  valid;

extern uint16
    EngState, 
    EngStateNext ;      //  состояние двигателя и БАРК

      
extern enEngineWork    
    EngineWork;         //  флаг двигатель работает

extern int16      
    EngineWork_sos;

extern uint32
    NumberTick;         // текущий тик (=0.025 с)

extern bool
    RS_Gt,              // флаг отказа основной системы Gt
    DisableControl;     // запрет контроля ГДК

extern enEngineMode
    EngineMode;         // режим работы двигателя (включая полетные)



#endif  //_VARIAABLES_H_
