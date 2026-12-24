#include "vr_agarmor_plate.hpp"
#include "vr_server.hpp"
#include "vr_playerhit.hpp"
#include "vr_units.hpp"
#include "vr_shared_world.hpp"
#include "vr_testkit.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_internal.hpp"
#include "cvar.h"
#include "vr_armourdata.hpp"
#include "vr_beastarmour.hpp"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_worn.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "vr_drawnpose.hpp"
#include "vr_edictindex.hpp"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "modelgen.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_alloccount.h"
#include "vr_held.hpp"
#include "vr_hitmodel.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_mdldequant.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include "vr_rigpose.hpp"
#include "vr_geom_closest.hpp"
#include "tunables/vr_tunables_elite.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"

#include "vr_armour_outline.hpp"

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

namespace qvr::agarmor
{

using namespace detail;

using geom::pi;
bool detail::giveHosted(int seat, int num, int type, int pieces)
{
    return giveFor(progs::loopbackPlayer(seat), num, type, pieces);
}

bool giveFor(edict_s* player, int num, int type, int pieces)
{
    if (!player)
        return false;
    // A live game's entity: its armour in QC (pools and all: vr_agarmor.qc VR_AgArmor_SetCmd), sent back as the server's.
    if (!sv.active || num <= svs.maxclients || num >= sv.qcvm.num_edicts)
    {
        return false;
    }
    bool done = false;
    {
        const progs::ServerVm vm;
        const func_t          fn = progs::findFunction("VR_AgArmor_SetCmd");
        if (fn && !EDICT_NUM(num)->free)
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(player);
            G_INT(OFS_PARM0)       = EDICT_TO_PROG(EDICT_NUM(num));
            G_FLOAT(OFS_PARM1)     = static_cast<float>(type);
            G_FLOAT(OFS_PARM2)     = static_cast<float>(pieces);
            PR_ExecuteProgram(fn);
            done = G_FLOAT(OFS_RETURN) != 0.f;
        }
    }
    return done;
}

namespace
{

struct Published
{
    za::Vector<za::U64> sent;
    za::Vector<int>     kept, visit;
};
seat::SharedWorld<Published, seat::Replication::Replicated> published{"armour masks"};
[[nodiscard]] za::U64                                       stateOf(edict_t* e, bool player)
{
    const progs::FieldOffsets& f = progs::fields();
    if (e->free || f.vr_ar_type < 0 || f.vr_ar_mask < 0)
    {
        return 0u;
    }
    // (the player's plates are a look alone: fields of their own, never what combat.qc reads for a wearer; a dead
    // player's body keeps his as he died -- QC VR_DeathDoll_Make, CopyToBodyQue -- its own, never his live ones)
    const bool ownPlates = f.vr_pp_type >= 0 && f.vr_pp_mask >= 0 && progs::fieldFloat(e, f.vr_pp_type) > 0.f;
    if (player || ownPlates)
    {
        return f.vr_pp_type < 0 || f.vr_pp_mask < 0
                   ? 0u
                   : packState(za::clamp(static_cast<int>(progs::fieldFloat(e, f.vr_pp_type)), 0, 3),
                               static_cast<int>(progs::fieldFloat(e, f.vr_pp_mask)) & allPieces,
                               0);
    }
    const int type = za::clamp(static_cast<int>(progs::fieldFloat(e, f.vr_ar_type)), 0, 3);
    const int mask = static_cast<int>(progs::fieldFloat(e, f.vr_ar_mask)) & allMaskBits;
    // (the two levels in two fields: .vr_ar_wear at two thirds or under, .vr_ar_wear2 at a third)
    const int w66 = f.vr_ar_wear >= 0 ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_wear)) & allMaskBits : 0;
    const int w33 = f.vr_ar_wear2 >= 0 ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_wear2)) & allMaskBits : 0;
    return packState(type, mask, w66 | w33 << NumMaskBits);
}

void writeState(sizebuf_t* msg, int num, za::U64 state)
{
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_ARMOR);
    MSG_WriteShort(msg, num);
    MSG_WriteByte(msg, stateType(state));
    MSG_WriteShort(msg, statePieces(state));
    MSG_WriteShort(msg, stateWear(state) & allMaskBits);
    MSG_WriteShort(msg, stateWear(state) >> NumMaskBits);
}

[[nodiscard]] const char* baseOf(edict_t* ent)
{
    const char* m = ent && !ent->free && ent->v.model ? PR_GetString(ent->v.model) : "";
    return knownWearer(m) ? m : nullptr;
}

} // namespace

void serverFrame()
{
    if (!sv.active || progs::fields().vr_ar_type < 0)
    {
        return;
    }
    QVR_PROFILE("armour sent");
    const int n               = sv.qcvm.num_edicts;
    auto& [sent, kept, visit] = published.get();
    if (count(sent) < n)
    {
        sent.resize(static_cast<za::SizeT>(n), 0u);
    }
    const auto check = [&](int i)
    {
        const za::U64 now = i < n ? stateOf(EDICT_NUM(i), i <= svs.maxclients) : 0u;
        if (now != at(sent, i) && sv.reliable_datagram.cursize + 16 < sv.reliable_datagram.maxsize)
        {
            writeState(&sv.reliable_datagram, i, now);
            at(sent, i) = now;
        }
        if (at(sent, i))
            kept.pushBack(i);
    };
    if (static_cast<int>(sv_perf_off.value) & 64)
    {
        kept.clear();
        for (int i = 1; i < count(sent); i++)
        {
            check(i);
        }
        return;
    }
    // (questopt5-3: only the entities whose state can be other than 0 or was not 0, in the same order: the players,
    // .vr_ar_type or .vr_pp_type not 0 (the edict index's; stateOf is 0 with both 0) and the ones last sent a state;
    // a walk of every edict was 0.15 ms a frame on the PC in ad_sepulcher)

    const auto& f        = progs::fields();
    const int   fields[] = {f.vr_ar_type, f.vr_pp_type};
    edictindex::nonzeroOrKept(svs.maxclients, fields, 2, kept, visit);
    kept.clear();
    for (int i = 1; i <= svs.maxclients && i < n; ++i)
        check(i);
    for (const int i : visit)
        if (i > svs.maxclients && i < count(sent))
            check(i);
}
void serverWriteAll(sizebuf_t* msg)
{
    if (!sv.active || progs::fields().vr_ar_type < 0)
        return;
    writeState(msg, -1, 0u);
    const auto& state = published.get();
    for (int i : state.kept)
        if (msg->cursize + 16 < msg->maxsize)
            writeState(msg, i, at(state.sent, i));
}
namespace
{
int pieceOfBone(edict_t* ent, const float* p)
{
    const char* name = nullptr;
    if (box3d::boneAt(ent, geom::vec(p), &name) < 0 || !name)
    {
        return -2;
    }
    if (!q_strcasecmp(name, "head"))
    {
        return Helmet;
    }
    if (!q_strcasecmp(name, "spine") || !q_strcasecmp(name, "chest"))
    {
        return Cuirass;
    }
    for (int piece = 0; piece < NumPieces; piece++)
    {
        if (limbBone[piece] && !q_strcasecmp(name, limbBone[piece]))
        {
            return piece;
        }
    }
    return -1;
}

// A plate's three anchors as `ent` is drawn now (the pose shots meet: hitmodel's, an armed humanoid's on its authored
// rig as the client draws its armour; its animation frame's put the arms' plates where the arms are not; else its rest
// pose where it stands).
void posedAnchors(edict_t* ent, const Shell& s, const PlateFrame& pf, glm::vec3* posed)
{
    if (!hitmodel::drawnVertexPoints(ent, pf.anchor, 3, posed))
    {
        const glm::mat3 axes = held::axesFromAngles(ent->v.angles, false);
        for (int i = 0; i < 3; i++)
        {
            posed[i] = geom::vec(ent->v.origin) + axes * at(s.body.mdlRest, pf.anchor[i]);
        }
    }
}
} // namespace

