#pragma once

// qvr_std.hpp -- Quake VR's GLM fork (../README.QVR.md): the few standard-library pieces GLM uses, without the
// standard headers. Upstream GLM includes <limits>, <cmath>, <cfloat>, <climits>, <cstddef>, <cstdint>, <cstring> and
// <type_traits>; with the MSVC STL <limits> alone pulls <cwchar> -> the UCRT's wchar.h -> intrin.h (all of the
// x86 intrinsic headers), ~0.35 s in every file that includes a GLM vector (docs/vr-port/BUILD_SPEED.md, "glmvendor").
// GLM's sources name these as glm::qstd::<name> where upstream says std::<name> (the fork's only systematic change).
//
// Same results as the standard ones: the math functions are the compiler builtins the standard library's own float
// and double overloads call (sinf for sin(float), sin for sin(double), ...), checked bit-exact against upstream GLM
// by Misc/quakevr/glm_check (the GLM functions Quake VR uses, on fixed inputs). Clang only (Quake VR builds with
// clang-cl and the NDK's clang); the limits and integer types come from Zancle (Quake/vr/external/zancle).

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Trait/MakeUnsigned.hpp"

#if !defined(__clang__)
#	error "Quake VR's GLM fork (qvr_std.hpp) needs clang's builtins"
#endif

namespace glm{
namespace qstd
{
	typedef za::SizeT size_t;

	typedef za::I8 int8_t;
	typedef za::I16 int16_t;
	typedef za::I32 int32_t;
	typedef za::I64 int64_t;
	typedef za::U8 uint8_t;
	typedef za::U16 uint16_t;
	typedef za::U32 uint32_t;
	typedef za::U64 uint64_t;

	template<typename T>
	struct make_unsigned
	{
		typedef ZA_MAKE_UNSIGNED(T) type;
	};

	// std::numeric_limits: the members GLM reads (is_iec559, is_integer, is_signed, min, max, lowest, epsilon, infinity)
	template<typename T>
	struct numeric_limits
	{
		static constexpr bool is_specialized = false;
		static constexpr bool is_signed = false;
		static constexpr bool is_integer = false;
		static constexpr bool is_iec559 = false;
		static constexpr T min() noexcept { return T(); }
		static constexpr T max() noexcept { return T(); }
		static constexpr T lowest() noexcept { return T(); }
		static constexpr T epsilon() noexcept { return T(); }
		static constexpr T infinity() noexcept { return T(); }
		static constexpr T quiet_NaN() noexcept { return T(); }
	};
	template<typename T> struct numeric_limits<const T> : numeric_limits<T> {};
	template<typename T> struct numeric_limits<volatile T> : numeric_limits<T> {};
	template<typename T> struct numeric_limits<const volatile T> : numeric_limits<T> {};

