#pragma once

// vr_gfx_selftest.hpp -- vr_gfx_selftest: one page of everything gfx:: draws (each Shade with each Blend, once, tubes,
// bent meshes, particles, triangles kept in a buffer, a 2D canvas), to compare two renderers by. vr_gfx_selftest.cpp is
// the same file in the Vulkan port's tree and in its reference (OpenGL): it draws through vr_gfx.hpp alone. What it draws
// into, and under which view, is behind the five functions here, which each renderer has its own of
// (vr_gfx_selftest_gl.cpp). docs/vr-port/vulkan/DUMP_NAMES.md says how the pages are compared.

#include "vr_gfx.hpp"

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr::gfx::selftest
{

inline constexpr const char* pageName = "vr_gfx_selftest"; // the command, and the page's label for vr_dump

// The scene view that sceneViewProjection(), sceneCamera() and the scene's fog give while a page is drawn.
struct View
{
    glm::mat4 viewProjection{1.f};
    glm::vec3 eye{0.f}, right{0.f, -1.f, 0.f}, up{0.f, 0.f, 1.f};
    glm::vec4 fog{0.f}; // rgb, density
    float     tone{1.f};
};

// Calls `draw` where a pass may be begun: at once, or while the next frame is recorded.
void whenDrawing(void (*draw)());

// A texture of one level, R32F, `red` its rows: what State::sceneDistances takes. destroyTexture frees it.
[[nodiscard]] Texture distancesTexture(int width, int height, const float* red, const char* label);

// A page of width x height, RGBA8 with a depth and stencil buffer (reversed Z: 0 the farthest), one sample, cleared to
// `clear`, and drawn into from here on. False, with the reason said, when it can't.
[[nodiscard]] bool beginPage(int width, int height, const glm::vec4& clear);
void               setView(const View& view);
void               endPage(); // the engine's view and target as they were

void command_f();  // vr_gfx_selftest
void eyesTest_f(); // vr_gfx_eyes_test (vr_gfx_eyes_test.cpp; the port's alone)

} // namespace qvr::gfx::selftest
