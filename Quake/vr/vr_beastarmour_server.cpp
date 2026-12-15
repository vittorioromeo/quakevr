#include "vr_seat_observations.hpp"
#include "vr_beastarmour_layout.hpp"
#include "vr_beastarmour.hpp"
#include <stdio.h>
#include <stdlib.h>
#include "q_types.h"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_internal.hpp"
#include "vr_animsmooth.hpp"
#include "vr_api_render.h"
#include "vr_armourdata.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_hitmodel.hpp"
#include "vr_lines.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigpose.hpp"
#include "vr_strings.hpp"
#include "vr_testkit.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
namespace qvr::beastarmour
{

using namespace layout;
namespace
{
BeastarmourKind* serverKind(edict_t* ent)
{
    return ent && !ent->free && ent->v.model ? kindOf(PR_GetString(ent->v.model)) : nullptr;
}
BeastarmourKind* ready(edict_t* ent)
{
    BeastarmourKind* k = serverKind(ent);
    return k && resolve(*k) ? k : nullptr;
}

// Where piece `s` of `ent` is now: its bone's vertices as drawn, the rigid motion (and the body's scale) from their rest
// places, armour.txt's move and turn laid on in the rest pose; not drawn (no model to pose), its rest place where the
// entity stands. `lerp`: the body as the client draws it this frame (hitmodel::clientLerp), for the drawn pieces: they keep
// to the drawn body (the one source of its pose; archive/ROUND26.md, "doglerp"); none: the hit model's (shots, the server).
bool place(edict_t* ent, const Slot& s, Placed& out, const hitmodel::DrawnLerp* lerp = nullptr)
{
    if (!s.on || s.numAnchors < 3)
    {
        return false;
    }
    // The piece's size is the body's as drawn (its QC scale), never the frame's: the anchors' spread changes as the
    // animation bends the bone's flesh, and a size taken from it made the plates grow and shrink (his note 2026-11-27).
    const float k = za::clamp(hitmodel::drawnScale(ent), 0.05f, 20.f);
    glm::vec3   posed[maxAnchors];
    if (lerp ? !hitmodel::drawnVertexPoints(ent, *lerp, s.anchor, s.numAnchors, posed)
             : !hitmodel::drawnVertexPoints(ent, s.anchor, s.numAnchors, posed))
    {
        restPlaced(s, geom::vec(ent->v.origin), ent->v.angles, k, out);
        return true;
    }
    fitPlaced(s, posed, k, out);
    return true;
}
// The first of segment a..b's crossings of piece `s` placed `pl` (0..1), or a value over 1 for none.
float crossing(const Slot& s, const Placed& pl, const glm::vec3& a, const glm::vec3& b)
{
    const glm::mat3 inv = glm::transpose(pl.axes);
    const glm::vec3 la  = inv * (a - pl.origin) / pl.scale;
    const glm::vec3 lb  = inv * (b - pl.origin) / pl.scale;
    const glm::vec3 d   = lb - la;
    // (the box first: most shots miss most pieces)
    glm::vec3       t0   = (s.lo - glm::vec3{0.5f} - la) / d;
    glm::vec3       t1   = (s.hi + glm::vec3{0.5f} - la) / d;
    const glm::vec3 tmin = glm::min(t0, t1), tmax = glm::max(t0, t1);
    const float     enter = za::max(za::max(tmin.x, tmin.y), za::max(tmin.z, 0.f));
    const float     leave = za::min(za::min(tmax.x, tmax.y), za::min(tmax.z, 1.f));
    if (!(enter <= leave))
    {
        return 2.f;
    }
    float best = 2.f;
    for (za::SizeT i = 0; i + 2 < s.tris.size(); i += 3)
    {
        // (Moller-Trumbore, both sides)
        const glm::vec3 e1 = s.tris[i + 1] - s.tris[i], e2 = s.tris[i + 2] - s.tris[i];
        const glm::vec3 pv  = glm::cross(d, e2);
        const float     det = glm::dot(e1, pv);
        if (det > -1e-8f && det < 1e-8f)
        {
            continue;
        }
        const float     inv_det = 1.f / det;
        const glm::vec3 tv      = la - s.tris[i];
        const float     u       = glm::dot(tv, pv) * inv_det;
        if (u < 0.f || u > 1.f)
        {
            continue;
        }
        const glm::vec3 qv = glm::cross(tv, e1);
        const float     v  = glm::dot(d, qv) * inv_det;
        if (v < 0.f || u + v > 1.f)
        {
            continue;
        }
        const float t = glm::dot(e2, qv) * inv_det;
        best          = t >= 0.f && t <= 1.f && t < best ? t : best;
    }
    return best;
}

int junctionBones(edict_t*                   ent,
                  const BeastarmourKind&     k,
                  int                        pieces,
                  const glm::vec3&           base,
                  float*                     out,
                  const hitmodel::DrawnLerp* lerp = nullptr)
{
    return junctionBonesBy(k, pieces, base, out, [&](const Slot& s, Placed& pl) { return place(ent, s, pl, lerp); });
}

// A junction vertex posed by `bones` (as the skinned path blends them).
[[nodiscard]] glm::vec3 posedLeather(const BeastarmourKind& k, int v, const float* bones)
{
    const int        j = k.lj[static_cast<za::SizeT>(v)];
    const float      w = k.lw[static_cast<za::SizeT>(v)];
    const glm::vec3& p = k.lp[static_cast<za::SizeT>(v)];
    glm::vec3        out{0.f};
    for (int e = 0; e < 2; e++)
    {
        const float* m     = bones + (2 * j + e) * 12;
        const float  share = e == 0 ? 1.f - w : w;
        for (int row = 0; row < 3; row++)
        {
            out[row] += share * (m[row * 4 + 0] * p.x + m[row * 4 + 1] * p.y + m[row * 4 + 2] * p.z + m[row * 4 + 3]);
        }
    }
    return out;
}


} // namespace
bool wears(edict_t* ent)
{
    return serverKind(ent) != nullptr;
}

int slots(edict_t* ent)
{
    const BeastarmourKind* k = ready(ent);
    return k ? k->mask : 0;
}

int cuirassGroup(edict_t* ent)
{
    const BeastarmourKind* k = ready(ent);
    return k ? k->group & k->mask : 0;
}

const char* pieceModel(edict_t* ent, int code)
{
    // (the one it is drawn with: shaped by armour.txt, "<model>#tweak", made as it loads; the debris keeps the worn
    // size and shape: his note 2026-11-27, plates "bigger after they have been detached")
    BeastarmourKind* k = serverKind(ent);
    return k ? debrisModel(*k, code) : "";
}

int bitOwner(edict_t* ent, int bit)
{
    const BeastarmourKind* k = serverKind(ent);
    const Slot*            s = k ? entryOf(*k, bit, 0) : nullptr;
    return s ? s->owner : -1;
}

int bitSplit(edict_t* ent, int bit)
{
    const BeastarmourKind* k = serverKind(ent);
    return k ? splitOf(*k, bit) : 1;
}

int bitEntries(edict_t* ent, int bit)
{
    const BeastarmourKind* k = serverKind(ent);
    int                    n = 0;
    while (k && entryOf(*k, bit, n))
    {
        n++;
    }
    return n;
}

namespace
{
// shotPiece with the pieces placed on the client's drawn lerp (`lerp`; null: the server's, shotPiece's):
// vr_drawnhits_check's answer the drawn picture gives.
int shotPieceOn(edict_t* ent, const float* at, const float* dir, int mask, const hitmodel::DrawnLerp* lerp);
} // namespace

int shotPiece(edict_t* ent, const float* at, const float* dir, int mask)
{
    return shotPieceOn(ent, at, dir, mask, nullptr);
}

namespace
{
int shotPieceOn(edict_t* ent, const float* at, const float* dir, int mask, const hitmodel::DrawnLerp* lerp)
{
    const BeastarmourKind* k = ready(ent);
    const glm::vec3        d = geom::safeNormalize(geom::vec(dir), glm::vec3{0.f}, 1e-6f);
    if (!k)
    {
        return -2;
    }
    if (!(mask & k->mask) || glm::dot(d, d) < 0.5f)
    {
        return mask ? pieceAt(ent, at) : -1;
    }
    // The shot's line from well before the body to where it first crosses the skin: a piece on that stretch is what it
    // met first (one beyond is on the far side).
    const glm::vec3 p     = geom::vec(at);
    const glm::vec3 a     = p - d * shotBack;
    const glm::vec3 b     = p + d * (hitmodel::tolerance(hitmodel::Class::Guns) + shotOn);
    const float     skin  = hitmodel::skinCrossing(ent, a, b);
    const glm::vec3 end   = (skin >= 0.f ? a + (b - a) * skin : b) + d * shotPastSkin;
    int             found = -1;
    float           best  = 1.5f;
    for (int i = 0; i < k->numParts; i++)
    {
        Placed pl;
        if (!k->slot[i].on || !(mask & (1 << bitOf(k->slot[i]))) || !place(ent, k->slot[i], pl, lerp))
        {
            continue;
        }
        const float t = crossing(k->slot[i], pl, a, end);
        found         = t <= 1.f && t < best ? bitOf(k->slot[i]) : found;
        best          = t <= 1.f && t < best ? t : best;
    }
    return found;
}
} // namespace

int pieceAt(edict_t* ent, const float* at)
{
    const BeastarmourKind* k = ready(ent);
    if (!k)
    {
        return -2;
    }
    const glm::vec3 p     = geom::vec(at);
    int             found = -1;
    float           best  = 1e9f;
    for (int i = 0; i < k->numParts; i++)
    {
        Placed      pl;
        const Slot& s = k->slot[i];
        if (!s.on || !place(ent, s, pl))
        {
            continue;
        }
        // (the point's distance from the piece's box, in its own space)
        const glm::vec3 lp   = glm::transpose(pl.axes) * (p - pl.origin) / pl.scale;
        const glm::vec3 out  = glm::max(glm::max(s.lo - lp, lp - s.hi), glm::vec3{0.f});
        const float     dist = glm::length(out) * pl.scale;
        found                = dist <= pointReach && dist < best ? bitOf(s) : found;
        best                 = dist <= pointReach && dist < best ? dist : best;
    }
    return found;
}

za::U32 pieceBones(edict_t* ent, int slot)
{
    const BeastarmourKind* k     = ready(ent);
    za::U32                bones = 0u;
    for (int i = 0; k && slot >= 0 && slot < agarmor::NumMaskBits && i < k->numParts; i++)
    {
        const Slot& s = k->slot[i];
        bones |= s.on && bitOf(s) == slot && s.boneIndex >= 0 && s.boneIndex < 32
                     ? 1u << static_cast<unsigned>(s.boneIndex)
                     : 0u;
    }
    return bones;
}

void plateWhere(edict_t* ent, int code, int what, float* out)
{
    out[0] = out[1] = out[2] = 0.f;
    const BeastarmourKind* k = ready(ent);
    // (code: a worn-mask bit, + entryStride x n its nth piece: the scrag's tail's segments; QC's debris)
    const Slot* s = k && code >= 0 ? entryOf(*k, code % entryStride, code / entryStride) : nullptr;
    Placed      pl;
    if (!s || !place(ent, *s, pl))
    {
        return;
    }
    if (what == 1)
    {
        held::anglesFromAxes(pl.axes, out, false);
        return;
    }
    if (what == 8)
    {
        // (its size as drawn: its scale, its box's diagonal; the same whatever the frame)
        out[0] = pl.scale;
        out[1] = glm::length(s->hi - s->lo) * pl.scale;
        return;
    }
    glm::vec3 v = pl.origin;
    if (what == 5)
    {
        // (its outward way: from the body's middle through the piece)
        const glm::vec3 mid = (geom::vec(ent->v.absmin) + geom::vec(ent->v.absmax)) * 0.5f;
        v                   = geom::safeNormalize(pl.origin - mid, glm::vec3{0.f, 0.f, 1.f}, 1e-6f);
    }
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
}

namespace
{
// vr_drawnhits_check (archive/ROUND26.md "drawnhits"): each frame a watched beast is drawn, a shot at each drawn
// piece's middle (from outside, along the line from the body's middle through it) where the drawn picture shows that
// piece first on the line (the drawn pieces crossed in turn: another in front is "hidden", not counted), as the server
// takes it: the hit model's segment (the body it meets) and shotPiece (the piece it struck). Struck that piece,
// another, none, or missed the body. A shot whose skin crossing comes before the drawn piece (shotPiece's rule with the
// drawn pieces: the body shown over it) is not counted ("by the skin"). And how far the server's piece is from the
// drawn one (place without the client's lerp: pieceAt's, the debris' start).
struct HitCheck
{
    int    seat{};
    int    num{0};
    double lastTime{-1.0};
    int    frames{0}, shots{0}, own{0}, other{0}, none{0}, missed{0}, hidden{0}, skin{0};
    double offSum{0.};
    float  offMost{0.f};
    int    offCount{0};
};
HitCheck        hitCheck;             // seat-shared: vr_drawnhits_check's probe (a test)
constexpr float hitCheckReach = 64.f; // units: the shot from this far out, to as far in
// The share struck to pass: the drawn shape 98.5-100% a case, its roll 97.3% (the client's clock a fraction of a frame
// behind the server's; a lerp begun out of turn); the stored frames 85-96% (archive/ROUND26.md "drawnhits")
constexpr float hitCheckLeast = 0.965f;

void hitSample(edict_t* ent, const BeastarmourKind& k, const Slot& s, const Placed& drawn, int pieces, const hitmodel::DrawnLerp* lerp)
{
    HitCheck&       c      = hitCheck;
    const glm::vec3 centre = drawn.origin + drawn.axes * ((s.lo + s.hi) * 0.5f) * drawn.scale;
    Placed          served;
    if (place(ent, s, served))
    {
        const float off = glm::length(served.origin + served.axes * ((s.lo + s.hi) * 0.5f) * served.scale - centre);
        c.offSum += off;
        c.offMost = za::max(c.offMost, off);
        c.offCount++;
    }
    const glm::vec3 mid = (geom::vec(ent->v.absmin) + geom::vec(ent->v.absmax)) * 0.5f;
    const glm::vec3 out = geom::safeNormalize(centre - mid, glm::vec3{0.f, 0.f, 1.f}, 1e-6f);
    const glm::vec3 a = centre + out * hitCheckReach, b = centre - out * hitCheckReach;
    // The piece the drawn picture shows first on the line
    int   first = -1;
    float best  = 1.5f;
    for (int i = 0; i < k.numParts; i++)
    {
        Placed pl;
        if (!k.slot[i].on || !(pieces & (1 << bitOf(k.slot[i]))) || !place(ent, k.slot[i], pl, lerp))
        {
            continue;
        }
        const float t = crossing(k.slot[i], pl, a, b);
        first         = t <= 1.f && t < best ? bitOf(k.slot[i]) : first;
        best          = t <= 1.f && t < best ? t : best;
    }
    if (first != bitOf(s))
    {
        c.hidden++;
        return;
    }
    hitmodel::Hit h;
    if (!hitmodel::segment(ent, a, b, hitmodel::tolerance(hitmodel::Class::Guns), 1.f, hitmodel::Class::Guns, h))
    {
        c.shots++;
        c.missed++;
        return;
    }
    // (the skin before the piece on this line, the drawn pieces placed: the body shown first, no piece struck there)
    const glm::vec3 dir = -out;
    if (shotPieceOn(ent, &h.point[0], &dir[0], pieces, lerp) != bitOf(s))
    {
        c.skin++;
        return;
    }
    c.shots++;
    const int bit = shotPiece(ent, &h.point[0], &dir[0], pieces);
    c.own += bit == bitOf(s) ? 1 : 0;
    c.other += bit != bitOf(s) && bit >= 0 ? 1 : 0;
    c.none += bit < 0 ? 1 : 0;
}

void drawnHitsCheck_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_drawnhits_check <classname> | 0 [label]\n");
        return;
    }
    HitCheck& c = hitCheck;
    if (ZA_STRCMP(Cmd_Argv(1), "0") != 0)
    {
        c      = HitCheck{};
        c.seat = seatobs::commandSeat();
        if (!sv.active)
        {
            return;
        }
        const progs::ServerVm vm;
        for (int num = qcvm->num_edicts - 1; num > 0 && c.num == 0; num--)
        {
            edict_t* ent = EDICT_NUM(num);
            if (!ent->free && !ZA_STRCMP(PR_GetString(ent->v.classname), Cmd_Argv(1)))
            {
                c.num = num;
            }
        }
        Cvar_Set("vr_drawnhits_result", "-1");
        return;
    }
    const char* label  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "check";
    const float struck = c.shots ? static_cast<float>(c.own) / static_cast<float>(c.shots) : 0.f;
    const int   result = c.shots == 0 ? -1 : struck >= hitCheckLeast ? 1 : 0;
    Con_Printf(
        "drawnhits: %s: %d frames, %d shots at the drawn pieces' middles (%d more hidden by another, %d by the skin): %d "
        "struck that piece, %d another, %d none, %d missed the body; the server's piece off the drawn one: mean %.2f, most "
        "%.2f units (vr_hitmodel_drawn %g): %s\n",
        label,
        c.frames,
        c.shots,
        c.hidden,
        c.skin,
        c.own,
        c.other,
        c.none,
        c.missed,
        c.offCount ? c.offSum / c.offCount : 0.,
        static_cast<double>(c.offMost),
        static_cast<double>(vr_hitmodel_drawn.value),
        result == 1   ? "struck"
        : result == 0 ? "TOO FEW STRUCK"
                      : "no pieces drawn");
    Con_Printf("drawnhits struck: %s: %.1f%% (at least %.1f%%)\n",
               label,
               static_cast<double>(struck * 100.f),
               static_cast<double>(hitCheckLeast * 100.f));
    Cvar_Set("vr_drawnhits_result", va("%d", result));
    c      = HitCheck{};
    c.seat = seatobs::commandSeat();
}
} // namespace
bool partFrame(edict_t* ent, int pieces, glm::vec3& centre, glm::mat3& parent)
{
    const BeastarmourKind* k = ready(ent);
    for (int i = 0; k && i < k->numParts; i++)
    {
        const Slot& s = k->slot[i];
        Placed      pl;
        // (the studio's part's own piece: the scrag's back half or tail, not its slot's first piece)
        if (!s.on || !((pieces >> s.owner) & 1) || (selectedPart() >= 0 && !isPart(*k, i, selectedPart())) ||
            !place(ent, s, pl))
        {
            continue;
        }
        // (placed: axes = the rig's turn x the tweaks' turn, the size k; the offset moves it by turn x k)
        const glm::mat3 turn = agarmor::detail::tweakTurn(s.tw.v[armourdata::Pitch],
                                                          s.tw.v[armourdata::Yaw],
                                                          s.tw.v[armourdata::Roll]);
        centre               = pl.origin;
        parent               = pl.axes * glm::transpose(turn) * pl.scale;
        return true;
    }
    return false;
}

