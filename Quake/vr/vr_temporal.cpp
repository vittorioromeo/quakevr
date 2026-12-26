// Temporal anti-aliasing in the eyes (docs/vr-port/TEMPORAL.md, stages 2a and 2b).
//
// Motion vectors (uv one frame ago minus uv now, from unjittered view-projections):
// - the camera's: each pixel's point from the depth and the eye's inverse view-projection, projected by the eye's
//   view-projection one frame ago (the resolve's compute pass, below);
// - the models' and the moving brush models' own: their shading writes a motion output (the motion target, colour
//   attachment 1 of the eye's scene framebuffers, RGBA32F: xy the motion, z the fragment's depth, w the eye's stamp)
//   while VR_TemporalMotionWrites has it on. Alias models' vertex shader keeps each vertex's world position in a slot
//   of a buffer (two halves, by frame), so the previous frame's position is exactly what was drawn, whatever the vertex
//   path (smoothing, rebuilt swings, dents, the recoil's zero blend); brush models carry their previous matrix. The
//   hands, weapons and body are ordinary alias models in world space, and so is the eye's view-projection: a hand held
//   still in front of the eyes keeps its place in both frames, so head motion does not smear it. A motion texel is
//   used only where its stamp is this eye's and its depth the final depth (nothing opaque drawn over it later).
// - the reactive mask: OIT's stencil bit 2, and bit 4 for the VR particles and the heat haze (VR_TemporalReactive);
//   liquids' motion texels carry a flag (their animated warp): the resolve trusts the current frame more there.
//
// The resolve (VR_TemporalResolve, after the scene, before the water warp, the view blend, bloom and the tone curve):
// one compute pass per eye: the velocity of the nearest pixel of the 3x3 (Karis 2014), the history at uv + motion
// (Catmull-Rom), rejected off screen or where the previous frame's depth there is nearer than this pixel was expected
// (disocclusion), clipped to the 3x3's variance box in YCoCg (Salvi), blended in a reversible tone curve's space
// (Karis' luminance weighting). Then a fullscreen pass copies it into the scene with the optional sharpening
// (vr_taa_sharpen). The jitter (Halton 2,3, 8 phases, the same in both eyes) moves only the scene's projection: the
// layers submitted to the runtime keep the unjittered pose and field of view.
//
// Debug views (vr_temporal_debug): 1 the vectors, 2 the mask and the rejected pixels, 3 the reprojection test (the
// previous frame through the vectors); vr_temporal_error prints the reprojection's error.

#include "q_types.h"
#include "cvar_type.h"
#include "vr_gltexels.h"
#include "vr_glutil.hpp"
#include "vr_temporal.hpp"
#include "vr_dlss.hpp"
#include "vr_envmap.hpp"
#include "vr_hands.hpp"
#include "vr_seat_ctx.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "q_gl.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_flatplay.hpp"
#include "vr_profile.hpp"
#include "vr_spacewarp.hpp"
#include "vr_stereo.hpp"
#include "vr_testkit.hpp"
#include "vr_api_render.h"
#include "vr_api_fs.h"
#include "q_gltypes.h"

#include "SDL_video.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"


#ifndef GL_COMPUTE_SHADER
    #define GL_COMPUTE_SHADER 0x91B9
#endif
#ifndef GL_DEPTH_STENCIL_TEXTURE_MODE
    #define GL_DEPTH_STENCIL_TEXTURE_MODE 0x90EA
#endif
#ifndef GL_STENCIL_INDEX
    #define GL_STENCIL_INDEX 0x1901
#endif

namespace qvr::temporal
{
namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// Shaders

constexpr const char* resolveCs = R"(#version 430
layout(local_size_x = 16, local_size_y = 16) in;
layout(binding = 0) uniform sampler2D SceneColor;
layout(binding = 1) uniform sampler2D SceneDepth;
layout(binding = 2) uniform sampler2D Motion;    // xy the motion, z the depth it was written at, w the stamp (+ 0.5: a liquid)
layout(binding = 3) uniform sampler2D Mask;      // the reactive mask (stencil bits 2, 4)
layout(binding = 4) uniform sampler2D History;   // the previous frame's result (linear filtered)
layout(binding = 5) uniform sampler2D PrevDepth; // the previous frame's distances along the view
layout(binding = 0, rgba16f) uniform writeonly image2D HistoryOut;
layout(binding = 1, r32f) uniform writeonly image2D DepthOut;
layout(binding = 2, rgba16f) uniform writeonly image2D Display;
layout(std430, binding = 15) buffer StatsBuffer { uint Stats[]; };
layout(location = 0) uniform mat4 InvViewProj; // this frame's, unjittered
layout(location = 1) uniform mat4 PrevViewProj; // the previous frame's, unjittered
layout(location = 2) uniform vec4 Jitter; // xy the jitter in uv, z the stamp, w 1: reversed Z (the depth is clip z)
layout(location = 3) uniform vec4 Params; // x the current frame's weight, y the clip's gamma, z the reactive pixels' weight, w 1: no history
layout(location = 4) uniform int Mode; // 0 TAA, 1 vectors, 2 mask, 3 reprojection test
layout(location = 5) uniform int Eye;
layout(location = 6) uniform vec2 ViewSize; // the view's drawn size: the textures' bottom left part (all of them but under
                                            // dynamic resolution, whose eye targets are allocated at its ceiling)
shared uint sErr, sIdent, sCount;

bool Reversed() { return Jitter.w > 0.5; }
bool Hidden(float d) { return Reversed() ? d >= 1.0 : d <= 0.0; } // the lenses' hidden area, at the near plane
bool Nearer(float a, float b) { return Reversed() ? a > b : a < b; }
float MaxOf(vec3 c) { return max(c.r, max(c.g, c.b)); }
vec3 Tonemap(vec3 c) { return c / (1.0 + MaxOf(c)); } // reversible (Karis)
vec3 Untonemap(vec3 c) { return c / max(1.0 - MaxOf(c), 1e-4); }
float Luma(vec3 c) { return dot(c, vec3(0.25, 0.5, 0.25)); }
vec3 ToYCoCg(vec3 c) { return vec3(dot(c, vec3(0.25, 0.5, 0.25)), dot(c, vec3(0.5, 0.0, -0.5)), dot(c, vec3(-0.25, 0.5, -0.25))); }
vec3 FromYCoCg(vec3 c) { return vec3(c.x + c.y - c.z, c.x + c.z, c.x - c.y - c.z); }

// Pixel q's motion (uv one frame ago minus uv now) at depth d; obj 0 the camera's, 1 its own, 2 a liquid's; w its
// distance along the view now, pw the distance expected one frame ago.
vec2 MotionAt(ivec2 q, float d, vec2 texel, out float obj, out float w, out float pw)
{
    vec2 uv = (vec2(q) + 0.5) * texel - Jitter.xy;
    vec4 h = InvViewProj * vec4(uv * 2.0 - 1.0, Reversed() ? d : d * 2.0 - 1.0, 1.0);
    w = 1.0 / h.w;
    vec4 c = PrevViewProj * vec4(h.xyz / h.w, 1.0);
    pw = c.w;
    vec2 mv = c.xy / c.w * 0.5 + 0.5 - uv;
    obj = 0.0;
    vec4 m = texelFetch(Motion, q, 0);
    if (abs(floor(m.w) - Jitter.z) < 0.5 && abs(m.z - d) <= max(abs(d) * 2e-5, 1.5e-7))
    {
        mv = m.xy;
        obj = fract(m.w) > 0.25 ? 2.0 : 1.0;
        pw = w;
    }
    return mv;
}

// The history at uv over the view (`size` its drawn part), its taps kept on the part's texels (as clamp-to-edge kept the
// whole texture's when they were one).
vec4 HistoryAt(vec2 tuv, vec2 lo, vec2 hi) { return textureLod(History, clamp(tuv, lo, hi), 0.0); }

vec4 SampleCatmullRom(vec2 uv, vec2 size)
{
    vec2 tsize = vec2(textureSize(History, 0));
    vec2 lo = 0.5 / tsize, hi = (size - 0.5) / tsize;
    vec2 pos = uv * size;
    vec2 t1 = floor(pos - 0.5) + 0.5;
    vec2 f = pos - t1;
    vec2 w0 = f * (-0.5 + f * (1.0 - 0.5 * f));
    vec2 w1 = 1.0 + f * f * (-2.5 + 1.5 * f);
    vec2 w2 = f * (0.5 + f * (2.0 - 1.5 * f));
    vec2 w3 = f * f * (-0.5 + 0.5 * f);
    vec2 w12 = w1 + w2;
    vec2 t0 = (t1 - 1.0) / tsize, t3 = (t1 + 2.0) / tsize, t12 = (t1 + w2 / w12) / tsize;
    vec4 r = HistoryAt(vec2(t12.x, t0.y), lo, hi) * (w12.x * w0.y);
    r += HistoryAt(vec2(t0.x, t12.y), lo, hi) * (w0.x * w12.y);
    r += HistoryAt(t12, lo, hi) * (w12.x * w12.y);
    r += HistoryAt(vec2(t3.x, t12.y), lo, hi) * (w3.x * w12.y);
    r += HistoryAt(vec2(t12.x, t3.y), lo, hi) * (w12.x * w3.y);
    float total = w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y;
    return max(r / total, vec4(0.0));
}

// q clipped towards the box's centre (Playdead's INSIDE)
vec3 ClipAABB(vec3 lo, vec3 hi, vec3 q)
{
    vec3 c = 0.5 * (hi + lo), e = 0.5 * (hi - lo) + 1e-5;
    vec3 v = q - c;
    vec3 a = abs(v / e);
    float m = max(a.x, max(a.y, a.z));
    return m > 1.0 ? c + v / m : q;
}

void Resolve(ivec2 p, ivec2 size, vec2 texel)
{
    vec4 cur = texelFetch(SceneColor, p, 0);
    float d = texelFetch(SceneDepth, p, 0).r;
    if (Hidden(d))
    {
        imageStore(HistoryOut, p, vec4(0.0, 0.0, 0.0, cur.a));
        imageStore(DepthOut, p, vec4(0.0));
        if (Mode != 0)
            imageStore(Display, p, cur);
        return;
    }

    // The 3x3: the colours' moments (tone mapped, YCoCg) and the nearest pixel; the centre's from cur and d (read
    // above: not again in the loop; it is never nearer than itself)
    vec3 c0 = ToYCoCg(Tonemap(cur.rgb));
    vec3 m1 = c0, m2 = c0 * c0;
    ivec2 nearest = p;
    float nd = d;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++)
        {
            if (x == 0 && y == 0)
                continue;
            ivec2 q = clamp(p + ivec2(x, y), ivec2(0), size - 1);
            vec3 c = ToYCoCg(Tonemap(texelFetch(SceneColor, q, 0).rgb));
            m1 += c;
            m2 += c * c;
            float qd = texelFetch(SceneDepth, q, 0).r;
            if (!Hidden(qd) && Nearer(qd, nd))
            {
                nd = qd;
                nearest = q;
            }
        }

