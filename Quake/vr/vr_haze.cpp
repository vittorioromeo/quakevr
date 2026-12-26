// vr_haze.cpp -- see vr_haze.hpp.

#include "q_types.h"
#include "vr_glutil.hpp"
#include "vr_geom.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_haze.hpp"
#include "vr_bttrails.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "bspfile.h"
#include "console.h"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "vr_engine_render.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_trace_client.hpp"
#include "vr_water.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "vr_api_proto.h"
#include "q_gltypes.h"
#include "vr_api_render.h"


namespace qvr::haze
{
namespace
{

constexpr float     kLavaHeight   = 72.f;  // the hot layer over lava, in units
constexpr float     kLavaReach    = 192.f; // the most of a view ray through it that counts
constexpr float     kLavaStrength = 0.5f;  // its bend, of an explosion's
constexpr float     kNear = 12.f; // closer to a volume than this (the near plane cuts its faces): drawn from the eye
constexpr float     kBurstLife     = 0.9f; // an explosion's haze, in seconds (a rocket's)
constexpr za::SizeT kMaxBursts     = 16;
constexpr za::SizeT kMaxFlames     = 12;
constexpr float     kFlameDistance = 640.f;  // flames farther than this have none
constexpr float     kFadeDistance  = 1400.f; // nor anything wholly farther than this
constexpr int       kMargin        = 32;     // pixels round the hot air copied too (the most it bends)

// ----------------------------------------------------------------------------
// The shader. Vertex: the lava layer's vertices in the world (w the lava's height), or a unit box round an ellipsoid
// (mode 1: Center, Radii). Fragment: the view ray through the volume, the bend, the copy read.

constexpr const char* vertexSource = R"(#version 430
layout(location = 0) in vec4 Pos;
layout(location = 0) uniform mat4 ViewProj;
layout(location = 2) uniform vec4 Params;  // x strength, y the scene's distances bound (1), z mode (0 lava, 1 ellipsoid, 2 lava from the eye), w the layer's depth
layout(location = 3) uniform vec4 Center;  // ellipsoid: centre, w how hot (0..1); mode 2: w the lava's height
layout(location = 4) uniform vec4 Radii;   // ellipsoid: radii, w the shock ring's radius (0..1 of them; < 0 none); lava: x the reach
layout(location = 0) out vec4 WorldPos;
void main()
{
    WorldPos = Params.z == 1.0 ? vec4(Center.xyz + Pos.xyz * Radii.xyz, 0.0) : Pos;
    gl_Position = ViewProj * vec4(WorldPos.xyz, 1.0);
}
)";

constexpr const char* fragmentSource = R"(#version 430
layout(binding = 6) uniform sampler2D Scene;     // the copy (unit 6: linear, clamped)
layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size), with Params.y
layout(location = 0) uniform mat4 ViewProj;
layout(location = 1) uniform vec4 Eye;       // xyz, w the time
layout(location = 2) uniform vec4 Params;
layout(location = 3) uniform vec4 Center;
layout(location = 4) uniform vec4 Radii;
layout(location = 5) uniform vec4 Viewport;  // the scene's, in the framebuffer's pixels
layout(location = 6) uniform vec4 CopyRect;  // the part copied, in the viewport's pixels (x0, y0, x1, y1)
layout(location = 7) uniform vec2 CopySize;  // the viewport's pixels the copy's width and height stand for (its texture's)
layout(location = 0) in vec4 WorldPos;
layout(location = 0) out vec4 Out;

// The air's shimmer at q in the world, about -1 .. 1 on each axis: per axis two sums of sines whose fronts rise
// (15 and 24 units apart), their coordinates warped by slower sines (no lattice to see).
vec3 Shimmer(vec3 q, float t)
{
    vec3 p = q * 0.13;
    p += 1.2 * sin(p.yzx * vec3(0.71, 0.53, 0.67) + vec3(t * 0.9, t * 1.1, t * 0.7));
    vec3 r;
    r.x = sin(dot(p, vec3(0.9, 0.4, 1.7)) - t * 4.3) + 0.6 * sin(dot(p, vec3(-1.6, 1.2, 2.6)) - t * 6.9 + 1.3);
    r.y = sin(dot(p, vec3(-0.5, 1.0, 1.9)) - t * 4.9 + 0.7) + 0.6 * sin(dot(p, vec3(1.8, 1.3, 2.8)) - t * 7.7 + 2.9);
    r.z = sin(dot(p, vec3(0.3, -0.9, 1.5)) - t * 3.7 + 1.9) + 0.6 * sin(dot(p, vec3(-1.3, -1.7, 2.4)) - t * 6.1 + 4.2);
    return r * 0.625;
}

float SceneDistance(vec2 p) // along the view
{
    ivec2 last = min(textureSize(Distances, 0), ivec2((Viewport.xy + Viewport.zw + 1.0) * 0.5)) - 1; // (the scene's part)
    return texelFetch(Distances, clamp(ivec2(p * 0.5), ivec2(0), last), 0).r;
}