void outline(edict_t* ent, int pieces, bool sleeve)
{
    const BeastarmourKind* k = ready(ent);
    if (!k)
    {
        return;
    }
    const glm::vec4 col{0.2f, 1.f, 1.f, 1.f};
    for (int i = 0; i < k->numParts && !sleeve; i++)
    {
        Placed pl;
        if (!k->slot[i].on || !((pieces >> k->slot[i].owner) & 1) ||
            (selectedPart() >= 0 && !isPart(*k, i, selectedPart())) || !place(ent, k->slot[i], pl))
        {
            continue;
        }
        const Slot& s = k->slot[i];
        for (za::SizeT t = 0; t + 2 < s.tris.size(); t += 3)
        {
            glm::vec3 w[3];
            for (za::SizeT c = 0; c < 3; c++)
            {
                w[c] = pl.origin + pl.axes * (s.tris[t + c] * pl.scale);
            }
            lines::line(w[0], w[1], 0.06f, col, col);
            lines::line(w[1], w[2], 0.06f, col, col);
            lines::line(w[2], w[0], 0.06f, col, col);
        }
    }
    float bones[maxLeatherBones * 12];
    if (!sleeve || junctionBones(ent, *k, k->mask, glm::vec3{0.f}, bones) <= 0)
    {
        return;
    }
    for (int j = 0; j < k->numJunctions; j++)
    {
        const Junction& jn = k->junction[j];
        if (!((pieces >> k->slot[jn.child].owner) & 1) || (selectedPart() >= 0 && !isPart(*k, jn.child, selectedPart())))
        {
            continue;
        }
        for (int t = 0; t + 2 < jn.numIndexes; t += 3)
        {
            glm::vec3 w[3];
            for (int c = 0; c < 3; c++)
            {
                w[c] = posedLeather(*k, k->lidx[static_cast<za::SizeT>(jn.firstIndex + t + c)], bones);
            }
            lines::line(w[0], w[1], 0.06f, col, col);
            lines::line(w[1], w[2], 0.06f, col, col);
            lines::line(w[2], w[0], 0.06f, col, col);
        }
    }
}

