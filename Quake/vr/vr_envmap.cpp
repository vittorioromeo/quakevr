// vr_envmap.cpp -- see vr_envmap.hpp.

#include <stddef.h>
#include <stdio.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "r_passes.h"
#include "qvk_programs.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_engine_render.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_adweapons.hpp"
#include "vr_envmap.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "vr_lighting.hpp"
#include "vr_profile.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"
#include "vr_api_render.h"
#include "vr_api_fs.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"


extern "C" float skyflatcolor[3]; // gl_sky.c: the sky's average colour

namespace qvr::envmap
{
namespace
{

constexpr int   size         = 64;  // each face's texels
constexpr int   levels       = 7;   // 64 down to 1
constexpr float nearZ        = 2.f; // units
constexpr int   stillEvery   = 8;   // frames between faces while the cube's place hasn't moved
constexpr float moveUnits    = 4.f; // how far the hands move before the cube follows them
constexpr int   wantedFrames = 30;  // frames the cube is kept up to date after a model last used it
static_assert(sizeof(qvk_block_envmap::Styles) == sizeof(r_lightbuffer.lightstyles));

qvk_buffer colorBuffer{}; // per vertex of the brush models' vertex buffer: albedo, emissive (RGBA8 each)
qvk_buffer indexBuffer{}; // the world's faces but the sky, as triangles, a texture's together
int        numIndices = 0;

// A texture's triangles in the index buffer (the water cube draws them with it bound).
struct TexRange
{
    texture_t* texture;
    int        first, count;
};
za::Vector<TexRange> texRanges;

// The world's level water and slime faces seen from above (not teleports' or lava's), for the water cube's place:
// the face's height, its box across, the leaf over it (its PVS bit).
struct LevelLiquid
{
    float     z;
    glm::vec2 mins, maxs;
    glm::vec2 mid;  // its vertices' centroid
    int       leaf; // the one over it, in the PVS's bits (the leaf's number less 1)
};
za::Vector<LevelLiquid> levelLiquids;

// What the buffers were made for.
const qmodel_t* builtWorld      = nullptr;
int             builtGeneration = -1;
qvk_buffer      builtVbo{};
za::SizeT       builtVboSize = 0;

// The weapons' cube of one seat.
struct WeaponCube
{
    qvk_image cube{};
    qvk_image depth{};
    // Its faces done since it was made (6: usable), the next face, where the current round of faces is seen from,
    // frames since the last face.
    int       facesDone = 0;
    int       nextFace  = 0;
    glm::vec3 centre{0.f};
    bool      centreValid = false;
    int       sinceFace   = 0;
    int       lastWanted  = -1000; // host_framecount a model last asked for reflections

