// vr_teleport_snaptest.cpp -- vr_teleport_snap_test [shots] (teleport2; Debug > Tests > Teleport: Snap, Ghost and
// Gates): the teleport's aim (teleport::resolve) on the map loaded, as the hand's aim resolves it, then landings sent
// as a release sends them and the server's answer checked.
//  - vrbrushholes (its places: make_vrbrushholes_map.py): open floor lands where aimed; a wall at chest height snaps to
//    its foot, within vr_teleport_snap; the floor at a wall's foot and the stairs land where his box fits on a floor; a
//    stair's riser snaps onto the step before it; the raised block's lip aimed at from under it snaps onto its top; the
//    bar gate's and the pillars' 24-unit gaps (narrower than his box: checked first) are never aimed through (the
//    wall's open end is); the ceiling is red (no floor within vr_teleport_snap_drop). The wall's and the lip's snapped
//    spots sent: he arrives there (the server takes them).
//  - any map with a teleporter (trigger_teleport with a target), one standing free (floor on both sides) and one in an
//    alcove (the start map's skill gates) aimed into: a seamless one leads the aim on to a landing in its far room,
//    sent: he arrives there; one that isn't, or whose opening he doesn't fit, is landed in, sent: it fires (he ends up
//    away from the spot). Another trigger is aimed through, the landing beyond it.
// "shots": each landing drawn (the ghost, tinted) for a moment from the case's start, facing it, and a screenshot.
// Ends "teleport snap: N passed, M failed".

#include "vr_seat_observations.hpp"
#include "vr_teleport.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "strl_fn.h"
#include "vr_testkit.hpp"
#include "vr_trace_hosted.hpp"
#include "world.h"
#include "vr_host_status.h"
#include "vr_local_motion.hpp"
#include "vr_teleport_fixture.hpp"
#include "vr_seat_ctx.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Fabs.hpp"

namespace qvr::teleport
{
namespace
{

constexpr const char* testName     = "teleport snap";
constexpr int         giveUpFrames = 600; // a step taking longer: FAIL "timed out"
constexpr int         maxTrips     = 6;
constexpr int         shotFrames   = 12; // a landing drawn this long before its screenshot

enum class Expect
{
    Arrive,  // he stands on the spot
    Fired,   // a teleporter took him on (away from the spot)
    Refused, // the server doesn't put him there: a client's false claim
};

struct Trip
{
    glm::vec3 from{0.f};
    glm::vec3 to{0.f};
    Expect    expect{Expect::Arrive};
    bool      through{false}; // `aim` sent for the server to resolve, through a teleporter
    glm::vec3 aim{0.f};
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

    int       showFrames{};
    bool      forced{}, forcedThrough{};
    glm::vec3 target{};
    Aim       preview{};

    void check(bool ok, const char* what)
    {
        if (tally.check(ok, testName, what))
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
        playerBox(seat, lo, hi);
        const auto fit   = worldtrace::host().move(seat, o, lo, hi, o, MOVE_NOMONSTERS, 0);
        const auto under = worldtrace::host().move(seat, o, lo, hi, o - glm::vec3{0.f, 0.f, 4.f}, MOVE_NOMONSTERS, 0);
        return fit && !fit->startsolid && under && under->fraction < 1.f && under->plane.normal[2] >= 0.7f;
    }

    [[nodiscard]] float flat(const glm::vec3& a, const glm::vec3& b)
    {
        return glm::length(glm::vec2{a.x - b.x, a.y - b.y});
    }

    void addShot(const glm::vec3& from, const Aim& a)
    {
        if (shotCount < static_cast<int>(sizeof(shotList) / sizeof(shotList[0])))
        {
            shotList[shotCount++] = {from, a};
        }
    }

    void addTrip(const glm::vec3& from, const glm::vec3& to, Expect expect, const char* what)
    {
        if (tripCount < maxTrips)
        {
            Trip& t  = trips[tripCount++];
            t.from   = from;
            t.to     = to;
            t.expect = expect;
            q_strlcpy(t.what, what, sizeof(t.what));
        }
    }

