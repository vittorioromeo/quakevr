#pragma once
// zanclelib probe (not committed): which overload a libc math call resolved to, as C++'s <cmath> overloads pick it
// (float -> float, double or integer -> double, long double -> long double; two arguments: float only when both are)

#define ZLP_P1(n, RF, RD, RL)                                                                                             \
    template <class T>                                                                                            \
    [[deprecated("ZLP F")]] RF ZLP_##n(T) requires(__is_same(T, float));                                           \
    template <class T>                                                                                            \
    [[deprecated("ZLP D")]] RD ZLP_##n(T) requires(__is_same(T, double) || __is_integral(T) || __is_enum(T));      \
    template <class T>                                                                                            \
    [[deprecated("ZLP L")]] RL ZLP_##n(T) requires(__is_same(T, long double));

#define ZLP_P2(n)                                                                                                 \
    template <class A, class B>                                                                                   \
    [[deprecated("ZLP F")]] float ZLP_##n(A, B) requires(__is_same(A, float) && __is_same(B, float));            \
    template <class A, class B>                                                                                   \
    [[deprecated("ZLP L")]] long double ZLP_##n(A, B) requires(__is_same(A, long double) || __is_same(B, long double)); \
    template <class A, class B>                                                                                   \
    [[deprecated("ZLP D")]] double ZLP_##n(A, B) requires(!(__is_same(A, float) && __is_same(B, float)) &&        \
                                                          !(__is_same(A, long double) || __is_same(B, long double)));

ZLP_P1(sqrt, float, double, long double)
ZLP_P1(cbrt, float, double, long double)
ZLP_P1(sin, float, double, long double)
ZLP_P1(cos, float, double, long double)
ZLP_P1(tan, float, double, long double)
ZLP_P1(asin, float, double, long double)
ZLP_P1(acos, float, double, long double)
ZLP_P1(atan, float, double, long double)
ZLP_P1(exp, float, double, long double)
ZLP_P1(exp2, float, double, long double)
ZLP_P1(log, float, double, long double)
ZLP_P1(log2, float, double, long double)
ZLP_P1(log10, float, double, long double)
ZLP_P1(floor, float, double, long double)
ZLP_P1(ceil, float, double, long double)
ZLP_P1(trunc, float, double, long double)
ZLP_P1(round, float, double, long double)
ZLP_P1(lround, long, long, long)
ZLP_P1(llround, long long, long long, long long)
ZLP_P1(fabs, float, double, long double)
ZLP_P1(rint, float, double, long double)
ZLP_P1(cosh, float, double, long double)
ZLP_P1(tanh, float, double, long double)
ZLP_P2(atan2)
ZLP_P2(pow)
ZLP_P2(hypot)
ZLP_P2(fmod)
ZLP_P2(fmin)
ZLP_P2(fmax)
ZLP_P2(copysign)
ZLP_P2(remainder)
ZLP_P2(nextafter)
