/*!
*@file uart.c
*@brief Файл реализации функций драйвера UART микроконтроллера
*/
#if(0)
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "mcu_clk.h"
#include "dma.h"

#include "uart.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/
/*!
*@var bool DMA_free
*@brief Флаг завершения передачи очередного блока данных через UART при помощи DMA
*/
bool DMA_free = true;

/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/
/*!
*@var extern DMA_CtrlDataTypeDef DMA_ControlTable
*@brief Управляющих данных DMA
*/
extern DMA_CtrlDataTypeDef DMA_ControlTable[DMA_Channels_Number * (1 + DMA_AlternateData)];

/*------------------------------------------------------------------------------
        Внешние функции (ассемблерные)
-------------------------------------------------------------------------------*/
/*!
*@fn extern void* mem_cpy(void *to, void *from, uint16_t size)
*@brief Функция копирования памяти
*Реализована в модуле mdr32_mem.s на ассемблере
*/
extern void* mem_cpy(void *to, void *from, uint16_t size);

/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/
/*!
*@var static DMA_ChannelInitTypeDef DMA_InitStr
*@brief Структура для настройки канала DMA
*/
static DMA_ChannelInitTypeDef DMA_InitStr;
/*!
*@var static DMA_CtrlDataInitTypeDef DMA_PriCtrlStr
*@brief Структура для настройки данных DMA
*/
static DMA_CtrlDataInitTypeDef DMA_PriCtrlStr;
/*!
*@var static uint8_t UART_DMA_Buffer[UART_TXD_SIZE]
*@brief Буфер для передачи данных через DMA по UART
*/
static uint8_t UART_DMA_Buffer[UART_TXD_SIZE] __attribute__((section("EXECUTABLE_MEMORY_SECTION")));


/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/
/*!
*@fn static void uart_init_dma(void)
*@brief Функция инициализации канала DMA для передачи данных через UART
*/
static void uart_init_dma(void);
/*!
*@fn static void uart_send_array_to_DMA(uint8_t *buff, int size)
*@brief Функция передачи сформированного массива данных через UART при помощи DMA
*/
//static void uart_send_array_to_DMA(uint8_t *buff, int size);

/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/
/*!
*@fn static void uart_init_dma(void)
*@param нет
*@return нет
*/
static void uart_init_dma(void)
{
  /* Включение тактирования DMA, тактирование SSP1 - SSP3
  включается для избежания непрерывного запуска обработчика
  прерываний DMA */
  MDR_RST_CLK->PER_CLOCK |= (1 << 5) | (1 << 8) | (1 << 20) | (1 << 31);
  
  DMA_deinit();
  DMA_init_struct(&DMA_InitStr);

  MDR_DMA->CHNL_REQ_MASK_CLR = 0xffffffff;
  MDR_DMA->CHNL_USEBURST_CLR = 0xffffffff;
  MDR_SSP1->DMACR = 0;
  MDR_SSP2->DMACR = 0;
  MDR_SSP3->DMACR = 0;
  
  DMA_PriCtrlStr.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
  DMA_PriCtrlStr.DMA_Mode = DMA_Mode_Basic;
  DMA_PriCtrlStr.DMA_CycleSize = 1;
  DMA_PriCtrlStr.DMA_NumContinuous = DMA_Transfers_1;
  DMA_PriCtrlStr.DMA_SourceProtCtrl = DMA_SourcePrivileged;
  DMA_PriCtrlStr.DMA_DestProtCtrl = DMA_DestPrivileged;

  DMA_InitStr.DMA_PriCtrlData = &DMA_PriCtrlStr;
  DMA_InitStr.DMA_UseBurst = DMA_BurstClear;
  DMA_InitStr.DMA_SelectDataStructure = DMA_CTRL_DATA_PRIMARY;

  DMA_PriCtrlStr.DMA_SourceIncSize = DMA_SourceIncByte;
  DMA_PriCtrlStr.DMA_DestIncSize = DMA_DestIncNo;
  DMA_InitStr.DMA_Priority = DMA_Priority_Default;

  /* Настройка DMA_Channel_UART1_TX */
  DMA_PriCtrlStr.DMA_SourceBaseAddr = (uint32_t)&UART_DMA_Buffer;
  DMA_PriCtrlStr.DMA_DestBaseAddr = (uint32_t)(&(MDR_UART1->DR));
  /* Инициализация канала DMA */
  DMA_init(DMA_Channel_REQ_UART1_TX, &DMA_InitStr);
  
  /* Настройка прерываний DMA */
  NVIC_ClearPendingIRQ(DMA_IRQn);
  NVIC_SetPriority(DMA_IRQn, 2);
  NVIC_EnableIRQ(DMA_IRQn);
  
  DMA_cmd(DMA_Channel_REQ_UART1_TX, ENABLE);
}

