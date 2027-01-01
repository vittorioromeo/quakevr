// vr_limbmodel.cpp -- see vr_limbmodel.hpp.

#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "modelgen.h"
#include "gl_model.h"
#include "vr_palette.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "vr_alloccount.h"
#include "vr_modelmetadata.hpp"
#include "vr_mdlbuild.hpp"
#include "vr_geom.hpp"
#include "vr_edictindex.hpp"
#include "vr_strings.hpp"
#include "host.h"
#include "vr_bytes.hpp"
#include "vr_limbmodel.hpp"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "vr_ragdoll.hpp"
#include "vr_api_runtime.h"
#include "vr_api_progs.h"
#include "vr_api_proto.h"
#include "vr_jobs.hpp"
#include "vr_progs.hpp"
#include "vr_tracy.h"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <stdlib.h>

namespace qvr::limbmodel
{
namespace
{

constexpr za::SizeT limbmodelHeaderSize = 84;

// The names handed out (keptName): never freed, the strings the QC and the precaches point at.
struct KeptName
{
    char            text[MAX_QPATH]{};
    za::Vector<int> source; // its vertices' on the monster's model, as its file was last made (derivedFile; pieceOf)
};
za::Vector<za::UniquePtr<KeptName>> keptNames;

[[nodiscard]] KeptName* keptEntry(const char* text)
{
    for (const za::UniquePtr<KeptName>& k : keptNames)
    {
        if (!ZA_STRCMP(k->text, text))
        {
            return k.get();
        }
    }
    return nullptr;
}
constexpr int capSquare     = 32;  // the flesh under each skin: a square (texels a side) for each joint's cap
constexpr int minCapSquare  = 8;   // (less room under a tall skin: as large as fits, at least this)
constexpr int maxSkinHeight = 480; // Mod_LoadAliasModel's MAX_LBM_HEIGHT
constexpr int wholeBody     = -1;  // the bone of "<base>#limbs"
constexpr int noBone        = -2;
constexpr float capTexelsPerUnit = 2.5f; // the cap's flesh as fine as the body stump's (StumpFlesh in shaders/alias/functions.glsl)

// The cut's flesh (the same recipe as the body stump's, StumpFlesh in shaders/alias/functions.glsl: keep them alike),
// after Quake's own gibs' and heads' necks: mostly dark reds of the palette's blood ramp (64..79), blotches of brown
// meat and pale sinew, dark pits, a few wet glints; the bone in its middle. `c` a texel (cell) in the flesh's 3D noise,
// `r` how far out of the middle (0) to the rim (1). Palette colours (0..255): the skin takes the nearest
// (nearestPalette).
[[nodiscard]] za::U32 fleshHash(int x, int y, int z)
{
    za::U32 h = static_cast<za::U32>(x) * 73856093u ^ static_cast<za::U32>(y) * 19349663u ^
                static_cast<za::U32>(z) * 83492791u;
    h         = (h ^ (h >> 13u)) * 0x5bd1e995u;
    return h ^ (h >> 15u);
}

[[nodiscard]] float fleshRand(int x, int y, int z)
{
    return static_cast<float>(fleshHash(x, y, z) & 0xFFFFFFu) / 16777216.f;
}

[[nodiscard]] float fleshNoise(const glm::vec3& p)
{
    const glm::vec3 fl = glm::floor(p);
    const int       x = static_cast<int>(fl.x), y = static_cast<int>(fl.y), z = static_cast<int>(fl.z);
    glm::vec3       f = p - fl;
    f                 = f * f * (3.f - 2.f * f);
    const auto  lerp  = [](float a, float b, float t) { return a + (b - a) * t; };
    const float a     = lerp(lerp(fleshRand(x, y, z), fleshRand(x + 1, y, z), f.x),
                             lerp(fleshRand(x, y + 1, z), fleshRand(x + 1, y + 1, z), f.x),
                             f.y);
    const float b     = lerp(lerp(fleshRand(x, y, z + 1), fleshRand(x + 1, y, z + 1), f.x),
                             lerp(fleshRand(x, y + 1, z + 1), fleshRand(x + 1, y + 1, z + 1), f.x),
                             f.y);
    return lerp(a, b, f.z);
}

[[nodiscard]] glm::vec3 fleshColour(const glm::vec3& c, float r)
{
    const glm::vec3 cell = glm::floor(c);
    const float     w    = fleshRand(static_cast<int>(cell.x), static_cast<int>(cell.y), static_cast<int>(cell.z));
    const float     lv   = 0.6f * fleshNoise(c * 0.2f) + 0.4f * fleshNoise(c * 0.43f + 31.f);
    const float     meat = fleshNoise(c * 0.27f + 71.f);
    const float     bone = 0.14f + 0.06f * (fleshNoise(c * 0.5f + 5.f) - 0.5f);
    if (r < bone * 0.4f)
    {
        return w < 0.5f ? glm::vec3{55.f, 43.f, 31.f} : glm::vec3{39.f, 31.f, 23.f}; // (its marrow)
    }
    if (r < bone)
    {
        return w < 0.4f    ? glm::vec3{107.f, 87.f, 71.f}
               : w < 0.75f ? glm::vec3{95.f, 75.f, 59.f}
                           : glm::vec3{83.f, 63.f, 51.f};
    }
    if (r < bone * 1.3f)
    {
        return w < 0.5f ? glm::vec3{31.f, 0.f, 0.f} : glm::vec3{23.f, 0.f, 0.f}; // (dark round the bone)
    }
    const float l = lv + (w - 0.5f) * 0.2f;
    if (l < 0.3f)
    {
        return w < 0.5f ? glm::vec3{15.f, 11.f, 7.f} : glm::vec3{23.f, 0.f, 0.f}; // a pit
    }
    if (w > 0.97f && lv > 0.45f)
    {
        return w > 0.985f ? glm::vec3{119.f, 0.f, 0.f} : glm::vec3{103.f, 0.f, 0.f}; // a wet glint
    }
    if (meat > 0.64f)
    {
        if (meat > 0.8f && w > 0.5f)
        {
            constexpr float sinew[3][3] = {{83.f, 55.f, 35.f}, {99.f, 63.f, 43.f}, {111.f, 71.f, 51.f}};
            const float*    s           = sinew[za::min(static_cast<int>((w - 0.5f) * 6.f), 2)];
            return geom::vec(s);
        }
        constexpr float brown[5][3] =
            {{35.f, 19.f, 7.f}, {47.f, 23.f, 11.f}, {59.f, 31.f, 15.f}, {75.f, 35.f, 19.f}, {87.f, 43.f, 23.f}};
        const float* s = brown[za::clamp(static_cast<int>((lv * 1.4f - 0.2f + (w - 0.5f) * 0.3f) * 5.f), 0, 4)];
        return geom::vec(s);
    }
    const int i = za::clamp(static_cast<int>(1.f + lv * lv * 12.f + (w - 0.5f) * 3.f), 1, 13);
    return glm::vec3{static_cast<float>(7 + 8 * i), 0.f, 0.f};
}

// A monster's gear left off its limbs' models (a piece of its own: no triangle crosses to the flesh), as its cut limb
// drops a weapon of ours in its place: AD's Freddie's super nailgun, its five barrels on his left forearm (QC
// vr_ad_enemyguns.qc VR_ADGun_LimbCut drops Quake VR's super nailgun; the corpse loses them with the limb).
struct LeftOff
{
    const char* model;
    int         numVerts;
    int         first, last;
};
constexpr LeftOff leftOff[] = {
    {"progs/mon_freddie.mdl", 660, 88, 182}, // AD support
};

[[nodiscard]] bool isLeftOff(const ragdoll::Rig& rig, int v)
{
    for (const LeftOff& l : leftOff)
    {
        if (rig.model && rig.numVerts == l.numVerts && v >= l.first && v <= l.last && !ZA_STRCMP(rig.model->name, l.model))
        {
            return true;
        }
    }
    return false;
}

void limbmodelPut(za::Vector<byte>& out, int v)
{
    const int   le = LittleLong(v);
    const byte* p  = reinterpret_cast<const byte*>(&le);
    out.emplaceBackRange(p, 4);
}

void limbmodelPutf(za::Vector<byte>& out, float v)
{
    const float le = LittleFloat(v);
    const byte* p  = reinterpret_cast<const byte*>(&le);
    out.emplaceBackRange(p, 4);
}

[[nodiscard]] byte nearestPalette(const float want[3])
{
    const byte* palette = VR_BasePalette();
    int         best    = 73;
    float       bestD   = 1e9f;
    for (int i = 0; i < 224; i++)
    {
        const float dr = palette[3 * i] - want[0];
        const float dg = palette[3 * i + 1] - want[1];
        const float db = palette[3 * i + 2] - want[2];
        const float d  = dr * dr + dg * dg + db * db;
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return static_cast<byte>(best);
}

// A limb model's name taken apart: its base model and bone; false if it isn't one.
[[nodiscard]] bool limbmodelParse(const char* name, char* base, za::SizeT baseSize, int& bone, za::U32& bones)
{
    const char* at = ZA_STRSTR(name, suffix);
    if (!at || at == name)
    {
        return false;
    }
    const char* digits = at + ZA_STRLEN(suffix);
    const bool  whole  = !ZA_STRCMP(at, wholeSuffix);
    if (!whole && (*digits < '0' || *digits > '9'))
    {
        return false;
    }
    bone                = whole ? wholeBody : atoi(digits);
    const char* m       = ZA_STRCHR(digits, 'm');
    bones               = m ? static_cast<za::U32>(strtoul(m + 1, nullptr, 10)) : 0u;
    const za::SizeT len = static_cast<za::SizeT>(at - name);
    if (len + 1 > baseSize)
    {
        return false;
    }
    ZA_MEMCPY(base, name, len);
    base[len] = 0;
    return true;
}

[[nodiscard]] const ragdoll::Rig* rigOf(const char* base)
{
    qmodel_t* src = Mod_ForName(base, false);
    if (!src || src->type != mod_alias)
    {
        return nullptr;
    }
    return ragdoll::rigFor(src);
}

// The flesh under each skin of a monster's limb models: a square for each joint that can be cut, in the joints' order.
// The same in every limb model of the monster: they draw with one set of textures (wholeSuffix).
struct Flesh
{
    int side{0}; // a square's (texels; 0: no room, no flesh)
    int perRow{0};
    int rows{0}; // texels

    Flesh(const ragdoll::Rig& rig, int skinW, int skinH)
    {
        const int count = squareOf(rig, rig.numBones);
        if (count <= 0)
        {
            return;
        }
        // (the largest whose rows all fit under the skin)
        for (int fits = za::min(za::min(capSquare, maxSkinHeight - skinH), skinW); fits >= minCapSquare; fits--)
        {
            const int across = skinW / fits;
            const int under  = (count + across - 1) / across * fits;
            if (skinH + under <= maxSkinHeight)
            {
                side   = fits;
                perRow = across;
                rows   = under;
                return;
            }
        }
    }

    [[nodiscard]] static int squareOf(const ragdoll::Rig& rig, int joint)
    {
        int n = 0;
        for (int b = 0; b < joint; b++)
        {
            n += ragdoll::limbJoint(rig, b) ? 1 : 0;
        }
        return n;
    }

    // Texels to a unit on a cap that reaches `reach` units from its middle.
    [[nodiscard]] float scale(float reach) const
    {
        return za::min(capTexelsPerUnit, (static_cast<float>(side) * 0.5f - 1.f) / reach);
    }
};

struct Built
{
    za::Vector<byte> file;
    int              tris{0}, cap{0}, verts{0};
    glm::vec3        size{0.f};
    za::Vector<int>  source; // each vertex's on the monster's model (-1: the root end's cap's middle)
};

// The limb model of `bone` of `rig`'s .mdl (its file `src`, `srcSize` bytes) into `out` (wholeBody: every triangle and
// the cap of every joint's cut: the skins' normal maps are made within what the triangles cover). False: it can't be.
[[nodiscard]] bool build(const ragdoll::Rig& rig,
                         int                 bone,
                         za::U32             only,
                         const byte*         src,
                         za::SizeT           srcSize,
                         bool                zombie,
                         Built&              out,
                         const char*&        why)
{
    if (srcSize < limbmodelHeaderSize || qvr::bytes::le32(src, 0) != IDPOLYHEADER)
    {
        why = "not an alias model";
        return false;
    }
    const int numSkins = qvr::bytes::le32(src, 48), skinW = qvr::bytes::le32(src, 52),
              skinH = qvr::bytes::le32(src, 56), numVerts = qvr::bytes::le32(src, 60),
              numTris = qvr::bytes::le32(src, 64), numFrames = qvr::bytes::le32(src, 68);
    if (numSkins < 1 || skinW <= 0 || skinH <= 0 || numVerts <= 0 || numTris <= 0 || numFrames <= 0)
    {
        why = "bad header";
        return false;
    }
    if (numVerts != rig.numVerts || static_cast<int>(rig.vertBone.size()) != numVerts)
    {
        why = "another model than its rig's";
        return false;
    }
    const glm::vec3 scale{qvr::bytes::lef32(src, 8), qvr::bytes::lef32(src, 12), qvr::bytes::lef32(src, 16)};
    const glm::vec3 origin{qvr::bytes::lef32(src, 20), qvr::bytes::lef32(src, 24), qvr::bytes::lef32(src, 28)};
    const za::SizeT skinBytes = static_cast<za::SizeT>(skinW) * static_cast<za::SizeT>(skinH);
    za::SizeT       at        = limbmodelHeaderSize;
    za::SizeT       images    = 0;
    for (int s = 0; s < numSkins; s++)
    {
        if (at + 4 > srcSize)
        {
            why = "short";
            return false;
        }
        if (qvr::bytes::le32(src, at) == 0)
        {
            at += 4 + skinBytes;
            ++images;
        }
        else
        {
            const int       n     = at + 8 <= srcSize ? qvr::bytes::le32(src, at + 4) : 0;
            const za::SizeT count = static_cast<za::SizeT>(za::max(n, 0));
            at += 8 + count * (4 + skinBytes);
            images += count;
        }
    }
    const za::SizeT skinsEnd = at;
    const za::SizeT stAt     = at;
    const za::SizeT trisAt   = stAt + static_cast<za::SizeT>(numVerts) * 12;
    const za::SizeT framesAt = trisAt + static_cast<za::SizeT>(numTris) * 16;
    if (framesAt + 4 > srcSize)
    {
        why = "short";
        return false;
    }
    za::SizeT poseAt = 0; // the first frame's vertices (the rig's rest pose)
    if (qvr::bytes::le32(src, framesAt) == 0)
    {
        poseAt = framesAt + 4 + 24;
    }
    else
    {
        const int n = framesAt + 8 <= srcSize ? qvr::bytes::le32(src, framesAt + 4) : 0;
        poseAt      = framesAt + 16 + static_cast<za::SizeT>(za::max(n, 0)) * 4 + 24;
    }
    if (poseAt + static_cast<za::SizeT>(numVerts) * 4 > srcSize || skinsEnd > srcSize)
    {
        why = "short";
        return false;
    }

    const bool    whole   = bone == wholeBody;
    const za::U32 taken   = whole ? ~0u : ragdoll::limbBones(rig, bone);
    const za::U32 bones   = taken & (only ? only : ~0u);
    const auto    onBones = [&](int v, za::U32 which)
    {
        return v >= 0 && v < numVerts && (which & (1u << rig.vertBone[static_cast<za::SizeT>(v)])) != 0 &&
               !isLeftOff(rig, v);
    };
    const auto posOf = [&](int v)
    {
        const byte* t = src + poseAt + static_cast<za::SizeT>(v) * 4;
        return glm::vec3{t[0], t[1], t[2]} * scale + origin;
    };

    // The end of the limb that a vertex off it is beyond: the joint of what was cut off there before (a forearm's, off
    // an upper arm), or the limb's own (its root end: the body, or gear left off it).
    const auto endOf = [&](int v)
    {
        int b = rig.vertBone[static_cast<za::SizeT>(v)];
        while (b != bone && (taken & ~bones & (1u << b)) && !(bones & (1u << rig.bones[b].parent)))
        {
            b = rig.bones[b].parent;
        }
        return taken & ~bones & (1u << b) ? b : bone;
    };

    // The vertices kept (their own st and normal), and the caps': the crossing triangles' limb corners again, in blood.
    struct OutVert
    {
        glm::vec3 p{0.f};
        int       onseam{0}, s{0}, t{0};
        byte      normal{0};
        int       source{-1};
    };
    za::Vector<OutVert> verts;
    za::Vector<int>     keptIndex(static_cast<za::SizeT>(numVerts), -1);
    za::Vector<int>     tris; // facesfront, v0, v1, v2 (output indices)
    // An open end's cap.
    struct Cap
    {
        int             joint{-1};
        za::Vector<int> index; // by the model's vertex: its corner's output index (-1 none)
        za::Vector<int> tris;  // two output indices each (the third: its middle, added last)
        za::Vector<int> verts; // its corners (output indices), then its middle
        glm::vec3       sum{0.f};
        int             mid{-1};
        float           texels{1.f}; // its radius on its square (texels): its rim, for the bone in its middle
    };
    za::Vector<Cap> caps;

    // A triangle crossing the cut of what is on the bones `which`, two of its corners on them: into that end's cap.
    const auto addToCap = [&](const int (&v)[3], za::U32 which, int cutAt)
    {
        // The corner off the limb last, the winding kept: the cap triangle has the cap's middle in its place.
        int r = 0;
        while (onBones(v[(r + 2) % 3], which))
        {
            r++;
        }
        const int joint = whole ? cutAt : endOf(v[(r + 2) % 3]);
        za::SizeT e     = 0;
        while (e < caps.size() && caps[e].joint != joint)
        {
            e++;
        }
        if (e == caps.size())
        {
            Cap& made  = caps.emplaceBack();
            made.joint = joint;
            made.index.resize(static_cast<za::SizeT>(numVerts), -1);
        }
        Cap& cap = caps[e];
        for (int c = 0; c < 2; c++)
        {
            const int ov = v[(r + c) % 3];
            int&      k  = cap.index[static_cast<za::SizeT>(ov)];
            if (k < 0)
            {
                OutVert cv;
                cv.p      = posOf(ov);
                cv.source = ov;
                k         = static_cast<int>(verts.size());
                verts.pushBack(cv);
                cap.verts.pushBack(k);
                cap.sum += cv.p;
            }
            cap.tris.pushBack(k);
        }
    };
    for (int t = 0; t < numTris; t++)
    {
        const za::SizeT o     = trisAt + static_cast<za::SizeT>(t) * 16;
        const int       front = qvr::bytes::le32(src, o);
        int             v[3];
        int             on = 0;
        for (int c = 0; c < 3; c++)
        {
            v[c] = qvr::bytes::le32(src, o + 4 + static_cast<za::SizeT>(c) * 4);
            if (v[c] < 0 || v[c] >= numVerts)
            {
                why = "bad triangle";
                return false;
            }
            on += onBones(v[c], bones) ? 1 : 0;
        }
        for (int joint = 0; whole && joint < rig.numBones; joint++)
        {
            const za::U32 limb = ragdoll::limbJoint(rig, joint) ? ragdoll::limbBones(rig, joint) : 0u;
            if (onBones(v[0], limb) + onBones(v[1], limb) + onBones(v[2], limb) == 2)
            {
                addToCap(v, limb, joint);
            }
        }
        if (whole || on == 3)
        {
            tris.pushBack(front);
            for (int c = 0; c < 3; c++)
            {
                int& k = keptIndex[static_cast<za::SizeT>(v[c])];
                if (k < 0)
                {
                    OutVert ov;
                    ov.p      = posOf(v[c]);
                    ov.source = v[c];
                    ov.onseam = qvr::bytes::le32(src, stAt + static_cast<za::SizeT>(v[c]) * 12);
                    ov.s      = qvr::bytes::le32(src, stAt + static_cast<za::SizeT>(v[c]) * 12 + 4);
                    ov.t      = qvr::bytes::le32(src, stAt + static_cast<za::SizeT>(v[c]) * 12 + 8);
                    ov.normal = src[poseAt + static_cast<za::SizeT>(v[c]) * 4 + 3];
                    k         = static_cast<int>(verts.size());
                    verts.pushBack(ov);
                }
                tris.pushBack(k);
            }
        }
        else if (on == 2)
        {
            addToCap(v, bones, bone);
        }
    }
    if (tris.empty())
    {
        why = "no triangle of its own";
        return false;
    }
    const Flesh flesh{rig, skinW, skinH};
    const bool  strip = flesh.side > 0;
    for (Cap& cap : caps)
    {
        const int            from   = whole ? cap.joint : bone; // the joint of the cut
        const ragdoll::Bone& root   = rig.bones[from];
        const ragdoll::Bone& capped = rig.bones[cap.joint];
        const glm::vec3 axis = cap.joint == from ? root.pivot - root.end : capped.pivot - rig.bones[capped.parent].pivot;
        const glm::vec3 capOut    = glm::length(axis) > 1e-3f ? glm::normalize(axis) : glm::vec3{0.f, 0.f, -1.f};
        const byte      capNormal = qvr::mdlbuild::nearestNormal(capOut);
        OutVert         m;
        m.p     = cap.sum / static_cast<float>(cap.verts.size());
        cap.mid = static_cast<int>(verts.size());
        if (cap.joint != from) // (it goes with the bone it closes: as that end's corner nearest it on that bone)
        {
            float nearest = 1e30f;
            for (const int i : cap.verts)
            {
                const OutVert& cv   = verts[static_cast<za::SizeT>(i)];
                const bool     own  = rig.vertBone[static_cast<za::SizeT>(cv.source)] == capped.parent;
                const float    dist = glm::length(cv.p - m.p) + (own ? 0.f : 1e6f);
                if (dist < nearest)
                {
                    nearest  = dist;
                    m.source = cv.source;
                }
            }
        }
        verts.pushBack(m);
        // The cap's texels: laid flat on its joint's square of the flesh (seen down the limb's axis), its middle the
        // square's, as fine as the body stump's flesh (capTexelsPerUnit) unless it is wider than the square.
        cap.verts.pushBack(cap.mid);
        const glm::vec3 side = glm::normalize(glm::abs(capOut.z) < 0.9f ? glm::cross(capOut, glm::vec3{0.f, 0.f, 1.f})
                                                                        : glm::cross(capOut, glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 up   = glm::cross(capOut, side);
        float           reach = 1e-3f;
        for (const int i : cap.verts)
        {
            reach = za::max(reach, glm::length(verts[static_cast<za::SizeT>(i)].p - m.p));
        }
        const int   square = Flesh::squareOf(rig, cap.joint);
        const float half   = static_cast<float>(flesh.side) * 0.5f;
        const float left   = strip ? static_cast<float>(square % flesh.perRow * flesh.side) + half : 0.f;
        const float top    = strip ? static_cast<float>(skinH + square / flesh.perRow * flesh.side) + half : 0.f;
        const float k      = strip ? flesh.scale(reach) : 0.f;
        cap.texels         = za::max(reach * k, 1.f);
        for (const int i : cap.verts)
        {
            OutVert&        cv = verts[static_cast<za::SizeT>(i)];
            const glm::vec3 d  = cv.p - m.p;
            cv.onseam          = 0;
            cv.s               = strip ? static_cast<int>(za::lround(left + glm::dot(d, side) * k)) : skinW / 2;
            cv.t               = strip ? static_cast<int>(za::lround(top + glm::dot(d, up) * k)) : skinH / 2;
            cv.normal          = capNormal;
        }
    }

    // Centred on the limb's middle (ragdoll::limbMiddle: where its gib is placed), packed as the .mdl packs.
    const glm::vec3 mid = ragdoll::limbMiddle(rig, bones);
    glm::vec3       lo{1e30f}, hi{-1e30f};
    float           radius = 0.f;
    for (OutVert& v : verts)
    {
        v.p -= mid;
        lo     = glm::min(lo, v.p);
        hi     = glm::max(hi, v.p);
        radius = za::max(radius, glm::length(v.p));
    }
    const glm::vec3 packScale = glm::max((hi - lo) / 255.f, glm::vec3{1e-4f});

    int frames = 0; // (one a bone: the same pose)
    for (int b = 0; b < rig.numBones; b++)
    {
        frames += (bones & (1u << b)) && bone != rig.head && !whole ? 1 : 0;
    }
    frames                 = za::max(frames, 1);
    const int         outH = skinH + flesh.rows;
    za::Vector<byte>& f    = out.file;
    f.clear();
    // A cut variant can wait on a worker for the rest of the map. Reserve its MDL once so a
    // nearly full skin does not double the retained file buffer as we append the first vertex.
    za::SizeT triangles = tris.size() / 4;
    for (const Cap& cap : caps)
    {
        triangles += cap.tris.size() / 2;
    }
    const za::SizeT skinData = skinsEnd + images * static_cast<za::SizeT>(skinW) * static_cast<za::SizeT>(outH - skinH);
    const za::SizeT frameBytes = 28 + verts.size() * 4;
    f.reserve(skinData + verts.size() * 12 + triangles * 16 + static_cast<za::SizeT>(frames) * frameBytes);
    out.source.reserve(verts.size());
    limbmodelPut(f, IDPOLYHEADER);
    limbmodelPut(f, ALIAS_VERSION);
    limbmodelPutf(f, packScale.x);
    limbmodelPutf(f, packScale.y);
    limbmodelPutf(f, packScale.z);
    limbmodelPutf(f, lo.x);
    limbmodelPutf(f, lo.y);
    limbmodelPutf(f, lo.z);
    limbmodelPutf(f, radius);
    limbmodelPutf(f, 0.f);
    limbmodelPutf(f, 0.f);
    limbmodelPutf(f, 0.f);
    limbmodelPut(f, numSkins);
    limbmodelPut(f, skinW);
    limbmodelPut(f, outH);
    limbmodelPut(f, static_cast<int>(verts.size()));
    limbmodelPut(f, static_cast<int>(triangles));
    limbmodelPut(f, frames);
    limbmodelPut(f, 0);
    limbmodelPut(f, zombie ? EF_ZOMGIB : EF_GIB);
    limbmodelPutf(f, qvr::bytes::lef32(src, 80));

    // The skins, each with the flesh under it (fleshColour), the bone in the middle of each joint's square, the
    // palette's nearest to each colour (looked up once a colour). A limb paints only its own caps' squares: what it
    // draws is the whole body's (wholeSuffix), whose textures it uses.
    za::Vector<byte> painted(static_cast<za::SizeT>(flesh.rows * skinW), byte{73});
    if (strip)
    {
        za::Vector<za::U32> seen;
        za::Vector<byte>    seenIndex;
        const float         half = static_cast<float>(flesh.side) * 0.5f;
        for (const Cap& cap : caps)
        {
            const int       square = Flesh::squareOf(rig, cap.joint);
            const za::SizeT corner = static_cast<za::SizeT>(
                (square / flesh.perRow * skinW + square % flesh.perRow) * flesh.side);
            for (int y = 0; y < flesh.side; y++)
            {
                for (int x = 0; x < flesh.side; x++)
                {
                    const float     fx = static_cast<float>(x), fy = static_cast<float>(y);
                    const float     r   = glm::length(glm::vec2{fx + 0.5f - half, fy + 0.5f - half}) / cap.texels;
                    const glm::vec3 c   = fleshColour(glm::vec3{fx, fy, static_cast<float>(cap.joint * 7 + 3)}, r);
                    const za::U32   key = static_cast<za::U32>(c.x) | static_cast<za::U32>(c.y) << 8 |
                                          static_cast<za::U32>(c.z) << 16;
                    za::SizeT       i   = 0;
                    while (i < seen.size() && seen[i] != key)
                    {
                        i++;
                    }
                    if (i == seen.size())
                    {
                        const float want[3] = {c.x, c.y, c.z};
                        seen.pushBack(key);
                        seenIndex.pushBack(nearestPalette(want));
                    }
                    painted[corner + static_cast<za::SizeT>(y * skinW + x)] = seenIndex[i];
                }
            }
        }
    }
    const auto image = [&](const byte* pixels)
    {
        f.emplaceBackRange(pixels, skinBytes);
        f.emplaceBackRange(painted.data(), painted.size());
    };
    at = limbmodelHeaderSize;
    for (int s = 0; s < numSkins; s++)
    {
        if (qvr::bytes::le32(src, at) == 0)
        {
            limbmodelPut(f, 0);
            image(src + at + 4);
            at += 4 + skinBytes;
        }
        else
        {
            const int n = za::max(qvr::bytes::le32(src, at + 4), 0);
            limbmodelPut(f, 1);
            limbmodelPut(f, n);
            f.emplaceBackRange(src + at + 8, static_cast<za::SizeT>(n) * 4);
            const za::SizeT first = at + 8 + static_cast<za::SizeT>(n) * 4;
            for (int j = 0; j < n; j++)
            {
                image(src + first + static_cast<za::SizeT>(j) * skinBytes);
            }
            at = first + static_cast<za::SizeT>(n) * skinBytes;
        }
    }
    for (const OutVert& v : verts)
    {
        limbmodelPut(f, v.onseam);
        limbmodelPut(f, v.s);
        limbmodelPut(f, v.t);
    }
    for (za::SizeT i = 0; i < tris.size(); i += 4)
    {
        limbmodelPut(f, tris[i]);
        limbmodelPut(f, tris[i + 1]);
        limbmodelPut(f, tris[i + 2]);
        limbmodelPut(f, tris[i + 3]);
    }
    for (const Cap& cap : caps)
    {
        for (za::SizeT i = 0; i < cap.tris.size(); i += 2)
        {
            limbmodelPut(f, 1);
            limbmodelPut(f, cap.tris[i]);
            limbmodelPut(f, cap.tris[i + 1]);
            limbmodelPut(f, cap.mid);
        }
    }
    za::Vector<byte> packed;
    packed.reserve(verts.size() * 4);
    byte bmin[4] = {255, 255, 255, 0}, bmax[4] = {0, 0, 0, 0};
    for (const OutVert& v : verts)
    {
        byte b[4];
        for (int i = 0; i < 3; i++)
        {
            b[i] = static_cast<byte>(za::clamp(static_cast<int>(za::lround((v.p[i] - lo[i]) / packScale[i])), 0, 255));
            bmin[i] = za::min(bmin[i], b[i]);
            bmax[i] = za::max(bmax[i], b[i]);
        }
        b[3] = v.normal;
        packed.emplaceBackRange(b, 4);
    }
    char frameName[16] = "limb";
    for (int k = 0; k < frames; k++)
    {
        limbmodelPut(f, 0); // a single frame
        f.emplaceBackRange(bmin, 4);
        f.emplaceBackRange(bmax, 4);
        f.emplaceBackRange(reinterpret_cast<const byte*>(frameName), 16);
        f.emplaceBackRange(packed.data(), packed.size());
    }
    for (const OutVert& v : verts)
    {
        out.source.pushBack(v.source);
    }

    out.tris  = static_cast<int>(tris.size() / 4);
    out.cap   = static_cast<int>(triangles) - out.tris;
    out.verts = static_cast<int>(verts.size());
    out.size  = hi - lo;
    return true;
}

// The limb model `name` built (its base's file loaded), or false.
[[nodiscard]] bool limbmodelBuildNamed(const char* name, unsigned int* path_id, Built& out, const char*& why)
{
    char    base[MAX_QPATH];
    int     bone = -1;
    za::U32 only = 0;
    if (!limbmodelParse(name, base, sizeof(base), bone, only))
    {
        why = "not a limb model";
        return false;
    }
    const ragdoll::Rig* rig = rigOf(base);
    if (!rig || (bone != wholeBody && !ragdoll::limbJoint(*rig, bone)))
    {
        why = "no rig, or not a limb";
        return false;
    }
    unsigned int pathId = 0;
    byte*        src    = VR_LoadModelFile(base, &pathId); // (a made model's too: the armed death guard's)
    if (!src)
    {
        why = "its model's file not found";
        return false;
    }
    const za::SizeT size   = static_cast<za::SizeT>(com_filesize);
    const bool      zombie = modelmeta::is(rig->model, modelmeta::Id::Zombie);
    const bool      ok     = build(*rig, bone, only, src, size, zombie, out, why);
    VR_HeapFree(src);
    if (path_id)
    {
        *path_id = pathId;
    }
    return ok;
}

// A kind of monster first seen after the map's load (spawnFrame): its limbs being built on the pool.
struct LateKind
{
    za::Vector<const char*>         names;       // its limbs' models not precached yet (keptName's)
    unsigned int                    pathId{0};   // its .mdl's
    jobs::Future<za::Vector<Built>> built;       // in names' order (an empty file: it couldn't be)
    za::Vector<jobs::Future<Built>> pieces;      // cut variants: only wait for the requested piece
    double                          due{0.0};    // the server time its limbs land at (landDelay after it was posted)
    int                             readyAt{-1}; // frames after posting its job was first seen done (said at landing)
    int                             frames{0};   // frames since posting
};

// A late kind's limbs land (go to the precache queue) this long after their job was posted, in server time, waited for
// if not done by then, never sooner: so the limb models' precache order and frames (their model indexes, the state) do
// not depend on the pool's speed (gorehash: three kinds posted in one frame, landing "when done", came out in another
// order under load and the gore crowd's state hash differed). The jobs take a few ms on PC (36 limbs).
constexpr double landDelay = 0.25;

// A limb built, waiting for its precache (one a frame) or its first cut, whichever comes first (derivedFile).
struct LateLimb
{
    const char*      name{nullptr};
    unsigned int     pathId{0};
    za::Vector<byte> file;
    za::Vector<int>  source; // (Built's)
};

// One immutable snapshot per model. The futures below join before the map's
// sources are released, including on shutdown. Moving a map entry never moves the source.
struct LimbSource
{
    ragdoll::Rig rig;
    byte*        bytes{};
    za::SizeT    size{};
    unsigned int pathId{};
    bool         zombie{};

    explicit LimbSource(const ragdoll::Rig& r) : rig(r), zombie(modelmeta::is(r.model, modelmeta::Id::Zombie))
    {
    }
    ~LimbSource()
    {
        if (bytes)
            VR_HeapFree(bytes);
    }
};

constexpr za::SizeT maxPartKinds = 48; // cut bodies' limb files kept (~0.5-2 MB each at most): the oldest go first

struct Late
{
    ankerl::unordered_dense::map<int, za::UniquePtr<LimbSource>> sources;
    za::Vector<unsigned char> seen; // by model index: a kind looked at on this map (its limbs precached or under way)
    za::Vector<LateKind>      kinds;
    za::Vector<LateLimb>      ready;
    ankerl::unordered_dense::set<za::U64> cuts;
    za::Vector<LateKind> parts; // what is left of cut bodies' limbs: files only, never precached before their cut
};
Late late;

} // namespace

void newMap()
{
    late.kinds.clear(); // (each waits for its job)
    late.ready.clear();
    late.cuts.clear();
    late.parts.clear();
    late.sources.clear();
    late.seen.clear();
    late.seen.resize(MAX_MODELS, 0);
}

bool name(const char* base, int bone, za::U32 bones, char* out, za::SizeT size)
{
    const int n = bone == wholeBody ? q_snprintf(out, size, "%s%s", base, wholeSuffix)
                  : bones           ? q_snprintf(out, size, "%s%s%dm%u", base, suffix, bone, bones)
                                    : q_snprintf(out, size, "%s%s%d", base, suffix, bone);
    return n > 0 && static_cast<za::SizeT>(n) < size;
}

const char* keptName(const char* base, int bone, za::U32 bones)
{
    char text[MAX_QPATH];
    if (!name(base, bone, bones, text, sizeof(text)))
    {
        return "";
    }
    if (const KeptName* k = keptEntry(text))
    {
        return k->text;
    }
    keptNames.pushBack(za::makeUnique<KeptName>());
    q_strlcpy(keptNames.back()->text, text, sizeof(keptNames.back()->text));
    return keptNames.back()->text;
}

bool available(const char* base, int bone, za::U32 only)
{
    const ragdoll::Rig* rig = rigOf(base);
    if (!rig || !ragdoll::limbJoint(*rig, bone))
    {
        return false;
    }
    // (A triangle wholly on the bones: build's own ones; vertices alone are not enough, the centroid's tail's first
    // bone, its tip cut off, has none: its model would not load, a Host_Error at its precache.)
    const za::U32 bones = ragdoll::limbBones(*rig, bone) & (only ? only : ~0u);
    bool          any   = false;
    for (const za::U32 t : rig->triBones)
    {
        any = any || (t && !(t & ~bones));
    }
    if (!any)
    {
        return false;
    }
    // A monster with gear left off its limbs (leftOff): the triangles themselves, the gear's not counted (Freddie's gun
    // forearm is little but the gun: none of its own, no piece; his super nailgun drops instead, QC VR_ADGun_LimbCut).
    bool leftOffModel = false;
    for (const LeftOff& l : leftOff)
    {
        leftOffModel = leftOffModel || (rig->model && rig->numVerts == l.numVerts && !ZA_STRCMP(rig->model->name, l.model));
    }
    if (!leftOffModel)
    {
        return true;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig->model)));
    if (!hdr || hdr->numverts != rig->numVerts)
    {
        return true;
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        bool own = true;
        for (int k = 0; k < 3 && own; k++)
        {
            const int v = desc[idx[i + k]].vertindex;
            own         = (bones & (1u << rig->vertBone[static_cast<za::SizeT>(v)])) != 0 && !isLeftOff(*rig, v);
        }
        if (own)
        {
            return true;
        }
    }
    return false;
}

namespace
{

// The limb `name` of a cut body, built ahead (cutFrame), moved to `out` (its job waited for if it still runs: it began
// before this would). False: not one of them, or it couldn't be built.
[[nodiscard]] bool takePart(const char* name, unsigned int* path_id, Built& out)
{
    for (LateKind& kind : late.parts)
    {
        for (za::SizeT i = 0; i < kind.names.size(); i++)
        {
            if (ZA_STRCMP(kind.names[i], name) != 0)
            {
                continue;
            }
            if (!kind.pieces[i].valid())
                return false;
            QVR_TRACY_SCOPE(tracyPart, "limb: requested piece");
            out = kind.pieces[i].get();
            if (out.file.empty())
                return false;
            if (path_id)
            {
                *path_id = kind.pathId;
            }
            return true;
        }
    }
    return false;
}

} // namespace

byte* derivedFile(const char* name, unsigned int* path_id)
{
    if (!ZA_STRSTR(name, suffix))
    {
        return nullptr;
    }
    for (za::SizeT i = 0; i < late.ready.size(); i++) // built ahead (spawnFrame)
    {
        if (!ZA_STRCMP(late.ready[i].name, name))
        {
            LateLimb& l   = late.ready[i];
            byte*     out = static_cast<byte*>(VR_HeapMalloc(l.file.size() + 1));
            ZA_MEMCPY(out, l.file.data(), l.file.size());
            out[l.file.size()] = 0;
            com_filesize       = static_cast<int>(l.file.size());
            if (path_id)
            {
                *path_id = l.pathId;
            }
            if (KeptName* k = keptEntry(name))
            {
                k->source = ZA_MOVE(l.source);
            }
            late.ready.erase(late.ready.begin() + i);
            Con_DPrintf("limb model: %s made (built ahead)\n", name);
            return out;
        }
    }
    Built       b;
    const char* why = "";
    if (takePart(name, path_id, b))
    {
        Con_DPrintf("limb model: %s built ahead\n", name);
    }
    else if (!limbmodelBuildNamed(name, path_id, b, why))
    {
        Con_DPrintf("limb model: %s: %s\n", name, why);
        return nullptr;
    }
    byte* out = static_cast<byte*>(VR_HeapMalloc(b.file.size() + 1));
    ZA_MEMCPY(out, b.file.data(), b.file.size());
    out[b.file.size()] = 0;
    com_filesize       = static_cast<int>(b.file.size());
    if (KeptName* k = keptEntry(name))
    {
        k->source = ZA_MOVE(b.source);
    }
    Con_DPrintf("limb model: %s made: %d triangles, %d in its cap, %d vertices\n", name, b.tris, b.cap, b.verts);
    return out;
}

bool pieceOf(const char* name, Piece& out)
{
    char    base[MAX_QPATH];
    za::U32 only = 0;
    if (!limbmodelParse(name, base, sizeof(base), out.bone, only) || out.bone == wholeBody)
    {
        return false;
    }
    out.rig = rigOf(base);
    if (!out.rig)
    {
        return false;
    }
    out.bones = ragdoll::limbBones(*out.rig, out.bone) & (only ? only : ~0u);
    // (kept since its file was made: the .mdl read and the limb built again was 1.3 ms of its first piece's tick)
    if (const KeptName* k = keptEntry(name); k && !k->source.empty())
    {
        out.source = k->source;
        return true;
    }
    Built       b;
    const char* why = "";
    if (!limbmodelBuildNamed(name, nullptr, b, why))
    {
        return false;
    }
    out.source = ZA_MOVE(b.source);
    return true;
}

void info_f()
{
    const char*         base = Cmd_Argc() > 1 ? Cmd_Argv(1) : "progs/soldier.mdl";
    const ragdoll::Rig* rig  = rigOf(base);
    if (!rig)
    {
        Con_Printf("vr_limb_models: %s has no ragdoll rig\n", base);
        return;
    }
    Con_Printf("vr_limb_models: %s, %d bones\n", base, rig->numBones);
    for (int b = 0; b < rig->numBones; b++)
    {
        if (!ragdoll::limbJoint(*rig, b))
        {
            continue;
        }
        char        text[MAX_QPATH];
        Built       built;
        const char* why = "";
        if (!name(base, b, 0, text, sizeof(text)) || !limbmodelBuildNamed(text, nullptr, built, why))
        {
            Con_Printf("  %2d %-12s -: %s\n", b, rig->bones[b].name, why);
            continue;
        }
        Con_Printf("  %2d %-12s bones %04x: %d triangles, cap %d, %d vertices, %.0f x %.0f x %.0f units, %d bytes\n",
                   b,
                   rig->bones[b].name,
                   ragdoll::limbBones(*rig, b),
                   built.tris,
                   built.cap,
                   built.verts,
                   built.size.x,
                   built.size.y,
                   built.size.z,
                   static_cast<int>(built.file.size()));
    }
}

namespace
{

// The precached alias model a monster's `mdl` names (0: none, or not a monster's classname). A monster waiting for its
// trigger unseen (MG_deferred: the native rulesets' delayed monsters, AD's on ad_sepulcher) names it in
// MG_monster_model instead: an armed replacement's (vrknight, vrdguard: VR_AM_Spawn) is known only there (carryspike2:
// their limbs were made at the trigger, 17 ms).
[[nodiscard]] int mdlModel(edict_t* ent)
{
    const progs::FieldOffsets& f = progs::fields();
    const bool deferred          = f.MG_monster_model >= 0 && progs::fieldFloatOr(ent, f.MG_deferred, 0.f) != 0.f;
    const int  mdl               = deferred ? f.MG_monster_model : f.mdl;
    if (mdl < 0 || ZA_STRNCMP(PR_GetString(ent->v.classname), "monster_", 8) != 0)
    {
        return 0;
    }
    const char* name = PR_GetString(progs::fieldInt(ent, mdl));
    for (int i = 1; name[0] && i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            return sv.models[i] && sv.models[i]->type == mod_alias ? i : 0;
        }
    }
    return 0;
}

// The model index `ent` is a kind of monster by (0: none): a monster's own, or the model an Arcane Dimensions monster
// takes as it appears (`mdl`, precached by its spawn function). AD's monsters have none as the map loads (or the
// placeholder misc_broken.mdl that sizes them) until ad_monster_spawn sets it, 0.1-0.5 s in or at their trigger: their
// kinds' limbs were made in play then, 5-25 ms a limb, one a server frame (ad_swampy's spawns' "server other" hitches).
[[nodiscard]] int kindModel(edict_t* ent)
{
    if (ent->free)
    {
        return 0;
    }
    const int  index   = static_cast<int>(ent->v.modelindex);
    const bool monster = static_cast<int>(ent->v.flags) & FL_MONSTER;
    const int  appears = mdlModel(ent);
    if (appears > 0 && appears != index)
    {
        return appears;
    }
    return monster && index > 0 && index < MAX_MODELS && sv.model_precache[index] && sv.models[index] ? index : 0;
}

} // namespace

namespace
{
void               startKind(edict_t* ent, int index, bool prebuilding); // (below)
[[nodiscard]] bool precached(const char* name);                          // (below)
} // namespace

// (each kind of monster once: the first of its model's; a limb its first cut takes whole, as box3d::limbModel names it)
// The joints of `ent` a cut can take off whole now (bits): its limbs' and its head's.
[[nodiscard]] za::U32 cutJoints(edict_t* ent)
{
    const za::U32 head = box3d::limbInfo(ent, 3, -1);
    return box3d::limbInfo(ent, 0, -1) | (head < 32u ? 1u << head : 0u);
}

void prebuild()
{
    if (!vr_limbs.value || !vr_limbs_prebuild.value || !VR_AllowLatePrecache())
    {
        return;
    }
    const double t0 = Sys_DoubleTime();
    // Their rigs made first, all at once on the pool (warmRigs): limbInfo below asks for each kind's rig in turn, which
    // derived them one after another here (tens of milliseconds each), before the server's own warmRigs.
    za::Vector<qmodel_t*> rigged;
    for (int num = svs.maxclients + 1; num < qcvm->num_edicts; num++)
    {
        const int index = kindModel(EDICT_NUM(num));
        if (index > 0 && za::find(rigged.begin(), rigged.end(), sv.models[index]) == rigged.end())
        {
            rigged.pushBack(sv.models[index]);
        }
    }
    ragdoll::warmRigs(rigged.data(), static_cast<int>(rigged.size()));
    VR_TimeAdd("  their monsters' rigs (warmRigs)", Sys_DoubleTime() - t0);
    za::Vector<int>         seen;
    za::Vector<const char*> names; // (keptName's: the precaches below, in this order)
    int                     waiting = 0;
    for (int num = svs.maxclients + 1; num < qcvm->num_edicts; num++)
    {
        edict_t*  ent   = EDICT_NUM(num);
        const int index = kindModel(ent);
        if (index <= 0 || za::find(seen.begin(), seen.end(), index) != seen.end())
        {
            continue;
        }
        seen.pushBack(index);
        if (late.seen.empty())
        {
            newMap();
        }
        late.seen[static_cast<za::SizeT>(index)] = 1; // (spawnFrame: the kinds made here are not new)
        // (an AD monster not yet appeared posed with the model it takes for the lookups, set back after)
        const float oldIndex = ent->v.modelindex;
        waiting += static_cast<int>(oldIndex) != index;
        ent->v.modelindex    = static_cast<float>(index);
        const za::U32 joints = cutJoints(ent);
        for (int bone = 0; bone < 32; bone++)
        {
            const char* name = (joints & (1u << bone)) ? box3d::limbModel(ent, bone) : "";
            if (name[0])
            {
                names.pushBack(name);
            }
        }
        // Its limbs' files built on the pool, every kind at once (one built here took 0.7 ms: 116 ms of vrtesthall's
        // load for its 170 limbs, 2026-10-30); the precaches below take them (derivedFile), else build their own.
        startKind(ent, index, true);
        ent->v.modelindex = oldIndex;
    }
    const double tBuilt = Sys_DoubleTime();
    VR_TimeAdd("  their kinds' limbs looked up, builds posted (rigs included)", tBuilt - t0);
    for (LateKind& kind : late.kinds)
    {
        za::Vector<Built> built = kind.built.get();
        for (za::SizeT i = 0; i < kind.names.size() && i < built.size(); i++)
        {
            if (!built[i].file.empty())
            {
                late.ready.pushBack(LateLimb{kind.names[i], kind.pathId, ZA_MOVE(built[i].file), ZA_MOVE(built[i].source)});
            }
        }
    }
    late.kinds.clear();
    const double tLoad = Sys_DoubleTime();
    VR_TimeAdd("  their limbs' files built (waited for)", tLoad - tBuilt);
    // (the models' skins and normal maps: the main thread's, in the order the kinds and their bones come, as before)
    // Only a limb built just now or precached already: one whose build came out empty is never precached (its load a
    // Host_Error: the armed death guard's limbs, their base no file of the game's, stopped ad_azad and e1m1; limbfix).
    int made = 0;
    for (const char* name : names)
    {
        bool built = precached(name) || Mod_AliasResident(name);
        for (const LateLimb& l : late.ready)
        {
            built = built || !ZA_STRCMP(l.name, name);
        }
        if (built)
        {
            VR_LatePrecacheModel(name);
            made++;
        }
        else
        {
            Con_DPrintf("limb models: %s not made: not precached\n", name);
        }
    }
    // All map precaches have run. Discard unused duplicate files and skin owners.
    late.ready.clear();
    VR_TimeAdd("  their limb models loaded (precached)", Sys_DoubleTime() - tLoad);
    VR_TimeAdd("VR after spawn: limb models", Sys_DoubleTime() - t0);
    Con_DPrintf("limb models: %d made for %d kinds of monster (%d of them not yet appeared), %.1f ms\n",
                made,
                static_cast<int>(seen.size()),
                waiting,
                (Sys_DoubleTime() - t0) * 1000.0);
}

namespace
{

[[nodiscard]] bool precached(const char* name)
{
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        if (!ZA_STRCMP(sv.model_precache[i], name))
        {
            return true;
        }
    }
    return false;
}

// `kind`'s limbs (names) of the monster model `index` built on the pool: its rig and .mdl read here, the building there.
[[nodiscard]] bool postBuild(LateKind& kind, int index, bool independent)
{
    auto& owner = late.sources[index];
    if (!owner)
    {
        const char*         base = sv.model_precache[index];
        const ragdoll::Rig* rig  = rigOf(base);
        if (!rig)
            return false;
        auto src = za::makeUnique<LimbSource>(*rig);
        VR_FileCacheDerived(1);
        src->bytes = VR_LoadModelFile(base, &src->pathId);
        VR_FileCacheDerived(0);
        if (!src->bytes)
            return false;
        src->size = static_cast<za::SizeT>(com_filesize);
        owner     = ZA_MOVE(src);
    }
    const LimbSource* src = owner.get();
    kind.pathId           = src->pathId;
    struct Part
    {
        int     bone{-1};
        za::U32 only{0};
    };
    za::Vector<Part> parts;
    for (const char* name : kind.names)
    {
        char b[MAX_QPATH];
        Part p;
        if (!limbmodelParse(name, b, sizeof(b), p.bone, p.only))
        {
            p.bone = noBone;
        }
        parts.pushBack(p);
    }
    const auto make = [src](const Part& p)
    {
        Built       b;
        const char* why = "";
        if (p.bone == noBone || !build(src->rig, p.bone, p.only, src->bytes, src->size, src->zombie, b, why))
            b.file.clear();
        return b;
    };
    if (independent)
    {
        kind.pieces.reserve(parts.size());
        for (const Part& p : parts)
            kind.pieces.pushBack(jobs::async([make, p] { return make(p); }));
    }
    else
    {
        // Map and spawn precaches still land in deterministic model order.
        kind.built = jobs::async([make, parts = ZA_MOVE(parts)]
        {
            QVR_TRACY_SCOPE(tracyScope, "limb models built ahead");
            za::Vector<Built> out;
            out.reserve(parts.size());
            for (const Part& p : parts)
                out.pushBack(make(p));
            return out;
        });
    }
    return true;
}

// `ent`'s kind's limbs not yet precached, built on the pool.
void startKind(edict_t* ent, int index, bool prebuilding)
{
    LateKind      kind;
    const za::U32 joints = cutJoints(ent);
    for (int bone = 0; bone < 32; bone++)
    {
        const char* name = (joints & (1u << bone)) ? box3d::limbModel(ent, bone) : "";
        if (name[0] && !precached(name) && !(prebuilding && Mod_AliasResident(name)))
        {
            kind.names.pushBack(name);
        }
    }
    if (kind.names.empty())
    {
        return;
    }
    char    base[MAX_QPATH];
    int     bone = 0;
    za::U32 only = 0;
    if (!isDedicated && limbmodelParse(kind.names[0], base, sizeof(base), bone, only))
    {
        const char* owner = keptName(base, wholeBody, 0);
        if (!Mod_AliasResident(owner))
            kind.names.pushBack(owner); // loaded with the first of them
    }
    if (!postBuild(kind, index, false))
    {
        return;
    }
    Con_DPrintf("limb models: %s... first spawned after the load: %d limbs being built\n",
                kind.names[0],
                static_cast<int>(kind.names.size()));
    kind.due = sv.qcvm.time + landDelay;
    late.kinds.pushBack(ZA_MOVE(kind));
}

// A monster with a part cut off (vr_limbcut): what its other cuts would now take (a forearm without its hand, a whole
// arm without either: "<limb>m<bones>") built on the pool, for its next cut or its gibbing, which read the monster's
// .mdl and built it in the hit's own frame (10-15 ms each: the gore bench's worst frames, perfopt_a). The files only:
// each is still precached at its cut, so the models' order and indexes are what they were.
void cutFrame(edict_t* ent, int index)
{
    const auto cut = static_cast<za::U32>(za::max(progs::fieldFloatOr(ent, progs::fields().vr_limbcut, 0.f), 0.f));
    if (!cut)
    {
        return;
    }
    const za::U64 key = (static_cast<za::U64>(index) << 32) | cut;
    if (late.cuts.contains(key))
        return;
    if (late.parts.size() >= maxPartKinds)
    {
        // A Future joins on destruction. Defer speculative work instead of
        // evicting an unfinished batch on the simulation thread.
        for (const auto& job : late.parts.front().pieces)
            if (job.valid() && !job.ready())
                return;
    }
    late.cuts.insert(key);
    LateKind      kind;
    const za::U32 joints = cutJoints(ent);
    for (int bone = 0; bone < 32; bone++)
    {
        const char* name = (joints & (1u << bone) & ~cut) ? box3d::limbModel(ent, bone) : "";
        bool        have = !name[0] || precached(name);
        for (const LateKind& k : late.parts)
        {
            have = have || za::find(k.names.begin(), k.names.end(), name) != k.names.end(); // (keptName's pointers)
        }
        for (const LateKind& k : late.kinds)
        {
            have = have || za::find(k.names.begin(), k.names.end(), name) != k.names.end();
        }
        for (const LateLimb& l : late.ready)
        {
            have = have || l.name == name;
        }
        if (!have)
        {
            kind.names.pushBack(name);
        }
    }
    if (kind.names.empty() || !postBuild(kind, index, true))
    {
        return;
    }
    Con_DPrintf("limb models: %s... of a cut body (%x): %d being built\n",
                kind.names[0],
                cut,
                static_cast<int>(kind.names.size()));
    if (late.parts.size() >= maxPartKinds)
    {
        late.parts.erase(late.parts.begin());
    }
    late.parts.pushBack(ZA_MOVE(kind));
}

} // namespace

