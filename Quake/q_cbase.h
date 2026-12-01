/*
Copyright (C) 2026 Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.
*/

#ifndef Q_CBASE_H
#define Q_CBASE_H

/* QVR (includes14): the C standard's freestanding basics for q_defs.h: size_t / offsetof / va_list, the fixed-width
   integer types and the integer and float limits.

   On Windows (clang-cl) <stdint.h>, <limits.h> and <float.h> are the C runtime's (clang's wrappers #include_next them),
   and those bring the runtime's base (vcruntime.h, sal.h, corecrt.h): ~10 ms of q_defs.h's ~15 in each file. Here the
   same types and macros come from the compiler's predefined macros instead (the values and types clang's own
   limits.h / float.h use and the runtime's stdint.h names). A file that then includes the real header gets the same
   definitions: the typedefs repeat the same types (legal in C11 and C++), and the runtime's macros redefine ours inside a
   system header (no warning) before clang's wrappers redefine them back to the builtins. Elsewhere (Android, other
   compilers) the real headers. A file that calls the runtime's float functions (_controlfp...) includes <float.h>. */

#include <stddef.h> /* clang's own on every target: size_t, ptrdiff_t, offsetof, NULL */
#include <stdarg.h> /* clang's own: va_list */

#if defined(_MSC_VER) && defined(__clang__)

typedef __INT8_TYPE__    int8_t;
typedef __INT16_TYPE__   int16_t;
typedef __INT32_TYPE__   int32_t;
typedef __INT64_TYPE__   int64_t;
typedef __UINT8_TYPE__   uint8_t;
typedef __UINT16_TYPE__  uint16_t;
typedef __UINT32_TYPE__  uint32_t;
typedef __UINT64_TYPE__  uint64_t;
typedef __INTPTR_TYPE__  intptr_t;
typedef __UINTPTR_TYPE__ uintptr_t;

    #ifndef _STDINT /* the runtime's <stdint.h> not yet included */
        #define INT8_MIN    (-__INT8_MAX__ - 1)
        #define INT16_MIN   (-__INT16_MAX__ - 1)
        #define INT32_MIN   (-__INT32_MAX__ - 1)
        #define INT64_MIN   (-__INT64_MAX__ - 1)
        #define INT8_MAX    __INT8_MAX__
        #define INT16_MAX   __INT16_MAX__
        #define INT32_MAX   __INT32_MAX__
        #define INT64_MAX   __INT64_MAX__
        #define UINT8_MAX   __UINT8_MAX__
        #define UINT16_MAX  __UINT16_MAX__
        #define UINT32_MAX  __UINT32_MAX__
        #define UINT64_MAX  __UINT64_MAX__
        #define INTPTR_MIN  (-__INTPTR_MAX__ - 1)
        #define INTPTR_MAX  __INTPTR_MAX__
        #define UINTPTR_MAX __UINTPTR_MAX__
        #define PTRDIFF_MIN (-__PTRDIFF_MAX__ - 1)
        #define PTRDIFF_MAX __PTRDIFF_MAX__
    #endif
    #ifndef SIZE_MAX /* the runtime's <limits.h> defines it too */
        #define SIZE_MAX __SIZE_MAX__
    #endif

    #ifndef __CLANG_LIMITS_H /* the same definitions as clang's limits.h */
        #define SCHAR_MAX __SCHAR_MAX__
        #define SHRT_MAX  __SHRT_MAX__
        #define INT_MAX   __INT_MAX__
        #define LONG_MAX  __LONG_MAX__
        #define SCHAR_MIN (-__SCHAR_MAX__ - 1)
        #define SHRT_MIN  (-__SHRT_MAX__ - 1)
        #define INT_MIN   (-__INT_MAX__ - 1)
        #define LONG_MIN  (-__LONG_MAX__ - 1L)
        #define UCHAR_MAX (__SCHAR_MAX__ * 2 + 1)
        #define USHRT_MAX (__SHRT_MAX__ * 2 + 1)
        #define UINT_MAX  (__INT_MAX__ * 2U + 1U)
        #define ULONG_MAX (__LONG_MAX__ * 2UL + 1UL)
        #define CHAR_BIT  __CHAR_BIT__
        #ifdef __CHAR_UNSIGNED__
            #define CHAR_MIN 0
            #define CHAR_MAX UCHAR_MAX
        #else
            #define CHAR_MIN SCHAR_MIN
            #define CHAR_MAX __SCHAR_MAX__
        #endif
        #define LLONG_MAX  __LONG_LONG_MAX__
        #define LLONG_MIN  (-__LONG_LONG_MAX__ - 1LL)
        #define ULLONG_MAX (__LONG_LONG_MAX__ * 2ULL + 1ULL)
    #endif

    #ifndef __CLANG_FLOAT_FLOAT_H /* the same definitions as clang's float.h */
        #define FLT_RADIX    __FLT_RADIX__
        #define FLT_MANT_DIG __FLT_MANT_DIG__
        #define DBL_MANT_DIG __DBL_MANT_DIG__
        #define FLT_DIG      __FLT_DIG__
        #define DBL_DIG      __DBL_DIG__
        #define FLT_MIN_EXP  __FLT_MIN_EXP__
        #define DBL_MIN_EXP  __DBL_MIN_EXP__
        #define FLT_MAX_EXP  __FLT_MAX_EXP__
        #define DBL_MAX_EXP  __DBL_MAX_EXP__
        #define FLT_MAX      __FLT_MAX__
        #define DBL_MAX      __DBL_MAX__
        #define FLT_EPSILON  __FLT_EPSILON__
        #define DBL_EPSILON  __DBL_EPSILON__
        #define FLT_MIN      __FLT_MIN__
        #define DBL_MIN      __DBL_MIN__
    #endif

#else /* not clang-cl: the real headers */
    #include <stdint.h>
    #include <limits.h>
    #include <float.h>
#endif

#endif /* Q_CBASE_H */