// The point of triangle a, b, c nearest `p`.
[[nodiscard]] glm::vec3 nearestOnTri(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
{
    const glm::vec3 ab = b - a, ac = c - a, ap = p - a;
    const float     d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
    if (d1 <= 0.f && d2 <= 0.f)
    {
        return a;
    }
    const glm::vec3 bp = p - b;
    const float     d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
    if (d3 >= 0.f && d4 <= d3)
    {
        return b;
    }
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.f && d1 >= 0.f && d3 <= 0.f)
    {
        return a + ab * (d1 / (d1 - d3));
    }
    const glm::vec3 cp = p - c;
    const float     d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
    if (d6 >= 0.f && d5 <= d6)
    {
        return c;
    }
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.f && d2 >= 0.f && d6 <= 0.f)
    {
        return a + ac * (d2 / (d2 - d6));
    }
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0.f && (d4 - d3) >= 0.f && (d5 - d6) >= 0.f)
    {
        return b + (c - b) * ((d4 - d3) / ((d4 - d3) + (d5 - d6)));
    }
    const float denom = 1.f / za::max(va + vb + vc, 1e-12f);
    return a + ab * (vb * denom) + ac * (vc * denom);
}

// The plate nearest world point `p` on `ent` (each plate's own frame as drawn: the point taken back to its rest pose),
// within `reach` units; -1 none. What a hit there strikes: the ragdoll rig's nearest vertex (pieceOfBone) read a thigh
// plate's lower half as the shin's (the shin's vertices lie nearer the knee's skin than the thigh's do).
int plateNear(edict_t* ent, const Shell& s, const float* p, float reach, float& dist, int prefer = -1)
{
    bool            ok[NumPieces]{};
    glm::vec3       rest[NumPieces]{};
    const glm::vec3 at3{p[0], p[1], p[2]};
    for (int piece = 0; piece < NumPieces; piece++)
    {
        const PlateFrame pf = plateFrameOf(s, piece);
        if (!pf.ok)
        {
            continue;
        }
        glm::vec3 posed[3];
        posedAnchors(ent, s, pf, posed);
        const glm::mat3 turn = frameFrom(posed[0], posed[1], posed[2]) * glm::transpose(pf.rest);
        rest[piece]          = at(s.body.mdlRest, pf.anchor[0]) + glm::transpose(turn) * (at3 - posed[0]);
        ok[piece]            = true;
    }
    int   best  = -1;
    float bestD = reach;
    for (int t = 0; t + 2 < count(s.tris); t += 3)
    {
        const Vert& v0 = at(s.verts, at(s.tris, t));
        if (!ok[v0.piece])
        {
            continue;
        }
        const glm::vec3& q = rest[v0.piece];
        const glm::vec3  n = nearestOnTri(q, v0.p, at(s.verts, at(s.tris, t + 1)).p, at(s.verts, at(s.tris, t + 2)).p);
        // (`prefer`, the bone's own piece, wins where two plates meet at a joint)
        const float d = za::max(glm::distance(q, n) - (v0.piece == prefer ? 0.02f : 0.f), 0.f);
        best          = d < bestD || (d == bestD && v0.piece == prefer) ? v0.piece : best;
        bestD         = za::min(d, bestD);
    }
    dist = bestD;
    return best;
}

// ---- What a shot meets first (archive/ROUND23.md, "Armour: the plate a shot meets") ----
inline constexpr float shotBack     = 64.f; // units of its line looked along before where it met the model
inline constexpr float shotOn       = 4.f; // and past it (beyond the guns' tolerance), unless it crosses the skin first
inline constexpr float shotPastSkin = 0.05f;    // (a plate on the skin's surface counts)
inline constexpr float debugOuterWidth = 0.35f; // vr_agarmor_debug's lines (world units): a plate's outer face's edges,
inline constexpr float debugInnerWidth = 0.12f; // its inner face's and rim's
// vr_agarmor_debug: each piece's colour (cuirass, helmet, pauldrons, bracers, thighs, shins; left and right differ).
const za::Array<glm::vec4, NumPieces>
    debugColours{glm::vec4{1.f, 0.85f, 0.1f, 0.8f},
                 glm::vec4{1.f, 0.2f, 0.2f, 0.8f},
                 glm::vec4{0.2f, 0.6f, 1.f, 0.8f},
                 glm::vec4{0.1f, 0.9f, 1.f, 0.8f},
                 glm::vec4{0.2f, 1.f, 0.3f, 0.8f},
                 glm::vec4{0.7f, 1.f, 0.2f, 0.8f},
                 glm::vec4{1.f, 0.3f, 1.f, 0.8f},
                 glm::vec4{0.7f, 0.4f, 1.f, 0.8f},
                 glm::vec4{1.f, 0.55f, 0.1f, 0.8f},
                 glm::vec4{1.f, 1.f, 1.f, 0.8f}};

// Each unbroken plate posed as the hit test takes it, and as the debug view draws it: its rigid frame from its three
// anchors as drawn (posedAnchors), a rest point q at origin + turn * q in the world.
struct PlatePoses
{
    bool      ok[NumPieces]{};
    glm::mat3 turn[NumPieces]{};
    glm::vec3 origin[NumPieces]{};
};

void posePlates(edict_t* ent, const Shell& s, int mask, PlatePoses& out)
{
    for (int piece = 0; piece < NumPieces; piece++)
    {
        const PlateFrame pf = (mask & (1 << piece)) ? plateFrameOf(s, piece) : PlateFrame{};
        if (!pf.ok)
        {
            continue;
        }
        glm::vec3 posed[3];
        posedAnchors(ent, s, pf, posed);
        out.turn[piece]   = frameFrom(posed[0], posed[1], posed[2]) * glm::transpose(pf.rest);
        out.origin[piece] = posed[0] - out.turn[piece] * at(s.body.mdlRest, pf.anchor[0]);
        out.ok[piece]     = true;
    }
}

