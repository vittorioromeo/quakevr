// vr_gfx_gl.cpp -- vr_gfx.hpp on Ironwail's OpenGL renderer: one shader (a program per shade) for the
// module's triangles, framebuffer-backed targets, and Ironwail's 2D functions (Draw_*, glcanvas) pointed
// at a target. The only GL in the module besides the stereo view setup (vr_stereo.cpp), the
// OpenXR graphics binding and the engine's own entity hooks.

#include <stddef.h>
#include "vr_glutil.hpp"
#include "vr_gfx.hpp"
#include "vr_diskcache.hpp"
#include "vr_flatfov_glsl.h"
#include "vr_flatplay.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "q_version.h"
#include "sys.h"
#include "q_gl.h"
#include "console.h"
#include "wad.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_engine_draw.hpp"
#include "vr_engine_render.hpp"
#include "vr_alloccount.h"
#include "vr_profile.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "vr_retro.h"
#include "vr_retro.hpp"
#include "vr_foveated.hpp"
#include "vr_gatepicture.hpp"
#include "vr_gatetransition.hpp"
#include "vr_stereo.hpp"
#include "vr_temporal.hpp"
#include "vr_flatlook.hpp"
#include "vr_visor.hpp"
#include "vr_particles.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "vr_name_hash.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/String/ToString.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_api_fs.h"
#include "vr_api_client.h"
#include "q_gltypes.h"
#include "vr_api_render.h"

#include "SDL_video.h"


#ifndef GL_TEXTURE_LOD_BIAS
    #define GL_TEXTURE_LOD_BIAS 0x8501
#endif

namespace qvr::gfx
{
namespace
{

constexpr const char* vertexShader = ""; // Quake/shaders/gfx/triangles.vert

// MODE: the Shade, one program each (compiled with "#define MODE n" and BLENDED, programFor): each gets only the
// registers its own shade needs (the screen's glow needs many; a particle's texture read few), no branch on the
// mode. BLENDED (every blend but Opaque): a fragment that adds nothing is discarded (all four zero: with every
// blend it leaves the target as it was), so the blend unit skips its read and write (the transparent part of a
// particle's or decal's quad), and a soft one reads the scene's distances only where it shows. Params: the shade's
// settings (State::params).
//
// Mode 4, a screen (the wrist gadget's, the ammo screens'): the texture's brightness (between its
// luminance and its brightest channel, so that the status bar's gold numbers and the face read as
// bright as the text) in the phosphor's colour, and with CRT strength k: scanlines and a faint
// aperture grille (one a pixel of its virtual screen, Size: fading out where they would be finer
// than the eye's pixels), a darker rim, a slight flicker, a soft bar rolling down, faint static a
// pixel at a time; while it glitches (g), bands torn sideways, the colours split and the static
// thick. Seeded by time only: both eyes see the same. With glow s (Params.w, vr_screen_text_glow):
// the lit strokes' cores whitish and a soft halo round them (glow(): from the texture's mipmaps),
// under the scanlines and torn with the rest. With TrueColor 1 (the wrist gadget's: State::trueColor) the texture is
// shown in its own colours (its near-white text, its red warnings, its tinted background), each channel torn apart as
// the phosphor's were; only white strokes get the whitish cores, and the halo is in the strokes' own colours.
constexpr const char* fragmentShader = ""; // Quake/shaders/gfx/shade.frag

// One program per shade and whether it blends without writing depth (programFor): 0 not made yet.
constexpr int shadeCount = static_cast<int>(Shade::Hologram) + 1;
GLuint        programs[shadeCount][2][2]{}; // [shade][blended][retro: Shade::Texture's with retro textures]
bool          programFailed[shadeCount][2][2]{};

[[nodiscard]] GLuint compile(GLenum type, const char* source, const char* name)
{
    VR_GLStep("compile %s %s shader",
              name,
              type == GL_VERTEX_SHADER     ? "vertex"
              : type == GL_FRAGMENT_SHADER ? "fragment"
                                           : "compute");
    const GLuint shader = GL_CreateShaderFunc(type);
    VR_GLShaderSource(shader, 1, &source); // (-glescompat: as ES 3.2 GLSL)
    GL_CompileShaderFunc(shader);
    (void)gfx::compiled(shader, name); // (a failed one still given: its program's link fails)
    return shader;
}

// The particles' quads (ParticleInstance, drawParticles): six vertices each, read from the frame's records (no vertex
// attributes), the same arithmetic as the CPU's quads were made with (vr_particles.cpp, before round 21).
constexpr const char* particleVertexShader = ""; // Quake/shaders/gfx/particles.vert

glm::vec4 particleSupport[16]{};
glm::vec2 particleAtlasSize{1.f};

// [waste: vr_debug_particle_waste's counting variants][0 plain, 1 reference, 2 plain half, 3/4 general fast full/half,
// 5/6 centre-near full/half, 7-10 trimmed]
GLuint particleProgram[2][11]{};
bool   particleProgramFailed[2][11]{};
GLuint particleWasteBuffer  = 0; // vr_debug_particle_waste's counts (particleWasteSlots x 3), made on its first draw
bool   particleWasteCounted = false; // drawn into since the last readParticleWaste

// drawParticlesHalf's: its target (two, for the eyes' size and the spectator camera's), and the pass blending it into
// the scene.
using HalfTarget = gfx::RenderTarget;
HalfTarget halfTargets[2];
bool       halfTargetFailed          = false; // its framebuffer was incomplete: drawn full size from then on
int        halfTargetNext            = 0;
int        halfTargetsMadeCount      = 0; // (vr_frame_log: made again each frame, they would thrash)
GLuint     halfCompositeProgram      = 0;
bool       halfCompositeFailed       = false;
GLuint     halfDepthCompositeProgram = 0; // the depth-aware blend's (halfDepthCompositeFs)
bool       halfDepthCompositeFailed  = false;
// Its framebuffer: the scene's colour alone (its depth is read), attached at each use (GL reuses a deleted texture's
// name: the scene's targets made again at another size can come back under the same one).
GLuint halfCompositeFbo = 0;
// The colour textures last found complete with it (checked once a texture): two, as single-pass stereo gives each eye
// its own.
GLuint halfCompositeColor[2] = {};
constexpr float halfDepthTolerance = 0.1f; // a texel is at a pixel's distance within this much of it (and 8 units) of the nearest

// drawReverseOrder's (vr_particle_saturate): the particles composited in reverse order ("under": the last drawn,
// on top, first) into a target of their own, the scene's depth and stencil attached, and blended over the scene once.
// Between batches the pixels already opaque are marked in the stencil (bits no one else uses), and the later batches
// (the particles under them) skip them: the same image (compositing is associative), less fill.
// Its colour: one texture for each size (the eyes', the spectator camera's), cleared at each use.
struct UnderColor
{
    GLuint texture = 0;
    int    width = 0, height = 0;
};
za::Array<UnderColor, 2> underColors;
int                      underColorNext = 0;
// Its framebuffers: one for each colour texture and scene depth texture (the eyes', each eye's own with single-pass
// stereo, a teleporter view's, the spectator camera's), attached and checked once, kept while both are, so the views
// taking turns don't attach and check again each time. The stencil's marks are the depth texture's.
struct UnderTarget
{
    GLuint texture    = 0; // the colour (an UnderColor's)
    GLuint fbo        = 0; // the colour and the scene's depth/stencil
    GLuint markFbo    = 0; // the scene's depth/stencil alone (the marking pass reads the colour)
    GLuint depth      = 0; // the depth/stencil texture attached (0: a free slot)
    int    generation = 0; // the stencil value (underStencilBits) of the last draw's marks
};
za::Array<UnderTarget, 6> underTargets;
int                       underTargetNext = 0;
int underTargetsMadeCount                 = 0; // framebuffers attached and checked so far (vr_stereo_targets_test)

void freeUnderTarget(UnderTarget& t)
{
    if (t.fbo)
    {
        GL_DeleteFramebuffersFunc(1, &t.fbo);
        GL_DeleteFramebuffersFunc(1, &t.markFbo);
    }
    t = UnderTarget{};
}
GLuint           underMarkProgram      = 0;
GLuint           underCompositeProgram = 0;
bool             underFailed           = false; // its programs
bool             underWarned           = false; // an incomplete framebuffer said once
constexpr GLuint underStencilBits      = 0x7c;  // the marks' (sky 1, OIT 2: gl_sky.c, gl_rmain.c; 0x80 State::once's)
constexpr int    underStencilShift     = 2;
constexpr int    underGenerations      = 31; // the marks' values, 1..31 (0: cleared)
constexpr GLenum underTextureUnit      = GL_TEXTURE7;

// A full-screen triangle (halfCompositeVs). Marks (the stencil bit) the pixels as opaque as Opaque.
constexpr const char* underMarkFs = ""; // Quake/shaders/gfx/under_mark.frag
// The particles composited (premultiplied, with their coverage in alpha) over the scene.
constexpr const char* underCompositeFs = ""; // Quake/shaders/gfx/under.frag

constexpr const char* halfCompositeVs = ""; // Quake/shaders/gfx/composite.vert
// Premultiplied: over the scene as the particles themselves would have been. Each texel is the scene's pixels 2x, 2y
// .. 2x + 1, 2y + 1 (the scene's viewport halved).
constexpr const char* halfCompositeFs = ""; // Quake/shaders/gfx/half.frag
// The same, depth-aware (a bilateral blend): a half-size texel holds the particles in
// front of the nearest of its four pixels (their distances, SceneDistances); a pixel blends the four texels round it
// by their bilinear weights, each only if its distance is the pixel's own (the scene's full-size depth), within 10% and
// 8 units of the nearest one's. On one surface: all four, as before. Where a crate's edge crosses a texel, the pixels
// of the wall behind take the wall's texels beside them (not the crate's, whose particles stop at the crate), and the
// crate's pixels the crate's (no smoke or fire in front of the wall bled onto the crate's edge: no halo). Drawn into
// the scene's colour alone (halfCompositeFbo): its depth is read.
constexpr const char* halfDepthCompositeFs = ""; // Quake/shaders/gfx/half_depth.frag

// The fragment shader for a shade, blended or not, with retro textures or not (Shade::Texture).
[[nodiscard]] za::String fragmentFor(int shade, bool blended, bool retro)
{
    za::String f = "#version 430\n#define MODE " + za::toString(shade) + "\n#define BLENDED " + (blended ? "1" : "0") +
                   "\n#define RETRO " + (retro ? "1" : "0") + "\n";
    if (retro)
    {
        f += QVR_RETRO_GLSL(QS_STRINGIFY(QVR_RETRO_LUT_UNIT_GFX));
    }
    return f + fragmentShader;
}

// The tube (TubeRing, drawTube): six vertices a quad, `Sides` quads round each pair of consecutive rings, read from the
// frame's records (no vertex attributes), lit per vertex.
constexpr const char* tubeVertexShader = ""; // Quake/shaders/gfx/tube.vert

GLuint tubeProgram       = 0;
bool   tubeProgramFailed = false;
bool   tubeFirstDrawn    = false; // (prepareTube: drawn once in the load; developer 1 prints the first draw's time)
bool   tubeWarming       = false;

// The tube's program, compiled at its first use (prepareTube: in the map's load). False if it failed.
bool ensureTubeProgram()
{
    if (!tubeProgram && !tubeProgramFailed)
    {
        const double     start    = Sys_DoubleTime();
        const za::String fragment = "#version 430\n#define MODE " + za::toString(static_cast<int>(Shade::Color)) +
                                    "\n#define BLENDED 0\n#define RETRO 0\n#define TUBE_PATTERN 1\n" + fragmentShader;
        tubeProgram               = glProgram(tubeVertexShader, fragment.cStr(), "vr tube");
        tubeProgramFailed         = !tubeProgram;
        gfx::ownDeferred(tubeProgram, &tubeProgramFailed);
        Con_DPrintf("VR: tube: program made in %.2f ms\n", (Sys_DoubleTime() - start) * 1000.0);
    }
    return tubeProgram != 0;
}

// The bent mesh (BentDraw, drawBent): gl_VertexID's copy and mesh vertex; the curve's sample at its arc length by a
// binary search (the samples' pos.w), interpolated, extrapolated along the end segments past the ends.
constexpr const char* bentVertexShader = ""; // Quake/shaders/gfx/bent.vert

// As the alias models' (gl_shaders.h): an ALPHABRIGHT skin's lit texels (alpha 1) times the light, its fullbright ones
// (alpha 0) as they are, a fullbright texture added; clamped to the scene's brightest (vr_tonemap), fogged.
constexpr const char* bentFragmentShader = ""; // Quake/shaders/gfx/bent.frag

GLuint bentProgram       = 0;
bool   bentProgramFailed = false;

// The program for a shade; blended: a blend other than Opaque, writing no depth (zero fragments discarded). 0 if it
// does not build.
GLuint programFor(Shade shade, bool blended, bool retro)
{
    const int s = static_cast<int>(shade);
    retro       = retro && shade == Shade::Texture;
    GLuint& p   = programs[s][blended][retro];
    if (p || programFailed[s][blended][retro])
    {
        return p;
    }
    p = glProgram(vertexShader, fragmentFor(s, blended, retro).cStr(), retro ? "vr triangles (retro)" : "vr triangles");
    programFailed[s][blended][retro] = !p;
    gfx::ownDeferred(p, &programFailed[s][blended][retro]);
    return p;
}

// State::prevFromNow's: the same triangles again into the eye's motion target alone (temporal::beginOwnMotion), their
// texels as the scene's models write them (QVR_TEMPORAL_WRITE, vr_glsl.h; its block QVR_TEMPORAL_BLOCK's, binding 7).
#define QVR_OWN_MOTION_BLOCK ""                 // in the files of the texts that name it
constexpr const char* ownMotionVs      = "";    // Quake/shaders/gfx/motion.vert
constexpr const char* ownMotionFs      = "";    // Quake/shaders/gfx/motion.frag
GLuint                ownMotionProgram = 0;     // seat-shared: a GL program
bool                  ownMotionFailed  = false; // seat-shared: a GL program's build result

// (also at start-up, precompilePrograms: made at its first draw it was a link in play, ROUND26 "allyx")
void ensureOwnMotionProgram()
{
    if (!ownMotionProgram && !ownMotionFailed)
    {
        ownMotionProgram = glProgram(ownMotionVs, ownMotionFs, "vr triangles' own motion");
        ownMotionFailed  = !ownMotionProgram;
        gfx::ownDeferred(ownMotionProgram, &ownMotionFailed);
    }
}

// After a draw with State::prevFromNow: its vertices again, writing their own motion where they were drawn (the same
// depth: the engine's test, pulled a little towards the eye so the second program's rounding never loses a pixel).
void drawOwnMotion(za::SizeT count, const glm::mat4& mvp, const State& state)
{
    if (!state.prevFromNow || !ownMotionWritten(state) || !temporal::beginOwnMotion())
    {
        return;
    }
    GL_UseProgram(ownMotionProgram);
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(1) | GLS_BLEND_OPAQUE | GLS_NO_ZWRITE);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_UniformMatrix4fvFunc(1, 1, GL_FALSE, &(*state.prevFromNow)[0][0]);
    const float toward = gl_clipcontrol_able ? 1.f : -1.f; // (reversed Z: nearer is larger)
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(toward, toward * 4.f);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
    glPolygonOffset(0.f, 0.f);
    glDisable(GL_POLYGON_OFFSET_FILL);
    temporal::endOwnMotion();
}

// Retro textures' block and palette table for a draw with set `set` (0: none).
void bindRetro(int set)
{
    if (set > 0)
    {
        retro::bindForDraw(QVR_RETRO_LUT_UNIT_GFX);
        GL_Uniform1iFunc(9, set);
    }
}

// begin2D() / end2D().
struct Saved2D
{
    bool       active{false};
    glcanvas_t canvas{};
    GLuint     mipmapped{0}; // the target's texture, if its mipmaps are to be rebuilt
};
Saved2D saved2D;
GLuint  canvasMipmapped = 0; // the panel canvas's texture between beginCanvas and endCanvas, when it has mipmaps

// Where the engine draws its 2D pass: the post-processing composite, or the window. Set rather than
// read back: glGet* makes the CPU wait for the driver (about half a millisecond a call with a
// threaded driver).
void bindWindow()
{
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, GL_NeedsPostprocess() ? framebufs.composite.fbo : 0);
    glViewport(glx, gly, glwidth, glheight);
}