void main()
{
    vec3 eye = Eye.xyz;
    vec3 ray = WorldPos.xyz - eye;
    float tFrag = length(ray);
    vec3 dir = ray / tFrag;
    float perT = (1.0 / gl_FragCoord.w) / tFrag; // distance along the view per unit along the ray
    float tScene = Params.y > 0. ? SceneDistance(gl_FragCoord.xy) / perT : 1e9;
    int mode = int(Params.z + 0.5);
    float t0, t1, amount;
    vec3 q, push = vec3(0.0);
    if (mode != 1)
    {
        // The layer over lava, Params.w deep: the ray from where it enters (this face, or the eye in it) until it
        // leaves the layer, meets the scene, or Radii.x; hotter near the lava (the square of the height left).
        float z0 = mode == 2 ? Center.w : WorldPos.w, depth = Params.w;
        float tIn = -1e9, tOut = 1e9;
        if (abs(dir.z) > 1e-5)
        {
            float ta = (z0 - eye.z) / dir.z, tb = (z0 + depth - eye.z) / dir.z;
            tIn = min(ta, tb);
            tOut = max(ta, tb);
        }
        else if (eye.z < z0 || eye.z > z0 + depth)
            discard;
        t0 = max(mode == 2 ? 0.0 : tFrag, tIn);
        t1 = min(min(tOut, tScene), t0 + Radii.x);
        if (t1 <= t0)
            discard;
        float ua = clamp(1.0 - (eye.z + dir.z * t0 - z0) / depth, 0.0, 1.0);
        float ub = clamp(1.0 - (eye.z + dir.z * t1 - z0) / depth, 0.0, 1.0);
        amount = 1.0 - exp(-(t1 - t0) * (ua * ua + ua * ub + ub * ub) / (3.0 * 40.0));
        q = eye + dir * mix(t0, t1, 0.4);
    }
    else
    {
        // An ellipsoid round Center, Radii: the ray's chord through it (from the eye if it is in it, to the scene),
        // its density 1 - r^2 in the unit sphere, 1 through the middle; and an explosion's shock ring pushing out.
        vec3 o = (eye - Center.xyz) / Radii.xyz, d = dir / Radii.xyz;
        float dd = dot(d, d), od = dot(o, d);
        float tc = -od / dd;
        float p2 = max(dot(o, o) - od * od / dd, 0.0);
        if (p2 >= 1.0)
            discard;
        float h = sqrt((1.0 - p2) / dd);
        t0 = max(tc - h, 0.0);
        t1 = min(tc + h, tScene);
        if (t1 <= t0)
            discard;
        float l = sqrt(dd), s0 = (t0 - tc) * l, s1 = (t1 - tc) * l;
        amount = ((1.0 - p2) * (s1 - s0) - (s1 * s1 * s1 - s0 * s0 * s0) / 3.0) * 0.75 * Center.w;
        q = eye + dir * clamp(tc, t0, t1);
        if (Radii.w >= 0.0)
        {
            float x = (sqrt(p2) - Radii.w) / 0.12;
            push = normalize(q - Center.xyz + vec3(1e-4)) * (exp(-x * x) * (1.0 - Radii.w) * 1.5);
        }
    }
    if (amount < 0.003 && dot(push, push) < 1e-6)
        discard;
    // The bend is measured at q at least a unit from the eye: with the eye in the hot air the densest point may be the
    // eye itself (the chord starts there), where the projection divides by zero and the shift ran off to the copy's
    // edge (large flat patches of one colour over the view: standing in a burning corpse's flames).
    q = eye + dir * max(dot(q - eye, dir), 1.0);

    // The bend: a shift of q in the world (an angle of up to about a degree), projected.
    vec3 w = (Shimmer(q, Eye.w) * amount + push) * (Params.x * 0.012 * distance(q, eye));
    vec4 c0 = ViewProj * vec4(q, 1.0), c1 = ViewProj * vec4(q + w, 1.0);
    vec2 shift = (c1.xy / c1.w - c0.xy / c0.w) * 0.5 * Viewport.zw;
    if (Params.y > 0. && SceneDistance(gl_FragCoord.xy + shift) < t0 * perT)
        shift = vec2(0.0); // not what is in front of the hot air (a hand, a gun): its colours would smear round it
    vec2 p = clamp(gl_FragCoord.xy - Viewport.xy + shift, CopyRect.xy + 0.5, CopyRect.zw - 0.5);
    Out = vec4(textureLod(Scene, p / CopySize, 0.0).rgb, 1.0); // (the copy: one level)
}
)";

GLuint program       = 0;
bool   programFailed = false;

// The copy of the scene: the viewport's size (or half of it: vr_heat_haze_half), the scene's format; only the part the
// hot air covers is copied.
struct Copy
{
    GLuint texture = 0, fbo = 0;
    int    width = 0, height = 0;
    GLint  format = 0;
};
// One for the eyes, one for the window's spectator camera (vr_window.cpp): each keeps its size. Each a full-size one
// (bullet time's trails; the haze with vr_heat_haze_half 0 or a multisampled scene) and a half-size one (the haze).
// Each of these for a few sizes and formats side by side: a view through a teleporter has a target of its own kind, and
// with one copy the two views took it from each other, made anew up to twice a frame (perf_1225, C3).
constexpr int copyKinds = 3;
struct CopySet
{
    Copy kinds[copyKinds];
    int  next{0}; // the one given up when all are taken
};
CopySet copies[2][2];

[[nodiscard]] int viewSlot()
{
    return stereo::isWindowView() ? 1 : 0; // (the spectator camera, or mixedseats' desk seat's view)
}

