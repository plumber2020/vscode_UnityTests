/* =========================================================================
    Unity - A Test Framework for C

    
========================================================================= */

#include "tests.hpp"
#include "coolspin_test.h"
#include "dac_test.h"
#include "timer_test.h"
#include "sys_ticks_test.h"

_MOCK_DEFINE(RST_CLK);
_MOCK_DEFINE(PORTE);
_MOCK_DEFINE(DAC);
_MOCK_DEFINE(TIMER2);


void setUp(void) {
    // set stuff up here
}

void tearDown(void) {
    // clean stuff up here
}

int main(void) {
    UNITY_BEGIN();
    coolspin_MAIN();
    dac_MAIN();
    timer_MAIN();
    sys_ticks_MAIN();
    return UNITY_END();
}
