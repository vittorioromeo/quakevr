// glm_check.cpp -- bit-exact check of Quake VR's GLM fork (Quake/vr/external/glm/README.QVR.md) against upstream GLM.
//
// Runs the GLM functions Quake VR uses (a grep of glm:: in Quake/ and Tools/) on fixed pseudo-random inputs and
// special values, and prints one line per function: its name and an FNV-1a hash of every result's bytes. The same
// file built against upstream GLM 1.0.1 printed glm_check_upstream.txt; glm_check.sh builds it against the fork (as
// the engine's Release, clang-cl /O2) and compares. Inputs are read through volatile so the library calls run, as
// they do in the game, instead of being folded at compile time.
//
// GLM_CHECK_ALL_HEADERS: also includes every gtc/gtx header (the fork keeps them compiling; Quake VR uses none of gtx).

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>

#ifdef GLM_CHECK_ALL_HEADERS
#include "glm_check_all_headers.inc"
#endif

#include <stdio.h>

namespace
{
unsigned long long g_hash;
unsigned int g_seed = 12345u;
constexpr int N = 256;

template <typename T>
void put(const T& v)
{
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&v);
    for (unsigned i = 0; i < sizeof(T); ++i)
    {
        g_hash ^= p[i];
        g_hash *= 1099511628211ull;
    }
}

void begin()
{
    g_hash = 14695981039346656037ull;
}

void end(const char* name)
{
    printf("%-28s %016llx\n", name, g_hash);
}

float rnd(float lo, float hi)
{
    g_seed = g_seed * 1664525u + 1013904223u;
    return lo + (hi - lo) * (float)(g_seed >> 8) * (1.0f / 16777216.0f);
}

// Inputs: special values first, then pseudo-random ones.
volatile float vf[N];
volatile float vu[N]; // [-1, 1]
volatile float vp[N]; // positive

float F(int i) { return vf[i % N]; }
float U(int i) { return vu[i % N]; }
float P(int i) { return vp[i % N]; }
glm::vec2 V2(int i) { return glm::vec2(F(i), F(i + 7)); }
glm::vec3 V3(int i) { return glm::vec3(F(i), F(i + 7), F(i + 13)); }
glm::vec4 V4(int i) { return glm::vec4(F(i), F(i + 7), F(i + 13), F(i + 29)); }
glm::dvec3 D3(int i) { return glm::dvec3(F(i), F(i + 7), F(i + 13)) * 1.0000001; }
glm::ivec3 I3(int i) { return glm::ivec3((int)(F(i) * 1000.0f), (int)(F(i + 7) * 1000.0f), (int)(F(i + 13) * 1000.0f)); }
glm::vec3 NV3(int i)
{
    const glm::vec3 v = V3(i) + glm::vec3(0.5f, 0.25f, 0.125f);
    return v / glm::length(v);
}
glm::quat Q(int i) { return glm::angleAxis(F(i), NV3(i + 3)); }
glm::mat3 M3(int i) { return glm::mat3(V3(i), V3(i + 1), V3(i + 2)); }
glm::mat4 M4(int i) { return glm::mat4(V4(i), V4(i + 1), V4(i + 2), V4(i + 3)); }
glm::dmat3 DM3(int i) { return glm::dmat3(D3(i), D3(i + 1), D3(i + 2)); }

void init()
{
    static constexpr float specials[] = {0.0f, -0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 2.0f, 1e-30f, -1e-30f, 1e-6f, 1e6f,
                                         -1e6f, 3.14159265f, -3.14159265f, 1.5707963f, 100.0f};
    for (int i = 0; i < N; ++i)
    {
        const int ns = (int)(sizeof(specials) / sizeof(specials[0]));
        vf[i] = i < ns ? specials[i] : rnd(-10.0f, 10.0f);
        vu[i] = i < 4 ? (float)(i % 2 ? -1 : 1) * (i < 2 ? 1.0f : 0.0f) : rnd(-1.0f, 1.0f);
        vp[i] = i < 3 ? (i == 0 ? 1e-20f : (i == 1 ? 1.0f : 1e20f)) : rnd(0.001f, 100.0f);
    }
}

