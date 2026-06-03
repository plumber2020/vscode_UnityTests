/*!
*@file dma.h
*@brief Файл объявлений драйвера обслуживания DMA микроконтроллера
*/

#ifndef _DMA_H_
#define _DMA_H_

/*-----------------------------------------------------------------------------
            Заголовки
-----------------------------------------------------------------------------*/
#include "../core/MDR1986VE1T.h"
#include "../../../typedefs.h"

/*-----------------------------------------------------------------------------
            Типы
-----------------------------------------------------------------------------*/
/*!
*@struct DMA_CtrlDataInitTypeDef
*@brief Структура инициализации обмена данными через DMA
*/
typedef struct
{
  uint32_t DMA_SourceBaseAddr;
  uint32_t DMA_DestBaseAddr;
  uint32_t DMA_SourceIncSize;
  uint32_t DMA_DestIncSize;
  uint32_t DMA_MemoryDataSize;
  uint32_t DMA_Mode;
  uint32_t DMA_CycleSize;
  uint32_t DMA_NumContinuous;
  uint32_t DMA_SourceProtCtrl;
  uint32_t DMA_DestProtCtrl;
} DMA_CtrlDataInitTypeDef;

/*!
*@struct DMA_ChannelInitTypeDef
*@brief Структура инициализации канала DMA
*/
typedef struct
{
  DMA_CtrlDataInitTypeDef *DMA_PriCtrlData;
  DMA_CtrlDataInitTypeDef *DMA_AltCtrlData;
  uint32_t DMA_ProtCtrl;
  uint8_t DMA_Priority;
  uint8_t DMA_UseBurst;
  uint8_t DMA_SelectDataStructure;
} DMA_ChannelInitTypeDef;

/*!
*@sturct DMA_CtrlDataTypeDef
*@brief Структура инициализации типа обмена данными через DMA
*/
typedef struct
{
  uint32_t DMA_SourceEndAddr;
  uint32_t DMA_DestEndAddr;
  uint32_t DMA_Control;
  uint32_t DMA_Unused;
} DMA_CtrlDataTypeDef;


/*-----------------------------------------------------------------------------
            Определения
-----------------------------------------------------------------------------*/
/*-- DMA settings ---------------------------------------------------------*/
#define  DMA_SourceIncByte            ((uint32_t)(0 << 26))
#define  DMA_SourceIncHalfword        ((uint32_t)(1 << 26))
#define  DMA_SourceIncWord            ((uint32_t)(2 << 26))
#define  DMA_SourceIncNo              ((uint32_t)(3 << 26))

#define  DMA_DestIncByte              ((uint32_t)(0x0UL << 30))
#define  DMA_DestIncHalfword          ((uint32_t)(0x1UL << 30))
#define  DMA_DestIncWord              ((uint32_t)(0x2UL << 30))
#define  DMA_DestIncNo                ((uint32_t)(0x3UL << 30))

#define  DMA_MemoryDataSize_Byte      ((uint32_t)(0x00 << 24))
#define  DMA_MemoryDataSize_HalfWord  ((uint32_t)(0x11 << 24))
#define  DMA_MemoryDataSize_Word      ((uint32_t)(0x22 << 24))

#define  DMA_Transfers_1              ((uint32_t)(0x00 << 14))
#define  DMA_Transfers_2              ((uint32_t)(0x01 << 14))
#define  DMA_Transfers_4              ((uint32_t)(0x02 << 14))
#define  DMA_Transfers_8              ((uint32_t)(0x03 << 14))
#define  DMA_Transfers_16             ((uint32_t)(0x04 << 14))
#define  DMA_Transfers_32             ((uint32_t)(0x05 << 14))
#define  DMA_Transfers_64             ((uint32_t)(0x06 << 14))
#define  DMA_Transfers_128            ((uint32_t)(0x07 << 14))
#define  DMA_Transfers_256            ((uint32_t)(0x08 << 14))
#define  DMA_Transfers_512            ((uint32_t)(0x09 << 14))
#define  DMA_Transfers_1024           ((uint32_t)(0x0A << 14))

#define  DMA_SourceCacheable          ((uint32_t)(0x01 << 20))
#define  DMA_SourceBufferable         ((uint32_t)(0x01 << 19))
#define  DMA_SourcePrivileged         ((uint32_t)(0x01 << 18))

