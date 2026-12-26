#pragma once

// vr_glutil_gl.hpp -- the OpenGL helpers that files not yet ported to Vulkan still call (vr_glutil.hpp's, before). None
// of it draws any more (gl_null.c); it goes with its last caller (docs/vr-port/vulkan/DESIGN.md, piece H3).

#include "q_defs.h"
#include "q_gl.h"
#include "vk/qvk.h"

#include "Zancle/Base/SizeT.hpp"

extern "C" qboolean GL_GetShaderStorageRange(GLuint index, GLuint* buffer, GLintptr* offset, GLsizeiptr* size); // gl_rmisc.c

namespace qvr::gfx
{

struct StorageBuffer;

// The full-screen triangle's vertex shader (no inputs: gl_VertexID's three corners cover the viewport), the one the
// VR module's full-screen passes share (bloom, dynres, flatlook, foveated, the mirror, TAA's apply, upscale, the visor,
// the water's distances).
inline constexpr const char* fullscreenTriangleVs = ""; // Quake/shaders/common/fullscreen.vert

// Links a program of vertex shader `vs` and fragment (or compute) shader `fs` (either may be 0: not attached), then
// deletes the shaders. A failed link warns with the info log, deletes the program and gives 0; else the program,
// labelled `name`.
[[nodiscard]] GLuint linkProgram(GLuint vs, GLuint fs, const char* name);

// Whether `shader` (just compiled, labelled `name`) compiled: a failure warns with the info log. True without reading
// its status while the checks are deferred (beginDeferredChecks): read then at endDeferredChecks.
[[nodiscard]] bool compiled(GLuint shader, const char* name);

// gfx::precompilePrograms with the driver's parallel compile (gl_parallel_compile_able): between these, every
// compile and link is queued without reading its status (linkProgram gives the program), so the driver's threads take
// them all; endDeferredChecks then reads each one's statuses in order, warns as compiled/linkProgram would and labels
// the programs (the driver's glObjectLabel waits for the link: 480 of a cold 555 ms). A program that failed is
// handled as a one-at-a-time make would have: its owner (ownDeferred) gets 0 and its failure flag set, so it takes its
// fallback or skips its pass, and the program is deleted. (One with no owner said: relinked to a program that draws
// nothing, a safety net.) Without the extension they do nothing.
void beginDeferredChecks();
void endDeferredChecks();
// Says again, as one "ENGINE ERROR" line, the programs that failed since its last call (VR_NewMap): the start-up ones
// print before the log the test harnesses read begins (its autoexec line).
void reportFailures();
// Whether the driver has finished every deferred program (GL_COMPLETION_STATUS_KHR: never waits); true when none.
[[nodiscard]] bool deferredComplete();

// Called by a program's owner right after making it (`program` and `failed`, null if it has no flag, are its own
// variables, alive until endDeferredChecks): while the checks are deferred, if the program turns out to have failed,
// endDeferredChecks sets `program` to 0 and `*failed` to true. Otherwise nothing.
void ownDeferred(GLuint& program, bool* failed);

// Whether the framebuffer bound to GL_FRAMEBUFFER is complete.
[[nodiscard]] bool boundFramebufferComplete();

// A texture's, a framebuffer's name out of a reserve (the driver answers glGen* at once only when it has no work
// queued: in play the call waits for it, up to a GPU frame). topUpNames (VR_NewMap) fills the reserve while a map loads.
[[nodiscard]] GLuint textureName();
[[nodiscard]] GLuint framebufferName();
void                 topUpNames();

// The label of a texture or framebuffer made in play (`label` a literal), written at the next writeLabels: the driver
// takes a label only once it has done all its queued work. Written by topUpNames and before vr_vram_report reads them.
void labelLater(GLenum kind, GLuint name, const char* label);
void writeLabels();
void forgetLabel(GLenum kind, GLuint name); // (the object is deleted: GL hands its name out again)

// The bound framebuffer draws no colour (glDrawBuffers with GL_NONE: the form ES has).
void drawNoColour();

// `size` bytes at `offset` of the buffer bound to `target` read into `out`, waiting for the GPU: glGetBufferSubData,
// or under -glescompat a read mapping (ES has no glGetBufferSubData). False when neither can.
[[nodiscard]] bool readBuffer(GLenum target, GLintptr offset, GLsizeiptr size, void* out);

// Level 0 of the 2D texture `tex` set to `rgba` everywhere: glClearTexImage, or under -glescompat a clear through a
// framebuffer (ES has no glClearTexImage; `tex` must be colour-renderable). The framebuffer binding is kept.
void clearTexture(GLuint tex, const float rgba[4]);

// Level `level` of the texture bound to `target` (GL_TEXTURE_2D, 3D, 2D_ARRAY or a cube face) read into `out` as
// glGetTexImage would (`format` GL_RGBA, GL_RGB, GL_RED or GL_DEPTH_COMPONENT; `type` GL_UNSIGNED_BYTE or GL_FLOAT;
// the pack alignment kept), waiting for the GPU. With `esForm` (VR_GLGetTexImage under -glescompat) the OpenGL ES
// form, since ES has no glGetTexImage: each layer attached to a framebuffer and read with glReadPixels in the
// format ES guarantees (RGBA bytes from normalized textures, RGBA floats from float ones), then converted; a depth
// texture (2D) copied first, bit for bit, into an R32UI one (ES reads no depth). False when it cannot (`out` zeroed
// when `format` and `type` are ones listed):
// an integer, compressed or not colour-renderable texture under the ES form, or a format or type not listed.
[[nodiscard]] bool readTexImage(GLenum target, GLint level, GLenum format, GLenum type, void* out, bool esForm);

// vr_gles_readback_test's part: level `level` of the texture bound to `target` read both ways (readTexImage with and
// without esForm) as `format`/`type`: 1 the same bytes, 0 not (a warning names `what`), -1 the ES form cannot read it
// (an integer or compressed texture: skipped).
[[nodiscard]] int readTexImageSame(GLenum target, GLint level, GLenum format, GLenum type, const char* what);

// A graphics program from GLSL sources (no `fragment`: depth only), labelled `name`; 0, with a warning, if it does not build.
[[nodiscard]] unsigned glProgram(const char* vertex, const char* fragment, const char* name);

// Nothing any more: a draw names its storage buffers (gfx::range), its textures are in its block or its view.
void bindStorage(unsigned binding, const StorageBuffer& buffer);
void bindTexture(unsigned unit, qvk_tex texture);

// The framebuffer the scene is drawn into (R_SetupGL's; VR_SceneTarget its textures and viewport), 0 the window's own.
[[nodiscard]] GLuint sceneFramebuffer();

// The 2D batch's blend as begin2D wants it (gl_draw.c's bits).
void canvasBlendAlpha();

} // namespace qvr::gfx

// The modules' own (each as its first use would make them; gfx::precompilePrograms calls them).
namespace qvr::bloom
{
void precompilePrograms();
}
namespace qvr::bttrails
{
void precompilePrograms();
}
namespace qvr::dynres
{
void precompilePrograms();
}
namespace qvr::foveated
{
void precompilePrograms();
}
namespace qvr::haze
{
void precompilePrograms();
}
namespace qvr::lighting
{
void precompilePrograms();
}
namespace qvr::stereo
{
void precompilePrograms();
}
namespace qvr::temporal
{
void precompilePrograms();
}
namespace qvr::upscale
{
void precompilePrograms();
}
namespace qvr::water
{
void precompilePrograms();
}
