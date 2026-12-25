#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
/// Headers
////////////////////////////////////////////////////////////
#include "Zancle/Config.hpp" // IWYU pragma: keep


#if !defined(ZA_SYSTEM_WINDOWS)
    #error This header is only to be included on Windows systems.
#endif

#ifndef NOMINMAX
    #define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
#endif

#ifndef _WIN32_WINDOWS
// clang-format off
    #define _WIN32_WINDOWS 0x0602 // NOLINT(bugprone-reserved-identifier)
// clang-format on
#endif

#ifndef _WIN32_WINNT
// clang-format off
    #define _WIN32_WINNT 0x0602
// clang-format on
#endif

#ifndef WINVER
// clang-format off
    #define WINVER 0x0602
// clang-format on
#endif

#ifndef UNICODE
    #define UNICODE 1
#endif

#ifndef _UNICODE
    #define _UNICODE 1 // NOLINT(bugprone-reserved-identifier)
#endif

// MinGW's `<winnt.h>` includes `<x86intrin.h>`, with every AVX-512 intrinsic: more than half of the cost of `<windows.h>`.
// It only needs `<emmintrin.h>`, which it includes as well, so pretend that `<x86intrin.h>` is already there. Code that
// needs the other intrinsics (also through SDK macros such as `ReadTimeStampCounter`) must include it, before or after.
#if defined(__MINGW32__) && !defined(__X86INTRIN_H) && !defined(_X86INTRIN_H_INCLUDED)
    #define ZA_PRIV_SKIP_X86INTRIN
    #define __X86INTRIN_H         // Clang
    #define _X86INTRIN_H_INCLUDED // GCC
#endif

#include <windows.h> // IWYU pragma: export

#ifdef ZA_PRIV_SKIP_X86INTRIN
    #undef __X86INTRIN_H
    #undef _X86INTRIN_H_INCLUDED
    #undef ZA_PRIV_SKIP_X86INTRIN
#endif
