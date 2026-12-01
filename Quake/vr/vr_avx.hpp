#pragma once

// vr_avx.hpp -- the few AVX operations vr_ao.cpp's raysAvx uses, without <immintrin.h> (bs3headers: clang's includes
// every x86 extension's header, ~280 ms of parsing in each file that includes it). Each is what clang's avxintrin.h
// defines it as (the same vector expression or builtin, the same attributes): the code generated is the same.
// Only where QVR_SIMD_SSE2 is (x64); with another compiler than clang, <immintrin.h> itself.

#if defined(__clang__)

    #define QVR_AVX_FN \
        static inline __attribute__((__always_inline__, __nodebug__, __target__("avx"), __min_vector_width__(256)))

namespace qvr::avx
{
using F8   = float __attribute__((__vector_size__(32), __aligned__(32))); // __m256
using V8sf = float __attribute__((__vector_size__(32)));                  // __v8sf
using V8su = unsigned __attribute__((__vector_size__(32)));               // __v8su
using V8si = int __attribute__((__vector_size__(32)));                    // __v8si

// The comparisons' predicates (avxintrin.h's _CMP_*)
constexpr int cmpLtOq  = 0x11;
constexpr int cmpNltUq = 0x15;
constexpr int cmpNgtUq = 0x1a;
constexpr int cmpGtOq  = 0x1e;

QVR_AVX_FN F8 add(F8 a, F8 b)
{
    return (F8)((V8sf)a + (V8sf)b);
}
QVR_AVX_FN F8 sub(F8 a, F8 b)
{
    return (F8)((V8sf)a - (V8sf)b);
}
QVR_AVX_FN F8 mul(F8 a, F8 b)
{
    return (F8)((V8sf)a * (V8sf)b);
}
QVR_AVX_FN F8 div(F8 a, F8 b)
{
    return (F8)((V8sf)a / (V8sf)b);
}
QVR_AVX_FN F8 bitAnd(F8 a, F8 b)
{
    return (F8)((V8su)a & (V8su)b);
}
QVR_AVX_FN F8 blendv(F8 a, F8 b, F8 mask)
{
    return (F8)__builtin_ia32_blendvps256((V8sf)a, (V8sf)b, (V8sf)mask);
}
template <int Pred>
QVR_AVX_FN F8 cmp(F8 a, F8 b)
{
    return (F8)__builtin_ia32_cmpps256((V8sf)a, (V8sf)b, Pred);
}
QVR_AVX_FN F8 set1(float w)
{
    return __extension__(F8){w, w, w, w, w, w, w, w};
}
QVR_AVX_FN F8 set1Bits(int i) // _mm256_castsi256_ps(_mm256_set1_epi32(i))
{
    return (F8)(V8si){i, i, i, i, i, i, i, i};
}
QVR_AVX_FN F8 zero()
{
    return __extension__(F8){0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
}
QVR_AVX_FN F8 load(const float* p) // 32-byte aligned
{
    return *(const F8*)p;
}
QVR_AVX_FN void store(float* p, F8 a) // 32-byte aligned
{
    *(F8*)p = a;
}
} // namespace qvr::avx

    #undef QVR_AVX_FN

#else

    #include <immintrin.h>

namespace qvr::avx
{
using F8               = __m256;
constexpr int cmpLtOq  = _CMP_LT_OQ;
constexpr int cmpNltUq = _CMP_NLT_UQ;
constexpr int cmpNgtUq = _CMP_NGT_UQ;
constexpr int cmpGtOq  = _CMP_GT_OQ;
inline F8     add(F8 a, F8 b)
{
    return _mm256_add_ps(a, b);
}
inline F8 sub(F8 a, F8 b)
{
    return _mm256_sub_ps(a, b);
}
inline F8 mul(F8 a, F8 b)
{
    return _mm256_mul_ps(a, b);
}
inline F8 div(F8 a, F8 b)
{
    return _mm256_div_ps(a, b);
}
inline F8 bitAnd(F8 a, F8 b)
{
    return _mm256_and_ps(a, b);
}
inline F8 blendv(F8 a, F8 b, F8 mask)
{
    return _mm256_blendv_ps(a, b, mask);
}
template <int Pred>
inline F8 cmp(F8 a, F8 b)
{
    return _mm256_cmp_ps(a, b, Pred);
}
inline F8 set1(float w)
{
    return _mm256_set1_ps(w);
}
inline F8 set1Bits(int i)
{
    return _mm256_castsi256_ps(_mm256_set1_epi32(i));
}
inline F8 zero()
{
    return _mm256_setzero_ps();
}
inline F8 load(const float* p)
{
    return _mm256_load_ps(p);
}
inline void store(float* p, F8 a)
{
    _mm256_store_ps(p, a);
}
} // namespace qvr::avx

#endif
