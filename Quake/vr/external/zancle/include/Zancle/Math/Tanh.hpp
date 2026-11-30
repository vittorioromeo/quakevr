#pragma once
// LICENSE AND COPYRIGHT (C) INFORMATION
// https://github.com/vittorioromeo/Zancle/blob/master/license.md


////////////////////////////////////////////////////////////
#include "Zancle/Math/Priv/Impl.hpp"


////////////////////////////////////////////////////////////
#if ZA_PRIV_HAS_MATH_BUILTIN(tanh)
    #define ZA_MATH_TANH(...)  __builtin_tanh(__VA_ARGS__)
    #define ZA_MATH_TANHF(...) __builtin_tanhf(__VA_ARGS__)
    #define ZA_MATH_TANHL(...) __builtin_tanhl(__VA_ARGS__)
#else
    #include <cmath> // IWYU pragma: keep

    // `::std::tanh` has `float` overloads: convert like `__builtin_tanh`, which only takes `double`
    #define ZA_MATH_TANH(x)    ::std::tanh(static_cast<double>(x))
    #define ZA_MATH_TANHF(...) ::std::tanhf(__VA_ARGS__)
    #define ZA_MATH_TANHL(...) ::std::tanhl(__VA_ARGS__)
#endif


////////////////////////////////////////////////////////////
ZA_PRIV_DEFINE_MATH_WRAPPER_1ARG(tanh, TANH)