// The scene colour texture's format, asked of GL only for a texture not seen yet (or another size of vid, or the
// framebuffers made again: GL reuses a deleted texture's name).
struct SizedScene
{
    GLuint color   = 0;
    int    samples = 0, w = 0, h = 0, serial = 0;
    GLint  format = 0;
};
// (sceneFormat, the main thread's drawing): the textures last asked about: each eye's (single-pass stereo: each its own
// texture), the teleporter views' at each depth, the spectator's. (One per eye before deeppc: a teleporter view with
// hot air in it took turns with its eye's own view, so every view asked GL again: a glGet, the driver's thread caught
// up, 0.5-1600 ms a frame in fly_e1m5 and fly_e1m6 at their gates.)
constexpr int sizedCount = 12;
SizedScene    sizedFor[sizedCount];
int           sizedNext = 0; // seat-shared: a GL query cache (GL objects are shared by the seats)

GLint sceneFormat(GLuint color, int samples)
{
    for (const SizedScene& z : sizedFor)
    {
        if (z.color == color && z.samples == samples && z.w == vid.width && z.h == vid.height &&
            z.serial == gl_framebufs_serial)
        {
            return z.format;
        }
    }
    QVR_PROFILE("haze format asked");
    SizedScene& z       = sizedFor[sizedNext];
    sizedNext           = (sizedNext + 1) % sizedCount;
    const GLenum target = samples > 1 ? GL_TEXTURE_2D_MULTISAMPLE : GL_TEXTURE_2D;
    GL_BindNative(GL_TEXTURE0, target, color);
    glGetTexLevelParameteriv(target, 0, GL_TEXTURE_INTERNAL_FORMAT, &z.format);
    z.color   = color;
    z.samples = samples;
    z.w       = vid.width;
    z.h       = vid.height;
    z.serial  = gl_framebufs_serial;
    return z.format;
}

// Null if it can't be made.
const Copy* ensureCopy(int width, int height, GLint format, bool half)
{
    CopySet& set = copies[viewSlot()][half ? 1 : 0];
    for (const Copy& c : set.kinds)
    {
        if (c.texture && c.width == width && c.height == height && c.format == format)
        {
            return &c;
        }
    }
    Copy& copy = set.kinds[set.next];
    set.next   = (set.next + 1) % copyKinds;
    Con_DPrintf("haze: scene copy made, %dx%d format 0x%x%s\n", width, height, static_cast<unsigned>(format), half ? ", half" : "");
    if (copy.texture)
    {
        GL_DeleteFramebuffersFunc(1, &copy.fbo);
        GL_DeleteNativeTexture(copy.texture);
        copy = {};
    }
    QVR_PROFILE("haze copy made");
    glGenTextures(1, &copy.texture);
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, copy.texture);
    GL_TexStorage2DFunc(GL_TEXTURE_2D, 1, static_cast<GLenum>(format), width, height);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
    GL_ObjectLabelFunc(GL_TEXTURE, copy.texture, -1, half ? "vr haze scene copy (half)" : "vr haze scene copy");
    GL_GenFramebuffersFunc(1, &copy.fbo);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, copy.fbo);
    GL_FramebufferTexture2DFunc(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, copy.texture, 0);
    if (!gfx::boundFramebufferComplete())
    {
        Con_Warning("VR: haze: the scene copy's framebuffer is incomplete (format %d), no copy\n", format);
        GL_DeleteFramebuffersFunc(1, &copy.fbo);
        GL_DeleteNativeTexture(copy.texture);
        copy = Copy{};
        return nullptr;
    }
    copy.width  = width;
    copy.height = height;
    copy.format = format;
    return &copy;
}

// The part (x0, y0) .. (x1, y1) of the viewport copied to the same place of this view's copy. Half: to a half-size
// copy, the part widened to even pixels (x0, y0 down, x1, y1 up), each texel the mean of the four under it (a linear
// blit at exactly half); a single-sampled scene only (a multisampled one's resolve cannot scale).
const Copy* copyPart(GLuint color, int samples, const int viewport[4], int x0, int y0, int x1, int y1, bool half)
{
    const GLint format = sceneFormat(color, samples);
    // The scene targets' allocated size (stereo::ViewSize): under dynamic resolution the viewport is a part of them
    // that changes, the copy is made once (its texels are the viewport's pixels from its corner).
    const int   fullW = za::max(vid.width, viewport[2]), fullH = za::max(vid.height, viewport[3]);
    const int   w = half ? (fullW + 1) / 2 : fullW, h = half ? (fullH + 1) / 2 : fullH;
    const Copy* made = format ? ensureCopy(w, h, format, half) : nullptr;
    if (!made)
    {
        return nullptr;
    }
    const Copy& copy = *made;
    QVR_GPU_PROFILE("copy");
    GL_BindFramebufferFunc(GL_READ_FRAMEBUFFER, gfx::sceneFramebuffer());
    GL_BindFramebufferFunc(GL_DRAW_FRAMEBUFFER, copy.fbo);
    if (half)
    {
        const int hx0 = x0 / 2, hy0 = y0 / 2, hx1 = (x1 + 1) / 2, hy1 = (y1 + 1) / 2;
        // (an odd viewport's last column or row: half a texel's source stretched over it)
        GL_BlitFramebufferFunc(viewport[0] + 2 * hx0,
                               viewport[1] + 2 * hy0,
                               viewport[0] + za::min(2 * hx1, viewport[2]),
                               viewport[1] + za::min(2 * hy1, viewport[3]),
                               hx0,
                               hy0,
                               hx1,
                               hy1,
                               GL_COLOR_BUFFER_BIT,
                               GL_LINEAR);
    }
    else
    {
        GL_BlitFramebufferFunc(viewport[0] + x0,
                               viewport[1] + y0,
                               viewport[0] + x1,
                               viewport[1] + y1,
                               x0,
                               y0,
                               x1,
                               y1,
                               GL_COLOR_BUFFER_BIT,
                               GL_NEAREST);
    }
    R_SetupGL();
    return made;
}