#define  DMA_DestCacheable            ((uint32_t)(0x01 << 23))
#define  DMA_DestBufferable           ((uint32_t)(0x01 << 22))
#define  DMA_DestPrivileged           ((uint32_t)(0x01 << 21))

#define  DMA_Mode_Stop                ((uint32_t)0x0)
#define  DMA_Mode_Basic               ((uint32_t)0x1)
#define  DMA_Mode_AutoRequest         ((uint32_t)0x2)
#define  DMA_Mode_PingPong            ((uint32_t)0x3)
#define  DMA_Mode_MemScatterPri       ((uint32_t)0x4)
#define  DMA_Mode_MemScatterAlt       ((uint32_t)0x5)
#define  DMA_Mode_PerScatterPri       ((uint32_t)0x6)
#define  DMA_Mode_PerScatterAlt       ((uint32_t)0x7)
#define  DMA_Mode_PerScatterAltBurst  ((uint32_t)0xF)

#define  DMA_Priority_Default         ((uint8_t)0x00)
#define  DMA_Priority_High            ((uint8_t)0x01)

#define  DMA_BurstClear               ((uint8_t)0x00)
#define  DMA_BurstSet                 ((uint8_t)0x01)

#define  DMA_CTRL_DATA_PRIMARY        ((uint8_t)0x00)

#define  DMA_FLAG_DMA_ENA             ((uint8_t)0x01)
#define  DMA_FLAG_DMA_ERR             ((uint8_t)0x02)
#define  DMA_FLAG_CHNL_ENA            ((uint8_t)0x03)
#define  DMA_FLAG_CHNL_MASK           ((uint8_t)0x04)
#define  DMA_FLAG_CHNL_WAIT           ((uint8_t)0x05)
#define  DMA_FLAG_CHNL_BURST          ((uint8_t)0x06)
#define  DMA_FLAG_CHNL_ALT            ((uint8_t)0x07)
#define  DMA_FLAG_CHNL_PRIORITY       ((uint8_t)0x08)

/*-- req DMA request ---------------------------------------------------------*/
#define DMA_Channel_REQ_UART1_TX      ((uint8_t)(0))
#define DMA_Channel_REQ_UART1_RX      ((uint8_t)(1))
#define DMA_Channel_REQ_UART2_TX      ((uint8_t)(2))
#define DMA_Channel_REQ_UART2_RX      ((uint8_t)(3))
#define DMA_Channel_REQ_SSP1_TX       ((uint8_t)(4))
#define DMA_Channel_REQ_SSP1_RX       ((uint8_t)(5))
#define DMA_Channel_REQ_SSP2_TX       ((uint8_t)(6))
#define DMA_Channel_REQ_SSP2_RX       ((uint8_t)(7))
#define DMA_Channel_REQ_SSP3_TX       ((uint8_t)(8))
#define DMA_Channel_REQ_SSP3_RX       ((uint8_t)(9))
#define DMA_Channel_REQ_TIM1          ((uint8_t)(10))
#define DMA_Channel_REQ_TIM2          ((uint8_t)(11))
#define DMA_Channel_REQ_TIM3          ((uint8_t)(12))
#define DMA_Channel_REQ_TIM4          ((uint8_t)(13))
#define DMA_Channel_SW1               ((uint8_t)(14))
#define DMA_Channel_SW2               ((uint8_t)(15))
#define DMA_Channel_SW3               ((uint8_t)(16))
#define DMA_Channel_SW4               ((uint8_t)(17))
#define DMA_Channel_SW5               ((uint8_t)(18))
#define DMA_Channel_SW6               ((uint8_t)(19))
#define DMA_Channel_SW7               ((uint8_t)(20))
#define DMA_Channel_SW8               ((uint8_t)(21))
#define DMA_Channel_SW9               ((uint8_t)(22))
#define DMA_Channel_SW10              ((uint8_t)(23))
#define DMA_Channel_SW11              ((uint8_t)(24))
#define DMA_Channel_SW12              ((uint8_t)(25))
#define DMA_Channel_SW13              ((uint8_t)(26))
#define DMA_Channel_SW14              ((uint8_t)(27))
#define DMA_Channel_SW15              ((uint8_t)(28))
#define DMA_Channel_SW16              ((uint8_t)(29))
#define DMA_Channel_SW17              ((uint8_t)(30))
#define DMA_Channel_SW18              ((uint8_t)(31))
    
