// vr_drill_test.cpp -- the drill's self-test (drillgun, docs/vr-port/ROUND28.md "drill"; Misc/quakevr/drill_test.sh).
//
// vr_drill_test <phase>, each ending on "drill_<phase>: N passed, M failed":
//   held     the main hand holds the drill (the chainsaw's id with its second-ammo flag), drawn as progs/v_drill.mdl
//            and not the chainsaw; its names ("drill" in the holsters, "Drill" lying and in the obituaries)
//   measure  the drawn drill against its model: the units a model unit is drawn (the client's and the server's alike),
//            the bit's steps in world units, the muzzle at the pilot's tip, each hotspot on the handlebar's tube
//   face     the player moved (not turned: the mock hand keeps its way) so the bit's line meets a broad wall of the
//            world head-on, the tip 48 units short of it
//   approach the pilot's tip moved to the wall (the player moved along the bit)
//   press    the bit pressed on: the tip at the hole's bottom (called again and again as it bores); `press <gap>`:
//            the tip `gap` units short of the wall (< 0: that far into it)
//   back     stood back at the face's spot; the mock headset's eyes on the hole's mouth, square on (the eye shot)
//   bore     the hole's spheres (drill6): carved, none refused, all done, a radius deep at least, each
//            vr_drill_bore_radius; the drawn bit in the hole; the wall whole round its mouth
//   pierced  the spinning bit drawn into a wall it was pressed into (`pierced held <max>`: held out of it)
//   foe      the nearest living monster put on the bit's tip, its health kept
//   grind    the drill ground it: hurt (or killed), bled; `grind bind`: a tough one bound the bit
//   lying    a lying drill (weapon_drill) is named "Drill"
//   spin     (drillfeel) the spiral bit turning as drawn: `spin reset`, `run`, `bore` (slowed by the wall), `rest`
//   arms     (drillfeel) flat play's arms as drawn: how far stretched, the hands on their wrists
//   through  (drilldecal s0) bored on through a thick wall, a thin one, a corner, the floor, the ceiling: no pocket,
//            no gap, the spheres a radius apart

#include "q_types.h"
#include <string.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/matrix.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "render.h"
#include "console.h"
#include "world.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_backend.hpp"
#include "vr_blastcarve.hpp"
#include "vr_decals.hpp"
#include "vr_drill.hpp"
#include "vr_drillfx.hpp"
#include "vr_drillsound.hpp"
#include "vr_drillspin.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_gunfx.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_flatplay.hpp"
#include "vr_handpose.hpp"
#include "vr_hitmodel.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_notectx.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_seat.hpp"
#include "vr_server.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "tunables/vr_tunables_drill.hpp"

namespace qvr::drill
{
namespace
{

// The model's points (models_src/drill/README.md): the handlebar's top bar (its tube's axis, radius 1.15), from its
// left end to its right; the pilot's tip.
constexpr glm::vec3 barLeft{26.8f, 5.4f, 14.2f};
constexpr glm::vec3 barRight{31.2f, -5.4f, 14.2f};
constexpr glm::vec3 pilotTip{69.4f, 0.f, -3.f};
constexpr int       faceSideSteps = 20;     // face: the bit's line slid up to this many 24-unit steps either side
constexpr float     faceReach     = 1000.f; // the farthest wall face looks for
constexpr float     faceStandOff  = 48.f;   // face: the tip this far short of the wall along the bit

struct DrillTestState
{
    bool      faced{false};
    float     faceRound{12.f};   // face: the wall is flat this far round where the bit's line meets it (wallKind)
    glm::vec3 wallAt{0.f};       // where the faced wall was met
    glm::vec3 wallNormal{0.f};   // its normal (horizontal)
    glm::vec3 standAt{0.f};      // the face's spot
    bool      rough{false};      // face: the wall found is not flat round the hole (none flat in reach)
    bool      holeSet{false};    // back: the hole's mouth found (the bit's line from the approach's spot)
    float     sideBefore[4]{};   // ... the wall's depth round it then (sideDepths)
    glm::vec3 holeAt{0.f};       // ... there
    int       foe{0};            // the foe put on the bit (edict number)
    float     foeHealth{0.f};    // its health then
    float     foeFront{-1000.f}; // its body's front before its centre along the bit (hitmodel; -1000: missed)
    bool      foeTold{false};    // ... said
    float     drawnDeepest{0.f}; // press: the deepest the drawn pilot's tip went past the faced wall's face
    float     drawnPast{0.f};    // ... the farthest past the hole's bottom (that less the hole's depth then)
    float     drawnOver{0.f}; // ... the most of its axis in solid (40 model units back to the tip: a graze on the side)
    Stats     foeStats;       // the grinds' counts then
    int       fxCarves{0};    // committed cuts at fxreset
    Stats     holdStats;      // hold: the counts at its reset
    glm::vec3 throughFrom{0.f}, throughDir{0.f}; // through: the line (the eye, its way)
    bool      throughDeep{false};                // ... into a thick wall (four spheres in, the wall whole round)
    int       throughRefused{0};                 // ... the refused spheres at its start
};
DrillTestState dts; // seat-shared: the test's state (one local game)

[[nodiscard]] edict_t* testPlayer()
{
    return sv.active ? progs::localPlayer() : nullptr;
}

[[nodiscard]] float distToSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab = b - a;
    const float     t  = glm::clamp(glm::dot(p - a, ab) / za::max(glm::dot(ab, ab), 1e-6f), 0.f, 1.f);
    return glm::distance(p, a + ab * t);
}

// The player stood at `at` (his origin), facing `yaw`, still.
void placePlayer(edict_t* p, const glm::vec3& at, float yaw, float pitch)
{
    p->v.origin[0]   = at.x;
    p->v.origin[1]   = at.y;
    p->v.origin[2]   = at.z;
    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
    p->v.angles[0] = p->v.v_angle[0] = pitch;
    p->v.angles[1] = p->v.v_angle[1] = yaw;
    p->v.angles[2] = p->v.v_angle[2] = 0.f;
    p->v.fixangle                    = 1.f;
    SV_LinkEdict(p, false);
}

// The main hand's drill on the server: its hand and its tip.
[[nodiscard]] bool serverBit(edict_t* p, glm::vec3& hand, glm::vec3& tip)
{
    const auto& f = progs::fields();
    if (f.handpos < 0 || f.muzzlepos < 0)
    {
        return false;
    }
    hand = progs::fieldVec(p, f.handpos);
    tip  = progs::fieldVec(p, f.muzzlepos);
    return glm::distance(hand, tip) > 1.f;
}

// A wall the bit's line meets ahead of the player's tip along `fwd` (horizontal): the distance from the tip.
// (From the hand: a tip already in the wall meets its face, behind the tip: a negative distance.)
[[nodiscard]] bool wallAhead(edict_t* p, const glm::vec3& hand, const glm::vec3& tip, const glm::vec3& dir, float& dist)
{
    const glm::vec3 end = tip + dir * 256.f;
    const trace_t   tr  = worldtrace::serverLine(hand, end, p, MOVE_NOMONSTERS);
    if (tr.fraction >= 1.f || tr.allsolid || tr.startsolid)
    {
        return false;
    }
    dist = glm::dot(geom::vec(tr.endpos) - tip, dir);
    return true;
}

// The player moved along his facing so the main hand's tip ends `gap` units short of what the bit's line meets.
[[nodiscard]] bool moveTipTo(edict_t* p, float gap, float& moved)
{
    glm::vec3 hand, tip;
    float     dist = 0.f;
    if (!serverBit(p, hand, tip))
    {
        return false;
    }
    const glm::vec3 dir = glm::normalize(tip - hand);
    glm::vec3       fwd{dir.x, dir.y, 0.f};
    if (glm::length(fwd) < 0.3f || !wallAhead(p, hand, tip, dir, dist))
    {
        return false;
    }
    fwd                    = glm::normalize(fwd);
    moved                  = (dist - gap) / glm::dot(dir, fwd);
    const glm::vec3 origin = geom::vec(p->v.origin) + fwd * moved;
    placePlayer(p, origin, p->v.v_angle[1], p->v.v_angle[0]);
    return true;
}

// A wall of the world the bit can bore: 0 not (no texture, or sky); 1 rough (a ledge or a block's edge within 12
// units of `at`); 2 about flat (3 units) for 12 units round it (the widest step's hole is 5 across: a clean eye shot).
[[nodiscard]] int wallKind(edict_t* p, const glm::vec3& at, const glm::vec3& n)
{
    char tex[16];
    if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{n}, tex) || !q_strncasecmp(tex, "sky", 3))
    {
        return 0;
    }
    const glm::vec3 side = glm::normalize(glm::cross(n, glm::vec3{0.f, 0.f, 1.f}));
    bool            flat = true;
    const float     r    = dts.faceRound; // (flataim: wider, so the crosshair's ray beside the bit meets the same face)
    for (const glm::vec3 off : {side * r, side * -r, glm::vec3{0.f, 0.f, r}, glm::vec3{0.f, 0.f, -r}})
    {
        const glm::vec3 s  = at + n * 48.f + off;
        const trace_t   t2 = worldtrace::serverLine(s, s - n * 64.f, p, MOVE_NOMONSTERS);
        if (t2.ent && t2.ent != qcvm->edicts)
        {
            return 0; // (a button, a door by it: the bit would grind that, not bore the world)
        }
        flat = flat && t2.fraction < 1.f && za::abs(t2.fraction * 64.f - 48.f) < 3.f &&
               glm::dot(geom::vec(t2.plane.normal), n) > 0.95f;
    }
    return flat ? 2 : 1;
}