// ----------------------------------------------------------------------------
// The volumes.

// Triangles wound as the engine's front faces (clockwise seen from outside) for an outward normal n.
void addTriangle(za::Vector<glm::vec4>& out, glm::vec4 a, glm::vec4 b, glm::vec4 c, const glm::vec3& n)
{
    if (glm::dot(glm::cross(glm::vec3(b) - glm::vec3(a), glm::vec3(c) - glm::vec3(a)), n) > 0.f)
    {
        za::genericSwap(b, c);
    }
    out.pushBack(a);
    out.pushBack(b);
    out.pushBack(c);
}

// The lava layers: each lava top's polygon raised kLavaHeight and, on the rim, its sides; w the lava's height.
struct LavaLayer
{
    GLint     first = 0;
    GLsizei   count = 0;
    glm::vec3 mins{}, maxs{};
    za::SizeT top = 0;
};
GLuint                lavaVbo        = 0;
unsigned              lavaGeneration = 0;
za::Vector<LavaLayer> lavaLayers;

void ensureLava()
{
    unsigned                          generation = 0;
    const za::Vector<water::LavaTop>& tops       = water::lavaTops(generation);
    if (generation == lavaGeneration && (lavaVbo || tops.empty()))
    {
        return;
    }
    lavaGeneration = generation;
    lavaLayers.clear();
    if (lavaVbo)
    {
        GL_DeleteBuffer(lavaVbo);
        lavaVbo = 0;
    }
    za::Vector<glm::vec4> verts;
    for (za::SizeT i = 0; i < tops.size(); i++)
    {
        const water::LavaTop& top = tops[i];
        if (top.poly.size() < 3)
        {
            continue;
        }
        LavaLayer layer;
        layer.first   = static_cast<GLint>(verts.size());
        layer.top     = i;
        layer.mins    = glm::vec3(1e30f);
        layer.maxs    = glm::vec3(-1e30f);
        const float z = top.z, h = top.z + kLavaHeight;
        glm::vec2   centre(0.f);
        for (const glm::vec3& p : top.poly)
        {
            centre += glm::vec2(p);
            layer.mins = glm::min(layer.mins, glm::vec3(p.x, p.y, z));
            layer.maxs = glm::max(layer.maxs, glm::vec3(p.x, p.y, h));
        }
        centre /= static_cast<float>(top.poly.size());
        for (za::SizeT k = 2; k < top.poly.size(); k++)
        {
            addTriangle(verts,
                        glm::vec4(top.poly[0].x, top.poly[0].y, h, z),
                        glm::vec4(top.poly[k - 1].x, top.poly[k - 1].y, h, z),
                        glm::vec4(top.poly[k].x, top.poly[k].y, h, z),
                        glm::vec3(0.f, 0.f, 1.f));
        }
        for (za::SizeT k = 0; k + 1 < top.rim.size(); k += 2)
        {
            const glm::vec2 a = top.rim[k], b = top.rim[k + 1];
            glm::vec2       out(b.y - a.y, a.x - b.x);
            if (glm::dot(out, (a + b) * 0.5f - centre) < 0.f)
            {
                out = -out;
            }
            const glm::vec3 n(out, 0.f);
            const glm::vec4 a0(a, z, z), b0(b, z, z), a1(a, h, z), b1(b, h, z);
            addTriangle(verts, a0, b0, b1, n);
            addTriangle(verts, a0, b1, a1, n);
        }
        layer.count = static_cast<GLsizei>(verts.size()) - layer.first;
        lavaLayers.pushBack(layer);
    }
    if (!verts.empty())
    {
        lavaVbo = GL_CreateBuffer(GL_ARRAY_BUFFER,
                                  GL_STATIC_DRAW,
                                  "vr haze lava",
                                  verts.size() * sizeof(glm::vec4),
                                  verts.data());
    }
}

// Whether p is in the polygon (xy) or within `margin` of its edges.
bool nearPolygon(const za::Vector<glm::vec3>& poly, const glm::vec2& p, float margin)
{
    bool in = false;
    for (za::SizeT i = 0, j = poly.size() - 1; i < poly.size(); j = i++)
    {
        const glm::vec2 a(poly[j]), b(poly[i]);
        if ((b.y > p.y) != (a.y > p.y) && p.x < (a.x - b.x) * (p.y - b.y) / (a.y - b.y) + b.x)
        {
            in = !in;
        }
        const glm::vec2 ab = b - a;
        const float     t  = glm::dot(ab, ab) > 0.f ? za::clamp(glm::dot(p - a, ab) / glm::dot(ab, ab), 0.f, 1.f) : 0.f;
        if (glm::distance(p, a + ab * t) < margin)
        {
            return true;
        }
    }
    return in;
}