    [[nodiscard]] bool ready() const
    {
        return cube.id && facesDone >= 6;
    }
};

// The water's two cubes of one seat (namespace wet).
struct WaterCubes
{
    struct Cube
    {
        qvk_image tex{};
        glm::vec3 centre{0.f};
        float     planeZ = 0.f;
        bool      valid  = false;
    };
    Cube      cubes[2];
    int       front = 0;
    qvk_image depth{};
    bool      active     = false; // a surface was chosen this frame (the shaders read the front cube)
    bool      inRound    = false; // a round of faces under way into the back cube
    int       nextFace   = 0;
    int       sinceRound = 0;
};

struct SeatCubes
{
    WeaponCube weapon;
    WaterCubes water;
    Place      at{};
    bool       turn      = false;
    bool       scheduled = false;
};
// Each seat's own (its hands and the water near it are not the others'), made as it first needs them; freed by
// shutdown(), their contents forgotten with the map's buffers (destroyWorld).
SeatCubes cubes[seat::maxSeats];
// The cubes the shaders read: the seat's last given to update(), as each view is drawn right after its own.
SeatCubes* active = nullptr;

// The cube map's faces (+X -X +Y -Y +Z -Z), where each looks and its up.
const glm::vec3 faceForward[6] =
    {{1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, -1.f}};
const glm::vec3 faceUp[6] =
    {{0.f, -1.f, 0.f}, {0.f, -1.f, 0.f}, {0.f, 0.f, 1.f}, {0.f, 0.f, -1.f}, {0.f, -1.f, 0.f}, {0.f, -1.f, 0.f}};

// alpha: the water cube's flag (the fragment shader's in_albedo.a): 255 its texture, 128 a cutout's, 0 the colour
[[nodiscard]] za::U32 packColor(const glm::vec3& c, za::U32 alpha = 255u)
{
    const glm::uvec3 u = glm::uvec3(glm::clamp(c, 0.f, 1.f) * 255.f + 0.5f);
    return u.r | (u.g << 8) | (u.b << 16) | (alpha << 24);
}

// The smallest mip of each texture, replacements included. Most are one texel. Reduce the others on the GPU
// and wait once at map load (waiting once per texture cost 200+ ms on AD's maps, archive/PERF_1_1.md).
void averageColors(za::Span<const gltexture_t* const>                           textures,
                   ankerl::unordered_dense::map<const gltexture_t*, glm::vec4>& out)
{
    if (textures.empty())
    {
        return;
    }
    za::Vector<glm::uvec4> sources;
    for (const gltexture_t* t : textures)
    {
        const qvk_image_desc* d     = qvk_image_info(t->image);
        const int             level = d->levels - 1;
        const int             w     = za::max(1, d->width >> level);
        const int             h     = za::max(1, d->height >> level);
        const bool            ok    = t->image.id && d->kind == QVK_2D && w * h <= 256 * 256;
        sources.pushBack({ok ? qvk_sample(t->image, QVK_MIP_NEAREST) : 0u, level, w, h});
    }

    za::Vector<glm::vec4> colors(textures.size());
    const qvk_range       dst = qvk_gpu_space(static_cast<za::U32>(colors.size() * sizeof(colors[0])));
    const qvk_bind bindings[] = {{0, qvk_upload(sources.data(), static_cast<za::U32>(sources.size() * sizeof(sources[0])))},
                                 {1, dst}};
    const qvk_dispatch_desc d{.program    = QVK_ENVMAP_AVERAGE,
                              .storage    = bindings,
                              .numstorage = 2,
                              .x          = static_cast<za::U32>((textures.size() + 63) / 64),
                              .y          = 1,
                              .z          = 1};
    qvk_dispatch(qvk_stream_cmd(QVK_BEFORE), &d);
    const bool read = qvk_read_buffer(dst, colors.data());
    for (za::SizeT i = 0; i < textures.size(); i++)
    {
        out[textures[i]] = read && sources[i].x ? colors[i] : glm::vec4{0.5f, 0.5f, 0.5f, 1.f};
    }
}

void destroyWorld()
{
    qvk_buffer_destroy(&colorBuffer);
    qvk_buffer_destroy(&indexBuffer);
    numIndices = 0;
    texRanges.clear();
    levelLiquids.clear();
    builtWorld   = nullptr;
    builtVbo     = {};
    builtVboSize = 0;
    for (SeatCubes& c : cubes)
    {
        c.weapon.facesDone   = 0;
        c.weapon.centreValid = false;
        for (WaterCubes::Cube& w : c.water.cubes)
        {
            w.valid = false;
        }
        c.water.inRound = false;
        c.water.active  = false;
    }
}

// The world's faces (not its brush entities, not the sky: the cube is cleared to the sky's colour), each in its
// texture's average colour: lit by the lightmap, its fullbright texels glowing; liquids unlit.
void buildWorld()
{
    destroyWorld();
    const double    start    = Sys_DoubleTime();
    qmodel_t*       m        = cl.worldmodel;
    const za::SizeT numVerts = gl_bmodel_vbo_size / sizeof(glvert_t);
    if (!m || !gl_bmodel_vbo.id || !numVerts)
    {
        return;
    }

    struct Colors
    {
        za::U32 albedo, emissive; // packed
    };
    ankerl::unordered_dense::map<const texture_t*, Colors>        colors;
    za::Vector<za::U32>                                           perVertex(numVerts * 2, 0u);
    ankerl::unordered_dense::map<texture_t*, za::Vector<za::U32>> byTexture;
    za::Vector<texture_t*>                                        textureOrder; // as first met (the same each build)
    // The faces drawn, their texture (null: none)
    const auto faceTexture = [&](const msurface_t* s) -> texture_t*
    {
        if ((s->flags & SURF_DRAWSKY) || s->numedges < 3 || s->vbo_firstvert < 0 ||
            static_cast<za::SizeT>(s->vbo_firstvert + s->numedges) > numVerts)
        {
            return nullptr;
        }
        texture_t* t = m->textures[s->texinfo->texnum];
        return t && t->gltexture ? t : nullptr;
    };

    // Their textures' averages first, in one readback.
    ankerl::unordered_dense::map<const gltexture_t*, glm::vec4> averages;
    {
        ankerl::unordered_dense::set<const gltexture_t*> seen;
        za::Vector<const gltexture_t*>                   wanted;
        for (int i = 0; i < m->nummodelsurfaces; i++)
        {
            if (const texture_t* t = faceTexture(&m->surfaces[m->firstmodelsurface + i]))
            {
                for (const gltexture_t* g : {t->gltexture, t->fullbright})
                {
                    if (g && seen.insert(g).second)
                    {
                        wanted.pushBack(g);
                    }
                }
            }
        }
        averageColors(wanted, averages);
    }
    const auto averageColor = [&](const gltexture_t* g) { return averages.find(g)->second; };

    for (int i = 0; i < m->nummodelsurfaces; i++)
    {
        const msurface_t* s = &m->surfaces[m->firstmodelsurface + i];
        texture_t*        t = faceTexture(s);
        if (!t)
        {
            continue;
        }
        if ((t->type == TEXTYPE_WATER || t->type == TEXTYPE_SLIME) && za::fabs(s->plane->normal[2]) > 0.99f)
        {
            // (both sides of a level face share its plane; seen from above where the air is over it)
            LevelLiquid l{};
            l.z    = s->plane->dist * s->plane->normal[2];
            l.mins = {s->mins[0], s->mins[1]};
            l.maxs = {s->maxs[0], s->maxs[1]};
            glm::vec2 mid{0.f}; // its vertices' centroid (in the face: it is convex)
            for (int k = 0; k < s->numedges; k++)
            {
                const int    e = m->surfedges[s->firstedge + k];
                const float* v = m->vertexes[e >= 0 ? m->edges[e].v[0] : m->edges[-e].v[1]].position;
                mid += glm::vec2{v[0], v[1]};
            }
            mid /= static_cast<float>(s->numedges);
            l.mid                = mid;
            vec3_t         above = {mid.x, mid.y, l.z + 2.f};
            const mleaf_t* leaf  = Mod_PointInLeaf(above, m);
            l.leaf = leaf && leaf->contents != CONTENTS_SOLID ? static_cast<int>(leaf - m->leafs) - 1 : -1;
            if (l.leaf >= 0 && leaf->contents == CONTENTS_EMPTY)
            {
                levelLiquids.pushBack(l);
            }
        }
        auto it = colors.find(t);
        if (it == colors.end())
        {
            const glm::vec4 base = averageColor(t->gltexture);
            glm::vec3       albedo{base};
            glm::vec3       emissive{0.f};
            if (t->type != TEXTYPE_CUTOUT && !TEXTYPE_ISLIQUID(t->type))
            {
                // Ironwail's fullbright texels in the texture's alpha (0: unlit), or a texture of their own.
                albedo   = glm::vec3{base} * base.a;
                emissive = glm::vec3{base} * (1.f - base.a);
            }
            if (t->fullbright)
            {
                emissive += glm::vec3{averageColor(t->fullbright)};
            }
            const za::U32 flag = TEXTYPE_ISLIQUID(t->type) ? 0u : t->type == TEXTYPE_CUTOUT ? 128u : 255u;
            it                 = colors.emplace(t, Colors{packColor(albedo, flag), packColor(emissive)}).first;
        }
        for (int k = 0; k < s->numedges; k++)
        {
            perVertex[(s->vbo_firstvert + k) * 2]     = it->second.albedo;
            perVertex[(s->vbo_firstvert + k) * 2 + 1] = it->second.emissive;
        }
        auto bt = byTexture.find(t);
        if (bt == byTexture.end())
        {
            bt = byTexture.emplace(t, za::Vector<za::U32>{}).first;
            textureOrder.pushBack(t);
        }
        for (int k = 2; k < s->numedges; k++)
        {
            bt->second.pushBack(s->vbo_firstvert);
            bt->second.pushBack(s->vbo_firstvert + k - 1);
            bt->second.pushBack(s->vbo_firstvert + k);
        }
    }

    za::Vector<za::U32> indices;
    for (texture_t* t : textureOrder)
    {
        const za::Vector<za::U32>& list = byTexture.find(t)->second;
        texRanges.pushBack(TexRange{t, static_cast<int>(indices.size()), static_cast<int>(list.size())});
        for (const za::U32 index : list)
        {
            indices.pushBack(index);
        }
    }

    builtWorld      = m;
    builtGeneration = worldGeneration();
    builtVbo        = gl_bmodel_vbo;
    builtVboSize    = gl_bmodel_vbo_size;
    if (indices.empty())
    {
        return;
    }
    colorBuffer = qvk_buffer_create("vr envmap colours",
                                    static_cast<za::U32>(perVertex.size() * sizeof(perVertex[0])),
                                    perVertex.data());
    indexBuffer = qvk_buffer_create("vr envmap indices",
                                    static_cast<za::U32>(indices.size() * sizeof(indices[0])),
                                    indices.data());
    numIndices  = static_cast<int>(indices.size());
    Con_DPrintf("VR envmap: %d triangles, %d textures, built in %.1f ms\n",
                numIndices / 3,
                static_cast<int>(colors.size()),
                (Sys_DoubleTime() - start) * 1000.0);
}

[[nodiscard]] qvk_image makeCube(const char* label, int side, int mips, qvk_format format)
{
    const qvk_image_desc d{.name   = label,
                           .format = format,
                           .kind   = QVK_CUBE,
                           .width  = side,
                           .height = side,
                           .levels = mips,
                           .use    = QVK_DRAWN | QVK_COPIED};
    return qvk_image_create(&d);
}

[[nodiscard]] qvk_image makeDepth(int side)
{
    const qvk_image_desc d{.name = "vr envmap depth", .format = QVK_D32F, .width = side, .height = side, .use = QVK_DRAWN | QVK_TILE};
    return qvk_image_create(&d);
}

[[nodiscard]] bool ensureTargets(WeaponCube& w)
{
    if (!w.cube.id)
    {
        // The reflection's roughness levels use filtered blits. Some devices can
        // draw the packed format but cannot scale it (including lavapipe).
        w.cube  = makeCube("vr weapon cube", size, levels, qvk_device()->rg11_blit ? QVK_RG11B10F : QVK_RGBA16F);
        w.depth = makeDepth(size);
    }
    return w.cube.id && w.depth.id;
}

void destroy(WeaponCube& w)
{
    qvk_image_destroy(&w.cube);
    qvk_image_destroy(&w.depth);
    w = {};
}

// Where the weapons' cube is seen from: between the hands, or the eye if that is in a wall.
[[nodiscard]] glm::vec3 weaponPlace(const SeatCtx& ctx, const Place& at)
{
    vec3_t q{at.hands.x, at.hands.y, at.hands.z};
    return Mod_PointInLeaf(q, ctx.client().worldmodel)->contents == CONTENTS_SOLID ? at.eye : at.hands;
}

// A face's own pass. Positive height, like a regular world image. Its first row is the first row
// of the cube face. Infinite reversed depth, depth = near / distance.
void drawFace(qvk_image tex, qvk_image depth, int face, const glm::vec3& at, const float clear[4], bool textured)
{
    glm::mat4 proj{0.f};
    proj[0][0]               = 1.f; // 90 degrees
    proj[1][1]               = 1.f;
    proj[2][3]               = -1.f;
    proj[3][2]               = nearZ;
    const glm::mat4 viewProj = proj * glm::lookAt(at, at + faceForward[face], faceUp[face]);

    qvk_pass pass{};
    pass.name           = textured ? "water cube" : "weapon cube";
    pass.color[0].image = tex;
    pass.color[0].layer = face;
    pass.color[0].load  = QVK_CLEAR;
    ZA_MEMCPY(pass.color[0].clear, clear, sizeof(pass.color[0].clear));
    pass.depth.image = depth;
    pass.depth.load  = QVK_CLEAR;
    pass.depth.store = QVK_DROP;
    qvk_cmd* cmd     = R_BeginPass(QVK_BEFORE, &pass, 1, nullptr);
    if (!cmd)
    {
        return;
    }
    const qvk_view none{};
    qvk_set_view(cmd, &none);

    qvk_block_envmap block{};
    ZA_MEMCPY(block.FaceViewProj, glm::value_ptr(viewProj), sizeof(block.FaceViewProj));
    geom::store(at, block.Centre);
    block.LightmapScale[0] = 1.f;
    block.LightmapScale[1] = R_LightmapVScale();
    block.Contrast         = lighting::lightContrast();
    block.Ambient          = lighting::ambientFloor();
    ZA_MEMCPY(block.Styles, r_lightbuffer.lightstyles, sizeof(block.Styles));
    block.LMTex_ = TexMgr_Use(lightmap_texture);

    static constexpr qvk_state state{.program = QVK_ENVMAP, .vertex = QVK_V_ENVMAP, .cull = QVK_CULL_NONE, .z = QVK_Z_WRITE};
    qvk_draw_desc d{.state      = &state,
                    .block      = &block,
                    .blocksize  = sizeof(block),
                    .vertices   = {qvk_all(gl_bmodel_vbo), qvk_all(colorBuffer)},
                    .indices    = qvk_all(indexBuffer),
                    .indexbytes = 4};
    if (!textured)
    {
        d.count = static_cast<za::U32>(numIndices);
        qvk_draw(cmd, &d);
    }
    else
    {
        for (const TexRange& r : texRanges)
        {
            const texture_t* t = R_TextureAnimation(r.texture, 0);
            if (!t || !t->gltexture)
            {
                t = r.texture;
            }
            block.Tex_           = TexMgr_Use(t->gltexture);
            block.FullbrightTex_ = t->fullbright ? TexMgr_Use(t->fullbright) : 0u;
            block.Textured       = t->fullbright ? 2 : 1;
            d.count              = static_cast<za::U32>(r.count);
            d.first              = static_cast<za::U32>(r.first);
            qvk_draw(cmd, &d);
        }
    }
    R_EndPass(cmd);
}

// The world's buffers for this map (made again for a new one, or the brush models' vertices made again).
[[nodiscard]] bool ensureWorld()
{
    if (builtWorld != cl.worldmodel || builtGeneration != worldGeneration() || builtVbo.id != gl_bmodel_vbo.id ||
        builtVboSize != gl_bmodel_vbo_size)
    {
        QVR_PROFILE("env cube build");
        buildWorld();
    }
    return numIndices != 0;
}

// ----------------------------------------------------------------------------
// The water's cube (vr_water_reflections): the room round the level water or slime nearest the eye that it sees
// from above, as seen from just over that surface (`above` units), textured (the weapons' cube has each texture's
// average colour: fine on a gun's small curved metal, blotchy in a calm pool), its texels' distances from its centre
// in alpha. The liquid shaders (LiquidReflection in shaders/world/liquid.glsl) follow the reflected ray from each point
// of the surface out to the distances it gives, for a reflection where things are (not at infinity, as a plain cube
// map's). Two cubes in turn: a round of six faces (two a frame) is drawn into the back one from one place while the
// front one is read, then they swap, so the faces read are all seen from where the shaders think.
namespace wet
{

constexpr int   size   = 128;        // each face's texels
constexpr int   levels = 8;          // 128 down to 1
constexpr float above  = 8.f;        // units over the surface its centre is
constexpr float range  = 1536.f;     // how far from the head a surface may be to be chosen
constexpr float switchMargin = 64.f; // how much nearer another height's surface must be to take the cube from this one's
constexpr float moveUnits     = 32.f; // how far the place wanted moves before a cube is made there
constexpr int   facesPerFrame = 2;
constexpr int   refreshEvery  = 12; // frames between rounds while the place stays (flickering lights, doors)
constexpr float skyDistance   = 8192.f;
constexpr float fadeDistance  = 1280.f; // how far across from its centre the reflection fades out (from 0.6 of it)

using Cube = WaterCubes::Cube;

[[nodiscard]] bool ensureTargets(WaterCubes& w)
{
    if (!w.depth.id)
    {
        for (Cube& c : w.cubes)
        {
            c.tex = makeCube("vr water cube", size, levels, QVK_RGBA16F);
        }
        w.depth = makeDepth(size);
    }
    return w.depth.id && w.cubes[0].tex.id && w.cubes[1].tex.id;
}

void destroy(WaterCubes& w)
{
    for (Cube& c : w.cubes)
    {
        qvk_image_destroy(&c.tex);
    }
    qvk_image_destroy(&w.depth);
    w = {};
}

// Where the cube is wanted: over the level water or slime nearest the head (within `range`) that is below it and in
// its PVS, at the point of that face nearest the head (its centroid if that is in a wall); keeping to the height of
// the cube read unless another's is clearly nearer. False: none (or the head in a wall or a liquid).
[[nodiscard]] bool wantedPlace(const WaterCubes& w, qmodel_t* world, const glm::vec3& head, glm::vec3& at, float& planeZ)
{
    vec3_t   h{head.x, head.y, head.z};
    mleaf_t* leaf = Mod_PointInLeaf(h, world);
    if (!leaf || leaf->contents != CONTENTS_EMPTY)
    {
        return false;
    }
    const byte*        vis      = Mod_LeafPVS(leaf, world);
    const Cube&        f        = w.cubes[w.front];
    const LevelLiquid* best     = nullptr;
    const LevelLiquid* bestHere = nullptr; // at the front cube's height
    float              bestDist = range, bestHereDist = range;
    for (const LevelLiquid& l : levelLiquids)
    {
        if (l.z > head.z - 1.f || (vis && !(vis[l.leaf >> 3] & (1 << (l.leaf & 7)))))
        {
            continue;
        }
        const glm::vec2 nearest = glm::clamp(glm::vec2{head}, l.mins, l.maxs);
        const float     d       = glm::length(glm::vec3{nearest - glm::vec2{head}, l.z - head.z});
        if (d < bestDist)
        {
            bestDist = d;
            best     = &l;
        }
        if (f.valid && za::fabs(l.z - f.planeZ) < 0.5f && d < bestHereDist)
        {
            bestHereDist = d;
            bestHere     = &l;
        }
    }
    if (bestHere && bestHereDist <= bestDist + switchMargin)
    {
        best = bestHere;
    }
    if (!best)
    {
        return false;
    }
    planeZ = best->z;
    at     = glm::vec3{glm::clamp(glm::vec2{head}, best->mins, best->maxs), best->z + above};
    vec3_t p{at.x, at.y, at.z};
    if (Mod_PointInLeaf(p, world)->contents == CONTENTS_SOLID)
    {
        at = glm::vec3{best->mid, best->z + above};
    }
    return true;
}

void update(WaterCubes& w, const SeatCtx& ctx, const glm::vec3& eye, bool turn)
{
    w.active        = false;
    qmodel_t* world = ctx.client().worldmodel;
    if (vr_water_reflections.value <= 0.f || vr_water_fresnel.value <= 0.f || !world || !lightmap_texture)
    {
        return;
    }
    if (!ensureWorld() || levelLiquids.empty() || !ensureTargets(w))
    {
        return;
    }
    glm::vec3 at;
    float     planeZ = 0.f;
    if (!wantedPlace(w, world, eye, at, planeZ))
    {
        return;
    }
    w.active = true;

    Cube& f = w.cubes[w.front];
    Cube& b = w.cubes[1 - w.front];
    if (!w.inRound)
    {
        const bool moved = !f.valid || za::fabs(planeZ - f.planeZ) > 0.5f || glm::distance(at, f.centre) > moveUnits;
        w.sinceRound += !moved;
        if (!turn || (!moved && w.sinceRound < refreshEvery))
        {
            return;
        }
        w.inRound    = true;
        w.nextFace   = 0;
        w.sinceRound = 0;
        b.valid      = false;
        b.centre     = moved ? at : f.centre;
        b.planeZ     = moved ? planeZ : f.planeZ;
    }
    if (!turn)
    {
        return;
    }

    QVR_GPU_PROFILE("water cube");
    const float sky[4] = {skyflatcolor[0], skyflatcolor[1], skyflatcolor[2], skyDistance};
    for (int i = 0; i < facesPerFrame && w.nextFace < 6; i++)
    {
        drawFace(b.tex, w.depth, w.nextFace++, b.centre, sky, true);
    }
    if (w.nextFace >= 6)
    {
        qvk_mips(qvk_stream_cmd(QVK_BEFORE), b.tex, -1);
        b.valid   = true;
        w.front   = 1 - w.front;
        w.inRound = false;
    }
}

} // namespace wet

} // namespace

void prepare()
{
    if ((vr_weapon_reflections.value > 0.f || vr_water_reflections.value != 0.f) && cl.worldmodel && lightmap_texture)
    {
        QVR_PROFILE("env cube build");
        if (!ensureWorld())
        {
            return;
        }
        for (int i = 0; i < seat::maxSeats; i++)
        {
            if (!seat::plays(i))
            {
                continue; // (one who joins later: made as its first view is drawn)
            }
            if (vr_weapon_reflections.value > 0.f)
            {
                (void)ensureTargets(cubes[i].weapon);
            }
            if (vr_water_reflections.value > 0.f && !levelLiquids.empty())
            {
                (void)wet::ensureTargets(cubes[i].water);
            }
        }
    }
}

void update(const SeatCtx& ctx, const Place& at, bool turn)
{
    SeatCubes& seat = cubes[ctx.index()];
    active          = &seat;
    seat.at         = at;
    seat.turn       = turn;
    seat.scheduled  = true;
}

static void drawCubes(SeatCubes& seat, const SeatCtx& ctx)
{
    const Place& at   = seat.at;
    const bool   turn = seat.turn;
    wet::update(seat.water, ctx, at.eye, turn); // the water's (vr_water_reflections)

    WeaponCube& w = seat.weapon;
    if (vr_weapon_reflections.value <= 0.f || !ctx.client().worldmodel || !lightmap_texture ||
        host_framecount - w.lastWanted > wantedFrames)
    {
        return;
    }
    if (!ensureWorld() || !ensureTargets(w))
    {
        return;
    }

    // One face a frame while the cube's round is under way or the hands have moved, else one every few frames
    // (flickering lights, doors); each round of six faces is seen from one place.
    const glm::vec3 p     = weaponPlace(ctx, at);
    const bool      moved = !w.centreValid || glm::distance(p, w.centre) > moveUnits;
    ++w.sinceFace;
    if (!turn || (w.facesDone >= 6 && !moved && w.sinceFace < stillEvery))
    {
        return;
    }
    if (w.nextFace == 0)
    {
        w.centre      = p;
        w.centreValid = true;
    }
    w.sinceFace = 0;

    QVR_GPU_PROFILE("env cube");
    const int   face   = w.nextFace;
    const float sky[4] = {0.16f, 0.17f, 0.2f, 1.f};
    drawFace(w.cube, w.depth, face, w.centre, sky, false);
    qvk_mips(qvk_stream_cmd(QVK_BEFORE), w.cube, face);
    w.nextFace  = (w.nextFace + 1) % 6;
    w.facesDone = za::min(w.facesDone + 1, 1 << 20);
}

// Once for both eyes. An extra round (a spectator's, or the second eye) reuses the first one's cubes.
extern "C" void VR_EnvCubes_Frame(const r_view_t*, int)
{
    if (active && active->scheduled)
    {
        active->scheduled = false;
        seat::withLocalSeat(static_cast<int>(active - cubes), [](const SeatCtx& ctx) { drawCubes(*active, ctx); });
    }
}

// What the shaders read now (none: no seat's cubes made yet).
[[nodiscard]] bool ready()
{
    return active && active->weapon.ready();
}

[[nodiscard]] glm::vec3 place()
{
    return active ? active->weapon.centre : glm::vec3{0.f};
}

[[nodiscard]] const WaterCubes::Cube* waterCube()
{
    if (!active || !active->water.active || !active->water.cubes[active->water.front].valid)
    {
        return nullptr;
    }
    return &active->water.cubes[active->water.front];
}

// vr_envmap_dump: the cube's faces (+X -X +Y -Y +Z -Z, as sampled) side by side into <gamedir>/envmap.tga.
void dump_f()
{
    if (!ready())
    {
        Con_Printf("vr_envmap_dump: no cube yet (hold a weapon, vr_weapon_reflections 1)\n");
        return;
    }
    za::Vector<float>  face(size * size * 4);
    za::Vector<za::U8> img(18 + size * 6 * size * 3, 0);
    img[2]  = 2; // uncompressed true colour
    img[12] = static_cast<za::U8>((size * 6) & 255);
    img[13] = static_cast<za::U8>((size * 6) >> 8);
    img[14] = static_cast<za::U8>(size & 255);
    img[15] = static_cast<za::U8>(size >> 8);
    img[16] = 24;
    for (int f = 0; f < 6; f++)
    {
        if (!qvk_read(active->weapon.cube, 0, f, {0, 0, size, size}, QVK_RGBA32F, face.data()))
        {
            Con_Warning("envmap: could not read face %d\n", f);
            return;
        }
        for (int y = 0; y < size; y++)
        {
            for (int x = 0; x < size; x++)
            {
                const float* c = &face[(y * size + x) * 4];
                za::U8*      d = &img[18 + (y * size * 6 + f * size + x) * 3];
                d[0]           = static_cast<za::U8>(za::clamp(c[2], 0.f, 1.f) * 255.f);
                d[1]           = static_cast<za::U8>(za::clamp(c[1], 0.f, 1.f) * 255.f);
                d[2]           = static_cast<za::U8>(za::clamp(c[0], 0.f, 1.f) * 255.f);
            }
        }
    }
    const char* path = va("%s/envmap.tga", com_gamedir);
    if (FILE* file = fopen(path, "wb"))
    {
        fwrite(img.data(), 1, img.size(), file);
        fclose(file);
        Con_Printf("Wrote %s (centre %.0f %.0f %.0f)\n", path, place().x, place().y, place().z);
    }
}

void init()
{
    Cmd_AddCommand("vr_envmap_dump", dump_f);
}

void readbackTest(int& passed, int& failed)
{
    if (!ready())
    {
        return;
    }
    za::Vector<float> face(size * size * 4);
    for (int f = 0; f < 6; f++)
    {
        for (int level = 0; level < levels; level++)
        {
            const int side = size >> level;
            bool      ok   = qvk_read(active->weapon.cube, level, f, {0, 0, side, side}, QVK_RGBA32F, face.data());
            for (int i = 0; ok && i < side * side * 4; ++i)
            {
                ok = face[i] >= 0.f && face[i] <= 65504.f;
            }
            (ok ? passed : failed)++;
        }
    }
}

void shutdown()
{
    destroyWorld();
    for (SeatCubes& c : cubes)
    {
        destroy(c.weapon);
        wet::destroy(c.water);
    }
    active = nullptr;
}

void wanted()
{
    if (active)
    {
        active->weapon.lastWanted = host_framecount;
    }
}

void waterFrameData(float out[4], float out2[4], bool eyeInLiquid)
{
    const WaterCubes::Cube* f  = waterCube();
    const bool              on = f && !eyeInLiquid;
    geom::store(f ? f->centre : glm::vec3{0.f}, out);
    out[3]  = on ? za::clamp(vr_water_reflections.value, 0.f, 1.f) : 0.f;
    out2[0] = f ? f->planeZ : 0.f;
    out2[1] = wet::fadeDistance;
    out2[2] = 0.5f; // a little softer than its texels: they are coarse
    out2[3] = static_cast<float>(wet::levels - 1);
}


} // namespace qvr::envmap