JunctionCheck checkJunction(edict_t* ent, int slot, int pieces)
{
    JunctionCheck    out;
    BeastarmourKind* k = ready(ent);
    float            bones[maxLeatherBones * 12];
    if (!k || junctionBones(ent, *k, pieces, glm::vec3{0.f}, bones) <= 0)
    {
        return out;
    }
    for (int j = 0; j < k->numJunctions; j++)
    {
        const Junction& jn = k->junction[j];
        Placed          pl[2];
        if (jn.child != slot || !place(ent, k->slot[jn.child], pl[0]) || !place(ent, k->slot[jn.parent], pl[1]))
        {
            continue;
        }
        out.found      = true;
        const int ring = junctionCols + 1, rings = jn.numVerts / ring;
        glm::vec3 midSum{0.f};
        for (int v = 0; v < jn.numVerts; v++)
        {
            const int       r = v / ring;
            const glm::vec3 p = posedLeather(*k, jn.first + v, bones);
            if (r == 0 || r == rings - 1)
            {
                // (an end ring: where its piece's place carries its rest place, when worn)
                const int       e    = r == 0 ? 0 : 1;
                const bool      worn = ((pieces >> bitOf(k->slot[e == 0 ? jn.child : jn.parent])) & 1) != 0;
                const glm::vec3 want = pl[e].restRot * k->lp[static_cast<za::SizeT>(jn.first + v)] + pl[e].restT;
                out.endError         = worn ? za::max(out.endError, glm::distance(p, want)) : out.endError;
            }
            if (r == rings / 2)
            {
                midSum += p;
            }
            if (v % ring + 1 < ring && r + 1 < rings)
            {
                out.longestEdge = za::max(out.longestEdge, glm::distance(p, posedLeather(*k, jn.first + v + ring, bones)));
            }
        }
        const glm::vec3 mid = midSum / static_cast<float>(ring);
        for (int c = 0; c < 3; c++)
        {
            out.middle[c] = mid[c];
        }
        out.verts = jn.numVerts;
        out.cols  = jn.cols;
        for (int e = 0; e < 2; e++)
        {
            const int first = jn.first + (e == 0 ? 0 : (rings - 1) * ring);
            glm::vec3 m{0.f};
            for (int c = 0; c < junctionCols; c++)
            {
                m += posedLeather(*k, first + c, bones) / static_cast<float>(junctionCols);
            }
            float r = 0.f;
            for (int c = 0; c < junctionCols; c++)
            {
                r += glm::distance(posedLeather(*k, first + c, bones), m) / static_cast<float>(junctionCols);
            }
            // (its first corner off its middle: a column both pieces have, not one laid on the middle)
            glm::vec3 corner = m;
            for (int c = junctionCols - 1; c >= 0; c--)
            {
                const glm::vec3 p = posedLeather(*k, first + c, bones);
                corner            = glm::distance(p, m) > 1e-3f ? p : corner;
            }
            for (int c = 0; c < 3; c++)
            {
                out.end[e][c]       = m[c];
                out.endCorner[e][c] = corner[c];
            }
            out.endRadius[e] = r;
        }
    }
    return out;
}


