#ifndef	__bool_true_false_are_defined
#define	__bool_true_false_are_defined			1
#define	bool									_Bool
#define	true									1
#define	false									0
#endif	/* __bool_true_false_are_defined */

#include <stdint.h>

#ifndef __TYPE_DEFS_H
#define __TYPE_DEFS_H

  #ifndef __STDINT_DECLS
  #define __STDINT_DECLS

  #undef __CLIBNS

  #ifdef __cplusplus
    namespace std {
        #define __CLIBNS std::
        extern "C" {
  #else
    #define __CLIBNS
  #endif  /* __cplusplus */

  /* exact-width signed integer types */
  typedef   signed          char int8_t;
  typedef   signed short     int int16_t;
  typedef   signed           int int32_t;

  /* exact-width unsigned integer types */
  typedef unsigned          char uint8_t;
  typedef unsigned short     int uint16_t;
  typedef unsigned           int uint32_t;
  // typedef unsigned       __INT64 uint64_t;

  /* 7.18.1.2 */

  /* smallest type of at least n bits */
  /* minimum-width signed integer types */
  typedef   signed          char int_least8_t;
  typedef   signed short     int int_least16_t;
  typedef   signed           int int_least32_t;
  // typedef   signed       __INT64 int_least64_t;

  /* minimum-width unsigned integer types */
  typedef unsigned          char uint_least8_t;
  typedef unsigned short     int uint_least16_t;
  typedef unsigned           int uint_least32_t;
  // typedef unsigned       __INT64 uint_least64_t;

  #ifdef __cplusplus
        }
    }
  #endif  /* __cplusplus */
  #endif  /* __STDINT_DECLS */

  #ifdef __cplusplus
    #ifndef __STDINT_NO_EXPORTS
      using ::std::int8_t;
      using ::std::int16_t;
      using ::std::int32_t;
      using ::std::int64_t;
      using ::std::uint8_t;
      using ::std::uint16_t;
      using ::std::uint32_t;
      using ::std::uint64_t;
      using ::std::int_least8_t;
      using ::std::int_least16_t;
      using ::std::int_least32_t;
      using ::std::int_least64_t;
      using ::std::uint_least8_t;
      using ::std::uint_least16_t;
      using ::std::uint_least32_t;
      using ::std::uint_least64_t;
      using ::std::int_fast8_t;
      using ::std::int_fast16_t;
      using ::std::int_fast32_t;
      using ::std::int_fast64_t;
      using ::std::uint_fast8_t;
      using ::std::uint_fast16_t;
      using ::std::uint_fast32_t;
      using ::std::uint_fast64_t;
      using ::std::intptr_t;
      using ::std::uintptr_t;
      using ::std::intmax_t;
      using ::std::uintmax_t;
    #endif
  #endif /* __cplusplus */

#undef __INT64
#undef __LONGLONG

#undef NULL
#define NULL 0

/** @defgroup __1T___Exported_types Exported types
  * @{
  */
typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus, BitStatus;

#define IS_BIT_STATUS(STATUS)	(((STATUS) == RESET) || ((STATUS) == SET))

typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState;
#define IS_FUNCTIONAL_STATE(STATE) (((STATE) == DISABLE) || ((STATE) == ENABLE))

typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;

/** @} */ /* End of group __Exported_types */

#endif /* __TYPE_DEFS_H */

