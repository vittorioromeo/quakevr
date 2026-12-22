// CPU armour layout and fitting shared by hit tests, debris and drawing.
#include "vr_beastarmour_layout.hpp"
#include <stdio.h>
#include <stdlib.h>
#include "q_types.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "console.h"
#include "render.h"
#include "modelgen.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_internal.hpp"
#include "vr_armourdata.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_mdldequant.hpp"
#include "vr_asset_cache.hpp"
#include "vr_held.hpp"
#include "vr_geom_closest.hpp"
#include "Zancle/Base/Macros.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_strings.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
namespace qvr::beastarmour
{
using namespace layout;
namespace layout
{
[[nodiscard]] bool has(const Override& o, int field)
{
    return ((o.has >> static_cast<unsigned>(field)) & 1u) != 0u;
}

// Whether tweaks `o` change a piece's shape (drawn "#tweak"): only while a value differs from as made, so a slider put
// back draws the piece's own .mdl again, exactly.
[[nodiscard]] bool shapedBy(const Override& o)
{
    float axes[3];
    return armourdata::scaleAxes(o, axes) || (has(o, armourdata::Standoff) && o.v[armourdata::Standoff] != 0.f) ||
           (has(o, armourdata::TaperStart) && o.v[armourdata::TaperStart] != 1.f) ||
           (has(o, armourdata::TaperEnd) && o.v[armourdata::TaperEnd] != 1.f);
}

// Whether piece or part `i` of `k` is armour.txt's `part` (or its junction the part's sleeve): its own part, else its slot's.
[[nodiscard]] bool isPart(const BeastarmourKind& k, int i, int part)
{
    const Slot& s = k.slot[i];
    if (s.tweakPart >= 0)
    {
        return part == s.tweakPart || part == armourdata::beastSleeve(s.tweakPart);
    }
    int p = 0, side = 0, ps = 0;
    armourdata::beastPart(s.owner, false, p, side);
    armourdata::beastPart(s.owner, true, ps, side);
    return part == p || part == ps;
}

// Each piece's and part's worn-mask bit: its slot's; a part with its own armour.txt part (tweakPart) the next bit past
// the ten slots, each piece of it its own (the scrag's tail1-4 four bits, each segment breaking alone:
// archive/ROUND26.md, "scragtail"); none left: its slot's.
void assignBits(BeastarmourKind& k)
{
    int next = agarmor::NumPieces;
    for (int i = 0; i < k.numParts; i++)
    {
        Slot& s = k.slot[i];
        s.bit   = s.owner;
        if (i < numSlots || s.tweakPart < 0)
        {
            continue;
        }
        if (next < agarmor::NumMaskBits)
        {
            s.bit = next++;
        }
        else
        {
            Con_DPrintf("beastarmour: %s: no worn-mask bit left for its part on %s (worn with its slot %d)\n",
                        k.model,
                        s.bone,
                        s.owner);
        }
        k.mask |= 1 << s.bit;
    }
}

// How many ways bit `bit`'s slot's share is split for it (bitSplit): its slot and each armour.txt part of the slot
// alike, then a part's share among its bits.
[[nodiscard]] int splitOf(const BeastarmourKind& k, int bit)
{
    const Slot* self = nullptr;
    for (int i = 0; i < k.numParts && !self; i++)
    {
        self = k.slot[i].on && k.slot[i].bit == bit ? &k.slot[i] : nullptr;
    }
    if (!self)
    {
        return 1;
    }
    // (the slot's parts: each distinct tweakPart one share; the bits of that part)
    int parts[maxParts]{};
    int numParts = 0, mine = 0;
    for (int i = numSlots; i < k.numParts; i++)
    {
        const Slot& s = k.slot[i];
        if (!s.on || s.owner != self->owner || s.bit < agarmor::NumPieces)
        {
            continue;
        }
        bool seen = false;
        for (int j = 0; j < numParts; j++)
        {
            seen = seen || parts[j] == s.tweakPart;
        }
        if (!seen)
        {
            parts[numParts++] = s.tweakPart;
        }
        mine += self->bit >= agarmor::NumPieces && s.tweakPart == self->tweakPart ? 1 : 0;
    }
    return (1 + numParts) * za::max(1, mine);
}

// The worn-mask bit of piece or part `s`.
[[nodiscard]] int bitOf(const Slot& s)
{
    return s.bit >= 0 ? s.bit : s.owner;
}

// The `n`th piece or part of `k` on worn-mask bit `bit` (QC's piece codes: bit + entryStride x n); nullptr none.
[[nodiscard]] const Slot* entryOf(const BeastarmourKind& k, int bit, int n)
{
    for (int i = 0; i < k.numParts; i++)
    {
        if (k.slot[i].on && bitOf(k.slot[i]) == bit && n-- == 0)
        {
            return &k.slot[i];
        }
    }
    return nullptr;
}

namespace
{
struct BeastAssets
{
    za::Vector<BeastarmourKind> kinds;
    bool                        loaded{};
    auto                        members()
    {
        return mem::list(kinds, loaded);
    }
};
mem::AssetCache<BeastAssets> beastAssets{"beast armour"};

void load()
{
    beastAssets.loaded = true;
    char* text         = reinterpret_cast<char*>(COM_LoadMallocFile("data/beastarmour.txt", nullptr));
    if (!text)
    {
        Con_DPrintf("beastarmour: no data/beastarmour.txt\n");
        return;
    }
    za::Vector<BeastarmourKind> fresh;
    int                         last = -1; // (the last piece line's slot of fresh.back(): an `anchors` line is its)
    const char*                 p    = text;
    while (p && *p)
    {
        char line[512];
        int  n = 0;
        while (*p && *p != '\n' && n < static_cast<int>(sizeof(line)) - 1)
        {
            line[n++] = *p++;
        }
        line[n] = 0;
        p += *p == '\n' ? 1 : 0;
        char  word[16], model[MAX_QPATH], bone[16], piece[MAX_QPATH], part[24] = "";
        int   a = 0;
        float x = 0.f, y = 0.f, z = 0.f;
        if (sscanf(line, "%15s", word) != 1 || word[0] == '/')
        {
            continue;
        }
        float lo = 0.f, hi = 0.f;
        if (!ZA_STRCMP(word, "kind") && sscanf(line, "%*s %63s %d", model, &a) == 2)
        {
            BeastarmourKind k;
            q_strlcpy(k.model, model, sizeof(k.model));
            k.group = a;
            fresh.pushBack(k);
            last = -1;
        }
        else if (!ZA_STRCMP(word, "twin") && sscanf(line, "%*s %63s", model) == 1 && !fresh.empty())
        {
            q_strlcpy(fresh.back().twin, model, sizeof(fresh.back().twin));
        }
        else if (!ZA_STRCMP(word, "anchors") && sscanf(line, "%*s %f %f", &lo, &hi) == 2 && !fresh.empty() &&
                 last >= 0 && lo < hi)
        {
            fresh.back().slot[last].anchorLo = lo;
            fresh.back().slot[last].anchorHi = hi;
        }
        else if (!ZA_STRCMP(word, "piece") &&
                 sscanf(line, "%*s %63s %d %15s %63s %f %f %f %23s", model, &a, bone, piece, &x, &y, &z, part) >= 7 &&
                 !fresh.empty() && !ZA_STRCMP(fresh.back().model, model) && a >= 0 && a < numSlots &&
                 (!fresh.back().slot[a].on || fresh.back().numParts < maxParts))
        {
            // (a slot's second line: a part of it on another bone)
            BeastarmourKind& f = fresh.back();
            last               = f.slot[a].on ? f.numParts : a;
            Slot& s            = f.slot[f.slot[a].on ? f.numParts++ : a];
            s.on               = true;
            s.owner            = a;
            q_strlcpy(s.bone, bone, sizeof(s.bone));
            q_strlcpy(s.model, piece, sizeof(s.model));
            // QC and the server precache retain both strings across live edits.
            q_snprintf(s.tweakedName, sizeof(s.tweakedName), "%s%s", s.model, tweakSuffix);
            s.centre = glm::vec3{x, y, z};
            for (int p = 0; p < armourdata::NumParts && &s - f.slot >= numSlots; p++)
            {
                s.tweakPart = !ZA_STRCMP(part, armourdata::partNames[p]) ? p : s.tweakPart;
            }
            fresh.back().mask |= 1 << a;
        }
    }
    free(text);
    for (BeastarmourKind& k : fresh)
    {
        assignBits(k);
    }
    beastAssets.kinds = ZA_MOVE(fresh);
}
} // namespace

za::Vector<BeastarmourKind>& catalogue()
{
    if (!beastAssets.loaded)
        load();
    return beastAssets.kinds;
}

// The kind of model `name` (a suffix "#..." of a rig's copy ignored); nullptr none.
BeastarmourKind* kindOf(const char* name)
{
    if (!name || !name[0])
    {
        return nullptr;
    }
    const char*     hash = ZA_STRCHR(name, '#');
    const za::SizeT len  = hash ? static_cast<za::SizeT>(hash - name) : ZA_STRLEN(name);
    for (BeastarmourKind& k : catalogue())
    {
        if ((ZA_STRLEN(k.model) == len && !ZA_STRNCMP(k.model, name, len)) ||
            (ZA_STRLEN(k.twin) == len && !ZA_STRNCMP(k.twin, name, len)))
        {
            return &k;
        }
    }
    return nullptr;
}


// armour.txt's shape tweaks on a vertex of piece `s` (its own space: its middle at 0): pushed out from the middle by
// its stand-off, its size round its bone's line tapered from the bone's start to its end, scaled round the middle.
[[nodiscard]] glm::vec3 shaped(const Slot& s, glm::vec3 v)
{
    const Override& o = s.tw;
    if (has(o, armourdata::Standoff))
    {
        v += geom::safeNormalize(v, glm::vec3{0.f}, 1e-6f) * o.v[armourdata::Standoff];
    }
    if (has(o, armourdata::TaperStart) || has(o, armourdata::TaperEnd))
    {
        const float a = glm::dot(v, s.along);
        const float t = za::clamp((a - s.alongLo) / za::max(s.alongHi - s.alongLo, 1e-3f), 0.f, 1.f);
        const float m = za::clamp(o.v[armourdata::TaperStart] + (o.v[armourdata::TaperEnd] - o.v[armourdata::TaperStart]) * t,
                                  0.2f,
                                  3.f);
        v = s.along * a + (v - s.along * a) * m;
    }
    float axes[3];
    if (armourdata::scaleAxes(o, axes))
    {
        v *= glm::vec3{axes[0], axes[1], axes[2]}; // (scale, times scale_x / _y / _z along the model's axes)
    }
    return v;
}

// A piece model's triangles in its own space (as made) and how far it reaches along its bone.
void readPiece(Slot& s)
{
    qmodel_t* m = Mod_ForName(s.model, false);
    if (!m || m->type != mod_alias)
    {
        return;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(m));
    if (!hdr || hdr->numverts_vbo <= 0 || hdr->numindexes < 3)
    {
        return;
    }
    mdldequant::prepare(m);
    const auto* idx = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    s.made.clear();
    s.alongLo = 1e9f;
    s.alongHi = -1e9f;
    for (int i = 0; i < hdr->numindexes; i++)
    {
        float       xyz[3];
        signed char nrm[3];
        mdldequant::restVertex(hdr, za::clamp(static_cast<int>(idx[i]), 0, hdr->numverts_vbo - 1), xyz, nrm);
        const glm::vec3 v = geom::vec(xyz);
        s.made.pushBack(v);
        s.alongLo = za::min(s.alongLo, glm::dot(v, s.along));
        s.alongHi = za::max(s.alongHi, glm::dot(v, s.along));
    }
}

// Its triangles with armour.txt's shape tweaks, and their box.
void shapeTris(Slot& s)
{
    s.tris.clear();
    s.lo = glm::vec3{1e9f};
    s.hi = glm::vec3{-1e9f};
    for (const glm::vec3& m : s.made)
    {
        const glm::vec3 v = shaped(s, m);
        s.tris.pushBack(v);
        s.lo = glm::min(s.lo, v);
        s.hi = glm::max(s.hi, v);
    }
}

// The rest pose's place of a vertex of piece `s` (its own space, shaped), armour.txt's move and turn on it.
[[nodiscard]] glm::vec3 restOf(const Slot& s, const glm::vec3& v)
{
    const glm::vec3 move{s.tw.v[armourdata::OffsetX], s.tw.v[armourdata::OffsetY], s.tw.v[armourdata::OffsetZ]};
    return s.centre + move +
           agarmor::detail::tweakTurn(s.tw.v[armourdata::Pitch], s.tw.v[armourdata::Yaw], s.tw.v[armourdata::Roll]) * v;
}

// The closest two pieces come in the rest pose (as made; every few vertices).
[[nodiscard]] float apart(const Slot& a, const Slot& b)
{
    float           best  = 1e9f;
    const za::SizeT stepA = za::max<za::SizeT>(a.made.size() / 120u, 1u),
                    stepB = za::max<za::SizeT>(b.made.size() / 120u, 1u);
    for (za::SizeT i = 0; i < a.made.size(); i += stepA)
    {
        for (za::SizeT j = 0; j < b.made.size(); j += stepB)
        {
            best = za::min(best, glm::distance(a.centre + a.made[i], b.centre + b.made[j]));
        }
    }
    return best;
}

// Each piece's junction: to the first piece of its own bone (a lower slot: the rottweiler's collar to his barding, the
// fiend's breastplate to his back plate), else to the nearest piece on the first bone up its rig that has one (the
// chanfron to the collar, a bracer to its pauldron, a pauldron to the cuirass). The first piece of the rig's root bone
// joins none.
void joinsOf(BeastarmourKind& k, const ragdoll::Rig& rig)
{
    for (int i = 0; i < k.numParts; i++)
    {
        Slot& s = k.slot[i];
        s.joins = -1;
        if (!s.on || s.boneIndex < 0)
        {
            continue;
        }
        // (a part of its own slot on the same bone, the scrag's back half by his front half, is a sibling: it joins
        // what its slot's first piece joins, up the rig)
        for (int j = 0; j < i && s.joins < 0; j++)
        {
            s.joins = k.slot[j].on && k.slot[j].boneIndex == s.boneIndex && k.slot[j].owner != s.owner ? j : -1;
        }
        for (int b = rig.bones[s.boneIndex].parent, guard = 0; s.joins < 0 && b >= 0 && guard < ragdoll::maxBones;
             b = rig.bones[b].parent, guard++)
        {
            float best = 1e9f;
            for (int j = 0; j < k.numParts; j++)
            {
                const Slot& o = k.slot[j];
                // (a limb's piece: the lower slot when about as near, the cuirass before the rottweiler's collar; the
                // others the nearest, his chanfron the collar)
                const float tie = s.owner >= agarmor::PauldronL && s.owner <= agarmor::ThighR ? joinsTie : 0.f;
                const float d   = o.on && o.boneIndex == b ? apart(s, o) : 1e9f;
                s.joins         = d < best - tie ? j : s.joins;
                best            = d < best - tie ? d : best;
            }
        }
    }
    // (a right limb's piece as the left's, mirrored: the same middle piece, or its own side's limb piece)
    for (int i = agarmor::PauldronR; i <= agarmor::ThighR; i += 2)
    {
        const int  left     = k.slot[i - 1].joins;
        const bool limb     = left >= agarmor::PauldronL && left <= agarmor::ThighR;
        const int  mirrored = limb ? left + 1 : left;
        k.slot[i].joins     = k.slot[i].on && k.slot[i - 1].on && mirrored >= 0 && k.slot[mirrored].on
                                  ? mirrored
                                  : k.slot[i].joins;
    }
}

// A junction's edge on one piece: in each column round the line from `from` along `dir`, the piece's outermost vertex
// near its end facing the other piece (`last`: its furthest along `dir`, else its nearest), tucked in under its plates.
void rimOf(const Slot&      s,
           const glm::vec3& from,
           const glm::vec3& dir,
           const glm::vec3& e1,
           const glm::vec3& e2,
           bool             last,
           glm::vec3*       rim,
           bool*            found)
{
    float lo = 1e9f, hi = -1e9f;
    for (const glm::vec3& v : s.tris)
    {
        const float t = glm::dot(restOf(s, v) - from, dir);
        lo            = za::min(lo, t);
        hi            = za::max(hi, t);
    }
    const float band = za::max((hi - lo) * rimBand, 0.5f);
    float       reach[junctionCols];
    for (int c = 0; c < junctionCols; c++)
    {
        found[c] = false;
        reach[c] = -1.f;
    }
    for (const glm::vec3& v : s.tris)
    {
        const glm::vec3 p = restOf(s, v);
        const float     t = glm::dot(p - from, dir);
        if (last ? t < hi - band : t > lo + band)
        {
            continue;
        }
        const glm::vec3 r   = p - from - dir * t;
        const float     ang = za::atan2(glm::dot(r, e2), glm::dot(r, e1)) + geom::pi;
        const int       c   = za::clamp(static_cast<int>(ang / (2.f * geom::pi) * static_cast<float>(junctionCols)),
                                        0,
                                        junctionCols - 1);
        const float     len = glm::length(r);
        if (len > reach[c])
        {
            reach[c]           = len;
            found[c]           = true;
            const glm::vec3 in = len > 1e-4f ? r / len : glm::vec3{0.f};
            rim[c]             = p - in * za::min(rimTuckIn, len * 0.5f) - dir * (last ? rimTuckBack : -rimTuckBack);
        }
    }
}

// armour.txt's `fill`: a junction end's columns with no edge on its piece (open strips where plates meet at the flanks) laid
// round the line at their found neighbours' reach and place along it (lerped round between the nearest found either way).
void fillRim(const glm::vec3& from, const glm::vec3& dir, const glm::vec3& e1, const glm::vec3& e2, glm::vec3* rim, bool* found)
{
    float along[junctionCols]{}, reach[junctionCols]{};
    int   any = 0;
    for (int c = 0; c < junctionCols; c++)
    {
        along[c] = found[c] ? glm::dot(rim[c] - from, dir) : 0.f;
        reach[c] = found[c] ? glm::length(rim[c] - from - dir * along[c]) : 0.f;
        any += found[c] ? 1 : 0;
    }
    if (any == 0 || any == junctionCols)
    {
        return;
    }
    bool filled[junctionCols]{};
    for (int c = 0; c < junctionCols; c++)
    {
        if (found[c])
        {
            continue;
        }
        int back = 1, ahead = 1;
        while (!found[(c - back + junctionCols) % junctionCols])
        {
            back++;
        }
        while (!found[(c + ahead) % junctionCols])
        {
            ahead++;
        }
        const int   b = (c - back + junctionCols) % junctionCols, f = (c + ahead) % junctionCols;
        const float w   = static_cast<float>(back) / static_cast<float>(back + ahead);
        const float ang = (static_cast<float>(c) + 0.5f) / static_cast<float>(junctionCols) * 2.f * geom::pi - geom::pi;
        const float r = reach[b] + (reach[f] - reach[b]) * w, t = along[b] + (along[f] - along[b]) * w;
        rim[c]    = from + dir * t + (e1 * za::cos(ang) + e2 * za::sin(ang)) * r;
        filled[c] = true;
    }
    for (int c = 0; c < junctionCols; c++)
    {
        found[c] = found[c] || filled[c];
    }
}

// armour.txt's sleeve on a junction's ends (archive/ROUND26.md, "ogresleeves"), the rest pose: each end's ring sized
// round its middle (start_radius: the child's, end_radius: the joined piece's), the joined end's turned round the line
// between them (twist), each moved (start_offset, end_offset: the model's axes; the leather's end rides its piece).
// Nothing set: nothing touched.
void sleeveEnds(const Override& o, const glm::vec3& dir, glm::vec3* rimA, glm::vec3& midA, glm::vec3* rimB, glm::vec3& midB)
{
    using namespace armourdata;
    for (int e = 0; e < 2; e++)
    {
        glm::vec3* rim    = e == 0 ? rimA : rimB;
        glm::vec3& mid    = e == 0 ? midA : midB;
        const int  radius = e == 0 ? StartRadius : EndRadius, offset = e == 0 ? StartOffsetX : EndOffsetX;
        if (has(o, radius))
        {
            const float k = za::clamp(o.v[radius], 0.1f, 4.f);
            for (int c = 0; c < junctionCols; c++)
            {
                rim[c] = mid + (rim[c] - mid) * k;
            }
        }
        if (e == 1 && has(o, Twist))
        {
            const float turn = o.v[Twist] * geom::pi / 180.f, cs = za::cos(turn), sn = za::sin(turn);
            for (int c = 0; c < junctionCols; c++)
            {
                const glm::vec3 d = rim[c] - mid;
                rim[c]            = mid + d * cs + glm::cross(dir, d) * sn + dir * glm::dot(dir, d) * (1.f - cs);
            }
        }
        if (has(o, offset) || has(o, offset + 1) || has(o, offset + 2))
        {
            const glm::vec3 move{o.v[offset], o.v[offset + 1], o.v[offset + 2]};
            for (int c = 0; c < junctionCols; c++)
            {
                rim[c] += move;
            }
            mid += move;
        }
    }
}

// The junctions in the rest pose (each piece worn's to the piece it joins, both tweaked), their leather's vertices.
void buildJunctions(BeastarmourKind& k)
{
    k.numJunctions = 0;
    k.lp.clear();
    k.ln.clear();
    k.lw.clear();
    k.lu.clear();
    k.lv.clear();
    k.lj.clear();
    k.lidx.clear();
    for (int i = 0; i < k.numParts; i++)
    {
        const Slot& s = k.slot[i];
        if (!s.on || s.joins < 0 || !k.slot[s.joins].on || s.tris.empty() || k.slot[s.joins].tris.empty() ||
            (has(s.jt, armourdata::Leather) && s.jt.v[armourdata::Leather] < 0.5f))
        {
            continue;
        }
        const Slot&     q = k.slot[s.joins];
        const glm::vec3 a = restOf(s, glm::vec3{0.f}), b = restOf(q, glm::vec3{0.f});
        const glm::vec3 dir = geom::safeNormalize(b - a, glm::vec3{1.f, 0.f, 0.f}, 1e-4f);
        const glm::vec3 ref = za::abs(dir.z) > 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 0.f, 1.f};
        const glm::vec3 e1 = glm::normalize(ref - dir * glm::dot(ref, dir)), e2 = glm::cross(dir, e1);
        glm::vec3       rimA[junctionCols], rimB[junctionCols];
        bool            inA[junctionCols], inB[junctionCols], col[junctionCols];
        // (armour.txt's sleeve (archive/ROUND26.md, "ogresleeves"): each end on its piece's edge facing the other, or its far edge)
        const Override& o  = s.jt;
        const auto      on = [&o](int f) { return has(o, f) && o.v[f] > 0.5f; };
        rimOf(s, a, dir, e1, e2, !on(armourdata::StartEdge), rimA, inA);
        rimOf(q, a, dir, e1, e2, on(armourdata::EndEdge), rimB, inB);
        int edges[2]{};
        for (int c = 0; c < junctionCols; c++)
        {
            edges[0] += inA[c] ? 1 : 0;
            edges[1] += inB[c] ? 1 : 0;
        }
        if (on(armourdata::Fill))
        {
            fillRim(a, dir, e1, e2, rimA, inA);
            fillRim(a, dir, e1, e2, rimB, inB);
        }
        int       cols = 0;
        glm::vec3 midA{0.f}, midB{0.f};
        for (int c = 0; c < junctionCols; c++)
        {
            col[c] = inA[c] && inB[c];
            cols += col[c] ? 1 : 0;
            midA += col[c] ? rimA[c] : glm::vec3{0.f};
            midB += col[c] ? rimB[c] : glm::vec3{0.f};
        }
        if (cols < 2)
        {
            continue;
        }
        midA /= static_cast<float>(cols);
        midB /= static_cast<float>(cols);
        // (a column with no edge on one of them: none, its neighbours' cells not drawn)
        for (int c = 0; c < junctionCols; c++)
        {
            rimA[c] = col[c] ? rimA[c] : midA;
            rimB[c] = col[c] ? rimB[c] : midB;
        }
        sleeveEnds(o, dir, rimA, midA, rimB, midB);
        const int folds = za::clamp(static_cast<int>(
                                        (has(o, armourdata::Folds) ? o.v[armourdata::Folds] : vr_agarmor_folds.value) + 0.5f),
                                    0,
                                    4);
        const float depth  = has(o, armourdata::FoldDepth) ? o.v[armourdata::FoldDepth] : vr_agarmor_fold_depth.value;
        const float taperA = has(o, armourdata::TaperStart) ? za::clamp(o.v[armourdata::TaperStart], 0.2f, 3.f) : 1.f;
        const float taperB = has(o, armourdata::TaperEnd) ? za::clamp(o.v[armourdata::TaperEnd], 0.2f, 3.f) : 1.f;
        const float thick  = has(o, armourdata::Standoff) ? o.v[armourdata::Standoff] : 0.f;
        const float sag    = has(o, armourdata::Sag) ? o.v[armourdata::Sag] : 0.f;
        const bool  bulged = has(o, armourdata::BulgeX) || has(o, armourdata::BulgeY) || has(o, armourdata::BulgeZ);
        const glm::vec3 bulge{o.v[armourdata::BulgeX], o.v[armourdata::BulgeY], o.v[armourdata::BulgeZ]};
        // (segments: its rings less one; else 2 x folds + 1, 5-9)
        const float segments = has(o, armourdata::Segments) ? o.v[armourdata::Segments] : 0.f;
        const int   rings    = segments >= 0.5f ? za::clamp(static_cast<int>(segments + 0.5f) + 1, 2, 9)
                                                : za::clamp(2 * folds + 1, 5, 9);
        Junction&   jn       = k.junction[k.numJunctions];
        jn                   = Junction{};
        jn.child             = i;
        jn.parent            = s.joins;
        jn.first             = static_cast<int>(k.lp.size());
        jn.numVerts          = rings * (junctionCols + 1);
        jn.firstIndex        = static_cast<int>(k.lidx.size());
        jn.endMid[0]         = midA;
        jn.endMid[1]         = midB;
        jn.cols              = cols;
        jn.edges[0]          = edges[0];
        jn.edges[1]          = edges[1];
        jn.along             = glm::dot(midB - midA, dir);
        for (int r = 0; r < rings; r++)
        {
            const float     t     = static_cast<float>(r) / static_cast<float>(rings - 1);
            const float     env   = za::clamp(za::min(t, 1.f - t) / junctionEnvelope, 0.f, 1.f);
            const float     width = 1.f + env * (taperA + (taperB - taperA) * t - 1.f);
            const glm::vec3 mid   = midA + (midB - midA) * t;
            for (int c = 0; c <= junctionCols; c++)
            {
                const int       cc  = c % junctionCols;
                glm::vec3       p   = rimA[cc] + (rimB[cc] - rimA[cc]) * t;
                const glm::vec3 r0  = p - mid;
                const glm::vec3 out = geom::safeNormalize(r0 - dir * glm::dot(r0, dir), e1, 1e-4f);
                p                   = mid + r0 * width + out * env * (thick + (folds > 0 && r % 2 == 1 ? depth : 0.f));
                p.z -= sag * 4.f * t * (1.f - t);
                if (bulged)
                {
                    p += bulge * (4.f * t * (1.f - t));
                }
                k.lp.pushBack(p);
                k.ln.pushBack(out);
                k.lw.pushBack(t * t * (3.f - 2.f * t));
                k.lj.pushBack(static_cast<za::U8>(k.numJunctions));
                k.lu.pushBack(static_cast<float>(c) / static_cast<float>(junctionCols));
                k.lv.pushBack(folds > 0 ? t * static_cast<float>(folds) * 0.25f : 1.f - za::abs(2.f * t - 1.f));
            }
        }
        for (int r = 0; r + 1 < rings; r++)
        {
            for (int c = 0; c < junctionCols; c++)
            {
                if (!col[c] || !col[(c + 1) % junctionCols])
                {
                    continue;
                }
                const int v0 = jn.first + r * (junctionCols + 1) + c, v1 = v0 + 1, v2 = v0 + junctionCols + 1, v3 = v2 + 1;
                for (const int x : {v0, v1, v3, v0, v3, v2})
                {
                    k.lidx.pushBack(static_cast<unsigned short>(x));
                }
            }
        }
        jn.numIndexes = static_cast<int>(k.lidx.size()) - jn.firstIndex;
        // Each end's fit to the skin (its piece broken off): its ring shrunk round its middle to the skin's distance from it.
        for (int e = 0; e < 2; e++)
        {
            const glm::vec3* rim = e == 0 ? rimA : rimB;
            float            gap = 0.f, radius = 0.f;
            for (int c = 0; c < junctionCols; c++)
            {
                float nearest = 1e9f;
                for (za::SizeT v = 0; col[c] && v < k.body.size(); v++)
                {
                    nearest = za::min(nearest, glm::distance(k.body[v], rim[c]));
                }
                gap += col[c] ? nearest : 0.f;
                radius += col[c] ? glm::distance(rim[c], jn.endMid[e]) : 0.f;
            }
            gap /= static_cast<float>(cols);
            radius /= static_cast<float>(cols);
            jn.radius[e]  = radius;
            jn.skinFit[e] = radius > 1e-3f ? za::clamp(1.f - za::max(gap - skinFitGap, 0.f) / radius, skinFitLeast, 1.f)
                                           : 1.f;
        }
        k.numJunctions++;
    }
}

// The models made from these tweaks given back (made again when next drawn).
void forget(BeastarmourKind& k)
{
    for (Slot& s : k.slot)
    {
        if (s.drawnModel && strings::endsWith(s.drawnModel->name, tweakSuffix) && Cache_Check(&s.drawnModel->cache))
        {
            Cache_Free(&s.drawnModel->cache, false);
        }
        s.drawnModel = nullptr;
    }
    if (k.leather && !ZA_STRCMP(k.leather->name, k.leatherName) && Cache_Check(&k.leather->cache))
    {
        Cache_Free(&k.leather->cache, false);
    }
    k.leather = nullptr;
}

// armour.txt's tweaks for the kind taken again when they changed: each piece's, its shape (its triangles, its model),
// its junction's; the junctions made again.
void refresh(BeastarmourKind& k)
{
    if (!k.ok || k.gen == armourdata::generation())
    {
        return;
    }
    k.gen             = armourdata::generation();
    const za::U32 sig = armourdata::beastSignature(k.model);
    if (sig == k.sig)
    {
        return;
    }
    k.sig = sig;
    for (int i = 0; i < numSlots; i++)
    {
        Slot& s = k.slot[i];
        (void)armourdata::resolveBeast(k.model, i, false, s.tw);
        (void)armourdata::resolveBeast(k.model, i, true, s.jt);
        s.shaped = shapedBy(s.tw);
        shapeTris(s);
    }
    for (int i = numSlots; i < k.numParts; i++)
    {
        // (a part: its slot's tweaks, moved, turned and shaped as the piece is; or its own part's: the scrag's tail,
        // the ogre's shins by side)
        Slot& s  = k.slot[i];
        s.tw     = k.slot[s.owner].tw;
        s.jt     = k.slot[s.owner].jt;
        s.shaped = k.slot[s.owner].shaped;
        if (s.tweakPart >= 0)
        {
            const int side = (s.owner - agarmor::PauldronL) % 2 == 0 ? armourdata::SideLeft : armourdata::SideRight;
            (void)armourdata::resolveBeastPart(k.model, s.tweakPart, side, false, s.tw);
            (void)armourdata::resolveBeastPart(k.model, s.tweakPart, side, true, s.jt);
            s.shaped = shapedBy(s.tw);
        }
        shapeTris(s);
    }
    forget(k);
    buildJunctions(k);
}

// The monster's rig and rest pose: each piece's bone and the vertices it is fitted by, each piece model's triangles,
// the junctions.
bool resolve(BeastarmourKind& k)
{
    if (k.resolved)
    {
        refresh(k);
        return k.ok;
    }
    k.resolved              = true;
    qmodel_t*           m   = Mod_ForName(k.model, false);
    const ragdoll::Rig* rig = m && m->type == mod_alias ? ragdoll::derivedRigFor(m) : nullptr;
    const auto*         hdr = rig ? static_cast<const aliashdr_t*>(Mod_Extradata(m)) : nullptr;
    if (!hdr || hdr->numverts <= 0 || rig->numVerts != hdr->numverts)
    {
        Con_DPrintf("beastarmour: %s: no rig\n", k.model);
        return false;
    }
    mdldequant::prepare(m);
    const int             nm = hdr->numverts;
    za::Vector<glm::vec3> rest(static_cast<za::SizeT>(nm), glm::vec3{0.f});
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    for (int v = 0; v < hdr->numverts_vbo; v++)
    {
        float       xyz[3];
        signed char nrm[3];
        mdldequant::restVertex(hdr, v, xyz, nrm);
        rest[static_cast<za::SizeT>(za::clamp(static_cast<int>(desc[v].vertindex), 0, nm - 1))] = geom::vec(xyz);
    }
    k.body = rest;
    // A piece without its bone or its vertices: not made, its bit cleared
    const auto off = [&k](Slot& s)
    {
        s.on = false;
        k.mask &= &s - k.slot < numSlots || s.bit != s.owner ? ~(1 << bitOf(s)) : ~0;
    };
    for (Slot& s : k.slot)
    {
        if (!s.on)
        {
            continue;
        }
        for (int b = 0; b < rig->numBones; b++)
        {
            s.boneIndex = !ZA_STRCMP(rig->bones[b].name, s.bone) ? b : s.boneIndex;
        }
        if (s.boneIndex < 0)
        {
            Con_Printf("beastarmour: %s: no bone \"%s\"\n", k.model, s.bone);
            off(s);
            continue;
        }
        s.along = geom::safeNormalize(rig->bones[s.boneIndex].end - rig->bones[s.boneIndex].pivot,
                                      glm::vec3{1.f, 0.f, 0.f},
                                      1e-4f);
        // The bone's vertices spread over it: the one nearest the piece's middle first, then each the farthest from those.
        za::Vector<int> mine;
        const glm::vec3 pivot = rig->bones[s.boneIndex].pivot, span = rig->bones[s.boneIndex].end - pivot;
        const float     spanSq = za::max(glm::dot(span, span), 1e-6f);
        for (int v = 0; v < nm; v++)
        {
            const float t = glm::dot(rest[static_cast<za::SizeT>(v)] - pivot, span) / spanSq;
            if (rig->vertBone[static_cast<za::SizeT>(v)] == s.boneIndex && t >= s.anchorLo && t <= s.anchorHi)
            {
                mine.pushBack(v);
            }
        }
        if (mine.size() < 3)
        {
            off(s);
            continue;
        }
        int   first = mine[0];
        float best  = 1e9f;
        for (const int v : mine)
        {
            const float d = glm::distance(rest[static_cast<za::SizeT>(v)], s.centre);
            first         = d < best ? v : first;
            best          = d < best ? d : best;
        }
        s.numAnchors             = 0;
        s.anchor[s.numAnchors++] = first;
        while (s.numAnchors < maxAnchors && s.numAnchors < static_cast<int>(mine.size()))
        {
            int   far  = -1;
            float farD = -1.f;
            for (const int v : mine)
            {
                float d = 1e9f;
                for (int i = 0; i < s.numAnchors; i++)
                {
                    d = za::min(d,
                                glm::distance(rest[static_cast<za::SizeT>(v)], rest[static_cast<za::SizeT>(s.anchor[i])]));
                }
                far  = d > farD ? v : far;
                farD = d > farD ? d : farD;
            }
            if (far < 0 || farD < 0.25f)
            {
                break;
            }
            s.anchor[s.numAnchors++] = far;
        }
        for (int i = 0; i < s.numAnchors; i++)
        {
            s.rest[i] = rest[static_cast<za::SizeT>(s.anchor[i])];
        }
        readPiece(s);
        shapeTris(s);
    }
    joinsOf(k, *rig);
    k.ok = true;
    refresh(k);
    return true;
}

// Piece `s` at its rest place on a body standing at `origin` turned `angles`, at size `k` (no pose to fit it to).
void restPlaced(const Slot& s, const glm::vec3& origin, const float* angles, float k, Placed& out)
{
    const glm::mat3 turn = agarmor::detail::tweakTurn(s.tw.v[armourdata::Pitch],
                                                      s.tw.v[armourdata::Yaw],
                                                      s.tw.v[armourdata::Roll]);
    const glm::vec3 mid  = restOf(s, glm::vec3{0.f});
    const glm::mat3 axes = held::axesFromAngles(angles, false);
    out.axes             = axes * turn;
    out.origin           = origin + axes * (mid * k);
    out.scale            = k;
    out.restRot          = axes * k;
    out.restT            = origin;
}

// Piece `s` fitted rigidly to its anchors posed at `posed` (world), the body's size `k`.
void fitPlaced(const Slot& s, const glm::vec3* posed, float k, Placed& out)
{
    const glm::mat3 turn = agarmor::detail::tweakTurn(s.tw.v[armourdata::Pitch],
                                                      s.tw.v[armourdata::Yaw],
                                                      s.tw.v[armourdata::Roll]);
    const glm::vec3 mid  = restOf(s, glm::vec3{0.f});
    glm::vec3       scaled[maxAnchors];
    for (int i = 0; i < s.numAnchors; i++)
    {
        scaled[i] = s.rest[i] * k;
    }
    const rigpose::Rigid r   = rigpose::fitRigid(scaled, posed, s.numAnchors);
    const glm::mat3      rot = glm::mat3_cast(r.rot);
    out.axes                 = rot * turn;
    out.origin               = rigpose::apply(r, mid * k);
    out.scale                = k;
    out.restRot              = rot * k;
    out.restT                = out.origin - out.restRot * mid;
}


// (FNV-1a over the junctions' leather as made: its vertices, normals, weights and triangles)
[[nodiscard]] za::U32 hashLeather(const BeastarmourKind& k)
{
    za::U32    h   = 2166136261u;
    const auto mix = [&h](const void* p, za::SizeT n)
    {
        const auto* b = static_cast<const unsigned char*>(p);
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ b[i]) * 16777619u;
        }
    };
    for (za::SizeT i = 0; i < k.lp.size(); i++)
    {
        mix(&k.lp[i], sizeof(glm::vec3));
        mix(&k.ln[i], sizeof(glm::vec3));
        mix(&k.lw[i], sizeof(float));
    }
    for (za::SizeT i = 0; i < k.lidx.size(); i++)
    {
        mix(&k.lidx[i], sizeof(unsigned short));
    }
    return h;
}


