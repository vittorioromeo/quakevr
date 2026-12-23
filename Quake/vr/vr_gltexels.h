// vr_gltexels.h -- read-only shader storage read through buffer textures, for the GPUs with few storage blocks a stage
// (quest2black, 2026-12-23: the Quest 2's Adreno 650 has 4 in a vertex and 4 in a fragment shader; the models' need 9
// and 5, the lit world's fragment 5: over the limit a program does not link and nothing it draws is seen).
#pragma once

#include "q_stdinc.h"
#include "q_gl.h"

#ifdef __cplusplus
extern "C"
{
#endif

    // GL_BindBufferRange: a storage binding set: the buffer textures that stand for it follow (nothing while off).
    void VR_GLTexelsBind(GLuint binding, GLuint buffer, GLintptr offset, GLsizeiptr size);
    // GL_Init: the alignment a storage range's start needs to be a buffer texture's too (1 while off).
    int VR_GLTexelsAlign(void);
    // VR_ClientInit: vr_gltexels_test.
    void VR_GLTexelsInit(void);

#ifdef __cplusplus
}

    #include "Zancle/String/String.hpp"

namespace qvr::gltexels
{
// VR_GLLimitsDecide: on for the run, before the first shader is made; off (the default) changes nothing anywhere.
void               turnOn();
[[nodiscard]] bool on();
// The most storage blocks a stage of any program holds with it on (vr_gl_limits_audit checks them).
constexpr int vertexBlocks   = 4;
constexpr int fragmentBlocks = 4;

constexpr int arrayCount = 11; // the table's (vr_gltexels.cpp)
using TexBufferRangeFn   = void(APIENTRY*)(GLenum, GLenum, GLuint, GLintptr, GLsizeiptr);

struct State
{
    bool             on = false;
    GLuint           textures[arrayCount]{};
    TexBufferRangeFn texBufferRange = nullptr;
};
// The GL context's: a part of the storage limits' state (vr_gllimits.cpp has it).
[[nodiscard]] State& state();

// An OpenGL ES shader's text with the table's blocks as buffer textures ("Dents[i]" a texelFetch); the text as it was
// while off.
[[nodiscard]] za::String rewrite(const za::String& text);
// The rewrite whether on or not (its test).
[[nodiscard]] za::String rewriteText(const char* text);
} // namespace qvr::gltexels
#endif
