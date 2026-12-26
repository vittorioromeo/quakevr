// vr_lighting.cpp -- see vr_lighting.hpp.

#include <stddef.h>
#include "q_types.h"
#include "keys_seat.h"
#include "vr_modelmetadata.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_geom.hpp"
#include "vr_lighting.hpp"
#include "vr_dlightmap.hpp"
#include "vr_tracy.h"
#include "vr_brushes.hpp"
#include "vr_portals.hpp"
#include "vr_aliasprep.hpp"
#include "vr_ao.hpp"
#include "vr_avatar.hpp"
#include "vr_main.hpp"
#include "vr_collectfx.hpp"
#include "vr_flashlight.hpp"
#include "vr_grass.hpp"
#include "vr_ropeshadow.hpp"
#include "vr_geomod.hpp"
#include "vr_worldcells.hpp"
#include "vr_glsl_surface.h"
#include "cvars/vr_cvars_flashlight.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_v.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include "q_items.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "vr_engine_render.hpp"
#include "vr_alias_caster.h"
#include "vr_profile.h"
#include "vr_gfx.hpp"
#include "vr_glutil.hpp"
#include "vr_mem.hpp"
#include "vr_modellight.hpp"
#include "vr_profile.hpp"
#include "vr_stereo.hpp"
#include "vr_view.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Exp2.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Log2.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_host.h"
#include "vr_api_fs.h"
#include "q_gltypes.h"
#include "vr_api_render.h"
#include "vr_weather.hpp"
#include "vr_entlists.hpp"


using namespace qvr;

namespace
{

// Must match SHADOW_FUNCTIONS in vr_glsl.h.
constexpr float shadowNear   = 1.f;
constexpr float shadowBorder = 4.f;

struct Face
{
    glm::vec3 fwd, right, up;
};
constexpr Face faces[6] = {
    {{1.f, 0.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}},
    {{-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, 0.f, 1.f}},
    {{0.f, 1.f, 0.f}, {1.f, 0.f, 0.f}, {0.f, 0.f, 1.f}},
    {{0.f, -1.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 0.f, 1.f}},
    {{0.f, 0.f, 1.f}, {0.f, 1.f, 0.f}, {1.f, 0.f, 0.f}},
    {{0.f, 0.f, -1.f}, {0.f, -1.f, 0.f}, {1.f, 0.f, 0.f}},
};

// ----------------------------------------------------------------------------
// GL resources

GLuint depthProgram        = 0;
GLuint depthLayeredProgram = 0; // vr_shadow_layered's (gl_viewport_layer_able)
// geomodphys: the world's casters with the carved world's discard (QVR_WORLD_HOLES_DISCARD: the world's own faces
// inside a promoted box, as its drawn pass discards them), for a light that reaches a box; the same depth elsewhere.
GLuint depthHolesProgram        = 0; // seat-shared: the GL context's (one for every seat)
GLuint depthHolesLayeredProgram = 0; // seat-shared: the GL context's

using DepthTarget = gfx::RenderTarget;

DepthTarget atlas;       // rendered every frame: dynamic lights, and map lights' moving casters
DepthTarget staticAtlas; // map lights' world depth, cached
DepthTarget noAtlas;     // 1 x 1, bound for an atlas not made (shadows off, no map lights): a shadow sampler on a unit
                         // without a depth texture is undefined behaviour (a GL debug warning every draw)
// GPU time of the shadow pass: begin and end timestamps, a few frames in flight.
constexpr int timerFrames = 4;
GLuint        timers[timerFrames][2]{};
bool          timerPending[timerFrames]{};
int           timerIndex = 0;
float         lastMs     = 0.f;

bool ensureProgram()
{
    if (depthProgram)
    {
        return true;
    }
    // (QVR_HOLES: the world's position on to holesFs, the carved world's discard)
    static constexpr const char* vsBody = R"(
layout(location = 0) uniform mat4 MVP;
layout(location = 4) uniform vec4 ClipPlane;
layout(location = 0) in vec3 Pos;
#ifdef QVR_HOLES
out vec3 in_pos;
#endif
void main()
{
    gl_Position = MVP * vec4(Pos, 1.0);
    gl_ClipDistance[0] = dot(ClipPlane, vec4(Pos, 1.0));
#ifdef QVR_HOLES
    in_pos = Pos;
#endif
}
)";
    // (the world's casters only: their positions are the world's; QVR_CF_WORLD_STATIC always theirs)
    static constexpr const char* holesFs = "#version 430\n" QVR_WORLD_HOLES_BUFFER
                                           "const uint QVR_CF_WORLD_STATIC = 0x40000000u;\n"
                                           "const uint in_flags = QVR_CF_WORLD_STATIC;\n"
                                           "in vec3 in_pos;\n"
                                           "void main()\n"
                                           "{\n" QVR_WORLD_HOLES_DISCARD "}\n";
    char                         vs[1024];
    q_snprintf(vs, sizeof(vs), "#version 430\n%s", vsBody);
    depthProgram = gfx::glProgram(vs, nullptr, "vr shadow depth");
    gfx::ownDeferred(depthProgram, nullptr); // (no flag: asked again at its next use, as a failed make was)
    if (depthProgram && !depthHolesProgram)
    {
        q_snprintf(vs, sizeof(vs), "#version 430\n#define QVR_HOLES\n%s", vsBody);
        depthHolesProgram = gfx::glProgram(vs, holesFs, "vr shadow depth holes");
        gfx::ownDeferred(depthHolesProgram, nullptr);
    }
    if (depthProgram && gl_viewport_layer_able && !depthLayeredProgram)
    {
        // The world's and the brush casters' for vr_shadow_layered: a draw's (Entry >> 3) matrices into the face (Entry
        // & 7) and its viewport, each draw's instances its faces; the same arithmetic as the one above.
        static constexpr const char* extensions[4] =
            {"", "GL_ARB_shader_viewport_layer_array", "GL_AMD_vertex_shader_viewport_index", "GL_NV_viewport_array2"};
        static constexpr const char* layeredBody = R"(
struct Draw
{
    mat4 MVP[6];
    vec4 ClipPlane;
};
layout(std430, binding = 7) restrict readonly buffer DrawBuffer
{
    Draw draws[];
};
layout(location = 0) in uint Entry;
layout(location = 1) in vec3 Pos;
#ifdef QVR_HOLES
out vec3 in_pos;
#endif
void main()
{
    uint face = Entry & 7u;
    uint draw = Entry >> 3;
    gl_Position = draws[draw].MVP[face] * vec4(Pos, 1.0);
    gl_ClipDistance[0] = dot(draws[draw].ClipPlane, vec4(Pos, 1.0));
    gl_ViewportIndex = int(face);
#ifdef QVR_HOLES
    in_pos = Pos;
#endif
}
)";
        char                         source[1536];
        q_snprintf(source,
                   sizeof(source),
                   "#version 430\n#extension %s : require\n%s",
                   extensions[za::clamp(gl_viewport_layer_able, 1, 3)],
                   layeredBody);
        depthLayeredProgram = gfx::glProgram(source, nullptr, "vr shadow depth layered");
        gfx::ownDeferred(depthLayeredProgram, nullptr);
        q_snprintf(source,
                   sizeof(source),
                   "#version 430\n#extension %s : require\n#define QVR_HOLES\n%s",
                   extensions[za::clamp(gl_viewport_layer_able, 1, 3)],
                   layeredBody);
        depthHolesLayeredProgram = gfx::glProgram(source, holesFs, "vr shadow depth layered holes");
        gfx::ownDeferred(depthHolesLayeredProgram, nullptr);
    }
    return depthProgram != 0;
}

void destroy(DepthTarget& t)
{
    t.destroy();
}

// A reversed-Z D32F depth texture that samples as a shadow map (hardware compare, bilinear).
bool ensure(DepthTarget& t, int width, int height, const char* name)
{
    if (t.tex && t.width == width && t.height == height)
    {
        return true;
    }
    // (lit where the receiver is as near or nearer: GEQUAL)
    const bool complete = t.ensure(width,
                                   height,
                                   gfx::RenderTargetFormat{.internalFormat = GL_DEPTH_COMPONENT32F,
                                                           .depth          = true,
                                                           .shadowCompare  = true},
                                   name);
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    if (!complete)
    {
        Con_Warning("VR lighting: %s framebuffer incomplete\n", name);
        return false;
    }
    return true;
}

// ----------------------------------------------------------------------------
// Matrices

// A shadow view: a square tile looking along fwd (right and up across it), spread the tangent of
// its half angle (inside the border). A point light has six (its cube faces, spread 1); a spot
// light one, round its cone.
struct ShadowView
{
    glm::vec3 fwd, right, up;
    float     spread;
    glm::vec2 at; // the tile's corner in the atlas (texels)
};

// A point light's six faces, 3 x 2 from `origin`.
int cubeViews(glm::vec2 origin, float size, ShadowView out[6])
{
    for (int face = 0; face < 6; face++)
    {
        const Face& f = faces[face];
        out[face]     = {f.fwd,
                         f.right,
                         f.up,
                         1.f,
                         origin + glm::vec2{static_cast<float>(face % 3), static_cast<float>(face / 3)} * size};
    }
    return 6;
}