// A unit box's 36 vertices, its faces front outward.
GLuint boxVbo = 0;

void ensureBox()
{
    if (boxVbo)
    {
        return;
    }
    za::Vector<glm::vec4> verts;
    for (int axis = 0; axis < 3; axis++)
    {
        for (float side : {-1.f, 1.f})
        {
            glm::vec3 n(0.f);
            n[axis]     = side;
            const int u = (axis + 1) % 3, v = (axis + 2) % 3;
            glm::vec4 c[4];
            for (int k = 0; k < 4; k++)
            {
                glm::vec3 p = n;
                p[u]        = (k == 1 || k == 2) ? 1.f : -1.f;
                p[v]        = k >= 2 ? 1.f : -1.f;
                c[k]        = glm::vec4(p, 0.f);
            }
            addTriangle(verts, c[0], c[1], c[2], n);
            addTriangle(verts, c[0], c[2], c[3], n);
        }
    }
    boxVbo = GL_CreateBuffer(GL_ARRAY_BUFFER, GL_STATIC_DRAW, "vr haze box", verts.size() * sizeof(glm::vec4), verts.data());
}

// Explosions' haze (VR_HazeExplosion), and this view's ellipsoids.
struct Burst
{
    glm::vec3 pos{};
    float     size  = 1.f;
    double    start = 0.;
};
za::Vector<Burst> bursts;

struct Ellipsoid
{
    glm::vec3 centre{}, radii{};
    float     heat = 0.f;  // 0..1
    float     ring = -1.f; // the shock ring's radius (0..1 of the radii), < 0 none
};

// A view's volumes, gathered each eye (the main thread).
struct HazeScratch
{
    za::Vector<GLint>     lavaFirst;  // the lava layers drawn: their first vertex
    za::Vector<GLsizei>   lavaCount;  // and their count
    za::Vector<Ellipsoid> ellipsoids; // the explosions and flames
    auto                  members()
    {
        return qvr::mem::list(lavaFirst, lavaCount, ellipsoids);
    }
};
mem::Scratch<HazeScratch> hazeScratch{"haze"};

// ----------------------------------------------------------------------------
// The part of the viewport the volumes cover: the union of their boxes' projections (all of it if one reaches
// behind the eye), with a margin.
struct Rect
{
    float x0 = 1e30f, y0 = 1e30f, x1 = -1e30f, y1 = -1e30f;
    bool  full = false;
};

void addBox(Rect& rect, const glm::mat4& viewProj, const glm::vec3& mins, const glm::vec3& maxs, int w, int h)
{
    if (rect.full)
    {
        return;
    }
    for (int k = 0; k < 8; k++)
    {
        const glm::vec3 p((k & 1) ? maxs.x : mins.x, (k & 2) ? maxs.y : mins.y, (k & 4) ? maxs.z : mins.z);
        const glm::vec4 c = viewProj * glm::vec4(p, 1.f);
        if (c.w < 1.f)
        {
            rect.full = true;
            return;
        }
        const float x = (c.x / c.w * 0.5f + 0.5f) * w, y = (c.y / c.w * 0.5f + 0.5f) * h;
        rect.x0 = za::min(rect.x0, x);
        rect.y0 = za::min(rect.y0, y);
        rect.x1 = za::max(rect.x1, x);
        rect.y1 = za::max(rect.y1, y);
    }
}

float boxDistance(const glm::vec3& p, const glm::vec3& mins, const glm::vec3& maxs)
{
    return glm::length(glm::max(glm::max(mins - p, p - maxs), glm::vec3(0.f)));
}

bool culled(glm::vec3 mins, glm::vec3 maxs)
{
    vec3_t a = {mins.x, mins.y, mins.z}, b = {maxs.x, maxs.y, maxs.z};
    return R_CullBox(a, b);
}

// A view's haze (draw, a phase a function): the scene's target, the eye, and the part of the viewport the volumes cover.
struct HazeView
{
    qvk_tex   color{0}, depth{0};
    int       samples{1}, viewport[4]{};
    glm::vec3 eye{0.f};
    glm::mat4 viewProj{1.f};
    int       vw{0}, vh{0};
    Rect      rect;
    bool      lavaInside{false}; // the eye in a lava layer (its top at lavaInsideZ)
    float     lavaInsideZ{0.f};
    int       x0{0}, y0{0}, x1{0}, y1{0}; // the part covered
};

