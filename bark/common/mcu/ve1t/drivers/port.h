/*!
*@file port.h
*@brief ‘айл объ¤влений драйвера обслуживани¤ портов микроконтроллера
*/

#ifndef _PORT_H_
#define  _PORT_H_

/*-----------------------------------------------------------------------------
            «аголовки
-----------------------------------------------------------------------------*/
#include "../core/MDR1986VE1T.h"
// #include "../../../typedefs.h"

/*-----------------------------------------------------------------------------
            “ипы
-----------------------------------------------------------------------------*/
typedef enum
{
  PORT_OE_IN = 0x0,
  PORT_OE_OUT = 0x1
}PORT_OE_TypeDef;

typedef enum
{
  PORT_PULL_UP_OFF = 0x0,
  PORT_PULL_UP_ON = 0x1
}PORT_PULL_UP_TypeDef;

typedef enum
{
  PORT_PULL_DOWN_OFF = 0x0,
  PORT_PULL_DOWN_ON = 0x1
}PORT_PULL_DOWN_TypeDef;

typedef enum
{
  PORT_PD_SHM_OFF = 0x0,
  PORT_PD_SHM_ON = 0x1
}PORT_PD_SHM_TypeDef;

typedef enum
{
  PORT_PD_DRIVER = 0x0,
  PORT_PD_OPEN = 0x1
}PORT_PD_TypeDef;

typedef enum
{
  PORT_GFEN_OFF = 0x0,
  PORT_GFEN_ON = 0x1
}PORT_GFEN_TypeDef;

typedef enum
{
  PORT_FUNC_PORT = 0x0,
  PORT_FUNC_MAIN = 0x1,
  PORT_FUNC_ALTER = 0x2,
  PORT_FUNC_OVERRID = 0x3
}PORT_FUNC_TypeDef;

typedef enum
{
  PORT_OUTPUT_OFF = 0x0,
  PORT_SPEED_SLOW = 0x1,
  PORT_SPEED_FAST = 0x2,
  PORT_SPEED_MAXFAST = 0x3
}PORT_SPEED_TypeDef;

typedef enum
{
  PORT_MODE_ANALOG = 0x0,
  PORT_MODE_DIGITAL = 0x1
}PORT_MODE_TypeDef;

typedef struct
{
  uint16_t PORT_Pin;
  PORT_OE_TypeDef PORT_OE;
  PORT_PULL_UP_TypeDef PORT_PULL_UP;
  PORT_PULL_DOWN_TypeDef PORT_PULL_DOWN;
  PORT_PD_SHM_TypeDef PORT_PD_SHM;
  PORT_PD_TypeDef PORT_PD;
  PORT_GFEN_TypeDef PORT_GFEN;
  PORT_FUNC_TypeDef PORT_FUNC;
  PORT_SPEED_TypeDef PORT_SPEED;
  PORT_MODE_TypeDef PORT_MODE;
}PORT_InitTypeDef;

typedef enum
{
  Bit_RESET = 0,
  Bit_SET
}BitAction;

/*-----------------------------------------------------------------------------
            ќпределени¤
-----------------------------------------------------------------------------*/
#define PORT_Pin_0              0x0001U
#define PORT_Pin_1              0x0002U
#define PORT_Pin_2              0x0004U
#define PORT_Pin_3              0x0008U
#define PORT_Pin_4              0x0010U
#define PORT_Pin_5              0x0020U
#define PORT_Pin_6              0x0040U
#define PORT_Pin_7              0x0080U
#define PORT_Pin_8              0x0100U
#define PORT_Pin_9              0x0200U
#define PORT_Pin_10             0x0400U
#define PORT_Pin_11             0x0800U
#define PORT_Pin_12             0x1000U
#define PORT_Pin_13             0x2000U
#define PORT_Pin_14             0x4000U
#define PORT_Pin_15             0x8000U
#define PORT_Pin_All            0xFFFFU

#define RST_CLK_PCLK_PORTA      (1 <<21)
#define RST_CLK_PCLK_PORTB      (1 <<22)
#define RST_CLK_PCLK_PORTC      (1 <<23)
#define RST_CLK_PCLK_PORTD      (1 <<24)
#define RST_CLK_PCLK_PORTE      (1 <<25)
#define RST_CLK_PCLK_PORTF      (1 <<29)

/*-----------------------------------------------------------------------------
            √лобальные переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            ¬нешние переменные
-----------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------
            √лобальные функции
-----------------------------------------------------------------------------*/
/*!
*@fn void port_init(MDR_PORT_TypeDef *PORTx, const PORT_InitTypeDef *PORT_InitStruct)
*@brief ‘ункци¤ инициализации порта ввода/вывода микроконтроллера
*/
void port_init(MDR_PORT_TypeDef *PORTx, const PORT_InitTypeDef *PORT_InitStruct);
/*!
*@fn void port_set_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@brief ‘ункци¤ установки выводов порта в лог. 1
*/
void port_set_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin);
/*!
*@fn void port_reset_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@brief ‘ункци¤ установки выводов порта в лог. 0
*/
void port_reset_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin);
/*!
*@fn uint8_t port_read_input_data_bit(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@brief ‘ункци¤ чтени¤ данных с вывода порта
*/
uint8_t port_read_input_data_bit(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin);
/*!
*@fn uint32_t port_read_input_data(MDR_PORT_TypeDef *PORTx)
*@brief ‘ункци¤ чтени¤ данных из порта
*/
uint32_t port_read_input_data(MDR_PORT_TypeDef *PORTx);
/*!
*@fn void port_struct_init(PORT_InitTypeDef *PORT_InitStruct)
*@brief ‘ункци¤ инициализации структуры настройки порта значени¤ми по умолчанию
*/
void port_struct_init(PORT_InitTypeDef *PORT_InitStruct);

#endif      /*End of _PORT_H_*/