    // One aim from `start` towards `end`: resolved and printed; a landing (valid or snapped) checked as the server
    // takes it and, snapped, within the snap's reach of the spot aimed at.
    Aim aimAt(const char* what, const glm::vec3& start, const glm::vec3& end)
    {
        const Aim a = resolve(seat, start, end);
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
        playerBox(seat, lo, hi);
        const auto tr = worldtrace::host().move(seat, a, lo, hi, b, MOVE_NOMONSTERS, 0);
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

        // The gaps: narrower than his box (checked: else the case shows nothing), never aimed through; the same aim
        // through the open end of the wall lands beyond it (the aims come down 100 units past the wall).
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

    // Teleporter `i` (its trigger mn..mx) aimed into from `from` towards `end`: on to its far room, or into its trigger.
    void teleporterAim(int i, const Aim& a, const glm::vec3& from, const glm::vec3& end, const glm::vec3& mn, const glm::vec3& mx)
    {
        const glm::vec3 &lo = a.mins, &hi = a.maxs;
        const bool       in = a.spot.x + hi.x > mn.x && a.spot.x + lo.x < mx.x && a.spot.y + hi.y > mn.y &&
                              a.spot.y + lo.y < mx.y && a.spot.z + hi.z > mn.z && a.spot.z + lo.z < mx.z;
        check(a.landing != Landing::None && (a.through > 0 || a.atGate || in),
              va("teleporter %d: aimed into, it %s (%s)",
                 i,
                 a.through > 0 ? "leads on to its far room"
                 : a.taken     ? "takes him to its exit"
                 : a.atGate    ? "is stopped before it"
                               : "is landed in",
                 kind(a.landing)));
        if (a.landing == Landing::None)
        {
            return;
        }
        // (sent as update sends it: before a gate he doesn't fit he stays, as a walker would)
        addTrip(from, a.spot, a.taken || !(a.through > 0 || a.atGate) ? Expect::Fired : Expect::Arrive, "into a teleporter");
        trips[tripCount - 1].through = a.through > 0 || a.atGate;
        trips[tripCount - 1].aim     = end;
        if (a.through > 0)
        {
            // A client that names the far room's spot itself as its aim's end: the server follows that aim from where
            // it has him, and no opening is on the way.
            addTrip(from, a.spot, Expect::Refused, "a false aim's end beyond a teleporter");
            trips[tripCount - 1].through = true;
            trips[tripCount - 1].aim     = a.spot;
        }
    }

    // The map's teleporters: one standing free aimed through (beyond it), one in an alcove aimed into.
    void gates()
    {
        glm::vec3 lo, hi;
        playerBox(seat, lo, hi);
        bool                                 through = false, into = false;
        int                                  count = 0;
        za::Vector<teleportfixture::Trigger> triggers;
        qvr::seatobs::fixture().teleportTests.triggers(triggers);
        for (const auto& trigger : triggers)
        {
            if (through && into)
                break;
            const bool teleporter = trigger.teleporter;
            if (!teleporter && through)
                continue;
            count += teleporter ? 1 : 0;
            const int       i  = trigger.index;
            const auto&     mn = trigger.mins;
            const auto&     mx = trigger.maxs;
            const glm::vec3 c  = (mn + mx) * 0.5f;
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
                        const auto tr = worldtrace::host()
                                            .move(seat, at, lo, hi, at - glm::vec3{0.f, 0.f, 64.f}, MOVE_NOMONSTERS, 0);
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
                        const char*     klass = trigger.name;
                        const Aim       a     = aimAt(va("%s %d aimed through", klass, i), *nearSpot, end);
                        if (teleporter)
                        {
                            teleporterAim(i, a, *nearSpot, end, mn, mx);
                            continue;
                        }
                        check(a.landing != Landing::None && glm::dot(a.spot - c, d) > half,
                              va("%s %d: the aim goes through it and lands beyond (%s, %.0f past its middle, its half %.0f)",
                                 klass,
                                 i,
                                 kind(a.landing),
                                 glm::dot(a.spot - c, d),
                                 half));
                    }
                    else if (!farSpot && !into && teleporter)
                    {
                        // An alcove (a wall behind it): aimed into it, at chest height.
                        into                 = true;
                        const glm::vec3 past = c + d * (half + 256.f);
                        const glm::vec3 end{past.x, past.y, nearSpot->z + 6.f};
                        teleporterAim(i, aimAt(va("teleporter %d aimed into", i), *nearSpot, end), *nearSpot, end, mn, mx);
                    }
                }
            }
        }
        Con_Printf("%s: %d teleporters, one aimed through %d, one aimed into %d\n",
                   testName,
                   count,
                   through ? 1 : 0,
                   into ? 1 : 0);
        if (count > 0)
        {
            check(through || into, "a teleporter was tested");
        }
    }