// Lava: the layers over the tops in this view's PVS and frustum; the eye in one: that pool's, from the eye.
void gatherLava(HazeView& v)
{
    const glm::vec3& eye      = v.eye;
    const glm::mat4& viewProj = v.viewProj;
    const int        vw = v.vw, vh = v.vh;
    Rect&            rect        = v.rect;
    bool&            lavaInside  = v.lavaInside;
    float&           lavaInsideZ = v.lavaInsideZ;
    ensureLava();
    za::Vector<GLint>&   lavaFirst = hazeScratch.lavaFirst;
    za::Vector<GLsizei>& lavaCount = hazeScratch.lavaCount;
    lavaFirst.clear();
    lavaCount.clear();
    {
        unsigned                          generation = 0;
        const za::Vector<water::LavaTop>& tops       = water::lavaTops(generation);
        for (const LavaLayer& layer : lavaLayers)
        {
            if (layer.top >= tops.size() || !water::lavaTopInPvs(tops[layer.top]) || culled(layer.mins, layer.maxs) ||
                boxDistance(eye, layer.mins, layer.maxs) > kFadeDistance)
            {
                continue;
            }
            const water::LavaTop& top = tops[layer.top];
            if (eye.z >= top.z - kNear && eye.z <= top.z + kLavaHeight + kNear &&
                nearPolygon(top.poly, glm::vec2(eye), kNear))
            {
                lavaInside  = true;
                lavaInsideZ = top.z;
                rect.full   = true;
            }
            lavaFirst.pushBack(layer.first);
            lavaCount.pushBack(layer.count);
            addBox(rect, viewProj, layer.mins, layer.maxs, vw, vh);
        }
    }
}

// Explosions, then the flames near the eye.
void gatherEllipsoids(HazeView& v)
{
    const glm::vec3&       eye      = v.eye;
    const glm::mat4&       viewProj = v.viewProj;
    const int              vw = v.vw, vh = v.vh;
    Rect&                  rect       = v.rect;
    za::Vector<Ellipsoid>& ellipsoids = hazeScratch.ellipsoids;
    ellipsoids.clear();
    za::vectorEraseIf(bursts, [](const Burst& b) { return cl.time < b.start || cl.time > b.start + kBurstLife * b.size; });
    for (const Burst& b : bursts)
    {
        const float age = static_cast<float>(cl.time - b.start) / (kBurstLife * b.size);
        Ellipsoid   e;
        const float grow = 1.f - (1.f - age) * (1.f - age);
        e.radii          = glm::vec3(b.size * (36.f + 60.f * grow));
        e.centre         = b.pos + glm::vec3(0.f, 0.f, 24.f * age * b.size); // the hot air rises
        e.heat           = za::pow(1.f - age, 1.5f);
        e.ring           = age < 0.3f ? age / 0.3f : -1.f;
        ellipsoids.pushBack(e);
    }
    za::SizeT flames = 0;
    for (int i = 0; i < cl_numvisedicts && flames < kMaxFlames; i++)
    {
        const entity_t* ent = cl_visedicts[i];
        if (!ent || !ent->model || !modelmeta::has(ent->model, modelmeta::Trait::Flame))
        {
            continue;
        }
        const bool      big = modelmeta::is(ent->model, modelmeta::Id::Flame2);
        const glm::vec3 origin(ent->origin[0], ent->origin[1], ent->origin[2]);
        if (glm::distance(origin, eye) > kFlameDistance)
        {
            continue;
        }
        Ellipsoid e;
        e.centre = origin + glm::vec3(0.f, 0.f, big ? 34.f : 22.f);
        e.radii  = big ? glm::vec3(15.f, 15.f, 34.f) : glm::vec3(8.f, 8.f, 22.f);
        e.heat   = big ? 0.55f : 0.4f;
        ellipsoids.pushBack(e);
        flames++;
    }
    za::vectorEraseIf(ellipsoids,
                      [&](const Ellipsoid& e)
    {
        return culled(e.centre - e.radii, e.centre + e.radii) ||
               boxDistance(eye, e.centre - e.radii, e.centre + e.radii) > kFadeDistance;
    });
    for (const Ellipsoid& e : ellipsoids)
    {
        addBox(rect, viewProj, e.centre - e.radii, e.centre + e.radii, vw, vh);
    }
}

// The part of the viewport the volumes cover (all of it if one reaches behind the eye), with a margin; false if none.
bool coveredPart(HazeView& v)
{
    const int   vw = v.vw, vh = v.vh;
    const Rect& rect = v.rect;
    int &       x0 = v.x0, &y0 = v.y0, &x1 = v.x1, &y1 = v.y1;
    x0 = 0;
    y0 = 0;
    x1 = vw;
    y1 = vh;
    if (!rect.full)
    {
        x0 = za::max(0, static_cast<int>(za::floor(rect.x0)) - kMargin);
        y0 = za::max(0, static_cast<int>(za::floor(rect.y0)) - kMargin);
        x1 = za::min(vw, static_cast<int>(za::ceil(rect.x1)) + kMargin);
        y1 = za::min(vh, static_cast<int>(za::ceil(rect.y1)) + kMargin);
        if (x1 <= x0 || y1 <= y0)
        {
            return false;
        }
    }
    return true;
}

