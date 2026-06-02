/* =========================================================================
    Unity - A Test Framework for C

    
========================================================================= */

#include "tests.hpp"
#include "coolspin_test.h"
#include "dac_test.h"
#include "timer_test.h"
#include "sys_ticks_test.h"
#include "f_inputs_test.h"
#include "fix_test.h"
#include "idc_test.h"
#include "tmr_cap_test.h"


void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

int main(void) 
{
    UNITY_BEGIN();
    
    coolspin_MAIN();
    dac_MAIN();
    timer_MAIN();
    sys_ticks_MAIN();
    fix_MAIN();
    f_inputs_MAIN();

    idc_MAIN();
    tmr_cap_MAIN();

    return UNITY_END();
}