    float obj, w, pw, nobj, nw, npw;
    vec2 mv = MotionAt(p, d, texel, obj, w, pw);
    vec2 dmv = nearest == p ? mv : MotionAt(nearest, nd, texel, nobj, nw, npw);
    vec2 uv = (vec2(p) + 0.5) * texel;
    vec2 huv = uv + dmv; // the history's (the nearest pixel's motion: silhouettes carry theirs)
    vec2 ouv = uv + mv;  // this pixel's own
    bool rejected = Params.w > 0.5 || any(lessThan(ouv, vec2(0.0))) || any(greaterThan(ouv, vec2(1.0)));
    if (!rejected) // the surface not in view there one frame ago: the previous depth (the farthest of the 2x2) nearer
    {
        // (the 2x2 from b, each clamped to the drawn part as clamp-to-edge clamped the whole texture's when they were one;
        // only the largest matters, not the order)
        ivec2 b = ivec2(floor(ouv * vec2(size) - 0.5));
        ivec2 b0 = clamp(b, ivec2(0), size - 1), b1 = clamp(b + 1, ivec2(0), size - 1);
        vec4 q4 = vec4(texelFetch(PrevDepth, b0, 0).r, texelFetch(PrevDepth, ivec2(b1.x, b0.y), 0).r,
                       texelFetch(PrevDepth, ivec2(b0.x, b1.y), 0).r, texelFetch(PrevDepth, b1, 0).r);
        float far = max(max(q4.x, q4.y), max(max(q4.z, q4.w), 0.0));
        rejected = far < pw * (obj > 0.5 ? 0.9 : 0.97) - 1.0;
    }
    float mask = texelFetch(Mask, p, 0).r;
    float reactive = max(mask, obj > 1.5 ? 0.5 : 0.0);

    if (Mode == 0)
    {
        vec3 now = Tonemap(cur.rgb);
        vec3 hist = Tonemap(SampleCatmullRom(huv, vec2(size)).rgb);
        vec3 mean = m1 / 9.0;
        vec3 sigma = sqrt(max(m2 / 9.0 - mean * mean, vec3(0.0)));
        hist = FromYCoCg(ClipAABB(mean - Params.y * sigma, mean + Params.y * sigma, ToYCoCg(hist)));
        float a = rejected ? 1.0 : max(Params.x, Params.z * reactive);
        vec3 res = Untonemap(clamp(mix(hist, now, a), vec3(0.0), vec3(0.9999)));
        if (any(isnan(res)) || any(isinf(res)))
            res = cur.rgb;
        imageStore(HistoryOut, p, vec4(res, cur.a));
    }
    else
    {
        imageStore(HistoryOut, p, cur); // the frame as it is: the reprojection test's next previous frame
        vec4 show = cur;
        float grey = Luma(Tonemap(cur.rgb)) * 0.5;
        if (Mode == 1) // red/green: x/y motion (0.05 per pixel), blue: a model's own, half blue: a liquid's
        {
            vec2 px = mv * vec2(size);
            show = vec4(clamp(vec3(0.5 + px.x * 0.05, 0.5 + px.y * 0.05, obj > 1.5 ? 0.5 : obj), 0.0, 1.0), 1.0);
        }
        else if (Mode == 2) // red: reactive (translucency, particles), green: rejected (disoccluded), blue: liquid
            show = vec4(max(vec3(mask, rejected ? 1.0 : 0.0, obj > 1.5 ? 1.0 : 0.0), vec3(grey)), 1.0);
        else if (Mode == 3) // the previous frame through the vectors (rejected pixels tinted red)
        {
            vec2 tsize = vec2(textureSize(History, 0));
            vec4 prev = HistoryAt(ouv * vec2(size) / tsize, 0.5 / tsize, (vec2(size) - 0.5) / tsize);
            show = rejected ? mix(prev, vec4(1.0, 0.0, 0.0, 1.0), 0.35) : prev;
            if (!rejected && reactive == 0.0)
            {
                float e = abs(Luma(Tonemap(prev.rgb)) - Luma(Tonemap(cur.rgb)));
                float s = abs(Luma(Tonemap(texelFetch(History, p, 0).rgb)) - Luma(Tonemap(cur.rgb)));
                atomicAdd(sErr, uint(e * 1020.0 + 0.5)); // (0-255, times 4)
                atomicAdd(sIdent, uint(s * 1020.0 + 0.5));
                atomicAdd(sCount, 1u);
            }
        }
        imageStore(Display, p, show);
    }
    imageStore(DepthOut, p, vec4(w));
}

void main()
{
    ivec2 p = ivec2(gl_GlobalInvocationID.xy);
    ivec2 size = ivec2(ViewSize); // the view's size (the scene textures can be larger: its corner is the view; the history too, the eyes' under dynamic resolution)
    if (gl_LocalInvocationIndex == 0u)
    {
        sErr = 0u;
        sIdent = 0u;
        sCount = 0u;
    }
    barrier();
    if (all(lessThan(p, size)))
        Resolve(p, size, 1.0 / vec2(size));
    barrier();
    if (gl_LocalInvocationIndex == 0u && sCount > 0u)
    {
        atomicAdd(Stats[Eye * 4 + 0], sErr);
        atomicAdd(Stats[Eye * 4 + 1], sIdent);
        atomicAdd(Stats[Eye * 4 + 2], sCount);
    }
}
)";

// The reactive mask from the stencil (the depth/stencil texture read as its stencil).
constexpr const char* maskCs = R"(#version 430
layout(local_size_x = 16, local_size_y = 16) in;
layout(binding = 0) uniform usampler2D Stencil;
#ifdef GL_ES
layout(binding = 3, rgba8) uniform writeonly highp image2D MaskOut; // (ES 3.1 has no r8 images: VR_GLESImageFormat)
#else
layout(binding = 3, r8) uniform writeonly image2D MaskOut;
#endif
void main()
{
    ivec2 p = ivec2(gl_GlobalInvocationID.xy);
    if (any(greaterThanEqual(p, imageSize(MaskOut))))
        return;
    uint s = texelFetch(Stencil, p, 0).r;
    imageStore(MaskOut, p, vec4((s & 6u) != 0u ? 1.0 : 0.0));
}
)";

