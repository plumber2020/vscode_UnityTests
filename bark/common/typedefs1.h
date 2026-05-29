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
#endif
