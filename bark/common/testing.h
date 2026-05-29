#ifndef __TESTING_DEFS_H
#define __TESTING_DEFS_H


///////////////////////////////////////////////////////////////

/**
 * @brief external Условное ключевое слово extern
 * заменяется в исходном коде при тестировании для
 * ИСКЛЮЧЕНИЯ текущей переменной из тестов
 */
#ifndef TESTING_UNITY
#define external extern
#else
#define external 
#endif

/**
 * @brief statical Условное ключевое слово static
 * исключается из исходного кода при тестировании для  
 * ДОБАВЛЕНИЯ контроля текущей переменной изнутри тестов
 */
#ifndef TESTING_UNITY
#define statical static
#else
#define statical 
#endif

/**
 * @brief internal Условное ключевое слово static
 * заменяется в исходном коде при тестировании для  
 * ДОБАВЛЕНИЯ контроля текущей переменной изнутри тестов
 */
#ifndef TESTING_UNITY
#define internal static
#else
#define internal extern
#endif

///////////////////////////////////////////////////////////////



#endif // __TESTING_DEFS_H