// The copy: the part covered, resolved; at half size (vr_heat_haze_half), read only between the centres of the
// texels copied (CopyRect: half-size texels' edges at even full-size pixels).
// 0 if it failed; else the copy's rect and size for the shader in copyRect, copySize.
GLuint copyCovered(const HazeView& v, float copyRect[4], float copySize[2])
{
    const int   x0 = v.x0, y0 = v.y0, x1 = v.x1, y1 = v.y1;
    const bool  half = vr_heat_haze_half.value != 0.f && v.samples <= 1;
    const Copy* made = copyPart(v.color, v.samples, v.viewport, x0, y0, x1, y1, half);
    if (!made)
    {
        return 0;
    }
    copyRect[0]      = static_cast<float>(x0);
    copyRect[1]      = static_cast<float>(y0);
    copyRect[2]      = static_cast<float>(x1);
    copyRect[3]      = static_cast<float>(y1);
    const Copy& copy = *made; // (its texture's size, in the viewport's pixels)
    copySize[0]      = static_cast<float>(half ? copy.width * 2 : copy.width);
    copySize[1]      = static_cast<float>(half ? copy.height * 2 : copy.height);
    if (half)
    {
        copyRect[0] = static_cast<float>(x0 / 2 * 2) + 0.5f;
        copyRect[1] = static_cast<float>(y0 / 2 * 2) + 0.5f;
        copyRect[2] = static_cast<float>((x1 + 1) / 2 * 2) - 0.5f;
        copyRect[3] = static_cast<float>((y1 + 1) / 2 * 2) - 0.5f;
    }
    return copy.texture;
}

// Lava: its layers' front faces, depth tested; the eye in one: a quad over the view, the ray from the eye.
void drawLava(const HazeView& v, float strength, float hasDistances)
{
    const za::Vector<GLint>&   lavaFirst   = hazeScratch.lavaFirst;
    const za::Vector<GLsizei>& lavaCount   = hazeScratch.lavaCount;
    const glm::vec3&           eye         = v.eye;
    const glm::mat4&           viewProj    = v.viewProj;
    const bool                 lavaInside  = v.lavaInside;
    const float                lavaInsideZ = v.lavaInsideZ;
    if (!lavaFirst.empty())
    {
        GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZWRITE | GLS_CULL_BACK | GLS_ATTRIBS(1));
        GL_Uniform4fFunc(2, strength * kLavaStrength, hasDistances, 0.f, kLavaHeight);
        GL_Uniform4fFunc(4, kLavaReach, 0.f, 0.f, -1.f);
        GL_BindBuffer(GL_ARRAY_BUFFER, lavaVbo);
        GL_VertexAttribPointerFunc(0, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), nullptr);
        for (za::SizeT i = 0; i < lavaFirst.size(); i++)
        {
            glDrawArrays(GL_TRIANGLES, lavaFirst[i], lavaCount[i]);
        }
        if (lavaInside)
        {
            const glm::mat4 inv = glm::inverse(viewProj);
            glm::vec4       corners[4];
            for (int k = 0; k < 4; k++)
            {
                glm::vec4       p = inv * glm::vec4((k == 1 || k == 2) ? 1.f : -1.f, k >= 2 ? 1.f : -1.f, 0.5f, 1.f);
                const glm::vec3 d = glm::normalize(glm::vec3(p) / p.w - eye);
                corners[k]        = glm::vec4(eye + d * 64.f, 0.f);
            }
            const glm::vec4 quad[6] = {corners[0], corners[1], corners[2], corners[0], corners[2], corners[3]};
            GLuint          buf;
            GLbyte*         ofs;
            GL_Upload(GL_ARRAY_BUFFER, quad, sizeof(quad), &buf, &ofs);
            GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZWRITE | GLS_NO_ZTEST | GLS_CULL_NONE | GLS_ATTRIBS(1));
            GL_BindBuffer(GL_ARRAY_BUFFER, buf);
            GL_VertexAttribPointerFunc(0, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), ofs);
            GL_Uniform4fFunc(2, strength * kLavaStrength, hasDistances, 2.f, kLavaHeight);
            GL_Uniform4fFunc(3, 0.f, 0.f, 0.f, lavaInsideZ);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
    }
}

// Ellipsoids: their boxes' front faces, depth tested; the eye in one: its back faces, not (the scene's distances
// stop the ray).
void drawEllipsoids(const HazeView& v, float strength, float hasDistances)
{
    const za::Vector<Ellipsoid>& ellipsoids = hazeScratch.ellipsoids;
    const glm::vec3&             eye        = v.eye;
    if (!ellipsoids.empty())
    {
        GL_BindBuffer(GL_ARRAY_BUFFER, boxVbo);
        GL_VertexAttribPointerFunc(0, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), nullptr);
        for (const Ellipsoid& e : ellipsoids)
        {
            const bool in = boxDistance(eye, e.centre - e.radii, e.centre + e.radii) <= kNear;
            GL_SetState(GLS_BLEND_OPAQUE | GLS_NO_ZWRITE | (in ? GLS_NO_ZTEST | GLS_CULL_FRONT : GLS_CULL_BACK) |
                        GLS_ATTRIBS(1));
            GL_Uniform4fFunc(2, strength, hasDistances, 1.f, 0.f);
            GL_Uniform4fFunc(3, e.centre.x, e.centre.y, e.centre.z, e.heat);
            GL_Uniform4fFunc(4, e.radii.x, e.radii.y, e.radii.z, e.ring);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }
    }
}

