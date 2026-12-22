#include "vr_geomod_water_internal.hpp"
#include "vr_device.hpp"
#include "render.h"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "client.h"
#include "glquake.h"
#include "host.h"
#include "sys.h"
#include "strl_fn.h"
#include "vr_svstatus.hpp"
#include "vr_water.hpp"
#include "vr_api_render.h"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Base/Memset.hpp"
#include <math.h>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "vr_particles.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
namespace qvr::geomodwater
{
namespace
{
// A surface's model: the polygons of one rise, both ways up, in one runtime brush slot.
struct FloodModel
{
    brushes::detail::Built built;
    qmodel_t               mod{};
    entity_t               ent{};
    int                    slot  = -1;
    int                    rise  = -1;
    int                    drain = -1; // >= 0: index into Scene::drainSheets (ephemeral floor-breach drain)
    za::U32                epoch{0};
    bool                   uploaded{false};
    bool                   shown{false}; // drawn this frame (addToScene: added to each seat's scene)
};

struct CascadeModel
{
    brushes::detail::Built built;
    qmodel_t               mod{};
    entity_t               ent{};
    int                    slot    = -1;
    int                    cascade = 0;
    za::U32                epoch{0};
    bool                   lightUploaded{false};
    bool                   shown{false}; // (FloodModel's)
};

struct FloodRender
{
    za::Vector<za::UniquePtr<FloodModel>>   models;
    za::Vector<za::UniquePtr<CascadeModel>> cascades;
    za::Vector<za::UniquePtr<CascadeModel>> flows;         // (fluidflow) a flow's sheet each (`cascade`: its index)
    bool                                    noRoom{false}; // (makeModels) a model left out: no slot was free
    za::Vector<unsigned>                    flatLight;
    texture_t                               fallbackTex[3]{};
};
mem::Device<FloodRender> floodRender;

// Procedural 64x64 fallback liquid texture for maps without a matching BSP water/slime/lava texture.
[[nodiscard]] texture_t* fallbackLiquidTexture(int contents)
{
    const int  idx = contents == CONTENTS_SLIME ? 1 : contents == CONTENTS_LAVA ? 2 : 0;
    texture_t& tx  = floodRender.fallbackTex[idx];
    if (tx.gltexture)
    {
        return &tx;
    }
    constexpr const char* names[3] = {"*qvr_water", "*qvr_slime", "*qvr_lava"};
    constexpr textype_t   types[3] = {TEXTYPE_WATER, TEXTYPE_SLIME, TEXTYPE_LAVA};
    constexpr int         sz       = 64;
    constexpr float       tau      = 6.2831853f / static_cast<float>(sz);
    byte                  rgba[sz * sz * 4];
    for (int y = 0; y < sz; ++y)
    {
        const float fy = static_cast<float>(y) * tau;
        for (int x = 0; x < sz; ++x)
        {
            const float fx = static_cast<float>(x) * tau;
            // Multi-octave tileable swirl + ripple pattern
            const float s1 = sinf(fx * 2.f + cosf(fy * 2.f) * 1.4f);
            const float s2 = cosf(fy * 3.f - sinf(fx * 2.f + fy) * 1.2f);
            const float s3 = sinf((fx + fy) * 4.f + s1);
            const float w  = za::clamp(0.5f + 0.25f * s1 + 0.17f * s2 + 0.12f * s3, 0.f, 1.f);
            const float hi = w * w * w;
            byte*       p  = rgba + (y * sz + x) * 4;
            if (idx == 0) // Water: deep blue-teal with bright aqua ripple crests
            {
                p[0] = static_cast<byte>(18.f + 50.f * w + 55.f * hi);
                p[1] = static_cast<byte>(72.f + 85.f * w + 65.f * hi);
                p[2] = static_cast<byte>(120.f + 90.f * w + 40.f * hi);
            }
            else if (idx == 1) // Slime: dark emerald pockets + bright bubbling toxic green
            {
                const float bub = za::clamp(0.5f + 0.5f * cosf(fx * 5.f + s2) * sinf(fy * 5.f - s1), 0.f, 1.f);
                const float b2  = bub * bub * bub;
                p[0]            = static_cast<byte>(22.f + 55.f * w + 90.f * b2);
                p[1]            = static_cast<byte>(95.f + 110.f * w + 45.f * b2);
                p[2]            = static_cast<byte>(14.f + 28.f * w + 20.f * b2);
            }
            else // Lava: dark cooling crust + glowing orange-yellow magma veins
            {
                p[0] = static_cast<byte>(115.f + 135.f * w + 5.f * hi);
                p[1] = static_cast<byte>(18.f + 105.f * w + 115.f * hi);
                p[2] = static_cast<byte>(6.f + 16.f * w + 45.f * hi);
            }
            p[3] = 255;
        }
    }
    tx = texture_t{};
    q_strlcpy(tx.name, names[idx], sizeof(tx.name));
    tx.width     = sz;
    tx.height    = sz;
    tx.type      = types[idx];
    tx.gltexture = TexMgr_FindTexture(nullptr, names[idx]);
    if (!tx.gltexture)
    {
        tx.gltexture = TexMgr_LoadImage(nullptr, names[idx], sz, sz, SRC_RGBA, rgba, "", 0, TEXPREF_MIPMAP | TEXPREF_BINDLESS);
    }
    return &tx;
}

// A model's runtime brush slot given back, its geometry dropped.
template <typename T>
void freeSlot(T& m)
{
    if (m.slot >= 0 && m.epoch == brushes::slotEpoch())
    {
        R_RuntimeBrushUpload(m.slot, nullptr, 0, nullptr, 0, nullptr, 0);
        brushes::freeRenderSlot(m.slot);
    }
    m.slot = -1;
}

// The models of `list` that `ended` says have ended dropped in place and their slots given back, the others as they are.
template <typename T, typename F>
void dropEnded(Scene& state, za::Vector<za::UniquePtr<T>>& list, const F& ended)
{
    for (za::SizeT i = 0; i < list.size();)
    {
        if (!ended(*list[i]))
        {
            ++i;
            continue;
        }
        freeSlot(*list[i]);
        list.erase(list.begin() + i);
        --state.modelCount;
        state.modelsStale |= floodRender.noRoom; // (a model was left out for want of a slot: made now)
    }
}

void dropModels()
{
    for (const za::UniquePtr<FloodModel>& m : floodRender.models)
    {
        freeSlot(*m);
    }
    floodRender.models.clear();
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.cascades)
    {
        freeSlot(*cm);
    }
    floodRender.cascades.clear();
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.flows)
    {
        freeSlot(*cm);
    }
    floodRender.flows.clear();
}