constexpr const char* applyVs = gfx::fullscreenTriangleVs;

// The result into the scene, sharpened (vr_taa_sharpen): an unsharp mask of the cross, limited to its range (no halos).
constexpr const char* applyFs = R"(#version 430
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform float Sharpen;
layout(location = 1) uniform vec2 Last; // the view's last pixel (Src can be larger: dynamic resolution's ceiling)
out vec4 result;
void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    ivec2 last = ivec2(Last);
    vec4 c = texelFetch(Src, p, 0);
    result = c;
    if (Sharpen > 0.0)
    {
        vec3 n = texelFetch(Src, min(p + ivec2(0, 1), last), 0).rgb, s = texelFetch(Src, max(p - ivec2(0, 1), ivec2(0)), 0).rgb;
        vec3 e = texelFetch(Src, min(p + ivec2(1, 0), last), 0).rgb, w = texelFetch(Src, max(p - ivec2(1, 0), ivec2(0)), 0).rgb;
        vec3 lo = min(c.rgb, min(min(n, s), min(e, w))), hi = max(c.rgb, max(max(n, s), max(e, w)));
        result.rgb = clamp(c.rgb + (4.0 * c.rgb - n - s - e - w) * (0.25 * Sharpen), lo, hi);
    }
}
)";

// ---------------------------------------------------------------------------------------------------------------------
// State

// An entity's previous frame: an alias model's vertex slots, a brush model's matrix.
struct Slot
{
    const entity_t* ent{nullptr};
    int seat{0}; // the splitscreen seat whose view drew it (each tile's motion its own, even from an entity shared)
    const qmodel_t* model{nullptr};
    long            frame{-1};
    int             verts{0};
    int             base{-1};     // this frame's slot (vertices), in this frame's half
    int             prevBase{-1}; // the previous frame's, in the other half (-1 none)
    float           mat[12]{};    // a brush model's matrix this frame (transposed 4x3, as its instance)
    float           prev[12]{};
};

constexpr int slotTableSize = 4096; // a power of two
constexpr int vertsPerHalf  = 1 << 20;
// EyeState's index for flat-screen play's window view (vr_flat_taa), after the two eyes; splitscreen: flatView + the
// seat, each tile its own history (splitdlss)
constexpr int flatView   = 2;
constexpr int flatViews  = MAX_SPLITSEATS;
constexpr int statsViews = flatView + flatViews; // the views' error sums in the stats buffer (4 uints each)

struct EyeState
{
    GLuint history[2]{0, 0};              // RGBA16F, ping-pong
    GLuint depth[2]{0, 0};                // R32F, the distances along the view
    int    histWidth{0}, histHeight{0};   // their size (the eyes': the allocated; a flat view's: its drawn size)
    int    drawnWidth{0}, drawnHeight{0}; // the part drawn last time (another: the history anew)
    unsigned resolves{0}; // the TAA's or DLSS's resolves of this view, and those with no history (vr_split_upscale_test)
    unsigned resets{0};
    int      cur{0};
    bool     valid{false};   // history[cur ^ 1] holds the previous frame
    long     frame{-1};      // the frame it was last resolved
    float    viewProj[16]{}; // this frame's, unjittered
    float    proj[16]{};     // ... its projection alone (frame generation's camera)
    float    prevViewProj[16]{};
    bool     havePrev{false};
    vec3_t   origin{}, angles{}, prevOrigin{}, prevAngles{};
    float    nearUnits{0.f}, farUnits{0.f}; // this frame's projection's planes (SpaceWarp's depth)
};

struct TemporalState
{
    bool frameActive{false}; // the eyes (or the flat window's view) collect this frame
    bool flat{false};        // this frame's view is flat-screen play's window (VR_FlatRenderView), not the eyes
    bool eyeActive{false};   // between beginEye and endEye, collecting
    bool resolvedEye{false};
    int  eye{0};
    int  flatEye{flatView}; // the flat view being drawn: flatView + its splitscreen seat
    unsigned viewsBegun{0}; // this frame's views begun so far (a bit an EyeState): one begun again starts the next frame
    long     frameIndex{0};   // the screen's frames (the eyes', the window's, or all splitscreen tiles' at once)
    unsigned flatResolves{0}; // the flat window's TAA resolves (flatTaaResolves)
    int      width{0}, height{0};
    float    jitter[2]{}; // this frame's, in pixels
    float    stamp{0.f};
    GLuint   sceneFbo{0}, compositeFbo{0}; // the eye targets' framebuffers, with the motion target attached
    GLuint   attachedScene{0}, attachedComposite{0}, attachedTex{0};
    // The eye targets' generation (stereo::eyeTargetsGeneration) the attachment was made for: a remade set (a dynres step,
    // a Render Scale change) may be given back the same framebuffer and texture names, which alone looked unchanged.
    unsigned attachedGeneration{0};
    GLuint   motionTex{0}; // RGBA32F, the eye size (shared by the eyes); RGBA16F for SpaceWarp alone (motionHalf)
    // SpaceWarp alone (no TAA, no debug view): the motion target in half floats. OpenGL ES blends no 32-bit float
    // target without EXT_float_blend, and the engine's opaque draws keep GL_BLEND on (ONE, ZERO); half the bandwidth
    // on the Quest's tiler. Its stamps stay within 1..1000.5 (exact in a half) and its depth test is looser.
    bool     motionHalf{false};
    GLuint   maskTex{0};    // R8
    GLuint   displayTex{0}; // RGBA16F: the debug views
    int      texWidth{0}, texHeight{0};
    EyeState eyes[statsViews]; // the left eye, the right, the flat window's view (flatView; splitscreen: one a seat)
    GLuint   posBuffer{0};     // the alias models' vertices, two halves
    int      posUsed{0};
    GLuint   statsBuffer{0};
    GLuint   zeroUbo{0};
    GLuint   resolveProgram{0}, maskProgram{0}, applyProgram{0};
    bool     failed{false};
    bool     taaWas{false};
    int      debugWas{0};
    const qmodel_t*  worldmodel{nullptr};
    za::Vector<Slot> slots;
    bool             writes{false};
};
TemporalState temporalState;

struct TemporalBlock // std140: QVR_TEMPORAL_BLOCK (vr_glsl.h)
{
    float prevViewProj[16];
    float jitter[4]; // xy the jitter in uv, z the stamp, w 1 while motion vectors are written
    float size[4];   // xy 1 / the eye's size
};

using GetFbAttachmentFn           = void(APIENTRY*)(GLenum, GLenum, GLenum, GLint*);
GetFbAttachmentFn getFbAttachment = nullptr; // (vr_temporal_attachcheck's)
testkit::Tally    attachTally;               // vr_temporal_attachcheck's checks

// ---------------------------------------------------------------------------------------------------------------------
// Helpers

} // namespace

void mul4(const float* a, const float* b, float* out) // out = a * b, column-major (MatrixMultiply's)
{
    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r < 4; r++)
        {
            out[c * 4 + r] = a[0 * 4 + r] * b[c * 4 + 0] + a[1 * 4 + r] * b[c * 4 + 1] + a[2 * 4 + r] * b[c * 4 + 2] +
                             a[3 * 4 + r] * b[c * 4 + 3];
        }
    }
}

bool invert4(const float* m, float* out)
{
    float inv[16];
    inv[0]  = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] +
              m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4]  = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] -
              m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8]  = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] +
              m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] -
              m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1]  = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] -
              m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5]  = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] +
              m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9]  = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] -
              m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] +
              m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2]  = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] +
              m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6]  = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] -
              m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] +
              m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] -
              m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3]  = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] -
              m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7]  = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] +
              m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] -
              m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] -
              m[8] * m[2] * m[5];
    const double det = static_cast<double>(m[0]) * inv[0] + static_cast<double>(m[1]) * inv[4] +
                       static_cast<double>(m[2]) * inv[8] + static_cast<double>(m[3]) * inv[12];
    if (det == 0.0)
    {
        return false;
    }
    const float r = static_cast<float>(1.0 / det);
    for (int i = 0; i < 16; i++)
    {
        out[i] = inv[i] * r;
    }
    return true;
}

