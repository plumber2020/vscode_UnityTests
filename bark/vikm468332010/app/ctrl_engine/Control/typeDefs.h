//
// TYPEDRFS.H - файл объявлениz типов и макросов
//
#ifndef _TYPEDEFS_H_
#define _TYPEDEFS_H_

//#include <stdint.h>
//  описание типов
typedef signed char         int8;
typedef unsigned char       uint8;
typedef signed short int    int16;
typedef unsigned short int  uint16;
typedef signed int          int32;
typedef unsigned int        uint32;

//typedef enum
//{
//  false = 0,
//  true = 1
//} bool;

#ifndef  __bool_true_false_are_defined
#define  __bool_true_false_are_defined      1
#define  bool             _Bool
#define  true             1
#define  false            0
#endif

///////////////////////////////////////////////////////////////////////////////

#pragma push
#pragma pack(1)
typedef struct { float k; float c; } T_Fkc ;
#pragma pop

///////////////////////////////////////////////////////////////////////////////

#define  INVALID_ANALOG_VALUE    (int16)0x7FFF    //  Значение параметра при отказе
#define  INVALID_ANALOG_VALUE_F  (float)0x7FFF    //  Значение параметра при отказе
#define  MAX_POSITIVE_NUMBER     (int16)0x7FFF    //  максимальное положительное


///////////////////////////////////////////////////////////////////////////////
//  Масштабы представления в БАРКе физических величин 

#define TIME_SCALE        40    //  Масштаб времени, с
#define FREQ_SCALE        100   //  Масштаб частоты, %
#define TEMP_SCALE        10    //  Масштаб температур ,°С
#define ANGLE_SCALE16     16    //  Масштаб угловых величин ,°
#define ANGLE_SCALE       64    //  Масштаб угловых величин ,°
#define ANGLE100_SCALE    100   //  Масштаб угловых величин (для тех кто в масштабе 100),°
#define VIBR_SCALE        100   //  Масштаб вибраций, мм/с
#define PRESS_SCALE       1000  //  Масштаб давления, ат
#define PRESSPT_SCALE     100   //  Масштаб давления, ат
#define MOMENT_SCALE      100   //  Масштаб крутящего момента кгс•м
#define POWER_SCALE       1     //  Масштаб мощности, л.с.
#define VOLUME_SCALE      10    //  Масштаб объема, л
#define FUEL_SCALE        10    //  Масштаб расхода топлива кг/ч
#define PERCENT_SCALE     100   //  Масштаб управляющего тока в процентах
#define AMPER_SCALE       100   //  Масштаб тока в амперах
#define DERIV_SCALE       1000  //  Масштаб ускорений ротора ТК

//  Преобразование тиков в часы, минуты и секунды
//#define  _sec_(x)    (uint16)((x)/TIME_SCALE)
#define  _hour_(tick)     (uint16)((tick)/(3600L*TIME_SCALE))
#define  _min_(tick)      (uint16)(((tick)%(3600L*TIME_SCALE))/(60*TIME_SCALE))
#define  _fulmin_(tick)   (uint16)((tick)/(60*TIME_SCALE))
#define  _sec_(tick)      (uint16)((((tick)%(3600L*TIME_SCALE))%(60*TIME_SCALE))/TIME_SCALE)
#define  _fulsec_(tick)   (uint16)((tick)/TIME_SCALE)

//  Макросы перевода физических величин в переменные БАРКа

#define _time_(x)         (uint16)((x)*TIME_SCALE)
#define _longtime_(x)     (uint32)((x)*(uint32)(TIME_SCALE))
#define _freq_(x)         (int16)((x)*FREQ_SCALE)
#define _freqFloat_(x)    (0.01*(x))
#define _temp_(x)         (int16)((x)*TEMP_SCALE)
#define _tempFloat_(x)    (0.1*(x))
#define _angle_(x)        (int16)((x)*ANGLE_SCALE)
#define _floatangle_(x)   (float)((x)*ANGLE_SCALE)
#define _fuel_(x)         (int16)((x)*FUEL_SCALE)
#define _fuelFloat_(x)    (0.1*(x))
#define _press_(x)        (int16)((x)*PRESS_SCALE)
#define _pressFloat_(x)   (0.001*(x))
#define  _pressPt_(x)     (int16)((x)*PRESSPT_SCALE)
#define _power_(x)        (int16)((x)*POWER_SCALE)
#define _percent_(x)      (int16)((x)*PERCENT_SCALE)
#define _amper_(x)        (int16)((x)*AMPER_SCALE)
#define _moment_(x)       (int16)((x)*MOMENT_SCALE)
#define _vibr_(x)         (int16)((x)*VIBR_SCALE)

#define _angle100_(x)     (int16)((x)*ANGLE100_SCALE)

typedef int16 FREQUENCY;  // типы для: частоты вращения в % (*100)
typedef int16 ANGLE;      //           угла в градусах      (*16)
typedef int16 TEMP;       //           температуры в градусах (*10)
typedef int16 VOLUME;     //           объема в литрах 
typedef int16 VIBRATION;  //           вибрации в мм/с      (*100)
typedef int16 DENSITY;    //           плотности в кг/л     (*1000)
typedef int16 PRESSURE;   //           давления кгс/кв.см   (*1000)
typedef int16 PRESS10;    //           давление кгс/кв.см   (*100)
typedef int16 POWER;      //           мощности в л.с.
typedef int16 MOMENT;     //           кр. момента в кгс*м  (*10)
typedef int16 CONSUMP;    //      расход топлива в кг/час (*10)
typedef uint16 TIME;      // время в 1/40 долях (0,025) секунды

//расход топлива
#define SCALE_CONSUMP     10
#define _consump_(x)      (x)
#define _consump10_(x)    ((x)*10)
#define _consumpFloat_(x) (0.1*(x))

///////////////////////////////////////////////////////////////////////////////



#endif //_TYPEDEFS_H_