// By name; looked up by a const char* without making a za::String of it (a transparent hash).
ankerl::unordered_dense::map<za::String, qpic_t*, qza::NameHash, qza::NameEqual> pics;

[[nodiscard]] qpic_t* picNamed(const char* name)
{
    const auto it = pics.find(za::StringView{name});
    if (it != pics.end())
    {
        return it->second;
    }
    qpic_t* p = Draw_PicFromWad(name);
    pics.emplace(name, p);
    return p;
}

GLuint copyFbo = 0;

// glBlendFuncSeparate (GL 1.4), which Ironwail does not load.
using BlendFuncSeparateFn             = void(APIENTRY*)(GLenum, GLenum, GLenum, GLenum);
BlendFuncSeparateFn blendFuncSeparate = nullptr;

} // namespace

void onGameDirChanged()
{
    pics.clear();
}

unsigned glProgram(const char* vertex, const char* fragment, const char* name)
{
    const GLuint vs = compile(GL_VERTEX_SHADER, vertex, name);
    // (OpenGL ES links no graphics program without a fragment shader: an empty one there; gl_shaders.c the same)
    const char* const fsSource = fragment                         ? fragment
                                 : VR_GLESForm(VR_GLES_FORM_GLSL) ? "#version 430\nvoid main() {}\n"
                                                                  : nullptr;
    const GLuint      fs       = fsSource ? compile(GL_FRAGMENT_SHADER, fsSource, name) : 0;
    return gfx::linkProgram(vs, fs, name);
}

namespace
{

// The program and state for `state`, its uniforms and textures set; false if there is no program.
// The bound program's model FOV uniforms (QVR_FLATFOV_GFX_GLSL); outside flatscreen play they stay as linked, all zero.
void flatFovUniforms(bool on)
{
    if (!flatplay::active())
    {
        return;
    }
    const flatplay::ModelFov f = flatplay::modelFov();
    GL_Uniform3fFunc(94, f.eye.x, f.eye.y, f.eye.z);
    GL_Uniform3fFunc(95, f.axis.x, f.axis.y, f.axis.z);
    GL_Uniform3fFunc(96, on ? f.numbers.x : 0.f, f.numbers.y, f.numbers.z);
}

[[nodiscard]] bool beginDraw(const glm::mat4& mvp, const State& state, Texture texture)
{
    const bool   retro   = state.retro > 0 && state.shade == Shade::Texture;
    const GLuint program = programFor(state.shade, state.blend != Blend::Opaque && !state.depthWrite, retro);
    if (!program)
    {
        return false;
    }

    unsigned flags = GLS_CULL_NONE | GLS_ATTRIBS(4);
    flags |= state.blend == Blend::Opaque ? GLS_BLEND_OPAQUE : GLS_BLEND_ALPHA;
    if (!state.depthTest)
    {
        flags |= GLS_NO_ZTEST;
    }
    if (!state.depthWrite)
    {
        flags |= GLS_NO_ZWRITE;
    }

    GL_UseProgram(program);
    flatFovUniforms(state.flatModelFov);
    GL_SetState(flags);
    if (state.blend == Blend::Premultiplied)
    {
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    }
    else if (state.blend == Blend::Modulate)
    {
        glBlendFunc(GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA);
    }
    else if (state.blend == Blend::Additive)
    {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    }
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    if (state.shade == Shade::Screen || state.shade == Shade::Hologram)
    {
        GL_Uniform4fFunc(2, state.params.x, state.params.y, state.params.z, state.params.w);
        GL_Uniform3fFunc(3, state.screen.x, state.screen.y, state.screen.z);
        GL_Uniform1fFunc(16, state.trueColor ? 1.f : 0.f);
    }
    if (state.shade == Shade::Screen)
    {
        GL_Uniform4fFunc(18, state.frame.x, state.frame.y, state.frame.z, state.frame.w);
        GL_Uniform4fFunc(19, state.glass.x, state.glass.y, state.glass.z, state.glass.w);
        GL_Uniform1fFunc(20, state.taper);
        GL_Uniform1fFunc(21, state.inkAlpha);
        GL_Uniform1fFunc(22, state.lodBias);
    }
    GL_Uniform1iFunc(4, state.sceneDistances ? 1 : 0);
    if (state.shade == Shade::SoftEdge)
    {
        GL_Uniform2fFunc(17, -1.f, 2.f); // (every falloff: State::once's bands narrow it)
    }
    if (retro)
    {
        bindRetro(state.retro);
    }
    if (texture)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    }
    if (state.sceneDistances)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, state.sceneDistances);
    }
    return true;
}

