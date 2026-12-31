// vr_lighting.cpp -- see vr_lighting.hpp.

#include <stddef.h>
#include "q_types.h"
#include "keys_seat.h"
#include "vr_modelmetadata.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_testkit.hpp"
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
#include "r_passes.h"
#include "qvk_programs.h"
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
#include "vr_window.hpp"
#include "vr_view.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Assert.hpp"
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
#include "vr_api_render.h"
#include "vr_weather.hpp"
#include "vr_entlists.hpp"


using namespace qvr;

namespace
{

// Must match SHADOW_NEAR and SHADOW_BORDER in shaders/lighting/shadows.glsl.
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
// Reversed-Z shadow maps

using DepthTarget = gfx::RenderTarget;

DepthTarget atlas;       // rendered every frame: dynamic lights, and map lights' moving casters
DepthTarget staticAtlas; // map lights' world depth, cached
// Query results arrive when the core recycles a frame. Never wait for them during play.
constexpr int timerFrames = 4;
qvk_query     timers[timerFrames]{};
int           timerIndex = 0;
float         lastMs     = 0.f;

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
                                   gfx::RenderTargetFormat{.format   = QVK_D32F,
                                                           .sampler  = QVK_LINEAR | QVK_SHADOW,
                                                           .inVertex = &t == &atlas},
                                   name);
    if (!complete)
    {
        Con_Warning("VR lighting: %s could not be allocated\n", name);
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

// A spot light's frame: must match SpotShadowAt in shaders/lighting/shadows.glsl and GrassShadow in shaders/ambient/grass.vert.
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

// All the cameras of this round. A cached world tile and a light's source side at a gate must cover
// every direction. A round with a view through a gate keeps every face too (shadowonce).
struct Cameras
{
    const r_view_t* views{};
    int             count{}; // zero means no culling
};

// A pyramid can reach a camera if its apex and far corners aren't all outside the same plane.
// Keep the original 16-unit margin about the eyes.
bool viewVisible(Cameras cameras, const glm::vec3& light, const ShadowView& v, float radius)
{
    if (!cameras.count)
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
    for (int i = 0; i < cameras.count; ++i)
    {
        bool visible = true;
        for (const auto& plane : cameras.views[i].frustum)
        {
            const glm::vec3 normal{plane[0], plane[1], plane[2]};
            if (!za::anyOf(pts, pts + 5, [&](const glm::vec3& pt) { return glm::dot(normal, pt) - plane[3] > -16.f; }))
            {
                visible = false;
                break;
            }
        }
        if (visible)
        {
            return true;
        }
    }
    return false;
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

using Fences = za::Vector<const msurface_t*>;

void addPolygon(const msurface_t* s)
{
    // One capacity check per polygon, keeping the same triangle fan and surface order.
    za::U32*& out = indices.reserveMore(static_cast<za::SizeT>(s->numedges - 2) * 3);
    for (int k = 2; k < s->numedges; k++)
    {
        *out++ = static_cast<za::U32>(s->vbo_firstvert);
        *out++ = static_cast<za::U32>(s->vbo_firstvert + k - 1);
        *out++ = static_cast<za::U32>(s->vbo_firstvert + k);
    }
}

// Keep alpha-tested faces out of the opaque depth pass. Only their batches need the texture and UVs.
void addSurface(const msurface_t* s, Fences& fences)
{
    if (s->numedges < 3 || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)))
        return;
    if (s->flags & SURF_DRAWFENCE)
        fences.pushBack(s);
    else
        addPolygon(s);
}

// The world's surfaces within `radius` of `p` (walking the BSP like R_MarkLights).
void collectWorld(const mnode_t* node, const glm::vec3& p, float radius, Fences& fences)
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
            addSurface(s, fences);
        }
        collectWorld(node->children[0], p, radius, fences);
        node = node->children[1];
    }
}

struct BrushCaster
{
    entity_t*  e;            // null for world fences and carved world groups
    za::SizeT  first, count; // in `indices`
    texture_t* mask{};       // null for solid casters
};
za::Vector<BrushCaster> brushCasters;
za::Vector<entity_t*>   aliasCasters;

// Group by material within one transform, so a vine split by the BSP still takes one draw.
// The cached world list is sorted on first use and reused until its light moves.
void appendFences(Fences& fences, const qmodel_t* model, entity_t* owner = nullptr)
{
    if (fences.empty())
        return;
    const auto byTexture = [](const msurface_t* a, const msurface_t* b)
    { return a->texinfo->texnum < b->texinfo->texnum; };
    for (za::SizeT i = 1; i < fences.size(); ++i)
    {
        if (byTexture(fences[i], fences[i - 1]))
        {
            za::quickSort(fences.begin(), fences.end(), byTexture);
            break;
        }
    }
    for (za::SizeT i = 0; i < fences.size();)
    {
        const auto texnum = fences[i]->texinfo->texnum;
        const auto first  = indices.size();
        do
        {
            addPolygon(fences[i++]);
        } while (i < fences.size() && fences[i]->texinfo->texnum == texnum);
        brushCasters.pushBack({owner, first, indices.size() - first, model->textures[texnum]});
    }
}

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
    uint32_t count, instanceCount, firstIndex;
    int32_t  baseVertex;
    uint32_t baseInstance;
};

// Shared only by the dynamic lights of one renderAll. Keep the visible list's order (including ties in
// the batch sort). Pose classification and ordinary bounds are lazy: most models can miss every light.
struct AliasCandidate
{
    entity_t* e;
    float     reach;
    int       selfLevel; // 0: world model, 1: body, 2: other view entity
    int       posed{-1}; // ordinary pose only, never the light's shadow bones
    bool      boxed{};
    vec3_t    mins{}, maxs{};
};

struct AliasCandidates
{
    bool                        collected{};
    za::Vector<AliasCandidate>  all;
    za::Vector<AliasCandidate*> selected; // parallel to aliasCasters for this light
};

// A shadow map's draw's buffers (the main thread).
struct CasterScratch
{
    Fences                      fences, portalFences;
    AliasCandidates             dynamicAliases;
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
        return qvr::mem::list(fences,
                              portalFences,
                              dynamicAliases.collected,
                              dynamicAliases.all,
                              dynamicAliases.selected,
                              brushModels,
                              faceCasters,
                              posed,
                              layered,
                              holey,
                              holeyBits,
                              draws,
                              entries,
                              commands);
    }
};
mem::Scratch<CasterScratch> casterScratch{"shadow casters"};

float modelReach(const entity_t* e)
{
    const glm::vec3 lo{e->model->mins[0], e->model->mins[1], e->model->mins[2]};
    const glm::vec3 hi{e->model->maxs[0], e->model->maxs[1], e->model->maxs[2]};
    return za::max(glm::length(lo), glm::length(hi)) * VR_EntityScale(e);
}

bool touches(const entity_t* e, const glm::vec3& light, float radius)
{
    return glm::distance(geom::vec(e->origin), light) < radius + modelReach(e);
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
    auto&     fences  = casterScratch.fences;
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
        fences.clear();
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
                    addSurface(s, fences);
                }
            }
        }
        else
        {
            for (int k = 0; k < e.model->nummodelsurfaces; k++, s++)
            {
                if (!(s->flags & skipped))
                {
                    addSurface(s, fences);
                }
            }
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({&e, first, indices.size() - first});
        }
        appendFences(fences, e.model, &e);
    }
    // A box put away, shrinking into its holster (vr_collectfx.cpp): it cast its shadow in the hand a moment ago.
    for (int c = 0; c < collectfx::maxCopies; c++)
    {
        entity_t* e = collectfx::liveCopy(c);
        if (!e || e->model->type != mod_brush || Mod_IsInlineBrush(e->model) || !touches(e, light, radius))
        {
            continue;
        }
        fences.clear();
        const za::SizeT   first = indices.size();
        const msurface_t* s     = e->model->surfaces + e->model->firstmodelsurface;
        for (int k = 0; k < e->model->nummodelsurfaces; k++, s++)
        {
            addSurface(s, fences);
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({e, first, indices.size() - first});
        }
        appendFences(fences, e->model, e);
    }
}

