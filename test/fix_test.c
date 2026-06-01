/**
 * @file  fix_test.c
 * @brief Функции обработки 8-битного беззнакового параметра
 * 
 */
#include "fix_test.h"
#include "fix_test.hpp"


void fix_MAIN(void)
{
#if !defined(coverageTest)
  RUN_TEST(fix_test_1_001);
  RUN_TEST(fix_test_2_001);
  RUN_TEST(fix_test_3_001);
  RUN_TEST(fix_test_4_001);
#else
  fix_test_1_001();
  fix_test_2_001();
  fix_test_3_001();
  fix_test_4_001();
#endif
}

typedef
struct NotPacked {
    char a;                           // 1 байт:  0xXXXX
             int16_t  val_int16[2];   // 4 байта: 0xXXXX + 1
    char b;                           // 1 байт:  0xXXXX + 5
             uint16_t val_uint16[2];  // 4 байта: 0xXXXX + 6
    char c;                           // 1 байт:  0xXXXX + 10
             uint32_t val_uint32[2];  // 8 байта: 0xXXXX + 11
    char d;                           // 1 байт:  0xXXXX + 19
             float    val_float[2];   // 8 байта: 0xXXXX + 20
} NotPacked_t;                           // ИТОГО: 36 байта --> 28 байт с __packed 

  NotPacked_t testStruct = { 
    'I', 42, -42,
    'U', 42,  UINT16_MAX,
    'U', 42,  UINT32_MAX,
    'F', 42.42f,  __FLT_MAX__
  };

typedef
struct Packed {
    char a;                           // 1 байт:  0xXXXX
    __packed int16_t  val_int16[2];   // 4 байта: 0xXXXX + 1
    char b;                           // 1 байт:  0xXXXX + 5
    __packed uint16_t val_uint16[2];  // 4 байта: 0xXXXX + 6
    char c;                           // 1 байт:  0xXXXX + 10
    __packed uint32_t val_uint32[2];  // 8 байта: 0xXXXX + 11
    char d;                           // 1 байт:  0xXXXX + 19
    __packed float    val_float[2];   // 8 байта: 0xXXXX + 20
} Packed_t;                           // ИТОГО: 36 байта --> 28 байт с __packed 

  Packed_t testStructPacked = { 
    'I', 42, -42,
    'U', 42,  UINT16_MAX,
    'U', 42,  UINT32_MAX,
    'F', 42.42f,  -42.42f
  };


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief 
 * @details ПТНУ087 Чтение 8-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_1_001(void)
{
  int16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr(&testStructPacked.val_int16[0]);
  result[1] = getByPtr(&testStructPacked.val_int16[1]);

  // printf("sizeof = %lu\n", sizeof(NotPacked_t));
  // printf("sizeof = %lu\n", sizeof(Packed_t));

  //ASSERT
  expected_result[0] = testStructPacked.val_int16[0];
  expected_result[1] = testStructPacked.val_int16[1];

  PRINT_ONLY_TEST_ASSERT(INT16);
  #if !defined(coverageTest)
    PRINT_TITLE(1);
    printf("FIX_VALUE_POSITIVE" " = %d" ",", testStructPacked.val_int16[0]);
    printf("FIX_VALUE_NEGATIVE" " = %d" ":", testStructPacked.val_int16[1]);
    TEST_ASSERT_EQUAL_INT16(expected_result[0], result[0]);
    PRINT_iRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_INT16(expected_result[1], result[1]);
    PRINT_iRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief 
 * @details ПТНУ088 Чтение 16-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_2_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr_16U(&testStructPacked.val_uint16[0]);
  result[1] = getByPtr_16U(&testStructPacked.val_uint16[1]);

  //ASSERT
  expected_result[0] =  testStructPacked.val_uint16[0];
  expected_result[1] =  testStructPacked.val_uint16[1];
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    printf("FIX_VALUE" " = %u" ",", testStructPacked.val_uint16[0]);
    printf("FIX_VALUE_MAXIMUM" " = %u" ":", testStructPacked.val_uint16[1]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_uRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_uRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief fix_test_3_001
 * @details ПТНУ089 Чтение 32-битного беззнакового параметра
 * @param   
 * @return  
 */
void fix_test_3_001(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr_32U(&testStructPacked.val_uint32[0]);
  result[1] = getByPtr_32U(&testStructPacked.val_uint32[1]);

  //ASSERT
  expected_result[0] =  testStructPacked.val_uint32[0];
  expected_result[1] =  testStructPacked.val_uint32[1];
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    printf("FIX_VALUE" " = %u" ",", testStructPacked.val_uint32[0]);
    printf("FIX_VALUE_MAXIMUM" " = %u" ":", testStructPacked.val_uint32[1]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_uRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[1], result[1]);
    PRINT_uRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief fix_test_4_001
 * @details ПТНУ081 Копирование параметров типа float
 * @param   
 * @return  
 */
void fix_test_4_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtrF(&testStructPacked.val_float[0]);
  result[1] = getByPtrF(&testStructPacked.val_float[1]);

  //ASSERT
  expected_result[0] = testStructPacked.val_float[0];
  expected_result[1] = testStructPacked.val_float[1];
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(1);
    printf("FIX_VALUE" " = %f" ",", testStructPacked.val_float[0]);
    printf("FIX_VALUE_MAXIMUM" " = %f" ":", testStructPacked.val_float[1]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}
