#ifndef __TESTING_MDR1986VE1T_H
#define __TESTING_MDR1986VE1T_H

#include "../../bark/common/mcu/ve1t/core/MDR1986VE1T.h"


///////////////////////////////////////////////////////////////

/**
 * @brief external Условное ключевое слово extern
 * заменяется в исходном коде при тестировании для
 * ИСКЛЮЧЕНИЯ текущей переменной из тестов
 */
#ifndef TESTING_UNITY
#define external extern
#else
#define external static
#endif

/**
 * @brief statical Условное ключевое слово static
 * исключается из исходного кода при тестировании для  
 * ДОБАВЛЕНИЯ контроля текущей переменной изнутри тестов
 */
#ifndef TESTING_UNITY
#define statical static
#else
#define statical
#endif

/**
 * @brief internal Условное ключевое слово static
 * заменяется в исходном коде при тестировании для  
 * ДОБАВЛЕНИЯ контроля текущей переменной изнутри тестов
 */
#ifndef TESTING_UNITY
#define internal static
#else
#define internal extern
#endif

///////////////////////////////////////////////////////////////


/**
 * @brief mock_REGISTERx_BASE
 * 
 */
#ifndef TESTING_UNITY
#else
//defines
  #define HELPER_CONCAT2(m1,m2)           m1##m2
  #define HELPER_CONCAT3(m1,m2,m3)        m1##m2##m3
  #define MOCK_CONCAT2(m1,m2)             HELPER_CONCAT2(m1,m2)
  #define MOCK_CONCAT3(m1,m2,m3)          HELPER_CONCAT3(m1,m2,m3)

  #define MOCK_NAME(NAME)                 MOCK_CONCAT3(mock_,NAME,_BASE)
  #define MOCK_TYPE                       volatile uint32_t

  #define mREG_NAME(NAME)                 MOCK_CONCAT2(mREG_,NAME)
  #define mREG_TYPE(NAME)                 MOCK_CONCAT3(MDR_,NAME,_TypeDef)

//typedef
  typedef MDR_CAN_TypeDef MDR_CAN1_TypeDef;
  typedef MDR_CAN_TypeDef MDR_CAN2_TypeDef;

  typedef MDR_UART_TypeDef MDR_UART1_TypeDef;
  typedef MDR_UART_TypeDef MDR_UART2_TypeDef;

  typedef MDR_PORT_TypeDef MDR_PORTA_TypeDef;
  typedef MDR_PORT_TypeDef MDR_PORTB_TypeDef;
  typedef MDR_PORT_TypeDef MDR_PORTC_TypeDef;
  typedef MDR_PORT_TypeDef MDR_PORTD_TypeDef;
  typedef MDR_PORT_TypeDef MDR_PORTE_TypeDef;
  typedef MDR_PORT_TypeDef MDR_PORTF_TypeDef;

  typedef MDR_TIMER_TypeDef MDR_TIMER1_TypeDef;
  typedef MDR_TIMER_TypeDef MDR_TIMER2_TypeDef;
  typedef MDR_TIMER_TypeDef MDR_TIMER3_TypeDef;
  typedef MDR_TIMER_TypeDef MDR_TIMER4_TypeDef;

  typedef MDR_SSP_TypeDef MDR_SSP1_TypeDef;
  typedef MDR_SSP_TypeDef MDR_SSP2_TypeDef;
  typedef MDR_SSP_TypeDef MDR_SSP3_TypeDef;

//mock  
  extern  MOCK_TYPE *mock_CAN1_BASE;
  extern  MOCK_TYPE *mock_CAN2_BASE;
  extern  MOCK_TYPE *mock_USB_BASE;
  extern  MOCK_TYPE *mock_EEPROM_BASE;
  extern  MOCK_TYPE *mock_RST_CLK_BASE;
  extern  MOCK_TYPE *mock_DMA_BASE;
  extern  MOCK_TYPE *mock_UART1_BASE;
  extern  MOCK_TYPE *mock_UART2_BASE;
  extern  MOCK_TYPE *mock_SSP1_BASE;
  extern  MOCK_TYPE *mock_MIL_STD_15531_BASE;
  extern  MOCK_TYPE *mock_MIL_STD_15532_BASE;
  extern  MOCK_TYPE *mock_POWER_BASE;
  extern  MOCK_TYPE *mock_WWDG_BASE;
  extern  MOCK_TYPE *mock_IWDG_BASE;
  extern  MOCK_TYPE *mock_TIMER1_BASE;
  extern  MOCK_TYPE *mock_TIMER2_BASE;
  extern  MOCK_TYPE *mock_TIMER3_BASE;
  extern  MOCK_TYPE *mock_ADC_BASE;
  extern  MOCK_TYPE *mock_DAC_BASE;
  extern  MOCK_TYPE *mock_TIMER4_BASE;
  extern  MOCK_TYPE *mock_SSP2_BASE;
  extern  MOCK_TYPE *mock_PORTA_BASE;
  extern  MOCK_TYPE *mock_PORTB_BASE;
  extern  MOCK_TYPE *mock_PORTC_BASE;
  extern  MOCK_TYPE *mock_PORTD_BASE;
  extern  MOCK_TYPE *mock_PORTE_BASE;
  extern  MOCK_TYPE *mock_ARINC429R_BASE;
  extern  MOCK_TYPE *mock_BKP_BASE;
  extern  MOCK_TYPE *mock_ARINC429T_BASE;
  extern  MOCK_TYPE *mock_PORTF_BASE;
  extern  MOCK_TYPE *mock_EBC_BASE;
  extern  MOCK_TYPE *mock_SSP3_BASE;
  extern  MOCK_TYPE *mock_ETHERNET1_BASE;