// State::once's: the stencil bit marking the pixels drawn (no one else's: sky 1, OIT 2, the particles' reverse-order
// marks 0x7c), and the bands of Shade::SoftEdge's falloff drawn one after another, the strongest first.
constexpr GLuint onceStencilBit = 0x80;
constexpr int    onceBands      = 4;

// `count` vertices from `buffer` at `offset`, then the blend put back as GLS_BLEND_ALPHA expects it. State::once: each
// pixel drawn by one of them only (in bands, strongest first), then the marks cleared by the same vertices again.
void drawVertices(GLuint buffer, const GLbyte* offset, za::SizeT count, const State& state)
{
    GL_BindBuffer(GL_ARRAY_BUFFER, buffer);
    GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, pos));
    // NOLINTNEXTLINE(clang-analyzer-core.NullPointerArithm): a buffer offset (GL's pointer-typed offsets into the bound VBO)
    GL_VertexAttribPointerFunc(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, uv));
    GL_VertexAttribPointerFunc(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, color));
    GL_VertexAttribPointerFunc(3, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), offset + offsetof(Vertex, soft));
    if (state.once)
    {
        glEnable(GL_STENCIL_TEST);
        glStencilMask(onceStencilBit);
        glStencilFunc(GL_NOTEQUAL, onceStencilBit, onceStencilBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        const int bands = state.shade == Shade::SoftEdge ? onceBands : 1;
        for (int b = 0; b < bands; b++)
        {
            if (bands > 1)
            {
                const float hi = b == 0 ? 2.f : 1.f - static_cast<float>(b) / static_cast<float>(bands);
                const float lo = b + 1 < bands ? 1.f - static_cast<float>(b + 1) / static_cast<float>(bands) : -1.f;
                GL_Uniform2fFunc(17, lo, hi);
            }
            glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
        }
        // The marks cleared (the same fragments: the same depth test, nothing else drawn).
        if (bands > 1)
        {
            GL_Uniform2fFunc(17, -1.f, 2.f);
        }
        glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
        glStencilFunc(GL_ALWAYS, 0, onceStencilBit);
        glStencilOp(GL_KEEP, GL_KEEP, GL_ZERO);
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glStencilMask(~0u);
        glStencilFunc(GL_ALWAYS, 0, ~0u);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        glDisable(GL_STENCIL_TEST);
    }
    else
    {
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(count));
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);

    if (state.blend == Blend::Premultiplied || state.blend == Blend::Modulate || state.blend == Blend::Additive)
    {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
    }
}

} // namespace

bool ownMotionWritten(const State& state)
{
    if (state.blend != Blend::Opaque || !state.depthWrite || flatplay::active())
    {
        return false;
    }
    ensureOwnMotionProgram();
    return ownMotionProgram && temporal::ownMotionReady();
}

void draw(za::Span<const Vertex> triangles, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (triangles.empty() || !beginDraw(mvp, state, texture))
    {
        return;
    }
    // Into the frame's upload buffer, like Ironwail's own dynamic geometry.
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_ARRAY_BUFFER, triangles.data(), triangles.sizeBytes(), &buf, &ofs);
    drawVertices(buf, ofs, triangles.size(), state);
    drawOwnMotion(triangles.size(), mvp, state); // (State::prevFromNow; the vertex pointers as drawVertices set them)
}

void upload(StaticTriangles& t, za::Span<const Vertex> triangles)
{
    t.count = triangles.size();
    t.uploads++;
    if (triangles.empty())
    {
        return;
    }
    if (!t.buffer || triangles.sizeBytes() > t.capacity)
    {
        if (t.buffer)
        {
            GL_DeleteBuffer(t.buffer);
        }
        t.capacity = triangles.sizeBytes() + triangles.sizeBytes() / 2; // room to grow
        t.buffer   = GL_CreateBuffer(GL_ARRAY_BUFFER, GL_DYNAMIC_DRAW, "vr static triangles", t.capacity, nullptr);
    }
    else
    {
        // Orphaned: the frames still drawing from its old contents keep them, the driver gives it new storage.
        GL_BindBuffer(GL_ARRAY_BUFFER, t.buffer);
        GL_BufferDataFunc(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(t.capacity), nullptr, GL_DYNAMIC_DRAW);
    }
    GL_BindBuffer(GL_ARRAY_BUFFER, t.buffer);
    GL_BufferSubDataFunc(GL_ARRAY_BUFFER, 0, static_cast<GLsizeiptr>(triangles.sizeBytes()), triangles.data());
    GL_BindBuffer(GL_ARRAY_BUFFER, 0);
}

void draw(const StaticTriangles& t, const glm::mat4& mvp, const State& state, Texture texture)
{
    if (!t.buffer || t.count == 0 || !beginDraw(mvp, state, texture))
    {
        return;
    }
    drawVertices(t.buffer, nullptr, t.count, state);
}

void upload(StorageBuffer& b, const void* data, za::SizeT bytes)
{
    b.size = bytes;
    if (bytes == 0)
    {
        return;
    }
    if (!b.buffer || bytes > b.capacity)
    {
        if (b.buffer)
        {
            GL_DeleteBuffer(b.buffer);
        }
        b.capacity = bytes + bytes / 2; // room to grow
        b.buffer   = GL_CreateBuffer(GL_SHADER_STORAGE_BUFFER, GL_DYNAMIC_DRAW, "vr storage", b.capacity, nullptr);
    }
    else
    {
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
        GL_BufferDataFunc(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(b.capacity), nullptr, GL_DYNAMIC_DRAW);
    }
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, 0, static_cast<GLsizeiptr>(bytes), data);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void update(StorageBuffer& b, const void* data, za::SizeT offset, za::SizeT bytes)
{
    if (!b.buffer || bytes == 0 || offset + bytes > b.size)
    {
        return;
    }
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, b.buffer);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, static_cast<GLintptr>(offset), static_cast<GLsizeiptr>(bytes), data);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
}

void bindStorage(unsigned binding, const StorageBuffer& b)
{
    if (b.buffer && b.size > 0)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, binding, b.buffer, 0, static_cast<GLsizeiptr>(b.size));
    }
}

void bindTexture(unsigned unit, Texture texture)
{
    GL_BindNative(GL_TEXTURE0 + unit, GL_TEXTURE_2D, texture);
}

void particleSupportBounds(za::Span<const glm::vec4> bounds, int width, int height)
{
    particleAtlasSize = {static_cast<float>(width), static_cast<float>(height)};
    for (za::SizeT i = 0; i < bounds.size() && i < 16; i++)
        particleSupport[i] = bounds[i];
}

namespace
{
// vr_debug_glstate: a batch drawn from an upload of an earlier frame (GL_Upload's space is the frame's own: two frames
// later its buffer holds other data, drawn as garbage; a once-a-frame cache keyed by host_framecount, drawn again by
// a frame of SCR_ModalMessage's, did). Printed once a frame.
unsigned staleUploadPrinted = 0;

void checkUploadFrame(const char* what, unsigned serial)
{
    if (vr_debug_glstate.value != 0.f && serial != gl_frameres_serial && staleUploadPrinted != gl_frameres_serial)
    {
        staleUploadPrinted = gl_frameres_serial;
        Con_Printf("glstate: %s drawn from an earlier frame's upload (frame %u, now %u)\n", what, serial, gl_frameres_serial);
    }
}

} // namespace

ParticleBatch uploadParticles(za::Span<const ParticleInstance> particles, bool trim)
{
    if (particles.empty())
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, particles.data(), particles.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), particles.size(), trim, gl_frameres_serial};
}

bool readParticleWaste(za::Span<za::U32> counts)
{
    if (!particleWasteBuffer || !particleWasteCounted || counts.size() < static_cast<za::SizeT>(particleWasteSlots * 3))
    {
        return false;
    }
    const auto bytes = static_cast<GLsizeiptr>(particleWasteSlots * 3 * sizeof(za::U32));
    GL_MemoryBarrierFunc(GL_BUFFER_UPDATE_BARRIER_BIT);
    GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, particleWasteBuffer);
    if (!gfx::readBuffer(GL_SHADER_STORAGE_BUFFER, 0, bytes, counts.data()))
    {
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
        return false;
    }
    const za::Vector<za::U32> zero(static_cast<za::SizeT>(particleWasteSlots * 3), 0u);
    GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, 0, bytes, zero.data());
    particleWasteCounted = false;
    return true;
}