// A spot light's frame: must match SpotShadowAt in vr_glsl_lighting.h and GrassShadow in gl_shaders.h.
void spotFrame(const glm::vec3& dir, glm::vec3& right, glm::vec3& up)
{
    right = glm::normalize(glm::cross(dir, za::abs(dir.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    up = glm::cross(right, dir);
}

// A view's view-projection: reversed depth SHADOW_NEAR / distance along its axis, no far plane,
// widened by the border so that filtering near a tile's edge reads its own texels.
glm::mat4 viewProj(const glm::vec3& light, const ShadowView& v, float size)
{
    const float k = 1.f - 2.f * shadowBorder / size;
    glm::mat4   view{1.f};
    for (int c = 0; c < 3; c++)
    {
        view[c][0] = v.right[c];
        view[c][1] = v.up[c];
        view[c][2] = v.fwd[c];
    }
    view[3][0] = -glm::dot(v.right, light);
    view[3][1] = -glm::dot(v.up, light);
    view[3][2] = -glm::dot(v.fwd, light);

    glm::mat4 proj{0.f};
    proj[0][0] = k / v.spread;
    proj[1][1] = k / v.spread;
    proj[3][2] = shadowNear; // z' = near
    proj[2][3] = 1.f;        // w' = distance along the axis
    return proj * view;
}

// The view's frustum as Quake planes (inward), for R_CullBox on the alias models.
void viewFrustum(const glm::vec3& light, const ShadowView& v, float size, mplane_t out[4])
{
    const float     k          = 1.f - 2.f * shadowBorder / size;
    const glm::vec3 axis       = v.fwd * (v.spread / k);
    const glm::vec3 normals[4] = {axis - v.right, axis + v.right, axis - v.up, axis + v.up};
    for (int i = 0; i < 4; i++)
    {
        const glm::vec3 n = glm::normalize(normals[i]);
        out[i].normal[0]  = n.x;
        out[i].normal[1]  = n.y;
        out[i].normal[2]  = n.z;
        out[i].dist       = glm::dot(n, light);
        out[i].type       = PLANE_ANYZ;
        out[i].signbits   = static_cast<byte>((n.x < 0.f ? 1 : 0) | (n.y < 0.f ? 2 : 0) | (n.z < 0.f ? 4 : 0));
    }
}

// The shadow pass's faces culled to the view's frustum (viewVisible), or all of them: a pass whose views include ones
// through a teleporter (their frusta elsewhere) draws every face (shadowonce). seat-shared: set by each pass.
bool cullToView = true;

// Whether a view's pyramid (out to `radius`) can reach what the eyes see: its apex and far corners
// all outside one view frustum plane (with a margin for the other eye) means it cannot.
bool viewVisible(const glm::vec3& light, const ShadowView& v, float radius)
{
    if (!cullToView)
    {
        return true;
    }
    glm::vec3 pts[5] = {light};
    int       n      = 1;
    for (float sx : {-1.f, 1.f})
    {
        for (float sy : {-1.f, 1.f})
        {
            pts[n++] = light + (v.fwd + (v.right * sx + v.up * sy) * v.spread) * radius;
        }
    }
    for (int p = 0; p < 4; p++)
    {
        const glm::vec3 normal{frustum[p].normal[0], frustum[p].normal[1], frustum[p].normal[2]};
        bool            allOut = true;
        for (const glm::vec3& pt : pts)
        {
            if (glm::dot(normal, pt) - frustum[p].dist > -16.f)
            {
                allOut = false;
                break;
            }
        }
        if (allOut)
        {
            return false;
        }
    }
    return true;
}

// The smallest sphere round a spot light's cone out to `radius` (outer cone's cosine `c`): must
// match the light clustering in gl_shaders.h.
void spotBounds(const glm::vec3& light, const glm::vec3& dir, float radius, float c, glm::vec3& center, float& r)
{
    c                 = za::clamp(c, 0.f, 1.f);
    const float along = c >= 0.7071f ? radius / (2.f * c) : radius * c;
    r                 = za::min((c >= 0.7071f ? along : radius * za::sqrt(1.f - c * c)) * 1.01f + 1.f, radius);
    center            = light + dir * along;
}

// ----------------------------------------------------------------------------
// Casters

za::Vector<za::U32> indices;

void addSurface(const msurface_t* s)
{
    if (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB))
    {
        return;
    }
    if (s->numedges < 3)
    {
        return;
    }
    // One capacity check per polygon, keeping the same triangle fan and surface order.
    za::U32*& out = indices.reserveMore(static_cast<za::SizeT>(s->numedges - 2) * 3);
    for (int k = 2; k < s->numedges; k++)
    {
        *out++ = static_cast<za::U32>(s->vbo_firstvert);
        *out++ = static_cast<za::U32>(s->vbo_firstvert + k - 1);
        *out++ = static_cast<za::U32>(s->vbo_firstvert + k);
    }
}

// The world's surfaces within `radius` of `p` (walking the BSP like R_MarkLights).
void collectWorld(const mnode_t* node, const glm::vec3& p, float radius)
{
    while (node->contents >= 0)
    {
        const mplane_t* plane = node->plane;
        const float     d     = p.x * plane->normal[0] + p.y * plane->normal[1] + p.z * plane->normal[2] - plane->dist;
        if (d > radius)
        {
            node = node->children[0];
            continue;
        }
        if (d < -radius)
        {
            node = node->children[1];
            continue;
        }
        const msurface_t* s = cl.worldmodel->surfaces + node->firstsurface;
        for (unsigned i = 0; i < node->numsurfaces; i++, s++)
        {
            if (p.x + radius < s->mins[0] || p.x - radius > s->maxs[0] || p.y + radius < s->mins[1] ||
                p.y - radius > s->maxs[1] || p.z + radius < s->mins[2] || p.z - radius > s->maxs[2])
            {
                continue;
            }
            addSurface(s);
        }
        collectWorld(node->children[0], p, radius);
        node = node->children[1];
    }
}

struct BrushCaster
{
    entity_t* e;            // (null: a carved world's group, in the world's own place: collectGroups)
    za::SizeT first, count; // in `indices`
};
za::Vector<BrushCaster> brushCasters;
za::Vector<entity_t*>   aliasCasters;

// Rebuilt for every shadow-render invocation, including each portal camera. Pre-filters active brush entities and
// caches per-entity bounds/orientation once per frame instead of recomputing VR_EntityScale/touches/bounds per light.
struct BrushCandidate
{
    entity_t* e;
    glm::vec3 origin;
    glm::vec3 lo, hi; // world-space AABB (valid when unturned)
    bool      unturned;
    bool      isStaticMap; // BSP submodel or runtime world group (skipped when itemsOnly)
};
using BrushCandidates = za::Vector<BrushCandidate>; // (shadowScratch's: its room kept from frame to frame)

void collectBrushCandidates(BrushCandidates& candidates)
{
    for (const int i : entlists::here(ENTLIST_BRUSH))
    {
        entity_t* e = &cl_entities[i];
        if (!e->model || e->model->type != mod_brush || e->model == cl.worldmodel || e->msgtime != cl.mtime[0])
        {
            continue;
        }
        const bool unturned = e->angles[0] == 0.f && e->angles[1] == 0.f && e->angles[2] == 0.f && VR_EntityScale(e) == 1.f;
        const glm::vec3 o = geom::vec(e->origin);
        BrushCandidate  c;
        c.e           = e;
        c.origin      = o;
        c.lo          = unturned ? geom::vec(e->model->mins) + o : glm::vec3{0.f};
        c.hi          = unturned ? geom::vec(e->model->maxs) + o : glm::vec3{0.f};
        c.unturned    = unturned;
        c.isStaticMap = Mod_IsBspSubmodel(e->model) || e->model->brush_kind == MOD_BRUSH_RUNTIME_GROUP;
        candidates.pushBack(c);
    }
}

// A map light's moving casters, collected once a frame (whether it has any), drawn later.
struct SlotCasters
{
    za::Vector<entity_t*>   aliases;
    za::Vector<BrushCaster> brushes;
    za::Vector<za::U32>     brushIndices;

    // Restore the same buffers for collection and drawing. Rotating them between lights makes
    // every small light eventually grow to fit the largest one.
    void swapWithScratch()
    {
        aliases.swap(aliasCasters);
        brushes.swap(brushCasters);
        brushIndices.swap(indices);
    }
};
za::Vector<SlotCasters> slotCasters; // by map slot

// vr_shadow_layered's world and brush casters: a draw's matrices into each face (the layered depth shader's Draw,
// std430), and its indirect command.
struct LayeredDraw
{
    glm::mat4 mvp[6];
    glm::vec4 clip;
};
static_assert(sizeof(LayeredDraw) == 6 * 64 + 16);
// The alias renderer draws a run of casters of the same model and skin as one instanced batch: casters in that order
// (the depth is the nearest whatever the order).
bool castersInBatchOrder(const entity_t* a, const entity_t* b)
{
    const za::UIntPtrT ma = reinterpret_cast<za::UIntPtrT>(a->model), mb = reinterpret_cast<za::UIntPtrT>(b->model);
    return ma != mb ? ma < mb : a->skinnum < b->skinnum;
}
struct IndirectCommand
{
    GLuint count, instanceCount, firstIndex;
    GLint  baseVertex;
    GLuint baseInstance;
};

// A shadow map's draw's buffers (the main thread).
struct CasterScratch
{
    za::Vector<glm::mat4>       brushModels; // the brush casters' model matrices
    za::Vector<entity_t*>       faceCasters; // the alias casters drawn in this face (layered: in their faces)
    za::Vector<unsigned char>   posed;       // whether each alias caster is posed by bones
    za::Vector<alias_caster_t>  layered;     // layered: the casters to sort by model (the alias renderer's batches)
    za::Vector<entity_t*>       holey;       // layered: the holey-skinned casters, drawn a face at a time
    za::Vector<unsigned char>   holeyBits;   // their faces
    za::Vector<LayeredDraw>     draws;       // layered: the world's and the brush casters' draws
    za::Vector<za::U32>         entries;     // their instances: draw << 3 | face
    za::Vector<IndirectCommand> commands;    // and commands
    auto                        members()
    {
        return qvr::mem::list(brushModels, faceCasters, posed, layered, holey, holeyBits, draws, entries, commands);
    }
};
mem::Scratch<CasterScratch> casterScratch{"shadow casters"};

bool touches(const entity_t* e, const glm::vec3& light, float radius)
{
    const glm::vec3 lo{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
    const glm::vec3 hi{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
    const float     r = za::max(glm::length(lo), glm::length(hi)) * VR_EntityScale(e);
    return glm::distance(geom::vec(e->origin), light) < radius + r;
}

// Whether the box lo..hi comes within `radius` of `p`.
[[nodiscard]] bool boxNear(const glm::vec3& lo, const glm::vec3& hi, const glm::vec3& p, float radius)
{
    const glm::vec3 d = p - glm::clamp(p, lo, hi);
    return glm::dot(d, d) < radius * radius;
}

// Doors, lifts and platforms near the light.
// With `itemsOnly`, only the brush models of items (ammo and health boxes, maps/b_*.bsp): they
// move; the map's own doors and lifts are in its baked light already.
// `cutouts`: the cut-out faces too (lighting::dlightPastCutouts' lights: not).
void collectBrushes(const BrushCandidates& candidates, const glm::vec3& light, float radius, bool itemsOnly, bool cutouts = true)
{
    const int skipped = cutouts ? 0 : SURF_DRAWFENCE;
    brushCasters.clear();
    for (const BrushCandidate& c : candidates)
    {
        entity_t& e = *c.e;
        // (the boxes made in the game are not in the baked light either: vr_brushes.cpp)
        // Nor, for a map light, a carved world's group of pieces (geomodcap2): it is the world, whose shadows from the
        // map's lights are in its light already (its pieces' baked by vr_brushlight). Cast, the pieces shadowed their
        // own coplanar tops: the crater's cell went dark under r_lightmap 1 (the "dark square", geomoddraw).
        if (itemsOnly && c.isStaticMap)
        {
            continue;
        }
        if (c.unturned)
        {
            if (!boxNear(c.lo, c.hi, light, radius))
            {
                continue;
            }
        }
        else if (!touches(&e, light, radius))
        {
            continue;
        }
        const za::SizeT   first = indices.size();
        const msurface_t* s     = e.model->surfaces + e.model->firstmodelsurface;
        if (c.unturned)
        {
            // Transform light into model-local space once instead of adding origin to every surface's mins/maxs.
            const glm::vec3 lp  = light - c.origin;
            const float     loX = lp.x - radius, hiX = lp.x + radius;
            const float     loY = lp.y - radius, hiY = lp.y + radius;
            const float     loZ = lp.z - radius, hiZ = lp.z + radius;
            for (int k = 0; k < e.model->nummodelsurfaces; k++, s++)
            {
                if ((s->flags & skipped) || hiX < s->mins[0] || loX > s->maxs[0] || hiY < s->mins[1] ||
                    loY > s->maxs[1] || hiZ < s->mins[2] || loZ > s->maxs[2])
                {
                    continue;
                }
                if (boxNear(geom::vec(s->mins), geom::vec(s->maxs), lp, radius))
                {
                    addSurface(s);
                }
            }
        }
        else
        {
            for (int k = 0; k < e.model->nummodelsurfaces; k++, s++)
            {
                if (!(s->flags & skipped))
                {
                    addSurface(s);
                }
            }
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({&e, first, indices.size() - first});
        }
    }
    // A box put away, shrinking into its holster (vr_collectfx.cpp): it cast its shadow in the hand a moment ago.
    for (int c = 0; c < collectfx::maxCopies; c++)
    {
        entity_t* e = collectfx::liveCopy(c);
        if (!e || e->model->type != mod_brush || Mod_IsInlineBrush(e->model) || !touches(e, light, radius))
        {
            continue;
        }
        const za::SizeT   first = indices.size();
        const msurface_t* s     = e->model->surfaces + e->model->firstmodelsurface;
        for (int k = 0; k < e->model->nummodelsurfaces; k++, s++)
        {
            addSurface(s);
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({e, first, indices.size() - first});
        }
    }
}

// darksquare: the carved world's pieces near a map light (their groups' models, straight from the registry: an entity
// may be out of the player's sight and not sent), for the light's cached world depth: the world there is drawn with the
// boxes discarded, so without them the light shone through what is left of every wall a carve touched. Their stamp:
// changes when what they draw does.
void collectGroups(const glm::vec3& light, float radius)
{
    brushCasters.clear();
    brushes::forEachGroupModel([&](qmodel_t* model)
    {
        if (!boxNear(geom::vec(model->mins), geom::vec(model->maxs), light, radius))
        {
            return;
        }
        const za::SizeT   first = indices.size();
        const msurface_t* s     = model->surfaces + model->firstmodelsurface;
        for (int k = 0; k < model->nummodelsurfaces; k++, s++)
        {
            if (boxNear(geom::vec(s->mins), geom::vec(s->maxs), light, radius))
            {
                addSurface(s);
            }
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({nullptr, first, indices.size() - first});
        }
    });
}

[[nodiscard]] za::U32 groupsStamp(const glm::vec3& light, float radius)
{
    za::U32 stamp = 0;
    brushes::forEachGroupModel([&](const qmodel_t* model)
    {
        if (boxNear(geom::vec(model->mins), geom::vec(model->maxs), light, radius))
        {
            stamp = stamp * 16777619u + brushes::groupDrawSerial(model);
        }
    });
    return stamp;
}

// Models near the light: monsters, items, and (vr_shadow_self) the player's own body and hands: for map lights, and
// for dynamic lights that are not the player's own (`self`: the flashlight, rockets, explosions; not your muzzle
// flashes or powerup glows, which are inside or at the body). Not the light's own entity (a rocket), not see-through or
// shadowless ones. The view entities are placed by the VR transforms (their offsets, the posed arms), which their
// bounds don't include: they are tested with a wider sphere here and in each face (renderLight).
float viewEntityReach(const entity_t* e)
{
    const glm::vec3 lo{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
    const glm::vec3 hi{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
    return za::max(glm::length(lo), glm::length(hi)) * VR_EntityScale(e) * 2.f + 16.f;
}

void collectAliases(const glm::vec3& light, float radius, int ownEntity, bool self, bool bothRooms = false)
{
    aliasCasters.clear();
    const int selfCasters = self ? static_cast<int>(vr_shadow_self.value) : 0;
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        entity_t* e = cl_visedicts[i];
        if (!e->model || e->model->type != mod_alias || (e->model->flags & MOD_NOSHADOW) ||
            e->alpha != ENTALPHA_DEFAULT || e == &cl_entities[ownEntity])
        {
            continue;
        }
        if (VR_IsViewEntity(e))
        {
            if (view::cloneSource(e))
            {
                continue; // the body's mirror image (vr_bodyclone.cpp): drawn only
            }
            const bool body = modelmeta::has(e->model, modelmeta::Trait::ContainsBody);
            if (selfCasters <= 0 || (selfCasters == 1 && !body) ||
                glm::distance(geom::vec(e->origin), light) > radius + viewEntityReach(e))
            {
                continue;
            }
        }
        else if (!touches(e, light, radius))
        {
            continue;
        }
        aliasCasters.pushBack(e);
    }
    // The camera's list has been culled to one room. Virtual-light shadows need blockers on both path segments.
    if (bothRooms)
    {
        for (const int i : entlists::here(ENTLIST_MODEL))
        {
            entity_t* e = &cl_entities[i];
            if (!e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0] || (e->model->flags & MOD_NOSHADOW) ||
                e->alpha != ENTALPHA_DEFAULT || i == ownEntity || !touches(e, light, radius) ||
                za::anyOf(aliasCasters.begin(), aliasCasters.end(), [e](const auto* p) { return p == e; }))
            {
                continue;
            }
            aliasCasters.pushBack(e);
        }
    }
}

// ----------------------------------------------------------------------------
// Drawing

int   facesDrawn  = 0;
int   modelsDrawn = 0; // model draws, over all faces
float cpuMs       = 0.f;

// geomodphys: the light being drawn reaches a carved box: its world casters are drawn with the discard
// (depthHolesProgram), so its light goes through a hole and into a crater, and stops at what is left. No box (vr_geomod
// 0's case): never. seat-shared: set by renderLight for its own draws.
bool     worldHoles        = false; // seat-shared: set and read within one renderLight
int      holesLights       = 0;     // seat-shared: lights drawn so, every seat's (lighting::carvedShadowLights)
int      holesRedraws      = 0;     // seat-shared: map lights' cached world depth drawn again (carvedShadowRedraws)
unsigned slotsCarveVersion = 0; // seat-shared: the boxes' version the map lights' cached depth (shared) was checked for
cells::Subscriber slotsCarveCells{"map light shadows", cells::KindBox, 0.f}; // seat-shared: as slotsCarveVersion
cells::Taken      slotsCarveTaken;                                           // seat-shared: its scratch

[[nodiscard]] bool holesNear(const glm::vec3& p, float radius)
{
    if (!depthHolesProgram || geomod::boxCount() == 0)
    {
        return false;
    }
    for (int i = 0, n = geomod::boxCount(); i < n; i++)
    {
        glm::vec3 lo, hi;
        geomod::box(i, lo, hi);
        const glm::vec3 d = glm::max(lo - p, glm::max(glm::vec3{0.f}, p - hi));
        if (glm::dot(d, d) <= radius * radius)
        {
            return true;
        }
    }
    return false;
}

glm::vec4 aliasShadowClip{0.f, 0.f, 0.f, 1.f};

// questopt5-8: the plane each program was last sent this frame (VR_AliasShadowClip, direct-mapped by program name): the
// alias batches sent it for each batch, mostly the same plane to a program that holds it already. A frame's only (a
// program deleted and its name made again holds 0s). r_perf_off 32: sent always.
struct ShadowClipSent
{
    GLuint       program = 0;
    unsigned int serial  = 0;
    glm::vec4    plane{0.f};
};
ShadowClipSent shadowClipSent[32]; // seat-shared: the GL context's programs (one context for every seat)

void drawIndices(const glm::mat4& mvp, za::SizeT first, za::SizeT count, const glm::vec4& clip)
{
    if (!count)
    {
        return;
    }
    GL_UniformMatrix4fvFunc(0, 1, GL_FALSE, &mvp[0][0]);
    GL_Uniform4fvFunc(4, 1, &clip[0]);
    glDrawElements(GL_TRIANGLES,
                   static_cast<GLsizei>(count),
                   GL_UNSIGNED_INT,
                   reinterpret_cast<const void*>(first * sizeof(za::U32)));
}

bool sphereInView(const mplane_t planes[4], const float c[3], float r)
{
    for (int p = 0; p < 4; p++)
    {
        if (DotProduct(planes[p].normal, c) - planes[p].dist < -r)
        {
            return false;
        }
    }
    return true;
}

// Whether a view (a light's face) can hold any of the moving casters: the brush casters (not culled
// per face), or an alias caster whose bounding sphere reaches into the face's (widened) pyramid. The
// player's own models and skeletal (posed) ones get at least 96 units and twice their bounds: posed
// limbs, hands and held weapons reach past a model's bounds.
bool viewHasCasters(const glm::vec3&                 light,
                    const ShadowView&                view,
                    float                            size,
                    bool                             brushes,
                    bool                             aliases,
                    const za::Vector<unsigned char>& posed,
                    const mplane_t*                  facePlanes = nullptr)
{
    if (brushes && !brushCasters.empty())
    {
        return true;
    }
    if (!aliases)
    {
        return false;
    }
    mplane_t planes[4];
    if (!facePlanes)
    {
        viewFrustum(light, view, size, planes);
        facePlanes = planes;
    }
    for (za::SizeT i = 0; i < aliasCasters.size(); i++)
    {
        const entity_t* e = aliasCasters[i];
        const glm::vec3 lo{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
        const glm::vec3 hi{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
        float           r = za::max(glm::length(lo), glm::length(hi)) * VR_EntityScale(e);
        if (posed.size() > i && posed[i])
        {
            r = za::max(r * 2.f, 96.f);
        }
        else if (VR_IsViewEntity(e))
        {
            r = viewEntityReach(e);
        }
        if (sphereInView(facePlanes, e->origin, r))
        {
            return true;
        }
    }
    return false;
}

// vr_shadow_layered: a light's casters drawn once into all its faces (each face a viewport, chosen in the vertex
// shader: gl_viewport_layer_able), instead of once per face. layeredOverride -1 as the cvar says, 0 or 1 forced
// (vr_shadow_layered_check).
int layeredOverride = -1;

bool layeredShadows()
{
    const bool on = layeredOverride >= 0 ? layeredOverride != 0 : vr_shadow_layered.value != 0.f;
    return on && gl_viewport_layer_able && depthLayeredProgram && glprogs.alias_depth_layered[0];
}

// A light's views drawn at once (renderLight, vr_shadow_layered): the same depth as a face at a time. The world and the
// brush casters in one indirect draw (a draw's instances: its faces); each alias caster once, with the faces it
// reaches by the same tests a face at a time makes (R_CullModelForEntity on the face's frustum, the view entities'
// wider sphere, the posed ones in every face), set up once (lerp, matrices, bones); the holey-skinned ones (their
// fragment shader's alpha test) a face at a time after.
void drawLayered(const glm::vec3&  light,
                 float             radius,
                 const ShadowView* views,
                 int               numViews,
                 float             size,
                 za::SizeT         worldCount,
                 bool              brushes,
                 bool              aliases,
                 unsigned*         faceMask,
                 const glm::vec4&  plane,
                 GLuint            ibuf,
                 GLbyte*           iofs)
{
    CasterScratch& cs = casterScratch;
    glm::mat4      vps[6]{};
    mplane_t       planes[6][4]{};
    unsigned       visible    = 0u;
    GLuint         numVisible = 0;
    for (int face = 0; face < numViews; face++)
    {
        const ShadowView& view = views[face];
        if (!viewVisible(light, view, radius))
        {
            continue;
        }
        visible |= 1u << face;
        numVisible++;
        vps[face] = viewProj(light, view, size);
        viewFrustum(light, view, size, planes[face]);
        // As glViewport's integers a face at a time.
        GL_ViewportIndexedfFunc(static_cast<GLuint>(face),
                                static_cast<float>(static_cast<int>(view.at.x)),
                                static_cast<float>(static_cast<int>(view.at.y)),
                                static_cast<float>(static_cast<int>(size)),
                                static_cast<float>(static_cast<int>(size)));
        facesDrawn++;
        if (faceMask && viewHasCasters(light, view, size, brushes, aliases, cs.posed, planes[face]))
        {
            *faceMask |= 1u << face;
        }
    }
    if (!visible)
    {
        return;
    }

    if (!indices.empty() && (worldCount || (brushes && !brushCasters.empty())))
    {
        cs.draws.clear();
        cs.entries.clear();
        cs.commands.clear();
        const za::SizeT base = reinterpret_cast<za::UIntPtrT>(iofs) / sizeof(za::U32);
        const auto      add  = [&](za::SizeT first, za::SizeT count, const glm::mat4* model, const glm::vec4& clip)
        {
            if (!count)
            {
                return;
            }
            const za::U32 draw         = static_cast<za::U32>(cs.draws.size());
            LayeredDraw&  d            = cs.draws.emplaceBack();
            const GLuint  baseInstance = static_cast<GLuint>(cs.entries.size());
            for (int face = 0; face < 6; face++)
            {
                d.mvp[face] = glm::mat4{0.f};
                if (visible & (1u << face))
                {
                    d.mvp[face] = model ? vps[face] * *model : vps[face]; // as drawIndices' a face at a time
                    cs.entries.pushBack(draw << 3 | static_cast<za::U32>(face));
                }
            }
            d.clip = clip;
            cs.commands.pushBack(
                {static_cast<GLuint>(count), numVisible, static_cast<GLuint>(base + first), 0, baseInstance});
        };
        add(0, worldCount, nullptr, plane);
        for (za::SizeT i = 0; brushes && i < cs.brushModels.size(); i++)
        {
            add(brushCasters[i].first, brushCasters[i].count, &cs.brushModels[i], glm::transpose(cs.brushModels[i]) * plane);
        }
        if (!cs.commands.empty())
        {
            GLuint          drawBuf = 0, entryBuf = 0, commandBuf = 0;
            GLbyte *        drawOfs = nullptr, *entryOfs = nullptr, *commandOfs = nullptr;
            const za::SizeT drawBytes = cs.draws.size() * sizeof(LayeredDraw);
            GL_Upload(GL_SHADER_STORAGE_BUFFER, cs.draws.data(), drawBytes, &drawBuf, &drawOfs);
            GL_Upload(GL_ARRAY_BUFFER, cs.entries.data(), cs.entries.size() * sizeof(za::U32), &entryBuf, &entryOfs);
            GL_Upload(GL_DRAW_INDIRECT_BUFFER,
                      cs.commands.data(),
                      cs.commands.size() * sizeof(IndirectCommand),
                      &commandBuf,
                      &commandOfs);
            GL_UseProgram(depthLayeredProgram);
            GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(2) | GLS_INSTANCED_ATTRIBS(1));
            GL_BindBufferRange(GL_SHADER_STORAGE_BUFFER,
                               7,
                               drawBuf,
                               reinterpret_cast<GLintptr>(drawOfs),
                               static_cast<GLsizeiptr>(drawBytes));
            GL_BindBuffer(GL_ARRAY_BUFFER, entryBuf);
            GL_VertexAttribIPointerFunc(0, 1, GL_UNSIGNED_INT, 0, entryOfs);
            GL_BindBuffer(GL_ARRAY_BUFFER, gl_bmodel_vbo);
            GL_VertexAttribPointerFunc(1, 3, GL_FLOAT, GL_FALSE, sizeof(glvert_t), nullptr);
            GL_BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibuf);
            GL_BindBuffer(GL_DRAW_INDIRECT_BUFFER, commandBuf);
            // geomodphys: the world's command (the first) with the carved world's discard, the brushes' as before
            const za::SizeT holed = worldCount && worldHoles && depthHolesLayeredProgram ? 1 : 0;
            if (holed)
            {
                GL_UseProgram(depthHolesLayeredProgram);
                GL_MultiDrawElementsIndirectFunc(GL_TRIANGLES, GL_UNSIGNED_INT, commandOfs, 1, sizeof(IndirectCommand));
                GL_UseProgram(depthLayeredProgram);
            }
            if (cs.commands.size() > holed)
            {
                GL_MultiDrawElementsIndirectFunc(GL_TRIANGLES,
                                                 GL_UNSIGNED_INT,
                                                 commandOfs + holed * sizeof(IndirectCommand),
                                                 static_cast<GLsizei>(cs.commands.size() - holed),
                                                 sizeof(IndirectCommand));
            }
        }
    }

    if (aliases && !aliasCasters.empty())
    {
        QVR_PROFILE("shadow alias draw");
        profile::begin("shadow caster faces", false); // which faces each caster reaches
        cs.layered.clear();
        cs.holey.clear();
        cs.holeyBits.clear();
        for (za::SizeT i = 0; i < aliasCasters.size(); i++)
        {
            entity_t* e    = aliasCasters[i];
            unsigned  bits = visible;
            // Posed casters are culled later against their animated bounds.
            if (!cs.posed[i])
            {
                bits              = 0;
                const bool  view  = VR_IsViewEntity(e);
                const float reach = view ? viewEntityReach(e) : 0.f;
                vec3_t      mins, maxs;
                R_GetEntityBounds(e, mins, maxs);
                for (int face = 0; face < numViews; face++)
                {
                    if ((visible & (1u << face)) && (!view || sphereInView(planes[face], e->origin, reach)) &&
                        !R_CullBoxPlanes(planes[face], mins, maxs))
                    {
                        bits |= 1u << face;
                    }
                }
            }
            if (!bits)
            {
                continue;
            }
            for (unsigned b = bits; b; b &= b - 1u)
            {
                modelsDrawn++; // a draw per face, as a face at a time
            }
            if (e->model->flags & MF_HOLEY)
            {
                cs.holey.pushBack(e);
                cs.holeyBits.pushBack(static_cast<unsigned char>(bits));
            }
            else
            {
                cs.layered.pushBack({e, static_cast<unsigned char>(bits), cs.posed[i]});
            }
        }
        // By model and posed state: depth-only opaque casters bind no skin textures, so all skins of the same model
        // batch into one layered draw (grouped by posed so animated and unposed instances don't interleave).
        za::quickSort(cs.layered.begin(),
                      cs.layered.end(),
                      [](const alias_caster_t& a, const alias_caster_t& b)
        {
            const za::UIntPtrT ma = reinterpret_cast<za::UIntPtrT>(a.e->model);
            const za::UIntPtrT mb = reinterpret_cast<za::UIntPtrT>(b.e->model);
            return ma != mb ? ma < mb : a.posed < b.posed;
        });
        profile::end();
        if (!cs.layered.empty())
        {
            QVR_TRACY_CALL("shadow alias layered draw",
                           R_DrawAliasModelsDepthLayered(cs.layered.data(), static_cast<int>(cs.layered.size()), &vps[0][0][0]));
        }
        // The holey ones a face at a time (glViewport sets every viewport: after the layered draws).
        for (int face = 0; face < numViews && !cs.holey.empty(); face++)
        {
            cs.faceCasters.clear();
            for (za::SizeT i = 0; i < cs.holey.size(); i++)
            {
                if (cs.holeyBits[i] & (1u << face))
                {
                    cs.faceCasters.pushBack(cs.holey[i]);
                }
            }
            if (cs.faceCasters.empty())
            {
                continue;
            }
            za::quickSort(cs.faceCasters.begin(), cs.faceCasters.end(), castersInBatchOrder); // (as a face at a time's)
            const ShadowView& view = views[face];
            glViewport(static_cast<int>(view.at.x), static_cast<int>(view.at.y), static_cast<int>(size), static_cast<int>(size));
            mplane_t savedFrustum[4];
            ZA_MEMCPY(savedFrustum, frustum, sizeof(savedFrustum));
            ZA_MEMCPY(frustum, planes[face], sizeof(planes[face]));
            float savedViewProj[16];
            ZA_MEMCPY(savedViewProj, r_matviewproj, sizeof(savedViewProj));
            ZA_MEMCPY(r_matviewproj, &vps[face][0][0], sizeof(r_matviewproj));
            R_DrawAliasModelsDepth(cs.faceCasters.data(), static_cast<int>(cs.faceCasters.size()));
            ZA_MEMCPY(r_matviewproj, savedViewProj, sizeof(savedViewProj));
            ZA_MEMCPY(frustum, savedFrustum, sizeof(savedFrustum));
        }
    }
}

// Renders a light's views (tiles of `size` texels) in `target`: `worldCount` indices of the world
// (from 0), the brush casters, and the alias casters. faceMask: the views drawn with moving casters
// in them (viewHasCasters), for the world shader to skip the others' lookups (MapLightShadow).
void renderLight(DepthTarget&      target,
                 const glm::vec3&  light,
                 float             radius,
                 const ShadowView* views,
                 int               numViews,
                 float             size,
                 za::SizeT         worldCount,
                 bool              brushes,
                 bool              aliases,
                 unsigned*         faceMask = nullptr,
                 const glm::vec4*  clip     = nullptr)
{
    const glm::vec4 plane = clip ? *clip : glm::vec4{0.f, 0.f, 0.f, 1.f};
    aliasShadowClip       = plane;
    if (clip)
    {
        glEnable(GL_CLIP_DISTANCE0);
    }
    const bool anyGeometry = !indices.empty();
    GLuint     ibuf        = 0;
    GLbyte*    iofs        = nullptr;
    if (anyGeometry)
    {
        GL_Upload(GL_ELEMENT_ARRAY_BUFFER, indices.data(), indices.size() * sizeof(za::U32), &ibuf, &iofs);
    }

    // The brush casters' model matrices, the same for every face.
    za::Vector<glm::mat4>& brushModels = casterScratch.brushModels;
    brushModels.clear();
    if (brushes)
    {
        for (const BrushCaster& b : brushCasters)
        {
            if (!b.e)
            {
                brushModels.pushBack(glm::mat4{1.f});
                continue;
            }
            float m[16];
            // As R_DrawBrushModels draws it: pitch inverted, then the networked scale and
            // offset (ammo and health boxes are drawn at a quarter of their size).
            vec3_t angles{-b.e->angles[0], b.e->angles[1], b.e->angles[2]};
            R_EntityMatrix(m, b.e->origin, angles, b.e->scale);
            VR_BrushTransform(b.e, m);
            glm::mat4& model = brushModels.emplaceBack();
            ZA_MEMCPY(&model[0][0], m, sizeof(m));
        }
    }
    // Skeletal (IK-posed) casters: the alias renderer draws them unculled (their limbs reach past the
    // model's bounds); each face gets them all.
    za::Vector<entity_t*>&     faceCasters = casterScratch.faceCasters;
    za::Vector<unsigned char>& posed       = casterScratch.posed;
    posed.resize(aliasCasters.size());
    for (za::SizeT i = 0; aliases && i < aliasCasters.size(); i++)
    {
        posed[i] = VR_AliasBonePoses(aliasCasters[i], nullptr) != 0;
    }
    avatar::shadowLight(light); // your body's head in this light's shadow (vr_shadow_head)
    worldHoles = worldCount && holesNear(light, radius);
    if (worldHoles)
    {
        VR_GeomodBoxesBind(); // (binding 11: the boxes, as the world's drawn pass reads them)
        holesLights++;
    }

    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    const bool layered = layeredShadows();
    if (layered)
    {
        drawLayered(light, radius, views, numViews, size, worldCount, brushes, aliases, faceMask, plane, ibuf, iofs);
    }
    for (int face = 0; !layered && face < numViews; face++) // a face at a time (vr_shadow_layered 0, or no extension)
    {
        const ShadowView& view = views[face];
        if (!viewVisible(light, view, radius))
        {
            continue;
        }
        glViewport(static_cast<int>(view.at.x), static_cast<int>(view.at.y), static_cast<int>(size), static_cast<int>(size));
        const glm::mat4 vp = viewProj(light, view, size);
        facesDrawn++;
        if (faceMask && viewHasCasters(light, view, size, brushes, aliases, posed))
        {
            *faceMask |= 1u << face;
        }

        if (anyGeometry && (worldCount || (brushes && !brushCasters.empty())))
        {
            GL_UseProgram(depthProgram);
            GL_SetState(GLS_BLEND_OPAQUE | GLS_CULL_NONE | GLS_ATTRIBS(1));
            GL_BindBuffer(GL_ARRAY_BUFFER, gl_bmodel_vbo);
            GL_VertexAttribPointerFunc(0, 3, GL_FLOAT, GL_FALSE, sizeof(glvert_t), nullptr);
            GL_BindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibuf);
            const za::SizeT base = reinterpret_cast<za::UIntPtrT>(iofs) / sizeof(za::U32);
            if (worldCount && worldHoles && depthHolesProgram) // (geomodphys: the carved world's discard)
            {
                GL_UseProgram(depthHolesProgram);
                drawIndices(vp, base, worldCount, plane);
                GL_UseProgram(depthProgram);
            }
            else
            {
                drawIndices(vp, base, worldCount, plane);
            }
            for (za::SizeT i = 0; i < brushModels.size(); i++)
            {
                drawIndices(vp * brushModels[i],
                            base + brushCasters[i].first,
                            brushCasters[i].count,
                            glm::transpose(brushModels[i]) * plane);
            }
        }

        if (aliases && !aliasCasters.empty())
        {
            QVR_PROFILE("shadow alias draw");
            // The alias renderer reads the camera's view-projection and frustum: this face's.
            mplane_t savedFrustum[4];
            ZA_MEMCPY(savedFrustum, frustum, sizeof(savedFrustum));
            viewFrustum(light, view, size, frustum);
            // Only the casters in this face: the alias renderer's own cull (R_CullModelForEntity, after
            // it has set the model up) would leave out the rest.
            // The view entities (the hands, the guns) by a wider sphere (viewEntityReach).
            faceCasters.clear();
            for (za::SizeT i = 0; i < aliasCasters.size(); i++)
            {
                entity_t* e = aliasCasters[i];
                if (posed[i] ||
                    (VR_IsViewEntity(e) ? sphereInView(frustum, e->origin, viewEntityReach(e)) : !R_CullModelForEntity(e)))
                {
                    faceCasters.pushBack(e);
                }
            }
            if (!faceCasters.empty())
            {
                // In batch order, as the layered path's: a draw per model and skin, not per change of model (a
                // pile's 135 casters: 1806 draws and 1.16 ms of GPU for 12 faces, ES's path; QUEST_OPTIMISATIONS.md 6b).
                za::quickSort(faceCasters.begin(), faceCasters.end(), castersInBatchOrder);
                float savedViewProj[16];
                ZA_MEMCPY(savedViewProj, r_matviewproj, sizeof(savedViewProj));
                ZA_MEMCPY(r_matviewproj, &vp[0][0], sizeof(r_matviewproj));
                R_DrawAliasModelsDepth(faceCasters.data(), static_cast<int>(faceCasters.size())); // no lighting set up
                modelsDrawn += static_cast<int>(faceCasters.size());
                ZA_MEMCPY(r_matviewproj, savedViewProj, sizeof(savedViewProj));
            }
            ZA_MEMCPY(frustum, savedFrustum, sizeof(savedFrustum));
        }
    }
    if (clip)
    {
        glDisable(GL_CLIP_DISTANCE0);
    }
    aliasShadowClip = glm::vec4{0.f, 0.f, 0.f, 1.f};
}

// grassshade (vr_grass_shadows, a trial): a light's shadow tiles get the grass near the light too (vr_grass.cpp
// drawShadow: depth only, the blades within vr_grass_shadow_radius of the light), so blades shadow the floor, other
// blades and monsters in its light. Flashlight (1): your flashlight's spot tile only. All lights (2, grassshade2):
// every shadowed dynamic light's (a point light's six cube faces, those the light reaches past the near plane), the
// flashlight always and the vr_grass_shadow_lights others nearest you (pickGrassLights).
void grassShadow(DepthTarget&      target,
                 const dlight_t&   l,
                 const ShadowView* views,
                 int               numViews,
                 float             size,
                 const glm::vec3&  center,
                 float             reach)
{
    QVR_PROFILE("shadow grass");
    const glm::vec3 p{l.origin[0], l.origin[1], l.origin[2]};
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    grass::shadowLightBegin();
    for (int v = 0; v < numViews; ++v)
    {
        if (numViews > 1 && !viewVisible(p, views[v], l.radius))
        {
            continue;
        }
        glViewport(static_cast<int>(views[v].at.x),
                   static_cast<int>(views[v].at.y),
                   static_cast<int>(size),
                   static_cast<int>(size));
        const glm::mat4 vp = viewProj(p, views[v], size);
        grass::drawShadow(&vp[0][0], p, center, reach);
    }
}

// ropeshadow (vr_rope_shadows): a light's tiles get the climbable ropes, chains and poles near it (vr_ropeshadow.cpp
// drawTile: their tubes, depth only), after its world, doors and models.
void ropeShadow(DepthTarget&      target,
                const dlight_t&   l,
                const ShadowView* views,
                int               numViews,
                float             size,
                const glm::vec3&  center,
                float             reach,
                bool              flash)
{
    QVR_PROFILE("shadow ropes");
    const glm::vec3 p{l.origin[0], l.origin[1], l.origin[2]};
    GL_BindFramebufferFunc(GL_FRAMEBUFFER, target.fbo);
    for (int v = 0; v < numViews; ++v)
    {
        if (numViews > 1 && !viewVisible(p, views[v], l.radius))
        {
            continue;
        }
        glViewport(static_cast<int>(views[v].at.x),
                   static_cast<int>(views[v].at.y),
                   static_cast<int>(size),
                   static_cast<int>(size));
        const glm::mat4 vp = viewProj(p, views[v], size);
        ropeshadow::drawTile(&vp[0][0], center, reach, l.key, flash);
    }
}

// ----------------------------------------------------------------------------
// Light selection

struct DlightSlot
{
    bool      selected = false; // has a tile in the atlas this frame (wanted, or fading out)
    bool      wanted   = false; // among the vr_shadow_dlights most important this frame
    bool      spot     = false; // one tile round its cone instead of six faces
    bool      seen     = false; // the same light (key) was alive at the last selection
    bool      fresh    = false; // ... and was not: it has just appeared
    int       key      = 0;
    float     held     = 0.f; // seconds it has been wanted (shadowHoldTime)
    float     strength = 0.f; // its shadow's fade, 0..1 (shadowFadeTime)
    float     distFade = 1.f; // less over the last shadowDistanceFade of vr_shadow_distance
    float     size     = 0.f;
    glm::vec2 origin{0.f};
};

// Shadows never switch on or off at once (a light chosen or dropped, a step closer or back): they
// fade over shadowFadeTime; the lights chosen keep their shadows shadowHoldTime (unless far outdone:
// shadowHoldBonus), and lose them only to lights clearly more important (shadowHysteresis); and
// they fade out over the last
// shadowDistanceFade of vr_shadow_distance. A light fading out keeps its tile until faded, past
// the budget by at most shadowFadeExtra lights.
constexpr float shadowFadeTime   = 0.4f;
constexpr float shadowHoldTime   = 1.f;
constexpr float shadowHysteresis = 1.3f;
constexpr float shadowHoldBonus = 2.f; // (on top of the hysteresis, within shadowHoldTime: a far brighter light still wins)
constexpr float shadowDistanceFade = 0.15f;
constexpr int   shadowFadeExtra    = 2;

[[nodiscard]] float distanceFade(float beyond)
{
    // beyond: how far the light's reach is from the viewer (its distance less its radius).
    const float d = za::max(vr_shadow_distance.value, 1.f);
    return za::clamp((d - beyond) / (shadowDistanceFade * d), 0.f, 1.f);
}
using DlightSlots = za::Array<DlightSlot, MAX_DLIGHTS>;
// A new client must not inherit the previous occupant's light selections or fade clock.
struct ShadowHistory
{
    DlightSlots slots{};
    double      lastTime{};
};
seat::PerSeat<ShadowHistory, seat::Lifetime::Client, seat::Replication::Local> shadowHistory{"shadow history"};
// The current seat's (its pass, its views' VR_DlightShadow).
[[nodiscard]] DlightSlots& dlightSlotsNow()
{
    return shadowHistory.get(seat::currentCtx()).slots;
}

// grassshade2: the dlights whose tiles get the grass this frame (grassShadow): Flashlight (vr_grass_shadows 1) your
// flashlight's spot tile; All lights (2) that and the vr_grass_shadow_lights other shadowed lights nearest `eye` (by
// their reach's distance: the light's distance less its radius).
za::Array<bool, MAX_DLIGHTS> grassLights; // seat-shared: picked and used within one shadow-map pass, as dlightSlotsNow()
void pickGrassLights(const SeatCtx& view, const DlightSlots& slots, const glm::vec3& eye)
{
    const int mode = grass::shadowMode();
    int       order[MAX_DLIGHTS];
    float     dist[MAX_DLIGHTS];
    int       n = 0;
    for (int i = 0; i < MAX_DLIGHTS; ++i)
    {
        grassLights[i] = false;
        if (mode == 0 || !slots[i].selected)
        {
            continue;
        }
        const dlight_t& l = view.lights()[i];
        if (slots[i].spot && flashlight::ownsLight(l.key))
        {
            grassLights[i] = true;
            continue;
        }
        if (mode < 2)
        {
            continue;
        }
        const float d  = glm::length(glm::vec3{l.origin[0], l.origin[1], l.origin[2]} - eye) - l.radius;
        int         at = n++;
        for (; at > 0 && dist[at - 1] > d; --at) // (insertion: a few lights)
        {
            order[at] = order[at - 1];
            dist[at]  = dist[at - 1];
        }
        order[at] = i;
        dist[at]  = d;
    }
    const int cap = za::min(n, grass::shadowLightCap());
    for (int k = 0; k < cap; ++k)
    {
        grassLights[order[k]] = true;
    }
}

// ropeshadow: the dlights whose tiles get the ropes this pass (ropeShadow): Flashlight (vr_rope_shadows 1) your
// flashlight's spot tile, All Lights (2) every shadowed dynamic light's; the ropes near them made
// (ropeshadow::beginPass). False: no rope near any.
za::Array<bool, MAX_DLIGHTS> ropeLights; // seat-shared: picked and used within one shadow-map pass, as dlightSlotsNow()
bool                         pickRopeLights(const SeatCtx& view, const DlightSlots& slots)
{
    const int         mode = ropeshadow::mode();
    ropeshadow::Light picked[MAX_DLIGHTS];
    int               n = 0;
    for (int i = 0; i < MAX_DLIGHTS; ++i)
    {
        ropeLights[i] = false;
        if (!slots[i].selected)
        {
            continue;
        }
        const dlight_t&    l     = view.lights()[i];
        ropeshadow::Light& light = picked[n++];
        light.origin             = glm::vec3{l.origin[0], l.origin[1], l.origin[2]};
        light.radius             = l.radius;
        light.key                = l.key;
        light.spot               = slots[i].spot;
        light.flashlight         = light.spot && flashlight::ownsLight(l.key);
        light.ropes              = mode >= 2 || (mode == 1 && light.flashlight);
        ropeLights[i]            = light.ropes;
    }
    return ropeshadow::beginPass(picked, n);
}

// A dynamic light's world casters (collectWorld; vr_shadow_caster_cache), kept while the light's sphere stays inside
// the one they were collected for (the world does not move): a light that moved or grew out of it is collected again,
// worldCasterMargin units wider, so that the next frames' moves stay inside. A light that never changes keeps the
// exact set. The wider set only adds surfaces wholly outside the light's sphere (beyond what it lights, and not between
// it and anything inside): the same shadows.
constexpr float worldCasterMargin = 24.f;
struct WorldCasters
{
    const qmodel_t*     world      = nullptr;
    int                 generation = -1;
    glm::vec3           center{0.f};
    float               reach = -1.f; // collected for: the world's surfaces within `reach` of `center` (-1: none yet)
    za::Vector<za::U32> indices;
};
za::Array<WorldCasters, MAX_DLIGHTS> worldCasters; // by cl_dlights slot
int casterCacheOverride = -1; // vr_shadow_layered_check casters: the mode it draws with (-1: vr_shadow_caster_cache's)

// The world's casters of dynamic light `slot` (its sphere: center, reach) into `indices`.
void collectWorldCached(int slot, const glm::vec3& center, float reach)
{
    WorldCasters& wc = worldCasters[slot];
    const float mode = casterCacheOverride >= 0 ? static_cast<float>(casterCacheOverride) : vr_shadow_caster_cache.value;
    if (mode <= 0.f)
    {
        wc.reach = -1.f;
        collectWorld(cl.worldmodel->nodes, center, reach);
        return;
    }
    if (mode < 2.f && wc.world == cl.worldmodel && wc.generation == worldGeneration() && wc.reach >= 0.f &&
        glm::distance(center, wc.center) + reach <= wc.reach)
    {
        indices = wc.indices;
        return;
    }
    // Collected before: a light that moves, grows or comes and goes here. (vr_shadow_layered_check's "casters": the
    // wider set collected every frame, compared with the exact one's.)
    const bool changed = wc.reach >= 0.f || mode >= 2.f;
    wc.world           = cl.worldmodel;
    wc.generation      = worldGeneration();
    wc.center          = center;
    wc.reach           = reach + (changed ? worldCasterMargin : 0.f);
    collectWorld(cl.worldmodel->nodes, wc.center, wc.reach);
    wc.indices = indices;
}

// Spot lights (lighting::dlightSpot): valid while the slot holds the same light (its key and
// death time).
struct Spot
{
    int       key = 0;
    float     die = -1.f;
    glm::vec3 dir{1.f, 0.f, 0.f};
    float     cosInner = 1.f, cosOuter = 1.f;
};
za::Array<Spot, MAX_DLIGHTS> spots;

[[nodiscard]] const Spot* spotOf(int index)
{
    if (index < 0 || index >= MAX_DLIGHTS)
    {
        return nullptr;
    }
    const Spot& s = spots[index];
    return s.key == cl_dlights[index].key && s.die == cl_dlights[index].die ? &s : nullptr;
}

// The tangent of a spot's shadow tile's half angle: its outer cone, and a little more (the
// normal offset and the filter reach past the cone's edge).
[[nodiscard]] float spotSpread(const Spot& s)
{
    const float c = za::clamp(s.cosOuter, 0.1f, 1.f);
    return za::sqrt(1.f - c * c) / c * 1.06f + 0.01f;
}

// Lights marked to cast no shadow (lighting::dlightNoShadow): valid while the slot holds the same
// light (its key and death time).
struct NoShadow
{
    int   key         = 0;
    float die         = -1.f;
    bool  cutoutsOnly = false; // (lighting::dlightPastCutouts: shadowed, but not by the cut-out faces)
};
za::Array<NoShadow, MAX_DLIGHTS> noShadows;
za::Array<NoShadow, MAX_DLIGHTS> rigLights; // (lighting::dlightRig: the same key and death time; C4v)

// A map light's shadow as one seat sees it (splitshadow: each splitscreen seat chooses, holds and fades its own, with
// its own passes' time step; the slot and its cached world depth are shared, kept while any seat in play shows it).
struct MapShade
{
    float fade     = 0.f; // 0..1
    float distFade = 1.f; // less over the last shadowDistanceFade of vr_shadow_distance
    float held     = 0.f; // seconds since it was chosen (shadowHoldTime)
    bool  wanted   = false;
};

struct MapSlot
{
    int       light = -1; // index in modellight::mapLights()
    MapShade  shade[seat::maxSeats];
    bool      cached = false; // world depth rendered in staticAtlas
    za::U32   groups = 0;     // ... with the carved world's pieces as they were (groupsStamp)
    bool      stale  = false; // a carve since (its boxes): drawn again once the pieces are in (carveSettled)
    za::U32   seen   = 0;     // ... the pieces' stamp at the last pass, the passes it has held, and those waited
    int       held = 0, waited = 0;
    bool      hasCasters = false;
    unsigned  faceMask   = 0x3fu; // the faces its moving casters were drawn in this frame (bit 0 +x .. bit 5 -z)
    glm::vec2 staticOrigin{0.f};
    glm::vec2 origin{0.f}; // this frame's moving casters, in the atlas
    // The world's casters (collectWorld) of the light at worldPos: the world does not move, so a carve's redraw
    // takes them as they are (the slots are emptied with the world and its generation). worldReach -1: none yet.
    glm::vec3           worldPos{0.f};
    float               worldReach = -1.f;
    za::Vector<za::U32> world;
};
// Whether a cached slot's world depth is to be drawn again now: a carve near its light since (its boxes, or the pieces'
// stamp `groups`), and its pieces in -- their vertices are written over a few frames after the boxes: until the stamp
// has held for 4 passes (16 at most: a drill never lets it) the depth from before stays, so a carve is one redraw.
[[nodiscard]] bool carveSettled(MapSlot& s, za::U32 groups)
{
    if (!s.stale && groups == s.groups)
    {
        return false;
    }
    s.held = groups == s.seen ? s.held + 1 : 0;
    s.seen = groups;
    s.waited++;
    return s.held >= 4 || s.waited >= 16;
}

za::Vector<MapSlot> mapSlots;
float               mapSlotSize     = 0.f;
const qmodel_t*     slotsWorld      = nullptr;
int                 slotsGeneration = -1;
// seat-shared: indexed by seat (lighting::mapSlotStats: each seat's passes' counts, a test's)
za::Array<lighting::MapSlotStats, seat::maxSeats> mapStats;

// A light to shadow, and how much it matters (the greater the more).
struct Candidate
{
    int   index;
    float score;
};

// A block to pack into the shadow atlas (see pack, "Atlas packing").
struct Request
{
    float      size;
    glm::vec2* origin;
    float*     packedSize;                // the face size it was packed at, if wanted
    float      columns = 3.f, rows = 2.f; // in faces: a point light's 3 x 2, a spot light's one tile
};

// The shadowed lights' choice and packing, each frame (the main thread).
struct ShadowScratch
{
    za::Vector<Candidate> dlightCandidates; // (selectDlights)
    za::Vector<Candidate> dlightFading;     // (selectDlights: their strength as the score)
    za::Vector<Candidate> mapCandidates;    // the map lights near the viewer
    za::Vector<Request>   requests;         // the faces packed into the atlas
    za::Vector<Request>   estimate;         // a map's lights' faces at once (atlasEstimate)
    BrushCandidates       brushCandidates;  // the frame's brush entities (VR_RenderShadowMaps: an AD map has hundreds)
    auto                  members()
    {
        return qvr::mem::list(dlightCandidates, dlightFading, mapCandidates, requests, estimate, brushCandidates);
    }
};
mem::Scratch<ShadowScratch> shadowScratch{"shadow lights"};

[[nodiscard]] float pow2Floor(float v)
{
    return za::exp2(za::floor(za::log2(za::max(v, 1.f))));
}

// The viewer's PVS, or null for everything visible (Mod_LeafPVS decompresses it on every call). Within a view through a
// teleporter, its camera's (`eye`: the shadow pass is the camera's, shadowonce), not the gate view's leaf.
[[nodiscard]] const byte* viewPVS(const glm::vec3& eye)
{
    mleaf_t* leaf = portals::viewing() ? Mod_PointInLeaf(const_cast<float*>(&eye.x), cl.worldmodel) : r_viewleaf;
    if (!leaf || leaf->contents == CONTENTS_SOLID)
    {
        return nullptr;
    }
    return Mod_LeafPVS(leaf, cl.worldmodel);
}

bool lightVisible(const glm::vec3& p, const byte* vis)
{
    if (!vis)
    {
        return true;
    }
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf  = Mod_PointInLeaf(v, cl.worldmodel);
    const int      index = static_cast<int>(leaf - cl.worldmodel->leafs) - 1;
    if (index < 0)
    {
        return true;
    }
    return (vis[index >> 3] & (1 << (index & 7))) != 0;
}

void selectDlights(const SeatCtx& view, DlightSlots& slots, const glm::vec3& eye, float dt)
{
    const int              maxShadowed = static_cast<int>(vr_shadow_dlights.value);
    const float            maxSize     = pow2Floor(za::clamp(vr_shadow_dlight_size.value, 64.f, 2048.f));
    za::Vector<Candidate>& candidates  = shadowScratch.dlightCandidates;
    za::Vector<Candidate>& fading      = shadowScratch.dlightFading;
    candidates.clear();
    fading.clear();
    for (int i = 0; i < MAX_DLIGHTS; i++)
    {
        const dlight_t& l     = view.lights()[i];
        DlightSlot&     slot  = slots[i];
        const bool      alive = l.die >= view.client().time && l.radius > 0.f && l.spawn <= view.client().time;
        if (!alive || maxShadowed <= 0 || (slot.seen && slot.key != l.key))
        {
            // Gone (or another light in its place): its shadow goes with it.
            slot = DlightSlot{};
            if (!alive || maxShadowed <= 0)
            {
                continue;
            }
        }
        slot.fresh = !slot.seen;
        slot.seen  = true;
        slot.key   = l.key;
        const glm::vec3 p{l.origin[0], l.origin[1], l.origin[2]};
        const float     dist = glm::distance(p, eye);
        slot.distFade        = distanceFade(dist - l.radius);
        // Muzzle flashes are brief and right by the viewer's gun: last, if at all.
        const bool muzzle   = l.key == view.client().viewentity && l.die - view.client().time <= 0.11;
        const bool eligible = !(noShadows[i].key == l.key && noShadows[i].die == l.die && !noShadows[i].cutoutsOnly) &&
                              slot.distFade > 0.f && !(muzzle && !vr_shadow_muzzleflash.value);
        if (!eligible)
        {
            slot.wanted = false;
            slot.held   = 0.f;
            if (slot.selected && slot.strength > 0.f)
            {
                fading.pushBack({i, slot.strength});
            }
            else
            {
                slot.selected = false;
                slot.strength = 0.f;
            }
            continue;
        }
        // Importance: the angular size of its light's reach (what it lights, as the viewer sees
        // it), not the distance alone.
        float score = l.radius / za::max(dist, l.radius * 0.25f);
        if (muzzle)
        {
            score *= 0.25f;
        }
        if (slot.wanted)
        {
            score *= shadowHysteresis;
            if (slot.held < shadowHoldTime)
            {
                score *= shadowHoldBonus; // kept a while once chosen (unless far outdone)
            }
        }
        candidates.pushBack({i, score});
    }
    za::quickSort(candidates.begin(), candidates.end(), [](auto& a, auto& b) { return a.score > b.score; });

    // The rest fade out, the brightest few keeping their tiles until faded.
    for (za::SizeT c = static_cast<za::SizeT>(za::max(maxShadowed, 0)); c < candidates.size(); c++)
    {
        DlightSlot& slot = slots[candidates[c].index];
        slot.wanted      = false;
        slot.held        = 0.f;
        if (slot.selected && slot.strength > 0.f)
        {
            fading.pushBack({candidates[c].index, slot.strength});
        }
        else
        {
            slot.selected = false;
            slot.strength = 0.f;
        }
    }
    if (candidates.size() > static_cast<za::SizeT>(za::max(maxShadowed, 0)))
    {
        candidates.resize(static_cast<za::SizeT>(za::max(maxShadowed, 0)));
    }
    za::quickSort(fading.begin(), fading.end(), [](auto& a, auto& b) { return a.score > b.score; });
    const float step = dt / shadowFadeTime;
    for (za::SizeT f = 0; f < fading.size(); f++)
    {
        DlightSlot& slot = slots[fading[f].index];
        slot.strength    = f < static_cast<za::SizeT>(shadowFadeExtra) ? za::max(0.f, slot.strength - step) : 0.f;
        slot.selected    = slot.strength > 0.f;
    }

    for (const Candidate& c : candidates)
    {
        const int   i    = c.index;
        DlightSlot& slot = slots[i];
        // A light that has just appeared (an explosion, a muzzle flash) has its shadow at once; one
        // that was there unshadowed fades its in.
        slot.strength = slot.fresh ? 1.f : za::min(1.f, slot.strength + step);
        slot.held     = slot.wanted ? slot.held + dt : 0.f;
        slot.wanted   = true;
        // DarkPlaces' level of detail: about a texel per unit of radius close by, less farther. A
        // spot light's one tile gets twice a face's size (still a third of a cube's texels, over
        // its narrow cone).
        const dlight_t& l       = view.lights()[i];
        const bool      spot    = spotOf(i) != nullptr && spotSpread(*spotOf(i)) < 2.f;
        const float     tileMax = spot ? za::min(2.f * maxSize, 2048.f) : maxSize;
        const float     dist    = glm::distance(geom::vec(l.origin), eye);
        const float     want    = l.radius * vr_shadow_precision.value / za::sqrt(za::max(1.f, dist / l.radius)) *
                                  (spot ? 2.f : 1.f);
        float           size    = za::clamp(pow2Floor(want), 64.f, tileMax);
        if (slot.selected && slot.spot == spot && slot.size > 0.f && want > slot.size * 0.7f && want < slot.size * 2.8f)
        {
            size = za::min(slot.size, tileMax); // hysteresis: keep the size unless it is well off
        }
        slot.selected = true;
        slot.spot     = spot;
        slot.size     = size;
    }
}

// The map lights' slots for this map: how many (vr_shadow_maplights for each seat in play: splitshadow), how many
// lights one seat chooses, their size (texels a face).
void mapSlotPlan(int& slots, int& perSeat, float& size)
{
    perSeat = za::max(0, static_cast<int>(vr_shadow_maplights.value));
    size    = pow2Floor(za::clamp(vr_shadow_maplight_size.value, 64.f, 2048.f));
    // The world depth cache: slots of 3 x 2 faces, in at most 8192 x 8192; with vr_shadow_atlas_grow no more than
    // the map has lights (its static atlas no larger than they need).
    const int columns = za::max(1, static_cast<int>(8192.f / (3.f * size)));
    const int rows    = za::max(1, static_cast<int>(8192.f / (2.f * size)));
    const int seats   = za::max(1, seat::inPlay());
    const int lights  = static_cast<int>(modellight::mapLights().size());
    slots             = za::clamp(perSeat * seats, 0, columns * rows);
    if (vr_shadow_atlas_grow.value != 0.f)
    {
        slots = za::min(slots, lights);
    }
    // When the slots cannot hold every light the seats could choose (the 8192 cap: 4 seats at the default 1024
    // faces), each seat chooses an even share, so that no seat's lights wait for another's. One seat: as before.
    if (slots < za::min(perSeat * seats, lights))
    {
        perSeat = za::max(slots / seats, slots > 0 ? 1 : 0);
    }
    perSeat = za::min(perSeat, slots);
}

// The static atlas's size for `used` slots of `size`.
void staticAtlasSize(int used, float size, int& w, int& h)
{
    const int columns = za::max(1, static_cast<int>(8192.f / (3.f * size)));
    w                 = static_cast<int>(3.f * size) * za::min(columns, used);
    h                 = static_cast<int>(2.f * size) * ((used + columns - 1) / columns);
}

// The atlas's width: vr_shadow_atlas, at most 8192, the driver's largest texture, and 4096 in GL safe mode
// (vr_glsafe.cpp).
[[nodiscard]] int atlasWidth()
{
    const float atlasMax = VR_GLSafeOff(VR_GLSAFE_SHADOW_ATLAS)
                               ? 4096.f
                               : static_cast<float>(za::clamp(gl_max_texture_size, 1024, 8192));
    return static_cast<int>(pow2Floor(za::clamp(vr_shadow_atlas.value, 1024.f, atlasMax)));
}

// The map lights seat `me` (the pass's) chooses, holds and fades, dt its own passes' time step. The slots (and their
// cached world depth) are every seat's: a light another seat chose shares its slot.
void selectMapLights(const glm::vec3& eye, float dt, const int me)
{
    int   slots  = 0;
    int   wanted = 0;
    float size   = 0.f;
    mapSlotPlan(slots, wanted, size);
    const int columns = za::max(1, static_cast<int>(8192.f / (3.f * size)));

    if (cl.worldmodel != slotsWorld || worldGeneration() != slotsGeneration || size != mapSlotSize ||
        static_cast<int>(mapSlots.size()) != slots)
    {
        mapSlots.clear();
        mapSlots.resize(static_cast<za::SizeT>(slots), MapSlot{});
        mapSlotSize     = size;
        slotsWorld      = cl.worldmodel;
        slotsGeneration = worldGeneration();
        for (int s = 0; s < slots; s++)
        {
            mapSlots[s].staticOrigin = {static_cast<float>(s % columns) * 3.f * size,
                                        static_cast<float>(s / columns) * 2.f * size};
        }
    }
    if (mapSlots.empty())
    {
        destroy(staticAtlas);
        return;
    }

    // The lights whose light reaches near the viewer (and that the viewer's leaf can see), the
    // brightest there first; the ones already shown keep their place unless clearly beaten.
    const auto&            lights     = modellight::mapLights();
    const byte*            vis        = viewPVS(eye);
    za::Vector<Candidate>& candidates = shadowScratch.mapCandidates;
    candidates.clear();
    for (int i = 0; i < static_cast<int>(lights.size()); i++)
    {
        const auto& l     = lights[i];
        const float dist  = glm::distance(l.pos, eye);
        const float reach = l.value / l.scale;
        if (dist > reach + 128.f || dist - reach > vr_shadow_distance.value || !lightVisible(l.pos, vis))
        {
            continue;
        }
        // Its light at the viewer (and a little round): positive, so that the hysteresis's factor
        // favours the ones shown.
        float score = za::max(1.f, l.value + 128.f - dist * l.scale);
        for (const MapSlot& s : mapSlots)
        {
            if (s.light == i && s.shade[me].wanted)
            {
                score *= shadowHysteresis;
                if (s.shade[me].held < shadowHoldTime)
                {
                    score *= shadowHoldBonus; // kept a while once chosen (unless far outdone)
                }
            }
        }
        candidates.pushBack({i, score});
    }
    za::quickSort(candidates.begin(), candidates.end(), [](auto& a, auto& b) { return a.score > b.score; });
    if (static_cast<int>(candidates.size()) > wanted)
    {
        candidates.resize(static_cast<za::SizeT>(wanted));
    }

    for (MapSlot& s : mapSlots)
    {
        s.shade[me].wanted = za::anyOf(candidates.begin(), candidates.end(), [&](auto& c) { return c.index == s.light; });
        for (int k = 0; k < seat::maxSeats; k++)
        {
            if (k != me && !seat::plays(k))
            {
                s.shade[k] = MapShade{}; // a seat out of play keeps no light
            }
        }
    }
    for (const Candidate& c : candidates)
    {
        if (za::anyOf(mapSlots.begin(), mapSlots.end(), [&](auto& s) { return s.light == c.index; }))
        {
            continue; // (another seat's slot too: shared, faded in for this one from its own 0)
        }
        for (MapSlot& s : mapSlots)
        {
            if (s.light < 0)
            {
                s.light  = c.index;
                s.cached = false;
                for (MapShade& sh : s.shade)
                {
                    sh = MapShade{};
                }
                s.shade[me].wanted = true;
                break;
            }
        }
    }
    // Fade in and out (shadowFadeTime); a slot is freed once faded out for every seat (a light chosen meanwhile
    // waits for it).
    for (MapSlot& s : mapSlots)
    {
        if (s.light < 0)
        {
            continue;
        }
        if (s.light >= static_cast<int>(lights.size()))
        {
            s.light = -1;
            continue;
        }
        const auto& l  = lights[s.light];
        MapShade&   sh = s.shade[me];
        sh.distFade    = distanceFade(glm::distance(l.pos, eye) - l.value / l.scale);
        sh.held        = sh.wanted ? sh.held + dt : 0.f;
        sh.fade        = za::clamp(sh.fade + (sh.wanted ? dt : -dt) / shadowFadeTime, 0.f, 1.f);
        if (!za::anyOf(s.shade, s.shade + seat::maxSeats, [](const MapShade& o) { return o.wanted || o.fade > 0.f; }))
        {
            s.light  = -1;
            s.cached = false;
            mapStats[me].freed++;
        }
    }
}

// ----------------------------------------------------------------------------
// Atlas packing (the blocks: Request)

// Rows of blocks (a point light's 3 x 2 faces, a spot light's one tile), tallest first; when they
// do not fit, everything is halved and packed again (as DarkPlaces does), down to 32-texel faces.
// Returns the scale they were all packed at, 0 if they did not fit (atlasSize wide, atlasHeight tall).
float pack(za::Vector<Request>& requests, int atlasSize, int atlasHeight)
{
    za::quickSort(requests.begin(), requests.end(), [](auto& a, auto& b) { return a.size * a.rows > b.size * b.rows; });
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
    for (float scale = 1.f; scale >= 1.f / 16.f; scale *= 0.5f)
    {
        float x = 0.f, y = 0.f, rowHeight = 0.f;
        bool  fits = true;
        for (Request& r : requests)
        {
            const float s = za::max(32.f, r.size * scale);
            if (x + r.columns * s > static_cast<float>(atlasSize))
            {
                x = 0.f;
                y += rowHeight;
                rowHeight = 0.f;
            }
            if (y + r.rows * s > static_cast<float>(atlasHeight))
            {
                fits = false;
                break;
            }
            *r.origin = {x, y};
            x += r.columns * s;
            rowHeight = za::max(rowHeight, r.rows * s);
        }
        if (fits)
        {
            for (const Request& r : requests)
            {
                if (r.packedSize)
                {
                    *r.packedSize = za::max(32.f, r.size * scale);
                }
            }
            return scale;
        }
    }
    return 0.f;
}

// The texel rows pack's rows take at full size, atlasSize wide however tall (nothing written).
[[nodiscard]] float packRows(za::Vector<Request>& requests, int atlasSize)
{
    za::quickSort(requests.begin(), requests.end(), [](auto& a, auto& b) { return a.size * a.rows > b.size * b.rows; });
    float x = 0.f, y = 0.f, rowHeight = 0.f;
    for (const Request& r : requests)
    {
        const float s = za::max(32.f, r.size);
        if (x + r.columns * s > static_cast<float>(atlasSize))
        {
            x = 0.f;
            y += rowHeight;
            rowHeight = 0.f;
        }
        x += r.columns * s;
        rowHeight = za::max(rowHeight, r.rows * s);
    }
    return y + rowHeight;
}

// ----------------------------------------------------------------------------
// Atlas sizes (vr_shadow_atlas_grow)

// The atlas is as tall as the map needs, not always square (8192 x 8192, 256 MB, mostly unused). At a map's load it is
// sized for its lights: as many map light slots as it has lights, the dynamic lights' budget at a typical face, the
// flashlight's tile. It grows (in 32 MB bands, to what this map's frames have needed) only at moments a frame's hitch
// goes unfelt: the menu or console up, paused, the intermission, dead. Making a texture that size takes the driver
// 5-9 ms, a hitch mid-fight (archive/ROUND22.md, "Shadow atlas on demand"). Until then a frame that needs more packs
// its faces smaller, as an over-full atlas always did. The static atlas has a slot per map light at most
// (selectMapLights). vr_shadow_atlas_grow 0: as tall as wide, as before.
constexpr int   atlasBandTexels   = 8 * 1024 * 1024; // 32 MB of D32F
constexpr float typicalDlightSize = 256.f; // a muzzle flash's, a rocket's, an explosion's face near you (selectDlights)

struct AtlasGrowth
{
    const qmodel_t* world      = nullptr; // the map the atlas was sized for: a new one is sized again
    int             generation = -1;      // (the same model can hold another map: worldGeneration)
    int             grows      = 0;       // this map's growths
    float           lastMs     = 0.f;     // the last one's cost (vr_shadow_stats: synced with the GPU, with a clear)
    float           used       = 0.f;     // the rows this frame's faces needed (packed into the full square)
    float           peak       = 0.f;     // and the most this map
    int             squeezed   = 0;       // this map's frames packed smaller for want of rows
};
AtlasGrowth atlasGrowth;

// Rows rounded up to bands, within the square.
[[nodiscard]] int atlasRows(int width, float rows)
{
    const int band = za::clamp(atlasBandTexels / width, 256, width);
    return za::clamp((static_cast<int>(rows) + band - 1) / band * band, band, width);
}

// What the map's lights could ask for at once, packed (the rows): `slots` map light slots of `slotSize`.
[[nodiscard]] float atlasEstimateFor(int width, za::SizeT slots, float slotSize)
{
    za::Vector<Request>& requests = shadowScratch.estimate;
    requests.clear();
    for (za::SizeT i = 0; i < slots; i++)
    {
        requests.pushBack({slotSize, nullptr, nullptr});
    }
    const int   dlights = za::clamp(static_cast<int>(vr_shadow_dlights.value), 0, MAX_DLIGHTS);
    const float maxSize = pow2Floor(za::clamp(vr_shadow_dlight_size.value, 64.f, 2048.f));
    for (int i = 0; i < dlights; i++)
    {
        requests.pushBack({za::min(typicalDlightSize, maxSize), nullptr, nullptr});
    }
    if (dlights > 0 && vr_flashlight_shadows.value != 0.f)
    {
        requests.pushBack({za::min(2.f * maxSize, 2048.f), nullptr, nullptr, 1.f, 1.f});
    }
    return packRows(requests, width);
}

[[nodiscard]] float atlasEstimate(int width)
{
    return atlasEstimateFor(width, mapSlots.size(), mapSlotSize);
}

// A moment a frame's hitch goes unfelt.
[[nodiscard]] bool hitchHidden()
{
    return key_dest != key_game || cl.paused || cl.intermission || cl.stats[STAT_HEALTH] <= 0;
}

// The atlas, vr_shadow_atlas wide; usedRows: this frame's faces packed into the full square.
[[nodiscard]] bool ensureAtlas(int width, float usedRows)
{
    const bool newMap = atlasGrowth.world != cl.worldmodel || atlasGrowth.generation != worldGeneration();
    if (newMap)
    {
        atlasGrowth            = AtlasGrowth{};
        atlasGrowth.world      = cl.worldmodel;
        atlasGrowth.generation = worldGeneration();
    }
    atlasGrowth.used = usedRows;
    atlasGrowth.peak = za::max(atlasGrowth.peak, usedRows);
    int  height      = width;
    bool grow        = false;
    if (vr_shadow_atlas_grow.value != 0.f)
    {
        if (newMap || !atlas.tex || atlas.width != width)
        {
            height = atlasRows(width, za::max(atlasEstimate(width), atlasGrowth.peak));
        }
        else
        {
            height           = atlas.height;
            const int wanted = atlasRows(width, atlasGrowth.peak);
            if (wanted > height && hitchHidden())
            {
                height = wanted;
                grow   = true;
            }
        }
    }
    else
    {
        grow = atlas.tex && atlas.width == width && atlas.height < width;
    }
    double start = 0.0;
    if (grow && vr_shadow_stats.value != 0.f)
    {
        glFinish(); // timed up to the GPU having made and cleared it
    }
    start = Sys_DoubleTime();
    if (!ensure(atlas, width, height, "shadow atlas"))
    {
        return false;
    }
    if (grow)
    {
        if (vr_shadow_stats.value != 0.f)
        {
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, atlas.fbo);
            glDisable(GL_SCISSOR_TEST);
            GL_SetState(glstate & ~GLS_NO_ZWRITE);
            GL_ClearDepthfFunc(0.f);
            glClear(GL_DEPTH_BUFFER_BIT);
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
            glFinish();
        }
        atlasGrowth.lastMs = static_cast<float>((Sys_DoubleTime() - start) * 1000.0);
        atlasGrowth.grows++;
        if (vr_shadow_stats.value != 0.f)
        {
            Con_Printf("shadow atlas: grew to %d x %d (%d MB) in %.2f ms\n",
                       atlas.width,
                       atlas.height,
                       atlas.width / 1024 * (atlas.height / 256),
                       atlasGrowth.lastMs);
        }
    }
    return true;
}

// Two lights, one traversal each: paired source/exit cube maps, 256-unit tiles at most.
// Never overwrite a native dlight slot or let a virtual light recurse through another portal.
struct PortalLight
{
    int                index = -1;
    portals::LightGate gate{};
    glm::vec3          pos{};
    glm::vec2          sourceTile{0.f}, exitTile{0.f};
    float              size = 256.f, score = 0.f;
};
za::Array<PortalLight, 2> portalLights;
int                       portalLightCount = 0;

void selectPortalLights(const glm::vec3& eye)
{
    portalLightCount = 0;
    if (!r_dynamic.value)
    {
        return;
    }
    for (int i = 0; i < MAX_DLIGHTS; i++)
    {
        const dlight_t& l = cl_dlights[i];
        if (l.radius <= 0.f || l.die < cl.time || l.spawn > cl.time)
        {
            continue;
        }
        const glm::vec3    pos{l.origin[0], l.origin[1], l.origin[2]};
        portals::LightGate gates[16];
        const int          count = portals::lightGates(pos, l.radius, gates, 16);
        for (int j = 0; j < count; j++)
        {
            const auto&     gate       = gates[j];
            const glm::vec3 virtualPos = gate.turn * (pos - gate.from) + gate.to;
            bool            visible    = true;
            for (const mplane_t& p : frustum)
            {
                if (!cullToView)
                {
                    break; // (a pass for views through gates too: any light through a gate may be seen)
                }
                if (glm::dot(geom::vec(p.normal), virtualPos) - p.dist + l.radius < 0.f)
                {
                    visible = false;
                    break;
                }
            }
            if (!visible)
            {
                continue;
            }
            // A spotlight must reach some of the aperture; shader clipping handles its exact cone.
            if (const Spot* spot = spotOf(i))
            {
                const glm::vec3 centre = (gate.mins + gate.maxs) * 0.5f;
                const float     reach  = glm::length(gate.maxs - gate.mins) * 0.5f;
                const glm::vec3 d      = centre - pos;
                if (glm::dot(spot->dir, d) + reach <= 0.f)
                {
                    continue;
                }
                const float along = glm::dot(spot->dir, d);
                if (glm::length(d - spot->dir * along) > reach + za::max(along, 0.f) * spotSpread(*spot))
                {
                    continue;
                }
            }
            const float score = l.radius / za::max(glm::distance(virtualPos, eye), l.radius * 0.25f) *
                                (spotOf(i) ? 2.f : 1.f);
            int         at    = portalLightCount;
            if (at == 2)
            {
                at = portalLights[0].score < portalLights[1].score ? 0 : 1;
                if (score <= portalLights[at].score)
                {
                    continue;
                }
            }
            else
            {
                portalLightCount++;
            }
            portalLights[at] = {i, gate, virtualPos, {}, {}, 256.f, score};
        }
    }
}

void renderPortalLight(PortalLight& l, const BrushCandidates& candidates)
{
    const dlight_t& source = cl_dlights[l.index];
    const glm::vec3 origin{source.origin[0], source.origin[1], source.origin[2]};
    const int       own = source.key > 0 && source.key < cl.num_entities ? source.key : 0;
    mplane_t        saved[4];
    ZA_MEMCPY(saved, frustum, sizeof(saved));
    // Source occlusion is evaluated at the entry point, before the source's backing wall.
    // These tiles cannot be culled by the destination camera.
    for (mplane_t& p : frustum)
    {
        p.dist = -1e9f;
    }
    ShadowView views[6];
    indices.clear();
    collectWorld(cl.worldmodel->nodes, origin, source.radius);
    za::SizeT worldCount = indices.size();
    collectBrushes(candidates, origin, source.radius, false);
    collectAliases(origin, source.radius, own, source.key != cl.viewentity, true);
    renderLight(atlas, origin, source.radius, views, cubeViews(l.sourceTile, l.size, views), l.size, worldCount, true, true);
    ZA_MEMCPY(frustum, saved, sizeof(saved));
    const glm::vec3 normal = l.gate.turn * -l.gate.normal;
    const glm::vec4 clip{normal, -glm::dot(normal, l.gate.to)};
    indices.clear();
    collectWorld(cl.worldmodel->nodes, l.pos, source.radius);
    worldCount = indices.size();
    collectBrushes(candidates, l.pos, source.radius, false);
    collectAliases(l.pos, source.radius, own, source.key != cl.viewentity, true);
    renderLight(atlas, l.pos, source.radius, views, cubeViews(l.exitTile, l.size, views), l.size, worldCount, true, true, nullptr, &clip);
}

bool frameEnabled  = false;
int  renderedFrame = -1;
// Splitscreen phase 8: each drawn seat's pass renders its own shadow maps (its eye's lights, its client's dlights,
// casters). seat-shared: the seat the shadow maps were last rendered for
int renderedSeat = 0;
// seat-shared: the last pass's faces were culled to its view (no view through a gate seen to come)
bool renderedCulled = false;
// seat-shared: the passes so far, every seat's (lighting::shadowPasses)
int shadowPassCount = 0;

double lastPrint         = 0.0;   // vr_shadow_stats's last print (VR_RenderShadowMaps)
bool   clipControlWarned = false; // (shadowsSupported: once)

bool shadowsSupported()
{
    bool& warned = clipControlWarned;
    if (!gl_clipcontrol_able)
    {
        if (!warned)
        {
            Con_Warning("VR lighting: shadows need GL_ARB_clip_control\n");
            warned = true;
        }
        return false;
    }
    return true;
}

// vr_shadow_layered_check [repeats] [cache]: this frame's shadow maps drawn a face at a time and layered (vr_shadow_layered),
// `repeats` times each, alternating, timed (CPU: the submission; GPU: timestamps round it, waited for), then once more
// each with the map lights' cached world drawn again too, read back and compared texel by texel (both atlases).
// "cache": as vr_shadow_layered says both times, the casters set up for each light, then once a pass
// (R_AliasDepthCacheBegin). "casters": the dynamic lights' world casters collected exactly, then the wider set kept for a
// moving light (vr_shadow_caster_cache 0, then 2: collectWorldCached).
int  layeredCheckRepeats = 0;
bool layeredCheckCache   = false; // the comparison is the casters' set-up cache off and on
bool layeredCheckCasters = false; // ... the world casters exact and wider
bool setupCacheOn        = true;

void layeredCheck_f()
{
    layeredCheckRepeats = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 500) : 1;
    layeredCheckCache   = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "cache");
    layeredCheckCasters = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "casters");
    if (!gl_viewport_layer_able || !depthLayeredProgram)
    {
        Con_Printf("vr_shadow_layered_check: no layered shadows here (%s), compared with themselves\n",
                   gl_viewport_layer_able ? "no program yet" : "no GL_ARB_shader_viewport_layer_array or AMD/NV one");
    }
}

