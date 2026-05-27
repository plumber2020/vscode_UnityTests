#ifndef _TABVAL_H_
#define _TABVAL_H_

#include  "typedefs.h"

#define TABLE_SIZE(table) (sizeof(table)/sizeof(table[0]))

#pragma push
#pragma pack(1)
typedef struct
{
  int16 x;    // значение аргумента
  int16 y;    // значение функции
} 
XY_PAIR;
#pragma pop

typedef struct
{
  long y;
  int h[2];
} 
filtadc_t;

typedef XY_PAIR XY_TABLE[];

/* Вариант без упора */
int TableVal(int v, void *TP, int s);

/* Вариант с упором */
int TableFun(int v, void *TP, int s);
// int16 FiltAdc(int x, filtadc_t *a, int fc );

#endif