// The entity's unbroken pieces (QC .vr_ar_mask; 0 none or no armour).
[[nodiscard]] int wornMask(edict_t* ent)
{
    const progs::FieldOffsets& f = progs::fields();
    if (!ent || ent->free || f.vr_ar_type < 0 || f.vr_ar_mask < 0 || progs::fieldFloat(ent, f.vr_ar_type) <= 0.f)
    {
        return 0;
    }
    return static_cast<int>(progs::fieldFloat(ent, f.vr_ar_mask)) & allMaskBits;
}

int entityPieces(int num)
{
    if (!sv.active || num <= svs.maxclients || num >= sv.qcvm.num_edicts)
    {
        return 0;
    }
    const progs::ServerVm vm; // (EDICT_NUM and the fields: the server's VM, whoever asks)
    return wornMask(EDICT_NUM(num));
}

// The first plate of `mask` the segment a..b crosses (its triangles, outer, inner and rim, both sides): its piece and
// `t` along it (0..1); -1 none.
int plateOnSegment(edict_t* ent, const Shell& s, const glm::vec3& a, const glm::vec3& b, int mask, float& t)
{
    PlatePoses pp;
    posePlates(ent, s, mask, pp);
    glm::vec3 ra[NumPieces], rd[NumPieces];
    for (int piece = 0; piece < NumPieces; piece++)
    {
        const glm::mat3 back = glm::transpose(pp.turn[piece]);
        ra[piece]            = pp.ok[piece] ? back * (a - pp.origin[piece]) : glm::vec3{0.f};
        rd[piece]            = pp.ok[piece] ? back * (b - a) : glm::vec3{0.f};
    }
    int best = -1;
    t        = 1.f;
    for (int k = 0; k + 2 < count(s.tris); k += 3)
    {
        const Vert& v0 = at(s.verts, at(s.tris, k));
        if (v0.piece < 0 || v0.piece >= NumPieces || !pp.ok[v0.piece])
        {
            continue;
        }
        const glm::vec3& o  = ra[v0.piece];
        const glm::vec3& d  = rd[v0.piece];
        const glm::vec3  e1 = at(s.verts, at(s.tris, k + 1)).p - v0.p, e2 = at(s.verts, at(s.tris, k + 2)).p - v0.p;
        const glm::vec3  pv  = glm::cross(d, e2);
        const float      det = glm::dot(e1, pv);
        if (za::abs(det) < 1e-9f)
        {
            continue;
        }
        const float     inv = 1.f / det;
        const glm::vec3 tv  = o - v0.p;
        const float     u   = glm::dot(tv, pv) * inv;
        const glm::vec3 qv  = glm::cross(tv, e1);
        const float     v   = glm::dot(d, qv) * inv;
        const float     tt  = glm::dot(e2, qv) * inv;
        // (a little slack: a line through a vertex or along an edge the triangles share meets one of them, not, by
        // rounding, none: test 10's lines at a plate's face vertex went through the cuirass and the shins)
        constexpr float slack = 1e-3f;
        if (u < -slack || u > 1.f + slack || v < -slack || u + v > 1.f + slack || tt < 0.f || tt >= t)
        {
            continue;
        }
        t    = tt;
        best = v0.piece;
    }
    return best;
}

int shotPiece(edict_t* ent, const float* p, const float* dir)
{
    if (beastarmour::wears(ent))
    {
        return beastarmour::shotPiece(ent, p, dir, wornMask(ent));
    }
    const Shell*    s    = serverShell(baseOf(ent));
    const int       mask = wornMask(ent);
    const glm::vec3 d    = geom::safeNormalize(geom::vec(dir), glm::vec3{0.f}, 1e-6f);
    if (!s || !mask || glm::dot(d, d) < 0.5f)
    {
        return s ? (mask ? pieceAt(ent, p) : -1) : -2;
    }
    // The shot's line from well before the body to past where it met the model grown by the guns' tolerance, cut where
    // it first crosses the skin itself: a plate on that stretch is what it met first (one beyond is on the far side).
    const glm::vec3 at3   = geom::vec(p);
    const glm::vec3 a     = at3 - d * shotBack;
    const glm::vec3 b     = at3 + d * (hitmodel::tolerance(hitmodel::Class::Guns) + shotOn);
    const float     skin  = hitmodel::skinCrossing(ent, a, b);
    const glm::vec3 end   = (skin >= 0.f ? a + (b - a) * skin : b) + d * shotPastSkin;
    float           t     = 1.f;
    const int       piece = plateOnSegment(ent, *s, a, end, mask, t);
    if (piece >= 0)
    {
        return piece;
    }
    // (none crossed: the line may run through a seam of a plate's own mesh, between its triangles (test 10's nails at a
    // plate's face middle, a vertex, 0.002 units off a line that met it, met none): the same line nudged a twentieth of
    // a unit four ways, the first plate any of them crosses)
    const glm::vec3
        side = geom::safeNormalize(glm::cross(d, za::abs(d.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}),
                                   glm::vec3{1.f, 0.f, 0.f},
                                   1e-6f);
    const glm::vec3 up        = glm::cross(side, d);
    constexpr float nudge     = 0.05f;
    const glm::vec3 nudges[4] = {side * nudge, -side * nudge, up * nudge, -up * nudge};
    int             nudged    = -1;
    float           nudgedT   = 1.f;
    for (const glm::vec3& n : nudges)
    {
        float     tn = 1.f;
        const int pn = plateOnSegment(ent, *s, a + n, end + n, mask, tn);
        if (pn >= 0 && tn < nudgedT)
        {
            nudged  = pn;
            nudgedT = tn;
        }
    }
    if (nudged >= 0 || skin < 0.f)
    {
        return nudged;
    }
    // (and the skin it reaches under a worn plate, within the plate's gap and thickness: that plate)
    const glm::vec3 skinAt = a + (b - a) * skin;
    const float     reach  = za::max(vr_agarmor_gap.value, 0.f) + za::max(vr_agarmor_thick.value, 0.05f) + 0.25f;
    float           nearD  = reach;
    const int       under  = plateNear(ent, *s, &skinAt.x, reach, nearD);
    return under >= 0 && (mask & (1 << under)) ? under : -1;
}

