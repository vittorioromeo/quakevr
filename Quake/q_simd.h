/*
This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.
*/
#ifndef Q_SIMD_H
#define Q_SIMD_H
// QVR (build speed, includes-7): the SIMD switches mathlib.h defined, without the intrinsics header it also included
// (<emmintrin.h>: ~15 ms in each of the ~600 files that include mathlib.h). The files that call SSE2 intrinsics
// include <emmintrin.h> themselves under #ifdef USE_SSE2.
#if (defined(_MSC_VER) && (defined(_M_X64) || defined(_M_IX86))) || \
    (defined(__GNUC__) && defined(__SSE__) && defined(__SSE2__))
    #define USE_SIMD
    #define USE_SSE2
#endif
#endif /* Q_SIMD_H */