void draw()
{
    const float strength = za::clamp(vr_heat_haze.value, 0.f, 1.f);
    if (strength <= 0.f || !cl.worldmodel || programFailed)
    {
        bursts.clear();
        return;
    }
    HazeView v;
    VR_SceneTarget(&v.color, &v.depth, &v.samples, v.viewport);
    if (!v.color || v.viewport[2] <= 0 || v.viewport[3] <= 0)
    {
        return;
    }
    v.eye      = glm::vec3(r_framedata.eyepos[0], r_framedata.eyepos[1], r_framedata.eyepos[2]);
    v.viewProj = glm::make_mat4(r_framedata.viewproj);
    v.vw       = v.viewport[2];
    v.vh       = v.viewport[3];

    gatherLava(v);
    gatherEllipsoids(v);
    if (hazeScratch.lavaFirst.empty() && hazeScratch.ellipsoids.empty())
    {
        return;
    }

    QVR_GPU_PROFILE("haze");
    if (!program)
    {
        program       = gfx::glProgram(vertexSource, fragmentSource, "vr heat haze");
        programFailed = !program;
        gfx::ownDeferred(program, &programFailed);
        if (programFailed)
        {
            return;
        }
    }
    ensureBox();

    if (!coveredPart(v))
    {
        return;
    }

    // How far the scene is (made now if the liquids did not make it this view; binds the scene's framebuffer again).
    GLuint distances = 0;
    {
        QVR_GPU_PROFILE("distances");
        distances = water::opaqueSceneDistances();
    }

    float        copyRect[4], copySize[2];
    const GLuint copyTexture = copyCovered(v, copyRect, copySize);
    if (!copyTexture)
    {
        return;
    }

    QVR_PROFILE("haze drawn");
    const int*       viewport = v.viewport;
    const int        x0 = v.x0, y0 = v.y0, x1 = v.x1, y1 = v.y1, vw = v.vw, vh = v.vh;
    const glm::vec3& eye = v.eye;
    glEnable(GL_SCISSOR_TEST);
    glScissor(viewport[0] + x0, viewport[1] + y0, x1 - x0, y1 - y0);
    GL_UseProgram(program);
    GL_BindNative(GL_TEXTURE6, GL_TEXTURE_2D, copyTexture);
    GL_BindNative(GL_TEXTURE8, GL_TEXTURE_2D, distances);
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, r_framedata.viewproj);
    GL_Uniform4fFunc(1, eye.x, eye.y, eye.z, static_cast<float>(cl.time));
    GL_Uniform4fFunc(5,
                     static_cast<float>(viewport[0]),
                     static_cast<float>(viewport[1]),
                     static_cast<float>(vw),
                     static_cast<float>(vh));
    GL_Uniform4fFunc(6, copyRect[0], copyRect[1], copyRect[2], copyRect[3]);
    GL_Uniform2fFunc(7, copySize[0], copySize[1]);
    const float hasDistances = distances ? 1.f : 0.f;
    drawLava(v, strength, hasDistances);
    drawEllipsoids(v, strength, hasDistances);
    glDisable(GL_SCISSOR_TEST);
}

} // namespace

qvk_tex copyScene(r_view_t& v, qvk_rect box, float copySize[2])
{
    qvk_tex color = 0, depth = 0;
    int     samples = 1, viewport[4];
    VR_SceneTarget(&color, &depth, &samples, viewport);
    const int   area[4] = {v.area.x, v.area.y, v.area.w, v.area.h};
    const Copy* made    = copyPart(color, v.samples, area, box.x, box.y, box.x + box.w, box.y + box.h, false);
    if (!made)
    {
        return 0;
    }
    copySize[0] = static_cast<float>(made->width);
    copySize[1] = static_cast<float>(made->height);
    return made->texture;
}

void releaseTargets()
{
    for (auto& view : copies)
    {
        for (CopySet& set : view)
        {
            for (Copy& copy : set.kinds)
            {
                if (copy.texture)
                {
                    GL_DeleteFramebuffersFunc(1, &copy.fbo);
                    GL_DeleteNativeTexture(copy.texture);
                }
                copy = Copy{};
            }
        }
    }
    for (SizedScene& z : sizedFor)
    {
        z = SizedScene{};
    }
}


// Its GL programs made now (gfx::precompilePrograms, at start-up), as their first use would: no compile in play.
void precompilePrograms()
{
    if (!program && !programFailed)
    {
        program       = gfx::glProgram(vertexSource, fragmentSource, "vr heat haze");
        programFailed = !program;
        gfx::ownDeferred(program, &programFailed);
    }
}

} // namespace qvr::haze

using namespace qvr;

// cl_tent.c: an explosion at pos (size 1 a rocket's); none in water or slime (lava: yes).
extern "C" void VR_HazeExplosion(const float* pos, float size)
{
    if (vr_heat_haze.value <= 0.f || !cl.worldmodel)
    {
        return;
    }
    const int contents = qvr::worldtrace::compiledLiquid(cl.worldmodel, glm::vec3{pos[0], pos[1], pos[2]}); // (a current: water)
    if (contents == CONTENTS_WATER || contents == CONTENTS_SLIME)
    {
        return;
    }
    if (haze::bursts.size() >= haze::kMaxBursts)
    {
        haze::bursts.erase(haze::bursts.begin());
    }
    haze::bursts.pushBack({geom::vec(pos), za::clamp(size, 0.3f, 2.f), cl.time});
}

// R_RenderScene, after the translucent pass.
extern "C" void VR_DrawHeatHaze(void)
{
    haze::draw();
    bttrails::draw(); // bullet time's distortion trails (vr_bttrails.cpp), bending the haze too
}
