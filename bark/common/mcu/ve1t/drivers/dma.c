#if(0)

/*!
*@file dma.h
*@brief Файл реализации функций драйвера UART микроконтроллера
*/

/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "dma.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/
#define DATA_ALIGN 1024

/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/
/*!
*@var DMA_CtrlDataTypeDef DMA_ControlTable
*@brief Таблица управления DMA
*/
DMA_CtrlDataTypeDef DMA_ControlTable[DMA_Channels_Number * (1 + DMA_AlternateData)] __attribute__((section("EXECUTABLE_MEMORY_SECTION"))) __attribute__ ((aligned (DATA_ALIGN)));

/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние функции (ассемблерные)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/
/*!
*@fn static void DMA_CtrlDataInit(DMA_CtrlDataInitTypeDef *DMA_ctrl_data_ptr, DMA_CtrlDataTypeDef *DMA_ctrl_table_ptr)
*@brief Функция инициализации обмена данными через DMA
*/
static void DMA_CtrlDataInit(DMA_CtrlDataInitTypeDef *DMA_ctrl_data_ptr, DMA_CtrlDataTypeDef *DMA_ctrl_table_ptr);

/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/
/*!
*@fn static void DMA_CtrlDataInit(DMA_CtrlDataInitTypeDef *DMA_ctrl_data_ptr, DMA_CtrlDataTypeDef *DMA_ctrl_table_ptr)
*@param DMA_CtrlDataInitTypeDef *DMA_ctrl_data_ptr - указатель на структуру инициализации обмена данными
*@param DMA_CtrlDataTypeDef *DMA_ctrl_table_ptr - указатель на структуру типа обмена
*@return нет
*/
static void DMA_CtrlDataInit(DMA_CtrlDataInitTypeDef *DMA_ctrl_data_ptr, DMA_CtrlDataTypeDef *DMA_ctrl_table_ptr)
{
  /* DMA Source Data End Address */
  if (DMA_ctrl_data_ptr->DMA_SourceIncSize == DMA_SourceIncNo)
  {
    DMA_ctrl_table_ptr->DMA_SourceEndAddr = DMA_ctrl_data_ptr->DMA_SourceBaseAddr;
  }
  else
  {
    DMA_ctrl_table_ptr->DMA_SourceEndAddr = ( DMA_ctrl_data_ptr->DMA_SourceBaseAddr +
      ((DMA_ctrl_data_ptr->DMA_CycleSize - 1) << (DMA_ctrl_data_ptr->DMA_SourceIncSize >> 26)));
  }

  /* DMA Destination Data End Address */
  if (DMA_ctrl_data_ptr->DMA_Mode == DMA_Mode_MemScatterPri)
  {
    /* Memory Scatter-Gather mode */
    DMA_ctrl_table_ptr->DMA_DestEndAddr = (DMA_ctrl_data_ptr->DMA_DestBaseAddr + 12);
  }
  else
  {
    /* Other modes */
    if (DMA_ctrl_data_ptr->DMA_DestIncSize == DMA_DestIncNo)
    {
      DMA_ctrl_table_ptr->DMA_DestEndAddr = DMA_ctrl_data_ptr->DMA_DestBaseAddr;
    }
    else
    {
      DMA_ctrl_table_ptr->DMA_DestEndAddr = ( DMA_ctrl_data_ptr->DMA_DestBaseAddr +
        ((DMA_ctrl_data_ptr->DMA_CycleSize - 1) << (DMA_ctrl_data_ptr->DMA_DestIncSize >> 30)));
    }
  }

  /* DMA Control Data */
  DMA_ctrl_table_ptr->DMA_Control = (DMA_ctrl_data_ptr->DMA_DestIncSize
                  | DMA_ctrl_data_ptr->DMA_MemoryDataSize
                  | DMA_ctrl_data_ptr->DMA_SourceIncSize
                  | DMA_ctrl_data_ptr->DMA_DestProtCtrl
                  | DMA_ctrl_data_ptr->DMA_SourceProtCtrl
                  | DMA_ctrl_data_ptr->DMA_NumContinuous
                  | ((DMA_ctrl_data_ptr->DMA_CycleSize - 1) << 4)
                  | DMA_ctrl_data_ptr->DMA_Mode);
}

/*------------------------------------------------------------------------------
        Глобальные функции
-------------------------------------------------------------------------------*/
/*!
*@fn void DMA_deinit(void)
*@param нет
*@return нет
*/
void DMA_deinit(void)
{
  MDR_DMA->CFG = 0;
  MDR_DMA->CTRL_BASE_PTR = 0;
  MDR_DMA->CHNL_SW_REQUEST = 0;
  MDR_DMA->CHNL_USEBURST_SET = 0xFFFFFFFF;
  MDR_DMA->CHNL_REQ_MASK_SET = 0xFFFFFFFF;
  MDR_DMA->CHNL_ENABLE_CLR = 0xFFFFFFFF;
  MDR_DMA->CHNL_PRI_ALT_CLR = 0xFFFFFFFF;
  MDR_DMA->CHNL_PRIORITY_CLR = 0xFFFFFFFF;
  MDR_DMA->ERR_CLR = 0x01;
}