namespace
{

// Lazy, bounded variants: reference, general fast and centre-near fast retro, plus nonretro full/half.
[[nodiscard]] GLuint particleProgramFor(int which)
{
    const int     variant  = which;
    constexpr int base[11] = {0, 1, 2, 3, 4, 5, 6, 0, 2, 5, 6};
    which                  = base[variant];
    const int waste        = vr_debug_particle_waste.value != 0.f ? 1 : 0;
    GLuint&   program      = particleProgram[waste][variant];
    if (!program && !particleProgramFailed[waste][variant])
    {
        za::String fs = fragmentFor(static_cast<int>(Shade::Texture), true, which == 1 || which >= 3);
        za::String vs = particleVertexShader;
        if (variant >= 7)
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_TRIM 1\n");
        if (waste)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_WASTE 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_WASTE 1\n");
        }
        if (which == 1 || which >= 3) // (retro: a particle may skip it, flags.w)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_PLAIN 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_PLAIN 1\n");
        }
        if (which >= 3)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_RETRO_GRID 1\n");
            vs.insert(vs.find('\n') + 1, "#define PARTICLE_RETRO_GRID 1\n");
        }
        if (which >= 5)
        {
            fs.insert(fs.find('\n') + 1, "#define PARTICLE_RETRO_CENTRE_NEAR 1\n");
        }
        if (which == 2 || which == 4 || which == 6)
        {
            fs.insert(fs.find('\n') + 1, "#define HALFRES 1\n");
        }
        program                               = glProgram(vs.cStr(),
                                                          fs.cStr(),
                                                          which == 0   ? "vr particles"
                                                          : which == 1 ? "vr particles (retro reference)"
                                                          : which == 2 ? "vr particles (half size)"
                                                          : which == 3 ? "vr particles (retro fast)"
                                                          : which == 4 ? "vr particles (retro fast half size)"
                                                          : which == 5 ? "vr particles (retro centre near)"
                                                                       : "vr particles (retro centre near half size)");
        particleProgramFailed[waste][variant] = !program;
        gfx::ownDeferred(program, &particleProgramFailed[waste][variant]);
    }
    return program;
}

// vr_particle_saturate: the batch drawn with `program` (set up, its state `stateMask`) in reverse order into an
// UnderTarget and blended over the scene's target, which is what is bound (R_SetupGL's: VR_DrawSceneTranslucent, after
// the translucent pass; one sample). False, with nothing drawn or changed, when it cannot be. No glGet (each waits for
// the driver's thread): the stencil is left as the others expect it (they set what they use; R_Clear its mask).
[[nodiscard]] bool drawReverseOrder(const ParticleBatch& batch, GLuint program, unsigned stateMask)
{
    qvk_tex color = 0, depth = 0;
    int     samples = 0, viewport[4];
    VR_SceneTarget(&color, &depth, &samples, viewport);
    const GLuint sceneFbo = sceneFramebuffer();
    const int    width = vid.width, height = vid.height; // the scene's targets' size (GL_CreateFBOAttachment)
    if (sceneFbo == 0 || samples > 1 || depth == 0 || width <= 0 || height <= 0 || underFailed)
    {
        return false;
    }
    if (!underMarkProgram)
    {
        underMarkProgram = glProgram(halfCompositeVs, underMarkFs, "vr particles (reverse order, opaque marked)");
        underCompositeProgram = glProgram(halfCompositeVs, underCompositeFs, "vr particles (reverse order, blended in)");
        underFailed = !underMarkProgram || !underCompositeProgram;
        if (underFailed)
        {
            return false;
        }
    }

    // Its colour: the scene's size.
    UnderColor* colour = nullptr;
    for (UnderColor& c : underColors)
    {
        if (c.texture && c.width == width && c.height == height)
        {
            colour = &c;
        }
    }
    if (!colour)
    {
        colour = &underColors[underColorNext];
        underColorNext ^= 1;
        if (colour->texture)
        {
            const GLuint old = colour->texture;
            colour->texture  = 0;
            GL_DeleteNativeTexture(old); // (its framebuffers with it: VR_NativeTextureDeleted)
        }
        glGenTextures(1, &colour->texture);
        GL_BindNative(underTextureUnit, GL_TEXTURE_2D, colour->texture);
        GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, GL_RGBA16F, width, height);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
        GL_ObjectLabelFunc(GL_TEXTURE, colour->texture, -1, "vr particles (reverse order)"); // (vr_vram_report)
        colour->width  = width;
        colour->height = height;
    }

    // Its framebuffer: that colour with the scene's depth/stencil (made and checked once for the pair).
    UnderTarget* target = nullptr;
    for (UnderTarget& t : underTargets)
    {
        if (t.depth == depth && t.texture == colour->texture)
        {
            target = &t;
        }
    }
    if (!target)
    {
        target          = &underTargets[static_cast<za::SizeT>(underTargetNext)];
        underTargetNext = (underTargetNext + 1) % static_cast<int>(underTargets.size());
        freeUnderTarget(*target);
        ++underTargetsMadeCount;
        GL_GenFramebuffersFunc(1, &target->fbo);
        GL_GenFramebuffersFunc(1, &target->markFbo);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, colour->texture, 0);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
        const bool complete = GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE;
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->markFbo);
        GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth, 0);
        gfx::drawNoColour();
        glReadBuffer(GL_NONE);
        target->texture    = colour->texture;
        target->depth      = depth;
        target->generation = underGenerations; // its marks unknown: cleared before the next use
        if (!complete || GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            // (Tried again with the next depth texture: another view's targets may suit it.)
            if (!underWarned)
            {
                Con_Warning("VR: reverse-order particles: incomplete framebuffer, drawn as before\n");
                underWarned = true;
            }
            freeUnderTarget(*target);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
            return false;
        }
    }

    // Nothing over them yet. This draw's marks: a value of the stencil's upper bits the draws before did not leave
    // (the bits cleared once all the values are used).
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
    foveated::shadeBoundAsScene(true); // its pixels are the scene's: shaded as the scene would shade them
    const GLfloat clear[4] = {0.f, 0.f, 0.f, 0.f};
    GL_ClearBufferfvFunc(GL_COLOR, 0, clear);
    if (++target->generation > underGenerations)
    {
        target->generation = 1;
        glStencilMask(underStencilBits);
        glClearStencil(0);
        glClear(GL_STENCIL_BUFFER_BIT);
    }
    const GLint mark = target->generation << underStencilShift;

    // Batches in reverse order, each blended under what is over it, each skipping the pixels the ones before made
    // opaque. The first batches are the ones drawn last (on top).
    glEnable(GL_STENCIL_TEST);
    glStencilMask(0);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
    glStencilFunc(GL_NOTEQUAL, mark, underStencilBits);
    glBlendFunc(GL_ONE_MINUS_DST_ALPHA, GL_ONE); // under
    const int count = static_cast<int>(batch.count);
    GL_Uniform1iFunc(15, count);
    const int   batches = za::clamp(static_cast<int>(vr_particle_saturate_batches.value), 1, 64);
    const float opaque  = za::clamp(vr_particle_saturate_opacity.value, 0.5f, 1.f);
    // Each batch `growth` times the one before (1: all the same size).
    const float growth = za::clamp(vr_particle_saturate_growth.value, 1.f, 4.f);
    int         left   = batches;
    for (int first = 0, n = 0; first < count; first += n, --left)
    {
        const float share = left <= 1       ? 1.f
                            : growth <= 1.f ? 1.f / static_cast<float>(left)
                                            : (growth - 1.f) / (za::pow(growth, static_cast<float>(left)) - 1.f);
        n = za::clamp(static_cast<int>(static_cast<float>(count - first) * share + 0.5f), 1, count - first);
        glDrawArrays(GL_TRIANGLES, first * 6, n * 6);
        if (first + n >= count || opaque >= 1.f)
        {
            continue;
        }
        // The pixels now opaque marked (at full rate: a mark a pixel), those already marked skipped.
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->markFbo);
        GL_UseProgram(underMarkProgram);
        GL_SetState(stateMask | GLS_NO_ZTEST);
        GL_BindNative(underTextureUnit, GL_TEXTURE_2D, target->texture);
        GL_Uniform1fFunc(0, opaque);
        glStencilMask(underStencilBits);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        glStencilMask(0);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        GL_SetState(stateMask);
        GL_UseProgram(program);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
        foveated::shadeBoundAsScene(true);
    }

    // The stencil as the others expect it, and the particles over the scene (at full rate: a copy of its pixels).
    glStencilMask(~0u);
    glStencilFunc(GL_ALWAYS, 0, ~0u);
    glDisable(GL_STENCIL_TEST);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
    foveated::shadeBoundAsScene(false);
    GL_UseProgram(underCompositeProgram);
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); // premultiplied
    GL_BindNative(underTextureUnit, GL_TEXTURE_2D, target->texture);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    foveated::shadeBoundAsScene(true);
    return true;
}