// The surfaces' models.

void fillModel(FloodModel& fm, const za::Vector<const Surface*>& polys, const Source& src, int index)
{
    using brushes::detail::Built;
    Built& b            = fm.built;
    b                   = Built{};
    b.leafs[0].contents = CONTENTS_EMPTY;
    b.leafs[1].contents = CONTENTS_EMPTY;
    const double level  = src.level;
    mplane_t     plane{};
    plane.normal[2] = 1.f;
    plane.dist      = static_cast<float>(level);
    plane.type      = PLANE_Z;
    b.planes.pushBack(plane);
    mtexinfo_t ti{};
    for (int a = 0; a < 2; ++a)
    {
        for (int i = 0; i < 4; ++i)
        {
            ti.vecs[a][i] = src.vecs[a][i];
        }
    }
    ti.texnum = 0;
    ti.flags  = TEX_SPECIAL;
    b.texinfo.pushBack(ti);
    texture_t* const tex = src.tex ? src.tex : fallbackLiquidTexture(src.contents);
    b.textures.pushBack(tex);
    b.used.pushBack(0);
    const int type = tex ? tex->type : TEXTYPE_WATER;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        b.texofs[i] = i > type ? 1 : 0;
    }
    const int liquidFlag = src.contents == CONTENTS_SLIME  ? SURF_DRAWSLIME
                           : src.contents == CONTENTS_LAVA ? SURF_DRAWLAVA
                                                           : SURF_DRAWWATER;
    glm::vec3 lo{1e30f}, hi{-1e30f};
    b.edges.pushBack(medge_t{}); // (edge 0 unused: Quake's signed surfedges)
    for (const Surface* s : polys)
    {
        for (int side = 0; side < 2; ++side)
        {
            const int n     = static_cast<int>(s->w.size());
            const int first = static_cast<int>(b.surfedges.size());
            const int vbase = static_cast<int>(b.vertexes.size());
            for (int i = 0; i < n; ++i)
            {
                const glm::dvec3& p = s->w[static_cast<za::SizeT>(side == 0 ? i : n - 1 - i)];
                mvertex_t         v{};
                v.position[0] = static_cast<float>(p.x);
                v.position[1] = static_cast<float>(p.y);
                v.position[2] = static_cast<float>(p.z);
                b.vertexes.pushBack(v);
                lo = glm::min(lo, glm::vec3{p});
                hi = glm::max(hi, glm::vec3{p});
            }
            for (int i = 0; i < n; ++i)
            {
                medge_t e{};
                e.v[0] = static_cast<unsigned>(vbase + i);
                e.v[1] = static_cast<unsigned>(vbase + (i + 1) % n);
                b.surfedges.pushBack(static_cast<int>(b.edges.size()));
                b.edges.pushBack(e);
            }
            msurface_t sf{};
            sf.plane              = nullptr; // (set below: the planes' storage settled)
            sf.flags              = SURF_DRAWTURB | liquidFlag | (side ? SURF_PLANEBACK : 0);
            sf.firstedge          = first;
            sf.numedges           = static_cast<short>(n);
            sf.vbo_firstvert      = -1;
            sf.lightmaptexturenum = -1;
            sf.styles[0]          = 0;
            for (int i = 1; i < MAXLIGHTMAPS; ++i)
            {
                sf.styles[i] = 255;
            }
            b.surfaces.pushBack(sf);
        }
    }
    b.nodes.resize(b.surfaces.size());
    for (za::SizeT k = 0; k < b.surfaces.size(); ++k)
    {
        msurface_t& sf = b.surfaces[k];
        sf.plane       = &b.planes[0];
        sf.texinfo     = &b.texinfo[0];
        for (int i = 0; i < 3; ++i)
        {
            sf.mins[i] = lo[i];
            sf.maxs[i] = hi[i];
        }
        mnode_t& nd     = b.nodes[k];
        nd              = mnode_t{};
        nd.plane        = &b.planes[0];
        nd.firstsurface = static_cast<unsigned>(k);
        nd.numsurfaces  = 1;
        for (int i = 0; i < 3; ++i)
        {
            nd.minmaxs[i]     = lo[i];
            nd.minmaxs[3 + i] = hi[i];
        }
    }
    for (za::SizeT k = 0; k < b.nodes.size(); ++k)
    {
        mnode_t& nd    = b.nodes[k];
        nd.children[0] = k + 1 < b.nodes.size() ? &b.nodes[k + 1] : reinterpret_cast<mnode_t*>(&b.leafs[1]);
        nd.children[1] = reinterpret_cast<mnode_t*>(&b.leafs[1]);
        if (k + 1 < b.nodes.size())
        {
            b.nodes[k + 1].parent = &nd;
        }
    }
    for (mleaf_t& l : b.leafs)
    {
        for (int i = 0; i < 3; ++i)
        {
            l.minmaxs[i]     = lo[i];
            l.minmaxs[3 + i] = hi[i];
        }
    }
    b.mins = lo - 1.f;
    b.maxs = hi + 1.f;
    q_snprintf(fm.mod.name, sizeof(fm.mod.name), "*qvrflood/%d", index);
    brushes::detail::apply(&fm.mod, &b, 0x4000 + index, MOD_BRUSH_RUNTIME_WATER, index);
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = 0; // (drawn once its slot is written)
    }
}

