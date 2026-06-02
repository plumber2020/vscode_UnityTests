/*!
*file commio.h
*brief упаковка данных для передачи по RS
*/

#ifndef _COMMIO_H_
#define _COMMIO_H_

#include "../../../common/common.h"

//--------------------------------------------------------------------------
// общая для всех часть
//--------------------------------------------------------------------------

// 
// описание формата выходного пакета данных
//  mix1  typedef unsigned short MONSTR_t;
typedef uint32_t      MONSTR_t;


// бит 15 1 число со знаком 
// бит 14 адрес в след слове 
// бит 13 битовое поле 0..4 число бит 5..8 номер первого бита 
// биты 0..4 число значащих бит в слове 
#define _monstr_S     0x80000000  //  число со знаком
#define _monstr_A     0x40000000  //  адрес числа в следующем слове
#define _monstr_B     0x20000000  //  
#define _monstr_E     0xffffffff


// Макросы для описания формата упакованных данных

#define UW(n)         n                           //  n битов без знака
#define SW(n)         _monstr_S+n                 // n битов со знаком
#define UA(n,a)       _monstr_A+n, ((uint32_t)a)  //  адрес n битов без знака
#define SA(n,a)       _monstr_S+_monstr_A+n, ((uint32_t)a)  //  адрес n битов со знаком
#define BF(n,k)       _monstr_B+64*k+n            // битовое поле: n битов предыдущего числа начиная с k-того 
#define END_LIST      _monstr_E                   // конец данных 

void BitIoRewind ( void );                        // re-init  buffers
void Put8bit (uint32_t date, int32_t bits);       // send up to 8 bits
void Put16bit (uint16_t date, int16_t bits);      // send up to 16 bits
void Put32bit (uint32_t data, int32_t bits);      // send up to 32 bits
void BitOutFlush ( void );                        // fill tail of last output byte w/ zeroes
void PackBlock (void *b, MONSTR_t *Desc);
void mosnst_init_data(MONSTR_t *buf);

//--------------------------------------------------------------------------
// часть, зависясящая от проекта 
//--------------------------------------------------------------------------
/*  mix1
// имена для seriout1.c
#define pMonStru1() ((void*) &OUT_KPA)
#define pMonMask1() ((void*) &monstr1)
#define pMonStru2() ((void*) &CON_KPA)
#define pMonMask2() ((void*) &monstr2)
#define pMonStru3() ((void*) &SIG_KPA)
#define pMonMask3() ((void*) &monstr3)
//  #include "BUFKPA.H"
extern struct output_KPA OUT_KPA;
extern struct signal_KPA SIG_KPA;
extern struct control_KPA CON_KPA;
*/
extern const MONSTR_t monstr1[], monstr2[], monstr3[]; 
extern uint8_t  bitoutbuf[512];  // простой буфер передатчика

extern volatile uint16_t  bitoutlen; // длина данных (пакета) в простом буфере передатчика
#endif