	template<typename T, bool Signed, T Min, T Max>
	struct numeric_limits_int
	{
		static constexpr bool is_specialized = true;
		static constexpr bool is_signed = Signed;
		static constexpr bool is_integer = true;
		static constexpr bool is_iec559 = false;
		static constexpr T min() noexcept { return Min; }
		static constexpr T max() noexcept { return Max; }
		static constexpr T lowest() noexcept { return Min; }
		static constexpr T epsilon() noexcept { return 0; }
		static constexpr T infinity() noexcept { return 0; }
		static constexpr T quiet_NaN() noexcept { return 0; }
	};
	template<> struct numeric_limits<bool> : numeric_limits_int<bool, false, false, true> {};
	template<> struct numeric_limits<char> : numeric_limits_int<char, (ZA_CHAR_MIN < 0), ZA_CHAR_MIN, ZA_CHAR_MAX> {};
	template<> struct numeric_limits<signed char> : numeric_limits_int<signed char, true, ZA_SIGNED_CHAR_MIN, ZA_SIGNED_CHAR_MAX> {};
	template<> struct numeric_limits<unsigned char> : numeric_limits_int<unsigned char, false, 0, ZA_UNSIGNED_CHAR_MAX> {};
	template<> struct numeric_limits<short> : numeric_limits_int<short, true, ZA_SHORT_MIN, ZA_SHORT_MAX> {};
	template<> struct numeric_limits<unsigned short> : numeric_limits_int<unsigned short, false, 0, ZA_UNSIGNED_SHORT_MAX> {};
	template<> struct numeric_limits<int> : numeric_limits_int<int, true, ZA_INT_MIN, ZA_INT_MAX> {};
	template<> struct numeric_limits<unsigned int> : numeric_limits_int<unsigned int, false, 0, ZA_UNSIGNED_INT_MAX> {};
	template<> struct numeric_limits<long> : numeric_limits_int<long, true, ZA_LONG_MIN, ZA_LONG_MAX> {};
	template<> struct numeric_limits<unsigned long> : numeric_limits_int<unsigned long, false, 0, ZA_UNSIGNED_LONG_MAX> {};
	template<> struct numeric_limits<long long> : numeric_limits_int<long long, true, ZA_LONG_LONG_MIN, ZA_LONG_LONG_MAX> {};
	template<> struct numeric_limits<unsigned long long> : numeric_limits_int<unsigned long long, false, 0, ZA_UNSIGNED_LONG_LONG_MAX> {};

#	define GLM_QVR_FLOAT_LIMITS(T, MAX, MIN, EPS, INF, NAN_)                \
	template<> struct numeric_limits<T>                                       \
	{                                                                         \
		static constexpr bool is_specialized = true;                          \
		static constexpr bool is_signed = true;                               \
		static constexpr bool is_integer = false;                             \
		static constexpr bool is_iec559 = true;                               \
		static constexpr T min() noexcept { return MIN; }                     \
		static constexpr T max() noexcept { return MAX; }                     \
		static constexpr T lowest() noexcept { return -(MAX); }               \
		static constexpr T epsilon() noexcept { return EPS; }                 \
		static constexpr T infinity() noexcept { return INF; }                \
		static constexpr T quiet_NaN() noexcept { return NAN_; }              \
	};
	GLM_QVR_FLOAT_LIMITS(float, ZA_FLOAT_MAX, ZA_FLOAT_MIN, ZA_FLOAT_EPSILON, __builtin_huge_valf(), __builtin_nanf(""))
	GLM_QVR_FLOAT_LIMITS(double, ZA_DOUBLE_MAX, ZA_DOUBLE_MIN, ZA_DOUBLE_EPSILON, __builtin_huge_val(), __builtin_nan(""))
	GLM_QVR_FLOAT_LIMITS(long double, ZA_LONG_DOUBLE_MAX, ZA_LONG_DOUBLE_MIN, ZA_LONG_DOUBLE_EPSILON, __builtin_huge_vall(), __builtin_nanl(""))
#	undef GLM_QVR_FLOAT_LIMITS

