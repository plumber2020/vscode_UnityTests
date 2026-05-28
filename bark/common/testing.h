#ifndef __TESTING_H
#define __TESTING_H


///////////////////////////////////////////////////////////////

#define	bool                  _Bool
#define	true                  1
#define	false                 0

///////////////////////////////////////////////////////////////

/**
 * @brief external Условное ключевое слово extern
 * заменяется в исходном коде при тестировании для
 * ИСКЛЮЧЕНИЯ текущей переменной из тестов
 */
#ifndef TESTING_UNITY
#define external extern
#else
#define external static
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



#endif // __TESTING_H