// Draws them with `program` into what is bound (blended over it, premultiplied). Not shaded per sample with MSAA
// (vid_fsaamode 1): the textures are soft, and their edges are their alpha. In reverse order (drawReverseOrder) when
// `reverse` and it can be.
void drawParticlesWith(
    GLuint               program,
    const ParticleBatch& batch,
    bool                 pull,
    bool                 depthTest,
    int                  retro,
    Texture              texture,
    ParticlePass         pass,
    const ParticleSplit& split,
    Texture              distances,
    bool                 soft,
    bool                 half    = false,
    bool                 reverse = false)
{
    checkUploadFrame("particles", batch.serial);
    GL_UseProgram(program);
    flatFovUniforms(true); // (by distance: near the eye they are the guns')
    const unsigned stateMask = GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | (depthTest ? 0 : GLS_NO_ZTEST) |
                               GLS_NO_ZWRITE;
    GL_SetState(stateMask);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA); // premultiplied
    GL_SampleShading(false);
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform1iFunc(4, soft ? 1 : 0);
    GL_Uniform3fFunc(5, eye.x, eye.y, eye.z);
    GL_Uniform3fFunc(6, right.x, right.y, right.z);
    GL_Uniform3fFunc(7, up.x, up.y, up.z);
    GL_Uniform1iFunc(8, pull ? 1 : 0);
    GL_Uniform1iFunc(10, static_cast<int>(pass));
    GL_Uniform1fFunc(11, split.pixelScale);
    GL_Uniform1fFunc(12, split.largePixels);
    GL_Uniform1iFunc(15, 0);
    {
        // Near the eye: faded from vr_particle_near_fade cm to vr_particle_near_cull, none nearer; vr_particle_max_screen.
        const auto [cull, fade] = particles::nearLimits();
        GL_Uniform3fFunc(90, fade, cull, za::clamp(vr_particle_max_screen.value, 0.f, 4.f));
        GL_Uniform2fFunc(91, split.viewWidth, split.viewHeight);
        const particles::Flicker fl = particles::flicker();
        GL_Uniform2fFunc(99, fl.clock, fl.depth);
    }
    bool waste = false;
    for (const GLuint p : particleProgram[1])
        waste |= p != 0 && p == program;
    if (waste)
    {
        if (!particleWasteBuffer)
        {
            const za::Vector<za::U32> zero(static_cast<za::SizeT>(particleWasteSlots * 3), 0u);
            particleWasteBuffer = GL_CreateBuffer(GL_SHADER_STORAGE_BUFFER,
                                                  GL_DYNAMIC_READ,
                                                  "vr particle waste",
                                                  zero.size() * sizeof(za::U32),
                                                  zero.data());
        }
        GL_Uniform1fFunc(92, za::max(0.f, vr_debug_particle_waste_big.value));
        GL_Uniform1fFunc(93, za::max(0.f, vr_debug_particle_waste_alpha.value));
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                           13,
                           particleWasteBuffer,
                           0,
                           static_cast<GLsizeiptr>(particleWasteSlots * 3 * sizeof(za::U32)));
        particleWasteCounted = true;
    }
    {
        // The teleporters shown in this view: what is behind one, through its aperture, is hidden (the fragment shader).
        float plane[8][4], lo[8][4], hi[8][4];
        VR_PortalFrameData(plane, lo, hi);
        int count = 0;
        while (count < 8 && lo[count][3] > 0.f)
        {
            ++count;
        }
        GL_Uniform1iFunc(64, count);
        GL_Uniform3fFunc(65, eye.x, eye.y, eye.z);
        if (count > 0)
        {
            GL_Uniform4fvFunc(66, count, &plane[0][0]);
            GL_Uniform4fvFunc(74, count, &lo[0][0]);
            GL_Uniform4fvFunc(82, count, &hi[0][0]);
        }
    }
    bool trimmed = false;
    for (const auto& row : particleProgram)
    {
        trimmed |= program == row[7] || program == row[8] || program == row[9] || program == row[10];
    }
    if (trimmed)
    {
        qvk_tex trimColor = 0, trimDepth = 0;
        int     trimSamples = 0, trimViewport[4];
        VR_SceneTarget(&trimColor, &trimDepth, &trimSamples, trimViewport);
        const int width  = half ? (trimViewport[0] + trimViewport[2] + 1) / 2 - trimViewport[0] / 2 : trimViewport[2];
        const int height = half ? (trimViewport[1] + trimViewport[3] + 1) / 2 - trimViewport[1] / 2 : trimViewport[3];
        GL_Uniform4fFunc(13,
                         static_cast<float>(width),
                         static_cast<float>(height),
                         particleAtlasSize.x,
                         particleAtlasSize.y);
        const float block = retro > 0 ? retro::particleTrimBlock(retro) : 0.f;
        GL_Uniform2fFunc(14, block >= 0.f ? 1.f : 0.f, block);
        GL_Uniform4fvFunc(40, 16, &particleSupport[0][0]); // (Support)
    }
    bool retroVariant = false; // (particleProgramFor's retro variants: PARTICLE_PLAIN's MinBlocks)
    for (const auto& row : particleProgram)
    {
        for (const int v : {1, 3, 4, 5, 6, 9, 10})
        {
            retroVariant |= row[v] != 0 && program == row[v];
        }
    }
    if (retroVariant)
    {
        GL_Uniform1fFunc(97, za::clamp(vr_particle_retro_min_blocks.value, 0.f, 64.f));
    }
    bindRetro(retro);
    if (texture)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, texture);
    }
    if (distances)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, distances);
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(ParticleInstance)));
    if (!reverse || !drawReverseOrder(batch, program, stateMask))
    {
        glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(batch.count * 6));
    }
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
    GL_SampleShading(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); // what GLS_BLEND_ALPHA expects
}

// drawParticlesHalf's depth-aware blend (halfDepthCompositeFs) set up: its program in use, its depth on unit 2, the
// scene's colour alone bound to draw into (`sceneFbo`: the framebuffer to bind again after). False, with nothing
// changed, when the scene's depth cannot be read so (multisampled, or not a texture).
[[nodiscard]] bool halfDepthComposite(GLuint& sceneFbo)
{
    qvk_tex color = 0, depth = 0;
    int     samples = 0, viewport[4];
    VR_SceneTarget(&color, &depth, &samples, viewport);
    sceneFbo = sceneFramebuffer();
    if (sceneFbo == 0 || samples > 1 || color == 0 || depth == 0 || halfDepthCompositeFailed)
    {
        return false;
    }
    if (!halfDepthCompositeProgram)
    {
        halfDepthCompositeProgram = glProgram(halfCompositeVs, halfDepthCompositeFs, "vr particles (half size, depth-aware)");
        halfDepthCompositeFailed = !halfDepthCompositeProgram;
        if (halfDepthCompositeFailed)
        {
            return false;
        }
    }
    // Its framebuffer made on its own (the program is made at start-up too: precompilePrograms). It was made only with
    // the program here, so with the program precompiled it stayed 0: the blend went into the window's default
    // framebuffer, which the scene's copy then covered. Large particles at half size vanished wherever the scene's
    // depth is single-sampled (flat-screen TAA, the eyes' TAA, no MSAA): a popped limb's fountain near the eye showed
    // only once it spread out or the view turned away (under 1 view of cover: drawn full size). archive/ROUND24.md, "A
    // limb's fountain hidden by the TAA".
    if (!halfCompositeFbo)
    {
        GL_GenFramebuffersFunc(1, &halfCompositeFbo);
        GL_LabelNewFramebuffer(halfCompositeFbo, "half composite");
    }
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, halfCompositeFbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);
    if (color != halfCompositeColor[0] && color != halfCompositeColor[1])
    {
        // (A glCheckFramebufferStatus waits for the driver's thread: once a colour texture.)
        if (GL_CheckFramebufferStatusFunc(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        {
            Con_DPrintf("VR: half-size particles: the scene's colour alone is incomplete, blended as before\n");
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
            return false;
        }
        halfCompositeColor[1] = halfCompositeColor[0];
        halfCompositeColor[0] = color;
    }
    foveated::shadeBoundAsScene(true); // its pixels are the scene's: shaded at its rates (vr_foveated), as before
    GL_UseProgram(halfDepthCompositeProgram);
    GL_BindNative(GL_TEXTURE2, GL_TEXTURE_2D, depth);
    GL_Uniform4fFunc(1, r_matproj[0 * 4 + 2], r_matproj[3 * 4 + 2], gl_clipcontrol_able ? 1.f : 0.f, halfDepthTolerance);
    GL_Uniform1iFunc(2, vr_particle_halfres_upsample.value >= 2.f ? 1 : 0);
    return true;
}

} // namespace

void drawParticles(const ParticleBatch& batch,
                   bool                 pull,
                   const State&         state,
                   Texture              texture,
                   ParticlePass         pass,
                   const ParticleSplit& split,
                   bool                 reverse)
{
    if (batch.count == 0 || !batch.buffer)
    {
        return;
    }
    const int r       = state.retro > 0 ? (retro::particleCentreNear(state.retro) ? 5 : 3) : 0;
    const int trimmed = vr_particle_trim.value != 0.f && batch.trim ? (r == 0 ? 7 : r == 5 ? 9 : r) : r;
    GLuint    program = particleProgramFor(trimmed);
    if (!program && trimmed >= 7)
        program = particleProgramFor(r);
    if (!program && r >= 3)
    {
        program = particleProgramFor(1);
    }
    if (!program)
    {
        return;
    }
    drawParticlesWith(program,
                      batch,
                      pull,
                      state.depthTest,
                      state.retro,
                      texture,
                      pass,
                      split,
                      state.sceneDistances,
                      state.sceneDistances != 0,
                      false,
                      reverse);
}

int halfTargetsMade()
{
    return halfTargetsMadeCount;
}

int underTargetsMade()
{
    return underTargetsMadeCount;
}

void releaseSceneTargets()
{
    for (HalfTarget& t : halfTargets)
    {
        t.destroy();
    }
    for (UnderColor& c : underColors)
    {
        if (c.texture)
        {
            const GLuint old = c.texture;
            c.texture        = 0;
            GL_DeleteNativeTexture(old); // (its framebuffers with it: VR_NativeTextureDeleted)
        }
        c = UnderColor{};
    }
    for (GLuint& color : halfCompositeColor)
    {
        color = 0; // (checked again: GL hands the names out again)
    }
}