void upload(FloodModel& fm, bool hasWorld)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (fm.slot < 0 || fm.slot >= r->slots || !r->lmxy)
    {
        return;
    }
    brushes::detail::Built&                             b          = fm.built;
    const int                                           firstVert  = r->firstvert + fm.slot * QVR_BRUSH_SLOT_VERTS;
    const int                                           firstIndex = r->firstindex + fm.slot * QVR_BRUSH_SLOT_INDEXES;
    za::InPlaceVector<glvert_t, QVR_BRUSH_SLOT_VERTS>   verts;
    za::InPlaceVector<unsigned, QVR_BRUSH_SLOT_INDEXES> indexes;
    za::InPlaceVector<bmodel_draw_indirect_t, QVR_BRUSH_SLOT_CMDS> cmds;
    const float lu = (static_cast<float>(r->lmxy[fm.slot * 2]) + 0.5f * QVR_BRUSH_SLOT_LMW) / static_cast<float>(r->lmwidth);
    const float            lv = (static_cast<float>(r->lmxy[fm.slot * 2 + 1]) + 0.5f * QVR_BRUSH_SLOT_LMH) /
                                static_cast<float>(r->lmheight);
    bmodel_draw_indirect_t cmd{};
    cmd.firstIndex    = static_cast<GLuint>(firstIndex);
    cmd.instanceCount = 1;
    for (msurface_t& s : b.surfaces)
    {
        s.vbo_firstvert = firstVert + static_cast<int>(verts.size());
        for (int i = 0; i < s.numedges; ++i)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[b.edges[static_cast<za::SizeT>(se)].v[0]].position;
            glvert_t     gv{};
            VectorCopy(v, gv.pos);
            // (geomodwater2) a liquid's as the map's own (r_brush.c: a warped face's coordinates repeat every 128
            // units, without the texinfo's offset): the same scale and alignment as the pool's
            gv.st[0]  = DotProduct(v, s.texinfo->vecs[0]) / 128.f;
            gv.st[1]  = DotProduct(v, s.texinfo->vecs[1]) / 128.f;
            gv.st[2]  = lu;
            gv.st[3]  = lv;
            gv.lmofs  = 0.f;
            gv.styles = 0xffffff00u;
            VectorCopy(v, gv.centre);
            verts.pushBack(gv);
        }
        for (int i = 2; i < s.numedges; ++i)
        {
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i - 1));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i));
        }
    }
    cmd.count = static_cast<GLuint>(indexes.size());
    cmds.pushBack(cmd);
    R_RuntimeBrushUpload(fm.slot,
                         verts.data(),
                         static_cast<int>(verts.size()),
                         indexes.data(),
                         static_cast<int>(indexes.size()),
                         cmds.data(),
                         static_cast<int>(cmds.size()));
    unsigned lightTexel = 0xff505050u;
    if (hasWorld)
    {
        vec3_t       mid = {(b.mins[0] + b.maxs[0]) * 0.5f, (b.mins[1] + b.maxs[1]) * 0.5f, b.maxs[2] + 8.f};
        vec3_t       rgb = {128.f, 128.f, 128.f};
        lightcache_t lc{};
        if (R_LightPointColor(mid, 0.f, &lc, rgb) <= 0)
        {
            mid[2] += 16.f;
            R_LightPointColor(mid, 0.f, &lc, rgb);
        }
        const unsigned r8 = static_cast<unsigned>(za::clamp(rgb[0] * 0.5f, 24.f, 255.f));
        const unsigned g8 = static_cast<unsigned>(za::clamp(rgb[1] * 0.5f, 24.f, 255.f));
        const unsigned b8 = static_cast<unsigned>(za::clamp(rgb[2] * 0.5f, 24.f, 255.f));
        lightTexel        = 0xff000000u | (b8 << 16) | (g8 << 8) | r8;
    }
    floodRender.flatLight.assign(static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH), lightTexel);
    R_RuntimeBrushLightmap(fm.slot, floodRender.flatLight.data(), nullptr);
    fm.mod.firstcmd = r->firstcmd + fm.slot * QVR_BRUSH_SLOT_CMDS;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = b.texofs[i];
    }
    fm.uploaded = true;
}

// A liquid sheet's model (a waterfall's crossed ribbons, a flow's arc): `quads` quads of 4 corners each (moved every
// frame: uploadSheet), the first half on plane 0, the rest on plane 1, inside lo..hi; the liquid's look.
void fillSheetModel(CascadeModel&    cm,
                    const Source&    src,
                    int              index,
                    int              quads,
                    const mplane_t&  p0,
                    const mplane_t&  p1,
                    const glm::vec3& lo,
                    const glm::vec3& hi,
                    const char*      name,
                    int              id)
{
    using brushes::detail::Built;
    Built& b            = cm.built;
    b                   = Built{};
    b.leafs[0].contents = CONTENTS_EMPTY;
    b.leafs[1].contents = CONTENTS_EMPTY;
    b.planes.pushBack(p0);
    b.planes.pushBack(p1);
    mtexinfo_t ti{};
    ti.vecs[0][0] = 1.f;
    ti.vecs[1][2] = 1.f;
    ti.texnum     = 0;
    ti.flags      = TEX_SPECIAL;
    b.texinfo.pushBack(ti);
    texture_t* const tex = src.tex ? src.tex : fallbackLiquidTexture(src.contents);
    b.textures.pushBack(tex);
    b.used.pushBack(0);
    const int type = tex ? tex->type : TEXTYPE_WATER;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        b.texofs[i] = i > type ? 1 : 0;
    }
    const int liquidFlag = src.contents == CONTENTS_SLIME  ? SURF_DRAWSLIME
                           : src.contents == CONTENTS_LAVA ? SURF_DRAWLAVA
                                                           : SURF_DRAWWATER;
    b.edges.pushBack(medge_t{});
    for (int k = 0; k < quads; ++k)
    {
        const int side = k & 1;
        {
            const int first = static_cast<int>(b.surfedges.size());
            const int vbase = static_cast<int>(b.vertexes.size());
            for (int i = 0; i < 4; ++i)
            {
                mvertex_t v{};
                v.position[0] = i == 1 || i == 2 ? hi.x : lo.x;
                v.position[1] = lo.y;
                v.position[2] = i < 2 ? hi.z : lo.z;
                b.vertexes.pushBack(v);
            }
            for (int i = 0; i < 4; ++i)
            {
                medge_t e{};
                e.v[0] = static_cast<unsigned>(vbase + i);
                e.v[1] = static_cast<unsigned>(vbase + (i + 1) % 4);
                b.surfedges.pushBack(static_cast<int>(b.edges.size()));
                b.edges.pushBack(e);
            }
            msurface_t sf{};
            sf.flags              = SURF_DRAWTURB | liquidFlag | (side ? SURF_PLANEBACK : 0);
            sf.firstedge          = first;
            sf.numedges           = 4;
            sf.vbo_firstvert      = -1;
            sf.lightmaptexturenum = -1;
            sf.styles[0]          = 0;
            for (int i = 1; i < MAXLIGHTMAPS; ++i)
            {
                sf.styles[i] = 255;
            }
            b.surfaces.pushBack(sf);
        }
    }
    b.nodes.resize(b.surfaces.size());
    for (za::SizeT k = 0; k < b.surfaces.size(); ++k)
    {
        msurface_t& sf = b.surfaces[k];
        sf.plane       = &b.planes[k * 2 / b.surfaces.size()];
        sf.texinfo     = &b.texinfo[0];
        for (int i = 0; i < 3; ++i)
        {
            sf.mins[i] = lo[i];
            sf.maxs[i] = hi[i];
        }
        mnode_t& nd     = b.nodes[k];
        nd              = mnode_t{};
        nd.plane        = &b.planes[k * 2 / b.surfaces.size()];
        nd.firstsurface = static_cast<unsigned>(k);
        nd.numsurfaces  = 1;
        for (int i = 0; i < 3; ++i)
        {
            nd.minmaxs[i]     = lo[i];
            nd.minmaxs[3 + i] = hi[i];
        }
    }
    for (za::SizeT k = 0; k < b.nodes.size(); ++k)
    {
        mnode_t& nd    = b.nodes[k];
        nd.children[0] = k + 1 < b.nodes.size() ? &b.nodes[k + 1] : reinterpret_cast<mnode_t*>(&b.leafs[1]);
        nd.children[1] = reinterpret_cast<mnode_t*>(&b.leafs[1]);
        if (k + 1 < b.nodes.size())
        {
            b.nodes[k + 1].parent = &nd;
        }
    }
    for (mleaf_t& l : b.leafs)
    {
        for (int i = 0; i < 3; ++i)
        {
            l.minmaxs[i]     = lo[i];
            l.minmaxs[3 + i] = hi[i];
        }
    }
    b.mins = lo - 1.f;
    b.maxs = hi + 1.f;
    q_snprintf(cm.mod.name, sizeof(cm.mod.name), "%s/%d", name, index);
    brushes::detail::apply(&cm.mod, &b, id + index, MOD_BRUSH_RUNTIME_WATER, index);
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        cm.mod.texofs[i] = 0;
    }
}