/*!
*@fn void DMA_init(uint8_t DMA_Channel, DMA_ChannelInitTypeDef *DMA_InitStruct)
*@param uint8_t DMA_Channel - номер канала DMA
*@param DMA_ChannelInitTypeDef *DMA_InitStruct - указатель на стурктуру инициалиацзии DMA
*@return нет
*/
void DMA_init(uint8_t DMA_Channel, DMA_ChannelInitTypeDef *DMA_InitStruct)
{
  MDR_DMA->CTRL_BASE_PTR = (uint32_t)DMA_ControlTable;

  /* Primary Control Data Init */
  if (DMA_InitStruct->DMA_PriCtrlData)
  {
    DMA_CtrlDataInit(DMA_InitStruct->DMA_PriCtrlData, &DMA_ControlTable[DMA_Channel]);
  }

#if (DMA_AlternateData == 1)
  /* Alternate Control Data Init */
  if (DMA_InitStruct->DMA_AltCtrlData)
  {
    uint32_t ptr = (MDR_DMA->ALT_CTRL_BASE_PTR + (DMA_Channel * sizeof(DMA_CtrlDataTypeDef)));
    DMA_CtrlDataInit(DMA_InitStruct->DMA_AltCtrlData, (DMA_CtrlDataTypeDef *)ptr);
  }
#endif

  /* DMA configuration register */
  MDR_DMA->CFG = DMA_CFG_MASTER_ENABLE | DMA_InitStruct->DMA_ProtCtrl;

  /* Burst mode */
  if (DMA_InitStruct->DMA_UseBurst == DMA_BurstSet)
  {
    MDR_DMA->CHNL_USEBURST_SET = (1 << DMA_Channel);
  }
  else
  {
    MDR_DMA->CHNL_USEBURST_CLR = (1 << DMA_Channel);
  }

  /* Channel mask clear */
  MDR_DMA->CHNL_REQ_MASK_CLR = (1 << DMA_Channel);

  /* Enable channel */
  MDR_DMA->CHNL_ENABLE_SET = (1 << DMA_Channel);

  /* Primary - Alternate control data structure selection */
  if (DMA_InitStruct->DMA_SelectDataStructure == DMA_CTRL_DATA_PRIMARY)
  {
    MDR_DMA->CHNL_PRI_ALT_CLR = (1 << DMA_Channel);      /* Use Primary */
  }
  else
  {
    MDR_DMA->CHNL_PRI_ALT_SET = (1 << DMA_Channel);      /* Use Alternate */
  }

  /* Channel priority set */
  if (DMA_InitStruct->DMA_Priority == DMA_Priority_High)
  {
    MDR_DMA->CHNL_PRIORITY_SET = (1 << DMA_Channel);    /* High priority */
  }
  else
  {
    MDR_DMA->CHNL_PRIORITY_CLR = (1 << DMA_Channel);    /* Default priority */
  }
}

/*!
*@fn void DMA_init_struct(DMA_ChannelInitTypeDef* DMA_InitStruct)
*@param DMA_ChannelInitTypeDef* DMA_InitStruct - указатель на струтуру инициализации DMA
*@return нет
*/
void DMA_init_struct(DMA_ChannelInitTypeDef* DMA_InitStruct)
{
  DMA_InitStruct->DMA_PriCtrlData = 0;
  DMA_InitStruct->DMA_AltCtrlData = 0;
  DMA_InitStruct->DMA_ProtCtrl = 0;
  DMA_InitStruct->DMA_Priority = 0;
  DMA_InitStruct->DMA_UseBurst = 0;
  DMA_InitStruct->DMA_SelectDataStructure = 0;
}

/*!
*@fn void DMA_cmd(uint8_t DMA_Channel, FunctionalState NewState)
*@param uint8_t DMA_Channel - номер канала DMA
*@param FunctionalState NewState - новое состояние DMA
*@return нет
*/
void DMA_cmd(uint8_t DMA_Channel, FunctionalState NewState)
{
  if ( NewState == ENABLE)
  {
    MDR_DMA->CHNL_ENABLE_SET = (1 << DMA_Channel);
  }
  else
  {
    MDR_DMA->CHNL_ENABLE_CLR = (1 << DMA_Channel);
  }
}

/*!
*@fn FlagStatus DMA_get_flag_status(uint8_t DMA_Channel, uint8_t DMA_Flag)
*@param uint8_t DMA_Channel - номер канала DMA
*@param uint8_t DMA_Flag - флаг, состояние которого запрашивается
*@return состояние флага
*/
FlagStatus DMA_get_flag_status(uint8_t DMA_Channel, uint8_t DMA_Flag)
{
  switch(DMA_Flag)
  {
    case DMA_FLAG_DMA_ENA:
      return (FlagStatus)((MDR_DMA->STATUS & DMA_STATUS_MASTER_ENABLE)  != 0);
    case DMA_FLAG_DMA_ERR:
      return (FlagStatus)((MDR_DMA->ERR_CLR & 0x01) == 0);
    case DMA_FLAG_CHNL_ENA:
      return (FlagStatus)((MDR_DMA->CHNL_ENABLE_SET & (1 << DMA_Channel)) != 0);
    case DMA_FLAG_CHNL_MASK:
      return (FlagStatus)((MDR_DMA->CHNL_REQ_MASK_SET & (1 << DMA_Channel)) != 0);
    case DMA_FLAG_CHNL_WAIT:
      return (FlagStatus)((MDR_DMA->WAITONREQ_STATUS & (1 << DMA_Channel)) != 0);
    case DMA_FLAG_CHNL_BURST:
      return (FlagStatus)((MDR_DMA->CHNL_USEBURST_SET & (1 << DMA_Channel)) != 0);
    case DMA_FLAG_CHNL_ALT:
      return (FlagStatus)((MDR_DMA->CHNL_PRI_ALT_SET & (1 << DMA_Channel)) != 0);
    case DMA_FLAG_CHNL_PRIORITY:
      return (FlagStatus)((MDR_DMA->CHNL_PRIORITY_SET & (1 << DMA_Channel)) != 0);
    default:
      return (FlagStatus)0;
  }
}
#endif