bool drawParticlesHalf(
    const ParticleBatch& batch,
    bool                 pull,
    Texture              texture,
    const ParticleSplit& split,
    Texture              distances,
    int                  width,
    int                  height,
    const int            viewport[4],
    bool                 soft,
    int                  retro,
    void (*restore)())
{
    if (batch.count == 0 || !batch.buffer || !distances || width <= 0 || height <= 0)
    {
        return false;
    }
    const int original = retro > 0 ? (retro::particleCentreNear(retro) ? 6 : 4) : 2;
    const int trimmed  = vr_particle_trim.value != 0.f && batch.trim
                             ? (original == 2   ? 8
                                : original == 6 ? 10
                                                : original)
                             : original;
    GLuint    program  = particleProgramFor(trimmed);
    if (!program && trimmed >= 7)
        program = particleProgramFor(original);
    if (!halfCompositeProgram && !halfCompositeFailed)
    {
        halfCompositeProgram = glProgram(halfCompositeVs, halfCompositeFs, "vr particles (half size, blended in)");
        halfCompositeFailed  = !halfCompositeProgram;
    }
    if (!program || !halfCompositeProgram || halfTargetFailed)
    {
        return false;
    }

    // Its target: the distances' size (a texel each).
    HalfTarget* target = nullptr;
    for (HalfTarget& t : halfTargets)
    {
        if (t.tex && t.width == width && t.height == height)
        {
            target = &t;
        }
    }
    if (!target)
    {
        target = &halfTargets[halfTargetNext];
        halfTargetNext ^= 1;
        ++halfTargetsMadeCount;
        target->destroy(); // (another size: made again)
        if (!target->ensure(width,
                            height,
                            gfx::RenderTargetFormat{.internalFormat = GL_RGBA16F, .maxLevel0 = true},
                            "vr particles (half size)")) // (vr_vram_report)
        {
            Con_DPrintf("VR: half-size particles: the target's framebuffer is incomplete, drawn full size\n");
            halfTargetFailed = true;
            return false;
        }
    }

    // The large ones into it, over nothing.
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target->fbo);
    glViewport(viewport[0] / 2,
               viewport[1] / 2,
               (viewport[0] + viewport[2] + 1) / 2 - viewport[0] / 2,
               (viewport[1] + viewport[3] + 1) / 2 - viewport[1] / 2);
    const GLfloat clear[4] = {0.f, 0.f, 0.f, 0.f};
    GL_ClearBufferfvFunc(GL_COLOR, 0, clear);
    drawParticlesWith(program, batch, pull, false, retro, texture, ParticlePass::Large, split, distances, soft, true);
    restore();

    // Blended into the scene: depth-aware into its colour alone, when its depth is a single-sampled texture; else
    // filtered (bilinear) into its framebuffer as bound (an MSAA scene, or the depth-aware program failed).
    GLuint     sceneFbo   = 0;
    const bool depthAware = halfDepthComposite(sceneFbo);
    if (!depthAware)
    {
        GL_UseProgram(halfCompositeProgram);
    }
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | GLS_BLEND_ALPHA | GLS_NO_ZTEST | GLS_NO_ZWRITE);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    GL_SampleShading(false);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, target->tex);
    // The half of the scene's viewport drawn into it (its texels from the corner): the whole target but under dynamic
    // resolution (made at its ceiling, a part of it drawn: stereo::ViewSize); its edge read as clamp-to-edge read the whole.
    const int drawnW = za::min(width, (viewport[0] + viewport[2] + 1) / 2);
    const int drawnH = za::min(height, (viewport[1] + viewport[3] + 1) / 2);
    if (depthAware)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, distances);
        GL_Uniform2fFunc(3, static_cast<float>(drawnW - 1), static_cast<float>(drawnH - 1));
    }
    else
    {
        const float w = static_cast<float>(width), h = static_cast<float>(height);
        GL_Uniform2fFunc(0, 0.5f / w, 0.5f / h);
        GL_Uniform4fFunc(1, 0.5f / w, 0.5f / h, (static_cast<float>(drawnW) - 0.5f) / w, (static_cast<float>(drawnH) - 0.5f) / h);
    }
    glDrawArrays(GL_TRIANGLES, 0, 3);
    GL_SampleShading(true);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (depthAware)
    {
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, sceneFbo);
    }
    return true;
}

TubeBatch uploadTube(za::Span<const TubeRing> rings)
{
    if (rings.size() < 2)
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, rings.data(), rings.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), rings.size(), gl_frameres_serial};
}

void drawTube(const TubeBatch& batch,
              int              sides,
              const glm::vec3& albedo,
              const glm::vec3& key,
              const glm::vec3& rust,
              bool             flat,
              float            alpha,
              int              pattern,
              const TubeBraid* braid)
{
    if (batch.count < 2 || !batch.buffer || sides < 3)
    {
        return;
    }
    checkUploadFrame("tube", batch.serial);
    if (!ensureTubeProgram())
    {
        return;
    }
    const double firstStart = tubeFirstDrawn ? 0.0 : Sys_DoubleTime(); // (developer 1: the first draw's CPU time)
    GL_UseProgram(tubeProgram);
    flatFovUniforms(true); // (the cords and hoses on him and his guns)
    const bool blended = alpha < 1.f;
    GL_SetState(GLS_CULL_NONE | GLS_ATTRIBS(0) | (blended ? GLS_BLEND_ALPHA | GLS_NO_ZWRITE : GLS_BLEND_OPAQUE));
    GL_Uniform1fFunc(11, za::clamp(alpha, 0.f, 1.f));
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform1iFunc(4, 0);
    GL_Uniform3fFunc(5, eye.x, eye.y, eye.z);
    GL_Uniform3fFunc(6, albedo.x, albedo.y, albedo.z);
    GL_Uniform3fFunc(7, key.x, key.y, key.z);
    GL_Uniform1iFunc(8, sides);
    GL_Uniform3fFunc(9, rust.x, rust.y, rust.z);
    GL_Uniform1iFunc(10, flat ? 1 : 0);
    if (pattern == 3 && !braid)
    {
        pattern = 0; // (a braid without its numbers: plain)
    }
    GL_Uniform1iFunc(12, pattern);
    if (pattern == 3)
    {
        // (ropetex) the braid's numbers (the fragment's braidShade).
        const float lay = za::max(braid->lay, 0.25f);
        GL_Uniform4fFunc(98,
                         static_cast<float>(za::clamp(braid->strands, 2, 8)),
                         braid->parallax ? lay : -lay,
                         za::clamp(braid->relief, 0.f, 1.5f),
                         za::clamp(braid->colour, 0.f, 2.f));
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(TubeRing)));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>((batch.count - 1) * sides * 6));
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
    if (!tubeFirstDrawn)
    {
        tubeFirstDrawn = true;
        Con_DPrintf("VR: tube: first draw %.2f ms (%s)\n",
                    (Sys_DoubleTime() - firstStart) * 1000.0,
                    tubeWarming ? "the load's warm-up" : "in play");
    }
}

void prepareTube()
{
    // The cords' program (the torch's, the chainsaw's, the cells', the holsters' chains) made and drawn once in the
    // load: its first use in play cost a 25.6 ms frame (Tracy qvr_gpu1: "flashlight cord draw", the compile and the
    // driver's first draw). The draw is two rings of radius 0: no pixel.
    if (!ensureTubeProgram() || tubeFirstDrawn)
    {
        return;
    }
    TubeRing rings[2]{};
    rings[0].along = rings[1].along = glm::vec4{0.f, 0.f, 1.f, 0.f};
    rings[0].across = rings[1].across = glm::vec4{1.f, 0.f, 0.f, 0.f};
    rings[1].mid                      = glm::vec4{0.f, 0.f, 1.f, 0.f};
    const TubeBatch batch             = uploadTube(rings);
    tubeWarming                       = true;
    drawTube(batch, 3, glm::vec3{0.f}, glm::vec3{0.f, 0.f, 1.f});
    tubeWarming = false;
}

BentBatch uploadBent(za::Span<const glm::vec4> data)
{
    if (data.empty())
    {
        return {};
    }
    GLuint  buf = 0;
    GLbyte* ofs = nullptr;
    GL_Upload(GL_SHADER_STORAGE_BUFFER, data.data(), data.sizeBytes(), &buf, &ofs);
    return {buf, reinterpret_cast<za::SizeT>(ofs), data.size(), gl_frameres_serial};
}

void drawBent(const BentBatch& batch, const BentDraw& d)
{
    if (!batch.buffer || d.samples < 2 || d.meshVertices < 3 || d.copies < 1 || !d.skin)
    {
        return;
    }
    checkUploadFrame("bent mesh", batch.serial);
    if (!bentProgram && !bentProgramFailed)
    {
        bentProgram       = glProgram(bentVertexShader, bentFragmentShader, "vr bent mesh");
        bentProgramFailed = !bentProgram;
    }
    if (!bentProgram)
    {
        return;
    }
    GL_UseProgram(bentProgram);
    GL_SetState(GLS_CULL_BACK | GLS_ATTRIBS(0) | GLS_BLEND_OPAQUE);
    const glm::mat4 mvp = sceneViewProjection();
    glm::vec3       eye, right, up;
    sceneCamera(eye, right, up);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform3fFunc(1, eye.x, eye.y, eye.z);
    GL_Uniform4fFunc(2,
                     static_cast<float>(d.meshFirst),
                     static_cast<float>(d.meshVertices),
                     static_cast<float>(d.curveFirst),
                     static_cast<float>(d.samples));
    GL_Uniform2fFunc(3, d.period, d.scale);
    GL_Uniform3fFunc(4, d.light.x, d.light.y, d.light.z);
    GL_Uniform4fvFunc(5, 1, r_framedata.fogdata);
    GL_Uniform1fFunc(6, r_framedata.scenetone[0] > 0.f ? r_framedata.scenetone[0] : 1.f);
    GL_Uniform1iFunc(7, d.fullbright ? 1 : 0);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, d.skin);
    if (d.fullbright)
    {
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, d.fullbright);
    }
    // Binding 0 borrowed (the scene's lights, R_UploadFrameData): put back for what the view draws after.
    GLuint     savedBuffer = 0;
    GLintptr   savedOffset = 0;
    GLsizeiptr savedSize   = 0;
    const bool saved       = GL_GetShaderStorageRange(0, &savedBuffer, &savedOffset, &savedSize);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                       0,
                       batch.buffer,
                       static_cast<GLintptr>(batch.offset),
                       static_cast<GLsizeiptr>(batch.count * sizeof(glm::vec4)));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(d.copies * d.meshVertices));
    if (saved && savedBuffer)
    {
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 0, savedBuffer, savedOffset, savedSize);
    }
}