namespace
{

[[nodiscard]] float halton(int index, int base)
{
    float f = 1.f, r = 0.f;
    while (index > 0)
    {
        f /= static_cast<float>(base);
        r += f * static_cast<float>(index % base);
        index /= base;
    }
    return r;
}

[[nodiscard]] bool taaOn()
{
    // (flat DLSS takes the TAA's jitter and inputs, and resolves in its place: vr_dlss.cpp)
    return (temporalState.flat ? vr_flat_taa.value != 0.f || dlss::active() : vr_taa.value != 0.f) &&
           vr_temporal_debug.value == 0.f;
}

// Collecting the view being drawn: the eye's (not the spectator camera's), or the flat window's; never a teleporter's
// offscreen view drawn for it (VR_PortalDrawing: no jitter, no motion, no resolve into the view's history).
[[nodiscard]] bool collecting()
{
    if (!temporalState.eyeActive || VR_PortalDrawing())
    {
        return false;
    }
    return temporalState.flat ? !stereo::isRenderingEye() : stereo::isRenderingEye() && !stereo::isSpectator();
}

[[nodiscard]] GLuint compile(GLenum type, const char* source, const char* name)
{
    const GLuint shader = GL_CreateShaderFunc(type);
    VR_GLShaderSource(shader, 1, &source); // (-glescompat: as ES 3.2 GLSL)
    GL_CompileShaderFunc(shader);
    if (!gfx::compiled(shader, name))
    {
        GL_DeleteShaderFunc(shader);
        return 0;
    }
    return shader;
}

[[nodiscard]] GLuint program(const char* vs, GLenum type, const char* source, const char* name)
{
    const GLuint v = vs ? compile(GL_VERTEX_SHADER, vs, name) : 0;
    const GLuint s = compile(type, source, name);
    if (!s || (vs && !v))
    {
        // (the stage that compiled not leaked: upscale::buildProgram's way)
        if (v)
        {
            GL_DeleteShaderFunc(v);
        }
        if (s)
        {
            GL_DeleteShaderFunc(s);
        }
        return 0;
    }
    return gfx::linkProgram(v, s, name);
}

[[nodiscard]] bool ensurePrograms()
{
    if (temporalState.failed)
    {
        return false;
    }
    if (!temporalState.resolveProgram)
    {
        temporalState.resolveProgram = program(nullptr, GL_COMPUTE_SHADER, resolveCs, "vr taa resolve");
        temporalState.maskProgram    = program(nullptr, GL_COMPUTE_SHADER, maskCs, "vr taa mask");
        temporalState.applyProgram   = program(applyVs, GL_FRAGMENT_SHADER, applyFs, "vr taa apply");
        temporalState.failed = !temporalState.resolveProgram || !temporalState.maskProgram || !temporalState.applyProgram;
        for (GLuint* p : {&temporalState.resolveProgram, &temporalState.maskProgram, &temporalState.applyProgram})
        {
            gfx::ownDeferred(*p, &temporalState.failed);
        }
    }
    return !temporalState.failed;
}

GLuint makeTexture(GLenum format, int width, int height, GLint filter, const char* label)
{
    GLuint tex = 0;
    glGenTextures(1, &tex);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, tex);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, format, width, height);
    GL_ObjectLabelFunc(GL_TEXTURE, tex, -1, label); // (vr_vram_report)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
    return tex;
}

void deleteTexture(GLuint& tex)
{
    if (tex)
    {
        GL_DeleteNativeTexture(tex);
        tex = 0;
    }
}

void releaseHistory(EyeState& e)
{
    for (int i = 0; i < 2; i++)
    {
        deleteTexture(e.history[i]);
        deleteTexture(e.depth[i]);
    }
    e.histWidth = e.histHeight = 0;
    e.valid                    = false;
}

// A view's history at width x height (made again at another size: anew).
void ensureHistory(EyeState& e, int width, int height)
{
    if (e.history[0] && e.histWidth == width && e.histHeight == height)
    {
        return;
    }
    releaseHistory(e);
    for (int i = 0; i < 2; i++)
    {
        e.history[i] = makeTexture(GL_RGBA16F, width, height, GL_LINEAR, "taa history");
        e.depth[i]   = makeTexture(GL_R32F, width, height, GL_NEAREST, "taa history depth");
    }
    e.histWidth  = width;
    e.histHeight = height;
}

// The views' shared targets (motion, mask, debug view) at width x height; `history`: TAA's (else SpaceWarp's alone: the
// motion target in half floats, no history). The views' histories: ensureHistory.
void ensureTextures(int width, int height, bool history)
{
    if (temporalState.motionTex && temporalState.texWidth == width && temporalState.texHeight == height &&
        (temporalState.maskTex || !history) && temporalState.motionHalf == !history)
    {
        return;
    }
    temporalState.attachedTex = 0; // (the new motion target may be given the old one's name: attached again, not taken as attached)
    deleteTexture(temporalState.motionTex);
    deleteTexture(temporalState.maskTex);
    deleteTexture(temporalState.displayTex);
    for (EyeState& e : temporalState.eyes)
    {
        releaseHistory(e);
    }
    temporalState.motionHalf = !history;
    temporalState.motionTex  = makeTexture(history ? GL_RGBA32F : GL_RGBA16F, width, height, GL_NEAREST, "taa motion");
    // (SpaceWarp alone: the motion target, none of TAA's eye-sized history; made with TAA's first frame)
    if (history)
    {
        temporalState.maskTex = makeTexture(VR_GLESImageFormat(GL_R8), width, height, GL_NEAREST, "taa reactive mask");
        temporalState.displayTex = makeTexture(GL_RGBA16F, width, height, GL_NEAREST, "taa debug view");
    }
    {
        const float none[4] = {0.f, 0.f, 0.f, -1.f}; // (no stale stamp can match)
        gfx::clearTexture(temporalState.motionTex, none);
    }
    temporalState.texWidth  = width;
    temporalState.texHeight = height;
}

void ensureBuffers()
{
    if (!temporalState.posBuffer)
    {
        GL_GenBuffersFunc(1, &temporalState.posBuffer);
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, temporalState.posBuffer);
        GL_BufferDataFunc(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(2) * vertsPerHalf * 16, nullptr, GL_DYNAMIC_DRAW);
        GL_ObjectLabelFunc(GL_BUFFER, temporalState.posBuffer, -1, "taa model positions");
        GL_GenBuffersFunc(1, &temporalState.statsBuffer);
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, temporalState.statsBuffer);
        const za::U32 zero[statsViews * 4] = {};
        GL_BufferDataFunc(GL_SHADER_STORAGE_BUFFER, sizeof(zero), zero, GL_DYNAMIC_READ);
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }
}

void bindZeroBlock()
{
    if (!temporalState.zeroUbo)
    {
        const TemporalBlock zero{};
        GL_GenBuffersFunc(1, &temporalState.zeroUbo);
        GL_BindBuffer(GL_UNIFORM_BUFFER, temporalState.zeroUbo);
        GL_ObjectLabelFunc(GL_BUFFER, temporalState.zeroUbo, -1, "taa zero ubo");
        GL_BufferDataFunc(GL_UNIFORM_BUFFER, sizeof(zero), &zero, GL_STATIC_DRAW);
        GL_BindBuffer(GL_UNIFORM_BUFFER, 0);
    }
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 7, temporalState.zeroUbo, 0, sizeof(TemporalBlock));
}

// The motion target as colour attachment 1 of the eye targets' framebuffers (none: detached).
void temporalAttach(GLuint tex)
{
    // (the flat window's targets: windowSamples forgets the attachment when they are made anew; the eyes': their generation)
    const unsigned generation = temporalState.flat ? 0u : stereo::eyeTargetsGeneration();
    const bool     sameSet    = temporalState.attachedGeneration == generation;
    if (sameSet && temporalState.attachedScene == temporalState.sceneFbo &&
        temporalState.attachedComposite == temporalState.compositeFbo && temporalState.attachedTex == tex)
    {
        return;
    }
    const GLuint bound = GL_BoundDrawFramebuffer();
    const auto   set   = [](GLuint fbo, GLuint t)
    {
        if (fbo)
        {
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
            GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, t, 0);
        }
    };
    // The old framebuffers detached only while they are the same set's: remade, their names may be another set's by now.
    if (sameSet && temporalState.attachedTex &&
        (temporalState.attachedScene != temporalState.sceneFbo ||
         temporalState.attachedComposite != temporalState.compositeFbo))
    {
        set(temporalState.attachedScene, 0);
        set(temporalState.attachedComposite, 0);
    }
    set(temporalState.sceneFbo, tex);
    set(temporalState.compositeFbo, tex);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
    temporalState.attachedScene      = temporalState.sceneFbo;
    temporalState.attachedComposite  = temporalState.compositeFbo;
    temporalState.attachedTex        = tex;
    temporalState.attachedGeneration = generation;
}

