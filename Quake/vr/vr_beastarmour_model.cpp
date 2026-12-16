// Shared geometry for armour pieces and leather joints, including debris bounds used by the game.
#include "vr_beastarmour_model.h"
#include "vr_beastarmour_layout.hpp"
#include "vr_mdldequant.hpp"
#include "vr_geom.hpp"
#include "vr_strings.hpp"
#include "common.h"
#include "console.h"
#include "zone.h"
#include "strl_fn.h"
#include "modelgen.h"
#include "gl_model.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::beastarmour::layout
{
namespace
{
// A made model's header, bones and vertices on the hunk (as vr_agarmor_bridge.cpp's makeBridgeModel), its skins `skins`'.
struct Made
{
    int             start{0};
    aliashdr_t*     hdr{nullptr};
    iqmvert_t*      verts{nullptr};
    unsigned short* indexes{nullptr};
};
Made beginModel(const aliashdr_t* skins, int numVerts, int numIndexes, int numBones, const char* frameName)
{
    Made out;
    out.start     = Hunk_LowMark();
    auto* hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(sizeof(aliashdr_t))));
    auto* bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto* bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto* poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    out.verts     = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    out.indexes   = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));
    hdr->ident    = skins->ident;
    hdr->version  = skins->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = 64.f;
    hdr->numskins                                 = skins->numskins;
    hdr->skinwidth                                = skins->skinwidth;
    hdr->skinheight                               = skins->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = numIndexes / 3;
    hdr->numframes                                = 1;
    hdr->synctype                                 = ST_SYNC;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    hdr->frames[0].firstpose                      = 0;
    hdr->frames[0].numposes                       = 1;
    hdr->frames[0].interval                       = 0.1f;
    q_strlcpy(hdr->frames[0].name, frameName, sizeof(hdr->frames[0].name));
    ZA_MEMCPY(hdr->gltextures, skins->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, skins->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = skins->texels[i]
                             ? reinterpret_cast<const byte*>(skins) + skins->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numBones; b++)
    {
        q_snprintf(bones[b].name, sizeof(bones[b].name), "%s:%d", frameName, b);
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(out.verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(out.indexes) - reinterpret_cast<byte*>(hdr);
    out.hdr           = hdr;
    return out;
}

bool endModel(qmodel_t* mod, Made& m, float reach)
{
    Mod_UploadMesh(mod, m.hdr); // The optional upload releases any previous buffer.
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = 1;
    mod->synctype  = ST_SYNC;
    mod->flags     = 0;
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -reach;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = reach;
    }
    Hunk_MoveToCache(m.start, &mod->cache, m.hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("beastarmour: %s made (%d vertices, %d triangles)\n", mod->name, m.hdr->numverts, m.hdr->numindexes / 3);
    return true;
}

[[nodiscard]] za::I8 normalByte(float n)
{
    return static_cast<za::I8>(za::clamp(static_cast<int>(n * 127.f + (n < 0.f ? -0.5f : 0.5f)), -127, 127));
}

// "<piece model>#tweak": the piece model shaped by armour.txt (its vertices as `shaped`, one still bone), its skins its own.
bool makeTweaked(qmodel_t* mod, const char* base, int (*pad)(int))
{
    // (a remote client loads a shaped piece's debris model from the server's precache list as it joins, before it has
    // drawn any beast: the kinds read and the piece's kind resolved here first, its tweaks this client's armour.txt)
    const Slot* s = nullptr;
    for (BeastarmourKind& k : catalogue())
    {
        bool mine = false;
        for (const Slot& x : k.slot)
        {
            mine = mine || !ZA_STRCMP(x.model, base);
        }
        if (mine && resolve(k))
        {
            for (const Slot& x : k.slot)
            {
                s = x.on && !ZA_STRCMP(x.model, base) ? &x : s;
            }
        }
    }
    qmodel_t*   src = s ? Mod_ForName(base, false) : nullptr;
    const auto* sh  = src && src->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(src)) : nullptr;
    if (!sh || sh->numverts_vbo <= 0 || sh->numindexes < 3 || sh->poseverttype == aliashdr_t::PV_IQM)
    {
        return false;
    }
    mdldequant::prepare(src);
    Made        m    = beginModel(sh, sh->numverts_vbo, sh->numindexes, 1, "tweak");
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    const float padW = static_cast<float>(pad ? pad(sh->skinwidth) : sh->skinwidth),
                padH = static_cast<float>(pad ? pad(sh->skinheight) : sh->skinheight);
    glm::vec3   lo{1e9f}, hi{-1e9f};
    for (int v = 0; v < sh->numverts_vbo; v++)
    {
        iqmvert_t&  o = m.verts[v];
        float       xyz[3];
        signed char n[3];
        mdldequant::restVertex(sh, v, xyz, n);
        const glm::vec3 p = shaped(*s, geom::vec(xyz));
        lo                = glm::min(lo, p);
        hi                = glm::max(hi, p);
        for (int i = 0; i < 3; i++)
        {
            o.xyz[i]  = p[i];
            o.norm[i] = static_cast<za::I8>(n[i]);
        }
        o.norm[3]   = 0;
        o.st[0]     = (static_cast<float>(desc[v].st[0]) + 0.5f) / padW;
        o.st[1]     = (static_cast<float>(desc[v].st[1]) + 0.5f) / padH;
        o.weight[0] = 255;
        o.weight[1] = o.weight[2] = o.weight[3] = 0;
        o.idx[0] = o.idx[1] = o.idx[2] = o.idx[3] = 0;
    }
    ZA_MEMCPY(m.indexes,
              reinterpret_cast<const byte*>(sh) + sh->indexes,
              sizeof(unsigned short) * static_cast<za::SizeT>(sh->numindexes));
    const int flags = src->flags;
    if (!endModel(mod, m, 64.f))
    {
        return false;
    }
    // Its own box (the .mdl's way: Mod_CalcAliasBounds): a debris piece's size (QC setsize from modelbounds) and its
    // culling, the shape as worn, not a 64-unit cube. Its .mdl's flags.
    float xy = 0.f, r = 0.f;
    for (int c = 0; c < 3; c++)
    {
        const float far = za::max(za::abs(lo[c]), za::abs(hi[c]));
        xy += c < 2 ? far * far : 0.f;
        r += far * far;
    }
    xy = za::sqrt(xy);
    r  = za::sqrt(r);
    for (int c = 0; c < 3; c++)
    {
        mod->mins[c]  = lo[c];
        mod->maxs[c]  = hi[c];
        mod->ymins[c] = c < 2 ? -xy : lo[c];
        mod->ymaxs[c] = c < 2 ? xy : hi[c];
        mod->rmins[c] = -r;
        mod->rmaxs[c] = r;
    }
    mod->flags = flags;
    return true;
}