// One side of a sheet's quad: its corners (in order round it) and their texture coordinates.
struct SheetQuad
{
    glm::vec3 p[4]{};
    glm::vec2 st[4]{};
};

// A sheet's quads uploaded to its slot, each both ways round (the model's surfaces: 2 a quad, fillSheetModel); its
// flat light taken once, at `lightAt`.
void uploadSheet(CascadeModel&    cm,
                 const SheetQuad* quads,
                 int              count,
                 const glm::vec3& lightAt,
                 bool             hasWorld,
                 float            gain  = 0.5f,
                 float            least = 28.f)
{
    const qvr_brush_reserve_t*                          r          = R_RuntimeBrushReserve();
    brushes::detail::Built&                             b          = cm.built;
    const int                                           firstVert  = r->firstvert + cm.slot * QVR_BRUSH_SLOT_VERTS;
    const int                                           firstIndex = r->firstindex + cm.slot * QVR_BRUSH_SLOT_INDEXES;
    za::InPlaceVector<glvert_t, QVR_BRUSH_SLOT_VERTS>   verts;
    za::InPlaceVector<unsigned, QVR_BRUSH_SLOT_INDEXES> indexes;
    za::InPlaceVector<bmodel_draw_indirect_t, 2>        cmds;
    const float lu = (static_cast<float>(r->lmxy[cm.slot * 2]) + 0.5f * QVR_BRUSH_SLOT_LMW) / static_cast<float>(r->lmwidth);
    const float            lv = (static_cast<float>(r->lmxy[cm.slot * 2 + 1]) + 0.5f * QVR_BRUSH_SLOT_LMH) /
                                static_cast<float>(r->lmheight);
    bmodel_draw_indirect_t cmd{};
    cmd.firstIndex    = static_cast<GLuint>(firstIndex);
    cmd.instanceCount = 1;
    for (int k = 0; k < count * 2 && static_cast<za::SizeT>(k) < b.surfaces.size(); ++k)
    {
        const SheetQuad& q                                  = quads[k / 2];
        const int        side                               = k & 1;
        const int        vbase                              = firstVert + static_cast<int>(verts.size());
        b.surfaces[static_cast<za::SizeT>(k)].vbo_firstvert = vbase;
        for (int i = 0; i < 4; ++i)
        {
            const int qi = side == 0 ? i : 3 - i;
            glvert_t  gv{};
            gv.pos[0] = q.p[qi].x;
            gv.pos[1] = q.p[qi].y;
            gv.pos[2] = q.p[qi].z;
            gv.st[0]  = q.st[qi].x;
            gv.st[1]  = q.st[qi].y;
            gv.st[2]  = lu;
            gv.st[3]  = lv;
            gv.lmofs  = 0.f;
            gv.styles = 0xffffff00u;
            VectorCopy(gv.pos, gv.centre);
            verts.pushBack(gv);
        }
        indexes.pushBack(static_cast<unsigned>(vbase));
        indexes.pushBack(static_cast<unsigned>(vbase + 1));
        indexes.pushBack(static_cast<unsigned>(vbase + 2));
        indexes.pushBack(static_cast<unsigned>(vbase));
        indexes.pushBack(static_cast<unsigned>(vbase + 2));
        indexes.pushBack(static_cast<unsigned>(vbase + 3));
    }
    cmd.count = static_cast<GLuint>(indexes.size());
    cmds.pushBack(cmd);
    R_RuntimeBrushUpload(cm.slot,
                         verts.data(),
                         static_cast<int>(verts.size()),
                         indexes.data(),
                         static_cast<int>(indexes.size()),
                         cmds.data(),
                         static_cast<int>(cmds.size()));
    if (!cm.lightUploaded)
    {
        unsigned lightTexel = 0xff585858u;
        if (hasWorld)
        {
            vec3_t       mid = {lightAt.x, lightAt.y, lightAt.z};
            vec3_t       rgb = {128.f, 128.f, 128.f};
            lightcache_t lc{};
            if (R_LightPointColor(mid, 0.f, &lc, rgb) <= 0)
            {
                mid[2] += 16.f;
                R_LightPointColor(mid, 0.f, &lc, rgb);
            }
            const unsigned r8 = static_cast<unsigned>(za::clamp(rgb[0] * gain, least, 255.f));
            const unsigned g8 = static_cast<unsigned>(za::clamp(rgb[1] * gain, least, 255.f));
            const unsigned b8 = static_cast<unsigned>(za::clamp(rgb[2] * gain, least, 255.f));
            lightTexel        = 0xff000000u | (b8 << 16) | (g8 << 8) | r8;
        }
        floodRender.flatLight.assign(static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH), lightTexel);
        R_RuntimeBrushLightmap(cm.slot, floodRender.flatLight.data(), nullptr);
        cm.mod.firstcmd = r->firstcmd + cm.slot * QVR_BRUSH_SLOT_CMDS;
        for (int i = 0; i <= TEXTYPE_COUNT; ++i)
        {
            cm.mod.texofs[i] = b.texofs[i];
        }
        cm.lightUploaded = true;
    }
}