glm::mat4 sceneViewProjection()
{
    glm::mat4 viewProj;
    ZA_MEMCPY(&viewProj[0][0], r_matviewproj, sizeof(r_matviewproj));
    return viewProj;
}

void sceneCamera(glm::vec3& origin, glm::vec3& right, glm::vec3& up)
{
    origin = {r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    right  = {vright[0], vright[1], vright[2]};
    up     = {vup[0], vup[1], vup[2]};
}

Texture picTexture(const void* pic, glm::vec4& uv)
{
    float         st[4] = {0.f, 0.f, 1.f, 1.f};
    const Texture t     = pic ? Draw_PicTexnum(static_cast<qpic_t*>(const_cast<void*>(pic)), st) : 0;
    uv                  = {st[0], st[1], st[2], st[3]};
    return t;
}

Texture fontTexture()
{
    gltexture_t* const styled = VR_FontStyle_Chars(char_texture); // (Menu > Fonts: vr_fontstyle.cpp)
    gltexture_t* const font   = styled ? styled : char_texture;
    return font ? font->texnum : 0;
}

// Ironwail's console font atlas: 16 x 16 cells of 10 x 10 texels, each an 8 x 8 glyph with a
// one-texel border; or the restyled one's cell (vr_fontstyle.cpp: bigger round a letter with an outline or shadow).
glm::vec4 fontGlyph(unsigned char c, float* grow)
{
    if (gltexture_t* const styled = VR_FontStyle_Chars(char_texture))
    {
        float s, t, size, g;
        VR_FontStyle_CharCell(styled, c, &s, &t, &size, &g);
        if (grow)
        {
            *grow = g;
        }
        return {s, t, s + size, t + size};
    }
    if (grow)
    {
        *grow = 0.f;
    }
    constexpr float atlas = 160.f;
    const float     u0    = ((c & 15) * 10 + 1) / atlas;
    const float     v0    = ((c >> 4) * 10 + 1) / atlas;
    return {u0, v0, u0 + 8.f / atlas, v0 + 8.f / atlas};
}

void begin2D(const RenderTarget& target, int virtualWidth, int virtualHeight)
{
    Draw_Flush();

    saved2D.active    = true;
    saved2D.canvas    = glcanvas;
    saved2D.mipmapped = target.levels > 1 ? target.tex : 0;

    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    glViewport(0, 0, target.width, target.height);

    // A canvas of its own: the virtual screen over the whole target, y down.
    glcanvas.type                = CANVAS_INVALID;
    glcanvas.transform.scale[0]  = 2.f / virtualWidth;
    glcanvas.transform.scale[1]  = -2.f / virtualHeight;
    glcanvas.transform.offset[0] = -1.f;
    glcanvas.transform.offset[1] = 1.f;
    Draw_GetTransformBounds(&glcanvas.transform, &glcanvas.left, &glcanvas.top, &glcanvas.right, &glcanvas.bottom);
    glcanvas.blendmode = GLS_BLEND_ALPHA;
    GL_SetCanvasColor(1.f, 1.f, 1.f, 1.f);
}

void end2D()
{
    if (!saved2D.active)
    {
        return;
    }
    Draw_Flush();
    saved2D.active = false;

    glcanvas = saved2D.canvas;
    bindWindow();

    // Its mipmaps, for Shade::Screen's glow (a few small textures: next to nothing).
    if (saved2D.mipmapped)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, saved2D.mipmapped);
        GL_GenerateMipmapFunc(GL_TEXTURE_2D);
        saved2D.mipmapped = 0;
    }
}

namespace draw2D
{

// The dry run's signature (beginSignature): on, and the hash so far.
struct Signature
{
    bool               on{false};
    unsigned long long hash{diskcache::fnvStart};
};
Signature signature;

void beginSignature()
{
    signature = Signature{.on = true};
}

unsigned long long endSignature()
{
    signature.on = false;
    return signature.hash;
}

bool signing()
{
    return signature.on;
}

void sign(const void* bytes, za::SizeT size)
{
    signature.hash = diskcache::fnv(signature.hash, bytes, size);
}

void color(const glm::vec4& rgba)
{
    if (signature.on)
    {
        sign(&rgba, sizeof(rgba));
        return;
    }
    GL_SetCanvasColor(rgba.r, rgba.g, rgba.b, rgba.a);
}

void fill(float x, float y, float w, float h, const glm::vec3& rgb)
{
    const float c[3] = {rgb.r, rgb.g, rgb.b};
    if (signature.on)
    {
        const float all[8] = {1.f, x, y, w, h, c[0], c[1], c[2]};
        sign(all, sizeof(all));
        return;
    }
    Draw_FillEx(x, y, w, h, c, 1.f);
}

void pic(float x, float y, const char* wadName, float scale)
{
    if (qpic_t* p = picNamed(wadName))
    {
        if (signature.on)
        {
            const float all[4] = {2.f, x, y, scale};
            sign(all, sizeof(all));
            // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
            sign(&p, sizeof(p));
            return;
        }
        Draw_SubPic(x, y, p->width * scale, p->height * scale, p, 0.f, 0.f, 1.f, 1.f, rgb_white, 1.f);
    }
}

void text(float x, float y, float size, const char* str)
{
    if (signature.on)
    {
        const float all[4] = {3.f, x, y, size};
        sign(all, sizeof(all));
        // NOLINTNEXTLINE(bugprone-sizeof-expression): signs the pointer's value
        sign(&char_texture, sizeof(char_texture)); // (the font: useBrightFont's, Menu > Fonts)
        sign(str, ZA_STRLEN(str) + 1);
        return;
    }
    Draw_StringEx(x, y, size, str);
}

void picture(const Picture& p, float x, float y, float w, float h)
{
    if (signature.on)
    {
        const float all[5] = {4.f, x, y, w, h};
        sign(all, sizeof(all));
        sign(&p.texture, sizeof(p.texture));
        return;
    }
    Draw_TextureRect(x, y, w, h, static_cast<gltexture_t*>(p.texture), 1.f);
}

} // namespace draw2D

void beginCanvas(RenderTarget& canvas, int width, int height, bool mipmaps, float lodBias)
{
    if (!canvas.ensure(width, height, RenderTargetFormat{.mipmaps = mipmaps, .fboName = "vr canvas"}, "panel canvas"))
    {
        Con_Warning("VR: a panel canvas's framebuffer is incomplete (%d x %d)\n", width, height);
    }
    canvasMipmapped = canvas.levels > 1 ? canvas.tex : 0;
    if (canvasMipmapped)
    {
        // Seen smaller than its pixels in the headset (vr_menu_resolution): trilinear, anisotropic where the panel is
        // seen at an angle, sharpened by a negative bias (vr_menu_sharpen).
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, canvas.tex);
        if (!VR_GLESCompat()) // (ES has no LOD bias parameter: the panel unsharpened there)
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_LOD_BIAS, lodBias);
        }
        if (gl_max_anisotropy > 1.f) // else not supported
        {
            glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, za::min(8.f, gl_max_anisotropy));
        }
    }
    GL_ResetState(); // re-applies the blend, now with applyCanvasBlend() (VR_CanvasBlend)
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, canvas.fbo);
    glViewport(0, 0, width, height);
    // A clip rectangle left on (Draw_SetClipRect) is in the window's pixels: on a canvas of its own size
    // (vr_menu_resolution) it would cut the clear and the 2D pass to the window's corner.
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0.f, 0.f, 0.f, 0.f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void endCanvas()
{
    GL_ResetState(); // back to Ironwail's usual blend
    bindWindow();
    if (canvasMipmapped)
    {
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, canvasMipmapped);
        GL_GenerateMipmapFunc(GL_TEXTURE_2D);
        canvasMipmapped = 0;
    }
}

bool applyCanvasBlend()
{
    if (!blendFuncSeparate)
    {
        blendFuncSeparate = reinterpret_cast<BlendFuncSeparateFn>(SDL_GL_GetProcAddress("glBlendFuncSeparate"));
        if (!blendFuncSeparate)
        {
            return false;
        }
    }
    blendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    return true;
}

void copy(const RenderTarget& target, Texture image)
{
    if (!copyFbo)
    {
        GL_GenFramebuffersFunc(1, &copyFbo);
        GL_LabelNewFramebuffer(copyFbo, "vr copy");
    }

    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, copyFbo);
    GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, image, 0);
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, target.fbo);
    GL_BlitFramebufferFunc(0, 0, target.width, target.height, 0, 0, target.width, target.height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    GL_FramebufferTexture2DFunc(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);

    bindWindow(); // it is called with the window's 2D pass bound
}

void ensurePicture(Picture& p, int width, int height, const char* name)
{
    if (p.texture)
    {
        return;
    }
    p.width  = width;
    p.height = height;
    p.pixels = static_cast<unsigned char*>(VR_HeapMalloc(static_cast<za::SizeT>(width) * height * 4));
    ZA_MEMSET(p.pixels, 0, static_cast<za::SizeT>(width) * height * 4);
    p.texture = TexMgr_LoadImage(nullptr,
                                 name,
                                 width,
                                 height,
                                 SRC_RGBA,
                                 p.pixels,
                                 "",
                                 reinterpret_cast<src_offset_t>(p.pixels),
                                 TEXPREF_NEAREST | TEXPREF_PERSIST | TEXPREF_NOPICMIP | TEXPREF_UNCOMPRESSED);
}

void updatePicture(Picture& p, const void* rgba)
{
    if (!p.texture)
    {
        return;
    }
    ZA_MEMCPY(p.pixels, rgba, static_cast<za::SizeT>(p.width) * p.height * 4);
    glBindTexture(GL_TEXTURE_2D, static_cast<gltexture_t*>(p.texture)->texnum);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, p.width, p.height, GL_RGBA, GL_UNSIGNED_BYTE, p.pixels);
    glBindTexture(GL_TEXTURE_2D, 0);
    GL_ClearBindings();
}

