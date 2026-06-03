/*!
*@file mcu_clk.c
*@brief Файл реализации функций драйвера обслуживания тактирования микроконтроллера
*/
/*------------------------------------------------------------------------------
        Заголовки
-------------------------------------------------------------------------------*/
#include "mcu_clk.h"

/*------------------------------------------------------------------------------
        Локальные определения
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Глобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Внешние переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные функции (объявления)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Локальные функции (реализация)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Глобальные функции
-------------------------------------------------------------------------------*/
/*!
\fn void cpu_clock_init(void)
\param нет
\return нет
*/
void cpu_clock_init(void)
{
//  /* Необходимая пауза для работы Flash-памяти программ */
//  MDR_EEPROM->CMD |= (5 << 3);

//  MDR_RST_CLK->HS_CONTROL = 0x01;                /* Включение HSE осцилятора */
//  while ((MDR_RST_CLK->CLOCK_STATUS & (1 << 2)) == 0x00);    /* Ожидание выхода HSE в рабочий режим */

//  MDR_RST_CLK->PLL_CONTROL = ((1 << 2) | (15 << 8));      /* Вкл. PLL  | коэф. умножения = 8 */
//  while ((MDR_RST_CLK->CLOCK_STATUS & 0x02) != 0x02);      /* Ожидание выхода PLL в рабочий режим */

//  MDR_RST_CLK->CPU_CLOCK = ((3 << 0)              /* Источник для CPU_C1 */
//                | (1 << 2)            /* Источник для CPU_C2 */
//                | (0 << 4)            /* Предделитель для CPU_C3 */
//                | (1 << 8));          /* источник для HCLK */

//  MDR_BKP->REG_0E |= (7 << 0);                /* Режим встроенного регулятора напряжения DUcc */
//  MDR_BKP->REG_0E |= (7 << 3);                /* Выбор доп.стабилизирующей нагрузки */
  
  
//  /* Необходимая пауза для работы Flash-памяти программ */
//  MDR_EEPROM->CMD |= (5 << 3);

//  MDR_RST_CLK->HS_CONTROL = 0x01;                /* Включение HSE осцилятора */
//  while ((MDR_RST_CLK->CLOCK_STATUS & (1 << 2)) == 0x00);    /* Ожидание выхода HSE в рабочий режим */

//  MDR_RST_CLK->PLL_CONTROL = ((1 << 2) | (7 << 8));      /* Вкл. PLL  | коэф. умножения = 8 */
//  while ((MDR_RST_CLK->CLOCK_STATUS & 0x02) != 0x02);      /* Ожидание выхода PLL в рабочий режим */

//  MDR_RST_CLK->CPU_CLOCK = ((2 << 0)              /* Источник для CPU_C1 */
//                | (1 << 2)            /* Источник для CPU_C2 */
//                | (0 << 4)            /* Предделитель для CPU_C3 */
//                | (1 << 8));          /* источник для HCLK */

//  MDR_BKP->REG_0E |= (7 << 0);                /* Режим встроенного регулятора напряжения DUcc */
//  MDR_BKP->REG_0E |= (7 << 3);                /* Выбор доп.стабилизирующей нагрузки */
  
  /* Необходимая пауза для работы Flash-памяти программ */
  MDR_EEPROM->CMD |= (5 << 3);
  
  /* Такой порядок включения PLL и тактирования ядра
  обусловлен тем, что в качестве источника опорной
  частоты используется внешний генератор 16 МГЦ
  Деление опорной частоты на 2 и умножение на 16
  даст частоту работы ядра 128 МГц, при этом PLL
  будет работать стабильно (без дрожания фазы) */
  MDR_RST_CLK->PLL_CONTROL = 15 << 8;            /* Коэф. умножения PLL = 16 */
  MDR_RST_CLK->PLL_CONTROL |= 1 << 2;            /* Включение PLL */
  MDR_RST_CLK->HS_CONTROL = 0x03;              /* Включение HSE осцилятора */
  while ((MDR_RST_CLK->CLOCK_STATUS & 0x04) == 0x00);    /* Ожидание выхода HSE в рабочий режим */
  while ((MDR_RST_CLK->CLOCK_STATUS & 0x02) == 0x00);    /* Ожидание выхода PLL в рабочий режим */

  MDR_RST_CLK->CPU_CLOCK = ((3 << 0)            /* Источник для CPU_C1 = HSE / 2 (опорная частота делится на 2) */
          | (1 << 2)                /* Источник для CPU_C2 = PLLCPU0 */
          | (0 << 4)                /* Предделитель для CPU_C3 = CPU_C2 */
          | (1 << 8));              /* источник для HCLK = CPU_C3 */

  MDR_RST_CLK->PER_CLOCK |= (1<<27);
  
  MDR_BKP->REG_0E |= (7 << 0);              /* Режим встроенного регулятора напряжения DUcc */
  MDR_BKP->REG_0E |= (7 << 3);              /* Выбор доп.стабилизирующей нагрузки */
  
  MDR_BKP->REG_0F |= (1 << 15);              /* Настройка генератора LSI */
  MDR_BKP->REG_0F |= (25 << 16);
#ifndef ENGINE_MODEL_CPP_ // при работе в рамках C++ модели двигателя необходимо убрать
  while((MDR_BKP->REG_0F & (1<<21)) == 0);
#endif // ENGINE_MODEL_CPP_
}