// darksquare: the carved world's pieces near a map light (their groups' models, straight from the registry: an entity
// may be out of the player's sight and not sent), for the light's cached world depth: the world there is drawn with the
// boxes discarded, so without them the light shone through what is left of every wall a carve touched. Their stamp:
// changes when what they draw does.
void collectGroups(const glm::vec3& light, float radius)
{
    brushCasters.clear();
    auto& fences = casterScratch.fences;
    brushes::forEachGroupModel([&](qmodel_t* model)
    {
        if (!boxNear(geom::vec(model->mins), geom::vec(model->maxs), light, radius))
        {
            return;
        }
        fences.clear();
        const za::SizeT   first = indices.size();
        const msurface_t* s     = model->surfaces + model->firstmodelsurface;
        for (int k = 0; k < model->nummodelsurfaces; k++, s++)
        {
            if (boxNear(geom::vec(s->mins), geom::vec(s->maxs), light, radius))
            {
                addSurface(s, fences);
            }
        }
        if (indices.size() > first)
        {
            brushCasters.pushBack({nullptr, first, indices.size() - first});
        }
        appendFences(fences, model);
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
    return modelReach(e) * 2.f + 16.f;
}

constexpr bool aliasShadow(int flags, int alpha)
{
    return !(flags & MOD_NOSHADOW) && ENTALPHA_OPAQUE(alpha);
}
static_assert(aliasShadow(0, 0) && aliasShadow(0, 255) && !aliasShadow(0, 254) && !aliasShadow(MOD_NOSHADOW, 255));

void collectAliases(const glm::vec3& light,
                    float            radius,
                    int              ownEntity,
                    bool             self,
                    bool             bothRooms = false,
                    AliasCandidates* shared    = nullptr)
{
    ZA_ASSERT(!shared || !bothRooms);
    aliasCasters.clear();
    if (shared)
    {
        shared->selected.clear();
    }
    const int selfCasters = self ? static_cast<int>(vr_shadow_self.value) : 0;
    if (!r_drawentities.value && !bothRooms)
    {
        return;
    }
    const entity_t* owner = &cl_entities[ownEntity];
    if (!shared || !shared->collected)
    {
        for (int i = 0; i < cl_numvisedicts; i++)
        {
            entity_t* e = cl_visedicts[i];
            if (!e->model || VR_EntityModelStale(e) || e->model->type != mod_alias ||
                !aliasShadow(e->model->flags, e->alpha))
            {
                continue;
            }
            int level = 0;
            if (VR_IsViewEntity(e))
            {
                if (view::cloneSource(e))
                {
                    continue; // the body's mirror image (vr_bodyclone.cpp): drawn only
                }
                level = modelmeta::has(e->model, modelmeta::Trait::ContainsBody) ? 1 : 2;
            }
            if (shared)
            {
                // Even this light's owner and excluded view models can cast into a later light.
                shared->all.pushBack({e, level ? viewEntityReach(e) : modelReach(e), level});
            }
            else if (e != owner && (!level || selfCasters >= level))
            {
                if (level ? glm::distance(geom::vec(e->origin), light) > radius + viewEntityReach(e)
                          : !touches(e, light, radius))
                {
                    continue;
                }
                aliasCasters.pushBack(e);
            }
        }
    }
    if (shared)
    {
        shared->collected = true;
        for (AliasCandidate& c : shared->all)
        {
            if (c.e == owner || (c.selfLevel && selfCasters < c.selfLevel))
            {
                continue;
            }
            // The original view sphere includes its boundary, touches() excludes it.
            const float distance = glm::distance(geom::vec(c.e->origin), light);
            if (c.selfLevel ? distance > radius + c.reach : !(distance < radius + c.reach))
            {
                continue;
            }
            aliasCasters.pushBack(c.e);
            shared->selected.pushBack(&c);
        }
    }
    // The camera's list has been culled to one room. Virtual-light shadows need blockers on both path segments.
    if (bothRooms)
    {
        for (const int i : entlists::here(ENTLIST_MODEL))
        {
            entity_t* e = &cl_entities[i];
            if (!e->model || e->model->type != mod_alias || e->msgtime != cl.mtime[0] ||
                !aliasShadow(e->model->flags, e->alpha) || i == ownEntity || !touches(e, light, radius) ||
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
// (shadow_depth_holes), so its light goes through a hole and into a crater, and stops at what is left. No box
// (vr_geomod 0's case): never. seat-shared: set by renderLight for its own draws.
bool     worldHoles        = false; // seat-shared: set and read within one renderLight
int      holesLights       = 0;     // seat-shared: lights drawn so, every seat's (lighting::carvedShadowLights)
int      holesRedraws      = 0;     // seat-shared: map lights' cached world depth drawn again (carvedShadowRedraws)
unsigned slotsCarveVersion = 0; // seat-shared: the boxes' version the map lights' cached depth (shared) was checked for
cells::Subscriber slotsCarveCells{"map light shadows", cells::KindBox, 0.f}; // seat-shared: as slotsCarveVersion
cells::Taken      slotsCarveTaken;                                           // seat-shared: its scratch

[[nodiscard]] bool holesNear(const glm::vec3& p, float radius)
{
    if (geomod::boxCount() == 0)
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

// One pass per atlas. A face changes the viewport and (for non-layered models) the view block,
// never the attachment. R_OpenPass supplies this view to the alias renderer.
struct AtlasPass
{
    Cameras  cameras{};
    r_view_t view{};
    qvk_cmd* cmd{};

    void begin(const DepthTarget& target, bool cached)
    {
        view.kind                      = R_VIEW_STILL;
        view.eyes                      = 1;
        view.samples                   = 1;
        view.stream                    = QVK_BEFORE;
        view.zbuffer                   = target.image;
        view.width                     = target.width;
        view.height                    = target.height;
        view.set.storage[QVK_VS_HOLES] = VR_GeomodBoxes();
        const qvk_pass pass{.name  = cached ? "shadow static atlas" : "shadow atlas",
                            .depth = {.image = target.image, .load = cached ? QVK_LOAD : QVK_CLEAR}};
        cmd = R_BeginPass(QVK_BEFORE, &pass, 1, &view);
        qvk_set_view(cmd, &view.set);
    }

    void aliasFace(const glm::mat4& vp)
    {
        ZA_MEMCPY(view.viewproj[0], &vp[0][0], sizeof(view.viewproj[0]));
        R_EyesBlock(&view, view.zbuffer);
        qvk_set_view(cmd, &view.set);
    }
};

qvk_rect tile(const ShadowView& v, float size)
{
    return {static_cast<int>(v.at.x), static_cast<int>(v.at.y), static_cast<int>(size), static_cast<int>(size)};
}

template <class T>
qvk_range upload(const za::Vector<T>& data)
{
    return qvk_upload(data.data(), static_cast<uint32_t>(data.size() * sizeof(T)));
}

void drawIndices(qvk_cmd*         c,
                 qvk_range        ibuf,
                 const glm::mat4& mvp,
                 za::SizeT        first,
                 za::SizeT        count,
                 const glm::vec4& clip,
                 bool             holes,
                 bool             clipped)
{
    if (!count)
    {
        return;
    }
    qvk_block_shadow_depth block;
    ZA_MEMCPY(block.MVP, &mvp[0][0], sizeof(block.MVP));
    ZA_MEMCPY(block.ClipPlane, &clip[0], sizeof(block.ClipPlane));
    const qvk_state     state{.program = static_cast<uint16_t>(holes ? QVK_SHADOW_DEPTH_HOLES : QVK_SHADOW_DEPTH),
                              .vertex  = QVK_V_SHADOW,
                              .cull    = QVK_CULL_NONE,
                              .z       = QVK_Z_WRITE,
                              .planes  = static_cast<uint8_t>(clipped)};
    const qvk_draw_desc draw{.state      = &state,
                             .block      = &block,
                             .blocksize  = sizeof(block),
                             .vertices   = {qvk_all(gl_bmodel_vbo)},
                             .indices    = ibuf,
                             .indexbytes = 4,
                             .count      = static_cast<uint32_t>(count),
                             .first      = static_cast<uint32_t>(first)};
    qvk_draw(c, &draw);
}

void drawFence(qvk_cmd* cmd, qvk_range ibuf, const BrushCaster& caster, const glm::mat4& mvp, const glm::vec4& clip, bool clipped)
{
    const texture_t* t = R_TextureAnimation(caster.mask, caster.e ? caster.e->frame : 0);
    if (!t || !t->gltexture)
        return;
    qvk_block_shadow_fence block{};
    ZA_MEMCPY(block.MVP, &mvp[0][0], sizeof(block.MVP));
    ZA_MEMCPY(block.ClipPlane, &clip[0], sizeof(block.ClipPlane));
    block.Mask_ = TexMgr_Use(t->gltexture);
    const qvk_state     state{.program = QVK_SHADOW_FENCE,
                              .vertex  = QVK_V_WORLD,
                              .cull    = QVK_CULL_NONE,
                              .z       = QVK_Z_WRITE,
                              .planes  = static_cast<uint8_t>(clipped)};
    const qvk_draw_desc draw{.state      = &state,
                             .block      = &block,
                             .blocksize  = sizeof(block),
                             .vertices   = {qvk_all(gl_bmodel_vbo)},
                             .indices    = ibuf,
                             .indexbytes = 4,
                             .count      = static_cast<uint32_t>(caster.count),
                             .first      = static_cast<uint32_t>(caster.first)};
    qvk_draw(cmd, &draw);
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
// shader: viewport indexing), instead of once per face. layeredOverride -1 as the cvar says, 0 or 1 forced
// (vr_shadow_layered_check).
int layeredOverride = -1;

bool layeredShadows()
{
    const bool on = layeredOverride >= 0 ? layeredOverride != 0 : vr_shadow_layered.value != 0.f;
    return on && qvk_device()->viewport_index;
}

// A light's views drawn at once (renderLight, vr_shadow_layered): the same depth as a face at a time. The world and the
// brush casters in one indirect draw (a draw's instances: its faces); each alias caster once, with the faces it
// reaches by the same tests a face at a time makes (R_CullModelForEntity on the face's frustum, the view entities'
// wider sphere, the posed ones in every face), set up once (lerp, matrices, bones); the holey-skinned ones (their
// fragment shader's alpha test) a face at a time after.
void drawLayered(
    AtlasPass&        pass,
    const glm::vec3&  light,
    float             radius,
    const ShadowView* views,
    int               numViews,
    float             size,
    za::SizeT         worldCount,
    bool              brushes,
    bool              aliases,
    unsigned*         faceMask,
    const glm::vec4&  plane,
    qvk_range         ibuf,
    qvk_range         world,
    bool              clipped,
    AliasCandidates*  shared)
{
    qvk_rect       rects[6]{};
    CasterScratch& cs = casterScratch;
    glm::mat4      vps[6]{};
    mplane_t       planes[6][4]{};
    unsigned       visible    = 0u;
    uint32_t       numVisible = 0;
    for (int face = 0; face < numViews; face++)
    {
        const ShadowView& view = views[face];
        rects[face]            = tile(view, size);
        if (!viewVisible(pass.cameras, light, view, radius))
        {
            continue;
        }
        visible |= 1u << face;
        numVisible++;
        vps[face] = viewProj(light, view, size);
        viewFrustum(light, view, size, planes[face]);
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

    qvk_viewports(pass.cmd, rects, numViews);
    if (worldCount || (brushes && !brushCasters.empty()))
    {
        cs.draws.clear();
        cs.entries.clear();
        cs.commands.clear();
        const auto add = [&](za::SizeT first, za::SizeT count, const glm::mat4* model, const glm::vec4& clip)
        {
            if (!count)
            {
                return;
            }
            const za::U32  draw         = static_cast<za::U32>(cs.draws.size());
            LayeredDraw&   d            = cs.draws.emplaceBack();
            const uint32_t baseInstance = static_cast<uint32_t>(cs.entries.size());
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
            cs.commands.pushBack({static_cast<uint32_t>(count), numVisible, static_cast<uint32_t>(first), 0, baseInstance});
        };
        add(0, worldCount, nullptr, plane);
        for (za::SizeT i = 0; brushes && i < cs.brushModels.size(); i++)
        {
            if (brushCasters[i].mask)
                continue;
            add(brushCasters[i].first, brushCasters[i].count, &cs.brushModels[i], glm::transpose(cs.brushModels[i]) * plane);
        }
        if (!cs.commands.empty())
        {
            const qvk_bind draws{7, upload(cs.draws)};
            qvk_state      state{.program = QVK_SHADOW_DEPTH_LAYERED,
                                 .vertex  = QVK_V_SHADOW_FACES,
                                 .cull    = QVK_CULL_NONE,
                                 .z       = QVK_Z_WRITE,
                                 .planes  = static_cast<uint8_t>(clipped)};
            qvk_draw_desc  d{.state       = &state,
                             .storage     = &draws,
                             .numstorage  = 1,
                             .vertices    = {qvk_all(gl_bmodel_vbo), upload(cs.entries)},
                             .indices     = ibuf,
                             .indexbytes  = 4,
                             .indirect    = upload(cs.commands),
                             .numindirect = static_cast<uint32_t>(cs.commands.size())};
            // Only the world's command (first) uses the discard inside a carved box.
            if (worldHoles || world.size)
            {
                if (world.size)
                    d.indices = world;
                if (worldHoles)
                    state.program = QVK_SHADOW_DEPTH_LAYERED_HOLES;
                d.numindirect = 1;
                qvk_draw(pass.cmd, &d);
                state.program = QVK_SHADOW_DEPTH_LAYERED;
                d.indices     = ibuf;
                d.indirect.ofs += sizeof(IndirectCommand);
                d.indirect.size -= sizeof(IndirectCommand);
                d.numindirect = static_cast<uint32_t>(cs.commands.size() - 1);
            }
            if (d.numindirect)
            {
                qvk_draw(pass.cmd, &d);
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
                bits                  = 0;
                AliasCandidate* c     = shared ? shared->selected[i] : nullptr;
                const bool      view  = c ? c->selfLevel != 0 : VR_IsViewEntity(e) != 0;
                const float     reach = view ? (c ? c->reach : viewEntityReach(e)) : 0.f;
                vec3_t          localMins, localMaxs;
                float*          mins = c ? c->mins : localMins;
                float*          maxs = c ? c->maxs : localMaxs;
                if (!c || !c->boxed)
                {
                    R_GetEntityBounds(e, mins, maxs);
                    if (c)
                    {
                        c->boxed = true;
                    }
                }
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
                cs.layered.pushBack({e, static_cast<unsigned char>(bits), cs.posed[i], numViews == 6});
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
        // The holey ones a face at a time, after the layered draws.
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
            qvk_viewports(pass.cmd, &rects[face], 1);
            pass.aliasFace(vps[face]);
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
    // Like holey aliases, cutout brushes need their material. Keep the opaque multi-draw intact.
    for (za::SizeT i = 0; brushes && i < cs.brushModels.size(); ++i)
    {
        const auto& caster = brushCasters[i];
        if (!caster.mask)
            continue;
        const auto& model      = cs.brushModels[i];
        const auto  localPlane = glm::transpose(model) * plane;
        for (int face = 0; face < numViews; ++face)
        {
            if (!(visible & (1u << face)))
                continue;
            qvk_viewports(pass.cmd, &rects[face], 1);
            drawFence(pass.cmd, ibuf, caster, vps[face] * model, localPlane, clipped);
        }
    }
}

// Renders a light's views (tiles of `size` texels) in `target`: `worldCount` indices of the world
// (from 0), the brush casters, and the alias casters. faceMask: the views drawn with moving casters
// in them (viewHasCasters), for the world shader to skip the others' lookups (MapLightShadow).
void renderLight(AtlasPass&        pass,
                 const glm::vec3&  light,
                 float             radius,
                 const ShadowView* views,
                 int               numViews,
                 float             size,
                 za::SizeT         worldCount,
                 bool              brushes,
                 bool              aliases,
                 unsigned*         faceMask = nullptr,
                 const glm::vec4*  clip     = nullptr,
                 AliasCandidates*  shared   = nullptr,
                 qvk_range         world    = {})
{
    const glm::vec4 plane = clip ? *clip : glm::vec4{0.f, 0.f, 0.f, 1.f};
    R_AliasShadowClip(clip ? &plane[0] : nullptr);
    const bool      anyGeometry = !indices.empty();
    const qvk_range ibuf        = anyGeometry ? upload(indices) : qvk_range{};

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
    ZA_ASSERT(!shared || shared->selected.size() == aliasCasters.size());
    posed.resize(aliasCasters.size());
    for (za::SizeT i = 0; aliases && i < aliasCasters.size(); i++)
    {
        AliasCandidate* c = shared ? shared->selected[i] : nullptr;
        if (c && c->posed >= 0)
        {
            posed[i] = static_cast<unsigned char>(c->posed);
            continue;
        }
        const entity_t* e   = aliasCasters[i];
        const auto*     hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
        posed[i]            = hdr->poseverttype == aliashdr_t::PV_IQM && VR_AliasBonePoses(e, nullptr) != 0;
        if (c)
        {
            c->posed = posed[i];
        }
    }
    avatar::shadowLight(light); // your body's head in this light's shadow (vr_shadow_head)
    worldHoles = worldCount && holesNear(light, radius);
    if (worldHoles)
    {
        holesLights++;
    }

    const bool layered = layeredShadows();
    if (layered)
    {
        drawLayered(pass, light, radius, views, numViews, size, worldCount, brushes, aliases, faceMask, plane, ibuf, world, clip != nullptr, shared);
    }
    for (int face = 0; !layered && face < numViews; face++) // a face at a time (vr_shadow_layered 0, or no extension)
    {
        const ShadowView& view = views[face];
        if (!viewVisible(pass.cameras, light, view, radius))
        {
            continue;
        }
        const qvk_rect rect = tile(view, size);
        qvk_viewports(pass.cmd, &rect, 1);
        const glm::mat4 vp = viewProj(light, view, size);
        facesDrawn++;
        if (faceMask && viewHasCasters(light, view, size, brushes, aliases, posed))
        {
            *faceMask |= 1u << face;
        }

        if (worldCount || (brushes && !brushCasters.empty()))
        {
            drawIndices(pass.cmd, world.size ? world : ibuf, vp, 0, worldCount, plane, worldHoles, clip != nullptr);
            for (za::SizeT i = 0; i < brushModels.size(); i++)
            {
                if (brushCasters[i].mask)
                {
                    drawFence(pass.cmd,
                              ibuf,
                              brushCasters[i],
                              vp * brushModels[i],
                              glm::transpose(brushModels[i]) * plane,
                              clip != nullptr);
                    continue;
                }
                drawIndices(pass.cmd,
                            ibuf,
                            vp * brushModels[i],
                            brushCasters[i].first,
                            brushCasters[i].count,
                            glm::transpose(brushModels[i]) * plane,
                            false,
                            clip != nullptr);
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
                pass.aliasFace(vp);
                R_DrawAliasModelsDepth(faceCasters.data(), static_cast<int>(faceCasters.size())); // no lighting set up
                modelsDrawn += static_cast<int>(faceCasters.size());
                ZA_MEMCPY(r_matviewproj, savedViewProj, sizeof(savedViewProj));
            }
            ZA_MEMCPY(frustum, savedFrustum, sizeof(savedFrustum));
        }
    }
    R_AliasShadowClip(nullptr);
}

// grassshade (vr_grass_shadows, a trial): a light's shadow tiles get the grass near the light too (vr_grass.cpp
// drawShadow: depth only, the blades within vr_grass_shadow_radius of the light), so blades shadow the floor, other
// blades and monsters in its light. Flashlight (1): your flashlight's spot tile only. All lights (2, grassshade2):
// every shadowed dynamic light's (a point light's six cube faces, those the light reaches past the near plane), the
// flashlight always and the vr_grass_shadow_lights others nearest you (pickGrassLights).
void grassShadow(AtlasPass& pass, const dlight_t& l, const ShadowView* views, int numViews, float size, const glm::vec3& center, float reach)
{
    QVR_PROFILE("shadow grass");
    const glm::vec3 p{l.origin[0], l.origin[1], l.origin[2]};
    for (int v = 0; v < numViews; ++v)
    {
        if (numViews > 1 && !viewVisible(pass.cameras, p, views[v], l.radius))
        {
            continue;
        }
        const qvk_rect rect = tile(views[v], size);
        qvk_viewports(pass.cmd, &rect, 1);
        const glm::mat4 vp = viewProj(p, views[v], size);
        grass::drawShadow(&vp[0][0], p, center, reach);
    }
}

// ropeshadow (vr_rope_shadows): a light's tiles get the climbable ropes, chains and poles near it (vr_ropeshadow.cpp
// drawTile: their tubes, depth only), after its world, doors and models.
void ropeShadow(AtlasPass&        pass,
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
    for (int v = 0; v < numViews; ++v)
    {
        if (numViews > 1 && !viewVisible(pass.cameras, p, views[v], l.radius))
        {
            continue;
        }
        const qvk_rect rect = tile(views[v], size);
        qvk_viewports(pass.cmd, &rect, 1);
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
    const qmodel_t* world      = nullptr;
    int             generation = -1;
    glm::vec3       center{0.f};
    float           reach = -1.f; // collected for: the world's surfaces within `reach` of `center` (-1: none yet)
    qvk_range       range{};
    Fences          fences;
    uint64_t        used{};
};
WorldCasters worldCasters[seat::maxSeats][MAX_DLIGHTS]; // seat-shared storage, one cache per client slot
struct ShadowCounters
{
    int      passes{};
    uint64_t hits{}, bytes{};
};
ShadowCounters shadowPassCount;
int casterCacheOverride = -1; // vr_shadow_layered_check casters: the mode it draws with (-1: vr_shadow_caster_cache's)

// The immutable portion has its own binding. Brush indices start at zero
// in the frame upload. A buffer referenced this frame is retired by qvk.
qvk_range collectWorldCached(int seatIndex, int slot, const glm::vec3& center, float reach)
{
    const auto* world = cl.worldmodel;
    auto&       wc    = worldCasters[seatIndex][slot];
    const float mode = casterCacheOverride >= 0 ? static_cast<float>(casterCacheOverride) : vr_shadow_caster_cache.value;
    if (mode <= 0.f)
    {
        wc.reach = -1.f;
        wc.fences.clear();
        collectWorld(world->nodes, center, reach, wc.fences);
        return {};
    }
    wc.used = qvk_frame_number();
    if (mode < 2.f && wc.world == world && wc.generation == worldGeneration() && wc.reach >= 0.f &&
        glm::distance(center, wc.center) + reach <= wc.reach)
    {
        ++shadowPassCount.hits;
        return wc.range;
    }
    const bool changed = wc.reach >= 0.f || mode >= 2.f;
    wc.world           = world;
    wc.generation      = worldGeneration();
    wc.center          = center;
    wc.reach           = reach + (changed ? worldCasterMargin : 0.f);
    wc.fences.clear();
    collectWorld(world->nodes, wc.center, wc.reach, wc.fences);
    auto& range = wc.range;
    range.size  = static_cast<uint32_t>(indices.size() * sizeof(za::U32));
    if (range.size)
    {
        if (range.buf.id && (qvk_all(range.buf).size < range.size || qvk_buffer_used_this_frame(range.buf)))
            qvk_buffer_destroy(&range.buf);
        if (!range.buf.id)
            range.buf = qvk_buffer_create("shadow world indices", range.size, indices.data());
        else
            qvk_buffer_write(range.buf, 0, indices.data(), range.size);
        shadowPassCount.bytes += range.size;
    }
    indices.clear();
    return range;
}

using Spot = decltype(dlight_t::spot);
[[nodiscard]] const Spot* spotOf(int index)
{
    if (index < 0 || index >= MAX_DLIGHTS)
        return nullptr;
    const auto& spot = cl_dlights[index].spot;
    return spot.cosInner > spot.cosOuter ? &spot : nullptr;
}

// The tangent of a spot's shadow tile's half angle: its outer cone, and a little more (the
// normal offset and the filter reach past the cone's edge).
[[nodiscard]] float spotSpread(const Spot& s)
{
    const float c = za::clamp(s.cosOuter, 0.1f, 1.f);
    return za::sqrt(1.f - c * c) / c * 1.06f + 0.01f;
}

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
    Fences              fences;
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
    za::Vector<byte>      both;
    za::Vector<Candidate> dlightCandidates; // (selectDlights)
    za::Vector<Candidate> dlightFading;     // (selectDlights: their strength as the score)
    za::Vector<Candidate> mapCandidates;    // the map lights near the viewer
    za::Vector<Request>   requests;         // the faces packed into the atlas
    za::Vector<Request>   estimate;         // a map's lights' faces at once (atlasEstimate)
    za::Vector<qvk_query> checkTimers;      // vr_shadow_layered_check: one query per measured pass
    BrushCandidates       brushCandidates;  // the frame's brush entities (VR_ShadowMaps_Frame: an AD map has hundreds)
    auto                  members()
    {
        return qvr::mem::list(both, dlightCandidates, dlightFading, mapCandidates, requests, estimate, brushCandidates, checkTimers);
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
    mleaf_t* leaf = Mod_PointInLeaf(const_cast<float*>(&eye.x), cl.worldmodel);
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

struct ShadowEyes
{
    glm::vec3             eye;
    const window::Camera* spectator;
    float                 distance(const glm::vec3& p) const
    {
        const float d = glm::distance(p, eye);
        return spectator ? za::min(d, glm::distance(p, spectator->origin)) : d;
    }
};

void selectDlights(const SeatCtx& view, DlightSlots& slots, const ShadowEyes& eyes, float dt)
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
        const float     dist = eyes.distance(p);
        slot.distFade        = distanceFade(dist - l.radius);
        // Muzzle flashes are brief and right by the viewer's gun: last, if at all.
        const bool muzzle   = l.key == view.client().viewentity && l.die - view.client().time <= 0.11;
        const bool eligible = !l.noShadow && slot.distFade > 0.f && !(muzzle && !vr_shadow_muzzleflash.value);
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
        const float     dist    = eyes.distance(geom::vec(l.origin));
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

// The atlas's width: vr_shadow_atlas, capped at the device limit and 8192 (4096 in safe mode).
[[nodiscard]] int atlasWidth()
{
    const float atlasMax = static_cast<float>(
        za::clamp(qvk_device()->max_image, 1024, VR_GPUSafeOff(VR_GPU_SAFE_SHADOW_ATLAS) ? 4096 : 8192));
    return static_cast<int>(pow2Floor(za::clamp(vr_shadow_atlas.value, 1024.f, atlasMax)));
}

// The map lights seat `me` (the pass's) chooses, holds and fades, dt its own passes' time step. The slots (and their
// cached world depth) are every seat's: a light another seat chose shares its slot.
void selectMapLights(const ShadowEyes& eyes, float dt, const int me)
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
    const auto& lights = modellight::mapLights();
    // Leaf PVS decompression uses shared scratch. Keep the union for both cameras.
    const byte* vis = viewPVS(eyes.eye);
    if (vis && eyes.spectator)
    {
        auto&      both  = shadowScratch.both;
        const auto bytes = static_cast<za::SizeT>((cl.worldmodel->numleafs + 7) / 8);
        both.resize(bytes);
        ZA_MEMCPY(both.data(), vis, bytes);
        vis = viewPVS(eyes.spectator->origin);
        if (vis)
        {
            for (za::SizeT j = 0; j < bytes; ++j)
                both[j] |= vis[j];
            vis = both.data();
        }
    }
    za::Vector<Candidate>& candidates = shadowScratch.mapCandidates;
    candidates.clear();
    for (int i = 0; i < static_cast<int>(lights.size()); i++)
    {
        const auto& l     = lights[i];
        const float dist  = eyes.distance(l.pos);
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
        sh.distFade    = distanceFade(eyes.distance(l.pos) - l.value / l.scale);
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
// A single shelf walk for sizing and placement. Wrapping cannot make a
// 3-by-2 block fit if even an empty row is too narrow.
struct Shelves
{
    float x{}, y{}, row{};

    constexpr bool place(float width, float height, float w, float h)
    {
        if (w > width || h > height)
            return false;
        if (x + w > width)
        {
            x = 0.f;
            y += row;
            row = 0.f;
        }
        if (y + h > height)
            return false;
        x += w;
        row = row > h ? row : h;
        return true;
    }
};

static_assert([]
{
    for (int a = 1024; a <= 8192; a *= 2)
        for (int s = 64; s <= 2048; s *= 2)
        {
            Shelves t;
            if (t.place(a, a, 3 * s, 2 * s) != (3 * s <= a))
                return false;
        }
    Shelves t;
    return t.place(2048, 2048, 1536, 1024) && t.place(2048, 2048, 1536, 1024) && t.x == 1536 && t.y == 1024 &&
           !t.place(2048, 2048, 1536, 1024);
}());

float walkRows(za::Vector<Request>& requests, int width, int height, float scale, bool write)
{
    Shelves shelf;
    for (Request& r : requests)
    {
        const float s = za::max(32.f, r.size * scale);
        const float w = r.columns * s;
        if (!shelf.place(static_cast<float>(width), static_cast<float>(height), w, r.rows * s))
            return -1.f;
        if (write)
            *r.origin = {shelf.x - w, shelf.y};
    }
    return shelf.y + shelf.row;
}

// packRows orders the same requests immediately before pack.
float pack(za::Vector<Request>& requests, int atlasSize, int atlasHeight)
{
    for (int divisor = 1; divisor <= 16; divisor *= 2)
    {
        const float scale = 1.f / divisor;
        if (walkRows(requests, atlasSize, atlasHeight, scale, true) < 0.f)
            continue;
        for (const Request& r : requests)
            if (r.packedSize)
                *r.packedSize = za::max(32.f, r.size * scale);
        return scale;
    }
    return 0.f;
}

[[nodiscard]] float packRows(za::Vector<Request>& requests, int atlasSize)
{
    za::quickSort(requests.begin(), requests.end(), [](auto& a, auto& b) { return a.size * a.rows > b.size * b.rows; });
    const float rows = walkRows(requests, atlasSize, 1 << 30, 1.f, false);
    return rows < 0.f ? static_cast<float>(atlasSize) : rows;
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
    const double start = Sys_DoubleTime();
    if (!ensure(atlas, width, height, "shadow atlas"))
    {
        return false;
    }
    if (grow)
    {
        atlasGrowth.lastMs = static_cast<float>((Sys_DoubleTime() - start) * 1000.0);
        atlasGrowth.grows++;
        if (vr_shadow_stats.value != 0.f)
        {
            Con_Printf("shadow atlas: grew to %d x %d (%d MB) in %.2f ms CPU\n",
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

void selectPortalLights(const glm::vec3& eye, Cameras cameras)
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
            bool            visible    = !cameras.count;
            for (int k = 0; !visible && k < cameras.count; ++k)
            {
                visible = true;
                for (const auto& p : cameras.views[k].frustum)
                {
                    if (glm::dot(glm::vec3{p[0], p[1], p[2]}, virtualPos) - p[3] + l.radius < 0.f)
                    {
                        visible = false;
                        break;
                    }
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
                if (glm::dot(geom::vec(spot->dir), d) + reach <= 0.f)
                {
                    continue;
                }
                const float along = glm::dot(geom::vec(spot->dir), d);
                if (glm::length(d - geom::vec(spot->dir) * along) > reach + za::max(along, 0.f) * spotSpread(*spot))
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

void renderPortalLight(AtlasPass& pass, PortalLight& l, const BrushCandidates& candidates)
{
    const auto*     world  = cl.worldmodel;
    const dlight_t& source = cl_dlights[l.index];
    const glm::vec3 origin{source.origin[0], source.origin[1], source.origin[2]};
    const int       own = source.key > 0 && source.key < cl.num_entities ? source.key : 0;
    // Source occlusion is evaluated at the entry point, before the source's backing wall.
    const Cameras saved = pass.cameras;
    pass.cameras        = {};
    ShadowView views[6];
    indices.clear();
    auto& fences = casterScratch.portalFences;
    fences.clear();
    collectWorld(world->nodes, origin, source.radius, fences);
    za::SizeT worldCount = indices.size();
    collectBrushes(candidates, origin, source.radius, false);
    appendFences(fences, world);
    collectAliases(origin, source.radius, own, source.key != cl.viewentity, true);
    renderLight(pass, origin, source.radius, views, cubeViews(l.sourceTile, l.size, views), l.size, worldCount, true, true);
    pass.cameras           = saved;
    const glm::vec3 normal = l.gate.turn * -l.gate.normal;
    const glm::vec4 clip{normal, -glm::dot(normal, l.gate.to)};
    indices.clear();
    fences.clear();
    collectWorld(world->nodes, l.pos, source.radius, fences);
    worldCount = indices.size();
    collectBrushes(candidates, l.pos, source.radius, false);
    appendFences(fences, world);
    collectAliases(l.pos, source.radius, own, source.key != cl.viewentity, true);
    renderLight(pass, l.pos, source.radius, views, cubeViews(l.exitTile, l.size, views), l.size, worldCount, true, true, nullptr, &clip);
}

bool frameEnabled  = false;
int  renderedFrame = -1;
// Splitscreen phase 8: each drawn seat's pass renders its own shadow maps (its eye's lights, its client's dlights,
// casters). seat-shared: the seat the shadow maps were last rendered for
int renderedSeat = 0;
// seat-shared: the passes so far, every seat's (lighting::shadowPasses)


double lastPrint = 0.0; // vr_shadow_stats's last print (VR_ShadowMaps_Frame)
// vr_shadow_layered_check [repeats] [cache]: this frame's shadow maps drawn a face at a time and layered
// (vr_shadow_layered), `repeats` times each, alternating, timed (CPU: the submission; GPU: timestamps reported a few
// frames later), then once more each with the map lights' cached world drawn again too, read back and compared texel by
// texel (both atlases). "cache": as vr_shadow_layered says both times, the casters set up for each light, then once a
// pass (R_AliasDepthCacheBegin). "casters": the dynamic lights' world casters collected exactly, then the wider set
// kept for a moving light (vr_shadow_caster_cache 0, then 2: collectWorldCached).
int  layeredCheckRepeats = 0;
bool layeredCheckCache   = false; // the comparison is the casters' set-up cache off and on
bool layeredCheckCasters = false; // ... the world casters exact and wider
bool setupCacheOn        = true;

void layeredCheck_f()
{
    layeredCheckRepeats = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 500) : 1;
    layeredCheckCache   = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "cache");
    layeredCheckCasters = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "casters");
    if (!qvk_device()->viewport_index && !layeredCheckCache && !layeredCheckCasters)
    {
        Con_Printf("vr_shadow_layered_check: no viewport indexing here, comparing face draws with themselves\n");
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
    if (!qvk_read(t.image, 0, 0, {0, 0, t.width, t.height}, QVK_D32F, out.data()))
    {
        Con_Warning("shadow atlas: depth read failed\n");
        out.clear();
    }
}

// Two read-backs compared: texels that differ, the most they differ (and in units in the last place: depths are
// positive floats, so their bits order as they do), and each one's FNV-1a hash.
struct DepthDiff
{
    bool      complete = true;
    za::SizeT differ   = 0;
    float     most     = 0.f;
    za::U32   mostUlp  = 0u;
    za::U32   hash[2]  = {2166136261u, 2166136261u};
};

DepthDiff compareDepth(const za::Vector<float>& a, const za::Vector<float>& b)
{
    DepthDiff r;
    r.complete         = a.size() == b.size() && !a.empty();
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
    if (!d.complete && t.image.id)
    {
        Con_Warning("  %s: depth comparison incomplete\n", name);
        return;
    }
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

// Timers are ready a few frames after the depth comparison.
void checkTimes()
{
    auto& checkTimers = shadowScratch.checkTimers;
    if (checkTimers.empty())
    {
        return;
    }
    double gpu[2]{};
    for (za::SizeT i = 0; i < checkTimers.size(); ++i)
    {
        uint64_t out[4];
        if (!qvk_query_done(checkTimers[i], out))
        {
            return;
        }
        gpu[i % 2] += static_cast<double>(out[0]) / 1e6;
    }
    const double n = static_cast<double>(checkTimers.size() / 2);
    Con_Printf("vr_shadow_layered_check GPU means (first, second): %.3f ms, %.3f ms\n", gpu[0] / n, gpu[1] / n);
    checkTimers.clear();
}

template <class Render>
void layeredCheck(const Render& renderAll)
{
    const int repeats   = layeredCheckRepeats;
    layeredCheckRepeats = 0;
    auto& checkTimers   = shadowScratch.checkTimers;
    checkTimers.clear();
    double cpu[2]   = {};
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
            const int       calls0 = vr_profcounts.drawcalls;
            qvk_cmd* const  c      = qvk_stream_cmd(QVK_BEFORE);
            const qvk_query query  = qvk_query_begin(c, QVK_Q_TIME, "shadow comparison");
            const double    t0     = Sys_DoubleTime();
            renderAll();
            const double t1 = Sys_DoubleTime();
            int          h = 0, m = 0;
            R_AliasDepthCacheStats(&h, &m);
            hits[way] += h;
            misses[way] += m;
            qvk_query_end(c, query);
            if (!last)
            {
                cpu[way] += (t1 - t0) * 1000.0;
                checkTimers.pushBack(query);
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
        Con_Printf("  %s: %d draw calls, %d faces, %d model draws (%d set up, %d reused); CPU %.3f ms\n",
                   layeredCheckCasters ? (way ? "wider casters" : "exact casters")
                   : layeredCheckCache ? (way ? "set up once " : "each light  ")
                   : way               ? "layered     "
                                       : "face at a time",
                   calls[way],
                   faces[way],
                   models[way],
                   misses[way] / (repeats + 1),
                   hits[way] / (repeats + 1),
                   cpu[way] / repeats);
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
            za::Vector<float> depth;
            readDepth(*t, depth);
            const bool valid = !depth.empty() &&
                               !za::anyOf(depth.begin(), depth.end(), [](float d) { return !(d >= 0.f && d <= 1.f); });
            (valid ? passed : failed)++;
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
    if (!cl.worldmodel || (vr_shadow_dlights.value <= 0.f && vr_shadow_maplights.value <= 0.f))
    {
        return;
    }
    // RenderTarget::ensure clears a new depth image once. Preserve already cached tiles.
    int   slots    = 0;
    int   perSeat  = 0;
    float slotSize = 0.f;
    mapSlotPlan(slots, perSeat, slotSize);
    if (slots > 0)
    {
        int w = 0, h = 0;
        staticAtlasSize(slots, slotSize, w, h);
        (void)ensure(staticAtlas, w, h, "shadow static atlas");
    }
    const int width  = atlasWidth();
    const int height = vr_shadow_atlas_grow.value != 0.f
                           ? atlasRows(width, atlasEstimateFor(width, static_cast<za::SizeT>(slots), slotSize))
                           : width;
    (void)ensure(atlas, width, height, "shadow atlas");
}

// ----------------------------------------------------------------------------
// Engine hooks

extern "C" void VR_ShadowView(r_view_t* v)
{
    // A missing texture takes the core's comparing dummy.
    v->set.image[QVK_VI_SHADOWS]        = atlas.tex;
    v->set.image[QVK_VI_SHADOWS_STATIC] = staticAtlas.tex;
    v->set.storage[QVK_VS_HOLES]        = VR_GeomodBoxes(); // the same discard in the world and shadow passes
}

// Before the round's views are set up. A spectator drawn later in the same frame shares the eyes' maps:
// it cannot overwrite an atlas whose consumers are already recorded in VIEWS.
extern "C" void VR_ShadowMaps_Frame(const r_view_t* round, int count)
{
    checkTimes();
    const auto viewCtx = seat::currentCtx();
    const int  seatNow = viewCtx.index();
    if (count < 1 || (renderedFrame == host_framecount && renderedSeat == seatNow))
    {
        return;
    }
    renderedFrame = host_framecount;
    renderedSeat  = seatNow;
    if (seatNow == 0)
        for (auto& seatCache : worldCasters)
            for (auto& wc : seatCache)
                if ((wc.range.buf.id || !wc.fences.empty()) &&
                    (wc.used + 180 < qvk_frame_number() || wc.world != cl.worldmodel || wc.generation != worldGeneration()))
                {
                    if (wc.range.buf.id)
                        qvk_buffer_destroy(&wc.range.buf);
                    wc = {};
                }
    int first = 0;
    while (first + 1 < count && round[first].kind == R_VIEW_PORTAL)
    {
        ++first;
    }
    const window::Camera* spectator = round[first].kind == R_VIEW_EYE && stereo::spectatorScheduled()
                                          ? &window::spectatorCamera()
                                          : nullptr;
    // Portals already use all faces and all static leaves. Otherwise append
    // the third camera only for the shadow pass, never as an extra scene.
    r_view_t combined[3];
    if (spectator && !first && count <= 2)
    {
        ZA_MEMCPY(combined, round, sizeof(*round) * count);
        auto& camera = combined[count++];
        camera       = {};
        camera.kind  = R_VIEW_SPECTATOR;
        camera.eyes  = 1;
        geom::store(spectator->origin, camera.origin[0]);
        vec3_t a, f, r, u;
        geom::store(spectator->angles, a);
        AngleVectors(a, f, r, u);
        for (int i = 0; i < 4; ++i)
        {
            const float tangent = i < 2 ? spectator->tanX : spectator->tanY;
            const auto  axis    = i < 2 ? geom::vec(r) : geom::vec(u);
            const auto  normal  = glm::normalize(geom::vec(f) * tangent + axis * (i & 1 ? -1.f : 1.f));
            geom::store(normal, camera.frustum[i]);
            camera.frustum[i][3] = glm::dot(normal, spectator->origin);
        }
        round = combined;
    }
    const Cameras cameras{round + first, first == 0 && round[first].kind != R_VIEW_STILL ? count : 0};
    ++shadowPassCount.passes;
    QVR_GPU_PROFILE("shadow maps");
    const double cpuStart = Sys_DoubleTime();
    auto&        history  = shadowHistory.get(viewCtx);
    const float  dt       = static_cast<float>(za::clamp(vr_gametime - history.lastTime, 0.0, 0.1));
    history.lastTime      = vr_gametime;

    const glm::vec3 eye = geom::vec(round[first].origin[0]);
    selectPortalLights(eye, cameras);
    // (r_drawworld's cheat-safe test as R_SetupView makes it, after this pass: its flag here was the last view's, false
    // before a session's first view of a world: that frame had no shadows and freed the atlases, the next made them
    // again; deeppc2: the load's prewarm makes them)
    const bool drawWorld = viewCtx.client().maxclients != 1 || r_drawworld.value != 0.f;
    frameEnabled         = (vr_shadow_dlights.value > 0.f || vr_shadow_maplights.value > 0.f || portalLightCount > 0) &&
                           viewCtx.client().worldmodel && drawWorld;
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
    const ShadowEyes eyes{eye, spectator};
    selectDlights(viewCtx, history.slots, eyes, dt);
    selectMapLights(eyes, dt, seatNow);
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
        // R_MarkSurfaces normally adds static models. Its view hasn't been set up yet.
        if (viewCtx.client().num_statics && r_drawentities.value)
        {
            R_AddShadowStatics(round, count);
        }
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
    const bool multipleDlights = requests.size() > 1;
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
        R_RestoreViewEntities();
        profile::end();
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
    const bool     timing = vr_shadow_stats.value != 0.f;
    qvk_cmd* const before = qvk_stream_cmd(QVK_BEFORE);
    qvk_query      timer{};
    if (timing)
    {
        uint64_t out[4];
        if (qvk_query_done(timers[timerIndex], out))
        {
            if (timers[timerIndex].id)
            {
                lastMs = static_cast<float>(out[0]) / 1e6f;
            }
            timer = qvk_query_begin(before, QVK_Q_TIME, "shadow maps");
        }
    }

    // Everything drawn into the atlases (twice by vr_shadow_layered_check).
    const auto renderAll = [&]()
    {
        R_AliasDepthShare(
            setupCacheOn ? static_cast<int>(vr_shadow_setup_share.value) : 0); // (the check's off way: as before)
        R_AliasDepthCacheBegin(setupCacheOn); // each caster set up once in this pass (r_alias.c)
        facesDrawn  = 0;
        modelsDrawn = 0;
        AtlasPass cached;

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
            if (!cached.cmd)
            {
                cached.begin(staticAtlas, true);
            }
            const qvk_rect area{static_cast<int>(s.staticOrigin.x),
                                static_cast<int>(s.staticOrigin.y),
                                static_cast<int>(3.f * mapSlotSize),
                                static_cast<int>(2.f * mapSlotSize)};
            const float    clear[4]{};
            qvk_clear_rect(cached.cmd, 4, area, clear);
            const float reach = l.value / l.scale;
            if (s.worldReach == reach && s.worldPos == l.pos)
            {
                indices = s.world;
            }
            else
            {
                indices.clear();
                s.fences.clear();
                collectWorld(viewCtx.client().worldmodel->nodes, l.pos, reach, s.fences);
                s.world      = indices;
                s.worldPos   = l.pos;
                s.worldReach = reach;
            }
            const za::SizeT worldCount = indices.size();
            collectGroups(l.pos, l.value / l.scale);
            appendFences(s.fences, viewCtx.client().worldmodel);
            // All six faces: the cache must not depend on where the viewer looks.
            ShadowView views[6];
            renderLight(cached,
                        l.pos,
                        l.value / l.scale,
                        views,
                        cubeViews(s.staticOrigin, mapSlotSize, views),
                        mapSlotSize,
                        worldCount,
                        !brushCasters.empty(),
                        false);
            s.cached = cached.cmd != nullptr;
            mapStats[seatNow].redrawn++;
        }
        R_EndPass(cached.cmd);
        profile::end();

        AtlasPass pass{.cameras = cameras};
        pass.begin(atlas, false);
        profile::begin("dlight shadows", true);
        pickGrassLights(viewCtx, history.slots, eye);
        const bool ropesNear = pickRopeLights(viewCtx, history.slots);
        AliasCandidates* shared = multipleDlights && setupCacheOn && layeredShadows() ? &casterScratch.dynamicAliases : nullptr;
        if (shared)
        {
            shared->collected = false;
            shared->all.clear();
        }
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
                spotBounds(p, geom::vec(spot->dir), l.radius, spot->cosOuter, center, reach);
                ShadowView& v = views[numViews++];
                v.fwd         = geom::vec(spot->dir);
                spotFrame(geom::vec(spot->dir), v.right, v.up);
                v.spread = spotSpread(*spot);
                v.at     = slot.origin;
            }
            else
            {
                numViews = cubeViews(slot.origin, slot.size, views);
            }
            if (pass.cameras.count && !za::anyOf(views, views + numViews, [&](const ShadowView& face) {
                return viewVisible(pass.cameras, p, face, l.radius);
            }))
                continue;
            profile::begin("dlight casters", false);
            indices.clear();
            profile::begin("dlight world casters", false);
            const qvk_range cachedWorld = collectWorldCached(seatNow, i, center, reach);
            profile::end();
            const za::SizeT worldCount = cachedWorld.size / sizeof(za::U32) + indices.size();
            profile::begin("dlight brush casters", false);
            // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: an out-parameter the code fills (it does not follow it)
            collectBrushes(candidates, center, reach, false, !l.noShadow && !l.cutoutsOnly);
            appendFences(worldCasters[seatNow][i].fences, viewCtx.client().worldmodel);
            profile::end();
            profile::begin("dlight alias casters", false);
            collectAliases(center,
                           reach,
                           l.key > 0 && l.key < viewCtx.client().num_entities ? l.key : 0,
                           l.key != viewCtx.client().viewentity,
                           false,
                           shared);
            profile::end();
            profile::end();
            renderLight(pass, p, l.radius, views, numViews, slot.size, worldCount, true, true, nullptr, nullptr, shared, cachedWorld);
            if (grassLights[i])
            {
                grass::shadowLightBegin(eye);
                grassShadow(pass, l, views, numViews, slot.size, center, reach);
            }
            if (ropesNear && ropeLights[i])
            {
                ropeShadow(pass, l, views, numViews, slot.size, center, reach, slot.spot && flashlight::ownsLight(l.key));
            }
        }

        profile::end();

        profile::begin("portal light shadows", true);
        for (int i = 0; i < portalLightCount; i++)
        {
            renderPortalLight(pass, portalLights[i], candidates);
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
            renderLight(pass,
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
        R_EndPass(pass.cmd);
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

    R_RestoreViewEntities();

    cpuMs = cpuMs * 0.9f + static_cast<float>((Sys_DoubleTime() - cpuStart) * 1000.0) * 0.1f;
    if (timing)
    {
        if (timer.id)
        {
            qvk_query_end(before, timer);
            timers[timerIndex] = timer;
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

// With DarkPlaces' falloff, a light's minlight is its ambient share (the shaders read it so), and a
// flash's colour fades out. Lights Quake VR does not tune (EF_DIMLIGHT, EF_BRIGHTLIGHT, the powerups'
// glows) get DarkPlaces' brightness for them: 1.5, 3 for the big ones.
void darkplacesLight(int index, gpulight_t* out)
{
    const dlight_t& dl = cl_dlights[index];
    if (dl.tuned)
    {
        out->minlight = dl.ambient;
        if (dl.fade > 0.f)
        {
            const float k = za::clamp(static_cast<float>((dl.die - cl.time) / dl.fade), 0.f, 1.f);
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
        out->spot[0]  = spot->dir[0] * s;
        out->spot[1]  = spot->dir[1] * s;
        out->spot[2]  = spot->dir[2] * s;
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
    if (index >= 0 && index < MAX_DLIGHTS && out->shadow[2] == 0.f && cl_dlights[index].rig &&
        (VR_ShaderSettings() & QVK_SET_RIG_NOT_ON_WORLD))
    {
        out->shadow2[3] = -1.f;
    }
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
    auto& l   = cl_dlights[index];
    l.tuned   = true;
    l.ambient = ambient;
    l.fade    = fade;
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
    auto&       spot  = cl_dlights[index].spot;
    geom::store(dir / len, spot.dir);
    spot.cosInner = za::cos(glm::radians(inner));
    spot.cosOuter = za::cos(glm::radians(outer));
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
// models' per-pixel loop gives it (ModelDynamicLights in shaders/alias/functions.glsl, the plain loop: DarkPlaces' falloff or Quake's,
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
        cl_dlights[index].rig = true;
    }
}

bool lighting::isRig(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    return index >= 0 && index < MAX_DLIGHTS && dl->rig;
}

qvk_tex lighting::shadowAtlasTexture()
{
    return atlas.tex;
}

int lighting::shadowPasses()
{
    return shadowPassCount.passes;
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
        cl_dlights[index].noShadow    = true;
        cl_dlights[index].cutoutsOnly = false;
    }
}

void lighting::dlightPastCutouts(const dlight_t* dl)
{
    const za::PtrDiffT index = dl - cl_dlights;
    if (index >= 0 && index < MAX_DLIGHTS)
    {
        cl_dlights[index].noShadow    = false;
        cl_dlights[index].cutoutsOnly = true;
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
        flags |= 256u; // the map lights' shadows of moving things on the models' own light too (ModelDynamicLights in
                       // shaders/alias/functions.glsl, propshadow)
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
    r_framedata.ambient[3] = weather::wetGate(); // the wet look where rain reaches (shaders/world/world.frag; 0: none)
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

    ao::upload(); // dynamic occluders for this eye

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
    if (vr_gl_world_unlit.value == 0.f || !R_WorldSplitForms() || !cl.worldmodel || !cl.worldmodel->nodes)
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

// R_PostProcess: the eyes are neutral unless the player sets the headset's own gamma and contrast;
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
    // Both the shader's cutoff and the pipeline flag follow this decision. Without alphaToOne
    // use the ordinary cutout test, keeping MSAA and mip coverage on the rest of the scene.
    return vr_alpha_coverage.value != 0.f && framebufs.scene.samples > 1 && qvk_device()->alpha_to_one;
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
#ifndef QVR_RELEASE
    Cmd_AddCommand("vr_shadow_contracts",
                   ([]
    {
        int      failed = 0;
        dlight_t saved[2];
        // Colliding key, lifetime and slot. Read in the reverse of update order.
        for (int i = 0; i < 2; ++i)
        {
            const seat::Scope in(i);
            auto&             l = cl_dlights[0];
            saved[i]            = l;
            l                   = {};
            l.key               = 123;
            l.die               = 5.f;
            dlightLook(&l, 0.25f * (i + 1), i + 1.f);
            dlightSpot(&l, {1.f - i, static_cast<float>(i), 0.f}, 15.f, 30.f);
            if (i)
                dlightRig(&l);
            else
                dlightNoShadow(&l);
        }
        for (int i = 1; i >= 0; --i)
        {
            const seat::Scope in(i);
            auto&             l = cl_dlights[0];
            gpulight_t        gpu{};
            darkplacesLight(0, &gpu);
            const auto* spot = spotOf(0);
            failed += !spot || spot->dir[i] != 1.f || gpu.minlight != 0.25f * (i + 1) || l.fade != i + 1.f ||
                      isRig(&l) != (i == 1) || l.noShadow != (i == 0);
            l = {};
            failed += spotOf(0) != nullptr || l.tuned || l.noShadow || isRig(&l);
            l = saved[i];
        }
        r_view_t cameras[2]{};
        cameras[0].frustum[0][0] = 1.f;
        cameras[0].frustum[0][3] = 100.f;
        cameras[1].frustum[0][0] = -1.f;
        ShadowView face{};
        face.fwd = {-1.f, 0.f, 0.f};
        failed += viewVisible({cameras, 1}, {}, face, 10.f);
        failed += !viewVisible({cameras, 2}, {}, face, 10.f);
        testkit::verdict("shadow contracts", 6 - failed, failed);
    }));
#endif
    Cmd_AddCommand("vr_shadow_uploads",
                   []
    {
        Con_Printf("shadow uploads: %llu hits, %llu bytes\n",
                   static_cast<unsigned long long>(shadowPassCount.hits),
                   static_cast<unsigned long long>(shadowPassCount.bytes));
    });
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