[[nodiscard]] bool slotOk(const CascadeModel& cm)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    return cm.slot >= 0 && cm.slot < r->slots && r->lmxy;
}

void fillCascadeModel(CascadeModel& cm, const Cascade& c, const Source& src, int index)
{
    mplane_t p0{}, p1{};
    p0.normal[0]       = 0.70710678f;
    p0.normal[1]       = 0.70710678f;
    p0.dist            = static_cast<float>(c.top.x * 0.70710678 + c.top.y * 0.70710678);
    p0.type            = PLANE_ANYZ;
    p1.normal[0]       = -0.70710678f;
    p1.normal[1]       = 0.70710678f;
    p1.dist            = static_cast<float>(-c.top.x * 0.70710678 + c.top.y * 0.70710678);
    p1.type            = PLANE_ANYZ;
    const float     hw = static_cast<float>(c.width * 0.5);
    const glm::vec3 lo{static_cast<float>(c.top.x) - hw - 12.f,
                       static_cast<float>(c.top.y) - hw - 12.f,
                       static_cast<float>(c.zBot) - 4.f};
    const glm::vec3 hi{static_cast<float>(c.top.x) + hw + 12.f,
                       static_cast<float>(c.top.y) + hw + 12.f,
                       static_cast<float>(c.top.z) + 4.f};
    // 2 crossed vertical sheets, each 2-sided = 4 surfaces (16 verts, 24 indices).
    fillSheetModel(cm, src, index, 4, p0, p1, lo, hi, "*qvrfall", 0x4800);
}

bool uploadCascade(CascadeModel& cm, const Cascade& c, double now, bool hasWorld)
{
    if (!slotOk(cm))
    {
        return false;
    }
    const double age = now - c.t0;
    if (!c.persistent && (age < 0.0 || age >= c.duration))
    {
        return false;
    }
    const double fallT  = za::clamp(age / 0.28, 0.0, 1.0);
    const double curBot = c.top.z + (c.zBot - c.top.z) * (fallT * fallT);
    double       curTop = c.top.z;
    if (!c.persistent && age > c.duration - 0.65)
    {
        const double u = za::clamp((age - (c.duration - 0.65)) / 0.65, 0.0, 1.0);
        curTop         = c.top.z + (c.zBot - c.top.z) * (u * u);
    }
    if (curTop - curBot < 2.0)
    {
        return false;
    }
    const float     hw          = static_cast<float>(c.width * 0.5);
    const float     cx          = static_cast<float>(c.top.x);
    const float     cy          = static_cast<float>(c.top.y);
    const float     leanX       = static_cast<float>(c.dir.x * 8.0);
    const float     leanY       = static_cast<float>(c.dir.y * 8.0);
    const float     zHi         = static_cast<float>(curTop);
    const float     zLo         = static_cast<float>(curBot);
    const float     vScroll     = static_cast<float>(now) * 1.5f;
    const glm::vec2 tangents[2] = {glm::vec2{0.70710678f, -0.70710678f}, glm::vec2{0.70710678f, 0.70710678f}};
    SheetQuad       quads[2];
    for (int sheet = 0; sheet < 2; ++sheet)
    {
        const glm::vec2& t = tangents[sheet];
        SheetQuad&       q = quads[sheet];
        q.p[0]             = {cx - t.x * hw, cy - t.y * hw, zHi};
        q.p[1]             = {cx + t.x * hw, cy + t.y * hw, zHi};
        q.p[2]             = {cx + leanX + t.x * hw, cy + leanY + t.y * hw, zLo};
        q.p[3]             = {cx + leanX - t.x * hw, cy + leanY - t.y * hw, zLo};
        q.st[0]            = {-hw / 128.f, zHi / 128.f + vScroll};
        q.st[1]            = {hw / 128.f, zHi / 128.f + vScroll};
        q.st[2]            = {hw / 128.f, zLo / 128.f + vScroll};
        q.st[3]            = {-hw / 128.f, zLo / 128.f + vScroll};
    }
    uploadSheet(cm, quads, 2, glm::vec3{cx, cy, (zHi + zLo) * 0.5f}, hasWorld);
    return true;
}

// (fluidflow) A flow's sheet: the stream's top and bottom faces (each flowSegments quads along its arc, both ways
// round), the opening's width across.
constexpr int flowSegments = 6;

void fillFlowModel(CascadeModel& cm, const Flow& f, const Source& src, int index)
{
    mplane_t p0{};
    p0.normal[0] = static_cast<float>(f.dir.x);
    p0.normal[1] = static_cast<float>(f.dir.y);
    p0.dist      = static_cast<float>(f.mouth.x * f.dir.x + f.mouth.y * f.dir.y);
    p0.type      = PLANE_ANYZ;
    // The farthest it can reach: its fastest out (300) for the time to fall from the opening's top to its floor.
    const double    reach = 300.0 * za::sqrt(2.0 * za::max(0.0, f.top - f.floorZ) / flowGravity) + 8.0;
    const float     half  = static_cast<float>(f.width * 0.5 + 8.0);
    const glm::vec3 m{f.mouth};
    const glm::vec3 far{static_cast<float>(f.mouth.x + f.dir.x * reach), static_cast<float>(f.mouth.y + f.dir.y * reach), 0.f};
    const glm::vec3 lo{za::min(m.x, far.x) - half, za::min(m.y, far.y) - half, static_cast<float>(f.floorZ) - 4.f};
    const glm::vec3 hi{za::max(m.x, far.x) + half, za::max(m.y, far.y) + half, static_cast<float>(f.top) + 4.f};
    fillSheetModel(cm, src, index, flowSegments * 2 * 2, p0, p0, lo, hi, "*qvrflow", 0x4900);
}