// An atlas' depth, read back.
void readDepth(const DepthTarget& t, za::Vector<float>& out)
{
    out.resize(static_cast<za::SizeT>(t.width) * static_cast<za::SizeT>(t.height));
    if (out.empty())
    {
        return;
    }
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, t.tex);
    VR_GLGetTexImage(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, GL_FLOAT, out.data());
    GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
}

// Two read-backs compared: texels that differ, the most they differ (and in units in the last place: depths are
// positive floats, so their bits order as they do), and each one's FNV-1a hash.
struct DepthDiff
{
    za::SizeT differ  = 0;
    float     most    = 0.f;
    za::U32   mostUlp = 0u;
    za::U32   hash[2] = {2166136261u, 2166136261u};
};

DepthDiff compareDepth(const za::Vector<float>& a, const za::Vector<float>& b)
{
    DepthDiff  r;
    za::SizeT& differ  = r.differ;
    float&     most    = r.most;
    za::U32&   mostUlp = r.mostUlp;
    za::U32*   hash    = r.hash;
    for (za::SizeT i = 0; i < a.size() && i < b.size(); i++)
    {
        za::U32 ua = 0u, ub = 0u;
        ZA_MEMCPY(&ua, &a[i], sizeof(ua));
        ZA_MEMCPY(&ub, &b[i], sizeof(ub));
        hash[0] = (hash[0] ^ ua) * 16777619u;
        hash[1] = (hash[1] ^ ub) * 16777619u;
        if (ua != ub)
        {
            differ++;
            most    = za::max(most, za::abs(a[i] - b[i]));
            mostUlp = za::max(mostUlp, ua > ub ? ua - ub : ub - ua);
        }
    }
    return r;
}