namespace
{

using namespace qvr;

// How metal a model is (0 none .. 1): the share of its grey and blue-grey texels (the alias shader's mask) that
// reflect. Held weapons by their model; the rest none.
// A made weapon model's (vr_adweapons.cpp: "<view model>#vr", AD's upgrades and Dwell's weapons): the Widowmaker's
// numbers below. Their made parts and the caps closing their holes are a few flat texels (the caps Quake's palette's
// dark grey, index 2) over big smooth faces: MetalMask counts that grey whole metal and the reflection's fresnel floor
// (f0 0.25 whatever the texel's darkness) mirrored a bright room near-white over them (capcolour, archive/ROUND25.md).
constexpr float madeMetal = 0.2f, madeLod = 3.5f;

[[nodiscard]] float weaponMetal(modelmeta::Id id, float& lod, bool made)
{
    struct Entry
    {
        modelmeta::Id id;
        float         metal;
        float         lod; // the cube's mip level read: blurrier (rougher) the higher
    };
    static constexpr Entry table[] = {
        // clang-format off
        {modelmeta::Id::VShot, 1.f, 2.5f},    {modelmeta::Id::VShot2, 1.f, 2.5f}, {modelmeta::Id::VNail, 1.f, 2.5f},
        {modelmeta::Id::VNail2, 1.f, 2.5f},   {modelmeta::Id::VRock, 0.8f, 3.f},  {modelmeta::Id::VRock2, 0.8f, 3.f},
        {modelmeta::Id::VLight, 0.9f, 2.5f},  {modelmeta::Id::VAxe, 0.9f, 2.f},   {modelmeta::Id::VKsword, 1.f, 1.5f},
        {modelmeta::Id::VHksword, 1.f, 1.5f}, {modelmeta::Id::VDagger, 1.f, 1.5f}, {modelmeta::Id::VHammer, 0.8f, 2.5f},
        {modelmeta::Id::VCrowbar, 0.5f, 3.f}, // (painted: its worn steel shows at the edges and the ends)
        {modelmeta::Id::Mg3SuperAxe, 0.8f, 2.5f}, {modelmeta::Id::Mg3SuperAxeGlow, 0.8f, 2.5f}, // (MG3's, as Mjolnir)
        // clang-format on
        // (AD's Widowmaker, its hand-made art: painted, rusted panels. At the others' 0.7 its grey panels mirrored a bright
        // room near-white in the hand, far lighter than the pickup's dark look: his note 2026-10-29.)
        {modelmeta::Id::AdVrWidowmaker, madeMetal, madeLod},
    };
    for (const Entry& e : table)
    {
        if (id == e.id)
        {
            lod = e.lod;
            return e.metal;
        }
    }
    if (made)
    {
        lod = madeLod;
        return madeMetal;
    }
    lod = 3.f;
    return 0.7f; // other weapons (the expansions')
}

} // namespace