const char* debrisModel(BeastarmourKind& k, int code)
{
    const Slot* s = code < 0 ? nullptr : entryOf(k, code % entryStride, code / entryStride);
    if (!s)
        return "";
    resolve(k);
    return s->drawnName();
}
} // namespace layout

bool kindNamed(const char* model)
{
    return kindOf(model) != nullptr;
}
int partPieces(int i, int part, int side)
{
    if (i < 0 || i >= kindCount())
    {
        return 0;
    }
    BeastarmourKind& k    = catalogue()[static_cast<za::SizeT>(i)];
    int              bits = 0;
    if (!resolve(k))
        return 0;
    for (int s = 0; s < k.numParts; s++)
    {
        const bool left   = (k.slot[s].owner - agarmor::PauldronL) % 2 == 0;
        const bool sideOk = !armourdata::limbPart(part) || side == armourdata::SideBoth ||
                            (side == armourdata::SideLeft) == left;
        bits |= k.slot[s].on && sideOk && isPart(k, s, part) ? 1 << k.slot[s].owner : 0;
    }
    return bits;
}

int kindCount()
{
    return static_cast<int>(catalogue().size());
}

const char* kindModel(int i)
{
    return i >= 0 && i < kindCount() ? catalogue()[static_cast<za::SizeT>(i)].model : "";
}