// A wall the bit can be put to, the bit's way as it is now (the mock hand keeps its own way in the play space: turning
// the player does not aim it, 2026-12-11): the bit's line, slid sideways up to 480 units either way (faceReach
// long), meets a wall that faces it head-on (its normal within 14 degrees of against it); for each, the player moved (his height
// kept) so the bit's tip is faceStandOff units short of it along the bit, then the bit's own line traced from the hand
// there: it must meet that wall's broad, textured face, the player's box free. The nearest such spot taken.
[[nodiscard]] bool face(edict_t* p, testkit::Tally& t, const char* name)
{
    glm::vec3 hand, tip;
    if (!t.check(serverBit(p, hand, tip), name, "the main hand's tip on the server"))
    {
        return false;
    }
    const glm::vec3 dir    = glm::normalize(tip - hand);
    const glm::vec3 origin = geom::vec(p->v.origin);
    glm::vec3       bitWay{dir.x, dir.y, 0.f};
    if (!t.check(glm::length(bitWay) > 0.7f, name, "the bit held about level"))
    {
        return false;
    }
    bitWay               = glm::normalize(bitWay);
    const glm::vec3 side = glm::normalize(glm::cross(bitWay, glm::vec3{0.f, 0.f, 1.f}));
    float           best = 1e9f;
    int             rejected[4]{};
    for (int i = 0; i < 2 * faceSideSteps + 1; i++)
    {
        // The bit's line slid sideways (0, then 24 units either side, 48, ...: the player's room crossed, not a wall).
        const float     sideways = static_cast<float>((i + 1) / 2 * (i % 2 ? 1 : -1)) * 24.f;
        const glm::vec3 slide    = side * sideways;
        const glm::vec3 from{origin.x, origin.y, tip.z};
        if (worldtrace::serverLine(from, from + slide, p, MOVE_NOMONSTERS).fraction < 1.f)
        {
            rejected[0]++;
            continue;
        }
        // (level from the tip: the bit itself dips a little, and over faceReach its line would meet the floor)
        const trace_t   tr = worldtrace::serverLine(tip + slide, tip + slide + bitWay * faceReach, p, MOVE_NOMONSTERS);
        const glm::vec3 n  = geom::vec(tr.plane.normal);
        if (tr.fraction >= 1.f || tr.allsolid || tr.startsolid || za::abs(n.z) > 0.1f || glm::dot(n, bitWay) > -0.97f ||
            (tr.ent && tr.ent != qcvm->edicts))
        {
            rejected[0]++;
            if (i < 3)
            {
                Con_Printf("drill_face: slid %.0f: the bit's line %.3f%s%s, normal %.2f %.2f %.2f, %s\n",
                           sideways,
                           tr.fraction,
                           tr.startsolid ? " started solid" : "",
                           tr.allsolid ? " all solid" : "",
                           n.x,
                           n.y,
                           n.z,
                           tr.ent ? PR_GetString(tr.ent->v.classname) : "nothing");
            }
            continue;
        }
        // The player moved so the tip is faceStandOff short of the wall along the bit (his height kept).
        const glm::vec3 wall  = geom::vec(tr.endpos);
        const float     along = glm::dot(wall - tip - slide, n) / glm::dot(dir, n) - faceStandOff; // the tip's move
        glm::vec3       shift = slide + glm::vec3{dir.x * along, dir.y * along, 0.f};
        const float     moved = za::abs(sideways) + za::abs(along);
        if (moved >= best)
        {
            continue;
        }
        // The bit's own line (it dips: where it meets the wall may be a step of it nearer or farther): the player moved
        // on along it till the tip is faceStandOff short of what it meets (a few tries).
        trace_t bit{};
        for (int k = 0; k < 4; k++)
        {
            bit = worldtrace::serverLine(hand + shift, tip + shift + dir * (faceStandOff + 64.f), p, MOVE_NOMONSTERS);
            const float off = glm::distance(geom::vec(bit.endpos), tip + shift) - faceStandOff;
            if (bit.fraction >= 1.f || bit.startsolid || za::abs(off) < 1.f)
            {
                break;
            }
            shift += glm::vec3{dir.x, dir.y, 0.f} * off;
        }
        const glm::vec3 at = origin + shift;
        vec3_t          s{at.x, at.y, at.z};
        const trace_t   box = SV_Move(s, p->v.mins, p->v.maxs, s, MOVE_NOMONSTERS, p);
        const glm::vec3 hit = geom::vec(bit.endpos);
        if (box.startsolid || box.allsolid || bit.fraction >= 1.f || bit.startsolid ||
            glm::dot(geom::vec(bit.plane.normal), n) < 0.99f || (bit.ent && bit.ent != qcvm->edicts) ||
            za::abs(glm::distance(hit, tip + shift) - faceStandOff) > 4.f)
        {
            rejected[2]++;
            Con_Printf(
                "drill_face: ray %d: the wall at %.0f %.0f %.0f; the player to %.0f %.0f %.0f: box %s, the bit's "
                "line %.2f (%s) to %.0f %.0f %.0f, %.1f past the tip\n",
                i,
                wall.x,
                wall.y,
                wall.z,
                at.x,
                at.y,
                at.z,
                box.startsolid || box.allsolid ? "stuck" : "free",
                bit.fraction,
                bit.startsolid ? "started solid" : "clear",
                hit.x,
                hit.y,
                hit.z,
                glm::distance(hit, tip + shift));
            continue;
        }
        // (a flat wall wanted; the nearest rough one only when no flat one is in reach)
        const int   kind = wallKind(p, hit, n);
        const float cost = moved + (kind == 2 ? 0.f : 1e5f);
        if (kind == 0 || cost >= best)
        {
            rejected[1] += kind == 0 ? 1 : 0;
            continue;
        }
        best           = cost;
        dts.rough      = kind != 2;
        dts.wallAt     = hit;
        dts.wallNormal = n;
        dts.standAt    = at;
    }
    if (!t.check(best < 1e9f, name, "a wall of the world facing the bit, room before it"))
    {
        Con_Printf(
            "drill_face: from %.0f %.0f %.0f, the bit's way %.2f %.2f: %d none or not facing it, %d not textured "
            "or sky, %d no room or the bit's line misses\n",
            origin.x,
            origin.y,
            origin.z,
            bitWay.x,
            bitWay.y,
            rejected[0],
            rejected[1],
            rejected[2]);
        return false;
    }
    dts.faced = true;
    placePlayer(p, dts.standAt, p->v.v_angle[1], p->v.v_angle[0]);
    char tex[16];
    (void)geomod::textureAt(glm::dvec3{dts.wallAt}, glm::dvec3{dts.wallNormal}, tex);
    Con_Printf(
        "drill_face: the wall at %.0f %.0f %.0f (normal %.2f %.2f, %s, %s); the player moved %.0f units to %.0f %.0f "
        "%.0f\n",
        dts.wallAt.x,
        dts.wallAt.y,
        dts.wallAt.z,
        dts.wallNormal.x,
        dts.wallNormal.y,
        tex,
        dts.rough ? "rough" : "flat",
        dts.rough ? best - 1e5f : best,
        dts.standAt.x,
        dts.standAt.y,
        dts.standAt.z);
    return true;
}

// The held drill as drawn: its model point `p` in the world, and back.
struct DrawnFrame
{
    glm::vec3 o{0.f};
    glm::mat3 m{1.f};
};
[[nodiscard]] DrawnFrame drawnFrame(const view::ViewEntity& ve)
{
    DrawnFrame f;
    f.o = view::modelPoint(ve, glm::vec3{0.f});
    f.m = glm::mat3{view::modelPoint(ve, {1.f, 0.f, 0.f}) - f.o,
                    view::modelPoint(ve, {0.f, 1.f, 0.f}) - f.o,
                    view::modelPoint(ve, {0.f, 0.f, 1.f}) - f.o};
    return f;
}

void measure(testkit::Tally& t, const char* name)
{
    const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
    if (!t.check(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill), name, "the drill drawn"))
    {
        return;
    }
    const DrawnFrame df = drawnFrame(*ve);
    const float      kc = glm::length(df.m[0]);
    edict_t*         p  = testPlayer();
    glm::vec3        hand, tip;
    const bool       sb = p && serverBit(p, hand, tip);
    const float      ks = unitsPerModelUnit(sb ? glm::distance(hand, tip) : 0.f);
    Con_Printf("drill_measure: a model unit is drawn %.4f units (the client), %.4f (the server's bore)\n", kc, ks);
    t.check(za::abs(kc - ks) < 0.02f * kc, name, "the server's scale the drawn drill's");
    int            n  = 0;
    const BitStep* st = bitSteps(n);
    for (int i = 0; i < n; i++)
    {
        Con_Printf(
            "drill_measure: step %d: %.1f..%.1f back from the tip, radius %.2f (model) = %.2f units, %.1f cm "
            "across\n",
            i,
            st[i].from,
            st[i].to,
            st[i].radius,
            st[i].radius * ks,
            st[i].radius * ks * 2.f / units::metresToUnits() * 100.f);
    }
    if (sb)
    {
        const float off = glm::distance(tip, view::modelPoint(*ve, pilotTip));
        Con_Printf("drill_measure: the server's muzzle %.2f units from the drawn pilot's tip\n", off);
        t.check(off < 1.5f, name, "the muzzle at the drawn pilot's tip");
    }
    // The hotspots: in the model's space, on the handlebar's top bar (within its tube's radius and a little).
    const glm::mat3 inv   = glm::inverse(df.m);
    int             grips = 0;
    for (int i = 0; i < weapons::maxHotspots; i++)
    {
        const view::WeaponHotspot h = view::weaponHotspot(HAND_MAIN, i);
        if (!h.type)
        {
            continue;
        }
        const glm::vec3 pm  = inv * (h.pos - df.o);
        const float     off = distToSegment(pm, barLeft, barRight);
        Con_Printf("drill_measure: hotspot %d (type %d) at %.2f %.2f %.2f (model), %.2f off the handlebar's axis\n",
                   i + 1,
                   h.type,
                   pm.x,
                   pm.y,
                   pm.z,
                   off);
        t.check(off < 1.6f, name, "a hotspot on the handlebar's top bar");
        grips++;
    }
    t.check(grips >= 1, name, "a hotspot on the drill");
    // The holding fist on the rear D-handle: its drawn fist on the grip bar's axis (x 0, y 0 in the model, the bar
    // radius 1.4), between its ends (z -4.4 .. 4.4).
    view::WeaponFrame   wf;
    const hands::State& hs = hands::current();
    if (t.check(hs.valid && view::weaponFrame(hs, HAND_MAIN, wf), name, "the main hand's weapon frame"))
    {
        const glm::vec3 fm{glm::inverse(wf.modelToWorld) * glm::vec4{wf.fist, 1.f}};
        const float     off = glm::length(glm::vec2{fm.x, fm.y});
        Con_Printf("drill_measure: the fist at %.2f %.2f %.2f (model), %.2f off the rear grip's axis\n", fm.x, fm.y, fm.z, off);
        t.check(off < 1.4f && za::abs(fm.z) < 4.4f, name, "the fist on the rear D-handle's grip");
    }
}