// The alias instance's rim light and reflections (r_alias.c): x the rim light's strength, y the reflections'
// (0 none), z the cube's mip level they read, w unused.
extern "C" void VR_AliasSurface(const entity_t* e, float out[4])
{
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return;
    }
    const auto& info   = modelmeta::get(e->model);
    const bool  view   = e == &cl.viewent || VR_IsViewEntity(e);
    const bool  self   = e == &cl_entities[cl.viewentity];
    const bool  weapon = view && weapons::slotForModel(e->model) >= 0 && !info.has(modelmeta::Trait::Hand);

    // Rim light: monsters and things full, held weapons less, your hands a little, your body not (seen from
    // inside, its edges are everywhere).
    const float rim = za::clamp(vr_rim_light.value, 0.f, 1.f);
    if (self)
    {
        out[0] = 0.f;
    }
    else if (weapon)
    {
        out[0] = rim * 0.6f;
    }
    else if (view)
    {
        const bool hand = info.has(modelmeta::Trait::Hand);
        out[0]          = hand ? rim * 0.35f : 0.f;
    }
    else
    {
        out[0] = rim;
    }

    // Reflections: held weapons, and weapons lying close to the cube's place (its view of the room is roughly
    // theirs within a few metres).
    const float strength = za::clamp(vr_weapon_reflections_strength.value, 0.f, 2.f);
    if (vr_weapon_reflections.value <= 0.f || strength <= 0.f)
    {
        return;
    }
    float lod   = 3.f;
    float metal = 0.f;
    if (weapon)
    {
        metal = weaponMetal(info.id, lod, adweapons::isMade(e->model->name));
    }
    else if (!view && (info.has(modelmeta::Trait::WorldWeapon) || info.has(modelmeta::Trait::ViewWeapon)))
    {
        metal = weaponMetal(info.id, lod, adweapons::isMade(e->model->name)) * 0.8f;
        const glm::vec3 o{e->origin[0], e->origin[1], e->origin[2]};
        metal *= 1.f - glm::smoothstep(96.f, 256.f, glm::distance(o, envmap::place()));
        lod += 0.5f;
    }
    if (metal <= 0.f)
    {
        return;
    }
    envmap::wanted();
    if (!envmap::ready())
    {
        return;
    }
    out[1] = metal * strength;
    out[2] = lod;
    out[3] = vr_weapon_reflections.value >= 2.f ? 1.f : 0.f; // debug: the cube as a mirror, all over the model
}

// The reflections' cube map for the alias shader (0: none yet).
extern "C" qvk_tex VR_EnvCubeTexture(void)
{
    using namespace qvr::envmap;
    return ready() ? qvk_sample(active->weapon.cube, QVK_LINEAR | QVK_MIP_LINEAR) : 0u;
}

extern "C" qvk_tex VR_WaterCubeTexture(void)
{
    const auto* cube = qvr::envmap::waterCube();
    return cube ? qvk_sample(cube->tex, QVK_LINEAR | QVK_MIP_LINEAR) : 0u;
}
