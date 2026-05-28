/**************************************************************************//**
 * @file     cmsis_armcc.h
 * @brief    CMSIS compiler ARMCC (Arm Compiler 5) header file
 * @version  V5.2.1
 * @date     26. March 2020
 ******************************************************************************/
/*
 * Copyright (c) 2009-2020 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CMSIS_ARMCC_H
#define __CMSIS_ARMCC_H

/* ##########################  Core Instruction Access  ######################### */
/** \defgroup CMSIS_Core_InstructionInterface CMSIS Core Instruction Interface
  Access to dedicated instructions
  @{
*/

#define __NOP()                           // __nop
#define __WFI                             // __wfi
#define __WFE                             // __wfe
#define __SEV                             // __sev
#define __ISB()                           // __isb(0xF)
#define __DSB()                           // __dsb(0xF)
#define __DMB()                           // __dmb(0xF)
#define __REV                             // __rev
#define __COMPILER_BARRIER()              // __memory_changed()

/* ##########################  Core Instruction Access  ######################### */


// #if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 400677)
//   #error "Please use Arm Compiler Toolchain V4.0.677 or later!"
// #endif

// /* CMSIS compiler control architecture macros */
// #if ((defined (__TARGET_ARCH_6_M  ) && (__TARGET_ARCH_6_M   == 1)) || \
//      (defined (__TARGET_ARCH_6S_M ) && (__TARGET_ARCH_6S_M  == 1))   )
//   #define __ARM_ARCH_6M__           1
// #endif

// #if (defined (__TARGET_ARCH_7_M ) && (__TARGET_ARCH_7_M  == 1))
//   #define __ARM_ARCH_7M__           1
// #endif

// #if (defined (__TARGET_ARCH_7E_M) && (__TARGET_ARCH_7E_M == 1))
//   #define __ARM_ARCH_7EM__          1
// #endif

//   /* __ARM_ARCH_8M_BASE__  not applicable */
//   /* __ARM_ARCH_8M_MAIN__  not applicable */
//   /* __ARM_ARCH_8_1M_MAIN__  not applicable */

// /* CMSIS compiler control DSP macros */
// #if ((defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )
//   #define __ARM_FEATURE_DSP         1
// #endif

/* CMSIS compiler specific defines */
// #ifndef   __ASM
//   #define __ASM                                  __asm
// #endif
#ifndef   __INLINE
  #define __INLINE                               __inline
#endif
#ifndef   __STATIC_INLINE
  #define __STATIC_INLINE                        static __inline
#endif
#ifndef   __STATIC_FORCEINLINE                 
  #define __STATIC_FORCEINLINE                   static __forceinline
#endif           
#ifndef   __NO_RETURN
  #define __NO_RETURN                            __declspec(noreturn)
#endif
#ifndef   __USED
  #define __USED                                 __attribute__((used))
#endif
#ifndef   __WEAK
  #define __WEAK                                 __attribute__((weak))
#endif
#ifndef   __PACKED
  #define __PACKED                               __attribute__((packed))
#endif
#ifndef   __PACKED_STRUCT
  #define __PACKED_STRUCT                        __packed struct
#endif
#ifndef   __PACKED_UNION
  #define __PACKED_UNION                         __packed union
#endif
#ifndef   __UNALIGNED_UINT32        /* deprecated */
  #define __UNALIGNED_UINT32(x)                  (*((__packed uint32_t *)(x)))
#endif
#ifndef   __UNALIGNED_UINT16_WRITE
  #define __UNALIGNED_UINT16_WRITE(addr, val)    ((*((__packed uint16_t *)(addr))) = (val))
#endif
#ifndef   __UNALIGNED_UINT16_READ
  #define __UNALIGNED_UINT16_READ(addr)          (*((const __packed uint16_t *)(addr)))
#endif
#ifndef   __UNALIGNED_UINT32_WRITE
  #define __UNALIGNED_UINT32_WRITE(addr, val)    ((*((__packed uint32_t *)(addr))) = (val))
#endif
#ifndef   __UNALIGNED_UINT32_READ
  #define __UNALIGNED_UINT32_READ(addr)          (*((const __packed uint32_t *)(addr)))
#endif
#ifndef   __ALIGNED
  #define __ALIGNED(x)                           __attribute__((aligned(x)))
#endif
#ifndef   __RESTRICT
  #define __RESTRICT                             __restrict
#endif
#ifndef   __COMPILER_BARRIER
  #define __COMPILER_BARRIER()                   __memory_changed()
#endif

// /* #########################  Startup and Lowlevel Init  ######################## */

// #ifndef __PROGRAM_START
// #define __PROGRAM_START           __main
// #endif

// #ifndef __INITIAL_SP
// #define __INITIAL_SP              Image$$ARM_LIB_STACK$$ZI$$Limit
// #endif

// #ifndef __STACK_LIMIT
// #define __STACK_LIMIT             Image$$ARM_LIB_STACK$$ZI$$Base
// #endif

// #ifndef __VECTOR_TABLE
// #define __VECTOR_TABLE            __Vectors
// #endif

// #ifndef __VECTOR_TABLE_ATTRIBUTE
// #define __VECTOR_TABLE_ATTRIBUTE  __attribute__((used, section("RESET")))
// #endif


#endif /* __CMSIS_ARMCC_H */