namespace layout
{
struct Hosted
{
    edict_t* entity;
};
void visit(int num, void* context, void (*fn)(void*, const Hosted*))
{
    auto* ent = progs::edictAt(num);
    if (!ent)
    {
        fn(context, nullptr);
        return;
    }
    progs::ServerVm vm;
    const Hosted    body{ent};
    fn(context, &body);
}
BeastarmourKind* resolved(const Hosted& body)
{
    return ready(body.entity);
}
bool placeHosted(const Hosted& body, const Slot& slot, Placed& out, const hitmodel::DrawnLerp* lerp)
{
    return place(body.entity, slot, out, lerp);
}
bool beginSample(int seat, int num, double time)
{
    if (hitCheck.seat != seat || hitCheck.num != num || time == hitCheck.lastTime)
        return false;
    hitCheck.lastTime = time;
    ++hitCheck.frames;
    return true;
}
void sample(const Hosted& body, const BeastarmourKind& k, const Slot& s, const Placed& pl, int pieces, const hitmodel::DrawnLerp* lerp)
{
    hitSample(body.entity, k, s, pl, pieces, lerp);
}
void registerChecks()
{
    Cmd_AddCommand("vr_drawnhits_check", drawnHitsCheck_f);
}
} // namespace layout
} // namespace qvr::beastarmour