bool uploadFlow(CascadeModel& cm, const Flow& f, const FlowNow& fn, double now, bool hasWorld)
{
    if (!slotOk(cm) || fn.strength <= 0.0)
    {
        return false;
    }
    // Each face falls from its height at the opening as a thing thrown out at the stream's speed would, to the height
    // it lands at; out of the opening at first (its front reaching that far over a quarter second).
    const glm::dvec3 across{-f.dir.y * f.width * 0.5, f.dir.x * f.width * 0.5, 0.0};
    const double     grow   = za::clamp((now - f.t0) / 0.25, 0.05, 1.0);
    const float      scroll = static_cast<float>(now) * 1.5f;
    SheetQuad        quads[flowSegments * 2];
    for (int face = 0; face < 2; ++face)
    {
        const double z0   = face == 0 ? fn.zHi : fn.zLo;
        const double fall = za::max(0.0, z0 - fn.land);
        const double xEnd = fn.speed * za::sqrt(2.0 * fall / flowGravity) * grow;
        double       arc  = 0.0;
        glm::dvec3   prev{f.mouth.x, f.mouth.y, z0};
        for (int i = 0; i < flowSegments; ++i)
        {
            const double     x1 = xEnd * (i + 1) / flowSegments;
            const double     t1 = x1 / fn.speed;
            const glm::dvec3 next{f.mouth.x + f.dir.x * x1, f.mouth.y + f.dir.y * x1, z0 - 0.5 * flowGravity * t1 * t1};
            const double     arc1 = arc + glm::length(next - prev);
            SheetQuad&       q    = quads[face * flowSegments + i];
            q.p[0]                = glm::vec3{prev - across};
            q.p[1]                = glm::vec3{prev + across};
            q.p[2]                = glm::vec3{next + across};
            q.p[3]                = glm::vec3{next - across};
            const float hw        = static_cast<float>(f.width * 0.5 / 128.0);
            const float v0        = static_cast<float>(-arc / 128.0) + scroll;
            const float v1        = static_cast<float>(-arc1 / 128.0) + scroll;
            q.st[0]               = {-hw, v0};
            q.st[1]               = {hw, v0};
            q.st[2]               = {hw, v1};
            q.st[3]               = {-hw, v1};
            prev                  = next;
            arc                   = arc1;
        }
    }
    uploadSheet(cm, quads, flowSegments * 2, glm::vec3{f.mouth.x, f.mouth.y, (fn.zLo + fn.zHi) * 0.5}, hasWorld, 0.8f, 96.f); // (churned, full of air: paler, never dark)
    return true;
}

// The models made again from the surfaces (a rise's polygons in slots of up to a slot's vertices and indices).
void makeModels(Scene& state, bool hasWorld)
{
    dropModels();
    state.releaseModels = dropModels;
    state.modelCount    = 0;
    state.modelsStale   = false;
    floodRender.noRoom  = false;
    za::Vector<za::Vector<const Surface*>> groups;
    za::Vector<int>                        groupRise;
    za::Vector<int>                        verts, indexes;
    for (const Surface& s : state.surfaces)
    {
        const int n  = static_cast<int>(s.w.size());
        const int nv = 2 * n, ni = 2 * (n - 2) * 3;
        int       g = -1;
        for (za::SizeT k = 0; k < groups.size(); ++k)
        {
            if (groupRise[k] == s.rise && verts[k] + nv <= QVR_BRUSH_SLOT_VERTS && indexes[k] + ni <= QVR_BRUSH_SLOT_INDEXES)
            {
                g = static_cast<int>(k);
            }
        }
        if (g < 0)
        {
            groups.emplaceBack();
            groupRise.pushBack(s.rise);
            verts.pushBack(0);
            indexes.pushBack(0);
            g = static_cast<int>(groups.size()) - 1;
        }
        groups[static_cast<za::SizeT>(g)].pushBack(&s);
        verts[static_cast<za::SizeT>(g)] += nv;
        indexes[static_cast<za::SizeT>(g)] += ni;
    }
    for (za::SizeT k = 0; k < groups.size(); ++k)
    {
        const Rise&   r    = state.rises[static_cast<za::SizeT>(groupRise[k])];
        const Source& src  = state.sources[static_cast<za::SizeT>(r.source)];
        const int     slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            floodRender.noRoom = true;
            break; // (the map's runtime brush room taken: the rest not drawn)
        }
        za::UniquePtr<FloodModel> fm = za::makeUnique<FloodModel>();
        fm->slot                     = slot;
        fm->epoch                    = brushes::slotEpoch();
        fm->rise                     = groupRise[k];
        fillModel(*fm, groups[k], src, static_cast<int>(k));
        upload(*fm, hasWorld);
        floodRender.models.pushBack(ZA_MOVE(fm));
        ++state.modelCount;
    }
    const double now = realtime;
    for (za::SizeT di = 0; di < state.drainSheets.size(); ++di)
    {
        const DrainSheet& ds = state.drainSheets[di];
        if (now >= ds.t0 + ds.duration || ds.w.size() < 3 || ds.source < 0 ||
            static_cast<za::SizeT>(ds.source) >= state.sources.size())
        {
            continue;
        }
        const int slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            floodRender.noRoom = true;
            break;
        }
        za::UniquePtr<FloodModel> fm = za::makeUnique<FloodModel>();
        fm->slot                     = slot;
        fm->epoch                    = brushes::slotEpoch();
        fm->rise                     = -1;
        fm->drain                    = static_cast<int>(di);
        Surface tmp;
        tmp.w = ds.w;
        za::Vector<const Surface*> one;
        one.pushBack(&tmp);
        Source src = state.sources[static_cast<za::SizeT>(ds.source)];
        src.level  = ds.zStart;
        fillModel(*fm, one, src, 0x200 + static_cast<int>(di));
        upload(*fm, hasWorld);
        floodRender.models.pushBack(ZA_MOVE(fm));
        ++state.modelCount;
    }
    for (za::SizeT ci = 0; ci < state.cascades.size() && floodRender.cascades.size() < 8; ++ci)
    {
        const Cascade& c = state.cascades[ci];
        if (!c.persistent && now >= c.t0 + c.duration)
        {
            continue;
        }
        if (c.source < 0 || static_cast<za::SizeT>(c.source) >= state.sources.size())
        {
            continue;
        }
        const int slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            floodRender.noRoom = true;
            break;
        }
        za::UniquePtr<CascadeModel> cm = za::makeUnique<CascadeModel>();
        cm->slot                       = slot;
        cm->epoch                      = brushes::slotEpoch();
        cm->cascade                    = static_cast<int>(ci);
        fillCascadeModel(*cm, c, state.sources[static_cast<za::SizeT>(c.source)], static_cast<int>(ci));
        floodRender.cascades.pushBack(ZA_MOVE(cm));
        ++state.modelCount;
    }
    // (fluidflow) the flows still to show, flowsDrawn at most
    for (za::SizeT fi = 0; fi < state.flows.size() && floodRender.flows.size() < static_cast<za::SizeT>(flowsDrawn); ++fi)
    {
        const Flow& f = state.flows[fi];
        if (now >= f.until || f.source < 0 || static_cast<za::SizeT>(f.source) >= state.sources.size())
        {
            continue;
        }
        const int slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            floodRender.noRoom = true;
            break;
        }
        za::UniquePtr<CascadeModel> cm = za::makeUnique<CascadeModel>();
        cm->slot                       = slot;
        cm->epoch                      = brushes::slotEpoch();
        cm->cascade                    = static_cast<int>(fi);
        fillFlowModel(*cm, f, state.sources[static_cast<za::SizeT>(f.source)], static_cast<int>(fi));
        floodRender.flows.pushBack(ZA_MOVE(cm));
        ++state.modelCount;
    }
}