void printDiff(const char* name, const DepthTarget& t, const DepthDiff& d)
{
    Con_Printf("  %s %dx%d: %zu texels differ (most %g, %u ulp); hashes %08x %08x\n",
               name,
               t.width,
               t.height,
               d.differ,
               d.most,
               d.mostUlp,
               d.hash[0],
               d.hash[1]);
}

template <class Render>
void layeredCheck(const Render& renderAll)
{
    const int repeats   = layeredCheckRepeats;
    layeredCheckRepeats = 0;
    GLuint queries[2]   = {};
    GL_GenQueriesFunc(2, queries);
    double cpu[2] = {}, gpu[2] = {};
    int    calls[2] = {}, faces[2] = {}, models[2] = {}, hits[2] = {}, misses[2] = {};
    R_AliasDepthCacheStats(&hits[0], &misses[0]); // (cleared)
    hits[0] = misses[0] = 0;
    za::Vector<float> depth[2];     // a face at a time: the atlas, the static atlas
    za::Vector<float> layeredDepth; // layered: one, then the other (three read-backs at most)
    DepthDiff         diffs[2];
    for (int r = 0; r <= repeats; r++)
    {
        for (int way = 0; way < 2; way++)
        {
            layeredOverride     = layeredCheckCache || layeredCheckCasters ? -1 : way;
            setupCacheOn        = !layeredCheckCache || way == 1;
            casterCacheOverride = layeredCheckCasters ? (way ? 2 : 0) : -1;
            const bool last     = r == repeats; // the read-back: every atlas drawn again
            if (last)
            {
                for (MapSlot& s : mapSlots)
                {
                    s.cached = false;
                }
            }
            glFinish();
            const int calls0 = vr_profcounts.drawcalls;
            GL_QueryCounterFunc(queries[0], GL_TIMESTAMP);
            const double t0 = Sys_DoubleTime();
            renderAll();
            const double t1 = Sys_DoubleTime();
            int          h = 0, m = 0;
            R_AliasDepthCacheStats(&h, &m);
            hits[way] += h;
            misses[way] += m;
            GL_QueryCounterFunc(queries[1], GL_TIMESTAMP);
            GLuint64 begin = 0, end = 0;
            GL_GetQueryObjectui64vFunc(queries[0], GL_QUERY_RESULT, &begin);
            GL_GetQueryObjectui64vFunc(queries[1], GL_QUERY_RESULT, &end);
            if (!last)
            {
                cpu[way] += (t1 - t0) * 1000.0;
                gpu[way] += static_cast<double>(end - begin) / 1e6;
                calls[way]  = vr_profcounts.drawcalls - calls0;
                faces[way]  = facesDrawn;
                models[way] = modelsDrawn;
                continue;
            }
            if (way == 0)
            {
                readDepth(atlas, depth[0]);
                readDepth(staticAtlas, depth[1]);
                continue;
            }
            readDepth(atlas, layeredDepth);
            diffs[0] = compareDepth(depth[0], layeredDepth);
            readDepth(staticAtlas, layeredDepth);
            diffs[1] = compareDepth(depth[1], layeredDepth);
        }
    }
    layeredOverride     = -1;
    setupCacheOn        = true;
    casterCacheOverride = -1;
    GL_DeleteQueriesFunc(2, queries);
    int dl = 0, spots = 0, ml = 0;
    for (const DlightSlot& s : dlightSlotsNow())
    {
        dl += s.selected ? 1 : 0;
        spots += s.selected && s.spot ? 1 : 0;
    }
    for (const MapSlot& s : mapSlots)
    {
        ml += (s.light >= 0 && s.hasCasters) ? 1 : 0;
    }
    Con_Printf("vr_shadow_layered_check (%d repeats, means; %d dynamic (%d spot), %d portal, %d map lights):\n",
               repeats,
               dl,
               spots,
               portalLightCount,
               ml);
    for (int way = 0; way < 2; way++)
    {
        Con_Printf("  %s: %d draw calls, %d faces, %d model draws (%d set up, %d reused); CPU %.3f ms, GPU %.3f ms\n",
                   layeredCheckCasters ? (way ? "wider casters" : "exact casters")
                   : layeredCheckCache ? (way ? "set up once " : "each light  ")
                   : way               ? "layered     "
                                       : "face at a time",
                   calls[way],
                   faces[way],
                   models[way],
                   misses[way] / (repeats + 1),
                   hits[way] / (repeats + 1),
                   cpu[way] / repeats,
                   gpu[way] / repeats);
    }
    printDiff("atlas", atlas, diffs[0]);
    printDiff("static atlas", staticAtlas, diffs[1]);
}

} // namespace

