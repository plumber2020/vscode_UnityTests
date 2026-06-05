#ifndef TEST_HELPER_H
#define TEST_HELPER_H

#ifndef ENGINE_MODEL_CPP_
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/ctrl_engine/Control/mainDefs.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/ctrl_engine/Control/variables.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/low_level/msg_defs.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/low_level/d_outputs.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\common/mcu/ve1t/drivers/port.h"

  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/ctrl_engine/Control/coolspin.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\app/ctrl_engine/Control/timers.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\drivers/dac.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010\\drivers/sys_ticks.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010/app/low_level/f_inputs.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010/app/mem/fix.h"
  #include "U:\\bark-5v-Ver_1.0(2)_work\\vikm468332010/app/idc/idc.h"
#else
  #include "vikm468332010/app/ctrl_engine/Control/mainDefs.h"
  #include "vikm468332010/app/ctrl_engine/Control/variables.h"
  #include "vikm468332010/app/low_level/msg_defs.h"
  #include "vikm468332010/app/low_level/d_outputs.h"
  #include "common/mcu/ve1t/drivers/port.h"

  #include "vikm468332010/app/ctrl_engine/Control/coolspin.h"
  #include "vikm468332010/app/ctrl_engine/Control/timers.h"
  #include "vikm468332010/drivers/dac.h"
  #include "vikm468332010/drivers/sys_ticks.h"
  #include "vikm468332010/app/low_level/f_inputs.h"
  #include "vikm468332010/app/mem/fix.h"
  #include "vikm468332010/app/idc/idc.h"
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef ENGINE_MODEL_CPP_
    #define ONLY_TEST_ASSERT
#endif

#ifdef ONLY_TEST_ASSERT
#define PRINT_ONLY_TEST_ASSERT(ASSERTTYPE)            \
    TEST_ASSERT_EQUAL_ ## ASSERTTYPE _ARRAY(          \
        expected_result, result, ARRAY_SIZE(result)); \
    return;
    // TEST_ASSERT_EQUAL_##ASSERTTYPE(expected_result[0], result[0]);       \
    // TEST_ASSERT_EQUAL_##ASSERTTYPE(expected_result[1], result[1]);       \
#else
#define PRINT_ONLY_TEST_ASSERT(ASSERTTYPE) 
#endif

///////////////////////////////////////////////////////////////////////////////

#define RESET_TESTED()              reset_tested_param()
#define SETUP_TESTED()              setup_tested_param()
#define UPDATE_TESTED()             update_tested_output_param()
#define GET_TESTED(PARAM)           (UPDATE_TESTED(), _TESTED(PARAM))

#define _TESTED(ELEM)               _tested_param[ELEM]

#define PRINT_TITLE_HELPER(P,T,F)   printf(P ":" T ":" F ":")
#define PRINT_TITLE(n)              PRINT_TITLE_HELPER(_PROJ_NAME_##n,_PTNU_NAME_##n,_FUNC_NAME_##n)
#define PRINT_VALUE(DATA,SEP)       printf(#DATA " = %u" SEP, DATA)
#define PRINT_PARAM(ELEM,SEP)       printf(#ELEM " = %u" SEP, _tested_param[ELEM])
#define PRINT_RESULT(STR,E,R)       printf(STR ": expect_Running = %u:", E); \
                                    printf(STR ": result_Running = %u:", R)
#define PRINT_iRESULT(STR,E,R)      printf(STR ": expect_Running = %d:", E); \
                                    printf(STR ": result_Running = %d:", R)
#define PRINT_uRESULT(STR,E,R)      printf(STR ": expect_Running = %u:", E); \
                                    printf(STR ": result_Running = %u:", R)
#define PRINT_fRESULT(STR,E,R)      printf(STR ": expect_Running = %f:", E); \
                                    printf(STR ": result_Running = %f:", R)
#define PRINT_xRESULT(STR,E,R)      printf(STR ": expect_Running = %x:", E); \
                                    printf(STR ": result_Running = %x:", R)
#define PRINT_pRESULT(STR,E,R)      printf(STR ": expect_Running = %p:", E); \
                                    printf(STR ": result_Running = %p:", R)

///////////////////////////////////////////////////////////////////////////////
#ifndef ENGINE_MODEL_CPP_
#define MOCK_DEFINE(REGISTER_NAME)
#else
  typedef MDR_CAN_TypeDef           MDR_CAN1_TypeDef;
  typedef MDR_CAN_TypeDef           MDR_CAN2_TypeDef;
  typedef MDR_UART_TypeDef          MDR_UART1_TypeDef;
  typedef MDR_UART_TypeDef          MDR_UART2_TypeDef;
  typedef MDR_MIL_STD_1553_TypeDef  MDR_MIL_STD_15531_TypeDef;
  typedef MDR_MIL_STD_1553_TypeDef  MDR_MIL_STD_15532_TypeDef;
  typedef MDR_TIMER_TypeDef         MDR_TIMER1_TypeDef;
  typedef MDR_TIMER_TypeDef         MDR_TIMER2_TypeDef;
  typedef MDR_TIMER_TypeDef         MDR_TIMER3_TypeDef;
  typedef MDR_TIMER_TypeDef         MDR_TIMER4_TypeDef;
  typedef MDR_SSP_TypeDef           MDR_SSP1_TypeDef;
  typedef MDR_SSP_TypeDef           MDR_SSP2_TypeDef;
  typedef MDR_SSP_TypeDef           MDR_SSP3_TypeDef;
  typedef MDR_PORT_TypeDef          MDR_PORTA_TypeDef;
  typedef MDR_PORT_TypeDef          MDR_PORTB_TypeDef;
  typedef MDR_PORT_TypeDef          MDR_PORTC_TypeDef;
  typedef MDR_PORT_TypeDef          MDR_PORTD_TypeDef;
  typedef MDR_PORT_TypeDef          MDR_PORTE_TypeDef; 
  typedef MDR_PORT_TypeDef          MDR_PORTF_TypeDef; 
  typedef MDR_ETHERNET_TypeDef      MDR_ETHERNET1_TypeDef;

  #define MDR_NAME(NAME)    _MERGE3(MDR_,NAME,_BASE)
  #define mock_NAME(NAME)   _MERGE2(mock_,NAME)
  #define mock_TYPE(NAME)   _MERGE3(MDR_,NAME,_TypeDef)

  #define MOCK_DEFINE(REGISTER_NAME)  \
      mock_TYPE(REGISTER_NAME) mock_NAME(REGISTER_NAME) = {0}; \
      MDR_NAME(REGISTER_NAME) = &mock_NAME(REGISTER_NAME)

      

#endif // ENGINE_MODEL_CPP_
#endif // TEST_HELPER_H
