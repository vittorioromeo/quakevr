/*
Copyright (C) 1996-2001 Id Software, Inc.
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

#ifndef Q_ENDIAN_H
#define Q_ENDIAN_H

// QVR (build speed, includes-1): the byte order and byte swaps from compiler builtins, not SDL_endian.h, which on
// Windows includes <intrin.h> (~140 ms in each file that included quakedef.h: more than the rest of it together).
// The same values as SDL_SwapLE16 / SDL_SwapBE32 / SDL_SwapFloatLE etc.

#include "q_cbase.h" /* QVR (includes14): uint16_t / uint32_t without the C runtime */

#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
    #define Q_BIGENDIAN 1
#else
    #define Q_BIGENDIAN 0 // x86, x64 and arm64 (the Quest); MSVC targets are all little-endian
#endif

#if defined(__GNUC__) || defined(__clang__)
    #define Q_BSWAP16(x) __builtin_bswap16(x)
    #define Q_BSWAP32(x) __builtin_bswap32(x)
#elif defined(_MSC_VER)
    #include <stdlib.h> // _byteswap_ushort, _byteswap_ulong
    #define Q_BSWAP16(x) _byteswap_ushort(x)
    #define Q_BSWAP32(x) _byteswap_ulong(x)
#else
    #define Q_BSWAP16(x) ((uint16_t)(((uint16_t)(x) << 8) | ((uint16_t)(x) >> 8)))
    #define Q_BSWAP32(x)                                                                                         \
        ((((uint32_t)(x) & 0xffu) << 24) | (((uint32_t)(x) & 0xff00u) << 8) | (((uint32_t)(x) >> 8) & 0xff00u) | \
         ((uint32_t)(x) >> 24))
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    static inline uint16_t Q_Swap16(uint16_t x)
    {
        return (uint16_t)Q_BSWAP16(x);
    }
    static inline uint32_t Q_Swap32(uint32_t x)
    {
        return (uint32_t)Q_BSWAP32(x);
    }
    static inline float Q_SwapFloat(float x)
    {
        union
        {
            float    f;
            uint32_t u;
        } swapper;
        swapper.f = x;
        swapper.u = Q_Swap32(swapper.u);
        return swapper.f;
    }

#if Q_BIGENDIAN
    #define Q_SwapLE16(x)    Q_Swap16(x)
    #define Q_SwapLE32(x)    Q_Swap32(x)
    #define Q_SwapFloatLE(x) Q_SwapFloat(x)
    #define Q_SwapBE16(x)    (x)
    #define Q_SwapBE32(x)    (x)
    #define Q_SwapFloatBE(x) (x)
#else
    #define Q_SwapLE16(x)    (x)
    #define Q_SwapLE32(x)    (x)
    #define Q_SwapFloatLE(x) (x)
    #define Q_SwapBE16(x)    Q_Swap16(x)
    #define Q_SwapBE32(x)    Q_Swap32(x)
    #define Q_SwapFloatBE(x) Q_SwapFloat(x)
#endif

#ifdef __cplusplus
}
#endif
#endif /* Q_ENDIAN_H */