// The entity's slot this frame (shifting the last frame's into prev); nullptr if the table is full.
Slot* slotFor(const entity_t* e)
{
    if (temporalState.slots.size() != slotTableSize)
    {
        temporalState.slots.resize(slotTableSize);
    }
    const int          seat = temporalState.flat ? temporalState.flatEye - flatView : 0;
    const za::UIntPtrT key  = reinterpret_cast<za::UIntPtrT>(e);
    int   i = static_cast<int>((((key >> 4) + static_cast<za::UIntPtrT>(seat)) * 2654435761u) & (slotTableSize - 1));
    Slot* reuse = nullptr;
    for (int n = 0; n < slotTableSize; n++, i = (i + 1) & (slotTableSize - 1))
    {
        Slot& s = temporalState.slots[static_cast<za::SizeT>(i)];
        if (s.ent == e && s.seat == seat)
        {
            return &s;
        }
        if (!s.ent)
        {
            break;
        }
        if (!reuse && s.frame < temporalState.frameIndex - 1)
        {
            reuse = &s;
        }
    }
    if (!reuse)
    {
        reuse = &temporalState.slots[static_cast<za::SizeT>(i)];
        if (reuse->ent)
        {
            return nullptr;
        }
    }
    *reuse      = Slot{};
    reuse->ent  = e;
    reuse->seat = seat;
    return reuse;
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

bool wanted()
{
    return (vr_taa.value != 0.f || vr_temporal_debug.value != 0.f || spacewarp::frameOn()) && vr_stereo_single.value == 0.f;
}

float eyeFsaa(float fsaa)
{
    return wanted() ? 0.f : fsaa;
}

bool flatWanted()
{
    // (splitscreen: each seat's tile its own history, splitdlss; mixedseats: the eyes have theirs, the desk view none yet)
    return (vr_flat_taa.value != 0.f || dlss::active()) && flatplay::active() && flatViewsCollect();
}

bool flatViewsCollect()
{
    return SCR_ViewsDrawn() <= 1 || CL_SeatDesk() <= 0;
}

int windowSamples(int samples)
{
    if (temporalState.flat) // the window's targets made anew: the motion target attached to the new scene framebuffer next frame
    {
        temporalState.attachedScene = temporalState.attachedComposite = temporalState.attachedTex = 0;
    }
    return msaaOffReason(false) ? 1 : samples;
}

const char* msaaOffReason(bool vr)
{
    constexpr const char* taa = "Off while Temporal Antialiasing (TAA) is on: TAA smooths the edges in its place.";
    if (vr)
    {
        return vr_taa.value != 0.f && vr_stereo_single.value == 0.f ? taa : nullptr; // (wanted(): single-pass keeps MSAA)
    }
    if (!flatplay::flagGiven())
    {
        return nullptr;
    }
    // (DLSS only when it can run (the cheap checks: the targets are made before NGX starts): else Upscaling DLSS acts
    // as FSR and MSAA stays)
    if (dlss::chosen(false))
    {
        return "Off while Upscaling is DLSS: DLSS smooths the edges in its place.";
    }
    return vr_flat_taa.value != 0.f ? taa : nullptr;
}

unsigned flatTaaResolves()
{
    return temporalState.flatResolves;
}

FlatViewStats flatViewStats(int seat)
{
    if (seat < 0 || seat >= flatViews)
    {
        return {};
    }
    const EyeState& e = temporalState.eyes[flatView + seat];
    return {e.resolves, e.resets, e.drawnWidth, e.drawnHeight};
}

namespace
{

// The frame's views (the eyes, or the flat window's; splitscreen: each seat's tile, `seat`): the targets, the jitter,
// the models' positions. `flat` the window. `width` x `height` the part of the view drawn, the shared textures made for
// allocatedWidth x allocatedHeight (the eyes' under dynamic resolution: its ceiling, as their targets; splitscreen's
// tiles: the window's scene; the same otherwise). A view begun twice: the next frame (the tiles share one: the same
// jitter, the models' positions kept apart by seat).
void begin(unsigned sceneFbo,
           unsigned compositeFbo,
           int      width,
           int      height,
           int      allocatedWidth,
           int      allocatedHeight,
           int      samples,
           bool     flat,
           int      seat = 0)
{
    const int      first    = flat ? flatView + za::clamp(seat, 0, flatViews - 1) : 0;
    const unsigned bit      = 1u << first;
    const bool     newFrame = !temporalState.viewsBegun || (temporalState.viewsBegun & bit) != 0;
    if (newFrame)
    {
        temporalState.frameIndex++;
        temporalState.viewsBegun = 0;
    }
    temporalState.viewsBegun |= bit;
    temporalState.flatEye      = flat ? first : flatView;
    temporalState.sceneFbo     = sceneFbo;
    temporalState.compositeFbo = compositeFbo;
    temporalState.flat         = flat;
    const bool want = (flat ? flatWanted() : wanted()) && samples <= 1 && width > 0 && height > 0 && ensurePrograms();
    if (!want)
    {
        if (temporalState.frameActive || temporalState.attachedTex)
        {
            temporalAttach(0);
        }
        temporalState.frameActive = false;
        return;
    }
    if (cl.worldmodel != temporalState.worldmodel) // a new map: no entity's previous frame, no history
    {
        temporalState.worldmodel = cl.worldmodel;
        temporalState.slots.clear();
        for (EyeState& e : temporalState.eyes)
        {
            e.valid    = false;
            e.havePrev = false;
        }
    }
    const bool taa = taaOn();
    if (taa != temporalState.taaWas || static_cast<int>(vr_temporal_debug.value) != temporalState.debugWas)
    {
        for (EyeState& e : temporalState.eyes)
        {
            e.valid = false;
        }
        temporalState.taaWas   = taa;
        temporalState.debugWas = static_cast<int>(vr_temporal_debug.value);
    }
    const bool history = taa || vr_temporal_debug.value != 0.f;
    ensureTextures(allocatedWidth, allocatedHeight, history);
    ensureBuffers();
    temporalAttach(temporalState.motionTex);
    for (int v = first; v < (flat ? first + 1 : flatView); v++)
    {
        EyeState& e = temporalState.eyes[v];
        if (history) // (the eyes' at the allocated size, as their targets; a flat view's at its own: a tile's)
        {
            ensureHistory(e, flat ? width : allocatedWidth, flat ? height : allocatedHeight);
        }
        if (width != e.drawnWidth || height != e.drawnHeight)
        {
            // Another size drawn (a dynres step: its textures are not made again, as they were with the eye targets at
            // each step): no history, as then (the previous frame's is another size's).
            e.valid = false;
        }
        e.drawnWidth  = width;
        e.drawnHeight = height;
    }
    temporalState.width       = width;
    temporalState.height      = height;
    temporalState.frameActive = true;

    // Halton (2, 3), 8 phases, centred: the same offset in both eyes (TEMPORAL.md 6); only with TAA resolving
    // (flat DLSS: 8 x (display/render)^2 phases, NVIDIA's guidance: every render pixel's spread over the output's)
    const int phases        = flat && dlss::active() ? dlss::jitterPhases() : 8;
    const int phase         = static_cast<int>(temporalState.frameIndex % phases) + 1;
    temporalState.jitter[0] = taa ? halton(phase, 2) - 0.5f : 0.f;
    temporalState.jitter[1] = taa ? halton(phase, 3) - 0.5f : 0.f;

    // The models' positions: this frame's half written, the other read; last frame's writes visible (the tiles of one
    // frame: one after another in this frame's half)
    // (few storage blocks: read as a texture, vr_gltexels.cpp)
    GL_MemoryBarrierFunc(GL_SHADER_STORAGE_BARRIER_BIT | (gltexels::on() ? GL_TEXTURE_FETCH_BARRIER_BIT : 0));
    if (newFrame)
    {
        temporalState.posUsed = 0;
    }
    const GLsizeiptr half = static_cast<GLsizeiptr>(vertsPerHalf) * 16;
    const int        cur  = static_cast<int>(temporalState.frameIndex & 1);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 13, temporalState.posBuffer, cur * half, half);
    GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 14, temporalState.posBuffer, (cur ^ 1) * half, half);
    if (newFrame && vr_temporal_debug.value == 3.f)
    {
        const za::U32 zero[statsViews * 4] = {};
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, temporalState.statsBuffer);
        GL_BufferSubDataFunc(GL_SHADER_STORAGE_BUFFER, 0, sizeof(zero), zero);
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }
}

} // namespace