[[nodiscard]] edict_t* nearestFoe(edict_t* p)
{
    edict_t* best  = nullptr;
    float    bestD = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->v.origin), geom::vec(p->v.origin));
        if (d < bestD)
        {
            bestD = d;
            best  = e;
        }
    }
    return best;
}

// The hole's sides' lines (drill6): this far off its axis, past its spheres' facets (an 18-facet polyhedron round
// the sphere reaches 1.25 radii) and 2 more.
[[nodiscard]] float sideOff()
{
    return vr_drill_bore_radius.value * 1.3f + 2.f;
}

// The wall's depth (units in from its face's plane; 4 at most) right, left, above and below the hole's mouth, sideOff
// off its axis (lines in from 8 units out).
void sideDepths(edict_t* p, float (&out)[4], bool say = false)
{
    const glm::vec3 n    = dts.wallNormal;
    const glm::vec3 side = glm::normalize(glm::cross(n, glm::vec3{0.f, 0.f, 1.f}));
    const float     r    = sideOff();
    const glm::vec3 offs[4]{side * r, side * -r, glm::vec3{0.f, 0.f, r}, glm::vec3{0.f, 0.f, -r}};
    for (int i = 0; i < 4; i++)
    {
        const glm::vec3 a  = dts.holeAt + n * 8.f + offs[i];
        const trace_t   tr = worldtrace::serverLine(a, a - n * 12.f, p, MOVE_NOMONSTERS);
        out[i]             = tr.fraction * 12.f - 8.f;
        if (say)
        {
            Con_Printf("drill_side: %d hit %s at %.1f %.1f %.1f\n",
                       i,
                       tr.ent ? PR_GetString(tr.ent->v.classname) : "nothing",
                       tr.endpos[0],
                       tr.endpos[1],
                       tr.endpos[2]);
        }
    }
}

// drillburn s1 ("Whatever the other weapons do"): the held chainsaw's or drill's cut of another player against a gun's
// shot (T_Damage) and a sword's blow (T_Damage_VRMelee) of the same hand, in every mode. The other player is stood on the
// bit; the game's rules set as each mode's (deathmatch, coop and teamplay are the game's globals; a team is .steam).
struct PvpMode
{
    const char* name;
    float       deathmatch, coop, teamplay;
    bool        sameTeam, hurts;
};
// clang-format off
constexpr PvpMode pvpModes[] = {
    {"co-op (splitscreen, online)",              0.f, 1.f, 0.f, true,  true},
    {"co-op, teamplay 1 (no friendly fire)",     0.f, 1.f, 1.f, true,  false},
    {"co-op, teamplay 2 (friendly fire)",        0.f, 1.f, 2.f, true,  true},
    {"deathmatch",                               1.f, 0.f, 0.f, false, true},
    {"deathmatch, teamplay 1, his own team",     1.f, 0.f, 1.f, true,  false},
    {"deathmatch, teamplay 1, the other team",   1.f, 0.f, 1.f, false, true},
    {"deathmatch, teamplay 2, his own team",     1.f, 0.f, 2.f, true,  true},
};
// clang-format on

[[nodiscard]] edict_t* otherPlayer(edict_t* p)
{
    for (int i = 1; i <= svs.maxclients; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e != p && !e->free && svs.clients[i - 1].active && e->v.health > 0.f)
        {
            return e;
        }
    }
    return nullptr;
}