	// <cmath>: the float, double and long double overloads, as the standard library declares them (each calls the C
	// function of its type: sinf, sin, sinl)
#	define GLM_QVR_MATH1(name)                                                                   \
	inline float name(float x) { return __builtin_##name##f(x); }                                 \
	inline double name(double x) { return __builtin_##name(x); }                                  \
	inline long double name(long double x) { return __builtin_##name##l(x); }
#	define GLM_QVR_MATH2(name)                                                                   \
	inline float name(float x, float y) { return __builtin_##name##f(x, y); }                     \
	inline double name(double x, double y) { return __builtin_##name(x, y); }                     \
	inline long double name(long double x, long double y) { return __builtin_##name##l(x, y); }

	GLM_QVR_MATH1(sin) GLM_QVR_MATH1(cos) GLM_QVR_MATH1(tan)
	GLM_QVR_MATH1(asin) GLM_QVR_MATH1(acos) GLM_QVR_MATH1(atan)
	GLM_QVR_MATH1(sinh) GLM_QVR_MATH1(cosh) GLM_QVR_MATH1(tanh)
	GLM_QVR_MATH1(asinh) GLM_QVR_MATH1(acosh) GLM_QVR_MATH1(atanh)
	GLM_QVR_MATH1(exp) GLM_QVR_MATH1(exp2) GLM_QVR_MATH1(log) GLM_QVR_MATH1(log2) GLM_QVR_MATH1(sqrt)
	GLM_QVR_MATH1(floor) GLM_QVR_MATH1(ceil) GLM_QVR_MATH1(round) GLM_QVR_MATH1(trunc) GLM_QVR_MATH1(fabs)
	GLM_QVR_MATH2(atan2) GLM_QVR_MATH2(pow) GLM_QVR_MATH2(fmod) GLM_QVR_MATH2(fmin) GLM_QVR_MATH2(fmax)
	GLM_QVR_MATH2(nextafter)
#	undef GLM_QVR_MATH1
#	undef GLM_QVR_MATH2

	inline float fma(float x, float y, float z) { return __builtin_fmaf(x, y, z); }
	inline double fma(double x, double y, double z) { return __builtin_fma(x, y, z); }
	inline long double fma(long double x, long double y, long double z) { return __builtin_fmal(x, y, z); }
	inline float modf(float x, float* i) { return __builtin_modff(x, i); }
	inline double modf(double x, double* i) { return __builtin_modf(x, i); }
	inline long double modf(long double x, long double* i) { return __builtin_modfl(x, i); }
	inline float frexp(float x, int* e) { return __builtin_frexpf(x, e); }
	inline double frexp(double x, int* e) { return __builtin_frexp(x, e); }
	inline long double frexp(long double x, int* e) { return __builtin_frexpl(x, e); }
	inline float ldexp(float x, int e) { return __builtin_ldexpf(x, e); }
	inline double ldexp(double x, int e) { return __builtin_ldexp(x, e); }
	inline long double ldexp(long double x, int e) { return __builtin_ldexpl(x, e); }

	inline int abs(int x) { return __builtin_abs(x); }
	inline long abs(long x) { return __builtin_labs(x); }
	inline long long abs(long long x) { return __builtin_llabs(x); }
	inline float abs(float x) { return __builtin_fabsf(x); }
	inline double abs(double x) { return __builtin_fabs(x); }
	inline long double abs(long double x) { return __builtin_fabsl(x); }

	inline bool isnan(float x) { return __builtin_isnan(x); }
	inline bool isnan(double x) { return __builtin_isnan(x); }
	inline bool isnan(long double x) { return __builtin_isnan(x); }
	inline bool isinf(float x) { return __builtin_isinf(x); }
	inline bool isinf(double x) { return __builtin_isinf(x); }
	inline bool isinf(long double x) { return __builtin_isinf(x); }

	// <cstring>
	inline void* memcpy(void* dst, const void* src, size_t n) { return __builtin_memcpy(dst, src, n); }
	inline int memcmp(const void* a, const void* b, size_t n) { return __builtin_memcmp(a, b, n); }

	// <functional>'s arithmetic function objects (detail/compute_vector_decl.hpp, which GLM 1.0.3's vec3/vec4 include):
	// <functional> itself is one of the most expensive standard headers.
	template<typename T> struct plus { constexpr T operator()(T const& a, T const& b) const { return a + b; } };
	template<typename T> struct minus { constexpr T operator()(T const& a, T const& b) const { return a - b; } };
	template<typename T> struct multiplies { constexpr T operator()(T const& a, T const& b) const { return a * b; } };
	template<typename T> struct divides { constexpr T operator()(T const& a, T const& b) const { return a / b; } };
	template<typename T> struct modulus { constexpr T operator()(T const& a, T const& b) const { return a % b; } };
}//namespace qstd
}//namespace glm