void detail::debugHosted(const StudioView& studio, bool all, ArmourTriangle* emit)
{
    // (the Armour Studio's: its subject's chosen piece alone, whatever vr_agarmor_debug)
    const bool picked = studio.ent > 0 && studio.pieces != 0;
    if ((!all && !picked) || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm; // (the view's: EDICT_NUM and the fields need the server's VM)
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
    {
        if (!all && i != studio.ent)
        {
            continue;
        }
        edict_t*  e    = EDICT_NUM(i);
        const int mask = wornMask(e);
        if (beastarmour::wears(e))
        {
            // (a beast: its rigid pieces, the studio's picked piece or junction alone)
            if (picked && i == studio.ent)
            {
                beastarmour::outline(e, studio.pieces, studio.sleeve, studio.part, emit);
            }
            continue;
        }
        const Shell* s = mask ? serverShell(baseOf(e)) : nullptr;
        if (!s)
        {
            continue;
        }
        PlatePoses pp;
        posePlates(e, *s, mask, pp);
        for (int k = 0; k + 2 < count(s->tris); k += 3)
        {
            const int piece = at(s->verts, at(s->tris, k)).piece;
            if (piece < 0 || piece >= NumPieces || !pp.ok[piece])
            {
                continue;
            }
            // (a sleeve part picked: its leather is the joints' bridge model's, none of these plates)
            const bool studioOne = picked && i == studio.ent;
            if (studioOne && (studio.sleeve || !((studio.pieces >> piece) & 1)))
            {
                continue;
            }
            glm::vec3 w[3];
            for (int c = 0; c < 3; c++)
            {
                w[c] = pp.origin[piece] + pp.turn[piece] * at(s->verts, at(s->tris, k + c)).p;
            }
            // (the outer face's edges bold, the inner face's and the rim's thin and faint: at 0.06 units every edge was
            // too thin to see on a flat screen or across a room)
            const bool  outer = at(s->verts, at(s->tris, k)).layer == 0;
            const float width = outer ? debugOuterWidth : debugInnerWidth;
            glm::vec4   col = studioOne ? glm::vec4{0.2f, 1.f, 1.f, 1.f} : debugColours[static_cast<za::SizeT>(piece)];
            col.a           = outer ? 1.f : 0.45f;
            emit(w, width, col);
        }
    }
}

bool detail::partFrameHosted(const StudioView& studio, glm::vec3& centre, glm::mat3& parent)
{
    if (studio.ent <= 0 || studio.pieces == 0 || studio.sleeve || !sv.active || studio.ent >= sv.qcvm.num_edicts)
    {
        return false;
    }
    const progs::ServerVm vm; // (as debugDraw: the server's entities)
    edict_t*              e = EDICT_NUM(studio.ent);
    if (e->free)
    {
        return false;
    }
    if (beastarmour::wears(e))
    {
        return beastarmour::partFrame(e, studio.pieces, studio.part, centre, parent);
    }
    const int    mask = wornMask(e) & studio.pieces;
    const Shell* s    = mask ? serverShell(baseOf(e)) : nullptr;
    if (!s)
    {
        return false;
    }
    int piece = 0;
    while (piece < NumPieces && !((mask >> piece) & 1))
    {
        piece++;
    }
    if (piece >= NumPieces)
    {
        return false;
    }
    PlatePoses pp;
    posePlates(e, *s, 1 << piece, pp);
    if (!pp.ok[piece])
    {
        return false;
    }
    // (its middle: its plates' box, tweaked, in the shell's space; the shell's space is the tweaks')
    glm::vec3 lo{1e9f}, hi{-1e9f};
    for (int i = 0; i < count(s->verts); i++)
    {
        const Vert& v = at(s->verts, i);
        if (v.piece == piece)
        {
            lo = glm::min(lo, v.p);
            hi = glm::max(hi, v.p);
        }
    }
    if (lo.x > hi.x)
    {
        return false;
    }
    centre = pp.origin[piece] + pp.turn[piece] * ((lo + hi) * 0.5f);
    parent = pp.turn[piece];
    return true;
}

// The limb whose plates enclose `p` as `ent` is drawn (-1 none): by each piece's grid, its point taken back to the rest
// pose by that plate's frame. Plates stand off a limb, round it: a hit inside them is theirs, whatever bone is nearest.
[[nodiscard]] int tubeAround(edict_t* ent, const Shell& s, const float* p, int only = -1, float within = 1.f)
{
    for (int piece = only >= 0 ? only : static_cast<int>(PauldronL);
         piece < (only >= 0 ? only + 1 : static_cast<int>(NumPieces));
         piece++)
    {
        const PlateTube& tube = s.tubes[piece];
        const PlateFrame pf   = tube.grid.rows ? plateFrameOf(s, piece) : PlateFrame{};
        if (!pf.ok)
        {
            continue;
        }
        glm::vec3 posed[3];
        posedAnchors(ent, s, pf, posed);
        const glm::mat3 turn = frameFrom(posed[0], posed[1], posed[2]) * glm::transpose(pf.rest);
        const glm::vec3 q = at(s.body.mdlRest, pf.anchor[0]) + glm::transpose(turn) * (geom::vec(p) - posed[0]) - tube.origin;
        const PlateGrid& g    = tube.grid;
        const float      h    = glm::dot(q, tube.up);
        const float      rowF = (h - g.hAt(0)) / (g.hAt(1) - g.hAt(0));
        if (rowF < 0.f || rowF >= static_cast<float>(g.rows))
        {
            continue;
        }
        const int row = static_cast<int>(rowF);
        const glm::vec2 c = at(g.axis, row) + (at(g.axis, row + 1) - at(g.axis, row)) * (rowF - static_cast<float>(row));
        const glm::vec2 rel = glm::vec2{glm::dot(q, tube.fwd), glm::dot(q, tube.left)} - c;
        float           az  = za::atan2(rel.y, rel.x) - g.azOf(0);
        az                  = az < 0.f ? az + 2.f * pi : az;
        const int col       = za::min(static_cast<int>(az / (2.f * pi) * static_cast<float>(g.cols)), g.cols - 1);
        if (glm::length(rel) <= za::max(g.at2(row, col), g.at2(row + 1, col)) * within)
        {
            return piece;
        }
    }
    return -1;
}

int pieceAt(edict_t* ent, const float* p)
{
    if (beastarmour::wears(ent))
    {
        return beastarmour::pieceAt(ent, p);
    }
    int          piece     = pieceOfBone(ent, p);
    const char*  plateBase = baseOf(ent);
    const Shell* ps        = plateBase ? serverShell(plateBase) : nullptr;
    const float  reach     = za::max(vr_agarmor_gap.value, 0.f) + za::max(vr_agarmor_thick.value, 0.05f) + 1.5f;
    float        d         = reach;
    const int    nearPlate = ps ? plateNear(ent, *ps, p, reach, d, piece) : -1;
    if (nearPlate >= 0 && limbBone[nearPlate] && d <= 0.3f)
    {
        piece = nearPlate; // (on a limb's plate itself)
    }
    else if (ps && piece >= PauldronL && tubeAround(ent, *ps, p, piece) == piece)
    {
        // (a limb's bone and inside its plates: that limb's, whatever other plate is nearer: a knight's forearm folded
        // over his upper arm)
    }
    else
    {
        const int core = ps && piece != Helmet ? tubeAround(ent, *ps, p, -1, 0.8f)
                                               : -1; // (well inside a limb's plates, whatever the bone)
        // (on a limb, or off every piece's bone: the limb plate struck, the nearest within a plate's reach of the skin
        // under it; the cuirass's and the helmet's hits stay their bones')
        // (and on a limb plate itself, or just under it: that plate, whatever bone is nearest: a ragdoll's arm on its chest)
        const bool onPlate = d <= za::max(vr_agarmor_gap.value, 0.f) + za::max(vr_agarmor_thick.value, 0.05f) + 0.25f;
        piece              = core >= 0 ? core
                             : nearPlate >= 0 && limbBone[nearPlate] && (piece < 0 || limbBone[piece] || onPlate)
                                 ? nearPlate
                                 : piece;
        // (inside a limb's plates, round it, or the cuirass's near its arm: that limb's; the head's stay the helmet's)
        const int around = ps && core < 0 && piece != Helmet && !(onPlate && nearPlate >= 0 && limbBone[nearPlate])
                               ? tubeAround(ent, *ps, p)
                               : -1;
        piece            = around >= 0 ? around : piece;
    }
    // (behind the cuirass's back cut, its own: the enforcer's power pack; the point taken back to the rest pose by the
    // cuirass's frame as drawn)
    const char*      base = piece == Cuirass ? baseOf(ent) : nullptr;
    const float      cut  = wearerBackCut(base, Cuirass);
    const Shell*     s    = cut > -1e8f ? serverShell(base) : nullptr;
    const PlateFrame pf   = s ? plateFrameOf(*s, Cuirass) : PlateFrame{};
    if (!pf.ok)
    {
        return piece;
    }
    glm::vec3 posed[3];
    posedAnchors(ent, *s, pf, posed);
    const glm::mat3 turn = frameFrom(posed[0], posed[1], posed[2]) * glm::transpose(pf.rest);
    const glm::vec3 rest = at(s->body.mdlRest, pf.anchor[0]) + glm::transpose(turn) * (geom::vec(p) - posed[0]);
    return rest.x < cut ? -1 : piece;
}

za::U32 pieceBones(edict_t* ent, int piece)
{
    if (beastarmour::wears(ent))
    {
        return beastarmour::pieceBones(ent, piece);
    }
    if (piece < 0 || piece >= NumPieces)
    {
        return 0u;
    }
    const char* names[2] = {limbBone[piece], nullptr};
    if (piece == Helmet)
    {
        names[0] = "head";
    }
    else if (piece == Cuirass)
    {
        names[0] = "spine";
        names[1] = "chest";
    }
    za::U32 m = 0u;
    for (const char* n : names)
    {
        const int b = n ? box3d::boneNamed(ent, n) : -1;
        m |= b >= 0 && b < 32 ? 1u << b : 0u;
    }
    return m;
}

namespace
{
// Names made for halfModel (PR_SetEngineString keeps their pointers: never moved, never freed).
constexpr int maxHalfNames = 512;
char          halfNames[maxHalfNames][MAX_QPATH]{};
int           numHalfNames = 0;
} // namespace

// Both model names and both positions are queried for a broken piece.
// Compute the partition only once for this shell and cut direction.
static bool halfCentre(const Shell& s, int piece, int axis, int half, glm::vec3& mid)
{
    const PlateTube& tube = s.tubes[piece];
    if (tube.splitAxis != axis)
    {
        za::Vector<int> tris;
        if (!splitHalf(s, piece, axis, half, tris, mid))
            return false;
    }
    mid = tube.halves[half];
    return tube.splitOk;
}

const char* halfModel(edict_t* ent, int piece, int half)
{
    // (the player's plates' debris: vrbody.mdl's, whatever build is drawn, as QC's VR_PP_Shed names them)
    const char* base = progs::clientSlot(ent) >= 0 ? "progs/vrbody.mdl" : baseOf(ent);
    if (!base || piece < 0 || piece >= NumPieces || piece == Helmet || half < 0 || half > 1 || beastarmour::wears(ent))
    {
        return "";
    }
    const Shell* s    = serverShell(base);
    const int    axis = splitAxisOf(piece);
    glm::vec3    mid;
    if (!s || !plateFrameOf(*s, piece).ok || !halfCentre(*s, piece, axis, half, mid))
    {
        return "";
    }
    char want[MAX_QPATH];
    q_snprintf(want, sizeof(want), "%s#plate%dh%ds%d", base, piece, half, axis);
    for (int i = 0; i < numHalfNames; i++)
    {
        if (!ZA_STRCMP(halfNames[i], want))
        {
            return halfNames[i];
        }
    }
    if (numHalfNames >= maxHalfNames)
    {
        return "";
    }
    q_strlcpy(halfNames[numHalfNames], want, MAX_QPATH);
    return halfNames[numHalfNames++];
}

// Use the avatar inputs accepted for this slot, even without a view of the wearer.
// The split models always use the base body. Turn their common rest frame along
// the matching body segment, retaining the relative offsets of both halves.
static void playerPlate(const edict_t& wearer, int slot, int piece, int what, float* out)
{
    if (piece < 0 || piece >= NumPieces || (what != 0 && what != 1 && what != 6 && what != 7))
        return;
    playerhit::Pose pose;
    if (!server::avatarPose(slot, pose))
    {
        pose.yaw   = wearer.v.angles[YAW];
        pose.floor = wearer.v.mins[2];
        pose.head  = geom::vec(wearer.v.view_ofs);
    }
    playerhit::Shape body;
    playerhit::build(pose, geom::vec(wearer.v.origin), body);
    const int       limb    = piece - PauldronL;
    const auto&     segment = body.c[piece == Cuirass ? 1 : piece == Helmet ? 0 : 2 + 4 * (limb % 2) + limb / 2];
    const glm::vec3 centre  = (segment.a + segment.b) * 0.5f;
    if (what == 0)
    {
        for (int i = 0; i < 3; i++)
            out[i] = centre[i];
        return;
    }
    const Shell*     s  = serverShell("progs/vrbody.mdl");
    const PlateFrame pf = s ? plateFrameOf(*s, piece) : PlateFrame{};
    if (!pf.ok)
        return;
    const float     angles[]{0.f, pose.yaw, 0.f};
    const glm::mat3 yaw  = held::axesFromAngles(angles, false);
    const glm::vec3 rest = yaw * s->tubes[piece].up;
    const glm::vec3 axis = geom::safeNormalize(piece == Cuirass ? segment.a - segment.b : segment.b - segment.a, rest, 1e-5f);
    const glm::mat3 turn = glm::mat3_cast(glm::quat{rest, axis}) * yaw;
    if (what == 1)
    {
        held::anglesFromAxes(turn * pf.rest, out, false);
        return;
    }
    glm::vec3 p;
    if (halfCentre(*s, piece, splitAxisOf(piece), what - 6, p))
    {
        const glm::vec3 at = centre + (pose.m2w / units::perMetre) * (turn * (p - pf.mid));
        for (int i = 0; i < 3; i++)
            out[i] = at[i];
    }
}

void plateWhere(edict_t* ent, int piece, int what, float* out)
{
    out[0] = out[1] = out[2] = 0.f;
    if (const int slot = progs::clientSlot(ent); slot >= 0)
    {
        playerPlate(*ent, slot, piece, what, out);
        return;
    }
    if (beastarmour::wears(ent))
    {
        beastarmour::plateWhere(ent, piece, what, out);
        return;
    }
    const Shell* s = serverShell(baseOf(ent));
    if (!s || piece < 0 || piece >= NumPieces)
    {
        return;
    }
    const PlateFrame pf = plateFrameOf(*s, piece);
    if (!pf.ok)
    {
        return;
    }
    glm::vec3 posed[3];
    posedAnchors(ent, *s, pf, posed);
    const glm::mat3 now  = frameFrom(posed[0], posed[1], posed[2]);
    const glm::mat3 turn = now * glm::transpose(pf.rest);
    if (what == 6 || what == 7)
    {
        // A split half's middle (halfModel's model's origin), as drawn.
        glm::vec3 p;
        if (halfCentre(*s, piece, splitAxisOf(piece), what - 6, p))
        {
            const glm::vec3 o = posed[0] + turn * (p - at(s->body.mdlRest, pf.anchor[0]));
            out[0]            = o.x;
            out[1]            = o.y;
            out[2]            = o.z;
        }
        return;
    }
    if (what == 0 || (what >= 2 && what <= 5))
    {
        const glm::vec3 restA = at(s->body.mdlRest, pf.anchor[0]);
        // (2, 3, 4: a point on its outer face 15% / 85% / 50% of its length along its frame's first axis: its ends, its
        // middle; 5: the outer face's outward normal there, a direction)
        glm::vec3 restP     = pf.mid;
        int       faceFirst = -1; // (the face quad restP lies on, its first vertex: -1 restP a vertex)
        if (what != 0)
        {
            const glm::vec3 axis = pf.rest[0];
            float           lo = 1e9f, hi = -1e9f;
            for (const Vert& v : s->verts)
            {
                const float x = glm::dot(v.p, axis);
                lo            = v.piece == piece && v.layer == 0 ? za::min(lo, x) : lo;
                hi            = v.piece == piece && v.layer == 0 ? za::max(hi, x) : hi;
            }
            const float want = lo + (hi - lo) * (what == 2 ? 0.15f : what == 3 ? 0.85f : 0.5f);
            // (the outer vertex nearest the face's own middle at that length: the outer face's centroid moved to it
            // along the axis; for a wrapped limb plate, the middle of its arc. Before, the first vertex of the ring at
            // that length, anywhere around it, up to its long edge)
            glm::vec3 centroid{0.f};
            int       n       = 0;
            int       firstOf = -1;
            for (int vi = 0; vi < count(s->verts); vi++)
            {
                const Vert& v = at(s->verts, vi);
                firstOf       = firstOf < 0 && v.piece == piece ? vi : firstOf;
                centroid += v.piece == piece && v.layer == 0 ? v.p : glm::vec3{0.f};
                n += v.piece == piece && v.layer == 0 ? 1 : 0;
            }
            centroid /= static_cast<float>(za::max(n, 1));
            const glm::vec3 aim  = centroid + axis * (want - glm::dot(centroid, axis));
            float           best = 1e9f;
            for (const Vert& v : s->verts)
            {
                const float d = glm::distance(v.p, aim);
                restP         = v.piece == piece && v.layer == 0 && d < best ? v.p : restP;
                best          = v.piece == piece && v.layer == 0 && d < best ? d : best;
            }
            // (a limb's or the cuirass's: the middle of that plate's face, its face's vertices first: nothing shared there)
            if (piece != Helmet && firstOf >= 0)
            {
                best           = 1e9f;
                int plateFirst = firstOf;
                for (int vi = firstOf;
                     vi + 3 < count(s->verts) && at(s->verts, vi).piece == piece && at(s->verts, vi).layer != 3;
                     vi += plateVerts)
                {
                    const glm::vec3 faceMid = (at(s->verts, vi).p + at(s->verts, vi + 1).p + at(s->verts, vi + 2).p +
                                               at(s->verts, vi + 3).p) *
                                              0.25f;
                    const float     d       = glm::distance(faceMid, restP);
                    plateFirst              = d < best ? vi : plateFirst;
                    best                    = za::min(best, d);
                }
                restP = (at(s->verts, plateFirst).p + at(s->verts, plateFirst + 1).p + at(s->verts, plateFirst + 2).p) /
                        3.f; // (exactly on one of its face's triangles)
                faceFirst = plateFirst;
            }
        }
        if (what == 5)
        {
            // (the outer triangles at that vertex, their normals summed; turned away from the plate's inner face. On a
            // face quad's middle (faceFirst): that quad's normal, its diagonals crossed. Before, the triangles at restP
            // as if it were a vertex: none, since eb134dfd6a's face middles, so every plate but the helmet had no
            // normal and test 10 no line to 36 of 40 plates)
            glm::vec3 nrm{0.f};
            if (faceFirst >= 0)
            {
                nrm = glm::cross(at(s->verts, faceFirst + 2).p - at(s->verts, faceFirst).p,
                                 at(s->verts, faceFirst + 3).p - at(s->verts, faceFirst + 1).p);
            }
            for (int k = 0; faceFirst < 0 && k + 2 < count(s->tris); k += 3)
            {
                const Vert& v0      = at(s->verts, at(s->tris, k));
                const Vert& v1      = at(s->verts, at(s->tris, k + 1));
                const Vert& v2      = at(s->verts, at(s->tris, k + 2));
                const bool  touches = glm::distance(v0.p, restP) < 1e-3f || glm::distance(v1.p, restP) < 1e-3f ||
                                      glm::distance(v2.p, restP) < 1e-3f;
                nrm += v0.piece == piece && v0.layer == 0 && touches ? glm::cross(v1.p - v0.p, v2.p - v0.p) : glm::vec3{0.f};
            }
            glm::vec3 inner  = restP;
            float     innerD = 1e9f;
            for (const Vert& v : s->verts)
            {
                const float d = glm::distance(v.p, restP);
                inner         = v.piece == piece && v.layer == 1 && d < innerD ? v.p : inner;
                innerD        = v.piece == piece && v.layer == 1 && d < innerD ? d : innerD;
            }
            nrm               = glm::dot(nrm, restP - inner) < 0.f ? -nrm : nrm;
            const glm::vec3 w = geom::safeNormalize(turn * nrm, glm::vec3{0.f}, 1e-9f);
            out[0]            = w.x;
            out[1]            = w.y;
            out[2]            = w.z;
            return;
        }
        const glm::vec3 o = posed[0] + turn * (restP - restA);
        out[0]            = o.x;
        out[1]            = o.y;
        out[2]            = o.z;
        return;
    }
    held::anglesFromAxes(now, out, false);
}

namespace
{
// progs/backpack.mdl's bounds (id1's; units): its front (+x) against the back, upright.
constexpr glm::vec3 packLo{-10.01f, -8.29f, 0.f}, packHi{5.23f, 8.14f, 24.78f};
constexpr float     packChest = 0.62f; // its middle this far up the cuirass's height (its upper back)

// progs/vrenfpack.mdl, the enforcer's own pack cut out of its model (make_vrgrunt.py, enfpack): its box round its
// origin, and that origin where it was in the enforcer's model at rest (its first frame, as the shells read it): worn
// there it is drawn where the model drew it.
constexpr const char* enfPackModel = "progs/vrenfpack.mdl";
constexpr glm::vec3   enfPackLo{-6.77f, -9.93f, 0.f}, enfPackHi{6.77f, 9.93f, 27.69f};
constexpr glm::vec3   enfPackAt{-16.35f, -1.4f, 6.92f};

// The fit's sliders, by model (each kind's page in the menu; read every frame: they show at once). Any other wearer
// model: the grunt's. `own`: the wearer's own pack (its model's box, worn where it was cut out: `at`, moved by x, y,
// z), else progs/backpack.mdl laid against its cuirass's back.
struct PackFit
{
    const char*   model;
    const cvar_t& scale;
    const cvar_t& x;
    const cvar_t& y;
    const cvar_t& z;
    const cvar_t& pitch;
    const cvar_t& yaw;
    const cvar_t& roll;
    const cvar_t& mass{vr_worn_backpack_mass};
    bool          own{false};
    glm::vec3     lo{packLo};
    glm::vec3     hi{packHi};
    glm::vec3     at{0.f};
};
const PackFit packFits[] = {
    {"progs/vrgrunt.mdl",
     vr_worn_backpack_grunt_scale,
     vr_worn_backpack_grunt_x,
     vr_worn_backpack_grunt_y,
     vr_worn_backpack_grunt_z,
     vr_worn_backpack_grunt_pitch,
     vr_worn_backpack_grunt_yaw,
     vr_worn_backpack_grunt_roll},
    {"progs/vrknight.mdl",
     vr_worn_backpack_knight_scale,
     vr_worn_backpack_knight_x,
     vr_worn_backpack_knight_y,
     vr_worn_backpack_knight_z,
     vr_worn_backpack_knight_pitch,
     vr_worn_backpack_knight_yaw,
     vr_worn_backpack_knight_roll},
    {"progs/vrhknight.mdl",
     vr_worn_backpack_dknight_scale,
     vr_worn_backpack_dknight_x,
     vr_worn_backpack_dknight_y,
     vr_worn_backpack_dknight_z,
     vr_worn_backpack_dknight_pitch,
     vr_worn_backpack_dknight_yaw,
     vr_worn_backpack_dknight_roll},
    {.model = "progs/vrenforcer.mdl",
     .scale = vr_worn_backpack_enforcer_scale,
     .x     = vr_worn_backpack_enforcer_x,
     .y     = vr_worn_backpack_enforcer_y,
     .z     = vr_worn_backpack_enforcer_z,
     .pitch = vr_worn_backpack_enforcer_pitch,
     .yaw   = vr_worn_backpack_enforcer_yaw,
     .roll  = vr_worn_backpack_enforcer_roll,
     .mass  = vr_worn_backpack_enforcer_mass,
     .own   = true,
     .lo    = enfPackLo,
     .hi    = enfPackHi,
     .at    = enfPackAt},
    {.model = "progs/vrogre.mdl",
     .scale = vr_worn_backpack_ogre_scale,
     .x     = vr_worn_backpack_ogre_x,
     .y     = vr_worn_backpack_ogre_y,
     .z     = vr_worn_backpack_ogre_z,
     .pitch = vr_worn_backpack_ogre_pitch,
     .yaw   = vr_worn_backpack_ogre_yaw,
     .roll  = vr_worn_backpack_ogre_roll,
     .mass  = vr_worn_backpack_ogre_mass},
};

[[nodiscard]] const PackFit& packFitOf(const char* base)
{
    for (const PackFit& f : packFits)
    {
        if (base && !ZA_STRCMP(base, f.model))
        {
            return f;
        }
    }
    return packFits[0];
}

void packBoxSized(const glm::vec3& lo, const glm::vec3& hi, float size, glm::vec3& mid, glm::vec3& half)
{
    const float k = za::clamp(size, 0.1f, 2.f);
    mid           = (lo + hi) * 0.5f * k;
    half          = (hi - lo) * 0.5f * k;
}
} // namespace

void packModelBox(edict_t* ent, glm::vec3& mid, glm::vec3& half)
{
    const PackFit& fit = packFitOf(baseOf(ent));
    packBoxSized(fit.lo, fit.hi, fit.scale.value, mid, half);
}

void packEntityBox(edict_t* pack, float size, glm::vec3& mid, glm::vec3& half)
{
    const char* m   = pack && !pack->free && pack->v.model ? PR_GetString(pack->v.model) : "";
    const bool  own = !ZA_STRCMP(m, enfPackModel);
    packBoxSized(own ? enfPackLo : packLo, own ? enfPackHi : packHi, size, mid, half);
}

float packMass(edict_t* ent)
{
    return packFitOf(baseOf(ent)).mass.value;
}

namespace
{
// packRest's answer for a shell (by its address, checked against its make: generation, tweaks, hash, vertices) and the
// fit's cvars it was made with (archive/ROUND24.md, "Tracy session 11-07": the worn packs' place asked for it for every wearer a frame).
struct PackRestCached
{
    const Shell* shell{nullptr};
    int          generation{-1};
    int          tweaksGen{-1};
    za::U32      hash{0};
    za::SizeT    verts{0};
    float        fit[7]{};
    bool         ok{false};
    glm::vec3    restOrigin{0.f};
    glm::mat3    restAxes{1.f};
    glm::vec3    mid{0.f};
    glm::vec3    half{0.f};
    // packWhere's frame on the chest bone for a body out of view (frameOnBone: three walks of the shell's vertices, the
    // same answer every frame for one shell, bone and rest middle; questopt): -2 none made since the rest was made
    int        frameBone{-2};
    glm::vec3  frameMid{0.f};
    PlateFrame frame;
};
za::Vector<PackRestCached> packRestCache;
constexpr za::SizeT maxPackRestCached = 64; // more than the packs worn at once; all dropped when it would hold more

bool packRestMake(const Shell& shell, const PackFit& fit, glm::vec3& restOrigin, glm::mat3& restAxes, glm::vec3& mid, glm::vec3& half);
} // namespace

bool packRest(edict_t* ent, glm::vec3& restOrigin, glm::mat3& restAxes, glm::vec3& mid, glm::vec3& half)
{
    const Shell* s = serverShell(baseOf(ent));
    if (!s)
    {
        return false;
    }
    const PackFit& fit = packFitOf(baseOf(ent));
    // (made once for its shell as it is and its fit: it walked the shell's vertices twice for every wearer a frame)
    const float fitNow[7] =
        {fit.scale.value, fit.x.value, fit.y.value, fit.z.value, fit.pitch.value, fit.yaw.value, fit.roll.value};
    PackRestCached* cached = nullptr;
    for (PackRestCached& c : packRestCache)
    {
        cached = c.shell == s ? &c : cached;
    }
    if (!cached)
    {
        if (packRestCache.size() >= maxPackRestCached)
        {
            packRestCache.clear(); // (keyed by shell address: a session's remade shells would add one each, never used again)
        }
        packRestCache.pushBack(PackRestCached{});
        cached        = &packRestCache.back();
        cached->shell = s;
    }
    if (cached->generation == s->generation && cached->tweaksGen == s->tweaksGen && cached->hash == s->hash &&
        cached->verts == s->verts.size() && !ZA_MEMCMP(cached->fit, fitNow, sizeof(fitNow)))
    {
        restOrigin = cached->restOrigin;
        restAxes   = cached->restAxes;
        mid        = cached->mid;
        half       = cached->half;
        return cached->ok;
    }
    cached->generation = s->generation;
    cached->tweaksGen  = s->tweaksGen;
    cached->hash       = s->hash;
    cached->verts      = s->verts.size();
    ZA_MEMCPY(cached->fit, fitNow, sizeof(fitNow));
    cached->frameBone = -2;
    cached->ok        = packRestMake(*s, fit, cached->restOrigin, cached->restAxes, cached->mid, cached->half);
    restOrigin        = cached->restOrigin;
    restAxes          = cached->restAxes;
    mid               = cached->mid;
    half              = cached->half;
    return cached->ok;
}

namespace
{
bool packRestMake(const Shell& shell, const PackFit& fit, glm::vec3& restOrigin, glm::mat3& restAxes, glm::vec3& mid, glm::vec3& half)
{
    const Shell* s             = &shell;
    const float  turnAngles[3] = {fit.pitch.value, fit.yaw.value, fit.roll.value};
    if (fit.own)
    {
        // (Its own pack: where it was cut out of the model, moved by the fit; its size round its origin.)
        packBoxSized(fit.lo, fit.hi, fit.scale.value, mid, half);
        restOrigin = fit.at + glm::vec3{fit.x.value, fit.y.value, fit.z.value};
        restAxes   = held::axesFromAngles(turnAngles, false);
        return true;
    }
    // At rest: the cuirass's height's span and its middle across; its back the outer face's least x where the pack lies
    // against it (within the pack's height and width there: not the small of the back below it).
    float lo = 1e9f, hi = -1e9f, across = 0.f;
    int   n = 0;
    for (const Vert& v : s->verts)
    {
        const bool on = v.piece == Cuirass && v.layer == 0;
        lo            = on ? za::min(lo, v.p.z) : lo;
        hi            = on ? za::max(hi, v.p.z) : hi;
        across += on ? v.p.y : 0.f;
        n += on ? 1 : 0;
    }
    if (n == 0)
    {
        return false;
    }
    packBoxSized(fit.lo, fit.hi, fit.scale.value, mid, half);
    const float midZ = lo + (hi - lo) * packChest + fit.z.value;
    const float midY = across / static_cast<float>(n) + fit.y.value;
    float       back = 1e9f;
    for (const Vert& v : s->verts)
    {
        const bool on = v.piece == Cuirass && v.layer == 0 && za::abs(v.p.z - midZ) <= half.z &&
                        za::abs(v.p.y - midY) <= half.y;
        back          = on ? za::min(back, v.p.x) : back;
    }
    if (back > 1e8f)
    {
        return false;
    }
    const float k = za::clamp(fit.scale.value, 0.1f, 2.f);
    restOrigin    = glm::vec3{back - fit.hi.x * k + fit.x.value, midY, midZ - mid.z};
    restAxes      = held::axesFromAngles(turnAngles, false);
    return true;
}
} // namespace

int packBone(edict_t* ent)
{
    const char*      base = baseOf(ent);
    const rig2::Rig* rig  = base ? rig2::rigFor(Mod_ForName(base, false)) : nullptr;
    return rig ? rig2::boneByName(*rig, "chest") : -1;
}

bool packWhere(edict_t* ent, glm::vec3& origin, glm::mat3& axes, glm::vec3& mid, glm::vec3& half, bool drawnOk)
{
    glm::vec3 restOrigin;
    glm::mat3 restAxes;
    if (!packRest(ent, restOrigin, restAxes, mid, half))
    {
        return false;
    }
    // It rides the chest bone (the upper back it lies on: the cuirass's own frame is the spine's, which leans less) as the
    // body is drawn now (drawnpose::bone: a live one on the authored rig bent to take a weapon, a ragdoll's chest part)...
    const int      chest = packBone(ent);
    rigpose::Rigid drawn;
    float          scale = 1.f;
    if (drawnOk && chest >= 0 && drawnpose::bone(ent, chest, drawn, scale) != drawnpose::Source::None)
    {
        origin = drawn.pos + drawn.rot * (scale * restOrigin);
        axes   = glm::mat3_cast(drawn.rot) * restAxes;
        mid    = origin + axes * mid;
        return true;
    }
    // ... else (not drawn lately: a dedicated server, out of view) as its frame poses it: its anchors the chest's
    // vertices nearest the pack (hitmodel's pose); the cuirass's if the rig has no chest.
    const Shell* s = serverShell(baseOf(ent));
    PlateFrame   near;
    near.mid               = restOrigin + restAxes * mid;
    PackRestCached* cached = nullptr;
    if (chest >= 0 && vr_hitmodel_points_subset.value != 0.f)
    {
        for (PackRestCached& c : packRestCache)
        {
            cached = c.shell == s ? &c : cached; // (packRest above made or checked it)
        }
    }
    PlateFrame pf;
    if (cached && cached->frameBone == chest && !ZA_MEMCMP(&cached->frameMid, &near.mid, sizeof(near.mid)))
    {
        pf = cached->frame;
    }
    else
    {
        pf = chest >= 0 ? frameOnBone(*s, chest, near) : PlateFrame{};
        if (cached)
        {
            cached->frameBone = chest;
            cached->frameMid  = near.mid;
            cached->frame     = pf;
        }
    }
    pf = pf.ok ? pf : plateFrameOf(*s, Cuirass);
    if (!pf.ok)
    {
        return false;
    }
    glm::vec3 posed[3];
    posedAnchors(ent, *s, pf, posed);
    const glm::mat3 turn = frameFrom(posed[0], posed[1], posed[2]) * glm::transpose(pf.rest);
    origin               = posed[0] + turn * (restOrigin - at(s->body.mdlRest, pf.anchor[0]));
    axes                 = turn * restAxes;
    mid                  = origin + axes * mid;
    return true;
}

} // namespace qvr::agarmor