/*-- sreq DMA request --------------------------------------------------------*/
#define DMA_Channel_SREQ_UART1_TX     ((uint8_t)(0))
#define DMA_Channel_SREQ_UART1_RX     ((uint8_t)(1))
#define DMA_Channel_SREQ_UART2_TX     ((uint8_t)(2))
#define DMA_Channel_SREQ_UART2_RX     ((uint8_t)(3))
#define DMA_Channel_SREQ_SSP1_TX      ((uint8_t)(4))
#define DMA_Channel_SREQ_SSP1_RX      ((uint8_t)(5))
#define DMA_Channel_SREQ_SSP2_TX      ((uint8_t)(6))
#define DMA_Channel_SREQ_SSP2_RX      ((uint8_t)(7))
#define DMA_Channel_SREQ_SSP3_TX      ((uint8_t)(8))
#define DMA_Channel_SREQ_SSP3_RX      ((uint8_t)(9))
#define DMA_Channel_SREQ_TIM1         ((uint8_t)(10))
#define DMA_Channel_SREQ_TIM2         ((uint8_t)(11))
#define DMA_Channel_SREQ_TIM3         ((uint8_t)(12))
#define DMA_Channel_SREQ_TIM4         ((uint8_t)(13))
#define DMA_Channel_SREQ_TIM1_REQ1    ((uint8_t)(14))
#define DMA_Channel_SREQ_TIM1_REQ2    ((uint8_t)(15))
#define DMA_Channel_SREQ_TIM1_REQ3    ((uint8_t)(16))
#define DMA_Channel_SREQ_TIM1_REQ4    ((uint8_t)(17))
#define DMA_Channel_SREQ_TIM2_REQ1    ((uint8_t)(18))
#define DMA_Channel_SREQ_TIM2_REQ2    ((uint8_t)(19))
#define DMA_Channel_SREQ_TIM2_REQ3    ((uint8_t)(20))
#define DMA_Channel_SREQ_TIM2_REQ4    ((uint8_t)(21))
#define DMA_Channel_SREQ_TIM3_REQ1    ((uint8_t)(22))
#define DMA_Channel_SREQ_TIM3_REQ2    ((uint8_t)(23))
#define DMA_Channel_SREQ_TIM3_REQ3    ((uint8_t)(24))
#define DMA_Channel_SREQ_TIM3_REQ4    ((uint8_t)(25))
#define DMA_Channel_SREQ_TIM4_REQ1    ((uint8_t)(26))
#define DMA_Channel_SREQ_TIM4_REQ2    ((uint8_t)(27))
#define DMA_Channel_SREQ_TIM4_REQ3    ((uint8_t)(28))
#define DMA_Channel_SREQ_TIM4_REQ4    ((uint8_t)(29))
#define DMA_Channel_SREQ_ADCDMA       ((uint8_t)(30))
#define DMA_Channel_SREQ_SW1          ((uint8_t)(31))

/*-----------------------------------------------------------------------------
            Глобальные переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Внешние переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            Глобальные функции
-----------------------------------------------------------------------------*/
/*!
*@fn void DMA_deinit(void)
*@brief Функция инициализации DMA значениями по умолчанию
*/
void DMA_deinit(void);
/*!
*@fn void DMA_init_struct(DMA_ChannelInitTypeDef *DMA_InitStruct)
*@brief Функция инициализации структур настройки DMA значениями по умолчанию
*/
void DMA_init_struct(DMA_ChannelInitTypeDef *DMA_InitStruct);
/*!
*@fn void DMA_init(uint8_t DMA_Channel, DMA_ChannelInitTypeDef *DMA_InitStruct)
*@brief Функция инициализации DMA
*/
void DMA_init(uint8_t DMA_Channel, DMA_ChannelInitTypeDef *DMA_InitStruct);
/*!
*@fn void DMA_cmd(uint8_t DMA_Channel, FunctionalState NewState)
*@brief Функция команд DMA
*/
void DMA_cmd(uint8_t DMA_Channel, FunctionalState NewState);
/*!
*@fn FlagStatus DMA_get_flag_status(uint8_t DMA_Channel, uint8_t DMA_Flag)
*@brief Функция выдачи флагов состояния DMA
*/
FlagStatus DMA_get_flag_status(uint8_t DMA_Channel, uint8_t DMA_Flag);

#endif      /*End of _DMA_H_*/