/*!
*@fn void clk_get_clocks_freq(RST_CLK_FreqTypeDef* RST_CLK_Clocks)
*@param RST_CLK_FreqTypeDef* RST_CLK_Clocks - указатель на структуру получения параметров тактирования
*@return нет
*/
void clk_get_clocks_freq(RST_CLK_FreqTypeDef* RST_CLK_Clocks)
{
  uint32_t cpu_c1_freq, cpu_c2_freq, cpu_c3_freq;
  uint32_t usb_c1_freq, usb_c2_freq, usb_c3_freq;
  uint32_t adc_c1_freq, adc_c2_freq, adc_c3_freq;
  uint32_t hsi_c1_freq, hse_c1_freq;
  uint32_t pll_mul;
  uint32_t temp;

  if (MDR_RST_CLK->CPU_CLOCK & (2 << RST_CLK_CPU_CLOCK_CPU_C1_SEL_Pos) )
  {
    cpu_c1_freq = HSE_Value;
  }
  else
  {
    cpu_c1_freq = HSI_Value;
  }
  if (MDR_RST_CLK->CPU_CLOCK & (1 << RST_CLK_CPU_CLOCK_CPU_C1_SEL_Pos))
  {
    cpu_c1_freq /= 2;
  }

  cpu_c2_freq = cpu_c1_freq;

  if (MDR_RST_CLK->CPU_CLOCK & (1 << RST_CLK_CPU_CLOCK_CPU_C2_SEL_Pos))
  {
    pll_mul = ((MDR_RST_CLK->PLL_CONTROL >> RST_CLK_PLL_CONTROL_PLL_CPU_MUL_Pos) & (uint32_t) 0x0F) + 1;
    cpu_c2_freq *= pll_mul;
  }

  switch ((MDR_RST_CLK->CPU_CLOCK >> RST_CLK_CPU_CLOCK_HCLK_SEL_Pos) & (uint32_t) 0x03)
  {
    case 0:
      /* HSI */
      RST_CLK_Clocks->CPU_CLK_Frequency = HSI_Value;
      break;
    case 1:
      /* CPU_C3 */
      if ((MDR_RST_CLK->CPU_CLOCK >> RST_CLK_CPU_CLOCK_CPU_C3_SEL_Pos & (uint32_t) 0x08) == 0x00)
      {
        cpu_c3_freq = cpu_c2_freq;
      }
      else
      {
        cpu_c3_freq = cpu_c2_freq
        / (1 << ((MDR_RST_CLK->CPU_CLOCK >> RST_CLK_CPU_CLOCK_CPU_C3_SEL_Pos & (uint32_t) 0x07) + 1));
      }
      RST_CLK_Clocks->CPU_CLK_Frequency = cpu_c3_freq;
      break;
    case 2:
      /* LSE */
      RST_CLK_Clocks->CPU_CLK_Frequency = LSE_Value;
      break;
    default:
      /* case 3 */
      /* LSI */
      RST_CLK_Clocks->CPU_CLK_Frequency = LSI_Value;
      break;
  }

  /* Determine USB_C1 frequency */
  if (MDR_RST_CLK->USB_CLOCK & (2 << RST_CLK_USB_CLOCK_USB_C1_SEL_Pos))
  {
    usb_c1_freq = HSE_Value;
  }
  else
  {
    usb_c1_freq = HSI_Value;
  }

  if (MDR_RST_CLK->USB_CLOCK & (1 << RST_CLK_USB_CLOCK_USB_C1_SEL_Pos))
  {
    usb_c1_freq /= 2;
  }

  /* Determine USB_C2 frequency */
  usb_c2_freq = usb_c1_freq;

  if (MDR_RST_CLK->USB_CLOCK & (1 << RST_CLK_USB_CLOCK_USB_C2_SEL_Pos))
  {
    /* Determine USB PLL output frequency */
    pll_mul = ((MDR_RST_CLK->PLL_CONTROL >> RST_CLK_PLL_CONTROL_PLL_USB_MUL_Pos) & (uint32_t) 0x0F) + 1;
    usb_c2_freq *= pll_mul;
  }

  /* Determine USB_C3 frequency */
  usb_c3_freq = usb_c2_freq;
  if (MDR_RST_CLK->USB_CLOCK & (1 << RST_CLK_USB_CLOCK_USB_C3_SEL_Pos))
  {
    usb_c3_freq /= 2;
  }

  RST_CLK_Clocks->USB_CLK_Frequency = usb_c3_freq;

  /* Compute RTCHSI_CLK frequency */
  temp = MDR_RST_CLK->RTC_CLOCK >> RST_CLK_RTC_CLOCK_HSI_SEL_Pos;
  if ((temp & 0x08U) == 0)
  {
    hsi_c1_freq = HSI_Value;
  }
  else
  {
    temp = 1 << ((temp & 0x07U) + 1);
    hsi_c1_freq = HSI_Value / temp;
  }
  RST_CLK_Clocks->RTCHSI_Frequency = hsi_c1_freq;

  /* Compute RTCHSE_CLK frequency */
  temp = MDR_RST_CLK->RTC_CLOCK >> RST_CLK_RTC_CLOCK_HSE_SEL_Pos;
  if ((temp & 0x08U) == 0)
  {
    hse_c1_freq = HSE_Value;
  }
  else
  {
    temp = 1 << ((temp & 0x07U) + 1);
    hse_c1_freq = HSE_Value / temp;
  }
  RST_CLK_Clocks->RTCHSE_Frequency = hse_c1_freq;

  /* Compute ADC_CLK frequency */

  /* Select ADC_C1 from CPU_C1, LSI, USB_C1, CPU_C2, USB_C2 cases */
  switch ((MDR_RST_CLK->ADC_MCO_CLOCK >> RST_CLK_ADC_MCO_CLOCK_ADC_C1_SEL_Pos) & (uint32_t) 0x03)
  {
    case 0:
      /* CPU_C1 */
      adc_c1_freq = cpu_c1_freq;
      break;
    case 1:
      /* USB_C1 */
      adc_c1_freq = usb_c1_freq;
      break;
    case 2:
      /* CPU_C2 */
      adc_c1_freq = cpu_c2_freq;
      break;
    default:
      /* USB_C2 */
      adc_c1_freq = usb_c2_freq;
      break;
  }

  /* Select ADC_C2 from LSE, LSI, ADC_C1, HSI_C1 cases */
  switch ((MDR_RST_CLK->ADC_MCO_CLOCK >> RST_CLK_ADC_MCO_CLOCK_ADC_C2_SEL_Pos) & (uint32_t) 0x03)
  {
    case 0:
      /* LSE */
      adc_c2_freq = LSE_Value;
      break;
    case 1:
      /* LSI */
      adc_c2_freq = LSI_Value;
      break;
    case 2:
      /* ADC_C1 */
      adc_c2_freq = adc_c1_freq;
      break;
    default:
      /* HSI_C1 */
      adc_c2_freq = hsi_c1_freq;
      break;
  }

  temp = MDR_RST_CLK->ADC_MCO_CLOCK >> RST_CLK_ADC_MCO_CLOCK_ADC_C3_SEL_Pos;
  if ((temp & 0x08U) == 0)
  {
    adc_c3_freq = adc_c2_freq;
  }
  else
  {
    temp = 1 << ((temp & 0x07U) + 1);
    adc_c3_freq = adc_c2_freq / temp;
  }

  RST_CLK_Clocks->ADC_CLK_Frequency = adc_c3_freq;
}
