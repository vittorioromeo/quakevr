#pragma once

// vr_pch.hpp -- the VR module's precompiled header: the libraries and the engine headers nearly every Quake/vr file
// includes, parsed once per build instead of in each of them (most of a file's parsing was these: glm and the
// standard headers under it, the Windows SDK's intrin.h under <cwchar>, quakedef.h). Windows and Linux: vr.cmake (was
// quakevr.props, created by vr_pch.cpp, forced into every Quake/vr .cpp); Linux: vr.cmake (target_precompile_headers).
//
// Forced in, it would hide a missing include: every file still includes what it uses, and the build without it checks
// that (Misc/quakevr/check_nopch.sh: CMake -DQVR_PCH=OFF).
//
// Only headers that rarely change belong here: a change to any of them rebuilds every VR file (the module's own
// headers, vr_cvars.hpp and its list among them, stay out). In the order vr_engine.hpp needs: the C++ libraries before
// the engine's function-like macros.

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

// The common glm types made complete here, once: a class template is instantiated where a file first needs it whole (a
// member, a sizeof, an initializer), and without this that was every VR file's first header that held a glm::vec3 or a
// glm::mat4 (vr_hands.hpp, vr_backend.hpp: 15-30 ms in each of ~250 files). The operators the module uses most are
// instantiated here too (clang-cl builds the PCH with -fpch-instantiate-templates): each file then only emits them.
static_assert(sizeof(glm::vec2) == 8 && sizeof(glm::vec3) == 12 && sizeof(glm::vec4) == 16 && sizeof(glm::ivec2) == 8 &&
              sizeof(glm::ivec3) == 12 && sizeof(glm::mat3) == 36 && sizeof(glm::mat4) == 64 && sizeof(glm::quat) == 16);
namespace qvr::pch_detail
{
inline glm::vec3 instantiateGlm(const glm::vec3& a,
                                const glm::vec3& b,
                                float            s,
                                const glm::mat4& m,
                                const glm::mat3& m3,
                                const glm::quat& q)
{
    const glm::vec4 h  = m * glm::vec4(a, 1.0f) + glm::vec4(s) + glm::vec4(s, s, s, s);
    const glm::mat4 mm = m * m * glm::mat4(1.0f) * glm::mat4(glm::mat3(m));
    const glm::quat qq = q * q * glm::quat(s, s, s, s) * glm::quat(a) * glm::conjugate(q);
    glm::vec3       r(s);
    r += glm::vec3(s, s, s) + glm::vec3(glm::vec2(s, s), s);
    r *= s;
    return (a + b) * s - (a - b) / s + glm::vec3(h) + glm::vec3(mm[0]) + qq * a + m3 * b +
           glm::cross(a, b) * glm::dot(a, b) + glm::normalize(a) * glm::length(b) - (-a) +
           glm::vec3(glm::vec2(s), s) * b + glm::mat3_cast(q) * a + r + glm::vec3(glm::inverse(m)[1]) +
           glm::vec3(glm::transpose(m3)[2]) + a * b + glm::distance(a, b);
}
} // namespace qvr::pch_detail

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

// Android: jni.h before the engine: its JNIEnv methods name a parameter `cls`, which client.h's splitscreen macro would
// rewrite (vr_backend_openxr_internal.hpp includes it first too, for the build without this header).
#if defined(__ANDROID__)
    #include <jni.h>
#endif

// Sided groups precompile the shared libraries only. Engine headers (world.h
// in particular) must see the group's own side and explicit include choices.
#if !defined(QVR_CLIENT_TU) && !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
    #include "vr_engine.hpp"
#endif