int kindIndex(const char* model)
{
    const BeastarmourKind* k = kindOf(model);
    return k ? static_cast<int>(k - catalogue().data()) : -1;
}

int kindSlots(int i)
{
    if (i < 0 || i >= kindCount())
    {
        return 0;
    }
    BeastarmourKind& k = catalogue()[static_cast<za::SizeT>(i)];
    return resolve(k) ? k.mask : 0;
}

int joins(int i, int slot)
{
    // (a part past the slots too: the ogre's shins, the scrag's tail)
    if (i < 0 || i >= kindCount() || slot < 0 || slot >= maxParts)
    {
        return -1;
    }
    BeastarmourKind& k = catalogue()[static_cast<za::SizeT>(i)];
    return resolve(k) && slot < k.numParts && k.slot[slot].on ? k.slot[slot].joins : -1;
}

bool junctionMade(int i, int slot)
{
    if (i < 0 || i >= kindCount())
    {
        return false;
    }
    BeastarmourKind& k = catalogue()[static_cast<za::SizeT>(i)];
    if (!resolve(k))
        return false;
    for (int j = 0; j < k.numJunctions; j++)
    {
        if (k.junction[j].child == slot)
        {
            return true;
        }
    }
    return false;
}

const char* boneOf(int i, int slot)
{
    return i >= 0 && i < kindCount() && slot >= 0 && slot < numSlots
               ? catalogue()[static_cast<za::SizeT>(i)].slot[slot].bone
               : "";
}

const char* drawnModel(int i, int slot)
{
    return i >= 0 && i < kindCount() && slot >= 0 && slot < numSlots
               ? catalogue()[static_cast<za::SizeT>(i)].slot[slot].drawnName()
               : "";
}

bool pieceExtent(int i, int slot, float* lo, float* hi)
{
    if (i < 0 || i >= kindCount() || slot < 0 || slot >= numSlots)
    {
        return false;
    }
    BeastarmourKind& k = catalogue()[static_cast<za::SizeT>(i)];
    if (!resolve(k) || !k.slot[slot].on)
    {
        return false;
    }
    for (int c = 0; c < 3; c++)
    {
        lo[c] = k.slot[slot].lo[c];
        hi[c] = k.slot[slot].hi[c];
    }
    return true;
}

za::U32 leatherHash(int i)
{
    if (i < 0 || i >= kindCount())
    {
        return 0u;
    }
    BeastarmourKind& k = catalogue()[static_cast<za::SizeT>(i)];
    return resolve(k) ? hashLeather(k) : 0u;
}

} // namespace qvr::beastarmour