//undefine    
  #undef  MDR_CAN1_BASE
  #undef  MDR_CAN2_BASE
  #undef  MDR_USB_BASE
  #undef  MDR_EEPROM_BASE
  #undef  MDR_RST_CLK_BASE
  #undef  MDR_DMA_BASE
  #undef  MDR_UART1_BASE
  #undef  MDR_UART2_BASE
  #undef  MDR_SSP1_BASE
  #undef  MDR_MIL_STD_15531_BASE
  #undef  MDR_MIL_STD_15532_BASE
  #undef  MDR_POWER_BASE
  #undef  MDR_WWDG_BASE
  #undef  MDR_IWDG_BASE
  #undef  MDR_TIMER1_BASE
  #undef  MDR_TIMER2_BASE
  #undef  MDR_TIMER3_BASE
  #undef  MDR_ADC_BASE
  #undef  MDR_DAC_BASE
  #undef  MDR_TIMER4_BASE
  #undef  MDR_SSP2_BASE
  #undef  MDR_PORTA_BASE
  #undef  MDR_PORTB_BASE
  #undef  MDR_PORTC_BASE
  #undef  MDR_PORTD_BASE
  #undef  MDR_PORTE_BASE
  #undef  MDR_ARINC429R_BASE
  #undef  MDR_BKP_BASE
  #undef  MDR_ARINC429T_BASE
  #undef  MDR_PORTF_BASE
  #undef  MDR_EBC_BASE
  #undef  MDR_SSP3_BASE   
  #undef  MDR_ETHERNET1_BASE
//redefine
  #define MDR_CAN1_BASE             (mock_CAN1_BASE       )
  #define MDR_CAN2_BASE             (mock_CAN2_BASE       )
  #define MDR_USB_BASE              (mock_USB_BASE        )
  #define MDR_EEPROM_BASE           (mock_EEPROM_BASE     )
  #define MDR_RST_CLK_BASE          (mock_RST_CLK_BASE    )
  #define MDR_DMA_BASE              (mock_DMA_BASE        )
  #define MDR_UART1_BASE            (mock_UART1_BASE      )
  #define MDR_UART2_BASE            (mock_UART2_BASE      )
  #define MDR_SSP1_BASE             (mock_SSP1_BASE       )
  #define MDR_MIL_STD_15531_BASE    (mock_MIL_STD_15531_BASE)
  #define MDR_MIL_STD_15532_BASE    (mock_MIL_STD_15532_BASE)
  #define MDR_POWER_BASE            (mock_POWER_BASE      )
  #define MDR_WWDG_BASE             (mock_WWDG_BASE       )
  #define MDR_IWDG_BASE             (mock_IWDG_BASE       )
  #define MDR_TIMER1_BASE           (mock_TIMER1_BASE     )
  #define MDR_TIMER2_BASE           (mock_TIMER2_BASE     )
  #define MDR_TIMER3_BASE           (mock_TIMER3_BASE     )
  #define MDR_ADC_BASE              (mock_ADC_BASE        )
  #define MDR_DAC_BASE              (mock_DAC_BASE        )
  #define MDR_TIMER4_BASE           (mock_TIMER4_BASE     )
  #define MDR_SSP2_BASE             (mock_SSP2_BASE       )  
  #define MDR_PORTA_BASE            (mock_PORTA_BASE      )
  #define MDR_PORTB_BASE            (mock_PORTB_BASE      )
  #define MDR_PORTC_BASE            (mock_PORTC_BASE      )
  #define MDR_PORTD_BASE            (mock_PORTD_BASE      )
  #define MDR_PORTE_BASE            (mock_PORTE_BASE      )
  #define MDR_ARINC429R_BASE        (mock_ARINC429R_BASE  )
  #define MDR_BKP_BASE              (mock_BKP_BASE        )
  #define MDR_ARINC429T_BASE        (mock_ARINC429T_BASE  )
  #define MDR_PORTF_BASE            (mock_PORTF_BASE      )
  #define MDR_EBC_BASE              (mock_EBC_BASE        )
  #define MDR_SSP3_BASE             (mock_SSP3_BASE       )
  #define MDR_ETHERNET1_BASE        (mock_ETHERNET1_BASE  )
#endif


#endif // __TESTING_MDR1986VE1T_H