int lighting::carvedShadowLights()
{
    return holesLights;
}
int lighting::carvedShadowRedraws()
{
    return holesRedraws;
}

void lighting::readbackTest(int& passed, int& failed)
{
    for (const DepthTarget* t : {&atlas, &staticAtlas})
    {
        if (t->tex && t->width > 0)
        {
            GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, t->tex);
            const int same = gfx::readTexImageSame(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, GL_FLOAT, "shadow atlas");
            (same > 0 ? passed : failed)++;
            GL_BindNative(GL_TEXTURE0, GL_TEXTURE_2D, 0);
        }
    }
}

// deeppc2: the load's prewarm (vr_main.cpp prewarmSteps, "shadow atlases"): the two atlases made now at the sizes the
// map's first shadow pass makes them at (were ~15 ms of the second frame drawn, the first with shadows: the static
// atlas's and the atlas's textures). The static one at selectMapLights's slots; the atlas at ensureAtlas's first height
// for a map (its estimate: its own rows are the frame's, none yet). The first pass finds them made, or makes them again
// at the size it wants (a frame asking more rows than the estimate: as before).
void lighting::prepareShadows()
{
    if (!cl.worldmodel || (vr_shadow_dlights.value <= 0.f && vr_shadow_maplights.value <= 0.f) || !shadowsSupported() ||
        !ensureProgram())
    {
        return;
    }
    // (each cleared once, as the frames clear them: the driver gives a texture its memory at its first use, not when
    // it is made)
    const auto clearOnce = [](const DepthTarget& t)
    {
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, t.fbo);
        glDisable(GL_SCISSOR_TEST);
        GL_SetState(glstate & ~GLS_NO_ZWRITE);
        GL_ClearDepthfFunc(0.f);
        glClear(GL_DEPTH_BUFFER_BIT);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    };
    int   slots    = 0;
    int   perSeat  = 0;
    float slotSize = 0.f;
    mapSlotPlan(slots, perSeat, slotSize);
    if (slots > 0)
    {
        int w = 0, h = 0;
        staticAtlasSize(slots, slotSize, w, h);
        if (ensure(staticAtlas, w, h, "shadow static atlas"))
        {
            clearOnce(staticAtlas);
        }
    }
    const int width  = atlasWidth();
    const int height = vr_shadow_atlas_grow.value != 0.f
                           ? atlasRows(width, atlasEstimateFor(width, static_cast<za::SizeT>(slots), slotSize))
                           : width;
    if (ensure(atlas, width, height, "shadow atlas"))
    {
        clearOnce(atlas);
    }
}