#define CHECK(name, expr)               \
    do                                  \
    {                                   \
        begin();                        \
        for (int i = 0; i < N; ++i)     \
        {                               \
            const auto r_ = (expr);     \
            put(r_);                    \
        }                               \
        end(name);                      \
    } while (0)
} // namespace

int main()
{
    init();

    // scalars
    CHECK("radians", glm::radians(F(i)));
    CHECK("degrees", glm::degrees(F(i)));
    CHECK("sin", glm::sin(F(i)));
    CHECK("cos", glm::cos(F(i)));
    CHECK("tan", glm::tan(F(i)));
    CHECK("asin", glm::asin(U(i)));
    CHECK("acos", glm::acos(U(i)));
    CHECK("atan1", glm::atan(F(i)));
    CHECK("atan2", glm::atan(F(i), F(i + 5)));
    CHECK("sinh", glm::sinh(U(i) * 3.0f));
    CHECK("cosh", glm::cosh(U(i) * 3.0f));
    CHECK("sqrt", glm::sqrt(P(i)));
    CHECK("inversesqrt", glm::inversesqrt(P(i)));
    CHECK("pow", glm::pow(P(i), F(i + 3) * 0.3f));
    CHECK("exp", glm::exp(U(i) * 20.0f));
    CHECK("log", glm::log(P(i)));
    CHECK("log2", glm::log2(P(i)));
    CHECK("floor", glm::floor(F(i)));
    CHECK("ceil", glm::ceil(F(i)));
    CHECK("fract", glm::fract(F(i)));
    CHECK("mod", glm::mod(F(i), P(i + 1)));
    CHECK("abs", glm::abs(F(i)));
    CHECK("abs_int", glm::abs((int)(F(i) * 1000.0f)));
    CHECK("sign", glm::sign(F(i)));
    CHECK("min", glm::min(F(i), F(i + 1)));
    CHECK("max", glm::max(F(i), F(i + 1)));
    CHECK("clamp", glm::clamp(F(i), -2.0f, 3.0f));
    CHECK("mix", glm::mix(F(i), F(i + 1), U(i + 2)));
    CHECK("smoothstep", glm::smoothstep(-1.0f, 2.0f, F(i)));
    CHECK("isnan_isinf", (int)glm::isnan(F(i) / F(i + 1)) * 2 + (int)glm::isinf(F(i) / F(i + 1)));
    CHECK("constants", glm::pi<float>() * F(i) + glm::two_pi<float>() + glm::half_pi<float>() + glm::epsilon<float>());
    CHECK("constants_d", glm::pi<double>() * F(i) + glm::two_pi<double>() + glm::epsilon<double>());

    // vectors
    CHECK("vec3_arith", V3(i) + V3(i + 1) * F(i + 2) - V3(i + 3) / P(i + 4));
    CHECK("vec3_div_vec", V3(i) / (glm::abs(V3(i + 1)) + 0.5f));
    CHECK("vec3_dot", glm::dot(V3(i), V3(i + 1)));
    CHECK("vec3_cross", glm::cross(V3(i), V3(i + 1)));
    CHECK("vec3_length", glm::length(V3(i)));
    CHECK("vec3_distance", glm::distance(V3(i), V3(i + 1)));
    CHECK("vec3_normalize", glm::normalize(V3(i) + glm::vec3(0.1f)));
    CHECK("vec3_abs_floor_ceil", glm::abs(V3(i)) + glm::floor(V3(i + 1)) * 3.0f + glm::ceil(V3(i + 2)) * 7.0f);
    CHECK("vec3_fract_mod", glm::fract(V3(i)) + glm::mod(V3(i + 1), 2.5f));
    CHECK("vec3_min_max", glm::min(V3(i), V3(i + 1)) + glm::max(V3(i + 2), F(i + 3)) * 2.0f);
    CHECK("vec3_clamp", glm::clamp(V3(i), -1.0f, 2.0f) + glm::clamp(V3(i), V3(i + 1), V3(i + 1) + 1.0f));
    CHECK("vec3_mix", glm::mix(V3(i), V3(i + 1), U(i + 2)) + glm::mix(V3(i), V3(i + 1), V3(i + 2)));
    CHECK("vec3_smoothstep", glm::smoothstep(glm::vec3(-1.0f), glm::vec3(2.0f), V3(i)));
    CHECK("vec3_sign_sin_cos", glm::sign(V3(i)) + glm::sin(V3(i)) * 3.0f + glm::cos(V3(i)) * 5.0f);
    CHECK("vec3_sqrt_pow", glm::sqrt(glm::abs(V3(i))) + glm::pow(glm::abs(V3(i)), glm::vec3(0.7f)));
    CHECK("vec3_radians_degrees", glm::radians(V3(i)) + glm::degrees(V3(i + 1)));
    CHECK("vec3_relational",
          (int)glm::any(glm::greaterThan(V3(i), V3(i + 1))) + 2 * (int)glm::all(glm::lessThan(V3(i), V3(i + 1))) +
              4 * (int)glm::any(glm::lessThanEqual(V3(i), V3(i + 2))) +
              8 * (int)glm::all(glm::greaterThanEqual(V3(i), V3(i + 2))) + 16 * (int)glm::all(glm::equal(V3(i), V3(i))) +
              32 * (int)(V3(i) == V3(i + 1)) + 64 * (int)(V3(i) != V3(i)));
    CHECK("vec2", glm::dot(V2(i), V2(i + 1)) + glm::length(V2(i)) + glm::distance(V2(i), V2(i + 2)));
    CHECK("vec2_normalize_minmax", glm::normalize(V2(i) + 0.1f) + glm::min(V2(i), V2(i + 1)) + glm::max(V2(i), 0.5f));
    CHECK("vec4", glm::dot(V4(i), V4(i + 1)) + glm::length(V4(i)));
    CHECK("vec4_normalize_minmax", glm::normalize(V4(i) + 0.1f) + glm::min(V4(i), V4(i + 1)) + glm::max(V4(i), 0.5f));
    // (the operators GLM 1.0.3 reimplemented: negation keeps the sign of zero, row-vector * matrix sums in order)
    CHECK("vec_negate", glm::vec4(-V2(i), -V3(i).x, -F(i)) + -V4(i + 1) * 0.0f);
    CHECK("vec3_negate_zero", -glm::vec3(0.0f, F(i), -0.0f));
    CHECK("vec3_compound", ((V3(i) += F(i + 1)) -= V3(i + 2)) *= glm::vec3(P(i + 3)));
    CHECK("vec4_compound", ((V4(i) += F(i + 1)) -= V4(i + 2)) * P(i + 3) / V4(i + 3));
    CHECK("vec4_mul_mat4", V4(i) * M4(i + 1));
    CHECK("mat4_mul_vec4", M4(i) * V4(i + 1));
    CHECK("mat4_mul_mat4", M4(i) * M4(i + 4));
    CHECK("mat4_scalar", M4(i) * F(i + 1) + M4(i + 2) - M4(i + 3) / P(i));
    CHECK("dvec3_arith", D3(i) + D3(i + 1) * (double)F(i + 2) - D3(i + 3) / (double)P(i + 4));
    CHECK("dvec3_geom", glm::dot(D3(i), D3(i + 1)) + glm::length(D3(i)) + glm::distance(D3(i), D3(i + 2)));
    CHECK("dvec3_cross_normalize", glm::cross(D3(i), D3(i + 1)) + glm::normalize(D3(i) + 0.1));
    CHECK("ivec3", I3(i) + I3(i + 1) * 3 - glm::abs(I3(i + 2)) + glm::min(I3(i), I3(i + 3)) + glm::max(I3(i), 5));
    CHECK("ivec2", glm::ivec2(I3(i)) * glm::ivec2(2, -3) + glm::ivec2(I3(i + 1)));
    CHECK("bitCount", glm::bitCount((unsigned)(I3(i).x * 7919)) + glm::bitCount(glm::uvec3(I3(i))).y);
    CHECK("make_vec3", glm::make_vec3(glm::value_ptr(V4(i))));

    // matrices
    CHECK("mat3_mul_vec", M3(i) * V3(i + 5) + V3(i + 6) * M3(i));
    CHECK("mat3_mul_mat", M3(i) * M3(i + 3));
    CHECK("mat3_inverse", glm::inverse(M3(i) + glm::mat3(3.0f)));
    CHECK("mat3_transpose", glm::transpose(M3(i)));
    CHECK("mat3_determinant", glm::determinant(M3(i)));
    CHECK("mat3_outerProduct", glm::outerProduct(V3(i), V3(i + 1)));
    CHECK("mat3_scalar", M3(i) * F(i + 1) + M3(i + 2) - M3(i + 3) / P(i));
    CHECK("dmat3", glm::inverse(DM3(i) + glm::dmat3(3.0)) * D3(i + 5));
    CHECK("mat4_mul", M4(i) * M4(i + 4) * V4(i + 2));
    CHECK("mat4_inverse", glm::inverse(M4(i) + glm::mat4(4.0f)));
    CHECK("mat4_transpose_det", glm::transpose(M4(i)) * glm::determinant(M4(i + 1)));
    CHECK("mat4_translate", glm::translate(M4(i), V3(i + 1)));
    CHECK("mat4_rotate", glm::rotate(M4(i), F(i + 1), NV3(i + 2)));
    CHECK("mat4_scale", glm::scale(M4(i), V3(i + 1)));
    CHECK("mat4_ortho", glm::ortho(F(i), F(i) + P(i + 1), F(i + 2), F(i + 2) + P(i + 3), -P(i + 4), P(i + 5)));
    CHECK("mat4_lookAt", glm::lookAt(V3(i), V3(i) + NV3(i + 1), glm::vec3(0.0f, 0.0f, 1.0f)));
    CHECK("mat4_make_value_ptr", glm::make_mat4(glm::value_ptr(M4(i))));
    CHECK("mat3_from_mat4", glm::mat3(M4(i)));

    // quaternions
    CHECK("quat_angleAxis", Q(i));
    CHECK("quat_mul", Q(i) * Q(i + 1));
    CHECK("quat_mul_vec", Q(i) * V3(i + 1) + V3(i + 2) * Q(i + 3));
    CHECK("quat_conjugate_inverse", glm::conjugate(Q(i)) * glm::inverse(Q(i + 1) * 1.5f));
    CHECK("quat_normalize_length", glm::normalize(Q(i) * 2.0f) * glm::length(Q(i + 1)) * glm::dot(Q(i), Q(i + 2)));
    CHECK("quat_slerp", glm::slerp(Q(i), Q(i + 1), U(i + 2) * 0.5f + 0.5f));
    CHECK("quat_mix", glm::mix(Q(i), Q(i + 1), U(i + 2) * 0.5f + 0.5f));
    CHECK("mat3_cast", glm::mat3_cast(Q(i)));
    CHECK("mat4_cast", glm::mat4_cast(Q(i)));
    CHECK("quat_cast_mat3", glm::quat_cast(glm::mat3_cast(Q(i))));
    CHECK("quat_cast_mat4", glm::quat_cast(glm::mat4_cast(Q(i))));
    CHECK("quat_cast_noisy", glm::quat_cast(glm::mat3_cast(Q(i)) + M3(i + 1) * 0.01f));
    CHECK("quat_angle_axis", glm::angle(Q(i)) * glm::axis(Q(i + 1)));
    CHECK("quat_rotate", glm::rotate(Q(i), F(i + 1), NV3(i + 2)));
    CHECK("quatLookAt", glm::quatLookAt(NV3(i), glm::vec3(0.0f, 0.0f, 1.0f)));
    CHECK("quat_eq", (int)(Q(i) == Q(i)) + 2 * (int)(Q(i) != Q(i + 1)));
    CHECK("quat_from_vecs", glm::quat(NV3(i), NV3(i + 1)));
    CHECK("quat_euler", glm::quat(V3(i)) * glm::eulerAngles(Q(i + 1)).x);

    return 0;
}