void beginFrame(const stereo::ViewSize& size, int samples)
{
    begin(framebufs.scene.fbo,
          framebufs.composite.fbo,
          size.drawnWidth,
          size.drawnHeight,
          size.allocatedWidth,
          size.allocatedHeight,
          samples,
          false);
}

void beginEye(int eye)
{
    temporalState.eye         = eye;
    temporalState.eyeActive   = temporalState.frameActive;
    temporalState.resolvedEye = false;
}

void endEye()
{
    temporalState.eyeActive = false;
    temporalState.writes    = false;
    bindZeroBlock(); // the spectator camera, the window: no motion vectors
}

void registerCommands()
{
    // vr_flat_taa (or Upscaling to or from DLSS) changed in flat-screen play: the window's targets made again, without
    // MSAA under it (windowSamples)
    constexpr auto remakeWindow = [](cvar_t*)
    {
        const int samples = Q_nextPow2(static_cast<int>(q_max(1.f, vid_fsaa.value)));
        if (host_initialized && flatplay::flagGiven() && framebufs.scene.fbo &&
            q_min(windowSamples(samples), framebufs.max_samples) != framebufs.scene.samples)
        {
            GL_DeleteFrameBuffers();
            GL_CreateFrameBuffers();
        }
    };
    Cvar_SetCallback(&vr_flat_taa, remakeWindow);
    Cvar_SetCallback(&vr_flat_upscale, remakeWindow);
    dlss::registerCommands();         // vr_dlss_stats, vr_dlss_test (vr_dlss.cpp)
    splitupscale::registerCommands(); // vr_split_upscale_test (vr_splitupscale_test.cpp)
    Cmd_AddCommand("vr_temporal_error",
                   []
    {
        if (!temporalState.statsBuffer)
        {
            Con_Printf("vr_temporal_error: no data (vr_temporal_debug 3 in the headset first)\n");
            return;
        }
        za::U32 stats[statsViews * 4] = {};
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, temporalState.statsBuffer);
        const bool read = gfx::readBuffer(GL_SHADER_STORAGE_BUFFER, 0, sizeof(stats), stats);
        GL_BindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
        if (!read)
        {
            Con_Printf("vr_temporal_error: the statistics could not be read back\n");
            return;
        }
        for (int eye = temporalState.flat ? flatView : 0; eye < (temporalState.flat ? statsViews : 2); eye++)
        {
            const za::U32* s = stats + eye * 4;
            const double   n = s[2] > 0 ? static_cast<double>(s[2]) : 1.0;
            if (temporalState.flat && eye > flatView && s[2] == 0)
            {
                continue; // (splitscreen's other seats: only those drawn)
            }
            Con_Printf(
                "vr_temporal_error %s: reprojected %.3f, not reprojected %.3f (mean |luma| 0-255), %u pixels, "
                "%.1f%% of the eye\n",
                eye == 0          ? "L"
                : eye == 1        ? "R"
                : eye == flatView ? "flat"
                                  : va("flat seat %d", eye - flatView + 1),
                s[0] / (4.0 * n),
                s[1] / (4.0 * n),
                s[2],
                100.0 * s[2] / q_max(1.0, static_cast<double>(temporalState.width) * temporalState.height));
        }
    });
    // vr_temporal_attachcheck <label> | end: the motion target is colour attachment 1 of this frame's scene and composite
    // framebuffers, as GL says (not attach()'s cache, which a remade set given back the same names once fooled: a
    // dynres step's or a Render Scale change's remake left the new framebuffers without it). "taa_attach: PASS|FAIL
    // <label>: ..." a check; `end` the verdict "taa_attach: N passed, M failed". Tests: Misc/quakevr/taa_attach_test.sh.
    Cmd_AddCommand("vr_temporal_attachcheck",
                   []
    {
        const char* label = Cmd_Argc() > 1 ? Cmd_Argv(1) : "now";
        if (!ZA_STRCMP(label, "end"))
        {
            attachTally.verdict("taa_attach");
            attachTally.reset();
            return;
        }
        if (!getFbAttachment)
        {
            getFbAttachment = reinterpret_cast<GetFbAttachmentFn>(
                SDL_GL_GetProcAddress("glGetFramebufferAttachmentParameteriv"));
        }
        if (!temporalState.frameActive || !temporalState.motionTex || !temporalState.sceneFbo || !getFbAttachment)
        {
            attachTally.check(false, "taa_attach", va("%s: TAA not drawing (vr_taa 1, the eyes drawn, no MSAA)", label));
            return;
        }
        const GLuint bound    = GL_BoundDrawFramebuffer();
        const auto   attached = [](GLuint fbo) -> GLint
        {
            GLint type = GL_NONE; // (one a line: Cmd_AddCommand is a macro, a comma splits its arguments)
            GLint name = 0;
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, fbo);
            getFbAttachment(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE, &type);
            if (type == GL_TEXTURE)
            {
                getFbAttachment(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME, &name);
            }
            return type == GL_TEXTURE ? name : 0;
        };
        const GLint scene     = attached(temporalState.sceneFbo);
        const GLint composite = temporalState.compositeFbo ? attached(temporalState.compositeFbo) : -1;
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, bound);
        const GLint want = static_cast<GLint>(temporalState.motionTex);
        const bool  ok   = scene == want && (!temporalState.compositeFbo || composite == want);
        const char* what = va("%s: %dx%d, scene fbo %u has %d, composite fbo %u has %d, the motion target is %d",
                              label,
                              temporalState.width,
                              temporalState.height,
                              temporalState.sceneFbo,
                              scene,
                              temporalState.compositeFbo,
                              composite,
                              want);
        if (ok)
        {
            Con_Printf("taa_attach: PASS %s\n", what);
        }
        attachTally.check(ok, "taa_attach", what);
    });
}


// Its GL programs made now (gfx::precompilePrograms, at start-up), as their first use would: no compile in play.
void precompilePrograms()
{
    (void)ensurePrograms();
}

void releaseTargets()
{
    if (temporalState.flat)
    {
        return; // (flatscreen play's window holds them: not VR's)
    }
    deleteTexture(temporalState.motionTex);
    deleteTexture(temporalState.maskTex);
    deleteTexture(temporalState.displayTex);
    for (EyeState& e : temporalState.eyes)
    {
        releaseHistory(e);
    }
    temporalState.texWidth = temporalState.texHeight = 0;
    temporalState.attachedScene = temporalState.attachedComposite = temporalState.attachedTex = 0;
    temporalState.sceneFbo = temporalState.compositeFbo = 0;
    temporalState.frameActive                           = false;
}

} // namespace qvr::temporal

using namespace qvr;
using temporal::temporalState;

// R_SetFrustum: the eye's unjittered view-projection kept, the jitter added to its projection, and the motion
// vectors' block for the shaders (the previous frame's view-projection).
extern "C" void VR_TemporalProjection(float proj[16], const float view[16])
{
    if (!temporal::collecting())
    {
        temporal::bindZeroBlock();
        return;
    }
    temporal::EyeState& e = temporalState.eyes[temporalState.eye];
    temporal::mul4(proj, view, e.viewProj);
    ZA_MEMCPY(e.proj, proj, sizeof(e.proj));
    { // the planes from the depth terms (R_ViewMatrices: GL_FrustumMatrix, VR_OverrideProjection's near)
        const float a = proj[0 * 4 + 2], b = proj[3 * 4 + 2];
        e.nearUnits = gl_clipcontrol_able ? b / (1.f - a) : -b / (a + 1.f);
        e.farUnits  = gl_clipcontrol_able ? -b / a : -b / (a - 1.f);
    }
    VectorCopy(r_refdef.vieworg, e.origin);
    VectorCopy(r_refdef.viewangles, e.angles);

    const float dx = 2.f * temporalState.jitter[0] / static_cast<float>(temporalState.width);
    const float dy = 2.f * temporalState.jitter[1] / static_cast<float>(temporalState.height);
    for (int c = 0; c < 4; c++) // clip xy += offset * clip w
    {
        proj[c * 4 + 0] += dx * proj[c * 4 + 3];
        proj[c * 4 + 1] += dy * proj[c * 4 + 3];
    }

    // (each view of a frame its own stamp: the eyes', or the flat views' (splitscreen's tiles share the motion target))
    const long views = temporalState.flat ? 8 : 2;
    static_assert(temporal::statsViews <= 8, "a flat view's stamp: frameIndex * 8 + its index");
    temporalState.stamp = temporalState.motionHalf
                              ? static_cast<float>(((temporalState.frameIndex * views + temporalState.eye) % 1000) + 1)
                              : static_cast<float>(((temporalState.frameIndex * views + temporalState.eye) & 0xFFFFF) + 1);
    temporal::TemporalBlock block{};
    ZA_MEMCPY(block.prevViewProj, e.havePrev ? e.prevViewProj : e.viewProj, sizeof(block.prevViewProj));
    block.jitter[0] = temporalState.jitter[0] / static_cast<float>(temporalState.width);
    block.jitter[1] = temporalState.jitter[1] / static_cast<float>(temporalState.height);
    block.jitter[2] = temporalState.stamp;
    block.jitter[3] = 1.f;
    block.size[0]   = 1.f / static_cast<float>(temporalState.width);
    block.size[1]   = 1.f / static_cast<float>(temporalState.height);
    block.size[2]   = static_cast<float>(temporalState.width);
    block.size[3]   = static_cast<float>(temporalState.height);
    GLuint  buf;
    GLbyte* ofs;
    GL_Upload(GL_UNIFORM_BUFFER, &block, sizeof(block), &buf, &ofs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER, 7, buf, reinterpret_cast<GLintptr>(ofs), sizeof(block));
}

