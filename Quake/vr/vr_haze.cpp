// vr_haze.cpp -- see vr_haze.hpp.

#include "q_types.h"
#include "vr_glutil.hpp"
#include "vr_geom.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_haze.hpp"
#include "qvk_programs.h"
#include "r_passes.h"
#include "cvars/vr_cvars_misc_h.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "bspfile.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "vr_engine_render.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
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
// The shader (Quake/shaders/post/haze.vert, haze.frag). Vertex: the lava layer's vertices in the world (w the lava's
// height), a unit box round an ellipsoid (mode 1: Center, Radii), or the view's corners a little way from the eye, each
// eye its own (mode 2: the eye in a lava layer). Fragment: the view ray through the volume, the bend, the copy read.

[[nodiscard]] constexpr qvk_state volumeState(qvk_cull cull, qvk_ztest z)
{
    return {.program = QVK_HEAT_HAZE, .vertex = QVK_V_VEC4, .cull = static_cast<uint8_t>(cull), .z = static_cast<uint8_t>(z)};
}

constexpr qvk_state frontState = volumeState(QVK_CULL_BACK, QVK_Z_TEST); // a volume's front faces
constexpr qvk_state backState  = volumeState(QVK_CULL_FRONT, QVK_Z_OFF); // its back faces: the eye in it
constexpr qvk_state viewState  = volumeState(QVK_CULL_NONE, QVK_Z_OFF);  // all of the view: the eye in a lava layer

// The copy of the scene: the scene image's size (or half of it: vr_heat_haze_half), its format and its eyes; only the
// part the hot air covers is copied.
struct Copy
{
    qvk_image  image{};
    int        width = 0, height = 0, layers = 0;
    qvk_format format = QVK_FMT_NONE;
};
// One for the eyes, one for the window's own views (the spectator camera's: vr_window.cpp): each keeps its size. Each a
// full-size one (bullet time's trails; the haze with vr_heat_haze_half 0 or a multisampled scene) and a half-size one
// (the haze). Each of these for a few sizes and formats side by side: a view through a teleporter has a target of its
// own kind, and with one copy the two views took it from each other, made anew up to twice a frame (perf_1225, C3).
constexpr int copyKinds = 3;
struct CopySet
{
    Copy kinds[copyKinds];
    int  next{0}; // the one given up when all are taken
};
CopySet copies[2][2];

[[nodiscard]] qvk_image ensureCopy(const r_view_t& v, int width, int height, qvk_format format, bool half)
{
    CopySet& set = copies[v.kind == R_VIEW_SPECTATOR || v.kind == R_VIEW_FLAT ? 1 : 0][half ? 1 : 0];
    for (const Copy& c : set.kinds)
    {
        if (c.image.id && c.width == width && c.height == height && c.layers == v.eyes && c.format == format)
        {
            return c.image;
        }
    }
    Copy& copy = set.kinds[set.next];
    set.next   = (set.next + 1) % copyKinds;
    Con_DPrintf("haze: scene copy made, %dx%d x%d format %d%s\n",
                width,
                height,
                v.eyes,
                static_cast<int>(format),
                half ? ", half" : "");
    if (copy.image.id)
    {
        qvk_image_destroy(&copy.image);
    }
    QVR_PROFILE("haze copy made");
    const qvk_image_desc d{.name   = half ? "vr haze scene copy (half)" : "vr haze scene copy",
                           .format = format,
                           .kind   = QVK_2D_ARRAY,
                           .width  = width,
                           .height = height,
                           .layers = v.eyes,
                           .use    = QVK_COPIED};
    copy = {qvk_image_create(&d), width, height, v.eyes, format};
    return copy.image;
}