/*!
*@fn static void uart_send_array_to_DMA(uint8_t *buff, int size)
*@param uint8_t *buff - указатель на буфер с данными
*@param int size - размер передаваемого массива данных
*@return нет
*/
void uart_send_array_to_DMA(uint8_t *buff, int size)
{
  size = size > UART_TXD_SIZE ? UART_TXD_SIZE : size;
  
  mem_cpy(UART_DMA_Buffer, buff, size);
    
  DMA_ControlTable[DMA_Channel_REQ_UART1_TX].DMA_SourceEndAddr = (uint32_t)(UART_DMA_Buffer + size - 1);
  DMA_ControlTable[DMA_Channel_REQ_UART1_TX].DMA_Control |= (((size & 0xFFFF) - 1) << 4) | DMA_Mode_Basic;
  DMA_cmd(DMA_Channel_REQ_UART1_TX, ENABLE);
  MDR_UART1->DMACR |= ((uint32_t)0x00000002);
}

/*------------------------------------------------------------------------------
        Глобальные функции
-------------------------------------------------------------------------------*/
/*!
*@fn void uart_init(void)
*@param нет
*@return нет
*/
void uart_init(void)
{
  /* Локальные переменные */
  uint32_t tmpreg, cpuclock;
//  uint32_t realspeed, speederror;
  uint32_t divider;
  uint32_t integerdivider;
  uint32_t fractionaldivider;
  RST_CLK_FreqTypeDef RST_CLK_Clocks;
  
  MDR_RST_CLK->PER_CLOCK |= (1UL << 23);      /* Включение тактирования порта C */
  MDR_PORTC->FUNC |= ((1 << 8) | ( 1 << 6));    /* Режим работы порта - основной */
  MDR_PORTC->ANALOG |= ((1 << 4) | (1 << 3));    /* Цифровой */
  MDR_PORTC->PWR |= ((3 << 8) | (3 << 6));    /* Максимально быстрый */
  MDR_PORTC->OE |= ((0 << 4) | (1 << 3));      /* Pin4 - in, Pin3 - out */
      
  /* Настройка тактирования UART1 */
  MDR_RST_CLK->PER_CLOCK |= (1UL << 6);
  tmpreg = MDR_RST_CLK->UART_CLOCK;
  tmpreg |= RST_CLK_UART_CLOCK_UART1_CLK_EN;
  tmpreg &= ~RST_CLK_UART_CLOCK_UART1_BRG_Msk;
  tmpreg |= 0x00000000;
  MDR_RST_CLK->UART_CLOCK = tmpreg;
  
  clk_get_clocks_freq(&RST_CLK_Clocks);
  cpuclock = RST_CLK_Clocks.CPU_CLK_Frequency;
  tmpreg = MDR_RST_CLK->UART_CLOCK;
  cpuclock /= (1 << (tmpreg & 0x0007));
  
  /* Расчет целой части делителя установки скорости обмена */
  divider = cpuclock / ( /*57600*/ 115200>> 2);
  integerdivider = divider >> 6;
  /* Расчет дробной части делителя установки скорости обмена */
  fractionaldivider = (divider & 0x003F);
//  /* Расчет ошибки скорости */
//  realspeed = (cpuclock * 4) / ((integerdivider * 64) + fractionaldivider);
//  speederror = ((realspeed - 115200/* 57600 */) * 128) / 115200; /* 57600; */
  /* Настройка скорости обмена */
  MDR_UART1->IBRD = integerdivider;
  MDR_UART1->FBRD = fractionaldivider;
      
  tmpreg = MDR_UART1->LCR_H;
  tmpreg |= 0x0060                /* Число битов данных - 8*/
      | 0x0000                /* Число стоп-битов - 1 */
      | 0x0000                /* Контроля нет */
      | 0x0000;                /* FIFO выключен */
  MDR_UART1->LCR_H = tmpreg;
  
  /* Настройка управления потоком */
  tmpreg = MDR_UART1->CR;
  /* Сброс битов управления потоком */
  tmpreg &= ~((uint16_t)0xFF80);
  tmpreg |= 0x0100                /* HardwareFlowControl_TXE */
      | 0x0200;                /* HardwareFlowControl_RXE */
  /* Write to UART CR */
  MDR_UART1->CR = tmpreg;

  MDR_UART1->IMSC |= ((uint32_t)0x00000010);
      
  NVIC_SetPriority(UART1_IRQn, 0);
  NVIC_EnableIRQ(UART1_IRQn);
  uart_init_dma();
  MDR_UART1->CR |= ((uint16_t)0x0001);
}

/*!
*@fn bool xmt_block(void *data, uint16_t data_size)
*@param void *data
*@param uint16_t data_size
*@return true - передача данных уже идет, false - передача данных не начиналась или завершена
*/
#ifndef ENGINE_MODEL_CPP_

bool xmt_block(void *data, uint16_t data_size)
{
  if (!DMA_free)
    return true;
  
  DMA_free = false;
  uart_send_array_to_DMA(data, data_size);
  return false;
}

#else

// при работе в составе модели двигателя заменяем оригинальную функцию xmt_block()

extern uint8_t* data_to_COM_port;
extern uint16_t lenght_data_to_COM_port;

bool xmt_block(void *data, uint16_t data_size)
{
  data_to_COM_port = (uint8_t*)data;
  lenght_data_to_COM_port = data_size;
  return false;
}

#endif
#endif
