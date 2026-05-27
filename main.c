#include "unity.h"
#include <stdio.h>
#include <stdint.h>

//=====================================================

void setUp(void) { }

void tearDown(void) { }

//=====================================================

void testNotEqualInts(void)
{
    TEST_ASSERT_EQUAL_INT(3983, 3983);
}

void testNotEqualInt8s(void)
{
    TEST_ASSERT_EQUAL_INT8(-1, -1);
}

//=====================================================

// not needed when using generate_test_runner.rb
int main(void) {
    UNITY_BEGIN();
    RUN_TEST(testNotEqualInts);
    RUN_TEST(testNotEqualInt8s);
    return UNITY_END();
}