// ----------------------------------------------------------------------------
// Engine hooks

// R_SetupView, before R_PushDlights: once per frame (both eyes share it).
extern "C" void VR_RenderShadowMaps(void)
{
    // shadowonce: one pass a seat a frame, at its first view, for all of that seat's views: the eyes, the spectator
    // camera, and the views through teleporters (drawn before their camera's own: the pass is the camera's even then,
    // its lights round portals::cameraOrigin, every face drawn). Each seat has its own client's lights and casters.
    // A pass culled to its view (none through a gate came first) is made again, unculled, should one come after.
    const bool portal  = portals::viewing();
    const auto viewCtx = seat::currentCtx();
    const int  seatNow = viewCtx.index();
    if (renderedFrame == host_framecount && renderedSeat == seatNow && !(portal && renderedCulled))
    {
        return;
    }
    renderedFrame  = host_framecount;
    renderedSeat   = seatNow;
    cullToView     = !portal && portals::viewCount(0) == 0;
    renderedCulled = cullToView;
    ++shadowPassCount;
    QVR_GPU_PROFILE("shadow maps");
    const double cpuStart = Sys_DoubleTime();
    auto&        history  = shadowHistory.get(viewCtx);
    const float  dt       = static_cast<float>(za::clamp(vr_gametime - history.lastTime, 0.0, 0.1));
    history.lastTime      = vr_gametime;

    const glm::vec3 eye = portals::cameraOrigin();
    selectPortalLights(eye);
    // (r_drawworld's cheat-safe test as R_SetupView makes it, after this pass: its flag here was the last view's, false
    // before a session's first view of a world: that frame had no shadows and freed the atlases, the next made them
    // again; deeppc2: the load's prewarm makes them)
    const bool drawWorld = viewCtx.client().maxclients != 1 || r_drawworld.value != 0.f;
    frameEnabled         = (vr_shadow_dlights.value > 0.f || vr_shadow_maplights.value > 0.f || portalLightCount > 0) &&
                           viewCtx.client().worldmodel && drawWorld && shadowsSupported() && ensureProgram();
    if (!frameEnabled)
    {
        for (DlightSlot& s : history.slots)
        {
            s.selected = false;
        }
        mapSlots.clear();
        slotsWorld = nullptr;
        destroy(atlas);
        destroy(staticAtlas);
        return;
    }

    profile::begin("shadow select", false);
    selectDlights(viewCtx, history.slots, eye, dt);
    selectMapLights(eye, dt, seatNow);
    {
        lighting::MapSlotStats& st = mapStats[seatNow];
        st.passes++;
        st.wanted = 0;
        st.full   = 0;
        for (const MapSlot& s : mapSlots)
        {
            if (s.light >= 0 && s.shade[seatNow].wanted)
            {
                st.full += s.shade[seatNow].fade >= 1.f ? 1 : 0;
                if (st.wanted < 8)
                {
                    st.lights[st.wanted] = s.light;
                }
                st.wanted++;
            }
        }
    }

    profile::begin("shadow brush candidates", false);
    BrushCandidates& candidates = shadowScratch.brushCandidates;
    candidates.clear();
    if (portalLightCount > 0 ||
        za::anyOf(history.slots.begin(), history.slots.end(), [](const DlightSlot& s) { return s.selected; }) ||
        za::anyOf(mapSlots.begin(), mapSlots.end(), [&](const MapSlot& s) {
        return s.light >= 0 && (s.shade[seatNow].wanted || s.shade[seatNow].fade > 0.f);
    }))
    {
        collectBrushCandidates(candidates);
    }
    profile::end();

    // Moving casters of the map lights: none near means nothing to draw (and no light entry). Kept
    // for their drawing below. Only this seat's lights (another seat's slot is drawn in its own pass).
    const auto& lights = modellight::mapLights();
    // Shared by dynamic lights and portal views. Map lights keep their own buffers.
    constexpr za::SizeT initialCasters = 64;
    aliasCasters.reserve(initialCasters);
    casterScratch.posed.reserve(initialCasters);
    casterScratch.layered.reserve(initialCasters);
    casterScratch.faceCasters.reserve(initialCasters);
    slotCasters.resize(mapSlots.size());
    for (za::SizeT i = 0; i < mapSlots.size(); i++)
    {
        MapSlot& s   = mapSlots[i];
        s.hasCasters = false;
        if (s.light >= 0 && s.light < static_cast<int>(lights.size()) &&
            (s.shade[seatNow].wanted || s.shade[seatNow].fade > 0.f))
        {
            const auto&  l = lights[s.light];
            SlotCasters& c = slotCasters[i];
            c.swapWithScratch();
            aliasCasters.reserve(initialCasters);
            indices.clear();
            collectAliases(l.pos, l.value / l.scale, 0, true);
            collectBrushes(candidates, l.pos, l.value / l.scale, true);
            s.hasCasters = !aliasCasters.empty() || !brushCasters.empty();
            c.swapWithScratch();
        }
    }

    // Pack this frame's faces.
    const int            atlasSize = atlasWidth();
    za::Vector<Request>& requests  = shadowScratch.requests;
    requests.clear();
    for (DlightSlot& slot : history.slots)
    {
        if (slot.selected)
        {
            requests.pushBack({slot.size, &slot.origin, &slot.size, slot.spot ? 1.f : 3.f, slot.spot ? 1.f : 2.f});
        }
    }
    for (MapSlot& s : mapSlots)
    {
        if (s.light >= 0 && s.hasCasters)
        {
            requests.pushBack({mapSlotSize, &s.origin, nullptr});
        }
    }
    for (int i = 0; i < portalLightCount; i++)
    {
        PortalLight& l = portalLights[i];
        requests.pushBack({l.size, &l.sourceTile, &l.size});
        requests.pushBack({l.size, &l.exitTile, nullptr});
    }
    // What does not fit casts no shadow this frame; the map lights' moving casters must also
    // match their cached world faces' size (not scaled down).
    // The atlas first: as tall as it is grown (vr_shadow_atlas_grow), told the rows these faces want.
    if (!ensureAtlas(atlasSize, packRows(requests, atlasSize)))
    {
        frameEnabled = false;
        return;
    }
    if (atlasGrowth.used > static_cast<float>(atlas.height))
    {
        atlasGrowth.squeezed++;
    }
    const float packScale = pack(requests, atlasSize, atlas.height);
    if (packScale <= 0.f)
    {
        portalLightCount = 0;
    }
    for (DlightSlot& slot : history.slots)
    {
        slot.selected = slot.selected && packScale > 0.f;
    }
    for (MapSlot& s : mapSlots)
    {
        s.hasCasters = s.hasCasters && packScale == 1.f;
    }
    profile::end();
    if (vr_shadow_stats.value >= 2.f)
    {
        // vr_shadow_stats 2: each frame, the shadowed lights and their shadows' strength (+ chosen, - fading out).
        Con_Printf("shadowsel %.3f at %.0f %.0f %.0f: dlights", vr_gametime, eye.x, eye.y, eye.z);
        for (int i = 0; i < MAX_DLIGHTS; i++)
        {
            const DlightSlot& s = history.slots[i];
            if (s.selected)
            {
                Con_Printf(" %d%c%.2f@%.0f%s", s.key, s.wanted ? '+' : '-', s.strength * s.distFade, s.size, s.spot ? "spot" : "");
            }
        }
        Con_Printf("; map lights");
        for (const MapSlot& s : mapSlots)
        {
            if (s.light >= 0)
            {
                const MapShade& sh = s.shade[seatNow];
                Con_Printf(" %d%c%.2f%s", s.light, sh.wanted ? '+' : '-', sh.fade * sh.distFade, s.hasCasters ? "" : "(no casters)");
            }
        }
        Con_Printf("\n");
    }

    if (!mapSlots.empty())
    {
        int w = 0, h = 0;
        staticAtlasSize(static_cast<int>(mapSlots.size()), mapSlotSize, w, h);
        if (staticAtlas.width != w || staticAtlas.height != h)
        {
            for (MapSlot& s : mapSlots)
            {
                s.cached = false;
            }
        }
        if (!ensure(staticAtlas, w, h, "shadow static atlas"))
        {
            mapSlots.clear();
        }
    }

    // Render.
    const bool timing = vr_shadow_stats.value != 0.f;
    if (timing)
    {
        if (!timers[0][0])
        {
            GL_GenQueriesFunc(timerFrames * 2, &timers[0][0]);
        }
        for (int f = 0; f < timerFrames; f++)
        {
            GLint available = 0;
            if (timerPending[f] && (GL_GetQueryObjectivFunc(timers[f][1], GL_QUERY_RESULT_AVAILABLE, &available), available))
            {
                GLuint64 begin = 0, end = 0;
                GL_GetQueryObjectui64vFunc(timers[f][0], GL_QUERY_RESULT, &begin);
                GL_GetQueryObjectui64vFunc(timers[f][1], GL_QUERY_RESULT, &end);
                lastMs          = static_cast<float>(end - begin) / 1e6f;
                timerPending[f] = false;
            }
        }
        if (!timerPending[timerIndex])
        {
            GL_QueryCounterFunc(timers[timerIndex][0], GL_TIMESTAMP);
        }
    }

    GL_BeginGroup("Shadow maps");
    // Everything drawn into the atlases (twice by vr_shadow_layered_check).
    const auto renderAll = [&]()
    {
        R_AliasDepthShare(
            setupCacheOn ? static_cast<int>(vr_shadow_setup_share.value) : 0); // (the check's off way: as before)
        R_AliasDepthCacheBegin(setupCacheOn); // each caster set up once in this pass (r_alias.c)
        facesDrawn  = 0;
        modelsDrawn = 0;
        glEnable(GL_SCISSOR_TEST);

        profile::begin("map light world", true);
        // geomodphys: a carve has the lights reaching a box drawn again, with the discard (worldcells: only those
        // reaching the cells a new box changed, not every light near any box)
        if (geomod::version() != slotsCarveVersion)
        {
            slotsCarveVersion = geomod::version();
            (void)cells::take(slotsCarveCells, slotsCarveTaken);
            int redrawn = 0;
            for (MapSlot& s : mapSlots)
            {
                if (!s.cached || s.light < 0 || s.light >= static_cast<int>(lights.size()))
                {
                    continue;
                }
                const glm::vec3 p = lights[s.light].pos;
                const float     r = lights[s.light].value / lights[s.light].scale;
                if (slotsCarveTaken.meets(p - r, p + r) && holesNear(p, r))
                {
                    s.stale = true;
                    redrawn++;
                }
            }
            cells::noteRebuilt(slotsCarveCells, redrawn);
        }
        // Map lights' world depth, once per light (the world does not move), and again when a carved world's pieces
        // near it did (darksquare).
        for (MapSlot& s : mapSlots)
        {
            if (s.light < 0 || s.light >= static_cast<int>(lights.size()))
            {
                continue;
            }
            const auto&   l      = lights[s.light];
            const za::U32 groups = groupsStamp(l.pos, l.value / l.scale);
            if (s.cached && !carveSettled(s, groups))
            {
                continue;
            }
            holesRedraws += s.cached ? 1 : 0;
            s.groups = s.seen = groups;
            s.stale           = false;
            s.held = s.waited = 0;
            GL_BindFramebufferFunc(GL_FRAMEBUFFER, staticAtlas.fbo);
            glScissor(static_cast<int>(s.staticOrigin.x),
                      static_cast<int>(s.staticOrigin.y),
                      static_cast<int>(3.f * mapSlotSize),
                      static_cast<int>(2.f * mapSlotSize));
            GL_SetState(glstate & ~GLS_NO_ZWRITE);
            GL_ClearDepthfFunc(0.f);
            glClear(GL_DEPTH_BUFFER_BIT);
            const float reach = l.value / l.scale;
            if (s.worldReach == reach && s.worldPos == l.pos)
            {
                indices = s.world;
            }
            else
            {
                indices.clear();
                collectWorld(viewCtx.client().worldmodel->nodes, l.pos, reach);
                s.world      = indices;
                s.worldPos   = l.pos;
                s.worldReach = reach;
            }
            const za::SizeT worldCount = indices.size();
            collectGroups(l.pos, l.value / l.scale);
            // All six faces: the cache must not depend on where the viewer looks.
            mplane_t saved[4];
            ZA_MEMCPY(saved, frustum, sizeof(saved));
            for (mplane_t& p : frustum)
            {
                p.dist = -1e9f;
            }
            ShadowView views[6];
            renderLight(staticAtlas,
                        l.pos,
                        l.value / l.scale,
                        views,
                        cubeViews(s.staticOrigin, mapSlotSize, views),
                        mapSlotSize,
                        worldCount,
                        !brushCasters.empty(),
                        false);
            ZA_MEMCPY(frustum, saved, sizeof(saved));
            s.cached = true;
            mapStats[seatNow].redrawn++;
        }
        profile::end();

        profile::begin("atlas clear", true);
        GL_BindFramebufferFunc(GL_FRAMEBUFFER, atlas.fbo);
        glScissor(0, 0, atlas.width, atlas.height);
        GL_SetState(glstate & ~GLS_NO_ZWRITE);
        GL_ClearDepthfFunc(0.f);
        glClear(GL_DEPTH_BUFFER_BIT);
        glDisable(GL_SCISSOR_TEST);
        profile::end();

        profile::begin("dlight shadows", true);
        pickGrassLights(viewCtx, history.slots, eye);
        const bool ropesNear = pickRopeLights(viewCtx, history.slots);
        // Dynamic lights: the world, doors and lifts, and models.
        for (int i = 0; i < MAX_DLIGHTS; i++)
        {
            if (!history.slots[i].selected)
            {
                continue;
            }
            const dlight_t&   l    = viewCtx.lights()[i];
            const DlightSlot& slot = history.slots[i];
            const glm::vec3   p{l.origin[0], l.origin[1], l.origin[2]};
            // A spot light's casters: those round its cone.
            glm::vec3  center = p;
            float      reach  = l.radius;
            ShadowView views[6];
            int        numViews = 0;
            if (const Spot* spot = spotOf(i); slot.spot && spot)
            {
                spotBounds(p, spot->dir, l.radius, spot->cosOuter, center, reach);
                ShadowView& v = views[numViews++];
                v.fwd         = spot->dir;
                spotFrame(spot->dir, v.right, v.up);
                v.spread = spotSpread(*spot);
                v.at     = slot.origin;
            }
            else
            {
                numViews = cubeViews(slot.origin, slot.size, views);
            }
            profile::begin("dlight casters", false);
            indices.clear();
            profile::begin("dlight world casters", false);
            collectWorldCached(i, center, reach);
            profile::end();
            const za::SizeT worldCount = indices.size();
            profile::begin("dlight brush casters", false);
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: an out-parameter the code fills (it does not follow it)
            collectBrushes(candidates, center, reach, false, !(noShadows[i].key == l.key && noShadows[i].die == l.die));
            profile::end();
            profile::begin("dlight alias casters", false);
            collectAliases(center,
                           reach,
                           l.key > 0 && l.key < viewCtx.client().num_entities ? l.key : 0,
                           l.key != viewCtx.client().viewentity);
            profile::end();
            profile::end();
            renderLight(atlas, p, l.radius, views, numViews, slot.size, worldCount, true, true);
            if (grassLights[i])
            {
                grassShadow(atlas, l, views, numViews, slot.size, center, reach);
            }
            if (ropesNear && ropeLights[i])
            {
                ropeShadow(atlas, l, views, numViews, slot.size, center, reach, slot.spot && flashlight::ownsLight(l.key));
            }
        }

        profile::end();

        profile::begin("portal light shadows", true);
        for (int i = 0; i < portalLightCount; i++)
        {
            renderPortalLight(portalLights[i], candidates);
        }
        profile::end();

        profile::begin("map light shadows", true);
        // Map lights: the moving things only.
        for (za::SizeT i = 0; i < mapSlots.size(); i++)
        {
            MapSlot& s = mapSlots[i];
            if (s.light < 0 || !s.hasCasters || s.light >= static_cast<int>(lights.size()))
            {
                continue;
            }
            const auto&  l = lights[s.light];
            SlotCasters& c = slotCasters[i]; // collected above
            c.swapWithScratch();
            ShadowView views[6];
            s.faceMask = 0u;
            renderLight(atlas,
                        l.pos,
                        l.value / l.scale,
                        views,
                        cubeViews(s.origin, mapSlotSize, views),
                        mapSlotSize,
                        0,
                        true,
                        true,
                        &s.faceMask);
            c.swapWithScratch(); // drawn again by vr_shadow_layered_check
        }

        profile::end();
        R_AliasDepthCacheEnd();
    };
    if (layeredCheckRepeats > 0)
    {
        layeredCheck(renderAll);
    }
    else
    {
        renderAll();
    }

    GL_BindFramebufferFunc(GL_FRAMEBUFFER, 0);
    GL_BindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    GL_EndGroup();

    cpuMs = cpuMs * 0.9f + static_cast<float>((Sys_DoubleTime() - cpuStart) * 1000.0) * 0.1f;
    if (timing)
    {
        if (!timerPending[timerIndex])
        {
            GL_QueryCounterFunc(timers[timerIndex][1], GL_TIMESTAMP);
            timerPending[timerIndex] = true;
        }
        timerIndex = (timerIndex + 1) % timerFrames;

        if (vr_gametime - lastPrint > 1.0)
        {
            lastPrint = vr_gametime;
            int dl = 0, ml = 0;
            for (const DlightSlot& s : history.slots)
            {
                dl += s.selected ? 1 : 0;
            }
            for (const MapSlot& s : mapSlots)
            {
                ml += (s.light >= 0 && s.hasCasters) ? 1 : 0;
            }
            Con_Printf(
                "shadows: %d dynamic, %d map lights, %d faces, %d models; GPU %.2f ms, CPU %.2f ms; atlas %dx%d, static %dx%d "
                "(%d MB), faces want %.0f rows (peak %.0f, %d frames squeezed), %d growths (last %.2f ms)\n",
                dl,
                ml,
                facesDrawn,
                modelsDrawn,
                lastMs,
                cpuMs,
                atlas.width,
                atlas.height,
                staticAtlas.width,
                staticAtlas.height,
                static_cast<int>((static_cast<double>(atlas.width) * atlas.height +
                                  static_cast<double>(staticAtlas.width) * staticAtlas.height) *
                                 4.0 / (1024.0 * 1024.0)),
                atlasGrowth.used,
                atlasGrowth.peak,
                atlasGrowth.squeezed,
                atlasGrowth.grows,
                atlasGrowth.lastMs);
        }
    }
}

namespace
{

// What VR_TuneDlight gave a dynamic light beyond Quake's fields, for DarkPlaces' lights: the ambient
// share (what faces away still gets) and the time its colour fades out over. Valid while the slot
// holds the same light (its key and death time).
struct DlightLook
{
    int   key     = 0;
    float die     = -1.f;
    float ambient = 0.f;
    float fade    = 0.f;
};
DlightLook dlightLooks[MAX_DLIGHTS];

// With DarkPlaces' falloff, a light's minlight is its ambient share (the shaders read it so), and a
// flash's colour fades out. Lights Quake VR does not tune (EF_DIMLIGHT, EF_BRIGHTLIGHT, the powerups'
// glows) get DarkPlaces' brightness for them: 1.5, 3 for the big ones.
void darkplacesLight(int index, gpulight_t* out)
{
    const dlight_t&   dl   = cl_dlights[index];
    const DlightLook& look = dlightLooks[index];
    if (look.key == dl.key && look.die == dl.die)
    {
        out->minlight = look.ambient;
        if (look.fade > 0.f)
        {
            const float k = za::clamp(static_cast<float>((dl.die - cl.time) / look.fade), 0.f, 1.f);
            for (float& c : out->color)
            {
                c *= k;
            }
        }
        return;
    }
    out->minlight = 0.f;
    const float k = dl.radius >= 400.f ? 3.f : 1.5f;
    for (float& c : out->color)
    {
        c *= k;
    }
}

} // namespace