// (PROFILE_20261016 B5: a knight spawned by the firing range's dispenser had its 12 limb models and their normal maps
// made inside its first cut's frame, 32 ms.)
void spawnFrame()
{
    if (!sv.active || !vr_limbs.value || !vr_limbs_prebuild.value || !VR_AllowLatePrecache())
    {
        return;
    }
    if (late.seen.empty())
    {
        newMap();
    }
    // (the monsters only: the edict index's FL_MONSTER)
    for (int num = edictindex::nextFlagged(svs.maxclients, FL_MONSTER); num > 0;
         num     = edictindex::nextFlagged(num, FL_MONSTER))
    {
        edict_t*  ent   = EDICT_NUM(num);
        const int index = static_cast<int>(ent->v.modelindex);
        if (ent->free || !(static_cast<int>(ent->v.flags) & FL_MONSTER) || index <= 0 || index >= MAX_MODELS ||
            !sv.model_precache[index] || !sv.models[index])
        {
            continue;
        }
        if (late.seen[static_cast<za::SizeT>(index)])
        {
            cutFrame(ent, index);
            continue;
        }
        late.seen[static_cast<za::SizeT>(index)] = 1;
        startKind(ent, index, false);
    }
    // (in posting order, each on its due time: landDelay; the dues never decrease along the list)
    for (LateKind& kind : late.kinds)
    {
        kind.frames++;
        if (kind.readyAt < 0 && kind.built.ready())
        {
            kind.readyAt = kind.frames;
        }
    }
    while (!late.kinds.empty() && sv.qcvm.time >= late.kinds.front().due)
    {
        LateKind&         kind  = late.kinds.front();
        const double      t0    = Sys_DoubleTime();
        za::Vector<Built> built = kind.built.get(); // (waited for if not done: the same frame every run)
        Con_DPrintf("limb models: %s... land after %d frames (built after %d; waited %.1f ms)\n",
                    kind.names[0],
                    kind.frames,
                    kind.readyAt,
                    (Sys_DoubleTime() - t0) * 1000.0);
        for (za::SizeT i = 0; i < kind.names.size() && i < built.size(); i++)
        {
            if (!built[i].file.empty())
            {
                late.ready.pushBack(LateLimb{kind.names[i], kind.pathId, ZA_MOVE(built[i].file), ZA_MOVE(built[i].source)});
            }
        }
        late.kinds.erase(late.kinds.begin());
    }
    // One a frame (its skins, their normal maps): ~2-3 ms, never all of a kind's in one frame.
    if (!late.ready.empty())
    {
        const char* name = late.ready.front().name;
        if (!precached(name) && !strings::endsWith(name, wholeSuffix)) // (the textures' owner: never precached)
        {
            VR_LatePrecacheModel(name); // (derivedFile takes its file)
        }
        if (!late.ready.empty() && late.ready.front().name == name)
        {
            late.ready.erase(late.ready.begin());
        }
    }
}

} // namespace qvr::limbmodel