Texture createTexture(int width, int height, const void* rgba, bool mipmaps, const char* label)
{
    mipmaps    = mipmaps && rgba;
    int levels = 1;
    while (mipmaps && za::max(width, height) >> levels)
    {
        levels++;
    }

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, levels, GL_RGBA8, width, height);
    if (label)
    {
        GL_ObjectLabelFunc(GL_TEXTURE, tex, -1, label); // (vr_vram_report)
    }
    if (rgba)
    {
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
        if (mipmaps)
        {
            GL_GenerateMipmapFunc(GL_TEXTURE_2D);
            if (gl_max_anisotropy > 1.f) // else not supported
            {
                glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, za::min(16.f, gl_max_anisotropy));
            }
        }
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, mipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    GL_ClearBindings();
    return tex;
}

void destroyTexture(Texture texture)
{
    GLuint tex = texture;
    GL_DeleteNativeTexture(tex);
    GL_ClearBindings();
}

static void submitPrograms() // (precompilePrograms; VR_PrecompileProgramsBegin)
{
    for (int s = 0; s < shadeCount; s++)
    {
        (void)programFor(static_cast<Shade>(s), false, false);
        (void)programFor(static_cast<Shade>(s), true, false);
    }
    (void)programFor(Shade::Texture, false, true);
    (void)programFor(Shade::Texture, true, true);
    for (int variant = 0; variant < 11; variant++)
    {
        (void)particleProgramFor(variant); // (vr_debug_particle_waste's twins: when that debug view is first drawn)
    }
    (void)ensureTubeProgram();
    ensureOwnMotionProgram();
    flatlook::precompilePrograms();
    visor::precompilePrograms();
    if (!underMarkProgram && !underFailed)
    {
        underMarkProgram = glProgram(halfCompositeVs, underMarkFs, "vr particles (reverse order, opaque marked)");
        underCompositeProgram = glProgram(halfCompositeVs, underCompositeFs, "vr particles (reverse order, blended in)");
        underFailed = !underMarkProgram || !underCompositeProgram;
        gfx::ownDeferred(underMarkProgram, &underFailed);
        gfx::ownDeferred(underCompositeProgram, &underFailed);
    }
    if (!halfDepthCompositeProgram && !halfDepthCompositeFailed)
    {
        halfDepthCompositeProgram = glProgram(halfCompositeVs, halfDepthCompositeFs, "vr particles (half size, depth-aware)");
        halfDepthCompositeFailed = !halfDepthCompositeProgram;
        gfx::ownDeferred(halfDepthCompositeProgram, &halfDepthCompositeFailed);
    }
    if (!halfCompositeProgram && !halfCompositeFailed)
    {
        halfCompositeProgram = glProgram(halfCompositeVs, halfCompositeFs, "vr particles (half size, blended in)");
        halfCompositeFailed  = !halfCompositeProgram;
        gfx::ownDeferred(halfCompositeProgram, &halfCompositeFailed);
    }
    if (!bentProgram && !bentProgramFailed)
    {
        bentProgram       = glProgram(bentVertexShader, bentFragmentShader, "vr bent mesh");
        bentProgramFailed = !bentProgram;
        gfx::ownDeferred(bentProgram, &bentProgramFailed);
    }
    bloom::precompilePrograms();
    bttrails::precompilePrograms();
    dynres::precompilePrograms();
    foveated::precompilePrograms();
    gatepicture::precompilePrograms();
    gatetransition::precompilePrograms();
    haze::precompilePrograms();
    lighting::precompilePrograms();
    stereo::precompilePrograms();
    temporal::precompilePrograms();
    upscale::precompilePrograms();
    water::precompilePrograms();
}

void precompilePrograms()
{
    // (made at their first draw, the first muzzle wisp's was a 16.7 ms hitch in a fight: TRACY session 2026-11-07)
    gfx::beginDeferredChecks(); // (the driver's threads compile them all: statuses read at the end)
    submitPrograms();
    gfx::endDeferredChecks();
}

} // namespace qvr::gfx

extern "C" void VR_PrecompilePrograms(void)
{
    qvr::gfx::precompilePrograms();
}

// The queued start-up (gl_shaders.c GL_CreateShadersAsync, QUEST_OPTIMISATIONS.md 6zi): submitted, not waited for;
// polled each frame of the loading panel (GL_COMPLETION_STATUS_KHR), their statuses read once all are done. Without the
// driver's parallel compile they are made here, one at a time (as VR_PrecompilePrograms).
extern "C" int VR_PrecompileProgramsBegin(void)
{
    qvr::gfx::beginDeferredChecks();
    qvr::gfx::submitPrograms();
    if (qvr::gfx::deferredComplete())
    {
        qvr::gfx::endDeferredChecks();
        return 0;
    }
    return 1;
}

extern "C" int VR_PrecompileProgramsPoll(void)
{
    if (!qvr::gfx::deferredComplete())
    {
        return 1;
    }
    qvr::gfx::endDeferredChecks();
    return 0;
}

namespace
{

// VR_BindOpaqueScene's resolve: the r_framecount it is of (once a view).
struct OpaqueSceneResolve
{
    int frame = -1;
};
OpaqueSceneResolve opaqueSceneResolve;

} // namespace

// The opaque scene's colours, which translucent liquids read to bend what is behind them (vr_water.cpp): only while
// they draw into the OIT buffers (the scene's colours are not a target then). With multisampling, the resolved scene's
// texture: VR_BindOpaqueScene resolves the scene into it before they read it.
extern "C" int VR_DebugGLState(void)
{
    return static_cast<int>(qvr::vr_debug_glstate.value);
}

extern "C" qvk_tex VR_OpaqueSceneTexture(void)
{
    if (R_GetEffectiveAlphaMode() != ALPHAMODE_OIT)
    {
        return 0;
    }
    if (framebufs.scene.samples > 1)
    {
        return framebufs.resolved_scene.color_tex;
    }
    if (GL_NeedsSceneEffects())
    {
        return framebufs.scene.color_tex;
    }
    return GL_NeedsPostprocess() ? framebufs.composite.color_tex : 0;
}

// VR_OpaqueSceneTexture on unit 6, for the translucent liquids' refraction (r_world.c), readable: with multisampling
// and the refraction on (vr_water_refraction: r_framedata.water[2]) the scene is resolved into it first, once a view
// (the translucent pass draws into the OIT buffers, so it stays the opaque scene; R_WarpScaleView's resolve of the
// whole scene may reuse the texture after the pass), and the translucent pass's target bound again.
extern "C" void VR_BindOpaqueScene(void)
{
    const GLuint tex = VR_OpaqueSceneTexture();
    if (tex && framebufs.scene.samples > 1 && r_framedata.water[2] > 0.f && opaqueSceneResolve.frame != r_framecount)
    {
        qvk_tex color, depth;
        int     samples, viewport[4];
        VR_SceneTarget(&color, &depth, &samples, viewport);
        VR_ProfileBeginGPU("refraction resolve");
        GL_BeginGroup("MSAA resolve (refraction)");
        GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, qvr::gfx::sceneFramebuffer());
        GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, framebufs.resolved_scene.fbo);
        GL_BlitFramebufferFunc(0, 0, viewport[2], viewport[3], 0, 0, viewport[2], viewport[3], GL_COLOR_BUFFER_BIT, GL_NEAREST);
        R_RestoreTranslucentTarget();
        GL_EndGroup();
        VR_ProfileEnd();
        opaqueSceneResolve.frame = r_framecount;
    }
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, tex);
}

GLuint qvr::gfx::sceneFramebuffer()
{
    return GL_NeedsSceneEffects() ? framebufs.scene.fbo : GL_NeedsPostprocess() ? framebufs.composite.fbo : 0u;
}

// What the scene is drawn into (R_SetupGL's): its colour and depth/stencil textures (multisampled with samples > 1) and
// its viewport: vr_water.cpp's scene distances (the shoreline foam: any alpha mode, with multisampling too) and
// vr_haze.cpp's copy of the scene. No textures: the window's own.
extern "C" void VR_SceneTarget(qvk_tex* color, qvk_tex* depth, int* samples, int viewport[4])
{
    if (GL_NeedsSceneEffects())
    {
        *color      = framebufs.scene.color_tex;
        *depth      = framebufs.scene.depth_stencil_tex;
        *samples    = framebufs.scene.samples;
        viewport[0] = viewport[1] = 0;
        R_SceneDrawnSize(&viewport[2], &viewport[3]);
        return;
    }
    *samples    = 1;
    viewport[0] = glx + r_refdef.vrect.x;
    viewport[1] = gly + glheight - r_refdef.vrect.y - r_refdef.vrect.height;
    viewport[2] = r_refdef.vrect.width;
    viewport[3] = r_refdef.vrect.height;
    if (!GL_NeedsPostprocess())
    {
        *color = *depth = 0;
        return;
    }
    // An eye drawn straight into its swapchain image (stereo::directEye): no colour texture of ours to read (the image
    // is the framebuffer's), and with a depth renderbuffer of its own (2) no depth texture either.
    const int direct = qvr::stereo::directEye();
    *color           = direct ? 0u : framebufs.composite.color_tex;
    *depth           = direct >= 2 ? 0u : framebufs.composite.depth_stencil_tex;
}

// A texture deleted (GL_DeleteNativeTexture): the reverse-order particles' framebuffers with it attached go too. GL
// hands its name out again, and a framebuffer still holding the deleted texture would be taken for one holding the new
// (and would keep the old one's memory).
extern "C" void VR_NativeTextureDeleted(qvk_tex texnum)
{
    qvr::gfx::forgetLabel(GL_TEXTURE, texnum);
    if (texnum == 0)
    {
        return;
    }
    for (qvr::gfx::UnderTarget& t : qvr::gfx::underTargets)
    {
        if (t.fbo && (t.depth == texnum || t.texture == texnum))
        {
            qvr::gfx::freeUnderTarget(t);
        }
    }
}