// R_PushDlights, for each dynamic light it sends: its shadow's faces, if it has one.
extern "C" void VR_DlightShadow(int index, gpulight_t* out)
{
    ZA_MEMSET(out->shadow, 0, sizeof(out->shadow));
    ZA_MEMSET(out->shadow2, 0, sizeof(out->shadow2));
    ZA_MEMSET(out->spot, 0, sizeof(out->spot));
    ZA_MEMSET(out->gateplane, 0, sizeof(*out) - offsetof(gpulight_t, gateplane));
    const Spot* spot = spotOf(index);
    if (spot)
    {
        // The cone as the shaders read it: 1 - smoothstep(0, 1, w - dot(xyz, the direction to the point)).
        const float s = 1.f / za::max(spot->cosInner - spot->cosOuter, 1e-3f);
        out->spot[0]  = spot->dir.x * s;
        out->spot[1]  = spot->dir.y * s;
        out->spot[2]  = spot->dir.z * s;
        out->spot[3]  = spot->cosInner * s;
    }
    const DlightSlot* slot = frameEnabled && index >= 0 && index < MAX_DLIGHTS ? &dlightSlotsNow()[index] : nullptr;
    if (slot && slot->selected)
    {
        out->shadow[0] = slot->origin.x;
        out->shadow[1] = slot->origin.y;
        out->shadow[2] = slot->size;
        if (slot->spot && spot)
        {
            out->shadow2[0] = spotSpread(*spot); // one tile round its cone
        }
        // The share its shadow lets through (fading in or out; 0 full shadow).
        out->shadow2[1] = 1.f - za::clamp(slot->strength * slot->distFade, 0.f, 1.f);
    }
    if (vr_dlight_falloff.value != 0.f && index >= 0 && index < MAX_DLIGHTS)
    {
        darkplacesLight(index, out);
    }
    // C4v: a rig light the world's programs skip (vr_rig_lights_world 0: QVR_LITE_RIGNOWORLD; shadow2.w unread for an
    // unshadowed dynamic light); VR_WorldLightsCheck ignores it too
    if (index >= 0 && index < MAX_DLIGHTS && out->shadow[2] == 0.f && rigLights[index].key == cl_dlights[index].key &&
        rigLights[index].die == cl_dlights[index].die && GL_WorldRigLightsOff())
    {
        out->shadow2[3] = -1.f;
    }
}

extern "C" void VR_AliasShadowClip(void)
{
    const GLuint    program = GL_CurrentProgram();
    ShadowClipSent& sent    = shadowClipSent[program % countof(shadowClipSent)];
    if (program && sent.program == program && sent.serial == gl_frameres_serial + 1u && sent.plane == aliasShadowClip &&
        !(r_perf_mask & 32))
    {
        return;
    }
    GL_Uniform4fvFunc(86, 1, &aliasShadowClip[0]);
    sent.program = program;
    sent.serial  = gl_frameres_serial + 1u; // (+1: 0 is no frame's)
    sent.plane   = aliasShadowClip;
}

extern "C" void VR_PushPortalLights(void)
{
    if (!frameEnabled || !r_dynamic.value)
    {
        return;
    }
    for (int i = 0; i < portalLightCount && r_framedata.numlights < MAX_DLIGHTS; i++)
    {
        const PortalLight& l      = portalLights[i];
        const dlight_t&    source = cl_dlights[l.index];
        gpulight_t*        out    = &r_lightbuffer.lights[r_framedata.numlights++];
        ZA_MEMSET(out, 0, sizeof(*out));
        VR_DlightShadow(l.index, out);
        out->radius   = source.radius;
        out->minlight = source.minlight;
        for (int c = 0; c < 3; c++)
        {
            out->pos[c]   = l.pos[c];
            out->color[c] = source.color[c];
        }
        if (vr_dlight_falloff.value != 0.f)
        {
            darkplacesLight(l.index, out);
        }
        const glm::vec3 spot = l.gate.turn * geom::vec(out->spot);
        for (int c = 0; c < 3; c++)
        {
            out->spot[c] = spot[c];
        }
        out->shadow[0] = l.exitTile.x;
        out->shadow[1] = l.exitTile.y;
        out->shadow[2] = l.size;
        ZA_MEMSET(out->shadow2, 0, sizeof(out->shadow2)); // cube maps even for a spotlight
        const glm::vec3 normal = l.gate.turn * -l.gate.normal;
        for (int c = 0; c < 3; c++)
        {
            out->gateplane[c] = normal[c];
            out->gatelo[c]    = l.gate.mins[c];
            out->gatehi[c]    = l.gate.maxs[c];
            for (int row = 0; row < 3; row++)
            {
                out->gateinverse[row][c] = l.gate.turn[row][c];
            }
        }
        out->gateplane[3]     = glm::dot(normal, l.gate.to);
        out->gatelo[3]        = 1.f;
        const glm::vec3 shift = l.gate.from - glm::transpose(l.gate.turn) * l.gate.to;
        for (int row = 0; row < 3; row++)
        {
            out->gateinverse[row][3] = shift[row];
        }
        out->gateshadow[0] = l.sourceTile.x;
        out->gateshadow[1] = l.sourceTile.y;
        out->gateshadow[2] = l.size;
    }
}

void lighting::dlightLook(const dlight_t* dl, float ambient, float fade)
{
    const za::PtrDiffT index = dl - cl_dlights;
    if (index < 0 || index >= MAX_DLIGHTS)
    {
        return;
    }
    dlightLooks[index] = DlightLook{dl->key, dl->die, ambient, fade};
}

void lighting::dlightSpot(const dlight_t* dl, const glm::vec3& dir, float innerDegrees, float outerDegrees)
{
    const za::PtrDiffT index = dl - cl_dlights;
    const float        len   = glm::length(dir);
    if (index < 0 || index >= MAX_DLIGHTS || len < 1e-6f)
    {
        return;
    }
    const float outer = za::clamp(outerDegrees, 1.f, 179.f);
    const float inner = za::clamp(innerDegrees, 0.f, outer - 0.5f);
    spots[index]      = Spot{dl->key, dl->die, dir / len, za::cos(glm::radians(inner)), za::cos(glm::radians(outer))};
}

extern "C" float VR_SpotCone(const gpulight_t* l, const float point[3])
{
    const glm::vec3 axis{l->spot[0], l->spot[1], l->spot[2]};
    const glm::vec3 d{point[0] - l->pos[0], point[1] - l->pos[1], point[2] - l->pos[2]};
    const float     len = glm::length(d);
    if (glm::dot(axis, axis) <= 0.f || len < 1e-3f)
    {
        return 1.f;
    }
    const float t = za::clamp(l->spot[3] - glm::dot(axis, d) / len, 0.f, 1.f);
    return 1.f - t * t * (3.f - 2.f * t);
}

// C5f (QUEST_OPTIMISATIONS.md 6zq): r_alias.c, your body under vr_gl_alias_body 2: a light's share at a point as the
// models' per-pixel loop gives it (vr_glsl_alias.h ModelDynamicLights, the plain loop: DarkPlaces' falloff or Quake's,
// its spot cone), a surface facing it (no angle term), so the flat add is as bright as the per-pixel light it stands in
// for. overbright: gl_overbright_models (the loop's unit for Quake's falloff, as the shader's Fog.w sign).
extern "C" float VR_DlightFlatLit(const gpulight_t* l, const float point[3], int overbright)
{
    const glm::vec3 d{point[0] - l->pos[0], point[1] - l->pos[1], point[2] - l->pos[2]};
    const float     dist   = glm::length(d);
    const float     radius = l->radius;
    if (dist >= radius)
    {
        return 0.f;
    }
    float lit;
    if (vr_dlight_falloff.value != 0.f)
    {
        const float x = dist / za::max(radius, 1.f);
        lit           = za::clamp((1.f - x) * 2.f / (1.f + x * x), 0.f, 1.f);
    }
    else
    {
        const float unit = vr_model_light_parity.value != 0.f ? 1.f / 128.f : overbright ? 2.f / 200.f : 1.f / 200.f;
        lit              = (radius - dist) * unit;
    }
    return lit * VR_SpotCone(l, point);
}

void lighting::dlightRig(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    if (index >= 0 && index < MAX_DLIGHTS)
    {
        rigLights[index] = NoShadow{dl->key, dl->die};
    }
}

bool lighting::isRig(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    return index >= 0 && index < MAX_DLIGHTS && rigLights[index].key == dl->key && rigLights[index].die == dl->die;
}

unsigned int lighting::shadowAtlasTexture()
{
    return atlas.tex ? atlas.tex : noAtlas.tex;
}

int lighting::shadowPasses()
{
    return shadowPassCount;
}

lighting::MapSlotStats lighting::mapSlotStats(const int seat)
{
    return mapStats[za::clamp(seat, 0, seat::maxSeats - 1)];
}

void lighting::resetMapSlotStats()
{
    for (MapSlotStats& s : mapStats)
    {
        s = MapSlotStats{};
    }
}

void lighting::dlightNoShadow(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    if (index >= 0 && index < MAX_DLIGHTS)
    {
        noShadows[index] = NoShadow{dl->key, dl->die};
    }
}

void lighting::dlightPastCutouts(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    if (index >= 0 && index < MAX_DLIGHTS)
    {
        noShadows[index] = NoShadow{dl->key, dl->die, true};
    }
}

// The baked light's own settings, read the same way by the world shader (r_framedata.lighttweak and
// .ambient, QVR_WORLD_FS_LIGHT), by the models' light (VR_AliasLightCurve) and by the light around
// them (vr_ambient.cpp): a monster is lit by the room its model stands in.
float lighting::lightContrast()
{
    return za::clamp(vr_light_contrast.value, 0.5f, 3.f);
}

// The room's own fill light (vr_ambient_light): a share of Quake's full light added to the baked
// light before the contrast, so a map reads clearly lit without the flashlight while its lamps stay
// brighter. 0 keeps Quake's.
float lighting::ambientFloor()
{
    return za::clamp(vr_ambient_light.value, 0.f, 1.f);
}

// The curve onto a lightmap value (R_LightPoint: 128 is Quake's full light): the fill light first,
// then the contrast about that same full light. Models are lit with this (their light: vr_ambient.cpp,
// "The light grid"); the world shader does the same on total_light, where Quake's full light is 0.5.
void lighting::lightCurve(float* lightcolor)
{
    const float c   = lightContrast();
    const float a   = ambientFloor();
    const float cap = lightCap();
    if (c != 1.f || a != 0.f)
    {
        for (int i = 0; i < 3; i++)
        {
            lightcolor[i] = 128.f * za::pow(za::max(0.f, lightcolor[i]) / 128.f + a, c);
        }
    }
    if (cap > 0.f)
    {
        // The ceiling (vr_light_cap), as the world shader does: the brightest channel above the knee eased into the
        // cap, the others scaled with it (the hue stays).
        const float m    = za::max(lightcolor[0], za::max(lightcolor[1], lightcolor[2])) / 128.f;
        const float knee = cap * (1.f - lightCapSoft());
        if (m > knee)
        {
            const float room = za::max(cap - knee, 1e-4f);
            const float out  = knee + room * (1.f - za::exp(-(m - knee) / room));
            const float k    = out / m;
            for (int i = 0; i < 3; i++)
            {
                lightcolor[i] *= k;
            }
        }
    }
}

float lighting::lightCap()
{
    return vr_light_cap.value <= 0.f ? 0.f : za::clamp(vr_light_cap.value, 0.3f, 2.f);
}

float lighting::lightCapSoft()
{
    return za::clamp(vr_light_cap_soft.value, 0.f, 1.f);
}

float lighting::capKey()
{
    return lightCap() * 64.f + lightCapSoft();
}

// A model's baked light (128 is Quake's full light): the same fill light and contrast as the world's.
extern "C" void VR_AliasLightCurve(float lightcolor[3])
{
    lighting::lightCurve(lightcolor);
}

// R_PushDlights, after the dynamic lights: the map lights with moving casters, the frame's
// lighting settings, and the atlases on texture units 4 and 5.
extern "C" void VR_PushMapLights(void)
{
    unsigned flags = static_cast<unsigned>(za::clamp(static_cast<int>(vr_shadow_filter.value), 0, 3));
    if (vr_dlight_uncapped.value)
    {
        flags |= 4u;
    }
    if (vr_dlight_models.value)
    {
        flags |= 8u;
    }
    if (vr_dlight_falloff.value)
    {
        flags |= 16u;
    }
    if (vr_model_light_parity.value)
    {
        flags |= 32u;
    }
    if (VR_AlphaToCoverage())
    {
        flags |= 64u; // alpha-tested surfaces give their coverage as alpha (r_world.c, r_alias.c enable it)
    }
    if (vr_deluxemap.value != 0.f && lux_texture != nullptr)
    {
        flags |= 128u; // the baked light's real directions (the map's .lux, r_brush.c: LuxTex, unit 9) for its bumps
    }
    if (vr_shadow_maplight_models.value)
    {
        flags |= 256u; // the map lights' shadows of moving things on the models' own light too (vr_glsl_alias.h, propshadow)
    }
    r_framedata.shadowflags = static_cast<int>(flags);
    // Lightmap contrast about Quake's full light (a lightmap value of a half, before the doubling):
    // shade darker, well lit walls as they were, the brightest a little brighter.
    r_framedata.lighttweak[0] = lighting::lightContrast();
    // How much the normal maps shade the baked light (from a direction the shader guesses from the lightmap).
    r_framedata.lighttweak[1] = za::clamp(vr_normalmap_baked.value, 0.f, 2.f);
    // Dynamic lights' sheen, and how deep the normal maps' bumps are (0: flat).
    r_framedata.lighttweak[2] = za::clamp(vr_specular.value, 0.f, 4.f);
    r_framedata.lighttweak[3] = vr_normalmaps.value != 0.f ? za::clamp(vr_normalmap_strength.value, 0.f, 8.f) : 0.f;
    // The room's own fill light (vr_ambient_light): the world shader adds it to the lightmap before the
    // contrast above, so the shade reads lit and the lamps stay as bright (qvr::lighting::ambientFloor).
    r_framedata.ambient[0] = lighting::ambientFloor();
    r_framedata.ambient[1] = lighting::lightCap(); // the ceiling of the baked light (vr_light_cap; 0 off) and how softly it is reached
    r_framedata.ambient[2] = lighting::lightCapSoft();
    r_framedata.ambient[3] = weather::wetGate(); // the wet look where rain reaches (vr_glsl_wet.h; 0: none)
    // Parallax occlusion mapping on the world (the heights are in the normal maps' alpha): how deep, how far it
    // reaches, and the most steps along a ray.
    const bool parallax     = vr_parallax.value != 0.f && vr_normalmaps.value != 0.f;
    r_framedata.parallax[0] = parallax ? za::clamp(vr_parallax_depth.value, 0.f, 16.f) : 0.f;
    r_framedata.parallax[1] = za::clamp(vr_parallax_distance.value, 64.f, 4096.f);
    r_framedata.parallax[2] = za::clamp(za::round(vr_parallax_steps.value), 4.f, 64.f);
    // The steps refining the hit after the walk, and the grazing fade: gone at vr_parallax_grazing degrees off the
    // normal, whole 12 degrees before (cosines; 0 0 at 90 or more: no fade).
    r_framedata.parallax2[0] = za::clamp(za::round(vr_parallax_refine.value), 0.f, 8.f);
    const float grazing      = za::clamp(vr_parallax_grazing.value, 30.f, 90.f);
    r_framedata.parallax2[1] = grazing < 90.f ? za::cos(glm::radians(grazing - 12.f)) : 0.f;
    r_framedata.parallax2[2] = grazing < 90.f ? za::cos(glm::radians(grazing)) : 0.f;
    // Pixel depth offset: the hits' depth written, so what meets the relief meets it where it is (r_world.c then
    // bounds it in the world's depth pre-pass: glprogs.world_depth_pdo).
    // 2: and drawn as that depth (vr_parallax_debug).
    r_framedata.parallax2[3] = parallax && vr_parallax_depth_write.value != 0.f
                                   ? (vr_parallax_debug.value != 0.f ? 2.f : 1.f)
                                   : 0.f;
    // Where the world's polygons sit in the relief: at its bottom (raised over them; never below a texture's average
    // height: ParallaxUV), so props resting on a polygon over deep relief sit in it, not over it (round 22; its
    // setting, vr_parallax_plane, 0 at the top as before, retired in round 23 at its default 1).
    r_framedata.parallax3[0] = parallax ? 1.f : 0.f;
    // The depth write's split (r_world.c: R_DrawSolidSplit): how far ahead of the eye (view depth, units) the world's
    // relief writes its depth; beyond, and on textures without relief, the plain programs, which the driver still
    // tests early against the pre-pass's depth. Its most: where the parallax ends (no reach beyond: the same depth).
    // 0: no split (the depth write off, or its debug view).
    const float pdoReach     = vr_parallax_depth_distance.value > 0.f
                                   ? za::min(vr_parallax_depth_distance.value, r_framedata.parallax[1])
                                   : r_framedata.parallax[1];
    r_framedata.parallax3[1] = r_framedata.parallax2[3] == 1.f ? za::max(pdoReach, 16.f) : 0.f;
    // Specular anti-aliasing: how much the sheen's lobe widens by the bumps under a pixel (0 off).
    r_framedata.parallax[3] = za::clamp(vr_specular_aa.value, 0.f, 4.f);
    r_framedata.shadowbias  = za::max(0.f, vr_shadow_bias.value);
    r_framedata.dlightangle = za::clamp(vr_dlight_angle.value, 0.f, 1.f);

    if ((!atlas.tex || !staticAtlas.tex) && !noAtlas.tex)
    {
        ensure(noAtlas, 1, 1, "shadow atlas placeholder");
    }
    GL_BindNative(GL_TEXTURE4, GL_TEXTURE_2D, atlas.tex ? atlas.tex : noAtlas.tex);
    GL_BindNative(GL_TEXTURE5, GL_TEXTURE_2D, staticAtlas.tex ? staticAtlas.tex : noAtlas.tex);
    ao::upload();       // dynamic ambient occlusion's occluders for this eye (vr_ao.cpp; uniform block 2)
    weather::bindWet(); // ... and the wet look's (uniform block 6)

    if (!frameEnabled)
    {
        return;
    }
    const auto& lights   = modellight::mapLights();
    const float strength = za::clamp(vr_shadow_maplight_strength.value, 0.f, 1.f);
    const int   me       = seat::current().index; // (the seat whose pass drew the atlas: its fades)
    for (const MapSlot& s : mapSlots)
    {
        if (s.light < 0 || !s.hasCasters || !s.faceMask || s.shade[me].fade * s.shade[me].distFade <= 0.f ||
            s.light >= static_cast<int>(lights.size()) || r_framedata.numlights >= MAX_DLIGHTS)
        {
            continue;
        }
        const auto& l      = lights[s.light];
        const float reach  = l.value / l.scale;
        bool        culled = false;
        for (int j = 0; j < 4; j++)
        {
            const mplane_t* p = &frustum[j];
            if (p->normal[0] * l.pos.x + p->normal[1] * l.pos.y + p->normal[2] * l.pos.z - p->dist + reach < 0.f)
            {
                culled = true;
                break;
            }
        }
        if (culled)
        {
            continue;
        }
        gpulight_t* out = &r_lightbuffer.lights[r_framedata.numlights++];
        geom::store(l.pos, out->pos);
        out->radius    = reach;
        out->color[0]  = strength * s.shade[me].fade * s.shade[me].distFade;
        out->color[1]  = 0.f;
        out->color[2]  = 0.f;
        out->minlight  = 0.f;
        out->shadow[0] = s.origin.x;
        out->shadow[1] = s.origin.y;
        out->shadow[2] = mapSlotSize;
        out->shadow[3] = 1.f + static_cast<float>(s.faceMask); // nonzero: a map light; 1 + the faces with moving casters
        out->shadow2[0] = s.staticOrigin.x;
        out->shadow2[1] = s.staticOrigin.y;
        out->shadow2[2] = l.value;
        out->shadow2[3] = l.scale;
        ZA_MEMSET(out->spot, 0, sizeof(out->spot));
        ZA_MEMSET(out->gateplane, 0, sizeof(*out) - offsetof(gpulight_t, gateplane));
    }
}

