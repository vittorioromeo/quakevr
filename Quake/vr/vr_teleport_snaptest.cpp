// vr_teleport_snaptest.cpp -- vr_teleport_snap_test [shots] (teleport2; Debug > Tests > Teleport: Snap, Ghost and
// Gates): the teleport's aim (teleport::resolve) on the map loaded, as the hand's aim resolves it, then landings sent
// as a release sends them (teleport::sendForTest) and the server's answer checked.
//  - vrbrushholes (its places: make_vrbrushholes_map.py): open floor lands where aimed; a wall at chest height snaps to
//    its foot, within vr_teleport_snap; the floor at a wall's foot and the stairs land where his box fits on a floor; a
//    stair's riser snaps onto the step before it; the raised block's lip aimed at from under it snaps onto its top; the
//    bar gate's and the pillars' 24-unit gaps (narrower than his box: checked first) are never aimed through (the
//    wall's open end is); the ceiling is red (no floor within vr_teleport_snap_drop). The wall's and the lip's snapped
//    spots sent: he arrives there (the server takes them).
//  - any map with a teleporter (trigger_teleport with a target): one standing free (floor on both sides) is aimed
//    through, the landing beyond its far face, sent: he arrives there; one in an alcove (the start map's skill gates)
//    aimed into: it lands in the gate, sent: the teleporter fires (he ends up away from the spot).
// "shots": each landing drawn (the ghost, tinted) for a moment from the case's start, facing it, and a screenshot.
// Ends "teleport snap: N passed, M failed".

#include "vr_trace_hosted.hpp"
#include "vr_teleport.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "strl_fn.h"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Fabs.hpp"