// One blow of `fn` (T_Damage, T_Damage_VRMelee: targ, inflictor, attacker, damage; VR_Chainsaw_Cut: the hand) by `p`.
void pvpBlow(const func_t fn, edict_t* p, edict_t* other, const bool cut)
{
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(p);
    if (cut)
    {
        G_FLOAT(OFS_PARM0) = 1.f; // cVR_MainHand
    }
    else
    {
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(other);
        G_INT(OFS_PARM1)   = EDICT_TO_PROG(p);
        G_INT(OFS_PARM2)   = EDICT_TO_PROG(p);
        G_FLOAT(OFS_PARM3) = 10.f;
    }
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

void pvp(testkit::Tally& t, const char* name, edict_t* p, const bool kill)
{
    const progs::ServerVm vm;
    edict_t*              other  = otherPlayer(p);
    const func_t          fns[3] = {progs::findFunction("T_Damage"),
                                    progs::findFunction("T_Damage_VRMelee"),
                                    progs::findFunction("VR_Chainsaw_Cut")};
    const int             steam  = progs::fields().steam;
    glm::vec3             hand, tip;
    if (!t.check(other != nullptr, name, "another living player") || !t.check(serverBit(p, hand, tip), name, "the bit") ||
        !t.check(fns[0] && fns[1] && fns[2] && steam >= 0, name, "the game's functions"))
    {
        return;
    }
    const bool      drill = static_cast<int>(progs::fieldFloat(p, progs::fields().weaponflags)) & 1;
    const char*     what  = drill ? "drill" : "chainsaw";
    const glm::vec3 dir   = glm::normalize(tip - hand);
    // (the other player's box 6 units onto the tip, the bit at his chest's height)
    glm::vec3 at            = tip + dir * (other->v.maxs[0] - 6.f);
    at.z                    = tip.z - 8.f;
    const int   flagsWas[2] = {static_cast<int>(p->v.flags), static_cast<int>(other->v.flags)};
    const float was[3]      = {pr_global_struct->deathmatch, pr_global_struct->coop, pr_global_struct->teamplay};
    const float teamWas[2]  = {progs::fieldFloat(p, steam), progs::fieldFloat(other, steam)};
    VectorCopy(&at.x, other->v.origin);
    other->v.velocity[0] = other->v.velocity[1] = other->v.velocity[2] = 0.f;
    SV_LinkEdict(other, false);
    p->v.flags            = static_cast<float>(flagsWas[0] & ~FL_GODMODE);
    other->v.flags        = static_cast<float>(flagsWas[1] & ~FL_GODMODE);
    const float ownHealth = p->v.health;
    const Stats before    = stats();
    for (const PvpMode& m : pvpModes)
    {
        pr_global_struct->deathmatch    = m.deathmatch;
        pr_global_struct->coop          = m.coop;
        pr_global_struct->teamplay      = m.teamplay;
        progs::fieldFloat(p, steam)     = 1.f;
        progs::fieldFloat(other, steam) = m.sameTeam ? 1.f : 2.f;
        bool hurt[3];
        for (int w = 0; w < 3; w++)
        {
            other->v.health     = 100.f;
            other->v.armorvalue = 0.f;
            pvpBlow(fns[w], p, other, w == 2);
            hurt[w] = other->v.health < 100.f;
        }
        Con_Printf("drill_pvp: %s: a gun %s, a sword %s, the %s %s\n",
                   m.name,
                   hurt[0] ? "hurts" : "spares",
                   hurt[1] ? "hurts" : "spares",
                   what,
                   hurt[2] ? "hurts" : "spares");
        t.check(hurt[0] == m.hurts && hurt[1] == m.hurts, name, va("%s: the gun and the sword as the mode's rule", m.name));
        t.check(hurt[2] == hurt[0] && hurt[2] == hurt[1], name, va("%s: the %s as the gun and the sword", m.name, what));
    }
    pr_global_struct->deathmatch    = was[0];
    pr_global_struct->coop          = was[1];
    pr_global_struct->teamplay      = was[2];
    progs::fieldFloat(p, steam)     = teamWas[0];
    progs::fieldFloat(other, steam) = teamWas[1];
    const Stats& after              = stats();
    t.check(p->v.health == ownHealth, name, "the holder's own body never cut");
    if (drill)
    {
        t.check(after.grinds > before.grinds && after.bled > before.bled, name, "the drill's cuts of him bled");
        t.check(after.binds == before.binds, name, "the drill binds no player");
    }
    other->v.health = kill ? 1.f : 100.f;
    if (kill)
    {
        // (as the game is: co-op) the cut that kills him: dead, by the holder (the obituary is the other weapons')
        pvpBlow(fns[2], p, other, true);
        t.check(other->v.health <= 0.f && other->v.deadflag != 0.f, name, va("the %s kills him", what));
    }
    p->v.flags = static_cast<float>(flagsWas[0]);
    if (!kill)
    {
        other->v.flags = static_cast<float>(flagsWas[1]);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// drilldecal s0: boring on through what a line from the player's eye meets -- a thick wall, a thin one, a corner, the
// floor, the ceiling. `through start <kind> [push]`: the line found (walls: the nearest such with room behind it over
// a fan of level rays; thick: 40 units or more)
// and the bit put on it (drill::Stats::lineOn), its tip pressed `push` units in; `through check <spheres>` once the
// drill said "the line's end": no closed pocket (every sphere's centre open, the line clear from the eye into the
// last), no gap (every ray from the hole stops on something drawn), the spheres a radius apart (as many a metre as a
// bit pushed in at a hand's pace made before the hold), each as wide as vr_drill_bore_radius.
struct ThroughHit
{
    bool      ok{false};
    glm::vec3 at{0.f}, n{0.f};
    float     dist{0.f};
    float     thick{0.f}; // solid along the line past `at` (128: that or more)
};

[[nodiscard]] bool solidAt(const glm::vec3& v)
{
    vec3_t q{v.x, v.y, v.z};
    return SV_PointContents(q) == CONTENTS_SOLID;
}

[[nodiscard]] ThroughHit throughRay(edict_t* p, const glm::vec3& o, const glm::vec3& d)
{
    ThroughHit    h;
    const trace_t tr = worldtrace::serverLine(o, o + d * 1024.f, p, MOVE_NOMONSTERS);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f || (tr.ent && tr.ent != qcvm->edicts))
    {
        return h;
    }
    h.at = geom::vec(tr.endpos);
    h.n  = geom::vec(tr.plane.normal);
    char tex[16];
    if (!geomod::textureAt(glm::dvec3{h.at}, glm::dvec3{h.n}, tex) || !q_strncasecmp(tex, "sky", 3))
    {
        return h;
    }
    h.ok    = true;
    h.dist  = glm::distance(o, h.at);
    h.thick = 128.f;
    for (float k = 2.f; k < 128.f; k += 2.f)
    {
        if (!solidAt(h.at + d * k))
        {
            h.thick = k;
            break;
        }
    }
    return h;
}

void throughStart(testkit::Tally& t, const char* name, edict_t* p, const char* kind, const float push)
{
    const glm::vec3 o = geom::vec(p->v.origin) + geom::vec(p->v.view_ofs);
    const float     r = za::max(1.f, vr_drill_bore_radius.value);
    glm::vec3       d{0.f, 0.f, -1.f};
    ThroughHit      best;
    if (!strcmp(kind, "floor") || !strcmp(kind, "ceiling"))
    {
        d.z  = kind[0] == 'f' ? -1.f : 1.f;
        best = throughRay(p, o, d);
    }
    else
    {
        const bool thick = !strcmp(kind, "thick"), thin = !strcmp(kind, "thin"), corner = !strcmp(kind, "corner");
        ThroughHit prev;
        for (int i = 0; i <= 720; i++) // (half degrees)
        {
            const float      a = glm::radians(static_cast<float>(i) * 0.5f);
            const glm::vec3  dir{glm::cos(a), glm::sin(a), 0.f};
            const ThroughHit h = throughRay(p, o, dir);
            if (h.ok && (!best.ok || h.dist < best.dist))
            {
                const float on = -glm::dot(h.n, dir);
                // (walls with room behind them: the map's outer shell is bedrock past its 16 units, which never gives)
                if ((thick && h.thick >= 40.f && h.thick < 128.f && on > 0.94f) ||
                    (thin && h.thick > 2.f && h.thick <= 24.f && on > 0.9f))
                {
                    best = h;
                    d    = dir;
                }
                else if (corner && prev.ok && h.thick < 128.f && prev.thick < 128.f && glm::dot(h.n, prev.n) < 0.3f &&
                         glm::distance(h.at, prev.at) < 6.f)
                {
                    // (two faces meeting between this ray and the last: the line at their edge)
                    const glm::vec3  edge = glm::normalize((h.at + prev.at) * 0.5f - o);
                    const ThroughHit e    = throughRay(p, o, edge);
                    if (e.ok)
                    {
                        best = e;
                        d    = edge;
                    }
                }
            }
            prev = h;
        }
    }
    Stats& s = stats();
    s.lineOn = false;
    if (!t.check(best.ok, name, "a place of that kind in sight"))
    {
        return;
    }
    dts.throughFrom    = o;
    dts.throughDir     = d;
    dts.throughDeep    = best.thick >= 3.5f * r;
    dts.throughRefused = s.refused;
    s.centreCount      = 0;
    s.lineDone         = false;
    for (int k = 0; k < 3; k++)
    {
        s.lineFrom[k] = o[k];
        s.lineDir[k]  = d[k];
    }
    s.linePush = push;
    // (the line's end: the wall's far side; with no room behind within 128 units, the ground: four spheres in)
    s.lineMost = best.dist + (best.thick < 128.f ? best.thick : r * 3.5f) + 1.f;
    s.lineOn   = true;
    Con_Printf(
        "drill_through: start %s: the eye %.0f %.0f %.0f, the line %.2f %.2f %.2f meets it %.1f on (normal %.2f "
        "%.2f %.2f), %s%.0f thick; pushed %.0f in\n",
        kind,
        o.x,
        o.y,
        o.z,
        d.x,
        d.y,
        d.z,
        best.dist,
        best.n.x,
        best.n.y,
        best.n.z,
        best.thick >= 128.f ? "over " : "",
        best.thick,
        push);
}

void throughCheck(testkit::Tally& t, const char* name, edict_t* p, const int want)
{
    Stats& s          = stats();
    s.lineOn          = false;
    const float     r = za::max(1.f, vr_drill_bore_radius.value);
    const int       n = s.centreCount;
    const glm::vec3 o = dts.throughFrom, d = dts.throughDir;
    const auto      centre = [&](int i) { return geom::vec(s.centres[i]); };
    // (a stall: what the bit did, each change)
    whyDump(!t.check(s.lineDone, name, "bored on to the line's end") || vr_debug_chainsaw.value != 0.f);
    t.check(n >= want, name, "as many spheres as the wall takes");
    t.check(s.refused == dts.throughRefused, name, "no sphere refused");
    if (n < 1)
    {
        return;
    }
    // The spheres a radius apart; as many a metre as before.
    float low = 1e9f, high = 0.f, off = 0.f;
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 c = centre(i) - o;
        off               = za::max(off, glm::length(c - d * glm::dot(c, d)));
        if (i > 0)
        {
            const float gap = glm::distance(centre(i), centre(i - 1));
            low             = za::min(low, gap);
            high            = za::max(high, gap);
        }
    }
    const float before = units::metresToUnits() / r;
    const float now = n > 1 ? static_cast<float>(n - 1) / glm::distance(centre(0), centre(n - 1)) * units::metresToUnits()
                            : before;
    t.check(off < 0.5f, name, "every sphere's centre on the bit's line");
    if (n > 1)
    {
        t.check(low > r - 3.f && high < r + 3.f, name, "the spheres a radius apart");
        t.check(za::abs(now - before) < before * 0.1f, name, "as many spheres a metre as before");
    }
    // No closed pocket: each centre open, the line clear from the eye to half a radius past the last one.
    int closed = 0;
    for (int i = 0; i < n; i++)
    {
        closed += solidAt(centre(i) + d * 1.f) ? 1 : 0;
    }
    const trace_t way = worldtrace::serverLine(o, centre(n - 1) + d * (r * 0.5f), p, MOVE_NOMONSTERS);
    t.check(closed == 0, name, "every sphere's centre open");
    t.check(!way.startsolid && way.fraction >= 1.f, name, "the bit's line clear from the eye into the last sphere (no pocket)");
    // The size: 0.75 of the radius off the line everywhere open; in a thick wall 1.4 radii off it still solid.
    const glm::vec3 u = glm::normalize(
        glm::cross(d, za::abs(d.z) > 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 0.f, 1.f}));
    const glm::vec3 v      = glm::cross(d, u);
    int             narrow = 0, wide = 0;
    for (int i = 0; i < n; i++)
    {
        for (const glm::vec3 side : {u, -u, v, -v})
        {
            narrow += solidAt(centre(i) + d * (r * 0.3f) + side * (r * 0.75f)) ? 1 : 0;
            wide += dts.throughDeep && !solidAt(centre(i) + d * (r * 0.3f) + side * (r * 1.4f)) ? 1 : 0;
        }
    }
    t.check(narrow == 0, name, "each sphere as wide as the bore's radius");
    // (`wide`: said only -- what is 1.4 radii off the line is the map's: a ceiling's recess, a floor's step)
    // No gap: what a ray from the hole meets is drawn.
    int        rays = 0;
    glm::dvec3 gapAt{0.0};
    const int  gaps = geomod::craterGaps(glm::dvec3{centre(0) + d * 2.f},
                                         glm::dvec3{centre(n - 1) + d * (r * 0.5f)},
                                         p,
                                         96.0,
                                         rays,
                                         gapAt);
    if (gaps > 0)
    {
        Con_Printf("drill_through: the first gap at %.1f %.1f %.1f\n", gapAt.x, gapAt.y, gapAt.z);
    }
    t.check(rays > 100 && gaps == 0, name, "every ray from the hole stops on something drawn (no gap)");
    Con_Printf(
        "drill_through: %d spheres, %d refused, %.1f..%.1f apart (radius %.0f), %.2f a metre (before %.2f), %.2f off "
        "the line; %d closed, the line %s; %d narrow, %d wide; %d gaps of %d rays\n",
        n,
        s.refused - dts.throughRefused,
        n > 1 ? low : 0.f,
        high,
        r,
        now,
        before,
        off,
        closed,
        !way.startsolid && way.fraction >= 1.f ? "clear" : "blocked",
        narrow,
        wide,
        gaps,
        rays);
}