    // The player put at `at` (standing still), facing `towards`.
    void place(const glm::vec3& at, const glm::vec3& towards)
    {
        qvr::seatobs::fixture().teleportTests.place(seat, at, glm::degrees(za::atan2(towards.y - at.y, towards.x - at.x)), false);
    }

    void finish()
    {
        tally.verdict(testName);
        active = false;
    }

    void tick(bool vrActive)
    {
        const auto player = localmotion::host().sample(seat);
        if (++frames > giveUpFrames)
        {
            check(false, va("timed out (phase %d, item %d)", phase, item));
            finish();
            return;
        }
        if (!player.valid)
        {
            return;
        }
        const auto& at = player.origin;
        switch (phase)
        {
            case 0: // in the game, on the ground: the aims
                if (frames < 10 || !vrActive || !player.onGround)
                {
                    return;
                }
                if (!q_strcasecmp(VR_HostMapName(), "vrbrushholes"))
                {
                    brushHoles();
                }
                gates();
                if (tally.passed + tally.failed == 0)
                {
                    check(false, va("nothing to test on %s (vrbrushholes, or a map with teleporters)", VR_HostMapName()));
                }
                phase  = shots ? 1 : 2;
                item   = 0;
                frames = 0;
                return;
            case 1: // the screenshots: each landing drawn from where it was aimed
                if (item >= shotCount)
                {
                    phase  = 2;
                    item   = 0;
                    frames = 0;
                    return;
                }
                if (frames == 1)
                {
                    place(shotList[item].from, shotList[item].aim.spot);
                    preview    = shotList[item].aim;
                    showFrames = shotFrames + 4;
                }
                else if (frames == shotFrames)
                {
                    Cbuf_AddText("screenshot\n");
                }
                else if (frames > shotFrames + 4)
                {
                    item++;
                    frames = 0;
                }
                return;
            case 2: // the landings sent: placed at the aim's start, settled, sent
                if (item >= tripCount)
                {
                    finish();
                    return;
                }
                if (frames == 1)
                {
                    place(trips[item].from, trips[item].through ? trips[item].aim : trips[item].to);
                }
                else if (frames == 12)
                {
                    sentAt        = status().sent;
                    forced        = true;
                    forcedThrough = trips[item].through;
                    target        = trips[item].through ? trips[item].aim : trips[item].to;
                }
                else if (frames == 40)
                {
                    const Trip& t = trips[item];
                    const float d = glm::distance(at, t.to);
                    check(status().sent == sentAt + 1 && (t.expect == Expect::Arrive ? d < 2.f : d > 64.f),
                          va("%s: sent, he %s (%.1f from the spot)",
                             t.what,
                             t.expect == Expect::Arrive  ? "arrives"
                             : t.expect == Expect::Fired ? "is teleported on"
                                                         : "is not put there",
                             d));
                    item++;
                    frames = 0;
                }
                return;
            default:
                finish();
                return;
        }
    }
};

void test_f()
{
    seat::withLocalSeat(Cmd_LocalSeat(),
                        [](const SeatCtx& ctx)
    {
        auto& test = seat::part<SnapTest>(ctx.mutableSeat(), seat::Part::TeleportSnap);
        if (test.active)
        {
            Con_Printf("%s: already running\n", testName);
            return;
        }
        test        = {};
        test.seat   = ctx.index();
        test.shots  = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "shots");
        test.active = true;
        Con_Printf("%s: start\n", testName);
    });
}
} // namespace

void snapTestInit()
{
    Cmd_AddCommand("vr_teleport_snap_test", test_f);
}

SnapAction snapTestTick(const SeatCtx& ctx, bool active, bool tracked, Aim& aim, glm::vec3& target)
{
    auto* test = seat::partIfMade<SnapTest>(ctx.mutableSeat(), seat::Part::TeleportSnap);
    if (!test || !test->active)
        return SnapAction::None;
    test->tick(active);
    if (test->showFrames > 0 && tracked)
    {
        --test->showFrames;
        aim = test->preview;
        return SnapAction::Show;
    }
    if (test->forced)
    {
        test->forced = false;
        target       = test->target;
        return test->forcedThrough ? SnapAction::SendThrough : SnapAction::Send;
    }
    return SnapAction::None;
}
} // namespace qvr::teleport
