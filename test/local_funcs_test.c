#if(0)
/**
 * @file local_funcs_test.c
 * 
 */
#include "local_funcs_test.h"
#define coverageTest

#define FLT_MAX 3.402823E+38

/**
 * @brief reset_bell_func
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_bell_func(void)
{
    // Функция bell_func не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_bell_func
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции bell_func()
 * @param x - входное значение
 * @param result - результат функции bell_func
 * @return void
 */
static void print_bell_func(float x, float result)
{
	printf("x = %f:", x);
}

/**
 * @brief bell_func_test_1 - ПТНУ432
 * @details x = 0.
 * В центре колоколообразной функции должно быть максимальное значение (близкое к 1).
 * @param x = 0.0 - входное значение
 * @return result = 1.0
 */
void bell_func_test_1(void)
{
    reset_bell_func();

    float x = 0.0f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, result);
    printf("result = 0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_2 - ПТНУ432
 * @details x = 1.0 (верхняя граница).
 * На границе функция должна вернуть малое значение (близкое к 0).
 * @param x = 1.0 - входное значение (граница)
 * @return result = 0.000005
 */
void bell_func_test_2(void)
{
    float x = 1.0f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, result);
    printf("result = 0.000005:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_3 - ПТНУ432
 * @details  x = -1.0 (нижняя граница).
 * На границе функция должна вернуть малое значение (близкое к 0).
 * @param x = -1.0 
 * @return result = 0.000005
 */
void bell_func_test_3(void)
{
    float x = -1.0f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 0.0f, result);
    printf("result = 0.000005:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_4 - ПТНУ432
 * @details x > 1.0.
 * Вне диапазона [-1, 1] функция должна вернуть 0.
 * @param x = 1.5 - входное значение (вне диапазона)
 * @return result = 0.0
 */
void bell_func_test_4(void)
{
    float x = 1.5f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_5 - ПТНУ432
 * @details x < -1.0.
 * Вне диапазона [-1, 1] функция должна вернуть 0.
 * @param x = -1.5 - входное значение (вне диапазона)
 * @return result = 0.0
 */
void bell_func_test_5(void)
{
    float x = -1.5f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_6 - ПТНУ432
 * @details Проверка функции bell_func при положительном значении внутри диапазона.
 * Функция должна вернуть значение больше 0 и меньше максимума.
 * @param x = 0.5 - входное значение (в диапазоне)
 * @return result > 0 и result < 1
 */
void bell_func_test_6(void)
{
    float x = 0.5f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_TRUE(result > 0.0f && result < 1.0f);
    printf("result = 0.511875:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_7 - ПТНУ432
 * @details Проверка функции bell_func при отрицательном значении внутри диапазона.
 * Функция должна вернуть значение больше 0 и меньше максимума.
 * @param x = -0.5 - входное значение (в диапазоне)
 * @return result > 0 и result < 1
 */
void bell_func_test_7(void)
{
    float x = -0.5f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_TRUE(result > 0.0f && result < 1.0f);
    printf("result = 0.511875:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_8 - ПТНУ432
 * @details Проверка функции bell_func при большом положительном значении.
 * @param x = 100.0 - входное значение (далеко вне диапазона)
 * @return result = 0.0
 */
void bell_func_test_8(void)
{
    float x = 100.0f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_9 - ПТНУ432
 * @details Проверка функции bell_func при очень большом отрицательном значении.
 * @param x = -100.0 - входное значение (далеко вне диапазона)
 * @return result = 0.0
 */
void bell_func_test_9(void)
{
    float x = -100.0f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_10 - ПТНУ432
 * @details Проверка функции bell_func при значении чуть больше верхней границы.
 * Проверка граничного условия x > 1.
 * @param x = 1.001 - входное значение (чуть больше 1)
 * @return result = 0.0
 */
void bell_func_test_10(void)
{
    float x = 1.001f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_11 - ПТНУ432
 * @details Проверка функции bell_func при значении меньше нижней границы.
 * Проверка граничного условия x < -1.
 * @param x = -1.001 - входное значение (меньше -1)
 * @return result = 0.0
 */
void bell_func_test_11(void)
{
    float x = -1.001f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_12 - ПТНУ432
 * @details Проверка функции bell_func при очень малом положительном значении.
 * @param x = 0.001 - входное значение (около нуля)
 * @return result = 0.999987
 */
void bell_func_test_12(void)
{
    float x = 0.001f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, result);
    printf("result = 0.999987:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_13 - ПТНУ432
 * @details Проверка функции bell_func при значении близком к верхней границе изнутри.
 * @param x = 0.999 - входное значение (чуть меньше 1)
 * @return result > 0 
 */
void bell_func_test_13(void)
{
    float x = 0.999f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_TRUE(result >= 0.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 0.0f, result);
    printf("result = 0.000030:result = %f:", result);
#endif
}

/**
 * @brief bell_func_test_14 - ПТНУ432
 * @details Проверка функции bell_func при значении близком к нижней границе изнутри.
 * @param x = -0.999 - входное значение (чуть больше -1)
 * @return result > 0 
 */
void bell_func_test_14(void)
{
    float x = -0.999f;
    float result = bell_func(x);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ432:bell_func:");
    print_bell_func(x, result);
    TEST_ASSERT_TRUE(result >= 0.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 0.0f, result);
    printf("result = 0.000030:result = %f:", result);
#endif
}

/**
 * @brief bell_func_MAIN
 * @details Запуск всех тестов функции bell_func()
 */
void bell_func_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(bell_func_test_1);
    RUN_TEST(bell_func_test_2);
    RUN_TEST(bell_func_test_3);
    RUN_TEST(bell_func_test_4);
    RUN_TEST(bell_func_test_5);
    RUN_TEST(bell_func_test_6);
    RUN_TEST(bell_func_test_7);
    RUN_TEST(bell_func_test_8);
    RUN_TEST(bell_func_test_9);
    RUN_TEST(bell_func_test_10);
    RUN_TEST(bell_func_test_11);
    RUN_TEST(bell_func_test_12);
    RUN_TEST(bell_func_test_13);
    RUN_TEST(bell_func_test_14);
  //  RUN_TEST(bell_func_test_15);
#else
    bell_func_test_1();
    bell_func_test_2();
    bell_func_test_3();
    bell_func_test_4();
    bell_func_test_5();
    bell_func_test_6();
    bell_func_test_7();
    bell_func_test_8();
    bell_func_test_9();
    bell_func_test_10();
    bell_func_test_11();
    bell_func_test_12();
    bell_func_test_13();
    bell_func_test_14();
   // bell_func_test_15();
#endif
}

/**
 * @brief reset_dead_zone
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_dead_zone(void)
{
    // Функция dead_zone не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_dead_zone
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции dead_zone()
 * @param x - входное значение
 * @param eps - ширина зоны нечувствительности
 * @param result - результат функции dead_zone
 * @return void
 */
static void print_dead_zone(float x, float eps)
{
    printf("x = %f, ", x);
		printf("eps = %f:", eps);
}

/**
 * @brief dead_zone_test_1 - ПТНУ433
 * @details x = 0, eps = 1.
 * @param x = 0.0   - Входное значение
 * @param eps = 1.0 - ширина зоны нечувствительности
 * @return result = 0.0
 */
void dead_zone_test_1(void)
{
    reset_dead_zone();

    float x = 0.0f;
    float eps = 1.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_2 - ПТНУ433
 * @details Проверка функции dead_zone при x > eps.
 * Выше зоны нечувствительности функция должна вернуть x - eps.
 * @param x = 5.0 - входное значение (больше eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 3.0 (5.0 - 2.0)
 */
void dead_zone_test_2(void)
{
    float x = 5.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x - eps, result);
    printf("result = 3.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_3 - ПТНУ433
 * @details Проверка функции dead_zone при x < -eps.
 * Ниже зоны нечувствительности функция должна вернуть x + eps.
 * @param x = -5.0 - входное значение (меньше -eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = -3.0 (-5.0 + 2.0)
 */
void dead_zone_test_3(void)
{
    float x = -5.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x + eps, result);
    printf("result = -3.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_4 - ПТНУ433
 * @details Проверка функции dead_zone на верхней границе зоны (x = eps).
 * На границе функция должна вернуть 0 (условие x > eps не выполнено).
 * @param x = 2.0 - входное значение (равно eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 0.0
 */
void dead_zone_test_4(void)
{
    float x = 2.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_5 - ПТНУ433
 * @details Проверка функции dead_zone на нижней границе зоны (x = -eps).
 * На границе функция должна вернуть 0 (условие x < -eps не выполнено).
 * @param x = -2.0 - входное значение (равно -eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 0.0
 */
void dead_zone_test_5(void)
{
    float x = -2.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_6 - ПТНУ433
 * @details Проверка функции dead_zone при x чуть больше eps.
 * Проверка входа в условие x > eps.
 * @param x = 2.001 - входное значение (чуть больше eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 0.001 (2.001 - 2.0)
 */
void dead_zone_test_6(void)
{
    float x = 2.001f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x - eps, result);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.001f, result);
    printf("result = 0.001:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_7 - ПТНУ433
 * @details Проверка функции dead_zone при x чуть меньше -eps.
 * Проверка входа в условие x < -eps.
 * @param x = -2.001 - входное значение (чуть меньше -eps)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = -0.001 (-2.001 + 2.0)
 */
void dead_zone_test_7(void)
{
    float x = -2.001f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x + eps, result);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -0.001f, result);
    printf("result = -0.001:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_8 - ПТНУ433
 * @details Проверка функции dead_zone с нулевой зоной нечувствительности (eps = 0).
 * При eps = 0 функция должна вернуть x (если x != 0).
 * @param x = 5.0 - входное значение
 * @param eps = 0.0 - нулевая зона нечувствительности
 * @return result = 5.0
 */
void dead_zone_test_8(void)
{
    float x = 5.0f;
    float eps = 0.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_9 - ПТНУ433
 * @details Проверка функции dead_zone с отрицательным значением и нулевым eps.
 * @param x = -5.0 - входное значение
 * @param eps = 0.0 - нулевая зона нечувствительности
 * @return result = -5.0
 */
void dead_zone_test_9(void)
{
    float x = -5.0f;
    float eps = 0.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x, result);
    printf("result = -5.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_10 - ПТНУ433
 * @details Проверка функции dead_zone внутри зоны с положительным значением.
 * @param x = 1.0 - входное значение (внутри зоны)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 0.0
 */
void dead_zone_test_10(void)
{
    float x = 1.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_11 - ПТНУ433
 * @details Проверка функции dead_zone внутри зоны с отрицательным значением.
 * @param x = -1.0 - входное значение (внутри зоны)
 * @param eps = 2.0 - ширина зоны нечувствительности
 * @return result = 0.0
 */
void dead_zone_test_11(void)
{
    float x = -1.0f;
    float eps = 2.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_12 - ПТНУ433
 * @details Проверка функции dead_zone с большими значениями.
 * @param x = 100.0 - большое входное значение
 * @param eps = 10.0 - ширина зоны нечувствительности
 * @return result = 90.0 (100.0 - 10.0)
 */
void dead_zone_test_12(void)
{
    float x = 100.0f;
    float eps = 10.0f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x - eps, result);
    printf("result = 90.0:result = %f:", result);
#endif
}

/**
 * @brief dead_zone_test_13 - ПТНУ433
 * @details Проверка функции dead_zone с очень малым eps.
 * @param x = 1.0 - входное значение
 * @param eps = 0.001 - очень малая зона нечувствительности
 * @return result = 0.999 (1.0 - 0.001)
 */
void dead_zone_test_13(void)
{
    float x = 1.0f;
    float eps = 0.001f;
    float result = dead_zone(x, eps);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ433:dead_zone:");
    print_dead_zone(x, eps);
    TEST_ASSERT_EQUAL_FLOAT(x - eps, result);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.999f, result);
    printf("result = 0.999:result = %f:", result);
#endif
}


/**
 * @brief dead_zone_MAIN
 * @details Запуск всех тестов функции dead_zone()
 */
void dead_zone_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(dead_zone_test_1);
    RUN_TEST(dead_zone_test_2);
    RUN_TEST(dead_zone_test_3);
    RUN_TEST(dead_zone_test_4);
    RUN_TEST(dead_zone_test_5);
    RUN_TEST(dead_zone_test_6);
    RUN_TEST(dead_zone_test_7);
    RUN_TEST(dead_zone_test_8);
    RUN_TEST(dead_zone_test_9);
    RUN_TEST(dead_zone_test_10);
    RUN_TEST(dead_zone_test_11);
    RUN_TEST(dead_zone_test_12);
    RUN_TEST(dead_zone_test_13);
#else
    dead_zone_test_1();
    dead_zone_test_2();
    dead_zone_test_3();
    dead_zone_test_4();
    dead_zone_test_5();
    dead_zone_test_6();
    dead_zone_test_7();
    dead_zone_test_8();
    dead_zone_test_9();
    dead_zone_test_10();
    dead_zone_test_11();
    dead_zone_test_12();
    dead_zone_test_13();
#endif
}

/**
 * @brief reset_min_float
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_min_float(void)
{
    // Функция min_float не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_min_float
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции min_float()
 * @param x1 - первое входное значение
 * @param x2 - второе входное значение
 * @return void
 */
static void print_min_float(float x1, float x2)
{
    printf("x1 = %f, ", x1);
		printf("x2 = %f:", x2);
}

/**
 * @brief min_float_test_1 - НАПИСАТЬ
 * @details Проверка функции min_float при x1 < x2.
 * Должно вернуться первое значение (меньшее).
 * @param x1 = 1.0 - первое значение (меньшее)
 * @param x2 = 5.0 - второе значение (большее)
 * @return result = 1.0
 */
void min_float_test_1(void)
{
    reset_min_float();

    float x1 = 1.0f;
    float x2 = 5.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = 1.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_2 - НАПИСАТЬ
 * @details Проверка функции min_float при x1 > x2.
 * Должно вернуться второе значение (меньшее).
 * @param x1 = 5.0 - первое значение (большее)
 * @param x2 = 1.0 - второе значение (меньшее)
 * @return result = 1.0
 */
void min_float_test_2(void)
{
    float x1 = 5.0f;
    float x2 = 1.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 1.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_3 - НАПИСАТЬ
 * @details Проверка функции min_float при x1 = x2.
 * Должно вернуться любое из равных значений.
 * @param x1 = 3.0 - первое значение
 * @param x2 = 3.0 - второе значение (равное первому)
 * @return result = 3.0
 */
void min_float_test_3(void)
{
    float x1 = 3.0f;
    float x2 = 3.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 3.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_4 - НАПИСАТЬ
 * @details Проверка функции min_float с отрицательными числами.
 * Меньшее отрицательное число должно вернуться.
 * @param x1 = -5.0 - первое значение (меньшее)
 * @param x2 = -1.0 - второе значение (большее)
 * @return result = -5.0
 */
void min_float_test_4(void)
{
    float x1 = -5.0f;
    float x2 = -1.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = -5.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_5 - НАПИСАТЬ
 * @details Проверка функции min_float с положительным и отрицательным числом.
 * Отрицательное число должно быть меньше.
 * @param x1 = 5.0 - положительное значение
 * @param x2 = -3.0 - отрицательное значение (меньшее)
 * @return result = -3.0
 */
void min_float_test_5(void)
{
    float x1 = 5.0f;
    float x2 = -3.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = -3.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_6 - НАПИСАТЬ
 * @details Проверка функции min_float с нулём в качестве первого аргумента.
 * @param x1 = 0.0 - ноль
 * @param x2 = 5.0 - положительное значение
 * @return result = 0.0
 */
void min_float_test_6(void)
{
    float x1 = 0.0f;
    float x2 = 5.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_7 - НАПИСАТЬ
 * @details Проверка функции min_float с нулём в качестве второго аргумента.
 * @param x1 = 5.0 - положительное значение
 * @param x2 = 0.0 - ноль (меньшее)
 * @return result = 0.0
 */
void min_float_test_7(void)
{
    float x1 = 5.0f;
    float x2 = 0.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief min_float_test_8 - НАПИСАТЬ
 * @details Проверка функции min_float с двумя нулями.
 * @param x1 = 0.0 - ноль
 * @param x2 = 0.0 - ноль
 * @return result = 0.0
 */
void min_float_test_8(void)
{
    float x1 = 0.0f;
    float x2 = 0.0f;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}


/**
 * @brief min_float_test_9 - НАПИСАТЬ
 * @details Проверка функции min_float с двумя FLT_MAX.
 * @param x1 = 0.0 - ноль
 * @param x2 = 0.0 - ноль
 * @return result = FLT_MAX
 */
void min_float_test_9(void)
{
    float x1 = FLT_MAX;
    float x2 = FLT_MAX;
    float result = min_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:НАПИСАТЬ:min_float:");
    print_min_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = FLT_MAX:result = %f:", result);
#endif
}

/**
 * @brief min_float_MAIN
 * @details Запуск всех тестов функции min_float()
 */
void min_float_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(min_float_test_1);
    RUN_TEST(min_float_test_2);
    RUN_TEST(min_float_test_3);
    RUN_TEST(min_float_test_4);
    RUN_TEST(min_float_test_5);
    RUN_TEST(min_float_test_6);
    RUN_TEST(min_float_test_7);
    RUN_TEST(min_float_test_8);
		RUN_TEST(min_float_test_9);
#else
    min_float_test_1();
    min_float_test_2();
    min_float_test_3();
    min_float_test_4();
    min_float_test_5();
    min_float_test_6();
    min_float_test_7();
    min_float_test_8();
		min_float_test_9();
#endif
}


/**
 * @brief reset_max_float
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_max_float(void)
{
    // Функция max_float не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_max_float
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции max_float()
 * @param x1 - первое входное значение
 * @param x2 - второе входное значение
 * @return void
 */
static void print_max_float(float x1, float x2)
{
    printf("x1 = %f, ", x1);
		printf("x2 = %f:", x2);
}

/**
 * @brief max_float_test_1 - ПТНУ436
 * @details Проверка функции max_float при x1 < x2.
 * Должно вернуться первое значение (меньшее).
 * @param x1 = 1.0 - первое значение (меньшее)
 * @param x2 = 5.0 - второе значение (большее)
 * @return result = 5.0
 */
void max_float_test_1(void)
{
    reset_max_float();

    float x1 = 1.0f;
    float x2 = 5.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_2 - ПТНУ436
 * @details Проверка функции max_float при x1 > x2.
 * Должно вернуться второе значение (меньшее).
 * @param x1 = 5.0 - первое значение (большее)
 * @param x2 = 1.0 - второе значение (меньшее)
 * @return result = 5.0
 */
void max_float_test_2(void)
{
    float x1 = 5.0f;
    float x2 = 1.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_3 - ПТНУ436
 * @details Проверка функции max_float при x1 = x2.
 * Должно вернуться любое из равных значений.
 * @param x1 = 3.0 - первое значение
 * @param x2 = 3.0 - второе значение (равное первому)
 * @return result = 3.0
 */
void max_float_test_3(void)
{
    float x1 = 3.0f;
    float x2 = 3.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 3.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_4 - ПТНУ436
 * @details Проверка функции max_float с отрицательными числами.
 * Меньшее отрицательное число должно вернуться.
 * @param x1 = -5.0 - первое значение (меньшее)
 * @param x2 = -1.0 - второе значение (большее)
 * @return result = -1.0
 */
void max_float_test_4(void)
{
    float x1 = -5.0f;
    float x2 = -1.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = -1.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_5 - ПТНУ436
 * @details Проверка функции max_float с положительным и отрицательным числом.
 * Отрицательное число должно быть меньше.
 * @param x1 = 5.0 - положительное значение
 * @param x2 = -3.0 - отрицательное значение (меньшее)
 * @return result = 5.0
 */
void max_float_test_5(void)
{
    float x1 = 5.0f;
    float x2 = -3.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_6 - ПТНУ436
 * @details Проверка функции max_float с нулём в качестве первого аргумента.
 * @param x1 = 0.0 - ноль
 * @param x2 = 5.0 - положительное значение
 * @return result = 0.0
 */
void max_float_test_6(void)
{
    float x1 = 0.0f;
    float x2 = 5.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x2, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_7 - ПТНУ436
 * @details Проверка функции max_float с нулём в качестве второго аргумента.
 * @param x1 = 5.0 - положительное значение
 * @param x2 = 0.0 - ноль (меньшее)
 * @return result = 5.0
 */
void max_float_test_7(void)
{
    float x1 = 5.0f;
    float x2 = 0.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_8 - ПТНУ436
 * @details Проверка функции max_float с двумя нулями.
 * @param x1 = 0.0 - ноль
 * @param x2 = 0.0 - ноль
 * @return result = 0.0
 */
void max_float_test_8(void)
{
    float x1 = 0.0f;
    float x2 = 0.0f;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief max_float_test_9 - ПТНУ436
 * @details Проверка функции max_float с двумя FLT_MAX.
 * @param x1 = 0.0 - ноль
 * @param x2 = 0.0 - ноль
 * @return result = FLT_MAX
 */
void max_float_test_9(void)
{
    float x1 = FLT_MAX;
    float x2 = FLT_MAX;
    float result = max_float(x1, x2);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ436:max_float:");
    print_max_float(x1, x2);
    TEST_ASSERT_EQUAL_FLOAT(x1, result);
    printf("result = FLT_MAX:result = %f:", result);
#endif
}


/**
 * @brief max_float_MAIN
 * @details Запуск всех тестов функции max_float()
 */
void max_float_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(max_float_test_1);
    RUN_TEST(max_float_test_2);
    RUN_TEST(max_float_test_3);
    RUN_TEST(max_float_test_4);
    RUN_TEST(max_float_test_5);
    RUN_TEST(max_float_test_6);
    RUN_TEST(max_float_test_7);
    RUN_TEST(max_float_test_8);
		RUN_TEST(max_float_test_9);
#else
    max_float_test_1();
    max_float_test_2();
    max_float_test_3();
    max_float_test_4();
    max_float_test_5();
    max_float_test_6();
    max_float_test_7();
    max_float_test_8();
		max_float_test_9();
#endif
}

/**
 * @brief reset_float_by_ptr
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_float_by_ptr(void)
{
    // Функция float_by_ptr не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_float_by_ptr
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции float_by_ptr()
 * @param input - входное значение
 * @param result - результат функции float_by_ptr
 * @return void
 */
static void print_float_by_ptr(float input)
{
		printf("input = %f:", input);
}

/**
 * @brief float_by_ptr_test_1 - ПТНУ434
 * @details Проверка функции float_by_ptr с положительным числом.
 * Функция должна корректно скопировать значение побайтово.
 * @param input = 5.0 - положительное значение
 * @return result = 5.0
 */
void float_by_ptr_test_1(void)
{
    reset_float_by_ptr();

    float input = 5.0f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = 5.0:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_2 - ПТНУ434
 * @details Проверка функции float_by_ptr с отрицательным числом.
 * @param input = -10.5 - отрицательное значение
 * @return result = -10.5
 */
void float_by_ptr_test_2(void)
{
    float input = -10.5f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = -10.5:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_3 - ПТНУ434
 * @details Проверка функции float_by_ptr с нулём.
 * @param input = 0.0 - нулевое значение
 * @return result = 0.0
 */
void float_by_ptr_test_3(void)
{
    float input = 0.0f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = 0.0:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_4 - ПТНУ434
 * @details Проверка функции float_by_ptr с очень малым положительным числом.
 * @param input = 0.00001 - малое положительное значение
 * @return result = 0.00001
 */
void float_by_ptr_test_4(void)
{
    float input = 0.00001f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = 0.00001:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_5 - ПТНУ434
 * @details Проверка функции float_by_ptr с очень большим числом.
 * @param input = FLT_MAX
 * @return result = FLT_MAX
 */
void float_by_ptr_test_5(void)
{
    float input = FLT_MAX;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = FLT_MAX:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_6 - ПТНУ434
 * @details Проверка функции float_by_ptr с единицей.
 * @param input = 1.0 - единица
 * @return result = 1.0
 */
void float_by_ptr_test_6(void)
{
    float input = 1.0f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = 1.0:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_7 - ПТНУ434
 * @details Проверка функции float_by_ptr с минус единицей.
 * @param input = -1.0 - минус единица
 * @return result = -1.0
 */
void float_by_ptr_test_7(void)
{
    float input = -1.0f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = -1.0:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_8 - ПТНУ434
 * @details Проверка функции float_by_ptr с очень малым отрицательным числом.
 * @param input = -0.00001 - очень малое отрицательное значение
 * @return result = -0.00001
 */
void float_by_ptr_test_8(void)
{
    float input = -0.00001f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = -0.00001:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_9 - ПТНУ434
 * @details Проверка функции float_by_ptr с числом 0.5.
 * @param input = 0.5 - половина
 * @return result = 0.5
 */
void float_by_ptr_test_9(void)
{
    float input = 0.5f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = 0.5:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_10 - ПТНУ434
 * @details Проверка функции float_by_ptr с числом -0.5.
 * @param input = -0.5 - минус половина
 * @return result = -0.5
 */
void float_by_ptr_test_10(void)
{
    float input = -0.5f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = -0.5:result = %f:", result);
#endif
}

/**
 * @brief float_by_ptr_test_11 - ПТНУ434
 * @details Проверка функции float_by_ptr с большим отрицательным числом.
 * @param input = -999999.9 - большое отрицательное значение
 * @return result = -999999.9
 */
void float_by_ptr_test_11(void)
{
    float input = -999999.9f;
    float result = float_by_ptr(&input);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ434:float_by_ptr:");
    print_float_by_ptr(input);
    TEST_ASSERT_EQUAL_FLOAT(input, result);
    printf("result = -999999.9:result = %f:", result);
#endif
}



/**
 * @brief float_by_ptr_MAIN
 * @details Запуск всех тестов функции float_by_ptr()
 */
void float_by_ptr_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(float_by_ptr_test_1);
    RUN_TEST(float_by_ptr_test_2);
    RUN_TEST(float_by_ptr_test_3);
    RUN_TEST(float_by_ptr_test_4);
    RUN_TEST(float_by_ptr_test_5);
    RUN_TEST(float_by_ptr_test_6);
    RUN_TEST(float_by_ptr_test_7);
    RUN_TEST(float_by_ptr_test_8);
    RUN_TEST(float_by_ptr_test_9);
    RUN_TEST(float_by_ptr_test_10);
    RUN_TEST(float_by_ptr_test_11);
#else
    float_by_ptr_test_1();
    float_by_ptr_test_2();
    float_by_ptr_test_3();
    float_by_ptr_test_4();
    float_by_ptr_test_5();
    float_by_ptr_test_6();
    float_by_ptr_test_7();
    float_by_ptr_test_8();
    float_by_ptr_test_9();
    float_by_ptr_test_10();
    float_by_ptr_test_11();
#endif
}

/**
 * @brief reset_lin_spline
 * @details Вспомогательная функция для сброса параметров (если необходимо)
 * @param void
 * @return void
 */
static void reset_lin_spline(void)
{
    // Функция lin_spline не имеет внутреннего состояния, сброс не требуется
}

/**
 * @brief print_lin_spline
 * @details Вспомогательная функция для вывода значений используемых
 * при тестировании функции lin_spline()
 * @param x - точка интерполяции
 * @param n - количество узлов
 * @return void
 */
static void print_lin_spline(float x, int n)
{
    printf("x = %f, ", x);
		printf("n = %d:", n);
}

/**
 * @brief lin_spline_test_1 - ПТНУ435
 * @details Проверка функции lin_spline при x меньше левой границы (x <= X[0]).
 * Должно вернуться значение F[0].
 * x = 0.0 <= X[0] = 1.0
 * result = F[0] = 10.0
 * @param x = 0.0 - точка интерполяции (меньше X[0])
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 10.0 (F[0])
 */
void lin_spline_test_1(void)
{
    reset_lin_spline();

    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 0.0f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_EQUAL_FLOAT(F[0], result);
    printf("result = 10.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_2 - ПТНУ435
 * @details Проверка функции lin_spline при x больше правой границы (x >= X[n-1]).
 * Должно вернуться значение F[n-1].
 * x = 5.0 >= X[n-1] = 3.0
 * result = F[n-1] = 30.0
 * @param x = 5.0 - точка интерполяции (больше X[n-1])
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 30.0 (F[n-1])
 */
void lin_spline_test_2(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 5.0f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_EQUAL_FLOAT(F[n-1], result);
    printf("result = 30.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_3 - ПТНУ435
 * @details Проверка функции lin_spline при x равном левой границе (x = X[0]).
 * Должно вернуться значение F[0].
 * x = 1.0 = X[0]
 * result = F[0] = 10.0
 * @param x = 1.0 - точка интерполяции (равна X[0])
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 10.0 (F[0])
 */
void lin_spline_test_3(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 1.0f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_EQUAL_FLOAT(F[0], result);
    printf("result = 10.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_4 - ПТНУ435
 * @details Проверка функции lin_spline при x равном правой границе (x = X[n-1]).
 * Должно вернуться значение F[n-1].
 * x = 3.0 = X[n-1]
 * result = F[n-1] = 30.0
 * @param x = 3.0 - точка интерполяции (равна X[n-1])
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 30.0 (F[n-1])
 */
void lin_spline_test_4(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 3.0f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_EQUAL_FLOAT(F[n-1], result);
    printf("result = 30.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_5 - ПТНУ435
 * @details Проверка функции lin_spline при интерполяции между первым и вторым узлом.
 * x находится между X[0] и X[1].
 * 1.0 < 1.5 <= 2.0, i = 0
 * F(1.5) = F[0] + (1.5 - X[0]) * (F[1] - F[0]) / (X[1] - X[0])
 * F(1.5) = 10.0 + (1.5 - 1.0) * (20.0 - 10.0) / (2.0 - 1.0)
 * F(1.5) = 10.0 + 0.5 * 10.0 / 1.0
 * F(1.5) = 10.0 + 5.0
 * F(1.5) = 15.0
 * @param x = 1.5 - точка интерполяции (между X[0]=1.0 и X[1]=2.0)
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 15.0 (линейная интерполяция)
 */
void lin_spline_test_5(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 1.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 15.0f, result);
    printf("result = 15.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_6 - ПТНУ435
 * @details Проверка функции lin_spline при интерполяции между вторым и третьим узлом.
 * x находится между X[1] и X[2].
 * 2.0 < 2.5 <= 3.0, i = 1
 * F(2.5) = F[1] + (2.5 - X[1]) * (F[2] - F[1]) / (X[2] - X[1])
 * F(2.5) = 20.0 + (2.5 - 2.0) * (30.0 - 20.0) / (3.0 - 2.0)
 * F(2.5) = 20.0 + 0.5 * 10.0 / 1.0
 * F(2.5) = 20.0 + 5.0
 * F(2.5) = 25.0
 * @param x = 2.5 - точка интерполяции (между X[1]=2.0 и X[2]=3.0)
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 25.0 (линейная интерполяция)
 */
void lin_spline_test_6(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 2.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 25.0f, result);
    printf("result = 25.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_7 - ПТНУ435
 * @details Проверка функции lin_spline с двумя узлами.
 * Минимальный случай для интерполяции.
 * 1.0 < 1.5 <= 2.0, i = 0
 * F(1.5) = F[0] + (1.5 - X[0]) * (F[1] - F[0]) / (X[1] - X[0])
 * F(1.5) = 10.0 + (1.5 - 1.0) * (20.0 - 10.0) / (2.0 - 1.0)
 * F(1.5) = 10.0 + 0.5 * 10.0 / 1.0
 * F(1.5) = 10.0 + 5.0
 * F(1.5) = 15.0
 * @param x = 1.5 - точка интерполяции
 * @param X = {1.0, 2.0} - узлы
 * @param F = {10.0, 20.0} - значения в узлах
 * @param n = 2 - количество узлов
 * @return result = 15.0 (линейная интерполяция)
 */
void lin_spline_test_7(void)
{
    float X[] = {1.0f, 2.0f};
    float F[] = {10.0f, 20.0f};
    int n = 2;
    float x = 1.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 15.0f, result);
    printf("result = 15.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_8 - ПТНУ435
 * @details Проверка функции lin_spline с пятью узлами.
 * Интерполяция в середине диапазона.
 * 3.0 < 3.5 <= 4.0, i = 2
 * F(3.5) = F[2] + (3.5 - X[2]) * (F[3] - F[2]) / (X[3] - X[2])
 * F(3.5) = 30.0 + (3.5 - 3.0) * (40.0 - 30.0) / (4.0 - 3.0)
 * F(3.5) = 30.0 + 0.5 * 10.0 / 1.0
 * F(3.5) = 30.0 + 5.0
 * F(3.5) = 35.0
 * @param x = 3.5 - точка интерполяции
 * @param X = {1.0, 2.0, 3.0, 4.0, 5.0} - узлы
 * @param F = {10.0, 20.0, 30.0, 40.0, 50.0} - значения в узлах
 * @param n = 5 - количество узлов
 * @return result = 35.0 (линейная интерполяция)
 */
void lin_spline_test_8(void)
{
    float X[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    float F[] = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f};
    int n = 5;
    float x = 3.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 35.0f, result);
    printf("result = 35.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_9 - ПТНУ560
 * @details Проверка функции lin_spline с неравномерной сеткой.
 * Узлы расположены неравномерно.
 * 1.0 < 1.5 <= 3.0, i = 1
 * F(1.5) = F[1] + (1.5 - X[1]) * (F[2] - F[1]) / (X[2] - X[1])
 * F(1.5) = 10.0 + (1.5 - 1.0) * (20.0 - 10.0) / (3.0 - 1.0)
 * F(1.5) = 10.0 + 0.5 * 10.0 / 2.0
 * F(1.5) = 10.0 + 5.0 / 2.0
 * F(1.5) = 10.0 + 2.5
 * F(1.5) = 12.5
 * @param x = 1.5 - точка интерполяции
 * @param X = {0.0, 1.0, 3.0, 10.0} - неравномерные узлы
 * @param F = {0.0, 10.0, 20.0, 50.0} - значения в узлах
 * @param n = 4 - количество узлов
 * @return result = 12.5 (линейная интерполяция между 1.0 и 3.0)
 */
void lin_spline_test_9(void)
{
    float X[] = {0.0f, 1.0f, 3.0f, 10.0f};
    float F[] = {0.0f, 10.0f, 20.0f, 50.0f};
    int n = 4;
    float x = 1.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.1f, 12.5f, result);
    printf("result = 12.5:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_10 - ПТНУ435
 * @details Проверка функции lin_spline при точном попадании в средний узел.
 * 1.0 < 2.0 <= 2.0, i = 0
 * F(2.0) = F[0] + (2.0 - X[0]) * (F[1] - F[0]) / (X[1] - X[0])
 * F(2.0) = 10.0 + (2.0 - 1.0) * (20.0 - 10.0) / (2.0 - 1.0)
 * F(2.0) = 10.0 + 1.0 * 10.0 / 1.0
 * F(2.0) = 10.0 + 10.0
 * F(2.0) = 20.0
 * @param x = 2.0 - точка интерполяции (равна X[1])
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {10.0, 20.0, 30.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = 20.0 (F[1])
 */
void lin_spline_test_10(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {10.0f, 20.0f, 30.0f};
    int n = 3;
    float x = 2.0f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 20.0f, result);
    printf("result = 20.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_11 - ПТНУ435
 * @details Проверка функции lin_spline с отрицательными значениями X и F.
 * -2.0 < -1.5 <= -1.0, i = 0
 * F(-1.5) = F[0] + (-1.5 - X[0]) * (F[1] - F[0]) / (X[1] - X[0])
 * F(-1.5) = -20.0 + (-1.5 - (-2.0)) * (-10.0 - (-20.0)) / (-1.0 - (-2.0))
 * F(-1.5) = -20.0 + 0.5 * 10.0 / 1.0
 * F(-1.5) = -20.0 + 5.0
 * F(-1.5) = -15.0
 * @param x = -1.5 - точка интерполяции
 * @param X = {-2.0, -1.0, 0.0} - узлы с отрицательными значениями
 * @param F = {-20.0, -10.0, 0.0} - значения в узлах
 * @param n = 3 - количество узлов
 * @return result = -15.0 (линейная интерполяция)
 */

void lin_spline_test_11(void)
{
    float X[] = {-2.0f, -1.0f, 0.0f};
    float F[] = {-20.0f, -10.0f, 0.0f};
    int n = 3;
    float x = -1.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, -15.0f, result);
    printf("result = -15.0:result = %f:", result);
#endif
}

/**
 * @brief lin_spline_test_12 - ПТНУ435
 * @details Проверка функции lin_spline с нулевыми значениями F.
 * 1.0 < 1.5 <= 2.0, i = 0
 * F(1.5) = F[0] + (1.5 - X[0]) * (F[1] - F[0]) / (X[1] - X[0])
 * F(1.5) = 0.0 + (1.5 - 1.0) * (0.0 - 0.0) / (2.0 - 1.0)
 * F(1.5) = 0.0 + 0.5 * 0.0 / 1.0
 * F(1.5) = 0.0
 * @param x = 1.5 - точка интерполяции
 * @param X = {1.0, 2.0, 3.0} - узлы
 * @param F = {0.0, 0.0, 0.0} - нулевые значения
 * @param n = 3 - количество узлов
 * @return result = 0.0
 */
void lin_spline_test_12(void)
{
    float X[] = {1.0f, 2.0f, 3.0f};
    float F[] = {0.0f, 0.0f, 0.0f};
    int n = 3;
    float x = 1.5f;

    float result = lin_spline(x, X, F, n);

#if !defined(coverageTest)
    printf("vikm468332010:ПТНУ435:lin_spline:");
    print_lin_spline(x, n);
    TEST_ASSERT_EQUAL_FLOAT(0.0f, result);
    printf("result = 0.0:result = %f:", result);
#endif
}


/**
 * @brief lin_spline_MAIN
 * @details Запуск всех тестов функции lin_spline()
 */
void lin_spline_MAIN(void)
{
#if !defined(coverageTest)
    RUN_TEST(lin_spline_test_1);
    RUN_TEST(lin_spline_test_2);
    RUN_TEST(lin_spline_test_3);
    RUN_TEST(lin_spline_test_4);
    RUN_TEST(lin_spline_test_5);
    RUN_TEST(lin_spline_test_6);
    RUN_TEST(lin_spline_test_7);
    RUN_TEST(lin_spline_test_8);
    RUN_TEST(lin_spline_test_9);
    RUN_TEST(lin_spline_test_10);
    RUN_TEST(lin_spline_test_11);
    RUN_TEST(lin_spline_test_12);
#else
    lin_spline_test_1();
    lin_spline_test_2();
    lin_spline_test_3();
    lin_spline_test_4();
    lin_spline_test_5();
    lin_spline_test_6();
    lin_spline_test_7();
    lin_spline_test_8();
    lin_spline_test_9();
    lin_spline_test_10();
    lin_spline_test_11();
    lin_spline_test_12();
#endif
}

#endif