// An alias instance's vertex slots: x where its vertices are kept this frame, y where they were last frame (-1 none).
extern "C" void VR_TemporalAliasMotion(const entity_t* e, int totalverts, int standard, int out[4])
{
    out[0] = out[1] = -1;
    out[2] = out[3] = 0;
    if (!temporalState.frameActive || !standard || !e || totalverts <= 0)
    {
        return;
    }
    temporal::Slot* s = temporal::slotFor(e);
    if (!s)
    {
        return;
    }
    if (s->frame != temporalState.frameIndex)
    {
        const bool continues = s->frame == temporalState.frameIndex - 1 && s->model == e->model &&
                               s->verts == totalverts && s->base >= 0;
        s->prevBase          = continues ? s->base : -1;
        s->base              = -1;
        if (temporalState.posUsed + totalverts <= temporal::vertsPerHalf)
        {
            s->base = temporalState.posUsed;
            temporalState.posUsed += totalverts;
        }
        s->frame = temporalState.frameIndex;
        s->model = e->model;
        s->verts = totalverts;
    }
    out[0] = s->base;
    out[1] = s->base >= 0 ? s->prevBase : -1;
}

// A brush instance's previous matrix (transposed 4x3, as `world`): last frame's, or `world` itself.
extern "C" void VR_TemporalBrushPrev(const entity_t* e, const float world[12], float prev[12])
{
    ZA_MEMCPY(prev, world, 12 * sizeof(float));
    if (!temporalState.frameActive || !e || e == &cl_entities[0])
    {
        return;
    }
    temporal::Slot* s = temporal::slotFor(e);
    if (!s)
    {
        return;
    }
    if (s->frame != temporalState.frameIndex)
    {
        const bool continues = s->frame == temporalState.frameIndex - 1 && s->model == e->model;
        ZA_MEMCPY(s->prev, continues ? s->mat : world, sizeof(s->prev));
        ZA_MEMCPY(s->mat, world, sizeof(s->mat));
        s->frame = temporalState.frameIndex;
        s->model = e->model;
    }
    ZA_MEMCPY(prev, s->prev, 12 * sizeof(float));
}

