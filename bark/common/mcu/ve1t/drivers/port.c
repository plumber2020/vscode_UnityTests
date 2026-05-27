/*!
*@file port.c
*@brief ‘айл реализации функций драйвера обслуживани¤ портов микроконтроллера
*/

/*------------------------------------------------------------------------------
        «аголовки
-------------------------------------------------------------------------------*/
#include "port.h"


/*------------------------------------------------------------------------------
        Ћокальные определени¤
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        √лобальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        ¬нешние переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Ћокальные переменные
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Ћокальные функции (объ¤влени¤)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        Ћокальные функции (реализаци¤)
-------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------
        √лобальные функции
-------------------------------------------------------------------------------*/
/*!
*@fn void port_init(MDR_PORT_TypeDef *PORTx, const PORT_InitTypeDef *PORT_InitStruct)
*@param MDR_PORT_TypeDef* PORTx
*@param
*@return
*/
void port_init(MDR_PORT_TypeDef *PORTx, const PORT_InitTypeDef *PORT_InitStruct)
{
	/* Ћокальные переменные */
	uint32_t tmpreg_OE;
	uint32_t tmpreg_FUNC;
	uint32_t tmpreg_ANALOG;
	uint32_t tmpreg_PULL;
	uint32_t tmpreg_PD;
	uint32_t tmpreg_PWR;
	uint32_t tmpreg_GFEN;
	uint32_t portpin, pos, mask_s, mask_l, mask_d;
	
	tmpreg_OE = PORTx->OE;
	tmpreg_FUNC = PORTx->FUNC;
	tmpreg_ANALOG = PORTx->ANALOG;
	tmpreg_PULL = PORTx->PULL;
	tmpreg_PD = PORTx->PD;
	tmpreg_PWR = PORTx->PWR;
	tmpreg_GFEN = PORTx->GFEN;

	pos = 0;
	mask_s = 0x0001;
	mask_l = 0x00000003;
	mask_d = 0x00010001;
	for (portpin = PORT_InitStruct->PORT_Pin; portpin; portpin >>= 1)
	{
		if (portpin & 0x1)
		{
			tmpreg_OE = (tmpreg_OE & ~mask_s) | (PORT_InitStruct->PORT_OE <<  pos);
			tmpreg_FUNC = (tmpreg_FUNC & ~mask_l) | (PORT_InitStruct->PORT_FUNC << (pos*2));
			tmpreg_ANALOG = (tmpreg_ANALOG & ~mask_s) | (PORT_InitStruct->PORT_MODE <<  pos);
			tmpreg_PULL = (tmpreg_PULL & ~mask_d) | (PORT_InitStruct->PORT_PULL_UP << (pos + 16))
							| (PORT_InitStruct->PORT_PULL_DOWN <<  pos);
			tmpreg_PD = (tmpreg_PD & ~mask_d) | (PORT_InitStruct->PORT_PD_SHM << (pos + 16))
							| (PORT_InitStruct->PORT_PD <<  pos);
			tmpreg_PWR = (tmpreg_PWR & ~mask_l) | (PORT_InitStruct->PORT_SPEED << (pos*2));
			tmpreg_GFEN = (tmpreg_GFEN & ~mask_s) | (PORT_InitStruct->PORT_GFEN <<  pos);
		}
		mask_s <<= 1;
		mask_l <<= 2;
		mask_d <<= 1;
		pos++;
	}

	PORTx->OE = tmpreg_OE;
	PORTx->FUNC = tmpreg_FUNC;
	PORTx->ANALOG = tmpreg_ANALOG;
	PORTx->PULL = tmpreg_PULL;
	PORTx->PD = tmpreg_PD;
	PORTx->PWR = tmpreg_PWR;
	PORTx->GFEN = tmpreg_GFEN;
}

/*!
*@fn void port_set_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@param MDR_PORT_TypeDef *PORTx - порт, выводы которого устанавливаютс¤ в лог. 1
*@param uint32_t PORT_Pin - устанавливаемые в лог. 1 выводы
*@return нет
*/
void port_set_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
{
	PORTx->SETTX = PORT_Pin;
}

/*!
*@fn void port_reset_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@param MDR_PORT_TypeDef *PORTx - порт, выводы которого устанавливаютс¤ в лог. 0
*@param uint32_t PORT_Pin - устанавливаемые в лог. 0 выводы порта
*@return нет
*/
void port_reset_bits(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
{
	PORTx->CLRTX = PORT_Pin;
}

/*!
*@fn uint8_t port_read_input_data_bit(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
*@param MDR_PORT_TypeDef* PORTx - порт, бит данных которого читаютс¤
*@param uint32_t PORT_Pin - номер читаемого вывода порта
*@return причитанные данные
*/
uint8_t port_read_input_data_bit(MDR_PORT_TypeDef *PORTx, uint32_t PORT_Pin)
{
	uint8_t bitstatus;

	if ((PORTx->RXTX & PORT_Pin) != Bit_RESET)
	{
		bitstatus = (uint8_t)Bit_SET;
	}
	else
	{
		bitstatus = (uint8_t)Bit_RESET;
	}
	return bitstatus;
}

/*!
*@fn uint32_t port_read_input_data(MDR_PORT_TypeDef *PORTx)
*@param MDR_PORT_TypeDef* PORTx - порт, данные которого читаютс¤
*@return прочитанные данные
*/
uint32_t port_read_input_data(MDR_PORT_TypeDef *PORTx)
{
	return (PORTx->RXTX);
}

/*!
*@fn void port_struct_init(PORT_InitTypeDef *PORT_InitStruct)
*@param PORT_InitTypeDef *PORT_InitStruct - указатель на структуру настройки порта
*@return нет
*/
void port_struct_init(PORT_InitTypeDef *PORT_InitStruct)
{
	/* Reset PORT initialization structure parameters values */
	PORT_InitStruct->PORT_Pin = PORT_Pin_All;
	PORT_InitStruct->PORT_OE = PORT_OE_IN;
	PORT_InitStruct->PORT_PULL_UP = PORT_PULL_UP_OFF;
	PORT_InitStruct->PORT_PULL_DOWN = PORT_PULL_DOWN_OFF;
	PORT_InitStruct->PORT_PD_SHM = PORT_PD_SHM_OFF;
	PORT_InitStruct->PORT_PD = PORT_PD_DRIVER;
	PORT_InitStruct->PORT_GFEN = PORT_GFEN_OFF;
	PORT_InitStruct->PORT_FUNC = PORT_FUNC_PORT;
	PORT_InitStruct->PORT_SPEED = PORT_OUTPUT_OFF;
	PORT_InitStruct->PORT_MODE = PORT_MODE_ANALOG;
}
