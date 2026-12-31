// vr_gfx.hpp -- the little rendering the VR module does itself, over the engine's renderer:
// triangles in the scene or on panels (lines, text, shadows, the 2D layer's panels), offscreen
// colour targets (the 2D canvas, the wrist gadget's screen), and 2D drawing onto them with the
// engine's own 2D functions.
//
// Everything here draws into the pass that is open (R_OpenPass, r_passes.h), whoever began it: the
// scene's, a canvas's, an atlas's. With none open it draws nothing and says so. In a pass of both
// eyes one draw makes both: the caller gives the first eye's transform, the other's is made here.
// vr_gfx_gl.cpp implements it on the renderer's core (vk/qvk.h).

#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Span.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>

#include "vk/qvk.h"

struct r_view_s; // r_passes.h


namespace qvr::gfx
{

// What a shader reads an image by: the image with its sampler. 0 is none.
using Texture = qvk_tex;

struct Vertex
{
    glm::vec3 pos;
    glm::vec2 uv{0.f};
    glm::vec4 color{1.f};
    float soft{0.f}; // with State::sceneDistances: how close in front of the scene it fades out, in units (0: never)
};

// One record per eye-facing ribbon or point, shared with gfx/lines.vert.
struct SoftLine
{
    glm::vec4 aWidth, bPoint, colorA, colorB;
};
SoftLine* beginSoftLines(qvk_range& range, za::U32 count);
void      drawSoftLines(qvk_range lines, const glm::vec3& eye, bool depthTest, bool additive);

enum class Shade
{
    Color,         // the vertex colour
    SoftEdge,      // the vertex colour, its alpha fading out with |uv| (1 - |uv|^2): lines, discs
    Texture,       // the texture, times the vertex colour
    TextureCutout, // the texture's colour times the vertex colour, opaque, where its alpha is at least 2/3 (the font)
    Screen,        // a screen (the wrist gadget's, the ammo screens'): the texture in one phosphor colour
                   // (the vertex colour), as a small CRT (State::params: time in seconds, CRT strength,
                   // glitch 0..1, the lit strokes' glow; State::screen: its virtual screen's size in
                   // pixels and its scanlines per pixel). The glow needs the texture's mipmaps (a
                   // target made with them). Its alpha: the vertex colour's. With State::trueColor (the
                   // wrist gadget's) the texture's own colours instead, the vertex colour only the static's.
    Hologram,      // the wrist gadget's hologram (premultiplied): with State::params.w 0 its text, the texture's
                   // lit strokes in the vertex colour (its alpha: how shown), glowing, with a faint haze round
                   // them, scanlines, a flicker and glitches (params: time, effect strength, glitch 0..1;
                   // State::screen as Screen's; mipmaps); with params.w 1 the beam of light up to it, the vertex
                   // colour fading across (uv.x -1..1) and up (uv.y 0..1), added.
};

enum class Blend
{
    Opaque,
    Alpha,         // colours with a separate alpha
    Premultiplied, // colours already multiplied by their alpha (the 2D canvas)
    Modulate,      // the scene times the colour (premultiplied: dst * (colour + 1 - alpha)), decals
    Additive,      // the colour times its alpha added to the scene (glows)
};

struct State
{
    Shade     shade{Shade::Color};
    Blend     blend{Blend::Alpha};
    bool      depthTest{true};
    bool      depthWrite{false};
    glm::vec4 params{0.f};                // the shade's own settings (Shade::Screen's)
    glm::vec3 screen{240.f, 150.f, 0.5f}; // Shade::Screen's pixels across, down, and scanlines a pixel
    bool      trueColor{
        false}; // Shade::Screen: the texture's own colours instead of its brightness in the vertex colour (the wrist gadget's)
    // Shade::Screen as rounded glass (the ammo screens: vr_screenstyle.hpp): corner radius and inner bevel's width (in the
    // virtual screen's pixels; outside the corners nothing is drawn), vignette, glass sheen. 0: the plain square screen.
    glm::vec4 frame{0.f};
    glm::vec4 glass{0.f}; // and the glass's own colour under the face (rgb) and the digits' softness (a, 0..1)
    float taper{1.f}; // and its shape: a trapezoid, its top's width this fraction of its bottom's (1: the rectangle)
    // Shade::Screen translucent (the flat-screen visor's panels, vr_visor.cpp): > 0 the face at the vertex alpha, what
    // is lit on it towards opaque by its brightness, all of it times this (a fade); premultiplied
    // (Blend::Premultiplied). 0: the vertex alpha throughout.
    float inkAlpha{0.f};
    float lodBias{
        0.f}; // Shade::Screen: texture levels sharper than it would read (the world menu panels' text: vr_flat_wuitext_sharp)
    // Soft (premultiplied blends): the opaque scene's distances along the view (the view's QVK_VI_DISTANCES,
    // half the target's size); each vertex's colour times how far in front of the scene it is over its Vertex::soft
    // (0 to 1, smoothly). 0: not soft.
    Texture sceneDistances{0};
    // Shade::Texture in the scene (decals, particles): retro textures' set (vr_retro.hpp categorySet; 0 none), read in
    // world units: blocks fixed to the texture, palette and dither on the colour (premultiplied).
    int retro{0};
    // No pixel drawn twice by this draw (a ribbon folding over itself on a sharp turn, two crossing): each pixel takes
    // one of its fragments, about its strongest (Shade::SoftEdge: drawn in bands of its edge falloff, the cores first;
    // others: the first drawn). The stencil's top bit (vr_gfx_gl.cpp onceStencilBit), left clear; then the same
    // vertices again, unmarking. Triangle lists through draw() only.
    bool once{false};
    // Flatscreen play's model FOV (flatplay::modelFov): what is drawn on or leaves the player's own models, so it stays
    // on them. Nothing outside the mode, or with it off.
    bool flatModelFov{false};
    // Its own motion (temporal AA's and SpaceWarp's motion vectors): the world transform from where its vertices are
    // now to where they were drawn a frame ago (a hand-held screen's). Without it a depth-writing draw takes the
    // camera's motion, as if fixed in the world: SpaceWarp's made-up frames left the wrist gadget's screen behind its
    // moving hand. Only opaque, depth-writing draws (a translucent one's depth is not the scene's: ignored there).
    const glm::mat4* prevFromNow{nullptr};
    // `mvp` ends in clip space without the view in it (the visor, the crosshair, a full-screen fade): the same in both eyes.
    // Without it a pass of both eyes takes `mvp` as the first eye's, world and all, and makes the second eye's from it.
    bool    clipSpace{false};
    za::U16 mask{0}; // the channels drawn alone (QVK_ONLY_*), or QVK_NO_COLOR; 0: all of them
};

// Triangles (three vertices each), transformed by `mvp` to clip space (the first eye's). No culling. They are copied
// into the frame's upload buffer at each call.
void draw(za::Span<const Vertex> triangles, const glm::mat4& mvp, const State& state, Texture texture = 0);

// Four vertices per quad. Draw both triangles (012, 023) with the shared sprite indices.
void drawQuads(za::Span<const Vertex> quads, const glm::mat4& mvp, const State& state);

// One copy of the bezel's local quads shared by every gun and eye this frame.
// The vertex's uv and soft hold the local normal, its colour the paint.
struct QuadUpload
{
    qvk_range vertices{};
    unsigned  frame{};
};
void drawBezel(QuadUpload&            cache,
               za::Span<const Vertex> mesh,
               const glm::mat4&       mvp,
               const glm::mat4&       model,
               const glm::vec3&       light,
               const State&           state);

// Whether a draw now with `state` and a State::prevFromNow would write its own motion (its prevFromNow aside): when
// not, draws that differ only in it are one draw's pixels (drawcalls: text3d's screens merged, vr_draw_merge 1).
[[nodiscard]] bool ownMotionWritten(const State& state);

// Triangles kept in a vertex buffer of their own, for ones that stay the same over many frames (the settled decals):
// uploaded when they change, then drawn from it in both eyes and every frame until they change again.
struct StaticTriangles
{
    qvk_buffer      buffer{};
    za::SizeT       capacity{0}; // bytes
    za::SizeT       count{0};    // vertices
    long long       uploads{0};  // so far (vr_decal_count)
    mutable za::U64 drawnIn{0};  // the frame it was last drawn in: uploaded again in that one, it gets a new buffer
};
void upload(StaticTriangles& triangles, za::Span<const Vertex> vertices);
void draw(const StaticTriangles& triangles, const glm::mat4& mvp, const State& state, Texture texture = 0);

// A shader storage buffer (std430) an engine shader reads (the decals on the world: vr_decals.cpp), uploaded when its
// contents change (draws recorded before that keep reading the old contents, frames still on the GPU too).
struct StorageBuffer
{
    qvk_buffer      buffer{};
    za::SizeT       capacity{0}; // bytes
    za::SizeT       size{0};     // bytes uploaded
    mutable za::U64 readIn{0};   // the frame it was last given out in (range)
};
void upload(StorageBuffer& buffer, const void* data, za::SizeT bytes);
// The same for contents whose size stays: a buffer of exactly that size, without room to grow.
void uploadExact(StorageBuffer& buffer, const void* data, za::SizeT bytes);
// Empty again, its memory given back once no frame reads it.
void destroy(StorageBuffer& buffer);
// `bytes` of it from `offset` changed, the rest kept; within what was uploaded, else nothing. `contents`: all of it, as
// it is now (from its start, not from `offset`): sent whole where this frame's draws still read the old contents.
void update(StorageBuffer& buffer, const void* contents, za::SizeT offset, za::SizeT bytes);
// What was uploaded, for a view's storage (qvk_view::storage) or a draw's own (qvk_bind). Asked for again in each frame
// that reads it: a later upload of the same frame then knows that the old contents are still to be read. Empty if empty.
[[nodiscard]] qvk_range range(const StorageBuffer& buffer);

// Camera-facing particles (vr_particles.cpp), made into quads on the GPU: one record each, uploaded once a frame and
// drawn from the same buffer in every view (each view's quads built in the vertex shader from its own camera), rather
// than six vertices each made and uploaded again for each eye. The quad: 2 x `half` across, turned by (cos, sin) about
// the view direction (flat: lying on the horizontal plane); streaked (streak > 0): along its velocity as seen from the
// eye, `half` wide and half + min(streak x speed, 8) long; with `pull` (Shade::Texture, soft): moved towards the eye
// along its rays by `pull`, not nearer than 8 units. The corners' texture coordinates: the cell's (u0, v0, u1, v1).
struct ParticleInstance
{
    glm::vec3                org;
    float                    half;
    glm::vec4                color; // premultiplied
    glm::vec3                vel;
    float                    streak;
    float                    cos, sin;
    za::U32                  flags;          // low four bits: index in ParticleCells
    float                    pad;            // negative: flicker depth and phase, > 0.5: skip retro
    static constexpr za::U32 flat = 1u << 4; // lying on the horizontal plane
};
static_assert(sizeof(ParticleInstance) == 64);

// One header per upload, followed by the instances (particles.vert, std430). The cell's
// UVs include the half-texel inset and the actual image size, even for replacement art.
struct ParticleCell
{
    glm::vec4 uv{};
    glm::vec3 fade{}; // radius multiplier, minimum, maximum (before scale)
    za::U32   kind{}; // vr_debug_particle_waste's texture, independent of custom UVs
};
struct ParticleCells
{
    ParticleCell entries[16]{};
    float        scale{1.f};
    za::U32      trimMask{};
    za::U32      puffMask{};  // these cells pull by their fade, limited by radius and 12
    float        fixedPull{}; // other cells (normally zero)
};
static_assert(sizeof(ParticleCell) == 32 && sizeof(ParticleCells) == 528);
[[nodiscard]] constexpr za::U32 particleBytes(za::SizeT count)
{
    return static_cast<za::U32>(sizeof(ParticleCells) + count * sizeof(ParticleInstance));
}

// Particles uploaded for this frame (uploadParticles), valid until the frame ends.
struct ParticleBatch
{
    qvk_range range{};
    za::SizeT count{0};
    bool      trim{false}; // at least one sprite has useful transparent margins
    unsigned  serial{0};   // the frame it was uploaded in: in another it isn't drawn, and said
};
// Base-level nonzero RGBA bounds, including a 16-texel atlas guard; in atlas UVs.
void particleSupportBounds(za::Span<const glm::vec4> bounds, int width, int height);
// Writes the header and returns the write-only instance span's start for the worker jobs.
[[nodiscard]] ParticleInstance* beginParticles(qvk_range& range, const ParticleCells& cells, za::SizeT count);
[[nodiscard]] ParticleBatch uploadParticles(za::Span<const ParticleInstance> particles, bool trim, const ParticleCells& cells);
// Which of them a draw is for: all, or those small or large in the view (ParticleSplit).
enum class ParticlePass : int
{
    All,
    Small,
    Large,
};
// Large: half across at least `largePixels` of the scene target's pixels, at `pixelScale` pixels a unit at distance 1.
struct ParticleSplit
{
    float pixelScale{0.f};
    float largePixels{0.f};
    float viewWidth{0.f},
        viewHeight{0.f}; // the scene's viewport in its pixels (as pixelScale's): the size cap's, the waste count's big ones
};
// vr_debug_particle_waste: the counts since the last call (then cleared), particleWasteSlots x 3 (shaded, visible,
// more than faint), a slot per atlas cell and size (cell * 2, + 1 if big). False if nothing was counted yet.
constexpr int      particleWasteSlots = 64;
[[nodiscard]] bool readParticleWaste(za::Span<za::U32> counts);
// Draws them in the scene view (sceneViewProjection, sceneCamera); `pull`: moved towards the eye by their pull.
// `reverse`: as prepareParticlesUnder drew them for this view, if it did; else as without it.
void drawParticles(const ParticleBatch& batch,
                   bool                 pull,
                   const State&         state,
                   Texture              texture,
                   ParticlePass         pass    = ParticlePass::All,
                   const ParticleSplit& split   = {},
                   bool                 reverse = false);
// The two below draw into passes of their own, so they are called before the scene's pass that shows their image begins
// (VR_ParticlesHalf_Between), with no pass open in the view's stream. Neither is for a direct view.
//
// vr_particle_saturate: the same particles composited in reverse order into a target of their own, tested against the
// view's depth, the pixels already opaque skipped by the ones under them (the same image, less fill). False, and
// nothing drawn, when it can't be (a view of several samples): drawParticles draws them itself then.
[[nodiscard]] bool prepareParticlesUnder(
    const r_view_s&      view,
    const ParticleBatch& batch,
    bool                 pull,
    const State&         state,
    Texture              texture,
    ParticlePass         pass,
    const ParticleSplit& split);
// The large ones (split) drawn at half the scene's size into a target of their own (`view`.halfparticles, set here),
// hidden behind the view's distances (which must be drawn; `soft`: fading against them too). A quarter of their
// fragments, a little softer. `retro`: their effective retro set (0 off). False, and nothing drawn, when it can't be.
[[nodiscard]] bool prepareParticlesHalf(
    r_view_s&            view,
    const ParticleBatch& batch,
    bool                 pull,
    Texture              texture,
    const ParticleSplit& split,
    bool                 soft,
    int                  retro);
// Then, in the scene's pass: that image blended over the scene in one draw. `depthReadable`: the pass doesn't write the
// view's depth (depth_readonly), so that it can be read: edges are kept by it, else filtered over. False when there is none.
[[nodiscard]] bool drawParticlesHalf(bool depthReadable);
[[nodiscard]] int  halfTargetsMade();  // its targets made so far (vr_frame_log)
[[nodiscard]] int  underTargetsMade(); // vr_particle_saturate's
// VR stopped (stereo::releaseTargets): the particles' scene-sized targets (half size, reverse order) freed, made again
// at their next use.
void releaseSceneTargets();
void trimSceneTargets(unsigned idle); // those not drawn into for `idle` frames

// A lit tube made on the GPU from one record a ring (the flashlight's chain, the chainsaw's cord: vr_coil.cpp): `sides`
// vertices round each ring, consecutive rings joined; opaque, depth-tested and written, in the scene view. Each vertex
// is lit as the cord's CPU shading was: the ring's ambient light shaded by the normal against `key` (0.6 .. 1.4), its
// lamps' light by its angle to where it comes from, and a sheen towards the eye (each eye's own); times `albedo`. A
// ring's ambient.w mixes its albedo towards `rust` (and takes its sheen away), its lamp.w darkens it (grime): the
// flashlight's chain's links (vr_coil.cpp); 0 for a plain tube.
struct TubeRing
{
    glm::vec4 mid;     // xyz the ring's middle, w the tube's radius
    glm::vec4 across;  // xyz a unit axis across the ring (the other: along x across)
    glm::vec4 along;   // xyz the tube's unit direction there, w its length along the tube from the first ring (units:
                       // the braided rope's pattern; coil::Cord's rings, else 0)
    glm::vec4 ambient; // rgb the world's light (1: Quake's full light), w its rust (0 .. 1)
    glm::vec4 lamp;    // rgb the dynamic lights' light reaching it, w its grime (0 .. 1)
    glm::vec4 lampDir; // xyz the unit direction it comes from
};
static_assert(sizeof(TubeRing) == 96);
struct TubeBatch
{
    qvk_range range{};
    za::SizeT count{0};  // rings
    unsigned  serial{0}; // (as ParticleBatch's)
};
// Into the frame's upload buffer, valid until the frame ends (drawn from it in both eyes).
[[nodiscard]] TubeBatch uploadTube(za::Span<const TubeRing> rings);
// `flat`: faceted (the low-poly chain's square bar): the sides turned half a side (a face, not a corner, along `across`)
// and each quad lit by its own face's normal. `alpha` below 1: blended over the scene, not writing depth (the magnetic
// holsters' chains: vr_magholster_chain_alpha).
// `pattern` (ropes8a): its surface, per pixel: 0 plain, 1 wood (grain along it), 2 metal (brushed, a joint every 48
// units): the climbing poles'; 3 (ropetex) a braided rope, as `braid` says: helical strands laid round it, placed by
// the rings' length along it (TubeRing::along.w: the braid moves with the rope, never slides on it), lit per pixel
// (round however few its sides) with the strands' relief (bump, the grooves darker; parallax on desktop GL only);
// 4 (hosecorrugate) a corrugated matte rubber hose (annular bellows ribs along TubeRing::along.w, deep crevice AO,
// rubber micro-grain, soft matte sheen instead of plastic specular; parallax on desktop GL only).
struct TubeBraid
{
    int   strands{3};     // laid round it (2 .. 8)
    float lay{3.2f};      // a full turn of the strands every this many tube thicknesses
    float relief{0.8f};   // 0 flat, 1 round strands (grooves as deep as half a strand's width)
    float colour{0.5f};   // each strand's own shade, fibres, dirt (0 none, 1 strong)
    bool  parallax{true}; // the grooves shift with the view (GLES: the bump alone)
};
void drawTube(const TubeBatch& batch,
              int              sides,
              const glm::vec3& albedo,
              const glm::vec3& key,
              const glm::vec3& rust    = glm::vec3{0.f},
              bool             flat    = false,
              float            alpha   = 1.f,
              int              pattern = 0,
              const TubeBraid* braid   = nullptr);

// A model's mesh bent along a curve, copy after copy (the grappling hook's rope, vr_rope.cpp: Rogue's chain links laid
// end to end along the hanging rope, each bent with it, so that it is drawn in one piece): made on the GPU from one
// frame record (uploadBent: vec4s) holding the mesh, BentVertex each, and the curve, CurveSample each. Copy k's vertex
// at model x lies (k x period + x) x scale along the curve (its arc length, found by a binary search of the samples';
// before the first sample and past the last, along the ends' straight lines), across it at its y and z times scale
// along the curve's side and up there (interpolated between the samples). Opaque, back faces culled (the model's
// winding), depth-tested and written, in the scene view; shaded as an alias model's skin with its light (an
// ALPHABRIGHT skin: its fullbright texels unlit), plus a fullbright texture if it has one, clamped to the scene's
// brightest and fogged as the scene's models are.
struct BentVertex
{
    glm::vec4 pos; // xyz the model's coordinates (units: its scale applied), w 0
    glm::vec4 uv;  // xy the skin's texture coordinates
};
struct CurveSample
{
    glm::vec4 pos;  // xyz on the curve, w its arc length there (from the curve's start; increasing)
    glm::vec4 side; // xyz the unit direction the model's +y goes there (its left, for a Quake model)
    glm::vec4 up;   // xyz its +z
};
static_assert(sizeof(BentVertex) == 32 && sizeof(CurveSample) == 48);
struct BentBatch
{
    qvk_range range{};
    za::SizeT count{0};  // vec4s
    unsigned  serial{0}; // (as ParticleBatch's)
};
[[nodiscard]] BentBatch uploadBent(za::Span<const glm::vec4> data);
struct BentDraw
{
    int       meshFirst{0};    // the mesh's first vec4 in the batch
    int       meshVertices{0}; // its vertices (triangles: three each)
    int       curveFirst{0};   // the curve's first vec4
    int       samples{0};      // its samples (at least 2)
    int       copies{0};
    float     period{30.f}; // model units from one copy to the next
    float     scale{1.f};
    Texture   skin{0};
    Texture   fullbright{0}; // 0: none
    glm::vec3 light{1.f};    // the light on its lit texels (1: Quake's full light)
};
void drawBent(const BentBatch& batch, const BentDraw& draw);

// The scene view's world-to-clip transform, while the scene (or an eye) is rendered: with both eyes in the view the
// first one's.
[[nodiscard]] glm::mat4 sceneViewProjection();

// The scene view's position and its right and up directions (for camera-facing sprites): with both eyes in the view the
// point between them.
void sceneCamera(glm::vec3& origin, glm::vec3& right, glm::vec3& up);

// The console font: its texture (or its restyled copy: vr_fontstyle.cpp, Menu > Fonts), and a character's texture
// rectangle (u0, v0, u1, v1). `grow` (if given): how much bigger than the glyph, each side, that rectangle is drawn,
// over the glyph's size (a restyled letter's outline and shadow; else 0).
[[nodiscard]] Texture   fontTexture();
[[nodiscard]] glm::vec4 fontGlyph(unsigned char c, float* grow = nullptr);
// A loaded qpic_t's texture (0: none) and its texture rectangle (u0, v0, u1, v1): a control's glyph drawn in the scene
// (vr_text3d.cpp's overlay texts; ctrlicons).
[[nodiscard]] Texture picTexture(const void* pic, glm::vec4& uv);

// The offscreen colour targets drawn into here (canvases, screens, boards) are gfx::RenderTarget (vr_glutil.hpp: made
// with ensure, RGBA8, linear filtering, clamped; with mipmaps for Shade::Screen's glow, rebuilt by end2D).
struct RenderTarget;

// Draws into `target` with the engine's 2D functions (the 2D pass's own blend and state), on a
// virtual screen of `virtualWidth` x `virtualHeight` covering it, until end2D() restores the 2D
// canvas, and rebuilds its mipmaps if it has them. What `target` held stays under what is drawn.
// `stream`: when the GPU draws it: QVK_WINDOW, after this frame's views, which show what it held before;
// QVK_BEFORE, before them. With a pass open already (a canvas asked for while something else is drawn)
// it is BEFORE whatever is said.
void begin2D(const RenderTarget& target, int virtualWidth, int virtualHeight, qvk_stream stream = QVK_WINDOW);
void end2D();

// The game directory changed (VR_OnGameDirChanged): Mod_ResetAll reuses the models' slots for other models, and the
// files are another game's; the gfx.wad pictures looked up by name (Draw_NewGame loaded them again).
void onGameDirChanged();

// A picture the 2D pass draws (a texture of the texture manager: nearest filtering, kept over game changes), its pixels
// replaced at will (Doom's screen on the wrist gadget: vr_doom.cpp).
struct Picture
{
    void*          texture{nullptr}; // gltexture_t
    unsigned char* pixels{nullptr};  // its source (the texture manager reloads it from there)
    int            width{0};
    int            height{0};
};
// Made when first needed (once: the size never changes); `name` a literal.
void ensurePicture(Picture& picture, int width, int height, const char* name);
// Its pixels replaced: width x height RGBA, rows top first.
void updatePicture(Picture& picture, const void* rgba);

// 2D drawing between begin2D() and end2D(), in virtual screen coordinates (y down).
namespace draw2D
{
void color(const glm::vec4& rgba); // tints what follows
void fill(float x, float y, float w, float h, const glm::vec3& rgb);
void pic(float x, float y, const char* wadName, float scale = 1.f);       // a gfx.wad picture
void text(float x, float y, float size, const char* text);                // the console font
void picture(const Picture& picture, float x, float y, float w, float h); // whole, stretched over the rectangle

// A dry run's signature (a canvas drawn again only when what it would draw changed: the flat-screen visor's panels):
// between beginSignature and endSignature the calls above draw nothing and fold what they would draw (and `sign`'s
// bytes: a caller's own drawing, such as Draw_SubPic's) into a hash.
void                             beginSignature();
[[nodiscard]] unsigned long long endSignature();
[[nodiscard]] bool               signing();
void                             sign(const void* bytes, za::SizeT size);
} // namespace draw2D

// The engine's 2D pass (menus, console, HUD) redirected into `canvas` (made for the size), cleared to transparent
// black, until endCanvas(). With `mipmaps` the canvas has a mipmap chain, rebuilt by endCanvas(), sampled trilinearly
// with anisotropy and, unless `lodBias` is 0, the canvases' own bias (qvk_sampler_settings: vr_menu_sharpen).
// `stream`: as begin2D's. QVK_BEFORE where this frame's eyes or the runtime's panel (copy) are to show it.
void beginCanvas(RenderTarget& canvas, int width, int height, bool mipmaps = false, float lodBias = 0.f, qvk_stream stream = QVK_WINDOW);
void endCanvas();

// Draws all of `target` into `image`, an image of the same size of the headset's runtime, in QVK_EYES: `target` as it
// is then, so what is to be seen was drawn in QVK_BEFORE or QVK_VIEWS, not in QVK_WINDOW, which the GPU runs later.
void copy(const RenderTarget& target, qvk_image image);

// RGBA8 colour textures: the mock backend's eye images (no data), or images such as the particle
// atlas (`rgba`, rows top first; linear filtering, clamped). `mipmaps`: with a full mipmap chain
// built from `rgba`, filtered trilinearly and anisotropically (the decals' atlas).
[[nodiscard]] Texture createTexture(int         width,
                                    int         height,
                                    const void* rgba    = nullptr,
                                    bool        mipmaps = false,
                                    const char* label   = nullptr); // label: its name (vr_vram_report)
// `image`, made by the caller, as a texture read with `sampler`: destroyTexture frees both.
[[nodiscard]] Texture adoptImage(qvk_image image, qvk_sampler sampler);
void                  destroyTexture(Texture texture);

} // namespace qvr::gfx
