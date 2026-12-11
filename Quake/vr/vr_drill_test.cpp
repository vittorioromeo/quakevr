// vr_drill_test.cpp -- the drill's self-test (drillgun, docs/vr-port/ROUND28.md "drill"; Misc/quakevr/drill_test.sh).
//
// vr_drill_test <phase>, each ending on "drill_<phase>: N passed, M failed":
//   held     the main hand holds the drill (the chainsaw's id with its second-ammo flag), drawn as progs/v_drill.mdl
//            and not the chainsaw; its names ("drill" in the holsters, "Drill" lying and in the obituaries)
//   measure  the drawn drill against its model: the units a model unit is drawn (the client's and the server's alike),
//            the bit's steps in world units, the muzzle at the pilot's tip, each hotspot on the handlebar's tube
//   face     the nearest broad, upright wall of the world in reach turned to, stood back from
//   approach the pilot's tip moved to the wall (the player moved along the bit)
//   press    the bit pressed on: the tip at the hole's bottom (called again and again as it bores)
//   back     stood back at the face's spot looking at the hole (the eye shot)
//   bore     the hole's carves: made, deep, its mouth the bit's widest step (its radius in world units), none refused
//   foe      the nearest living monster put on the bit's tip, its health kept
//   grind    the drill ground it: hurt (or killed), bled; `grind bind`: a tough one bound the bit
//   lying    a lying drill (weapon_drill) is named "Drill"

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
#include "vr_drill.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_notectx.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"
#include "tunables/vr_tunables_misc_d.hpp"