// C4t (QUEST_OPTIMISATIONS.md 6z): the world's program without the lights' loop for a view no light reaches the world's
// surfaces in. On the Quest 3 the loop merely compiled in cost ~4 ms of the world's shading at 0.9 (Adreno: registers),
// run or not, and most of a walk has only the guns' screen lights (28 units, at the hands): the picture is the same, a
// light adding nothing beyond its radius in either falloff.
namespace
{
bool worldUnlit      = false; // the last R_PushDlights' answer (single-pass stereo's eye views keep the pass's)
int  worldUnlitViews = 0;     // views drawn unlit since the perf recorder last took them
bool worldUnlitDraw  = false; // VR_WorldUnlit asked in this view (counted once a view)
// C4v (vr_gl_world_unlit 2): the split by surface. The lights reaching the world (centre, radius) for the GPU's cull
// to send the surfaces they touch to the lit commands, -1: no split (all lit, or worldUnlit); and whether a light
// touches a brush entity (they are drawn lit then)
int   worldLitCount = -1;
float worldLitSpheres[QVR_WORLD_LIT_SPHERES][4];
bool  worldLitBModels = false;
int   worldSplitViews = 0; // views drawn split since the perf recorder last took them

bool sphereTouchesBox(const glm::vec3& c, float r, const float* mins, const float* maxs)
{
    float d2 = 0.f;
    for (int i = 0; i < 3; i++)
    {
        const float e = c[i] < mins[i] ? mins[i] - c[i] : c[i] > maxs[i] ? c[i] - maxs[i] : 0.f;
        d2 += e * e;
    }
    return d2 <= r * r;
}

// Whether the sphere touches a surface of the world drawn by its programs (not the sky, not the liquids): the BSP
// walked as Quake's R_MarkLights, the surfaces on a node whose plane is within r tested by their bounds.
bool sphereTouchesWorld(const qmodel_t* m, const mnode_t* node, const glm::vec3& c, float r)
{
    while (node && node->contents >= 0)
    {
        const mplane_t* p = node->plane;
        const float d = (p->type < 3 ? c[p->type] : c.x * p->normal[0] + c.y * p->normal[1] + c.z * p->normal[2]) - p->dist;
        if (d > r)
        {
            node = node->children[0];
            continue;
        }
        if (d < -r)
        {
            node = node->children[1];
            continue;
        }
        const msurface_t* s = m->surfaces + node->firstsurface;
        for (unsigned i = 0; i < node->numsurfaces; i++, s++)
        {
            if (!(s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) && sphereTouchesBox(c, r, s->mins, s->maxs))
            {
                return true;
            }
        }
        if (sphereTouchesWorld(m, node->children[0], c, r))
        {
            return true;
        }
        node = node->children[1];
    }
    return false;
}

// Whether the sphere reaches a leaf of the view's PVS (R_ViewVis: a bit per leaf, leaf 0 the solid one left out).
bool sphereTouchesVisibleLeaf(const qmodel_t* m, const mnode_t* node, const glm::vec3& c, float r, const byte* vis)
{
    while (node && node->contents >= 0)
    {
        const mplane_t* p = node->plane;
        const float d = (p->type < 3 ? c[p->type] : c.x * p->normal[0] + c.y * p->normal[1] + c.z * p->normal[2]) - p->dist;
        if (d > r)
        {
            node = node->children[0];
            continue;
        }
        if (d < -r)
        {
            node = node->children[1];
            continue;
        }
        if (sphereTouchesVisibleLeaf(m, node->children[0], c, r, vis))
        {
            return true;
        }
        node = node->children[1];
    }
    if (!node || node->contents == CONTENTS_SOLID)
    {
        return false;
    }
    const int leaf = static_cast<int>(reinterpret_cast<const mleaf_t*>(node) - m->leafs) - 1;
    return leaf >= 0 && leaf < m->numleafs && (vis[leaf >> 3] & (1 << (leaf & 7))) != 0;
}

// Whether the sphere touches a brush entity's bounds (unturned: its box; turned: the sphere round its origin holding it).
bool sphereTouchesBrushEntities(const glm::vec3& c, float r)
{
    for (int i = 0; i < cl_numvisedicts; i++)
    {
        const entity_t* e = cl_visedicts[i];
        if (!e || !e->model || e->model->type != mod_brush || e->model == cl.worldmodel)
        {
            continue;
        }
        const qmodel_t* m = e->model;
        if (e->angles[0] == 0.f && e->angles[1] == 0.f && e->angles[2] == 0.f)
        {
            const float lo[3] = {e->origin[0] + m->mins[0], e->origin[1] + m->mins[1], e->origin[2] + m->mins[2]};
            const float hi[3] = {e->origin[0] + m->maxs[0], e->origin[1] + m->maxs[1], e->origin[2] + m->maxs[2]};
            if (sphereTouchesBox(c, r, lo, hi))
            {
                return true;
            }
            continue;
        }
        float reach2 = 0.f;
        for (int k = 0; k < 3; k++)
        {
            const float a = za::max(za::abs(m->mins[k]), za::abs(m->maxs[k]));
            reach2 += a * a;
        }
        const glm::vec3 o{e->origin[0], e->origin[1], e->origin[2]};
        const float     reach = za::sqrt(reach2) + r;
        if (glm::dot(c - o, c - o) <= reach * reach)
        {
            return true;
        }
    }
    return false;
}
} // namespace

extern "C" void VR_WorldLightsCheck(void)
{
    worldUnlit      = false;
    worldUnlitDraw  = false;
    worldLitCount   = -1;
    worldLitBModels = false;
    // C5b: the dynamic lights in the lightmap (vr_gl_world_dlmap): the world without the loop, unless a map light or
    // one through a portal is in the view (none under the Quest preset; the walls then take the dynamic lights twice)
    if (qvr::dlightmap::frame())
    {
        for (int i = 0; i < r_framedata.numlights; i++)
        {
            const gpulight_t& l = r_lightbuffer.lights[i];
            if (l.shadow[3] != 0.f || l.gateplane[0] != 0.f || l.gateplane[1] != 0.f || l.gateplane[2] != 0.f ||
                l.gateplane[3] != 0.f)
            {
                return;
            }
        }
        worldUnlit = true;
        return;
    }
    if (vr_gl_world_unlit.value == 0.f || !glprogs.world_unlit[0][0] || !cl.worldmodel || !cl.worldmodel->nodes)
    {
        return;
    }
    // C4v: by surface (vr_gl_world_unlit 2, the lit commands made: r_brush.c): the lights reaching the world kept
    const bool split = vr_gl_world_unlit.value >= 2.f && gl_bmodel_litcmd_first >= 0;
    int        count = 0;
    for (int i = 0; i < r_framedata.numlights; i++)
    {
        const gpulight_t& l = r_lightbuffer.lights[i];
        // a map light, or one through a portal (its place a virtual one): reaching, whatever its sphere
        if (l.shadow[3] != 0.f || l.gateplane[0] != 0.f || l.gateplane[1] != 0.f || l.gateplane[2] != 0.f ||
            l.gateplane[3] != 0.f)
        {
            return;
        }
        if (l.shadow2[3] < 0.f) // C4v: a rig light the world's shader skips (vr_rig_lights_world 0: VR_DlightShadow)
        {
            continue;
        }
        const glm::vec3 c{l.pos[0], l.pos[1], l.pos[2]};
        const float     r = l.radius + 4.f;
        // C4u: a light whose sphere reaches no leaf of the view's PVS lights none of its pixels (a torch round a corner)
        const byte* vis = R_ViewVis();
        if (vis && !sphereTouchesVisibleLeaf(cl.worldmodel, cl.worldmodel->nodes, c, r, vis))
        {
            continue;
        }
        const bool bmodels = sphereTouchesBrushEntities(c, r);
        const bool world   = sphereTouchesWorld(cl.worldmodel, cl.worldmodel->nodes, c, r);
        if ((world || bmodels) && (!split || (world && count == QVR_WORLD_LIT_SPHERES)))
        {
            return;
        }
        worldLitBModels = worldLitBModels || bmodels;
        if (world)
        {
            float* s = worldLitSpheres[count++];
            s[0]     = c.x;
            s[1]     = c.y;
            s[2]     = c.z;
            s[3]     = r;
        }
    }
    if (count == 0 && !worldLitBModels)
    {
        worldUnlit = true;
        return;
    }
    worldLitCount = count;
}

// R_MarkVisSurfaces (the cull, after R_PushDlights under the split): -1 no split; else the spheres the cull sends the
// world's lit surfaces by (0 or more), *bmodels nonzero when the brush entities are drawn lit.
extern "C" int VR_WorldLitSpheres(float spheres[][4], int* bmodels)
{
    *bmodels = worldLitBModels ? 1 : 0;
    if (worldLitCount > 0)
    {
        ZA_MEMCPY(spheres, worldLitSpheres, sizeof(worldLitSpheres[0]) * static_cast<za::SizeT>(worldLitCount));
    }
    if (worldLitCount >= 0)
    {
        worldSplitViews++;
    }
    return worldLitCount;
}

int qvr::lighting::takeWorldSplitViews()
{
    const int n     = worldSplitViews;
    worldSplitViews = 0;
    return n;
}

// qworld: retro decals keep the unlit world's form (r_world.c R_ChooseBModelProgram: its decal retro twin) unless
// vr_gl_world_unlit is 0 (the A/B against the lit decal program they took before)
extern "C" int VR_WorldUnlitDecalTwin(void)
{
    return vr_gl_world_unlit.value != 0.f;
}

extern "C" int VR_WorldUnlit(void)
{
    if (worldUnlit && !worldUnlitDraw)
    {
        worldUnlitDraw = true;
        worldUnlitViews++;
    }
    return worldUnlit ? 1 : 0;
}

int qvr::lighting::takeWorldUnlitViews()
{
    const int n     = worldUnlitViews;
    worldUnlitViews = 0;
    return n;
}

// R_SetupAliasLighting: nonzero when the shader lights models per pixel (skip the flat add).
extern "C" int VR_ModelDlightsPerPixel(void)
{
    return vr_dlight_models.value != 0.f;
}

// ----------------------------------------------------------------------------
// The DarkPlaces look (round 10)

// GL_PostProcess: the eyes are neutral unless the player sets the headset's own gamma and contrast;
// the desktop's (often raised for a monitor) would brighten the headset.
extern "C" void VR_PostProcessGamma(float* gamma, float* contrast)
{
    if (!stereo::isRenderingEye())
    {
        return;
    }
    *gamma    = za::clamp(vr_gamma.value, 0.25f, 4.f);
    *contrast = za::clamp(vr_contrast.value, 0.5f, 2.f);
}

extern "C" int VR_TextureSmoothing(void)
{
    return za::clamp(static_cast<int>(vr_texture_smooth.value), 0, 2);
}

// Fences and grates (alpha-tested textures): their mips keep the top level's coverage (gl_texmgr.c), and with
// MSAA they are drawn with alpha to coverage.
extern "C" int VR_AlphaMipCoverage(void)
{
    return vr_alpha_coverage.value != 0.f;
}

extern "C" int VR_AlphaToCoverage(void)
{
    return vr_alpha_coverage.value != 0.f && framebufs.scene.samples > 1;
}

extern "C" int VR_NormalMaps(void)
{
    return vr_normalmaps.value != 0.f;
}

// Each drawn instance's parallax depth in units (0: none): the world's vr_parallax_depth; the ammo and health
// boxes (maps/b_*.bsp) vr_parallax_items and models vr_parallax_models, both in their own units, so scaled with
// the size they are drawn at (the boxes are drawn a quarter size: the world's depth would be most of the box);
// other brush entities (doors, lifts) the world's, scaled likewise. The scale is the drawn matrix's (the entity's,
// the networked one and the held weapons' own), without an alias model's vertex scale (modelscale). A model whose
// skin has an authored normal map with heights (heights 2: a baked map's alpha, bake_normals.py) is carved as deep as
// it was baked (AUTHORED_HEIGHT_DEPTH units at alpha 0) times vr_parallax_authored; one without heights (0: a map
// without alpha) isn't carved at all.
extern "C" float VR_ParallaxDepth(const entity_t* e, const float matrix[16], const float modelscale[3], int heights)
{
    // bake_normals.py's AUTHORED_DEPTH: model units under the surface an authored map's alpha 0 lies
    constexpr float AUTHORED_HEIGHT_DEPTH = 0.4f;
    if (vr_parallax.value == 0.f || vr_normalmaps.value == 0.f || heights == 0)
    {
        return 0.f;
    }
    const float world = za::clamp(vr_parallax_depth.value, 0.f, 16.f);
    if (e == &cl_entities[0])
    {
        return world;
    }
    const glm::mat3 m{glm::vec3{matrix[0], matrix[1], matrix[2]},
                      glm::vec3{matrix[4], matrix[5], matrix[6]},
                      glm::vec3{matrix[8], matrix[9], matrix[10]}};
    float           det = za::abs(glm::determinant(m));
    if (modelscale)
    {
        det /= za::max(za::abs(modelscale[0] * modelscale[1] * modelscale[2]), 1e-12f);
    }
    const float scale = za::cbrt(det);
    float       depth = world;
    if (modelscale)
    {
        depth = heights == 2 ? AUTHORED_HEIGHT_DEPTH * za::clamp(vr_parallax_authored.value, 0.f, 4.f)
                             : za::clamp(vr_parallax_models.value, 0.f, 4.f);
    }
    else if (e->model && qvr::modelmeta::has(e->model, qvr::modelmeta::Trait::AmmoBoxInsensitive))
    {
        depth = za::clamp(vr_parallax_items.value, 0.f, 8.f);
    }
    return depth * za::clamp(scale, 0.f, 4.f);
}

extern "C" int VR_ModelLightParity(void)
{
    return vr_model_light_parity.value != 0.f;
}

// How much a model's skin bumps shade its own light (the alias shader's ModelBumpShade), from the light's direction
// (vr_modellight): vr_normalmap_models times the world's vr_normalmap_baked; the held weapons and hands, a hand's
// width from the eyes, VIEWMODEL_BUMPS of it (their 8-bit skins' made bumps turn to noise that close), unless their
// normal map is authored (`authored`: a real shape, as strong close up as far away).
extern "C" float VR_ModelBumps(const entity_t* e, int authored)
{
    constexpr float VIEWMODEL_BUMPS = 0.5f;
    if (vr_normalmaps.value == 0.f)
    {
        return 0.f;
    }
    const float k = za::clamp(vr_normalmap_models.value, 0.f, 2.f) * za::clamp(vr_normalmap_baked.value, 0.f, 2.f);
    return !authored && (e == &cl.viewent || VR_IsViewEntity(e)) ? k * VIEWMODEL_BUMPS : k;
}

// How much a model's normal map bends its normal (the alias shader's BumpedNormalK): a made one's vr_normalmap_strength
// (the world's LightTweak.w), an authored one's vr_normalmap_authored (its own shape, 1 as drawn); 0 without normal
// maps.
extern "C" float VR_ModelNormalMapScale(int authored)
{
    if (vr_normalmaps.value == 0.f)
    {
        return 0.f;
    }
    return authored ? za::clamp(vr_normalmap_authored.value, 0.f, 2.f) : za::clamp(vr_normalmap_strength.value, 0.f, 8.f);
}

extern "C" float VR_ViewModelMinLight(void)
{
    return za::clamp(vr_viewmodel_minlight.value, 0.f, 128.f);
}

namespace
{

// vr_alpha_coverage: the alpha-tested textures' mips made again (with or without their coverage kept).
void onAlphaCoverage(cvar_t*)
{
    TexMgr_ReloadAlphaTested();
}

// vr_light_test [radius] [seconds] [distance] [cone]: a dynamic light in front of the view, to see (and
// tune) dynamic lights and their shadows.
void lightTest_f()
{
    const float radius   = Cmd_Argc() > 1 ? static_cast<float>(Q_atof(Cmd_Argv(1))) : 300.f;
    const float seconds  = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 5.f;
    const float distance = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 48.f;
    vec3_t      fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    dlight_t* dl = CL_AllocDlight(0);
    for (int i = 0; i < 3; i++)
    {
        dl->origin[i] = r_refdef.vieworg[i] + fwd[i] * distance;
    }
    dl->radius   = radius;
    dl->minlight = 32;
    dl->die      = static_cast<float>(cl.time + seconds);
    dl->color[0] = dl->color[1] = dl->color[2] = 1.f;
    if (Cmd_Argc() > 4)
    {
        const float cone = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(4))), 1.f, 85.f);
        lighting::dlightSpot(dl, geom::vec(fwd), cone * 0.8f, cone);
    }
}

// vr_light_probe: the baked light on the floor under a few points round you, as the map has it and as it
// is drawn with the current Graphics > Lights (vr_ambient_light, vr_light_contrast). The same curve lights
// models (VR_AliasLightCurve), so the second column is what a model there has with vr_model_light_grid 0.
void lightProbe_f()
{
    if (cl.worldmodel == nullptr || cl.worldmodel->lightdata == nullptr)
    {
        Con_Printf("light probe: no lit world model to read\n");
        return;
    }

    const float a = lighting::ambientFloor();
    const float c = lighting::lightContrast();
    Con_Printf("light probe: ambient %.2f, contrast %.2f (128 is Quake's full light)\n", a, c);

    vec3_t fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const char* names[6] = {"at you", "64 ahead", "128 ahead", "48 up", "48 down", "64 right"};
    const float along[6] = {0.f, 64.f, 128.f, 0.f, 0.f, 64.f};
    const float side[6]  = {0.f, 0.f, 0.f, 0.f, 0.f, 64.f};
    const float rise[6]  = {0.f, 0.f, 0.f, 48.f, -48.f, 0.f};
    for (int i = 0; i < 6; i++)
    {
        vec3_t p;
        for (int k = 0; k < 3; k++)
        {
            p[k] = r_refdef.vieworg[k] + fwd[k] * along[i] + right[k] * side[i] + up[k] * rise[i];
        }
        lightcache_t cache = {};
        R_LightPoint(p, 0.f, &cache);
        float drawn[3] = {lightcolor[0], lightcolor[1], lightcolor[2]};
        lighting::lightCurve(drawn);
        Con_Printf("  %-9s baked %3d %3d %3d -> drawn %5.0f %5.0f %5.0f\n",
                   names[i],
                   static_cast<int>(lightcolor[0]),
                   static_cast<int>(lightcolor[1]),
                   static_cast<int>(lightcolor[2]),
                   drawn[0],
                   drawn[1],
                   drawn[2]);
    }
}

} // namespace

void lighting::init()
{
    Cmd_AddCommand("vr_light_test", lightTest_f);
    Cmd_AddCommand("vr_light_probe", lightProbe_f);
    Cmd_AddCommand("vr_shadow_layered_check", layeredCheck_f);
    Cmd_AddCommand("vr_oit_stats", R_OITStats);
    Cvar_SetCallback(&vr_alpha_coverage, onAlphaCoverage);
    ao::init();
    aliasprep::init();
}

// Lights given shadows this frame: dynamic ones, and map lights (vr_memstats).
void lighting::shadowCounts(int& dlights, int& mapLights)
{
    dlights = frameEnabled ? portalLightCount : 0;
    for (const DlightSlot& slot : dlightSlotsNow())
    {
        dlights += slot.selected ? 1 : 0;
    }
    mapLights = 0;
    for (const MapSlot& slot : mapSlots)
    {
        mapLights += slot.light >= 0 && slot.shade[seat::current().index].fade > 0.f ? 1 : 0;
    }
}

void lighting::precompilePrograms()
{
    (void)ensureProgram(); // (gfx::precompilePrograms)
}