// "<beast model>#bridge": its junctions' leather, each vertex on its junction's two bones (its piece's end, the joined
// piece's: blended along it), mapped on the humanoids' leather block as their joints' (vr_agarmor_bridge.cpp).
bool makeLeather(qmodel_t* mod, BeastarmourKind& k, int (*pad)(int))
{
    qmodel_t*   skins = Mod_ForName(leatherSkins, false);
    const auto* kh = skins && skins->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(skins)) : nullptr;
    const int   numVerts = static_cast<int>(k.lp.size()), numIndexes = static_cast<int>(k.lidx.size());
    if (!kh || numVerts <= 0 || numIndexes <= 0 || numVerts > 65535)
    {
        return false;
    }
    // Skin texel offsets are relative to the original header. Hunk allocations leave cache blocks in place.
    Made            m   = beginModel(kh, numVerts, numIndexes, za::max(2 * k.numJunctions, 1), "bridge");
    constexpr float jx0 = 224.f, jy0 = 64.f, jx1 = 256.f, jy1 = 96.f; // (the atlas's joint block, make_agarmor.py)
    const float     padW = static_cast<float>(pad ? pad(kh->skinwidth) : kh->skinwidth),
                    padH = static_cast<float>(pad ? pad(kh->skinheight) : kh->skinheight);
    for (int v = 0; v < numVerts; v++)
    {
        const za::SizeT i = static_cast<za::SizeT>(v);
        iqmvert_t&      o = m.verts[v];
        for (int a = 0; a < 3; a++)
        {
            o.xyz[a]  = k.lp[i][a];
            o.norm[a] = normalByte(k.ln[i][a]);
        }
        o.norm[3]   = 0;
        o.st[0]     = (jx0 + 0.5f + za::clamp(k.lu[i], 0.f, 1.f) * (jx1 - jx0 - 1.f)) / padW;
        o.st[1]     = (jy0 + 0.5f + za::clamp(k.lv[i], 0.f, 1.f) * (jy1 - jy0 - 1.f)) / padH;
        const int w = za::clamp(static_cast<int>(k.lw[i] * 255.f + 0.5f), 0, 255);
        o.weight[0] = static_cast<za::U8>(255 - w);
        o.weight[1] = static_cast<za::U8>(w);
        o.weight[2] = o.weight[3] = 0;
        o.idx[0]                  = static_cast<za::U8>(2 * k.lj[i]);
        o.idx[1]                  = static_cast<za::U8>(2 * k.lj[i] + 1);
        o.idx[2] = o.idx[3] = 0;
    }
    for (int i = 0; i < numIndexes; i++)
    {
        m.indexes[i] = k.lidx[static_cast<za::SizeT>(i)];
    }
    return endModel(mod, m, 128.f);
}

} // namespace
} // namespace qvr::beastarmour::layout

extern "C" int VR_BeastArmourModel(qmodel_t* mod, int (*pad)(int))
{
    using namespace qvr::beastarmour::layout;
    using namespace qvr;
    char            base[MAX_QPATH];
    const za::SizeT len = ZA_STRLEN(mod->name);
    if (strings::endsWith(mod->name, tweakSuffix))
    {
        q_strlcpy(base, mod->name, za::min(sizeof(base), len - ZA_STRLEN(tweakSuffix) + 1));
        return makeTweaked(mod, base, pad);
    }
    if (strings::endsWith(mod->name, leatherSuffix))
    {
        q_strlcpy(base, mod->name, za::min(sizeof(base), len - ZA_STRLEN(leatherSuffix) + 1));
        BeastarmourKind* k = kindOf(base);
        return k && resolve(*k) && makeLeather(mod, *k, pad);
    }
    return false;
}