namespace qvr::drill
{
namespace
{

// The model's points (models_src/drill/README.md): the handlebar's top bar (its tube's axis, radius 1.15), from its
// left end to its right; the pilot's tip.
constexpr glm::vec3 barLeft{26.8f, 5.4f, 14.2f};
constexpr glm::vec3 barRight{31.2f, -5.4f, 14.2f};
constexpr glm::vec3 pilotTip{69.4f, 0.f, -3.f};
constexpr float     faceReach = 1000.f; // the farthest wall face turns to

struct DrillTestState
{
    bool      faced{false};
    glm::vec3 wallAt{0.f};     // where the faced wall was met
    glm::vec3 wallNormal{0.f}; // its normal (horizontal)
    glm::vec3 standAt{0.f};    // the face's spot
    int       foe{0};          // the foe put on the bit (edict number)
    float     foeHealth{0.f};  // its health then
    Stats     foeStats;        // the grinds' counts then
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

// The nearest broad upright wall of the world (24 ways from the player at the bit's height, up to faceReach away): the
// player stood 72 units off it, turned to it (vr_mock_turn_to).
[[nodiscard]] bool face(edict_t* p, testkit::Tally& t, const char* name)
{
    glm::vec3 hand, tip;
    if (!t.check(serverBit(p, hand, tip), name, "the main hand's tip on the server"))
    {
        return false;
    }
    const glm::vec3 from{p->v.origin[0], p->v.origin[1], tip.z};
    glm::vec3       bitWay{tip.x - hand.x, tip.y - hand.y, 0.f};
    const bool      level = glm::length(bitWay) > 0.7f * glm::distance(hand, tip);
    bitWay                = level ? glm::normalize(bitWay) : glm::vec3{1.f, 0.f, 0.f};
    float best            = 1e9f;
    bool  ahead           = false; // the wall found is the one the bit points at (no turn)
    int   rejected[4]{};
    for (int i = -1; i < 24 && !ahead; i++)
    {
        const float     ang = glm::radians(static_cast<float>(i) * 15.f);
        const glm::vec3 ray = i < 0 ? bitWay : glm::vec3{glm::cos(ang), glm::sin(ang), 0.f};
        if (i < 0 && !level)
        {
            continue;
        }
        const trace_t   tr   = worldtrace::serverLine(from, from + ray * faceReach, p, MOVE_NOMONSTERS);
        const float     dist = tr.fraction * faceReach;
        const glm::vec3 n    = geom::vec(tr.plane.normal);
        if (tr.fraction >= 1.f || tr.allsolid || dist < 64.f || dist >= best || za::abs(n.z) > 0.1f ||
            (tr.ent && tr.ent != qcvm->edicts))
        {
            rejected[0]++;
            continue;
        }
        const glm::vec3 at = geom::vec(tr.endpos);
        char            tex[16];
        if (!geomod::textureAt(glm::dvec3{at}, glm::dvec3{n}, tex) || !q_strncasecmp(tex, "sky", 3))
        {
            rejected[1]++;
            continue;
        }
        // Broad: lines 20 units to either side and 12 up and down meet the same plane.
        const glm::vec3 side = glm::normalize(glm::cross(n, glm::vec3{0.f, 0.f, 1.f}));
        bool            flat = true;
        for (const glm::vec3 off : {side * 20.f, side * -20.f, glm::vec3{0.f, 0.f, 12.f}, glm::vec3{0.f, 0.f, -12.f}})
        {
            const glm::vec3 s  = at + n * 48.f + off;
            const trace_t   t2 = worldtrace::serverLine(s, s - n * 64.f, p, MOVE_NOMONSTERS);
            flat               = flat && t2.fraction < 1.f && za::abs(t2.fraction * 64.f - 48.f) < 0.5f &&
                                 glm::dot(geom::vec(t2.plane.normal), n) > 0.99f;
        }
        // Room to stand back off it (the line to the wall clear, the player's box free there).
        const glm::vec3 stand{at.x + n.x * 72.f, at.y + n.y * 72.f, p->v.origin[2]};
        const trace_t   line = worldtrace::serverLine(at + n * 96.f, at + n * 1.f, p, MOVE_NOMONSTERS);
        vec3_t          s{stand.x, stand.y, stand.z};
        const trace_t   box = SV_Move(s, p->v.mins, p->v.maxs, s, MOVE_NOMONSTERS, p);
        if (!flat || line.fraction < 1.f || box.startsolid || box.allsolid)
        {
            rejected[flat ? 3 : 2]++;
            continue;
        }
        best           = dist;
        ahead          = i < 0;
        dts.wallAt     = at;
        dts.wallNormal = n;
        dts.standAt    = ahead ? glm::vec3{at.x - bitWay.x * 72.f, at.y - bitWay.y * 72.f, p->v.origin[2]} : stand;
    }
    if (!t.check(best < 1e9f, name, "a broad upright wall of the world in reach"))
    {
        Con_Printf("drill_face: from %.0f %.0f %.0f: %d none or too near, %d no texture or sky, %d not broad, %d no room\n",
                   from.x,
                   from.y,
                   from.z,
                   rejected[0],
                   rejected[1],
                   rejected[2],
                   rejected[3]);
        return false;
    }
    dts.faced = true;
    // Stood there, turned to it the headset's way (the turning stick: the body, the head and the hands with it; the
    // script holds the bit level ahead: vr_mock_hand main ... 75 0 0).
    const float yaw = glm::degrees(glm::atan(-dts.wallNormal.y, -dts.wallNormal.x));
    placePlayer(p, dts.standAt, p->v.v_angle[1], p->v.v_angle[0]);
    if (!ahead)
    {
        Cbuf_AddText(va("vr_mock_turn_to %.1f\n", yaw));
    }
    char tex[16];
    (void)geomod::textureAt(glm::dvec3{dts.wallAt}, glm::dvec3{dts.wallNormal}, tex);
    Con_Printf("drill_face: the wall at %.0f %.0f %.0f (normal %.2f %.2f, %s), %.0f units off\n",
               dts.wallAt.x,
               dts.wallAt.y,
               dts.wallAt.z,
               dts.wallNormal.x,
               dts.wallNormal.y,
               tex,
               best);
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
        (void)face(p, t, name);
    }
    else if (!strcmp(phase, "approach") || !strcmp(phase, "press"))
    {
        float      moved    = 0.f;
        const bool approach = !strcmp(phase, "approach");
        t.check(moveTipTo(p, approach ? 1.f : 0.5f, moved), name, "the bit's line meets a wall ahead");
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
        if (t.check(dts.faced, name, "a wall faced"))
        {
            // Looking at the hole: back at the face's spot, the view as it was (the hole ahead of it).
            placePlayer(p, dts.standAt, p->v.v_angle[1], p->v.v_angle[0]);
        }
    }
    else if (!strcmp(phase, "bore"))
    {
        int            n  = 0;
        const BitStep* st = bitSteps(n);
        glm::vec3      hand, tip;
        const float    k      = unitsPerModelUnit(serverBit(p, hand, tip) ? glm::distance(hand, tip) : 0.f);
        const float    widest = st[n - 1].radius * k * vr_drill_bore_scale.value;
        Con_Printf(
            "drill_bore: %d carves (%d refused), %.1f deep, widest ring %.2f (the bit's widest step %.2f), worst "
            "carve %.2f ms\n",
            s.carves,
            s.refused,
            s.deepest,
            s.widest,
            widest,
            s.worstMs);
        const float wantDeep = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : st[n - 1].from * k;
        t.check(s.carves >= 6, name, "the hole carved (6 carves or more)");
        t.check(s.refused == 0, name, "no carve refused");
        t.check(s.deepest >= wantDeep, name, "bored deep enough for the widest step");
        t.check(za::abs(s.widest - widest) < 0.05f, name, "its mouth the bit's widest step");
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
            const glm::vec3 dir = glm::normalize(tip - hand);
            glm::vec3       at  = tip + dir * (za::max(e->v.maxs[0], 8.f) - 4.f);
            at.z                = e->v.origin[2];
            e->v.origin[0]      = at.x;
            e->v.origin[1]      = at.y;
            e->v.velocity[0] = e->v.velocity[1] = 0.f;
            SV_LinkEdict(e, false);
            if (!dts.foe || dts.foe != NUM_FOR_EDICT(e))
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