QVR_DEBUG_CMD void test_f()
{
    const char*    phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    char           name[48];
    testkit::Tally t;
    q_snprintf(name, sizeof(name), "drill_%s", phase);
    if (!strcmp(phase, "remote"))
    {
        // Multiplayer, on a remote client: another player's drill seen boring (his avatar's gun's flags), its debris.
        const Stats& rs = stats();
        Con_Printf("drill_remote: %d frames another player's drill bored, %d of its debris thrown here\n",
                   rs.remoteBoring,
                   rs.remoteDebris);
        t.check(rs.remoteBoring > 0, name, "another player's drill seen boring");
        t.check(rs.remoteDebris > 0, name, "its debris thrown here");
        // drillfx: his drill's grinding effects, the hole's carves' bursts and his bit's heat, here.
        const drillfx::Stats& f = drillfx::stats();
        Con_Printf("drill_remote: fx %d frames, %d made, %d bursts (%d made), his bit's heat %.2f\n",
                   f.remoteFrames,
                   f.remoteMade,
                   f.bursts,
                   f.burstMade,
                   f.peakRemoteHeat);
        t.check(f.remoteFrames > 0 && f.remoteMade > 0, name, "his drill's grinding effects made here");
        t.check(f.bursts > 0 && f.burstMade > 0, name, "his hole's carves burst here");
        t.check(f.peakRemoteHeat > 0.f, name, "his drill's bit heated here");
        // drillsound: his drill's motor and grind heard from him (its layers up, here)
        const drillsound::Probe ds = drillsound::probe(HAND_MAIN);
        Con_Printf("drill_remote: %d frames another player's drill's layers up, %d grinding\n",
                   ds.remoteFrames,
                   ds.remoteGrind);
        t.check(ds.remoteFrames > 0, name, "another player's drill's motor heard here");
        t.check(ds.remoteGrind > 0, name, "... and its grind on the wall");
        // drillfeel: his spiral bit seen turning here
        float turned = 0.f;
        for (int e = 1; e <= cl.maxclients && e <= MAX_SCOREBOARD; e++)
        {
            turned += e != cl.viewentity ? drillspin::probe(e, HAND_MAIN).turned + drillspin::probe(e, HAND_OFF).turned : 0.f;
        }
        Con_Printf("drill_remote: another player's bit turned %.0f degrees here\n", turned);
        t.check(turned > 360.f, name, "another player's bit seen turning");
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "pit"))
    {
        const char* what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        if (!strcmp(what, "hole") || !strcmp(what, "end"))
        {
            // drillfloor f1 (the picture of the moment the hole takes the pit's place): `pit hole` bores the
            // drill's sphere where `vr_decal_carve_test pit <progress>` laid its pit; `pit end` takes that pit
            // away as the drill does once the wall's face is gone.
            glm::vec3 centre, normal;
            if (!decals::carveTestSpot(centre, normal))
            {
                Con_Printf("drill_pit: vr_decal_carve_test pit <progress> first\n");
                return;
            }
            if (what[0] == 'e')
            {
                decals::drillPitEnd(-9, true);
                return;
            }
            geomod::prepare();
            const blastcarve::Outcome o = blastcarve::bore(glm::dvec3{centre},
                                                           glm::dvec3{normal},
                                                           za::max(1.f, vr_drill_bore_radius.value));
            Con_Printf("drill_pit: the hole at %.1f %.1f %.1f: %s\n", centre.x, centre.y, centre.z, blastcarve::outcomeName(o));
            return;
        }
        // mp_drill, on the host and on a remote client: the pits the held spots were given here (your own bit's,
        // another player's copy's), gone with their holes; the last one's place (the same on every client).
        const drillfx::Stats& f = drillfx::stats();
        Con_Printf("drill_pit: %d frames, %d left, %d gone, the last at %.1f %.1f %.1f\n",
                   f.pitFrames,
                   f.pitLeft,
                   f.pitGone,
                   f.pitAt[0],
                   f.pitAt[1],
                   f.pitAt[2]);
        t.check(f.pitFrames > 0, name, "a held spot's pit laid here");
        t.check(f.pitGone >= 1, name, "a pit gone with the wall's face (the hole in its place)");
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "spin"))
    {
        // drillfeel: the main hand's spiral bit turning as drawn (vr_drillspin.cpp). `spin reset`: from here; `spin
        // run`: at its speed, drawn between two of its spin frames, never far in a frame; `spin bore`: a wall pushed
        // into slowed it since; `spin rest`: let go, it ran down and stopped where its still frame has it.
        const char*             what = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const drillspin::Probe  sp   = drillspin::probe(cl.viewentity, HAND_MAIN);
        const float             rate = vr_drill_spin_rate.value;
        const view::ViewEntity* ve   = view::heldWeapon(HAND_MAIN);
        Con_Printf("drill_spin: %s: %.0f degrees a second at %.0f, %.0f in %d frames, %.1f at most in one, slowest %.0f\n",
                   what,
                   sp.speed,
                   sp.turn,
                   sp.turned,
                   sp.frames,
                   sp.mostStep,
                   sp.slowest < 1e8f ? sp.slowest : 0.f);
        if (!strcmp(what, "run"))
        {
            t.check(sp.speed > rate * 0.45f && sp.speed < rate * 1.01f, name, "the bit turning at its speed");
            t.check(sp.mostStep > 0.f && sp.mostStep <= 60.f, name, "never far enough in a frame to seem to turn back");
            t.check(ve && ve->poseFrame[0] >= 11 && ve->poseFrame[1] >= 11 && ve->poseFrame[0] != ve->poseFrame[1],
                    name,
                    "drawn between two of its spin frames");
        }
        else if (!strcmp(what, "bore"))
        {
            t.check(sp.slowest < rate * 0.97f, name, "the wall's load slowed it");
        }
        else if (!strcmp(what, "rest"))
        {
            const float half = sp.turn / 180.f;
            t.check(sp.speed <= 0.f, name, "let go, it stopped");
            t.check(za::abs(half - static_cast<float>(static_cast<int>(half + 0.5f))) < 0.001f, name, "at its still frame");
        }
        else
        {
            drillspin::resetProbe(cl.viewentity, HAND_MAIN);
            t.check(!strcmp(what, "reset"), name, "spin reset, run, bore or rest");
        }
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "fxreset") || !strcmp(phase, "fx") || !strcmp(phase, "fxcool"))
    {
        // drillfx: the drill's grinding effects (vr_drillfx.cpp), your main hand's.
        drillfx::Stats& f = drillfx::stats();
        if (!strcmp(phase, "fxreset"))
        {
            dts.fxCarves = blastcarve::stats().carved;
            f            = drillfx::Stats{};
            t.check(true, name, "the drill's effects' counts reset");
            t.verdict(name);
            return;
        }
        const gunfx::BarrelHeat h = gunfx::barrelHeat(HAND_MAIN, weapons::heldSlot(HAND_MAIN));
        if (!strcmp(phase, "fxcool"))
        {
            Con_Printf("drill_fxcool: heat %.3f (peak %.3f)\n", h.heat, f.peakHeat);
            t.check(f.peakHeat > 0.f && h.heat < f.peakHeat * 0.8f, name, "the bit cooled once it stopped grinding");
            t.verdict(name);
            return;
        }
        const bool  carved = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "carved");
        const bool  flat   = flatplay::active();
        const float secs   = static_cast<float>(f.frames) / 72.f;
        const int   made   = f.sparks + f.dust + f.chips + f.smoke + f.glow;
        Con_Printf(
            "drill_fx: %d frames grinding (material %d, strength %.2f): sparks %d dust %d chips %d smoke %d glow %d "
            "chunks %d; bursts %d (%d made); heat %.2f (now %.2f, glow %.2f); shake %.2f mm; flat view %.2f deg; "
            "buzzes %d; capped %d\n",
            f.frames,
            f.material,
            f.strength,
            f.sparks,
            f.dust,
            f.chips,
            f.smoke,
            f.glow,
            f.chunks,
            f.bursts,
            f.burstMade,
            f.peakHeat,
            h.heat,
            h.glow,
            f.peakShake,
            f.peakFlat,
            f.haptics,
            f.capped);
        t.check(f.frames > 0, name, "the bit seen grinding a wall");
        if (carved)
        {
            // (the bore's own run: its carves' bursts; the rest is the held grind's, `fx`)
            t.check(f.bursts > 0 && f.burstMade > 0, name, "each carve burst out of the hole");
            t.check(f.bursts == blastcarve::stats().carved - dts.fxCarves, name, "one burst per committed bore");
            t.verdict(name);
            return;
        }
        t.check(f.bursts == 0, name, "grinding alone made no burst");
        if (f.material == 0)
        {
            t.check(f.sparks > f.frames / 4, name, "metal: many sparks");
        }
        else if (f.material == 1)
        {
            t.check(f.sparks > 0 && f.dust > 0 && f.chips > 0, name, "stone: sparks, dust and chips");
        }
        else
        {
            t.check(f.sparks == 0 && f.chips > 0, name, "wood or dirt: chips, no sparks");
        }
        t.check(f.glow > 0 && f.smoke > 0, name, "the grinding glow and smoke");
        t.check(f.peakHeat >= 0.15f && h.glow > 0.f, name, "the bit heated, glowing");
        t.check(f.peakShake >= za::max(0.f, vr_drill_shake_mm.value) * 0.2f, name, "the drill shook as it ground");
        if (flat)
        {
            t.check(f.peakFlat > 0.f, name, "flat: the view shook a little");
        }
        else
        {
            t.check(f.peakFlat == 0.f, name, "in a headset the view never shakes");
            t.check(f.haptics > 0, name, "the controllers buzzed");
        }
        // A second idle seat must never inherit the first one's shake.
        if (seat::inPlay() == 1 && seat::current().index == 0)
        {
            const seat::Scope other(seat::at(1));
            glm::vec3         pos, angles;
            drillfx::handShake(HAND_MAIN, 0.f, pos, angles);
            t.check(pos == glm::vec3{0.f} && angles == glm::vec3{0.f}, name, "no shake in the other seat");
        }
        const float cap = za::max(0.f, vr_drill_fx_cap.value);
        t.check(static_cast<float>(made) <= cap * secs + cap, name, "within the particle budget");
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "sound"))
    {
        // drillsound: the main hand's drill's layers (vr_drillsound.cpp). `sound spin`: running, the trigger held: the
        // motor up, flat out over its idle (then the peaks reset); `sound bore`: since then the bit ground a wall
        // (a material's layer up) and was pushed into it (a load); `sound old`: vr_drill_sound_old 1: none of it.
        const char*             what       = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const drillsound::Probe ds         = drillsound::probe(HAND_MAIN);
        constexpr const char*   surfaces[] = {"idle", "run", "stone", "metal", "wood"};
        Con_Printf(
            "drill_sound: %s: motor %.2f spin %.2f load %.2f (peak %.2f), surface %s, layers %.2f %.2f %.2f %.2f %.2f "
            "(peaks %.2f %.2f %.2f %.2f %.2f), %d playing\n",
            what,
            ds.motor,
            ds.spin,
            ds.load,
            ds.peakLoad,
            surfaces[ds.surface],
            ds.level[0],
            ds.level[1],
            ds.level[2],
            ds.level[3],
            ds.level[4],
            ds.peakLevel[0],
            ds.peakLevel[1],
            ds.peakLevel[2],
            ds.peakLevel[3],
            ds.peakLevel[4],
            ds.playing);
        if (!strcmp(what, "spin"))
        {
            t.check(ds.motor > 0.9f, name, "the motor running (its loops in)");
            t.check(ds.spin > 0.9f, name, "the bit spun up");
            t.check(ds.level[drillsound::Run] > ds.level[drillsound::Idle], name, "the flat-out loop over the idle");
            t.check(ds.playing >= 1 || !ds.mixer, name, "a layer playing (a sound device)");
            drillsound::resetProbe();
        }
        else if (!strcmp(what, "bore"))
        {
            const float grind = za::max(ds.peakLevel[drillsound::Stone],
                                        za::max(ds.peakLevel[drillsound::Metal], ds.peakLevel[drillsound::Wood]));
            t.check(grind > 0.1f, name, "a wall's grind layer up");
            t.check(ds.peakLoad > 0.05f, name, "the bit pushed into the wall (a load)");
        }
        else if (!strcmp(what, "old"))
        {
            t.check(ds.playing == 0 && ds.motor <= 0.f, name, "vr_drill_sound_old 1: no layer of the client's");
        }
        else
        {
            t.check(false, name, "sound spin, bore or old");
        }
        t.verdict(name);
        return;
    }
    edict_t* p = testPlayer();
    if (!t.check(p != nullptr, name, "a local game"))
    {
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    const Stats&          s = stats();
    if (!strcmp(phase, "held"))
    {
        const int flags = static_cast<int>(progs::fieldFloat(p, progs::fields().weaponflags));
        t.check(static_cast<int>(p->v.weapon) == WID_CHAINSAW && (flags & 1), name, "the main hand's weapon the drill");
        const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN);
        t.check(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VDrill), name, "drawn as progs/v_drill.mdl");
        t.check(!(ve && ve->ent.model && modelmeta::is(ve->ent.model, modelmeta::Id::VChainsaw)), name, "not the chainsaw");
        t.check(!strcmp(notectx::weaponName(WID_CHAINSAW, flags), "drill") &&
                    !strcmp(notectx::weaponName(WID_CHAINSAW, 0), "chainsaw"),
                name,
                "named the drill in the holsters (the chainsaw still the chainsaw)");
        Con_Printf("drill_held: weapon %.0f flags %d, drawn %s\n",
                   p->v.weapon,
                   flags,
                   ve && ve->ent.model ? ve->ent.model->name : "nothing");
    }
    else if (!strcmp(phase, "measure"))
    {
        measure(t, name);
    }
    else if (!strcmp(phase, "face"))
    {
        dts.holeSet   = false;
        dts.faceRound = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2)))
                                       : 12.f; // (face <units>: flat that far round)
        setMockEyeCameras(false);
        (void)face(p, t, name);
    }
    else if (!strcmp(phase, "approach") || !strcmp(phase, "press"))
    {
        float      moved    = 0.f;
        const bool approach = !strcmp(phase, "approach");
        const float gap = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : (approach ? 1.f : 0.5f); // (< 0: in)
        setMockEyeCameras(false);
        t.check(moveTipTo(p, gap, moved), name, "the bit's line meets a wall ahead");
        if (const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN); ve && dts.faced)
        {
            // The drawn bit: how deep its pilot's tip went past the faced wall's face (its plane as `face` met it:
            // drill6, a hole as wide as the spheres has no face beside the bit), how far past the hole's bottom (that
            // depth less the hole's), and how much of its axis meets solid (the line from 40 model units back to the
            // tip blocked short of it).
            const glm::vec3 g = view::modelPoint(*ve, glm::vec3{pilotTip.x - 40.f, 0.f, pilotTip.z}); // (on the bit's axis)
            const glm::vec3 d    = view::modelPoint(*ve, pilotTip);
            const float     len  = glm::distance(g, d);
            const trace_t   bit  = worldtrace::serverLine(g, d, p, MOVE_NOMONSTERS);
            const float     in   = glm::dot(dts.wallAt - d, dts.wallNormal);
            const float     over = bit.fraction < 1.f ? (1.f - bit.fraction) * len : 0.f;
            const float     past = in - stats().deepest;
            dts.drawnDeepest     = approach ? in : za::max(dts.drawnDeepest, in);
            dts.drawnOver        = approach ? over : za::max(dts.drawnOver, over);
            dts.drawnPast        = approach ? past : za::max(dts.drawnPast, past);
            glm::vec3  sh, st;
            const bool known = serverBit(p, sh, st);
            Con_Printf(
                "drill_press: drawn %.1f past the face (%.1f past the bottom), its axis %.1f in solid; held out "
                "%.1f; the game's tip %.1f %.1f %.1f\n",
                in,
                past,
                over,
                glm::length(handpose::wallPush(HAND_MAIN)),
                known ? st.x : 0.f,
                known ? st.y : 0.f,
                known ? st.z : 0.f);
        }
        if (approach)
        {
            glm::vec3  hand, tip;
            const bool bit = serverBit(p, hand, tip);
            Con_Printf(
                "drill_approach: moved %.1f units; the player at %.0f %.0f %.0f, the hand %.0f %.0f %.0f, the tip "
                "%.0f %.0f %.0f (%s)\n",
                moved,
                p->v.origin[0],
                p->v.origin[1],
                p->v.origin[2],
                hand.x,
                hand.y,
                hand.z,
                tip.x,
                tip.y,
                tip.z,
                bit ? "the bit" : "no bit");
            if (const view::ViewEntity* ve = view::heldWeapon(HAND_MAIN))
            {
                const glm::vec3 g = view::modelPoint(*ve, glm::vec3{0.f});
                const glm::vec3 d = view::modelPoint(*ve, pilotTip);
                Con_Printf("drill_approach: drawn: the grip %.0f %.0f %.0f, the tip %.0f %.0f %.0f\n",
                           g.x,
                           g.y,
                           g.z,
                           d.x,
                           d.y,
                           d.z);
            }
        }
    }
    else if (!strcmp(phase, "back"))
    {
        // The eye shot: the player back at the face's spot (the bit off the wall); the hole's mouth (the bit's line
        // from the approach's spot, found once: before and after shot alike) seen square on from `back <units>` (24)
        // off the wall (the mock headset's eyes both put there; flat: the player's own view).
        glm::vec3 hand, tip;
        if (t.check(dts.faced, name, "a wall faced") && !dts.holeSet && t.check(serverBit(p, hand, tip), name, "the bit"))
        {
            const glm::vec3 dir = glm::normalize(tip - hand);
            const trace_t   tr  = worldtrace::serverLine(hand, tip + dir * 64.f, p, MOVE_NOMONSTERS);
            dts.holeSet         = t.check(tr.fraction < 1.f && !tr.startsolid, name, "the bit's line meets the wall");
            dts.holeAt          = geom::vec(tr.endpos);
            sideDepths(p, dts.sideBefore);
        }
        if (dts.faced)
        {
            placePlayer(p, dts.standAt, p->v.v_angle[1], p->v.v_angle[0]);
        }
        if (dts.holeSet)
        {
            const float     off   = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 24.f;
            const glm::vec3 eyes  = dts.holeAt + dts.wallNormal * off;
            const glm::vec3 at[2] = {eyes, eyes};
            const float     yaw   = glm::degrees(glm::atan(-dts.wallNormal.y, -dts.wallNormal.x));
            const float     yaws[2]{yaw, yaw};
            const float     pitch[2]{0.f, 0.f};
            setMockEyeCameras(true, at, pitch, yaws);
            Con_Printf("drill_back: the hole at %.1f %.1f %.1f, seen from %.0f units\n",
                       dts.holeAt.x,
                       dts.holeAt.y,
                       dts.holeAt.z,
                       off);
        }
    }
    else if (!strcmp(phase, "fxcam"))
    {
        // drillfx's contact sheet (a test aid): the mock headset's eyes put `fxcam <units>` (40) off the faced wall and
        // to its side, looking at where the bit's line meets it; `fxcam off`: from the head again.
        glm::vec3 hand, tip;
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "off"))
        {
            setMockEyeCameras(false);
            t.check(true, name, "the eyes back on the head");
        }
        else if (t.check(dts.faced, name, "a wall faced") && t.check(serverBit(p, hand, tip), name, "the bit"))
        {
            const glm::vec3 dir = glm::normalize(tip - hand);
            const trace_t   tr  = worldtrace::serverLine(hand, tip + dir * 64.f, p, MOVE_NOMONSTERS);
            if (t.check(tr.fraction < 1.f && !tr.startsolid, name, "the bit's line meets the wall"))
            {
                const glm::vec3 bite = geom::vec(tr.endpos);
                const float     off  = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 40.f;
                const glm::vec3 up{0.f, 0.f, 1.f};
                const glm::vec3 side  = glm::normalize(glm::cross(dts.wallNormal, up));
                const glm::vec3 eyes  = bite + dts.wallNormal * off + side * (off * 0.5f) + up * (off * 0.25f);
                const glm::vec3 look  = bite - eyes;
                const float     flatL = glm::length(glm::vec2{look.x, look.y});
                const float     yaw   = glm::degrees(glm::atan(look.y, look.x));
                const float     pitch = -glm::degrees(glm::atan(look.z, flatL));
                const glm::vec3 at[2] = {eyes, eyes};
                const float     yaws[2]{yaw, yaw};
                const float     pitches[2]{pitch, pitch};
                setMockEyeCameras(true, at, pitches, yaws);
                Con_Printf("drill_fxcam: the bite at %.1f %.1f %.1f seen from %.0f units\n", bite.x, bite.y, bite.z, off);
            }
        }
    }
    else if (!strcmp(phase, "bore"))
    {
        // drill6: spheres of vr_drill_bore_radius round the bit's tip, carved as blasts' craters (blastcarve::bore).
        const blastcarve::Stats& bs     = blastcarve::stats();
        const float              radius = vr_drill_bore_radius.value;
        blastcarve::Plan         last;
        const float              hold = blastcarve::lastPlan(last) ? static_cast<float>(last.shape.radius) : radius;
        Con_Printf(
            "drill_bore: %d spheres queued (%d not), the carves %d made, %d refused (%d pending), %.1f deep, the largest "
            "radius %.2f (vr_drill_bore_radius %.2f, its facets within %.2f)\n",
            s.carves,
            s.refused,
            bs.carved,
            bs.refused,
            blastcarve::pending(),
            s.deepest,
            s.widest,
            radius,
            hold);
        const float wantDeep = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : radius;
        t.check(s.carves >= 2 && bs.carved >= 2, name, "the hole carved (2 spheres or more)");
        t.check(s.refused == 0 && bs.refused == 0, name, "no carve refused");
        t.check(blastcarve::pending() == 0, name, "every carve done");
        t.check(s.deepest >= wantDeep, name, "bored at least a sphere's radius deep");
        t.check(za::abs(s.widest - radius) < 0.05f, name, "its spheres vr_drill_bore_radius");
        Con_Printf("drill_bore: the drawn bit's tip went %.1f units past the wall's face (the hole %.1f deep)\n",
                   dts.drawnDeepest,
                   s.deepest);
        t.check(dts.drawnDeepest >= radius * 0.5f, name, "the bit drawn in its hole");
        if (dts.holeSet)
        {
            // A round hole, not a slot: the wall as it was before (the back phase's lines) 2 units past the spheres'
            // facets (vr_drill_bore_radius * 1.3 + 2: they scale with the live radius), above, below and to either side
            // of the mouth, not carved deeper there; the mouth itself open. (A loose piece of the wall the carve broke
            // off may lie in front of a side, nearer than its face was: a side not carved, so whole.)
            float after[4];
            sideDepths(p, after, true);
            int whole = 0;
            for (int i = 0; i < 4; i++)
            {
                whole += after[i] < dts.sideBefore[i] + 0.25f ? 1 : 0;
                Con_Printf("drill_bore: side %d, %.1f off the hole's axis: the wall %.2f units in (%.2f before)\n",
                           i,
                           sideOff(),
                           after[i],
                           dts.sideBefore[i]);
            }
            const glm::vec3 n     = dts.wallNormal;
            const glm::vec3 a     = dts.holeAt + n * 8.f;
            const float     in    = 8.f + radius;
            const trace_t   mouth = worldtrace::serverLine(a, a - n * in, p, MOVE_NOMONSTERS);
            Con_Printf("drill_bore: the wall whole round the hole on %d of 4 sides; the mouth open %.1f units in\n",
                       whole,
                       mouth.fraction * in - 8.f);
            t.check(whole == 4, name, "the wall whole round the hole (a round hole, not a slot)");
            t.check(mouth.fraction * in - 8.f > radius * 0.5f, name, "the mouth open (half a radius in at least)");
        }
    }
    else if (!strcmp(phase, "flataim"))
    {
        // drillflat: flat play's drill on the crosshair. `flataim reset`: the measure from here; `flataim look
        // <pitch>`: the view pitched (down positive); `flataim [carved] [units]`: since the reset the crosshair's point
        // never stood more than `units` (1.5) off the drawn bit's line, the other hand never left the bar since it
        // took it; carved: a sphere bored, its centre within 2 x `units` of the crosshair's ray (that point at rest).
        Stats&      ds  = stats();
        const char* arg = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        if (!strcmp(arg, "reset"))
        {
            ds.measureFlatAim = true;
            ds.flatFrames     = 0;
            ds.flatOff        = 0.f;
            ds.raySpheres     = 0;
            ds.flatOffSum[0] = ds.flatOffSum[1] = ds.flatOffSum[2] = 0.f;
            t.check(true, name, "the measure reset");
        }
        else if (!strcmp(arg, "at"))
        {
            // `flataim at <x> <y> <z> <yaw> <pitch>`: the player put there looking that way, solid as he was (setpos
            // turns noclip on: a player walked through the walls he was to bore).
            if (t.check(Cmd_Argc() > 7, name, "a place and a view"))
            {
                const auto num = [](int i) { return static_cast<float>(Q_atof(Cmd_Argv(i))); };
                placePlayer(p, glm::vec3{num(3), num(4), num(5)}, num(6), num(7));
                ds.flatGripSeen = false;
            }
        }
        else if (!strcmp(arg, "look"))
        {
            placePlayer(p,
                        geom::vec(p->v.origin),
                        p->v.v_angle[1] +
                            (Cmd_Argc() > 4 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 0.f), // (look <pitch> <turn>)
                        Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 0.f);
            ds.flatGripSeen = false; // (the view snapped round in a frame: the hold counted again from its next take)
            t.check(true, name, "the view pitched");
        }
        else if (!strcmp(arg, "stand"))
        {
            // `flataim stand <units>`: the player walked (his box swept level) along his view till what the crosshair
            // is on is `units` (48) from the eye: the wall he looks at, not the one the bit's line met (face).
            const float gap = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 48.f;
            glm::vec3   org, dir;
            flatplay::crosshairRay(hands::current(), geom::vec(cl.viewangles), org, dir);
            const trace_t   tr   = worldtrace::serverLine(org, org + dir * 1024.f, p, MOVE_NOMONSTERS);
            const glm::vec3 fwd  = glm::normalize(glm::vec3{dir.x, dir.y, 0.f});
            const float     far  = tr.fraction * 1024.f;
            const glm::vec3 from = geom::vec(p->v.origin);
            const auto      box  = worldtrace::move(from,
                                                    geom::vec(p->v.mins),
                                                    geom::vec(p->v.maxs),
                                                    from + fwd * za::max(0.f, far - gap),
                                                    MOVE_NOMONSTERS);
            const float     went = box && !box->startsolid ? box->fraction * za::max(0.f, far - gap) : 0.f;
            placePlayer(p, from + fwd * went, p->v.v_angle[1], p->v.v_angle[0]);
            Con_Printf("drill_flataim: the crosshair's point %.1f from the eye, walked %.1f to it (%.1f left)\n",
                       far,
                       went,
                       far - went);
            t.check(tr.fraction < 1.f && za::abs(tr.plane.normal[2]) < 0.3f, name, "a wall under the crosshair");
            t.check(far - went < gap + 4.f, name, "stood before it");
        }
        else
        {
            const bool  carved = !strcmp(arg, "carved");
            const int   at     = carved || !strcmp(arg, "idle") ? 3 : 2;
            const float tol    = Cmd_Argc() > at ? static_cast<float>(Q_atof(Cmd_Argv(at))) : 1.5f;
            Con_Printf(
                "drill_flataim: %d frames, the crosshair's point %.2f units off the bit's line (the mean); the bar's "
                "hand %s, off it %d frames; %d spheres, %d with that point at rest, the last of those %.2f off the "
                "crosshair's ray, %.1f along it\n",
                ds.flatFrames,
                ds.flatOff,
                ds.flatGripSeen ? "took it" : "never on it",
                ds.flatGripLost,
                ds.carves,
                ds.raySpheres,
                ds.rayOff,
                ds.rayAlong);
            t.check(flatplay::active() && ds.flatFrames > 0, name, "flat play's drill seen");
            if (!strcmp(arg, "idle"))
            {
                t.check(!running(HAND_MAIN) && ds.flatOff > tol, name, "the idle drill rests off the crosshair");
            }
            else
            {
                t.check(ds.flatOff <= tol, name, "the bit's line on what the crosshair is on");
            }
            t.check(ds.flatGripSeen && ds.flatGripLost == 0, name, "the other hand never left the bar");
            if (carved)
            {
                t.check(ds.raySpheres > 0 && ds.rayOff <= 2.f * tol, name, "the hole's centre on the crosshair's ray");
            }
        }
    }
    else if (!strcmp(phase, "arms"))
    {
        // drillfeel: flat play's arms as drawn, whatever weapon is held. `arms reset [skip]`: the measure from here
        // (`skip` frames on); `arms sweep <from> <to> <frames>`: the view pitched so far each frame; `arms <label>
        // [most] [off most]`: since the reset neither arm stretched past `most` (vr_body_arm_stretch; the other hand's
        // `off most`), no wrist was drawn off its arm's end, and the other hand never left the grip.
        Stats&      ds  = stats();
        const char* arg = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const auto  num = [](int i, float other)
        { return Cmd_Argc() > i ? static_cast<float>(Q_atof(Cmd_Argv(i))) : other; };
        if (!strcmp(arg, "reset"))
        {
            ds.measureFlatArms = true;
            ds.armFrames = ds.armLost = ds.armOpen[0] = ds.armOpen[1] = 0;
            ds.armSkip                                                = static_cast<int>(num(3, 0.f));
            ds.armOn                                                  = false;
            ds.armAimOff = ds.armAimSum = ds.armTip = 0.f;
            for (int h = 0; h < 2; h++)
            {
                ds.armStretch[h] = ds.armPitch[h] = ds.armSum[h] = ds.armGap[h] = 0.f;
            }
            return;
        }
        if (!strcmp(arg, "sweep"))
        {
            ds.measureFlatArms = true;
            ds.sweepFrom       = num(3, 0.f);
            ds.sweepTo         = num(4, 0.f);
            ds.sweepFrames     = static_cast<int>(num(5, 72.f));
            ds.sweepAt         = 0;
            return;
        }
        const float n    = static_cast<float>(za::max(1, ds.armFrames));
        const float most = num(3, vr_body_arm_stretch.value), offMost = num(4, most);
        Con_Printf("drill_arms: %s: %d frames: main x%.3f (mean %.3f, pitch %.0f) other x%.3f (mean %.3f, pitch %.0f)\n",
                   arg,
                   ds.armFrames,
                   ds.armStretch[0],
                   ds.armSum[0] / n,
                   ds.armPitch[0],
                   ds.armStretch[1],
                   ds.armSum[1] / n,
                   ds.armPitch[1]);
        Con_Printf("drill_arms: %s: gap %.2f/%.2f open %d/%d; grip lost %d; aim off %.2f (mean %.2f); tip %.1f, point %.1f\n",
                   arg,
                   ds.armGap[0],
                   ds.armGap[1],
                   ds.armOpen[0],
                   ds.armOpen[1],
                   ds.armLost,
                   ds.armAimOff,
                   ds.armAimSum / n,
                   ds.armTip,
                   ds.armPoint);
        t.check(ds.armFrames > 0, name, "the arms seen");
        t.check(ds.armStretch[0] <= most && ds.armStretch[1] <= offMost, name, "neither arm past its reach");
        t.check(ds.armOpen[0] == 0 && ds.armOpen[1] == 0, name, "no hand off its wrist");
        t.check(ds.armOn && ds.armLost == 0, name, "the other hand never left the grip");
    }
    else if (!strcmp(phase, "pierced"))
    {
        // drill6: the spinning bit pressed into a wall (press -<units>, nothing carved: vr_geomod 0) -- drawn in it at
        // least `min` units past the face (vr_drill_penetrate 1); `pierced held <max>`: at most `max` (0: held out).
        const bool  held = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "held");
        const float v    = Cmd_Argc() > (held ? 3 : 2) ? static_cast<float>(Q_atof(Cmd_Argv(held ? 3 : 2))) : 3.f;
        Con_Printf("drill_pierced: the drawn tip %.1f units past the wall's face (vr_drill_penetrate %g)\n",
                   dts.drawnDeepest,
                   vr_drill_penetrate.value);
        t.check(held ? dts.drawnDeepest <= v : dts.drawnDeepest >= v,
                name,
                held ? "the bit held out of the wall" : "the spinning bit drawn into the wall");
    }
    else if (!strcmp(phase, "running"))
    {
        // The drill's engine running (QVR_WPNFLAG_SAW_RUNNING, 4); `running spin`: its bit spinning (the chain, 8).
        const int flags = static_cast<int>(progs::fieldFloat(p, progs::fields().weaponflags));
        Con_Printf("drill_running: weapon %.0f flags %d\n", p->v.weapon, flags);
        t.check(static_cast<int>(p->v.weapon) == WID_CHAINSAW && (flags & 1), name, "the drill in the main hand");
        t.check((flags & 4) != 0, name, "its engine running");
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "spin"))
        {
            t.check((flags & 8) != 0, name, "its bit spinning");
        }
    }
    else if (!strcmp(phase, "foe"))
    {
        glm::vec3 hand, tip;
        edict_t*  last = dts.foe > 0 && dts.foe < qcvm->num_edicts ? EDICT_NUM(dts.foe) : nullptr;
        edict_t*  e    = last ? last : nearestFoe(p);
        if (last && (last->free || last->v.health <= 0.f))
        {
            // (the foe put on the bit already killed: nothing left to hold there)
        }
        else if (t.check(e != nullptr, name, "a living monster") && t.check(serverBit(p, hand, tip), name, "the bit"))
        {
            const glm::vec3 dir    = glm::normalize(tip - hand);
            const int       foeNum = NUM_FOR_EDICT(e);
            const float     half   = za::max(e->v.maxs[0], 8.f);
            if (dts.foe != foeNum)
            {
                dts.foeFront = -1000.f;
                dts.foeTold  = false;
            }
            // A big foe's body lies well inside its box (the shambler's, at the bit's height, ~14 units in): the grind
            // meets its model (hitmodel, as drawn), so the body's front is measured along the bit where the foe stands
            // (as drawn: before it is moved this frame) and the foe put with its body 3 units onto the tip; till then
            // (the first call, or a line that misses it) its box 4 units onto it.
            if (hitmodel::target(e))
            {
                const glm::vec3 c{e->v.origin[0], e->v.origin[1], tip.z};
                const float     along = glm::dot(c - tip, dir); // (its centre along the bit, from the tip)
                const float     len   = half * 2.f + 16.f;      // (from well before its box to its far side)
                const glm::vec3 a     = tip + dir * (along - len);
                hitmodel::Hit   h;
                dts.foeFront = hitmodel::segment(e, a, a + dir * (len + half), 1.f, 1.f, hitmodel::Class::Melee, h)
                                   ? len - h.t * (len + half)
                                   : -1000.f;
            }
            const float onto = dts.foeFront > -999.f ? dts.foeFront - 3.f : half - 4.f;
            glm::vec3   at   = tip + dir * onto;
            at.z             = e->v.origin[2];
            e->v.origin[0]   = at.x;
            e->v.origin[1]   = at.y;
            e->v.velocity[0] = e->v.velocity[1] = 0.f;
            SV_LinkEdict(e, false);
            if (dts.foe == foeNum && !dts.foeTold && dts.foeFront > -999.f)
            {
                // (how far its body is inside its box along the bit, and how far the tip reaches past the player's box:
                // standing against the foe, he reaches its body if the second is the larger)
                dts.foeTold = true;
                Con_Printf("drill_foe: its body %.1f units inside its box along the bit; the tip %.1f past his box\n",
                           half - dts.foeFront,
                           glm::dot(tip - geom::vec(p->v.origin), dir) - p->v.maxs[0]);
            }
            if (!dts.foe || dts.foe != foeNum)
            {
                dts.foe       = NUM_FOR_EDICT(e);
                dts.foeHealth = e->v.health;
                dts.foeStats  = s;
                Con_Printf("drill_foe: %s (%.0f health of %.0f)\n", PR_GetString(e->v.classname), e->v.health, e->v.max_health);
            }
        }
    }
    else if (!strcmp(phase, "grind"))
    {
        const bool  bind   = Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "bind");
        edict_t*    e      = dts.foe > 0 && dts.foe < qcvm->num_edicts ? EDICT_NUM(dts.foe) : nullptr;
        const float health = e && !e->free ? e->v.health : 0.f;
        Con_Printf("drill_grind: %d cuts, %.0f damage, %d bled, %d bound; the foe %.0f health (was %.0f)\n",
                   s.grinds - dts.foeStats.grinds,
                   s.damage - dts.foeStats.damage,
                   s.bled - dts.foeStats.bled,
                   s.binds - dts.foeStats.binds,
                   health,
                   dts.foeHealth);
        t.check(s.grinds > dts.foeStats.grinds && s.damage > dts.foeStats.damage, name, "the bit ground it");
        t.check(health < dts.foeHealth, name, "it was hurt");
        t.check(s.bled > dts.foeStats.bled, name, "it bled");
        if (bind)
        {
            t.check(s.binds > dts.foeStats.binds, name, "it bound the bit");
        }
        dts.foe = 0;
    }
    else if (!strcmp(phase, "hold"))
    {
        // drillburn s2: the bit held on a spot. reset; none (no hole yet, the strain rising); shift (the player 8 units
        // aside: the bit off its spot); lost (its progress was lost, no hole); gave <seconds> (the hole, held that long).
        const char*     arg = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        drillfx::Stats& f   = drillfx::stats();
        Con_Printf("drill_hold: %s: %d carves, held %.3f s at the last, %d lost; strain %.2f, effects %.2f..%.2fx\n",
                   arg,
                   s.carves - dts.holdStats.carves,
                   s.carveHeld,
                   s.holdLost - dts.holdStats.holdLost,
                   f.peakStrain,
                   f.gainLow,
                   f.gainHigh);
        // drilldecal s1: the spot's pit (decals::drillPit) -- held and growing in `none`, left as a chipped mark in
        // `lost`, gone with the wall's face in `gave`.
        float       pitRadius = 0.f, pitDepth = 0.f, pitSpin = 0.f;
        const bool  pitHeld = decals::drillPitNow(cl.viewentity * 2 + HAND_MAIN, pitRadius, pitDepth, pitSpin);
        const float pitFull = za::max(1.f, vr_drill_bore_radius.value) * vr_drill_pit_size.value * 0.8f;
        Con_Printf("drill_hold: %s: the pit %s, radius %.2f of %.2f, %.2f deep, turned %.2f; %d frames, %d left, %d gone, %d held\n",
                   arg,
                   pitHeld ? "held" : "none",
                   pitRadius,
                   pitFull,
                   pitDepth,
                   pitSpin,
                   f.pitFrames,
                   f.pitLeft,
                   f.pitGone,
                   decals::drillPits());
        if (!strcmp(arg, "reset"))
        {
            dts.holdStats = s;
            f             = drillfx::Stats{};
        }
        else if (!strcmp(arg, "shift"))
        {
            glm::vec3 hand, tip;
            if (t.check(serverBit(p, hand, tip), name, "the bit"))
            {
                const glm::vec3 side = glm::normalize(glm::cross(tip - hand, glm::vec3{0.f, 0.f, 1.f}));
                placePlayer(p, geom::vec(p->v.origin) + side * 8.f, p->v.v_angle[1], p->v.v_angle[0]);
            }
        }
        else if (!strcmp(arg, "none"))
        {
            t.check(s.carves == dts.holdStats.carves, name, "no hole yet");
            t.check(f.peakStrain > 0.2f && f.peakStrain < 1.f, name, "the strain rising, not yet full");
            if (vr_drill_pit.value)
            {
                t.check(pitHeld && f.pitFrames > 0, name, "the spot's pit laid");
                t.check(pitRadius > pitFull * 0.3f && pitRadius < pitFull * 0.98f && pitDepth > 0.5f,
                        name,
                        "the pit part grown");
                t.check(f.pitGone == 0, name, "no pit gone yet");
            }
        }
        else if (!strcmp(arg, "pitgone"))
        {
            // (drillfloor, flat play's real drill: whatever the material's time, a hole since the reset and its pit)
            t.check(s.carves > dts.holdStats.carves, name, "the wall gave");
            t.check(f.pitFrames > 0, name, "a pit lay under the bit first");
            t.check(f.pitGone >= 1, name, "the pit gone with the wall's face (the hole in its place)");
        }
        else if (!strcmp(arg, "lost"))
        {
            t.check(s.carves == dts.holdStats.carves, name, "no hole: moved off the spot");
            t.check(s.holdLost > dts.holdStats.holdLost, name, "the spot's progress lost");
            if (vr_drill_pit.value)
            {
                t.check(f.pitLeft >= 1 && f.pitGone == 0, name, "the first spot's pit left as a chipped mark");
                t.check(pitHeld, name, "the new spot's pit held");
            }
        }
        else
        {
            const float need = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 0.5f;
            t.check(s.carves > dts.holdStats.carves, name, "the wall gave");
            t.check(s.carveHeld >= need - 0.001f && s.carveHeld <= need + 0.3f, name, "held its material's time first");
            // (the client's strain starts a frame or two after the server's hold: 0.88 at dirt's 0.3 s)
            t.check(f.peakStrain > 0.8f, name, "the strain near full before it gave");
            t.check(f.gainLow < 0.6f && f.gainHigh > 1.2f, name, "the effects built from few to many");
            if (vr_drill_pit.value)
            {
                t.check(f.pitGone >= 1, name, "the pit gone with the wall's face (the hole in its place)");
            }
        }
    }
    else if (!strcmp(phase, "through"))
    {
        const char* arg = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        if (!strcmp(arg, "start"))
        {
            throughStart(t,
                         name,
                         p,
                         Cmd_Argc() > 3 ? Cmd_Argv(3) : "thick",
                         Cmd_Argc() > 4 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 0.f);
        }
        else
        {
            throughCheck(t, name, p, Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : 1);
        }
    }
    else if (!strcmp(phase, "pvp"))
    {
        pvp(t, name, p, Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "kill"));
    }
    else if (!strcmp(phase, "lying"))
    {
        int found = 0, named = 0;
        for (int i = 1; i < qcvm->num_edicts; i++)
        {
            edict_t*    e = EDICT_NUM(i);
            const auto& f = progs::fields();
            if (e->free || static_cast<int>(e->v.weapon) != WID_CHAINSAW || f.weaponflags < 0 ||
                !(static_cast<int>(progs::fieldFloat(e, f.weaponflags)) & 1) || e == p ||
                (static_cast<int>(e->v.flags) & FL_CLIENT) || !strcmp(PR_GetString(e->v.classname), "weapon_drill"))
            {
                continue;
            }
            found++;
            named += !strcmp(PR_GetString(e->v.netname), "Drill") ? 1 : 0;
            Con_Printf("drill_lying: %s named \"%s\"\n", PR_GetString(e->v.classname), PR_GetString(e->v.netname));
        }
        t.check(found > 0, name, "a drill lying about");
        t.check(found > 0 && named == found, name, "named Drill");
    }
    else
    {
        t.check(false, name, "a known phase");
    }
    t.verdict(name);
}

} // namespace

void initTest()
{
    Cmd_AddCommand("vr_drill_test", test_f);
}

} // namespace qvr::drill