// `box` of the view's area copied to the same place of this view's copy, both eyes' at once; `copySize`: the view's
// pixels its width and height stand for. Half: to a half-size copy, the part widened to even pixels (its corner down,
// its far one up), each texel the mean of the four under it (a linear blit at exactly half); a single-sampled scene
// only (a multisampled one's resolve cannot scale).
[[nodiscard]] qvk_image copyPart(const r_view_t& v, const qvk_rect& box, bool half, float copySize[2])
{
    // The scene targets' allocated size: under dynamic resolution the area is a part of them that changes, the copy is
    // made once (its texels are the area's pixels from its corner).
    const qvk_image_desc scene = *qvk_image_info(v.scene);
    const int       w = half ? (scene.width + 1) / 2 : scene.width, h = half ? (scene.height + 1) / 2 : scene.height;
    const qvk_image copy = ensureCopy(v, w, h, scene.format, half);
    copySize[0]          = static_cast<float>(half ? w * 2 : w);
    copySize[1]          = static_cast<float>(half ? h * 2 : h);
    if (!copy.id)
    {
        return copy;
    }
    QVR_GPU_PROFILE("copy");
    qvk_cmd* const c = qvk_stream_cmd(v.stream);
    // Half: (an odd area's last column or row: half a texel's source stretched over it)
    const int      hx0 = box.x / 2, hy0 = box.y / 2, hx1 = (box.x + box.w + 1) / 2, hy1 = (box.y + box.h + 1) / 2;
    const qvk_rect halfTo{hx0, hy0, hx1 - hx0, hy1 - hy0};
    const qvk_rect halfFrom{v.area.x + 2 * hx0,
                            v.area.y + 2 * hy0,
                            za::min(2 * hx1, v.area.w) - 2 * hx0,
                            za::min(2 * hy1, v.area.h) - 2 * hy0};
    const qvk_rect from{v.area.x + box.x, v.area.y + box.y, box.w, box.h};
    for (int eye = 0; eye < v.eyes; eye++)
    {
        if (half)
        {
            qvk_scale(c, copy, 0, eye, halfTo, v.scene, 0, eye, halfFrom, true);
        }
        else
        {
            qvk_copy(c, copy, 0, eye, box.x, box.y, v.scene, 0, eye, from);
        }
    }
    return copy;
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

[[nodiscard]] qvk_buffer makeVertices(const char* name, const za::Vector<glm::vec4>& verts)
{
    return qvk_buffer_create(name, static_cast<uint32_t>(verts.size() * sizeof(glm::vec4)), verts.data());
}

// The lava layers: each lava top's polygon raised kLavaHeight and, on the rim, its sides; w the lava's height.
struct LavaLayer
{
    uint32_t  first = 0, count = 0; // its vertices
    glm::vec3 mins{}, maxs{};
    za::SizeT top = 0;
};
qvk_buffer            lavaVertices{}; // seat-shared: the map's
unsigned              lavaGeneration = 0;
za::Vector<LavaLayer> lavaLayers;

void ensureLava()
{
    unsigned                          generation = 0;
    const za::Vector<water::LavaTop>& tops       = water::lavaTops(generation);
    if (generation == lavaGeneration && (lavaVertices.id || tops.empty()))
    {
        return;
    }
    lavaGeneration = generation;
    lavaLayers.clear();
    if (lavaVertices.id)
    {
        qvk_buffer_destroy(&lavaVertices);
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
        layer.first   = static_cast<uint32_t>(verts.size());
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
        layer.count = static_cast<uint32_t>(verts.size()) - layer.first;
        lavaLayers.pushBack(layer);
    }
    if (!verts.empty())
    {
        lavaVertices = makeVertices("vr haze lava", verts);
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

// A unit box's 36 vertices, its faces front outward; then the view's two triangles (viewState: x and y its corners').
qvk_buffer         boxVertices{}; // seat-shared: a constant
constexpr uint32_t boxCount = 36, viewCount = 6;

void ensureBox()
{
    if (boxVertices.id)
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
    for (const glm::vec2& p :
         {glm::vec2{-1.f, -1.f},
          glm::vec2{1.f, -1.f},
          glm::vec2{1.f, 1.f},
          glm::vec2{-1.f, -1.f},
          glm::vec2{1.f, 1.f},
          glm::vec2{-1.f, 1.f}})
    {
        verts.pushBack(glm::vec4(p, 0.f, 0.f));
    }
    boxVertices = makeVertices("vr haze box", verts);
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

// A view's volumes, gathered each view (the main thread).
struct HazeScratch
{
    za::Vector<LavaLayer> lava;       // the lava layers drawn
    za::Vector<Ellipsoid> ellipsoids; // the explosions and flames
    auto                  members()
    {
        return qvr::mem::list(lava, ellipsoids);
    }
};
mem::Scratch<HazeScratch> hazeScratch{"haze"};

// ----------------------------------------------------------------------------
// The part of the view the volumes cover: the union of their boxes' projections (both eyes' of a pass of two; all of it
// if one reaches behind an eye), with a margin.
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
// A view's haze, from its gather to its draw: its eyes (one, or both at once), and the part of its area the volumes cover.
struct HazeView
{
    int       eyes{1};
    glm::vec3 eye[2]{};
    glm::mat4 viewProj[2]{};
    int       vw{0}, vh{0};
    Rect      rect;
    float     strength{0.f};
    bool      lavaInside{false}; // an eye in a lava layer (its top at lavaInsideZ)
    float     lavaInsideZ{0.f};
    int       x0{0}, y0{0}, x1{0}, y1{0}; // the part covered
    // The copy of it (VR_Haze_Between), and its rect and size for the shader.
    qvk_image copy{};
    float     copyRect[4]{}, copySize[2]{};
};
HazeView hazeView; // seat-shared: from one view's gather to its draw

void addBox(HazeView& v, const glm::vec3& mins, const glm::vec3& maxs)
{
    for (int e = 0; e < v.eyes; e++)
    {
        addBox(v.rect, v.viewProj[e], mins, maxs, v.vw, v.vh);
    }
}

// From the nearer eye.
[[nodiscard]] float boxDistance(const HazeView& v, const glm::vec3& mins, const glm::vec3& maxs)
{
    const float d = boxDistance(v.eye[0], mins, maxs);
    return v.eyes == 2 ? za::min(d, boxDistance(v.eye[1], mins, maxs)) : d;
}

// Lava: the layers over the tops in this view's PVS and frustum; an eye in one: that pool's, from the eye.
void gatherLava(HazeView& v)
{
    ensureLava();
    za::Vector<LavaLayer>& lava = hazeScratch.lava;
    lava.clear();
    unsigned                          generation = 0;
    const za::Vector<water::LavaTop>& tops       = water::lavaTops(generation);
    for (const LavaLayer& layer : lavaLayers)
    {
        if (layer.top >= tops.size() || !water::lavaTopInPvs(tops[layer.top]) || culled(layer.mins, layer.maxs) ||
            boxDistance(v, layer.mins, layer.maxs) > kFadeDistance)
        {
            continue;
        }
        const water::LavaTop& top = tops[layer.top];
        for (int e = 0; e < v.eyes; e++)
        {
            const glm::vec3& eye = v.eye[e];
            if (eye.z >= top.z - kNear && eye.z <= top.z + kLavaHeight + kNear &&
                nearPolygon(top.poly, glm::vec2(eye), kNear))
            {
                v.lavaInside  = true;
                v.lavaInsideZ = top.z;
                v.rect.full   = true;
            }
        }
        lava.pushBack(layer);
        addBox(v, layer.mins, layer.maxs);
    }
}

// Explosions, then the flames near the (first) eye.
void gatherEllipsoids(HazeView& v)
{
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
        if (glm::distance(origin, v.eye[0]) > kFlameDistance)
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
               boxDistance(v, e.centre - e.radii, e.centre + e.radii) > kFadeDistance;
    });
    for (const Ellipsoid& e : ellipsoids)
    {
        addBox(v, e.centre - e.radii, e.centre + e.radii);
    }
}

// The part of the view the volumes cover (all of it if one reaches behind an eye), with a margin; false if none.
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

void put(float (&to)[4], float x, float y, float z, float w)
{
    to[0] = x;
    to[1] = y;
    to[2] = z;
    to[3] = w;
}

// Whether there is hot air in the view, and where.
[[nodiscard]] bool gather(const r_view_t& view)
{
    const float strength = za::clamp(vr_heat_haze.value, 0.f, 1.f);
    if (strength <= 0.f || !cl.worldmodel)
    {
        bursts.clear();
        return false;
    }
    HazeView& v = hazeView;
    v           = {};
    if (view.direct || view.area.w <= 0 || view.area.h <= 0)
    {
        return false; // (no copy of what goes straight into the headset's image)
    }
    v.strength = strength;
    v.eyes     = view.eyes;
    v.vw       = view.area.w;
    v.vh       = view.area.h;
    for (int e = 0; e < v.eyes; e++)
    {
        v.eye[e]      = geom::vec(view.origin[e]);
        v.viewProj[e] = glm::make_mat4(view.viewproj[e]);
    }
    gatherLava(v);
    gatherEllipsoids(v);
    if ((hazeScratch.lava.empty() && hazeScratch.ellipsoids.empty()) || !coveredPart(v))
    {
        return false;
    }
    ensureBox();
    return true;
}

// The copy: the part covered, resolved; at half size (vr_heat_haze_half), read only between the centres of the texels
// copied (CopyRect: half-size texels' edges at even full-size pixels).
void copyCovered(const r_view_t& view, HazeView& v)
{
    const int  x0 = v.x0, y0 = v.y0, x1 = v.x1, y1 = v.y1;
    const bool half = vr_heat_haze_half.value != 0.f && view.samples <= 1;
    v.copy          = copyPart(view, {x0, y0, x1 - x0, y1 - y0}, half, v.copySize);
    put(v.copyRect, static_cast<float>(x0), static_cast<float>(y0), static_cast<float>(x1), static_cast<float>(y1));
    if (half)
    {
        put(v.copyRect,
            static_cast<float>(x0 / 2 * 2) + 0.5f,
            static_cast<float>(y0 / 2 * 2) + 0.5f,
            static_cast<float>((x1 + 1) / 2 * 2) - 0.5f,
            static_cast<float>((y1 + 1) / 2 * 2) - 0.5f);
    }
}

// Lava: its layers' front faces, depth tested; an eye in one: all of the view, the ray from the eye. Then the ellipsoids:
// their boxes' front faces, depth tested; an eye in one: its back faces, not (the scene's distances stop the ray).
void draw(qvk_cmd* c, const r_view_t& view, const HazeView& v)
{
    if (!v.copy.id)
    {
        return;
    }
    const float         stops = hasDistances(view) && view.distances.id ? 1.f : 0.f;
    const qvk_rect      scissor{view.area.x + v.x0, view.area.y + v.y0, v.x1 - v.x0, v.y1 - v.y0};
    qvk_block_heat_haze b{.Time = static_cast<float>(cl.time)};
    put(b.Viewport,
        static_cast<float>(view.area.x),
        static_cast<float>(view.area.y),
        static_cast<float>(view.area.w),
        static_cast<float>(view.area.h));
    put(b.CopyRect, v.copyRect[0], v.copyRect[1], v.copyRect[2], v.copyRect[3]);
    b.CopySize[0]        = v.copySize[0];
    b.CopySize[1]        = v.copySize[1];
    b.Scene_             = qvk_sample(v.copy, QVK_LINEAR);
    const auto triangles = [&](const qvk_state& state, qvk_buffer from, uint32_t first, uint32_t count)
    {
        const qvk_draw_desc d{.state     = &state,
                              .block     = &b,
                              .blocksize = sizeof(b),
                              .vertices  = {qvk_all(from)},
                              .scissor   = scissor,
                              .count     = count,
                              .first     = first};
        qvk_draw(c, &d);
    };
    if (!hazeScratch.lava.empty())
    {
        put(b.Params, v.strength * kLavaStrength, stops, 0.f, kLavaHeight);
        put(b.Radii, kLavaReach, 0.f, 0.f, -1.f);
        for (const LavaLayer& layer : hazeScratch.lava)
        {
            triangles(frontState, lavaVertices, layer.first, layer.count);
        }
        if (v.lavaInside)
        {
            b.Params[2] = 2.f;
            b.Center[3] = v.lavaInsideZ;
            triangles(viewState, boxVertices, boxCount, viewCount);
        }
    }
    for (const Ellipsoid& e : hazeScratch.ellipsoids)
    {
        const bool in = boxDistance(v, e.centre - e.radii, e.centre + e.radii) <= kNear;
        put(b.Params, v.strength, stops, 1.f, 0.f);
        put(b.Center, e.centre.x, e.centre.y, e.centre.z, e.heat);
        put(b.Radii, e.radii.x, e.radii.y, e.radii.z, e.ring);
        triangles(in ? backState : frontState, boxVertices, 0, boxCount);
    }
}

} // namespace

qvk_tex copyScene(const r_view_t& v, const qvk_rect& box, float copySize[2])
{
    const qvk_image copy = copyPart(v, box, false, copySize);
    return copy.id ? qvk_sample(copy, QVK_LINEAR) : 0;
}

void releaseTargets()
{
    for (auto& view : copies)
    {
        for (CopySet& set : view)
        {
            for (Copy& copy : set.kinds)
            {
                if (copy.image.id)
                {
                    qvk_image_destroy(&copy.image);
                }
                copy = Copy{};
            }
        }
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

extern "C" bool VR_Haze_Gather(r_view_t* v)
{
    if (!haze::gather(*v))
    {
        return false;
    }
    v->wants_distances |= haze::hasDistances(*v); // (how far the scene is: where the rays through the hot air stop)
    return true;
}

// How far the scene is along the view: half the size, each texel the nearest of its four (of several samples the
// first). Read by the haze, the trails, the liquids' refraction and foam, the soft particles, the sun's volume.
extern "C" void VR_WaterDistances_Between(r_view_t* v)
{
    QVR_GPU_PROFILE("distances");
    const bool    many = v->samples > 1;
    const qvk_tex from = qvk_sample(v->zbuffer, QVK_NEAREST);
    // (each of its axis' two, SAMPLES)
    static constexpr qvk_state states[2] =
        {{.program = QVK_SCENE_DISTANCES_AT(0), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE},
         {.program = QVK_SCENE_DISTANCES_AT(1), .vertex = QVK_V_NONE, .cull = QVK_CULL_NONE}};
    const qvk_block_scene_distances block{.Proj          = {r_matproj[0 * 4 + 2], r_matproj[3 * 4 + 2], 1.f},
                                          .Depth_        = many ? 0 : from,
                                          .DepthSamples_ = many ? from : 0};
    const qvk_pass pass{.name  = "distances",
                        .color = {{.image = v->distances, .load = QVK_DISCARD}},
                        .views = static_cast<uint8_t>(v->eyes),
                        .area  = {0, 0, (v->area.x + v->area.w + 1) / 2, (v->area.y + v->area.h + 1) / 2}};
    qvk_cmd* const c = R_BeginPass(v->stream, &pass, 1, v);
    qvk_set_view(c, &v->set);
    gfx::fullscreen(c, states[many ? 1 : 0], block);
    R_EndPass(c);
}

extern "C" void VR_Haze_Between(r_view_t* v)
{
    haze::copyCovered(*v, haze::hazeView);
}

// After the translucent pass.
extern "C" void VR_Haze_Draw(qvk_cmd* c, const r_view_t* v)
{
    QVR_GPU_PROFILE("haze");
    haze::draw(c, *v, haze::hazeView);
}