namespace qvr::teleport
{
namespace
{

constexpr const char* testName     = "teleport snap";
constexpr int         giveUpFrames = 600; // a step taking longer: FAIL "timed out"
constexpr int         maxTrips     = 4;
constexpr int         shotFrames   = 12; // a landing drawn this long before its screenshot

enum class Expect
{
    Arrive, // he stands on the spot
    Fired,  // a teleporter took him on (away from the spot)
};

struct Trip
{
    glm::vec3 from{0.f};
    glm::vec3 to{0.f};
    Expect    expect{Expect::Arrive};
    char      what[48]{};
};

struct Shot
{
    glm::vec3 from{0.f};
    Aim       aim;
};

struct SnapTest
{
    int            seat{-1};
    bool           active{false};
    bool           shots{false};
    int            phase{0};
    int            frames{0};
    int            item{0};
    int            sentAt{0};
    testkit::Tally tally;
    Trip           trips[maxTrips];
    int            tripCount{0};
    Shot           shotList[8];
    int            shotCount{0};
};
SnapTest snap; // seat-shared: a test of the one headset's aim

void check(bool ok, const char* what)
{
    if (snap.tally.check(ok, testName, what))
    {
        Con_Printf("%s: ok %s\n", testName, what);
    }
}

[[nodiscard]] const char* kind(Landing l)
{
    return l == Landing::Valid ? "valid" : l == Landing::Snapped ? "snapped" : "none";
}

// The server's own test of a teleport's spot (VR_ClientTeleport): his box fits there; and a floor under it.
[[nodiscard]] bool takes(const glm::vec3& o)
{
    glm::vec3 lo, hi;
    playerBox(lo, hi);
    const auto fit   = worldtrace::hostedMove(snap.seat, o, lo, hi, o, MOVE_NOMONSTERS, 0);
    const auto under = worldtrace::hostedMove(snap.seat, o, lo, hi, o - glm::vec3{0.f, 0.f, 4.f}, MOVE_NOMONSTERS, 0);
    return fit && !fit->startsolid && under && under->fraction < 1.f && under->plane.normal[2] >= 0.7f;
}

[[nodiscard]] float flat(const glm::vec3& a, const glm::vec3& b)
{
    return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
}

void addShot(const glm::vec3& from, const Aim& a)
{
    if (snap.shotCount < static_cast<int>(sizeof(snap.shotList) / sizeof(snap.shotList[0])))
    {
        snap.shotList[snap.shotCount++] = {from, a};
    }
}

void addTrip(const glm::vec3& from, const glm::vec3& to, Expect expect, const char* what)
{
    if (snap.tripCount < maxTrips)
    {
        Trip& t  = snap.trips[snap.tripCount++];
        t.from   = from;
        t.to     = to;
        t.expect = expect;
        q_strlcpy(t.what, what, sizeof(t.what));
    }
}

// One aim from `start` towards `end`: resolved and printed; a landing (valid or snapped) checked as the server takes it
// and, snapped, within the snap's reach of the spot aimed at.
Aim aimAt(const char* what, const glm::vec3& start, const glm::vec3& end)
{
    const Aim a = resolve(start, end);
    Con_Printf("%s: %s: %s, aimed %.0f %.0f %.0f, lands %.0f %.0f %.0f\n",
               testName,
               what,
               kind(a.landing),
               a.hit.x,
               a.hit.y,
               a.hit.z,
               a.spot.x,
               a.spot.y,
               a.spot.z);
    if (a.landing != Landing::None)
    {
        check(takes(a.spot), va("%s: lands where his box fits on a floor", what));
    }
    if (a.landing == Landing::Snapped)
    {
        check(flat(a.spot, a.hit) <= vr_teleport_snap.value + 0.5f &&
                  a.spot.z >= a.hit.z - vr_teleport_snap_drop.value - 0.5f &&
                  a.spot.z <= a.hit.z + vr_teleport_snap.value + 0.5f,
              va("%s: snapped within reach (%.1f across, %.1f down)", what, flat(a.spot, a.hit), a.hit.z - a.spot.z));
    }
    addShot(start, a);
    return a;
}

// Whether his box gets from `a` to `b` (a gap's test: narrower than him, it doesn't).
[[nodiscard]] bool passes(const glm::vec3& a, const glm::vec3& b)
{
    glm::vec3 lo, hi;
    playerBox(lo, hi);
    const auto tr = worldtrace::hostedMove(snap.seat, a, lo, hi, b, MOVE_NOMONSTERS, 0);
    return tr && !tr->startsolid && tr->fraction >= 1.f;
}

void brushHoles()
{
    const float z0 = 24.f; // his origin on the hall's floor

    Aim a = aimAt("open floor", {0.f, -600.f, z0}, {0.f, -300.f, -60.f});
    check(a.landing == Landing::Valid && za::fabs(a.spot.z - z0) < 1.5f, "open floor: valid where aimed");

    a = aimAt("wall at chest height", {100.f, -100.f, 60.f}, {400.f, -100.f, 60.f});
    check(a.landing == Landing::Snapped && a.spot.x < 256.f && za::fabs(a.spot.z - z0) < 1.5f,
          va("wall at chest height: snapped to its foot (%s, x %.1f, z %.1f)", kind(a.landing), a.spot.x, a.spot.z));
    if (a.landing == Landing::Snapped)
    {
        addTrip({100.f, -100.f, z0}, a.spot, Expect::Arrive, "the wall's snapped spot");
    }

    a = aimAt("floor at a wall's foot", {100.f, -100.f, 60.f}, {254.f, -100.f, -40.f});
    check(a.landing != Landing::None && a.spot.x < 256.f, va("floor at a wall's foot: lands (%s)", kind(a.landing)));

    a = aimAt("stairs", {320.f, -700.f, z0}, {320.f, -440.f, 40.f});
    check(a.landing != Landing::None, va("stairs: lands (%s)", kind(a.landing)));
    a = aimAt("a stair's riser", {320.f, -640.f, 40.f}, {320.f, -300.f, 40.f});
    check(a.landing == Landing::Snapped && a.spot.y < -480.f,
          va("a stair's riser: snapped onto a step before it (%s, y %.0f z %.0f)", kind(a.landing), a.spot.y, a.spot.z));

    a = aimAt("a ledge's lip from below", {100.f, -100.f, z0}, {300.f, -100.f, 150.f});
    check(a.landing == Landing::Snapped && za::fabs(a.spot.z - (128.f + z0)) < 1.5f && a.spot.x > 256.f,
          va("a ledge's lip from below: snapped onto its top (%s, x %.0f z %.0f)", kind(a.landing), a.spot.x, a.spot.z));
    if (a.landing == Landing::Snapped)
    {
        addTrip({100.f, -100.f, z0}, a.spot, Expect::Arrive, "the ledge's snapped spot");
    }

    // The gaps: narrower than his box (checked: else the case shows nothing), never aimed through; the same aim through
    // the open end of the wall lands beyond it (the aims come down 100 units past the wall).
    a = aimAt("past the wall's open end", {0.f, 100.f, z0}, {0.f, 400.f, 10.f});
    check(a.landing == Landing::Valid && a.spot.y > 272.f,
          va("past the wall's open end: lands beyond the wall (%s, y %.0f)", kind(a.landing), a.spot.y));
    const bool gate = passes({-276.f, 200.f, z0}, {-276.f, 330.f, z0});
    check(!gate, "the bar gate's gaps are narrower than his box");
    constexpr float positions[]{-276.f, -308.f};
    for (const float x : positions)
    {
        a = aimAt("the bar gate", {x, 100.f, z0}, {x, 400.f, 10.f});
        check(a.landing == Landing::None || a.spot.y < 256.f,
              va("the bar gate at x %.0f: never beyond it (%s, y %.0f)", x, kind(a.landing), a.spot.y));
    }
    const bool pillars = passes({348.f, 400.f, z0}, {348.f, 520.f, z0});
    check(!pillars, "the pillars' gaps are narrower than his box");
    a = aimAt("the pillars", {348.f, 300.f, z0}, {348.f, 600.f, 10.f});
    check(a.landing == Landing::None || a.spot.y < 448.f,
          va("the pillars: never beyond them (%s, y %.0f)", kind(a.landing), a.spot.y));

    a = aimAt("the ceiling", {0.f, -600.f, z0}, {0.f, -560.f, 400.f});
    check(a.landing == Landing::None, va("the ceiling: red, no floor within reach (%s)", kind(a.landing)));
}

// The map's teleporters: one standing free aimed through (beyond it), one in an alcove aimed into.
void gates()
{
    glm::vec3 lo, hi;
    playerBox(lo, hi);
    bool            through = false, into = false;
    int             count = 0;
    progs::ServerVm serverVm;
    for (int i = 1; i < qcvm->num_edicts && !(through && into); i++)
    {
        edict_t* e = EDICT_NUM(i);
        // A teleporter (aimed through or into), or any other trigger's volume (aimed through: no trigger is solid to
        // the aim; the tutorial's trigger_once).
        const bool teleporter = !ZA_STRCMP(PR_GetString(e->v.classname), "trigger_teleport") &&
                                PR_GetString(e->v.target)[0];
        if (e->free || static_cast<int>(e->v.solid) != SOLID_TRIGGER ||
            ZA_STRNCMP(PR_GetString(e->v.classname), "trigger_", 8) != 0 || (!teleporter && through))
        {
            continue;
        }
        count += teleporter ? 1 : 0;
        const glm::vec3 mn{e->v.absmin[0], e->v.absmin[1], e->v.absmin[2]};
        const glm::vec3 mx{e->v.absmax[0], e->v.absmax[1], e->v.absmax[2]};
        const glm::vec3 c = (mn + mx) * 0.5f;
        for (int axis = 0; axis < 2 && !(through && into); axis++)
        {
            constexpr float signs[]{1.f, -1.f};
            for (const float sign : signs)
            {
                if (mx[1 - axis] - mn[1 - axis] < 40.f)
                {
                    continue; // (too narrow to walk into)
                }
                glm::vec3 d{0.f};
                d[axis]           = sign;
                const float half  = (mx[axis] - mn[axis]) * 0.5f;
                const auto  stand = [&](float out) -> za::Optional<glm::vec3>
                {
                    const glm::vec3 p = c + d * out;
                    const glm::vec3 at{p.x, p.y, mn.z - lo.z + 18.f};
                    const auto tr = worldtrace::hostedMove(snap.seat, at, lo, hi, at - glm::vec3{0.f, 0.f, 64.f}, MOVE_NOMONSTERS, 0);
                    if (!tr || tr->startsolid || tr->fraction >= 1.f || tr->plane.normal[2] < 0.75f)
                    {
                        return za::nullOpt;
                    }
                    return za::makeOptional(worldtrace::endPos(*tr));
                };
                const auto nearSpot = stand(-(half + 48.f));
                if (!nearSpot || !passes(*nearSpot, *nearSpot + d * 40.f))
                {
                    continue;
                }
                const auto farSpot = stand(half + 56.f);
                if (farSpot && !through && passes(*nearSpot, *farSpot))
                {
                    // Free standing: aimed at the floor just beyond it (the box comes down there: the line drops 18
                    // units over 1.5 of the way, its feet 12 over the floor).
                    through               = true;
                    const glm::vec3 end   = *nearSpot + (*farSpot - *nearSpot) * 1.5f - glm::vec3{0.f, 0.f, 18.f};
                    const char*     klass = PR_GetString(e->v.classname);
                    const Aim       a     = aimAt(va("%s %d aimed through", klass, i), *nearSpot, end);
                    check(a.landing != Landing::None && glm::dot(a.spot - c, d) > half,
                          va("%s %d: the aim goes through it and lands beyond (%s, %.0f past its middle, its half %.0f)",
                             klass,
                             i,
                             kind(a.landing),
                             glm::dot(a.spot - c, d),
                             half));
                    if (a.landing != Landing::None && teleporter)
                    {
                        addTrip(*nearSpot, a.spot, Expect::Arrive, "beyond a teleporter");
                    }
                }
                else if (!farSpot && !into && teleporter)
                {
                    // An alcove (a wall behind it): aimed into it, at chest height.
                    into                = true;
                    const glm::vec3 end = c + d * (half + 64.f);
                    const Aim a = aimAt(va("teleporter %d aimed into", i), *nearSpot, {end.x, end.y, nearSpot->z + 12.f});
                    const bool in = a.spot.x + hi.x > mn.x && a.spot.x + lo.x < mx.x && a.spot.y + hi.y > mn.y &&
                                    a.spot.y + lo.y < mx.y && a.spot.z + hi.z > mn.z && a.spot.z + lo.z < mx.z;
                    check(a.landing != Landing::None && in,
                          va("teleporter %d: aimed into, it lands in the gate (%s)", i, kind(a.landing)));
                    if (a.landing != Landing::None)
                    {
                        addTrip(*nearSpot, a.spot, Expect::Fired, "into a teleporter");
                    }
                }
            }
        }
    }
    Con_Printf("%s: %d teleporters, one aimed through %d, one aimed into %d\n", testName, count, through ? 1 : 0, into ? 1 : 0);
    if (count > 0)
    {
        check(through || into, "a teleporter was tested");
    }
}

// The player put at `at` (standing still), facing `towards`.
void place(edict_t* p, const glm::vec3& at, const glm::vec3& towards)
{
    progs::ServerVm serverVm;
    for (int k = 0; k < 3; k++)
    {
        p->v.origin[k] = p->v.oldorigin[k] = at[k];
        p->v.velocity[k]                   = 0.f;
    }
    p->v.angles[PITCH] = p->v.angles[ROLL] = p->v.v_angle[PITCH] = p->v.v_angle[ROLL] = 0.f;
    p->v.angles[YAW] = p->v.v_angle[YAW] = glm::degrees(za::atan2(towards.y - at.y, towards.x - at.x));
    p->v.fixangle                        = 1;
    SV_LinkEdict(p, false);
}

void finish()
{
    snap.tally.verdict(testName);
    snap.active = false;
}

void test_f()
{
    if (snap.active)
    {
        Con_Printf("%s: already running\n", testName);
        return;
    }
    snap        = SnapTest{};
    snap.shots  = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
    snap.active = true;
    Con_Printf("%s: start\n", testName);
}

} // namespace

void snapTestInit()
{
    Cmd_AddCommand("vr_teleport_snap_test", test_f);
}

void snapTestTick(int seat, bool active)
{
    if (!snap.active)
    {
        return;
    }
    if (snap.seat < 0)
        snap.seat = seat;
    if (snap.seat != seat)
        return;
    edict_t* p = progs::loopbackPlayer(seat);
    if (++snap.frames > giveUpFrames)
    {
        check(false, va("timed out (phase %d, item %d)", snap.phase, snap.item));
        finish();
        return;
    }
    if (!p)
    {
        return;
    }
    const glm::vec3 at{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
    switch (snap.phase)
    {
        case 0: // in the game, on the ground: the aims
            if (snap.frames < 10 || !active || !(static_cast<int>(p->v.flags) & FL_ONGROUND))
            {
                return;
            }
            if (!q_strcasecmp(sv.name, "vrbrushholes"))
            {
                brushHoles();
            }
            gates();
            if (snap.tally.passed + snap.tally.failed == 0)
            {
                check(false, va("nothing to test on %s (vrbrushholes, or a map with teleporters)", sv.name));
            }
            snap.phase  = snap.shots ? 1 : 2;
            snap.item   = 0;
            snap.frames = 0;
            return;
        case 1: // the screenshots: each landing drawn from where it was aimed
            if (snap.item >= snap.shotCount)
            {
                snap.phase  = 2;
                snap.item   = 0;
                snap.frames = 0;
                return;
            }
            if (snap.frames == 1)
            {
                place(p, snap.shotList[snap.item].from, snap.shotList[snap.item].aim.spot);
                showForTest(snap.shotList[snap.item].aim, shotFrames + 4);
            }
            else if (snap.frames == shotFrames)
            {
                Cbuf_AddText("screenshot\n");
            }
            else if (snap.frames > shotFrames + 4)
            {
                snap.item++;
                snap.frames = 0;
            }
            return;
        case 2: // the landings sent: placed at the aim's start, settled, sent
            if (snap.item >= snap.tripCount)
            {
                finish();
                return;
            }
            if (snap.frames == 1)
            {
                place(p, snap.trips[snap.item].from, snap.trips[snap.item].to);
            }
            else if (snap.frames == 12)
            {
                snap.sentAt = status().sent;
                sendForTest(snap.trips[snap.item].to);
            }
            else if (snap.frames == 40)
            {
                const Trip& t = snap.trips[snap.item];
                const float d = glm::distance(at, t.to);
                check(status().sent == snap.sentAt + 1 && (t.expect == Expect::Arrive ? d < 2.f : d > 64.f),
                      va("%s: sent, he %s (%.1f from the spot)",
                         t.what,
                         t.expect == Expect::Arrive ? "arrives" : "is teleported on",
                         d));
                snap.item++;
                snap.frames = 0;
            }
            return;
        default:
            finish();
            return;
    }
}

} // namespace qvr::teleport
