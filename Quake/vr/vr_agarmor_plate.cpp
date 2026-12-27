#include "vr_agarmor_plate.hpp"
#include "vr_armourdata.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_worn.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom_closest.hpp"
#include "tunables/vr_tunables_elite.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdlib.h>

namespace qvr::agarmor::detail
{
[[nodiscard]] glm::mat3 frameFrom(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 x = geom::safeNormalize(b - a, glm::vec3{1.f, 0.f, 0.f}, 1e-6f);
    const glm::vec3 z = geom::safeNormalize(glm::cross(x, c - a), glm::vec3{0.f, 0.f, 1.f}, 1e-6f);
    return glm::mat3{x, glm::cross(z, x), z};
}

[[nodiscard]] PlateFrame frameOnBone(const Shell& s, int bone, PlateFrame pf);

[[nodiscard]] PlateFrame plateFrameMade(const Shell& s, int piece);

// A piece's frame: made once for its shell (each hit asks for all of them, each a walk over the body's vertices).
[[nodiscard]] PlateFrame plateFrameOf(const Shell& s, int piece)
{
    const PlateTube& tube = s.tubes[piece];
    if (!tube.frameKnown)
    {
        const PlateFrame pf = plateFrameMade(s, piece);
        tube.frameKnown     = true;
        tube.frameOk        = pf.ok;
        tube.frameBone      = pf.bone;
        tube.frameMid       = pf.mid;
        tube.frameRest      = pf.rest;
        for (int i = 0; i < 3; i++)
        {
            tube.frameAnchor[i] = pf.anchor[i];
        }
    }
    PlateFrame pf;
    pf.ok   = tube.frameOk;
    pf.bone = tube.frameBone;
    pf.mid  = tube.frameMid;
    pf.rest = tube.frameRest;
    for (int i = 0; i < 3; i++)
    {
        pf.anchor[i] = tube.frameAnchor[i];
    }
    return pf;
}

[[nodiscard]] PlateFrame plateFrameMade(const Shell& s, int piece)
{
    PlateFrame pf;
    int        n = 0;
    for (const Vert& v : s.verts)
    {
        pf.mid += v.piece == piece ? v.p : glm::vec3{0.f};
        n += v.piece == piece ? 1 : 0;
    }
    if (n == 0)
    {
        return pf;
    }
    pf.mid /= static_cast<float>(n);
    // The body's vertices under the piece: the bone(s) most of its vertices weigh on.
    W sum;
    for (const Vert& v : s.verts)
    {
        for (int i = 0; i < rig2::maxBones && v.piece == piece; i++)
        {
            sum.w[i] += v.w.w[i];
        }
    }
    // (its middle: of the plates on that bone, not what laps onto its neighbours: the cuirass's, down from the clavicles and the neck)
    // (a limb's: its own bone, whatever else its plates weigh on: a knight's sword arm, hardly on its upper arm)
    const int bone = s.tubes[piece].bone >= 0 ? s.tubes[piece].bone : heaviest(sum);
    glm::vec3 onBone{0.f};
    int       m = 0;
    for (const Vert& v : s.verts)
    {
        if (v.piece == piece && heaviest(v.w) == bone)
        {
            onBone += v.p;
            m++;
        }
    }
    pf.mid = m ? onBone / static_cast<float>(m) : pf.mid;
    if (piece == Cuirass && s.tubes[piece].grid.rows)
    {
        // (the cuirass's: half way up the spine and chest, round its axis there)
        const PlateTube& tube = s.tubes[piece];
        const glm::vec2  c    = at(tube.grid.axis, tube.grid.rows / 2);
        pf.mid                = tube.origin + tube.up * (tube.length * 0.5f) + tube.fwd * c.x + tube.left * c.y;
    }
    return frameOnBone(s, bone, pf);
}

// `pf` (its middle set) anchored on `bone`: three of the body's vertices weighing mostly on it, the one nearest the
// middle first, then the farthest from it, then the farthest from their line.
[[nodiscard]] PlateFrame frameOnBone(const Shell& s, int bone, PlateFrame pf)
{
    const Body& b   = s.body;
    const float cut = regionCut(b.w, 1u << static_cast<unsigned>(bone));
    pf.bone         = bone;
    int   a = -1, c = -1, d = -1;
    float best = 1e9f;
    for (int v = 0; v < count(b.p); v++)
    {
        const float dist = glm::length(at(b.p, v) - pf.mid);
        a                = at(b.w, v).w[bone] > cut && dist < best ? v : a;
        best             = at(b.w, v).w[bone] > cut && dist < best ? dist : best;
    }
    if (a < 0)
    {
        return pf;
    }
    best = -1.f;
    for (int v = 0; v < count(b.p); v++)
    {
        const float dist = glm::length(at(b.p, v) - at(b.p, a));
        c                = at(b.w, v).w[bone] > cut && dist > best ? v : c;
        best             = at(b.w, v).w[bone] > cut && dist > best ? dist : best;
    }
    best                 = -1.f;
    const glm::vec3 axis = geom::safeNormalize(at(b.p, c) - at(b.p, a), glm::vec3{1.f, 0.f, 0.f}, 1e-6f);
    for (int v = 0; v < count(b.p); v++)
    {
        const glm::vec3 q    = at(b.p, v) - at(b.p, a);
        const float     dist = glm::length(q - axis * glm::dot(q, axis));
        d                    = at(b.w, v).w[bone] > cut && dist > best ? v : d;
        best                 = at(b.w, v).w[bone] > cut && dist > best ? dist : best;
    }
    if (c < 0 || d < 0 || c == a || d == a || best < 0.5f)
    {
        return pf;
    }
    pf.anchor[0] = at(b.rep, a);
    pf.anchor[1] = at(b.rep, c);
    pf.anchor[2] = at(b.rep, d);
    pf.rest      = frameFrom(at(b.p, a), at(b.p, c), at(b.p, d));
    pf.ok        = true;
    return pf;
}

[[nodiscard]] const Shell* serverShell(const char* base)
{
    qmodel_t* src = base ? Mod_ForName(base, false) : nullptr;
    return src ? shellFor(src) : nullptr;
}

// ---- A broken plate in two halves (vr_agarmor_split; archive/ROUND24.md, "Broken armour splits in two") ----
// Its line across its length (its vertices' longest spread: two shorter halves) or down it (the second longest: two long
// halves, the cuirass's left and right), by its kind (vr_agarmor_split_<kind>). Each small plate (a tile, its rims, a hero
// plate's columns each) goes whole to one side, so the seam follows the plates' edges; the line zigzags (splitJag,
// splitTeeth) so the seam is jagged; a joint's leather (one big piece) is torn along its triangles. The halves as many
// triangles each (the line at their median), each its own model ("<model>#plate<piece>h<half>s<axis>", derivedFile).
constexpr float splitJag = 0.15f; // the zigzag's depth either side of the line: this share of the piece's size across it
constexpr float splitTeeth = 3.f;            // its teeth along the line
constexpr int   splitWhole = 2 * plateVerts; // a joined run of vertices at most this many goes whole to one side
constexpr float splitShortest = 0.6f; // cut across its length only if it is at least this long for its width (else down it)
constexpr float splitWeld = 1e-4f; // vertices this close are one place (a seam's copies: one plate)

[[nodiscard]] int splitAxisOf(int piece)
{
    const cvar_t& v = piece == Cuirass     ? vr_agarmor_split_cuirass
                      : piece <= PauldronR ? vr_agarmor_split_pauldron
                      : piece <= BracerR   ? vr_agarmor_split_bracer
                      : piece <= ThighR    ? vr_agarmor_split_thigh
                                           : vr_agarmor_split_shin;
    return v.value >= 0.5f ? 1 : 0;
}

struct SplitUnit
{
    float key{0.f};
    int   id{0}, tris{0};
};

int compareSplitUnits(const void* a, const void* b)
{
    const float ka = static_cast<const SplitUnit*>(a)->key, kb = static_cast<const SplitUnit*>(b)->key;
    return ka < kb ? -1 : ka > kb ? 1 : 0;
}

[[nodiscard]] int splitRoot(za::Vector<int>& parent, int i)
{
    while (at(parent, i) != i)
    {
        at(parent, i) = at(parent, at(parent, i));
        i             = at(parent, i);
    }
    return i;
}

// The covariance `m`'s strongest direction from `x` (power iteration).
[[nodiscard]] glm::vec3 splitPrincipal(const glm::mat3& m, glm::vec3 x)
{
    for (int i = 0; i < 48; i++)
    {
        x = geom::safeNormalize(m * x, x, 1e-12f);
    }
    return x;
}

// Piece `piece`'s triangles on half `half` (0, 1) of its split along `axis` (0 across its length, 1 down it): `out`
// each one's first index into s.tris; `mid` that half's middle (rest space: its triangles' corners averaged). False: it
// has fewer than two plates to share (no split).
[[nodiscard]] bool splitHalf(
    const Shell&     s,
    int              piece,
    int              axis,
    int              half,
    za::Vector<int>& out,
    glm::vec3&       mid,
    glm::vec3*       cutNormal,
    SplitInfo*       stats)
{
    out.clear();
    glm::vec3 c{0.f};
    int       n = 0;
    for (const Vert& v : s.verts)
    {
        c += v.piece == piece ? v.p : glm::vec3{0.f};
        n += v.piece == piece ? 1 : 0;
    }
    if (n < 6)
    {
        return false;
    }
    c /= static_cast<float>(n);
    glm::mat3 cov{0.f};
    for (const Vert& v : s.verts)
    {
        const glm::vec3 d = v.piece == piece ? v.p - c : glm::vec3{0.f};
        cov += glm::outerProduct(d, d);
    }
    const glm::vec3 e1    = splitPrincipal(cov, glm::normalize(glm::vec3{0.3f, 0.5f, 1.f}));
    const glm::mat3 rest2 = cov - glm::dot(e1, cov * e1) * glm::outerProduct(e1, e1);
    glm::vec3 e2 = splitPrincipal(rest2,
                                  geom::safeNormalize(glm::cross(e1, glm::vec3{0.3f, 1.f, 0.2f}), glm::vec3{0.f, 1.f, 0.f}));
    e2 = geom::safeNormalize(e2 - e1 * glm::dot(e2, e1), glm::vec3{0.f, 1.f, 0.f});
    // (its length: its tube's axis, its rings up it, where it has one; else its vertices' longest spread)
    const PlateTube& tube  = s.tubes[piece];
    const bool       tubed = tube.length > 0.f && glm::length(glm::cross(tube.up, tube.left)) > 0.5f;
    const glm::vec3 lengthWay = tubed ? glm::normalize(tube.up) : e1, acrossWay = tubed ? glm::normalize(tube.left) : e2;
    // (a piece shorter than it is wide (the player's bracers: the elbow's half alone) cut across would fall as two thin
    // rings: down its length instead)
    float lLo = 1e9f, lHi = -1e9f, wLo = 1e9f, wHi = -1e9f;
    for (const Vert& v : s.verts)
    {
        const bool on = v.piece == piece;
        lLo           = on ? za::min(lLo, glm::dot(v.p, lengthWay)) : lLo;
        lHi           = on ? za::max(lHi, glm::dot(v.p, lengthWay)) : lHi;
        wLo           = on ? za::min(wLo, glm::dot(v.p, acrossWay)) : wLo;
        wHi           = on ? za::max(wHi, glm::dot(v.p, acrossWay)) : wHi;
    }
    const int requestedAxis = axis;
    axis                    = lHi - lLo < splitShortest * (wHi - wLo) ? 1 : axis;
    const glm::vec3 nrm = axis ? acrossWay : lengthWay, along = axis ? lengthWay : acrossWay;
    if (cutNormal)
    {
        *cutNormal = nrm;
    }
    float nLo = 1e9f, nHi = -1e9f, aLo = 1e9f, aHi = -1e9f;
    for (const Vert& v : s.verts)
    {
        const bool on = v.piece == piece;
        nLo           = on ? za::min(nLo, glm::dot(v.p, nrm)) : nLo;
        nHi           = on ? za::max(nHi, glm::dot(v.p, nrm)) : nHi;
        aLo           = on ? za::min(aLo, glm::dot(v.p, along)) : aLo;
        aHi           = on ? za::max(aHi, glm::dot(v.p, along)) : aHi;
    }
    const float jag = splitJag * (nHi - nLo), period = za::max((aHi - aLo) / splitTeeth, 1e-3f);
    // Its plates: the runs of vertices its triangles join.
    const int       numVerts = count(s.verts);
    za::Vector<int> parent(s.verts.size(), 0);
    za::Vector<int> size(s.verts.size(), 0);
    for (int v = 0; v < numVerts; v++)
    {
        at(parent, v) = v;
    }
    for (int i = 0; i + 2 < count(s.tris); i += 3)
    {
        if (at(s.verts, at(s.tris, i)).piece != piece)
        {
            continue;
        }
        const int a                      = splitRoot(parent, at(s.tris, i));
        const int b                      = splitRoot(parent, at(s.tris, i + 1));
        const int d                      = splitRoot(parent, at(s.tris, i + 2));
        at(parent, b)                    = a;
        at(parent, splitRoot(parent, d)) = a;
    }
    // (and its copies in one place: a plate's face, bevels and rim are runs of their own, joined only at its seams'
    // copies (their own texture places); split apart they fell open, a rim or a bevel alone a long thin sliver)
    {
        const za::Vector<int> slab = slabsOf(s);
        za::Vector<SplitUnit> byX;
        for (int v = 0; v < numVerts; v++)
        {
            if (at(s.verts, v).piece == piece)
            {
                byX.pushBack(SplitUnit{at(s.verts, v).p.x, v, 0});
            }
        }
        qsort(byX.data(), byX.size(), sizeof(SplitUnit), compareSplitUnits);
        for (int i = 0; i < count(byX); i++)
        {
            for (int k = i + 1; k < count(byX) && at(byX, k).key - at(byX, i).key < splitWeld; k++)
            {
                const int u = at(byX, i).id, v = at(byX, k).id;
                if (at(slab, u) == at(slab, v) && glm::length(at(s.verts, u).p - at(s.verts, v).p) < splitWeld)
                {
                    at(parent, splitRoot(parent, v)) = splitRoot(parent, u);
                }
            }
        }
    }
    for (int v = 0; v < numVerts; v++)
    {
        at(size, splitRoot(parent, v)) += at(s.verts, v).piece == piece ? 1 : 0;
    }
    if (stats)
    {
        *stats = SplitInfo{};
        for (int v = 0; v < numVerts; v++)
        {
            const bool root = at(s.verts, v).piece == piece && splitRoot(parent, v) == v;
            stats->runs += root ? 1 : 0;
            stats->big += root && at(size, v) > splitWhole ? 1 : 0;
            stats->biggest = root ? za::max(stats->biggest, at(size, v)) : stats->biggest;
        }
    }
    // Each plate one unit (a big run: each of its triangles one), its key its middle's place across the zigzag line.
    za::Vector<int>       unitOf(s.verts.size(), -1);
    za::Vector<int>       triUnit;
    za::Vector<glm::vec3> unitSum;
    za::Vector<int>       unitTris;
    for (int i = 0; i + 2 < count(s.tris); i += 3)
    {
        if (at(s.verts, at(s.tris, i)).piece != piece)
        {
            continue;
        }
        const int r = splitRoot(parent, at(s.tris, i));
        int       u = at(size, r) <= splitWhole ? at(unitOf, r) : -1;
        if (u < 0)
        {
            u = count(unitSum);
            unitSum.pushBack(glm::vec3{0.f});
            unitTris.pushBack(0);
            at(unitOf, r) = at(size, r) <= splitWhole ? u : -1;
        }
        at(unitSum,
           u) += (at(s.verts, at(s.tris, i)).p + at(s.verts, at(s.tris, i + 1)).p + at(s.verts, at(s.tris, i + 2)).p) / 3.f;
        at(unitTris, u) += 1;
        triUnit.pushBack(u);
    }
    const int numUnits = count(unitSum);
    if (numUnits < 2)
    {
        return false;
    }
    za::Vector<SplitUnit> units(static_cast<za::SizeT>(numUnits), SplitUnit{});
    for (int u = 0; u < numUnits; u++)
    {
        const glm::vec3 m   = at(unitSum, u) / static_cast<float>(at(unitTris, u));
        const float     x   = glm::dot(m, along) / period;
        const float     zig = 1.f - 4.f * za::abs(x - ZA_MATH_FLOORF(x) - 0.5f); // (-1..1, a triangle wave)
        at(units, u)        = SplitUnit{glm::dot(m, nrm) - jag * zig, u, at(unitTris, u)};
    }
    qsort(units.data(), static_cast<za::SizeT>(numUnits), sizeof(SplitUnit), compareSplitUnits);
    // The first units up to half the triangles one side (at least one either side).
    za::Vector<int> sideOf(static_cast<za::SizeT>(numUnits), 1);
    const int       total = count(triUnit);
    int             sum   = 0;
    for (int k = 0; k < numUnits - 1 && (k == 0 || 2 * sum + at(units, k).tris <= total); k++)
    {
        at(sideOf, at(units, k).id) = 0;
        sum += at(units, k).tris;
    }
    glm::vec3 centres[2]{};
    int       vertices[2]{};
    for (int i = 0, k = 0; i + 2 < count(s.tris); i += 3)
    {
        if (at(s.verts, at(s.tris, i)).piece != piece)
            continue;
        const int side = at(sideOf, at(triUnit, k++));
        if (side == half)
            out.pushBack(i);
        centres[side] += at(s.verts, at(s.tris, i)).p + at(s.verts, at(s.tris, i + 1)).p +
                         at(s.verts, at(s.tris, i + 2)).p;
        vertices[side] += 3;
    }
    for (int h = 0; h < 2; ++h)
        tube.halves[h] = centres[h] / static_cast<float>(za::max(vertices[h], 1));
    tube.splitAxis = requestedAxis;
    tube.splitOk   = vertices[0] && vertices[1];
    mid            = tube.halves[half];
    return !out.empty();
}

} // namespace qvr::agarmor::detail