// The draws that follow write the motion target (colour attachment 1) when the bound framebuffer is the eye's scene.
extern "C" void VR_TemporalMotionWrites(int on)
{
    const bool want = on && temporalState.eyeActive;
    if (want == temporalState.writes)
    {
        return;
    }
    const GLuint bound = GL_BoundDrawFramebuffer();
    if (want && (!bound || (bound != temporalState.sceneFbo &&
                            bound != temporalState.compositeFbo))) // (the flat window has no composite's)
    {
        return;
    }
    static constexpr GLenum both[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
    GL_DrawBuffersFunc(want ? 2 : 1, both);
    temporalState.writes = want;
}

namespace qvr::temporal
{

bool ownMotionReady()
{
    if (!temporalState.eyeActive || temporalState.writes)
    {
        return false;
    }
    const GLuint bound = GL_BoundDrawFramebuffer();
    return bound && (bound == temporalState.sceneFbo || bound == temporalState.compositeFbo);
}

bool beginOwnMotion()
{
    if (!ownMotionReady())
    {
        return false;
    }
    static constexpr GLenum motionOnly[2] = {GL_NONE, GL_COLOR_ATTACHMENT1};
    GL_DrawBuffersFunc(2, motionOnly);
    return true;
}

void endOwnMotion()
{
    static constexpr GLenum colour[1] = {GL_COLOR_ATTACHMENT0};
    GL_DrawBuffersFunc(1, colour);
}

} // namespace qvr::temporal

// The draws that follow (VR particles, heat haze) mark their pixels reactive: stencil bit 4.
extern "C" void VR_TemporalReactive(int on)
{
    if (!temporalState.eyeActive)
    {
        return;
    }
    if (on)
    {
        glEnable(GL_STENCIL_TEST);
        glStencilMask(4);
        glStencilFunc(GL_ALWAYS, 4, 4);
        glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
    }
    else
    {
        glStencilMask(~0u);
        glStencilFunc(GL_ALWAYS, 0, ~0u);
        glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
        glDisable(GL_STENCIL_TEST);
    }
}

// R_RenderView, after the scene: the eye's temporal pass (TAA, or a debug view) into its scene colour.
extern "C" void VR_TemporalResolve(qvk_tex color, qvk_tex depth)
{
    if (temporalState.resolvedEye || !temporal::collecting())
    {
        return;
    }
    temporalState.resolvedEye = true;
    VR_TemporalMotionWrites(0);
    temporal::EyeState& e = temporalState.eyes[temporalState.eye];
    QVR_GPU_PROFILE("taa");

    // History resets: a gap in the frames, a jump (teleport, respawn) or a large turn (snap turn): one frame aliased
    // rather than a ghost of the old view (TEMPORAL.md 12, question 6: the conservative answer)
    // (the jump alone: SpaceWarp's skipped frame; TAA's history also restarts when it has none)
    bool jump = e.frame != temporalState.frameIndex - 1 || !e.havePrev;
    if (!jump)
    {
        vec3_t d;
        VectorSubtract(e.origin, e.prevOrigin, d);
        float turn = 0.f;
        for (int i = 0; i < 3; i++)
        {
            float a = za::abs(e.angles[i] - e.prevAngles[i]);
            a       = a > 180.f ? 360.f - a : a;
            turn    = q_max(turn, a);
        }
        jump = VectorLength(d) > 40.f || turn > 25.f;
    }
    const bool reset = !e.valid || jump;
    if (temporalState.flat)
    {
        e.resolves++;
        // (DLSS keeps its own history: only a jump restarts it; the TAA's also when it has none)
        e.resets += (dlss::active() ? jump : reset) ? 1u : 0u;
    }

    float inv[16];
    if (!temporal::invert4(e.viewProj, inv))
    {
        return;
    }
    if (spacewarp::frameOn()) // (vr_spacewarp.cpp: the eye's motion vectors and depth for the runtime)
    {
        spacewarp::EyeInputs in;
        in.eye          = temporalState.eye;
        in.depthTex     = depth;
        in.motionTex    = temporalState.motionTex;
        in.invViewProj  = inv;
        in.prevViewProj = e.havePrev ? e.prevViewProj : e.viewProj;
        in.stamp        = temporalState.stamp;
        in.drawnWidth   = temporalState.width;
        in.drawnHeight  = temporalState.height;
        in.nearUnits    = e.nearUnits;
        in.farUnits     = e.farUnits;
        in.reversed     = gl_clipcontrol_able;
        in.jump         = jump;
        in.halfMotion   = temporalState.motionHalf;
        in.origin       = e.origin;
        in.angles       = e.angles;
        spacewarp::eyePass(in);
    }
    if (!temporalState.maskTex || (!temporal::taaOn() && vr_temporal_debug.value == 0.f)) // (SpaceWarp alone)
    {
        e.valid = false;
        e.frame = temporalState.frameIndex;
        ZA_MEMCPY(e.prevViewProj, e.viewProj, sizeof(e.prevViewProj));
        e.havePrev = true;
        VectorCopy(e.origin, e.prevOrigin);
        VectorCopy(e.angles, e.prevAngles);
        return;
    }
    const int    mode    = static_cast<int>(za::clamp(vr_temporal_debug.value, 0.f, 3.f));
    const int    prev    = e.cur;
    const int    next    = e.cur ^ 1;
    const GLuint groupsX = static_cast<GLuint>((temporalState.width + 15) / 16),
                 groupsY = static_cast<GLuint>((temporalState.height + 15) / 16);

    // Flat DLSS resolves in the TAA's place, the same inputs (vr_dlss.cpp): its result in the scene at the window
    // view's size; the TAA's history restarts if it takes over again. (A failure: the TAA resolves this frame.)
    // DLSS writes the reactive mask straight into its own shared R8 target alongside depth, avoiding the intermediate
    // maskTex write and blit.
    if (temporalState.flat && mode == 0 && dlss::active())
    {
        QVR_GPU_PROFILE("dlss");
        r_view_t view{};
        view.kind    = R_VIEW_FLAT;
        view.seat    = temporalState.eye - temporal::flatView;
        view.eyes    = 1;
        view.width   = temporalState.width;
        view.height  = temporalState.height;
        view.samples = 1;
        const dlss::Inputs in{&view,
                              temporalState.width,
                              temporalState.height,
                              temporalState.jitter[0],
                              temporalState.jitter[1],
                              jump,
                              gl_clipcontrol_able != 0,
                              e.proj,
                              e.viewProj,
                              e.havePrev ? e.prevViewProj : e.viewProj,
                              e.origin,
                              e.angles,
                              e.nearUnits,
                              e.farUnits,
                              temporalState.eye - temporal::flatView}; // (jump: DLSS keeps its own history; e.valid is
                                                                       // the TAA's; the view: the seat's own feature)
        if (dlss::evaluate(in))
        {
            e.valid = false;
            e.frame = temporalState.frameIndex;
            ZA_MEMCPY(e.prevViewProj, e.viewProj, sizeof(e.prevViewProj));
            e.havePrev = true;
            VectorCopy(e.origin, e.prevOrigin);
            VectorCopy(e.angles, e.prevAngles);
            return;
        }
    }

    { // the reactive mask from the stencil
        QVR_GPU_PROFILE("taa mask");
        GL_UseProgram(temporalState.maskProgram);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, depth);
        glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_STENCIL_TEXTURE_MODE, GL_STENCIL_INDEX);
        GL_BindImageTextureFunc(3, temporalState.maskTex, 0, GL_FALSE, 0, GL_WRITE_ONLY, VR_GLESImageFormat(GL_R8));
        GL_DispatchComputeFunc(groupsX, groupsY, 1);
        glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_STENCIL_TEXTURE_MODE, GL_DEPTH_COMPONENT);
        GL_MemoryBarrierFunc(GL_TEXTURE_FETCH_BARRIER_BIT | GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    }

    {
        QVR_GPU_PROFILE("taa resolve");
        temporalState.flatResolves += temporalState.flat ? 1u : 0u;
        GL_UseProgram(temporalState.resolveProgram);
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, color);
        GL_BindNative(GL_TEXTURE1, GL_TEXTURE_2D, depth);
        GL_BindNative(GL_TEXTURE2, GL_TEXTURE_2D, temporalState.motionTex);
        GL_BindNative(GL_TEXTURE3, GL_TEXTURE_2D, temporalState.maskTex);
        GL_BindNative(GL_TEXTURE4, GL_TEXTURE_2D, e.history[prev]);
        GL_BindNative(GL_TEXTURE5, GL_TEXTURE_2D, e.depth[prev]);
        GL_BindImageTextureFunc(0, e.history[next], 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
        GL_BindImageTextureFunc(1, e.depth[next], 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_R32F);
        GL_BindImageTextureFunc(2, temporalState.displayTex, 0, GL_FALSE, 0, GL_WRITE_ONLY, GL_RGBA16F);
        GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER, 15, temporalState.statsBuffer, 0, temporal::statsViews * 4 * 4);
        GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, inv);
        GL_UniformMatrix4fvFunc(1, 1, GL_FALSE, e.prevViewProj);
        GL_Uniform4fFunc(2,
                         temporalState.jitter[0] / static_cast<float>(temporalState.width),
                         temporalState.jitter[1] / static_cast<float>(temporalState.height),
                         temporalState.stamp,
                         gl_clipcontrol_able ? 1.f : 0.f);
        GL_Uniform4fFunc(3,
                         za::clamp(vr_taa_blend.value, 0.01f, 1.f),
                         za::clamp(vr_taa_clip.value, 0.25f, 4.f),
                         za::clamp(vr_taa_reactive.value, 0.f, 1.f),
                         reset ? 1.f : 0.f);
        GL_Uniform1iFunc(4, mode);
        GL_Uniform1iFunc(5, temporalState.eye);
        GL_Uniform2fFunc(6, static_cast<float>(temporalState.width), static_cast<float>(temporalState.height));
        GL_DispatchComputeFunc(groupsX, groupsY, 1);
        GL_MemoryBarrierFunc(
            GL_TEXTURE_FETCH_BARRIER_BIT | GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_SHADER_STORAGE_BARRIER_BIT);
    }

    { // into the scene
        QVR_GPU_PROFILE("taa apply");
        GL_BindFramebufferFunc(GL_FRAMEBUFFER,
                               color == framebufs.scene.color_tex ? framebufs.scene.fbo : framebufs.composite.fbo);
        glViewport(0, 0, temporalState.width, temporalState.height);
        GL_UseProgram(temporalState.applyProgram);
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZTEST | GLS_NO_ZWRITE | GLS_CULL_NONE | GLS_ATTRIBS(0));
        GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, mode != 0 ? temporalState.displayTex : e.history[next]);
        GL_Uniform1fFunc(0, mode == 0 ? za::clamp(vr_taa_sharpen.value, 0.f, 2.f) : 0.f);
        GL_Uniform2fFunc(1, static_cast<float>(temporalState.width - 1), static_cast<float>(temporalState.height - 1));
        glDrawArrays(GL_TRIANGLES, 0, 3);
    }

    e.cur   = next;
    e.valid = true;
    e.frame = temporalState.frameIndex;
    ZA_MEMCPY(e.prevViewProj, e.viewProj, sizeof(e.prevViewProj));
    e.havePrev = true;
    VectorCopy(e.origin, e.prevOrigin);
    VectorCopy(e.angles, e.prevAngles);
}

// SCR_UpdateScreen, no eyes drawn: the window's view, with flat-screen play's TAA (vr_flat_taa) the eyes' way: the same
// jitter, motion vectors, reactive mask, resolve (before the warp, the flat look's bloom and tone curve) and
// sharpening, as a third view (flatView) in the window's own scene target, the scene's corner the view
// (vr_flat_render_scale's). The visor, the crosshair and the 2D are drawn after the resolve, never jittered or kept.
// `seat`: whose view it is; `turn`: its frame to draw its reflections' cubes (vr_envmap.hpp).
extern "C" void VR_FlatRenderView(int seat, int turn)
{
    seat::withLocalSeat(seat,
                        [turn](const SeatCtx& ctx)
    {
        // (the hands as last posed: this frame's are posed as the view is drawn)
        const hands::State& at = hands::lastPosed();
        envmap::update(ctx, {ctx.eye(), (at.pos[0] + at.pos[1]) * 0.5f}, turn != 0);
    });
    dlss::frameBegin();                               // (vr_dlss.cpp: nothing of DLSS's in this frame's view yet)
    if (temporal::flatWanted() || temporalState.flat) // (once more after it is turned off: the motion target detached)
    {
        int w = 0, h = 0;
        R_SceneDrawnSize(&w, &h); // (its textures the view's size)
        // Splitscreen's tiles (splitdlss): each seat its own view and history; the shared textures the window scene's
        // size (every tile drawn in its corner), not made again tile by tile
        const bool tiles = SCR_SeatsDrawn() > 1;
        const int  aw    = tiles && framebufs.scene_width > 0 ? q_max(w, framebufs.scene_width) : w;
        const int  ah    = tiles && framebufs.scene_height > 0 ? q_max(h, framebufs.scene_height) : h;
        temporal::begin(framebufs.scene.fbo, 0, w, h, aw, ah, framebufs.scene.samples, true, tiles ? CL_SeatIndex() : 0);
        temporalState.flat = temporalState.frameActive;
    }
    if (!temporalState.flat)
    {
        V_RenderView();
        return;
    }
    temporal::beginEye(temporalState.flatEye);
    V_RenderView();
    temporal::endEye();
}

// GL_NeedsSceneEffects: the window's view drawn in the scene's own target while it collects (the resolve reads it).
extern "C" int VR_FlatTaaActive()
{
    return temporalState.flat && temporalState.eyeActive ? 1 : 0;
}
