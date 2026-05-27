#ifndef TEST_HELPER_H
#define TEST_HELPER_H

///////////////////////////////////////////////////////////////////////////////

#define RESET_TESTED()              reset_tested_param()
#define SETUP_TESTED()              setup_tested_param()
#define UPDATE_TESTED()             update_tested_output_param()
#define GET_TESTED(PARAM)           (UPDATE_TESTED(), _TESTED(PARAM))

#define _TESTED(ELEM)               _tested_param[ELEM]

#define PRINT_TITLE_HELPER(P,T,F)   printf(P ":" T ":" F ":")
#define PRINT_TITLE(n)              PRINT_TITLE_HELPER(_PROJ_NAME_##n,_PTNU_NAME_##n,_FUNC_NAME_##n)
#define PRINT_PARAM(ELEM,SEP)       printf(#ELEM " = %u" SEP, _tested_param[ELEM])
#define PRINT_RESULT(STR,E,R)       printf(STR ": expect_Running = %u:", E); \
                                    printf(STR ": result_Running = %u:", R)

///////////////////////////////////////////////////////////////////////////////

#include "../bark/common/mcu/ve1t/core/MDR1986VE1T.h"

#define _MOCK_mREG(NAME)            mREG_NAME(NAME)
#define _MOCK_DEFINE(NAME)          MOCK_TYPE* MOCK_NAME(NAME)
#define _MOCK_SUBSTITUTE(NAME)      mREG_TYPE(NAME) mREG_NAME(NAME) = {0}; \
                                    MOCK_NAME(NAME) = (MOCK_TYPE*)&mREG_NAME(NAME)


///////////////////////////////////////////////////////////////////////////////



#endif // TEST_HELPER_H
