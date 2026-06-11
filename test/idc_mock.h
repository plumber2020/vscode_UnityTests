/**
 * @file idc_mock.h
 * @brief Mock-Функция тестирования функций обмена с ИДК
 * 
 */
#ifndef	_IDC_MOCK_H_
#define	_IDC_MOCK_H_


#ifndef ENGINE_MODEL_CPP_
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010/app/idc/idc.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010/app/idc/commio.h"
#else
  #include "vikm468332010/app/idc/idc.h"
  #include "vikm468332010/app/idc/commio.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


///////////////////////////////////////////////////////////////////////////////
/** 
 * Mock-Функции при тестирования функций обмена с ИДК
 * ----------------------------------------------------------------------------
 * Номер требования	  Mock-функция                  Тестирование согласно ПТНУ
 * ----------------------------------------------------------------------------
 * ПТНУ292            BitIoRewind                             ПТНУ293
 * ПТНУ292            PackBlock                               ПТНУ294
 * ПТНУ292            BitOutFlush                             ПТНУ299
 * ПТНУ292            xmt_block                               ПТНУ301
 * ----------------------------------------------------------------------------
 */
///////////////////////////////////////////////////////////////////////////////


#ifdef TESTING_UNITY
#define BitIoRewind         mock_BitIoRewind     
#define PackBlock           mock_PackBlock       
#define BitOutFlush         mock_BitOutFlush     
#define xmt_block           mock_xmt_block       
#endif

void BitIoRewind ( void );
void PackBlock (void *b, MONSTR_t *Desc);
void BitOutFlush ( void );
bool xmt_block(void *data, uint16_t data_size);


#endif // _IDC_MOCK_H_