// (fluidflow) The flows' and waterfalls' rush of particles (made here, on every client, from the floods each works
// out: a remote client sees the same): flowRate a second a stream at its strongest (a flow's strength, a waterfall's
// while it shows), flowRateTotal a second in all (a few at most held over), none once they end.
void flowEffects(Scene& state, double now, double clientTime)
{
    const double dt = za::clamp(now - state.fxLast, 0.0, 0.1);
    state.fxLast    = now;
    if (dt <= 0.0)
    {
        return; // (a second view this frame: made once)
    }
    if (now - state.fxSecond >= 1.0)
    {
        state.fxSecond     = now;
        state.fxThisSecond = 0;
    }
    state.fxAllowed = za::min(state.fxAllowed + flowRateTotal * static_cast<float>(dt), 8.f);
    const auto emit = [&](float& owed, float strength, particles::Rush& r)
    {
        owed           = za::min(owed + flowRate * strength * static_cast<float>(dt), 4.f);
        const int want = za::min(static_cast<int>(owed), static_cast<int>(state.fxAllowed));
        if (want <= 0)
        {
            return;
        }
        owed -= static_cast<float>(want);
        state.fxAllowed -= static_cast<float>(want);
        r.count        = want;
        r.time         = clientTime;
        const int made = particles::rush(r);
        state.fxMade += made;
        state.fxThisSecond += made;
        state.fxMostSecond = za::max(state.fxMostSecond, state.fxThisSecond);
    };
    for (Flow& f : state.flows)
    {
        const FlowNow fn = flowNow(state, f, now);
        if (fn.strength <= 0.0)
        {
            continue;
        }
        const double    fall = za::max(0.0, (fn.zLo + fn.zHi) * 0.5 - fn.land);
        const double    x = fn.speed * za::sqrt(2.0 * fall / flowGravity) * za::clamp((now - f.t0) / 0.25, 0.05, 1.0);
        particles::Rush r;
        r.org = glm::vec3{f.mouth};
        r.across = glm::vec3{static_cast<float>(-f.dir.y * f.width * 0.5), static_cast<float>(f.dir.x * f.width * 0.5), 0.f};
        r.vel      = glm::vec3{static_cast<float>(f.dir.x * fn.speed), static_cast<float>(f.dir.y * fn.speed), 0.f};
        r.landAt   = glm::vec3{static_cast<float>(f.mouth.x + f.dir.x * x),
                               static_cast<float>(f.mouth.y + f.dir.y * x),
                               static_cast<float>(fn.land)};
        r.zLo      = static_cast<float>(fn.zLo);
        r.zHi      = static_cast<float>(fn.zHi);
        r.liquid   = state.sources[static_cast<za::SizeT>(f.source)].contents;
        r.onLiquid = fn.land > f.floorZ + 0.5;
        emit(f.owed, static_cast<float>(fn.strength), r);
    }
    for (Cascade& c : state.cascades)
    {
        const double age = now - c.t0;
        if (c.source < 0 || static_cast<za::SizeT>(c.source) >= state.sources.size() || age < 0.18 ||
            (!c.persistent && age >= c.duration - 0.35))
        {
            continue;
        }
        const glm::dvec2 d = glm::length(c.dir) > 1e-6 ? glm::normalize(c.dir) : glm::dvec2{1.0, 0.0};
        const float fade = c.persistent ? 1.f : static_cast<float>(za::clamp((c.duration - 0.35 - age) / 0.5, 0.0, 1.0));
        particles::Rush r;
        r.org      = glm::vec3{c.top};
        r.across   = glm::vec3{static_cast<float>(-d.y * c.width * 0.5), static_cast<float>(d.x * c.width * 0.5), 0.f};
        r.vel      = glm::vec3{static_cast<float>(c.dir.x * 20.0), static_cast<float>(c.dir.y * 20.0), -60.f};
        r.landAt   = glm::vec3{static_cast<float>(c.top.x + c.dir.x * 8.0),
                               static_cast<float>(c.top.y + c.dir.y * 8.0),
                               static_cast<float>(c.zBot)};
        r.zLo      = static_cast<float>(c.zBot + (c.top.z - c.zBot) * 0.5);
        r.zHi      = static_cast<float>(c.top.z);
        r.liquid   = state.sources[static_cast<za::SizeT>(c.source)].contents;
        r.onLiquid = true;
        emit(c.owed, za::min(1.f, static_cast<float>(c.width / 28.0)) * fade, r);
    }
}

