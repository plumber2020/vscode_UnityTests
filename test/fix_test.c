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
  RUN_TEST(fix_test_322_001);
  RUN_TEST(fix_test_323_001);
  RUN_TEST(fix_test_324_001);
  RUN_TEST(fix_test_325_001);
#else
  fix_test_322_001();
  fix_test_323_001();
  fix_test_324_001();
  fix_test_325_001();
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
} NotPacked_t;                        // ИТОГО: 36 байта --> 28 байт с __packed 

  NotPacked_t testStruct_NoPack = { 
    'I', 42, -42,
    'U', 1000,  UINT16_MAX,
    'U', 1000,  UINT32_MAX,
    'F', 42.42f,  -42.42f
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

  Packed_t testStruct_Packed = { 
    'I', 42, -42,
    'U', 1000,  UINT16_MAX,
    'U', 1000,  UINT32_MAX,
    'F', 42.42f,  -42.42f
  };


///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
//TEST_FUNCTION

/**
 * @brief fix_test_322_001
 * @details ПТНУ087 Чтение 8-битного беззнакового параметра
 * @param   testStruct_NoPack.val_int16 = (uint8)42 - в непакованной структуре
 * @param   testStruct_Packed.val_int16 = (uint8)42 - в пакованной структуре
 * @return  result = 42 - значение, полученное из непакованной структуры
 * @return  result = 42 - значение, полученное из пакованной структуры
 */
void fix_test_322_001(void)
{
  int16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr(&testStruct_NoPack.val_int16[0]);
  result[1] = getByPtr(&testStruct_Packed.val_int16[0]);

  // !!! иногда размер структур совпадает !!! т.е. по умолчанию делается __packed
  // printf("sizeof = %lu\n", sizeof(NotPacked_t));
  // printf("sizeof = %lu\n", sizeof(Packed_t));

  //ASSERT
  expected_result[0] = testStruct_NoPack.val_int16[0];
  expected_result[1] = testStruct_Packed.val_int16[0];

  PRINT_ONLY_TEST_ASSERT(INT16);
  #if !defined(coverageTest)
    PRINT_TITLE(322);
    printf("FIX_VALUE_NoPack" " = %d" ",", testStruct_NoPack.val_int16[0]);
    printf("FIX_VALUE_Packed" " = %d" ":", testStruct_Packed.val_int16[1]);
    TEST_ASSERT_EQUAL_INT16(expected_result[0], result[0]);
    PRINT_iRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_INT16(expected_result[1], result[1]);
    PRINT_iRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief fix_test_323_001
 * @details ПТНУ088 Чтение 16-битного беззнакового параметра
 * @param   testStruct_NoPack.val_uint16 = 1000 - в непакованной структуре
 * @param   testStruct_Packed.val_uint16 = 1000 - в пакованной структуре
 * @return  result = 1000 - значение, полученное из непакованной структуры
 * @return  result = 1000 - значение, полученное из пакованной структуры
 */
void fix_test_323_001(void)
{
  uint16 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr_16U(&testStruct_NoPack.val_uint16[0]);
  result[1] = getByPtr_16U(&testStruct_Packed.val_uint16[1]);

  //ASSERT
  expected_result[0] =  testStruct_Packed.val_uint16[0];
  expected_result[1] =  testStruct_Packed.val_uint16[1];
  PRINT_ONLY_TEST_ASSERT(UINT16);

  #if !defined(coverageTest)
    PRINT_TITLE(323);
    printf("FIX_VALUE_NoPack" " = %u" ",", testStruct_Packed.val_uint16[0]);
    printf("FIX_VALUE_Packed" " = %u" ":", testStruct_Packed.val_uint16[1]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[0], result[0]);
    PRINT_uRESULT("uint16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT16(expected_result[1], result[1]);
    PRINT_uRESULT("uint16 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief fix_test_324_001
 * @details ПТНУ089 Чтение 32-битного беззнакового параметра
 * @param   testStruct_NoPack.val_uint32 = 100.000 - в непакованной структуре
 * @param   testStruct_Packed.val_uint32 = 100.000 - в пакованной структуре
 * @return  result = 100.000 - значение, полученное из непакованной структуры
 * @return  result = 100.000 - значение, полученное из пакованной структуры
 */
void fix_test_324_001(void)
{
  uint32 result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtr_32U(&testStruct_NoPack.val_uint32[0]);
  result[1] = getByPtr_32U(&testStruct_Packed.val_uint32[1]);

  //ASSERT
  expected_result[0] =  testStruct_NoPack.val_uint32[0];
  expected_result[1] =  testStruct_Packed.val_uint32[1];
  PRINT_ONLY_TEST_ASSERT(UINT32);

  #if !defined(coverageTest)
    PRINT_TITLE(324);
    printf("FIX_VALUE_NoPack" " = %u" ",", testStruct_NoPack.val_uint32[0]);
    printf("FIX_VALUE_Packed" " = %u" ":", testStruct_Packed.val_uint32[1]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[0], result[0]);
    PRINT_uRESULT("uint32 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_UINT32(expected_result[1], result[1]);
    PRINT_uRESULT("uint32 VALUE", expected_result[1], result[1]);
  #endif

}

/**
 * @brief fix_test_325_001
 * @details ПТНУ081 Копирование параметров типа float
 * @param   testStruct_NoPack.val_float = 42.42f - в непакованной структуре
 * @param   testStruct_Packed.val_float = 42.42f - в пакованной структуре
 * @return  result = 42.42f - значение, полученное из непакованной структуры
 * @return  result = 42.42f - значение, полученное из пакованной структуры
 */
void fix_test_325_001(void)
{
  float result[2] = {0}, expected_result[2] = {0};

  //ARRANGE

  //ACT
  result[0] = getByPtrF(&testStruct_NoPack.val_float[0]);
  result[1] = getByPtrF(&testStruct_Packed.val_float[1]);

  //ASSERT
  expected_result[0] = testStruct_NoPack.val_float[0];
  expected_result[1] = testStruct_Packed.val_float[1];
  PRINT_ONLY_TEST_ASSERT(FLOAT);

  #if !defined(coverageTest)
    PRINT_TITLE(325);
    printf("FIX_VALUE_NoPack" " = %f" ",", testStruct_NoPack.val_float[0]);
    printf("FIX_VALUE_Packed" " = %f" ":", testStruct_Packed.val_float[1]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[0], result[0]);
    PRINT_fRESULT("int16 VALUE", expected_result[0], result[0]);
    TEST_ASSERT_EQUAL_FLOAT(expected_result[1], result[1]);
    PRINT_fRESULT("int16 VALUE", expected_result[1], result[1]);
  #endif

}