// The models shown this frame, into the current seat's scene.
void addShown()
{
    const auto add = [](const auto& models)
    {
        for (const auto& m : models)
        {
            if (m->shown && cl_numvisedicts < MAX_VISEDICTS)
            {
                cl_visedicts[cl_numvisedicts++] = &m->ent;
            }
        }
    };
    add(floodRender.models);
    add(floodRender.cascades);
    add(floodRender.flows);
}

} // namespace
void addToScene(const bool runs, const bool hasWorld, const double clientTime)
{
    if (!runs)
    {
        addShown();
        return;
    }
    if (!svstatus::local().active)
    {
        updateFloods(false);
    }
    water::syncFloods(); // (geomodwater2) the settled surfaces to the wave mesh
    Scene&       state = scene();
    const double now   = realtime;
    flowEffects(state, now, clientTime);
    if (floodRender.models.empty() && floodRender.cascades.empty() && floodRender.flows.empty() &&
        state.surfaces.empty() && state.cascades.empty() && state.drainSheets.empty() && state.flows.empty())
    {
        return;
    }
    if (!state.modelsStale)
    {
        // (reviewrest) each flow, waterfall and drain sheet that has ended gives its slot back then, the others drawn on
        // (before, the flows held theirs until all had ended, then every model was made again; the rest until the next blast)
        dropEnded(state,
                  floodRender.flows,
                  [&](const CascadeModel& m)
        {
            const za::SizeT i = static_cast<za::SizeT>(m.cascade);
            return i < state.flows.size() && now >= state.flows[i].until;
        });
        dropEnded(state,
                  floodRender.cascades,
                  [&](const CascadeModel& m)
        {
            const za::SizeT i = static_cast<za::SizeT>(m.cascade);
            return i < state.cascades.size() && !state.cascades[i].persistent &&
                   now >= state.cascades[i].t0 + state.cascades[i].duration;
        });
        dropEnded(state,
                  floodRender.models,
                  [&](const FloodModel& m)
        {
            const za::SizeT i = static_cast<za::SizeT>(m.drain);
            return m.drain >= 0 && i < state.drainSheets.size() &&
                   now >= state.drainSheets[i].t0 + state.drainSheets[i].duration;
        });
    }
    bool stale = state.modelsStale;
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.flows)
    {
        stale |= cm->epoch != brushes::slotEpoch();
    }
    for (const za::UniquePtr<FloodModel>& m : floodRender.models)
    {
        stale |= m->epoch != brushes::slotEpoch();
    }
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.cascades)
    {
        stale |= cm->epoch != brushes::slotEpoch();
    }
    if (stale)
    {
        const double t0 = Sys_DoubleTime();
        makeModels(state, hasWorld);
        costAdd(CostStep::Models, (Sys_DoubleTime() - t0) * 1000.0);
    }
    for (const za::UniquePtr<FloodModel>& m : floodRender.models)
    {
        m->shown = false;
        if (!m->uploaded)
        {
            upload(*m, hasWorld);
        }
        if (!m->uploaded)
        {
            continue;
        }
        float dz = 0.f;
        if (m->drain >= 0)
        {
            if (static_cast<za::SizeT>(m->drain) >= state.drainSheets.size())
            {
                continue;
            }
            const DrainSheet& ds = state.drainSheets[static_cast<za::SizeT>(m->drain)];
            if (now >= ds.t0 + ds.duration || water::meshHoldsFloodRise(-(m->drain + 2)))
            {
                continue; // (drawn through the wave mesh with full colour, waves, and shoreline foam)
            }
            const double f = za::clamp((now - ds.t0) / za::max(ds.duration, 0.1), 0.0, 1.0);
            const double s = f * f * (3.0 - 2.0 * f);
            dz             = static_cast<float>((ds.zEnd - ds.zStart) * s);
        }
        else
        {
            const Rise& r = state.rises[static_cast<za::SizeT>(m->rise)];
            if (water::meshHoldsFloodRise(m->rise))
            {
                continue; // (drawn as the map's own liquid: the wave mesh's faces, including during height transitions)
            }
            dz = static_cast<float>(riseHeight(r, now) - r.level);
        }
        entity_t& e = m->ent;
        e.model     = &m->mod;
        e.colormap  = vid.colormap;
        e.alpha     = ENTALPHA_DEFAULT;
        e.scale     = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = 0.f;
            e.angles[i] = 0.f;
        }
        e.origin[2] = dz;
        m->shown    = true;
    }
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.cascades)
    {
        cm->shown = false;
        if (cm->cascade < 0 || static_cast<za::SizeT>(cm->cascade) >= state.cascades.size())
        {
            continue;
        }
        const Cascade& c = state.cascades[static_cast<za::SizeT>(cm->cascade)];
        if (!uploadCascade(*cm, c, now, hasWorld))
        {
            continue;
        }
        entity_t& e = cm->ent;
        e.model     = &cm->mod;
        e.colormap  = vid.colormap;
        e.alpha     = ENTALPHA_DEFAULT;
        e.scale     = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = 0.f;
            e.angles[i] = 0.f;
        }
        cm->shown = true;
    }
    state.flowsShown = 0;
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.flows)
    {
        cm->shown = false;
        if (cm->cascade < 0 || static_cast<za::SizeT>(cm->cascade) >= state.flows.size())
        {
            continue;
        }
        const Flow& f = state.flows[static_cast<za::SizeT>(cm->cascade)];
        if (!uploadFlow(*cm, f, flowNow(state, f, now), now, hasWorld))
        {
            continue;
        }
        entity_t& e = cm->ent;
        e.model     = &cm->mod;
        e.colormap  = vid.colormap;
        e.alpha     = ENTALPHA_DEFAULT;
        e.scale     = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = 0.f;
            e.angles[i] = 0.f;
        }
        cm->shown = true;
        ++state.flowsShown;
    }
    addShown();
}

void reupload()
{
    for (const za::UniquePtr<FloodModel>& m : floodRender.models)
    {
        m->uploaded = false;
        for (int i = 0; i <= TEXTYPE_COUNT; ++i)
        {
            m->mod.texofs[i] = 0;
        }
    }
    for (za::Vector<za::UniquePtr<CascadeModel>>* list : {&floodRender.cascades, &floodRender.flows})
    {
        for (const za::UniquePtr<CascadeModel>& cm : *list)
        {
            cm->lightUploaded = false;
            for (int i = 0; i <= TEXTYPE_COUNT; ++i)
            {
                cm->mod.texofs[i] = 0;
            }
        }
    }
}

bool isFloodModel(const qmodel_t* m)
{
    for (const za::UniquePtr<FloodModel>& fm : floodRender.models)
    {
        if (&fm->mod == m)
        {
            return true;
        }
    }
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.cascades)
    {
        if (&cm->mod == m)
        {
            return true;
        }
    }
    for (const za::UniquePtr<CascadeModel>& cm : floodRender.flows)
    {
        if (&cm->mod == m)
        {
            return true;
        }
    }
    return false;
}

} // namespace qvr::geomodwater
