// vr_flattp.cpp -- flatscreen play's over-the-shoulder third-person camera (vr_flattp.hpp; docs/vr-port/FLATPLAY.md,
// "The third-person camera").
//
// The state is one camera's: how far out along its arm it stands (`share`, 0..1 of the arm the settings ask for), which
// shoulder it is on (`side`, -1 left .. 1 right, eased through a swap), and what the last drawn frame had (its pivot,
// its place). It is stepped once a drawn frame, in V_CalcRefdef (view); everything that asks for the camera between
// (the crosshair's point, the pose's question whether the view is his own eyes) reads it without stepping it, with the
// sweep redone for its own eye and aim: the camera it is told is never further out than that sweep allows either.
//
// vr_flat_tp_test (where he stands, a gun in hand; with no map loaded it loads e1m1 first, and with no gun in the main
// hand it gives him the grunt's two-handed one, impulse 154; god and notarget): the option off leaves the view exactly
// as it was; on, in the open the camera stands at the offsets; backed into a wall it is pulled in; a walk round the
// room turning and strafing along its walls and corners never has the camera in a wall or a wall between it and the
// eye; the gun's shot (the visor crosshair's trace of it) lands on the camera's crosshair point; aiming down the sights
// goes into his eyes (vr_flat_tp_aim 0) and back out after, or stays out drawn in (vr_flat_tp_aim 1) with the gun still
// on the point; the camera turned (vr_flat_tp_pitch / _yaw / _roll) turns the drawn view by them, leaves the aim's
// point where it was and the shot on the moved crosshair, and aiming down the sights is first person on the look again;
// dead (impulse 195, vr_flat_tp_death 1) the camera stays out on the ragdoll's head, no first-person death view, no
// dead roll. `vr_flat_tp_test shots` takes a screenshot in the open, against the wall, in each aim, turned and dead.

#include "vr_flattp.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_flat.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "common.h"
#include "bspfile.h"
#include "cvar.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "client.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "vr_seat.hpp"
#include "vr_climb.hpp"
#include "vr_deathview.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatxhair.hpp"
#include "vr_flycam.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_progs.hpp"
#include "vr_scenario.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"


namespace qvr::flattp
{
namespace
{

constexpr float backMost   = 400.f; // vr_flat_tp_back's range
constexpr float sideMost   = 64.f;  // vr_flat_tp_right's
constexpr float upMost     = 256.f; // vr_flat_tp_up's (and as far down): room for a bird's eye view
constexpr float pitchMost  = 90.f;  // vr_flat_tp_pitch's range, and the turned view's pitch at most
constexpr float turnMost   = 180.f; // vr_flat_tp_yaw's and _roll's
constexpr float liftMost   = 64.f;  // vr_flat_tp_death_lift's
constexpr float followEase = 0.1f; // seconds (time constant) the pivot eases over onto the ragdoll's head, following it
constexpr float aheadLeast = 0.05f; // the look's line this little ahead of the turned view at the least (aimShift: off the screen)
constexpr float probeMost = 16.f; // vr_flat_tp_probe's: the eye stands 16 from a wall at the nearest (his box's half width)
constexpr float awayMin  = 0.5f; // the camera this far off the eye counts as away from it
constexpr float headNear = 8.f;  // the body's fade reaches vr_flat_tp_fade_min this near the eye
constexpr float swapBelow = 0.5f; // the near shoulder's arm clear for less than this share: swap, if the other is clearer
constexpr float swapBetter = 0.25f; // by this much
constexpr float swapBack   = 0.9f;  // and back once the near shoulder's arm is clear this far again

struct FlattpState
{
    float     share{1.f};     // how far out along the arm (0..1), its shoulder's leg drawn in by `reach`
    float     reach{1.f};     // how far out the shoulder's leg goes (0..1; drawnIn): a wall at the shoulder draws it in
    float     side{1.f};      // -1 the left shoulder .. 1 the right, eased through a swap
    bool      swapped{false}; // on the other shoulder for now (vr_flat_tp_auto_swap)
    double    lastTime{-1e9};
    bool      drawn{false}; // the last frame drew from the camera
    glm::vec3 pivot{0.f};   // the last drawn frame's eye, its walk bob left out
    glm::vec3 cam{0.f};     // and its camera
    glm::vec3 inOrg{0.f};   // the view as it came in and went out (the test's "off leaves it as it was")
    glm::vec3 outOrg{0.f};
    float     offLen{0.f};       // the camera's distance off the eye, last drawn
    float     allowed{1.f};      // the share of the arm its sweep allowed, last drawn
    float     reachTo{1.f};      // and of the shoulder's leg (reach eases out to it)
    float     lastFovScale{1.f}; // what the field of view was last recalculated for
    glm::vec3 aim{0.f};          // the look the last drawn frame's arm was put out from (pitch, yaw, 0)
    glm::vec3 inAngles{0.f}; // the view's angles as they came in (Quake's dead roll left out) and went out (the turn)
    glm::vec3 outAngles{0.f};
    bool      followSet{false};  // following the ragdoll: the pivot eased onto its head (followAt), there (followTo)
    bool      followBody{false}; // and the body's head found
    glm::vec3 followAt{0.f};
    glm::vec3 followTo{0.f};
};

// One camera answered for an eye and an aim this frame (the crosshair asks several times a pose).
struct Memo
{
    glm::vec3 eye{0.f}, aim{0.f}, cam{0.f};
    float     share{-1.f}, side{0.f}, reach{-1.f};
    int       frame{-1};
};
// A seat's third-person camera (SPLITSCREEN.md, phase 4a): the seat owns it (seat::Part::FlatTp).
struct SeatTp
{
    FlattpState st;
    Memo        memo;
};

// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatTp)
[[nodiscard]] SeatTp& seatTp()
{
    return seat::part<SeatTp>(seat::current(), seat::Part::FlatTp);
}
[[nodiscard]] FlattpState& st()
{
    return seatTp().st;
}
[[nodiscard]] Memo& memo()
{
    return seatTp().memo;
}

[[nodiscard]] float preferredSide()
{
    return vr_flat_tp_side.value != 0.f ? -1.f : 1.f; // 0 the right shoulder, 1 the left
}

// How far the camera is drawn in while aiming down the sights: 1 out at the offsets, 0 in his eyes (vr_flat_tp_aim 0),
// vr_flat_tp_aim_scale (vr_flat_tp_aim 1).
[[nodiscard]] float aimShare()
{
    const float ads = geom::smooth01(flatsight::adsShare());
    if (vr_flat_tp_aim.value == 0.f)
    {
        return 1.f - ads;
    }
    return 1.f - ads * (1.f - za::clamp(vr_flat_tp_aim_scale.value, 0.1f, 1.f));
}

// The view's turn off the look (vr_flat_tp_pitch / _yaw / _roll), gone over the sights' travel either way (sighting
// looks along the gun: the turned view is not aimed with; his words 2026-12-01, "Going into ADS will normally use the
// first-person camera").
[[nodiscard]] glm::vec3 turn()
{
    const float k = 1.f - geom::smooth01(flatsight::adsShare());
    return glm::vec3{za::clamp(vr_flat_tp_pitch.value, -pitchMost, pitchMost),
                     za::clamp(vr_flat_tp_yaw.value, -turnMost, turnMost),
                     za::clamp(vr_flat_tp_roll.value, -turnMost, turnMost)} *
           k;
}

// The camera's arm off the eye, in the look's frame (yaw and pitch, no roll), in two legs as the third-person games
// sweep it: out to the shoulder `side` and up first, then back. A wall behind stops it over the shoulder, not in his
// head; a wall at the shoulder's side stops it short of the shoulder. Its share: how far along the two, by length.
struct Arm
{
    glm::vec3               side{0.f}; // eye -> over the shoulder
    glm::vec3               back{0.f}; // -> the camera
    [[nodiscard]] glm::vec3 whole() const
    {
        return side + back;
    }
    [[nodiscard]] float length() const
    {
        return glm::length(side) + glm::length(back);
    }
    [[nodiscard]] glm::vec3 at(float share) const
    {
        const float a = glm::length(side), b = glm::length(back);
        const float d = za::clamp(share, 0.f, 1.f) * (a + b);
        if (d <= a)
        {
            return a > 0.f ? side * (d / a) : glm::vec3{0.f};
        }
        return side + (b > 0.f ? back * ((d - a) / b) : glm::vec3{0.f});
    }
};

[[nodiscard]] Arm armFor(const glm::vec3& aim, float side)
{
    glm::vec3 fwd{}, right{}, up{};
    hands::angleVectors({aim.x, aim.y, 0.f}, fwd, right, up);
    const float back = za::clamp(vr_flat_tp_back.value, 0.f, backMost);
    const float out  = za::clamp(vr_flat_tp_right.value, 0.f, sideMost);
    const float lift = za::clamp(vr_flat_tp_up.value, -upMost, upMost);
    // (Sighted with the camera kept out, vr_flat_tp_aim 1, only the back's leg draws in: the shoulder's stays, so his
    // head stays off the crosshair.)
    const float k     = aimShare();
    const float kSide = vr_flat_tp_aim.value != 0.f ? 1.f : k;
    return {(right * (out * side) + up * lift) * kSide, -fwd * (back * k)};
}

[[nodiscard]] float probe()
{
    return za::clamp(vr_flat_tp_probe.value, 0.f, probeMost);
}

// The camera's share of `arm` its sweep allows from `eye`: the shoulder's leg, then (all of that clear) the back's.
[[nodiscard]] float allowedShare(const glm::vec3& eye, const Arm& arm)
{
    const float total = arm.length();
    if (total < 0.01f)
    {
        return 1.f;
    }
    const float a     = glm::length(arm.side);
    const float first = a < 0.01f ? a : worldtrace::ballClearAlong(eye, eye + arm.side, probe());
    if (first < a - 0.01f)
    {
        return first / total;
    }
    const float b = glm::length(arm.back);
    return (a + (b < 0.01f ? b : worldtrace::ballClearAlong(eye + arm.side, eye + arm.whole(), probe()))) / total;
}

// The share of the shoulder's leg of `arm` its sweep allows from `eye` (0..1).
[[nodiscard]] float shoulderShare(const glm::vec3& eye, const Arm& arm)
{
    const float a = glm::length(arm.side);
    return a < 0.01f ? 1.f : za::min(1.f, worldtrace::ballClearAlong(eye, eye + arm.side, probe()) / a);
}

// From the share of the whole arm allowedShare gave (`whole`): its shoulder's leg's (a shoulder leg blocked at `first`
// gave first / length; a clear one, more than its own length's share).
[[nodiscard]] float shoulderShareOf(const Arm& arm, float whole)
{
    const float a = glm::length(arm.side);
    return a < 0.01f ? 1.f : za::min(1.f, whole * arm.length() / a);
}

// The camera's share of `arm` its sweep allows from `eye`, its shoulder's leg taken as clear (drawn in to what its own
// sweep allowed): the back's leg's sweep from the shoulder.
[[nodiscard]] float backShare(const glm::vec3& eye, const Arm& arm)
{
    const float total = arm.length();
    if (total < 0.01f)
    {
        return 1.f;
    }
    const float b = glm::length(arm.back);
    return (glm::length(arm.side) +
            (b < 0.01f ? b : worldtrace::ballClearAlong(eye + arm.side, eye + arm.whole(), probe()))) /
           total;
}

// His note (2026-12-07): flush against a wall, a turn put the shoulder's leg into it and the camera came in to the
// shoulder, the back's leg dropped, "even if there's nothing behind the player". A wall at the shoulder draws in the
// shoulder's offset only (`reach`, 0..1 of that leg): the back's leg still goes back from where the shoulder stops.
[[nodiscard]] Arm drawnIn(Arm arm, float reach)
{
    arm.side *= reach;
    return arm;
}

[[nodiscard]] glm::vec3 flattpPlace(const glm::vec3& eye, const glm::vec3& aim, float share, float side, float reach)
{
    Arm full = armFor(aim, side);
    Arm arm  = drawnIn(full, za::min(reach, shoulderShare(eye, full)));
    return worldtrace::pullOutOfSolid(eye,
                                      worldtrace::keepOff(eye, eye + arm.at(za::min(share, backShare(eye, arm))), probe()));
}

// Following the ragdoll (followingBody): the pivot, eased onto its head's eyes vr_flat_tp_death_lift above them (no
// higher than the ceiling allows), or onto Quake's dead eye `eye` with no body to follow.
[[nodiscard]] glm::vec3 followPivot(const glm::vec3& eye, float dt)
{
    glm::vec3 to = eye;
    glm::vec3 body{0.f};
    st().followBody = deathview::bodyEyes(body);
    if (st().followBody)
    {
        to = body;
    }
    const float lift = za::clamp(vr_flat_tp_death_lift.value, 0.f, liftMost);
    if (lift > 0.f)
    {
        const trace_t tr = worldtrace::world(to, to + glm::vec3{0.f, 0.f, lift});
        to.z += tr.startsolid || tr.allsolid ? 0.f : za::max(0.f, tr.fraction * lift - probe());
    }
    if (!st().followSet)
    {
        st().followSet = true;
        st().followAt  = eye; // (from where the eyes were: eased onto the body, no jump)
    }
    const float k = dt > 0.f ? 1.f - za::exp(-dt / followEase) : 0.f;
    st().followTo = to;
    st().followAt += (to - st().followAt) * k;
    return st().followAt;
}

// The shoulder: the preferred one, or the other while the near side is blocked and the other is clearer.
// Returns the preferred side's sweep when it made one (allowedShare of armFor(aim, preferredSide())), -1 otherwise: the
// view's own sweep when the camera is on that side (nearly always) takes it, not up to ten traces again.
float stepSide(const glm::vec3& eye, const glm::vec3& aim, float dt)
{
    const float pref = preferredSide();
    float       mine = -1.f;
    if (vr_flat_tp_auto_swap.value == 0.f || vr_flat_tp_right.value <= 0.f)
    {
        st().swapped = false;
    }
    else
    {
        mine = allowedShare(eye, armFor(aim, pref));
        if (!st().swapped)
        {
            st().swapped = mine < swapBelow && allowedShare(eye, armFor(aim, -pref)) > mine + swapBetter;
        }
        else if (mine >= swapBack)
        {
            st().swapped = false;
        }
    }
    const float target = st().swapped ? -pref : pref;
    const float tau    = za::clamp(vr_flat_tp_ease_side.value, 0.f, 2.f);
    st().side          = tau <= 0.f ? target : geom::approachExp(st().side, target, dt, tau);
    if (za::abs(st().side - target) < 1e-3f)
    {
        st().side = target;
    }
    return mine;
}

void reset()
{
    st().share     = 1.f;
    st().reach     = 1.f;
    st().reachTo   = 1.f;
    st().side      = preferredSide();
    st().swapped   = false;
    st().drawn     = false;
    st().offLen    = 0.f;
    st().lastTime  = -1e9;
    st().followSet = false;
    st().outAngles = st().inAngles;
    memo()         = Memo{};
}

// The camera out as far as its sweep allows, its shoulder's offset too (nothing still easing out).
[[nodiscard]] bool outAsFar()
{
    return st().share >= st().allowed - 1e-3f && st().reach >= st().reachTo - 1e-3f;
}

// ---------------------------------------------------------------------------------------------------------------------------
// vr_flat_tp_test

constexpr double      phaseSeconds    = 8.0; // a step's give-up (a safety net: the steps wait on what they test)
constexpr int         settleFrames    = 10;
constexpr int         walkFrames      = 432; // 6 s at 72 frames a second
constexpr int         walkStrafeEvery = 72;
constexpr float       walkTurn        = 0.75f; // degrees a frame
constexpr int         dirCount        = 16;
constexpr int         readyPhase      = 50; // before step 1: a map in, a gun in the main hand, standing on the floor
constexpr int         readyFrames     = 72 * 30; // its give-up, in frames (vr_gametime starts again with a map)
constexpr const char* testMap = "e1m1"; // loaded when the test is started with no map (its steps were written there)

struct FlattpTest
{
    int            phase{0};
    double         phaseAt{0.0};
    int            frames{0};
    int            steady{0};
    bool           shots{false};
    bool           armAsked{false}; // impulse 154 sent (getting ready)
    testkit::Tally tally;
    int            offFrames{0}, offMoved{0};
    int            checked{0}, bad{0}; // frames with the camera checked, and in a wall / a wall between it and the eye
    char           firstBad[160]{};
    glm::vec3      lastOrigin{0.f};
    glm::vec3      lastHit{0.f};
    float          yaw{0.f};
    bool           strafeRight{false};
    char           startPos[96]{}; // "setpos x y z" of where it started (the aim's spot)
    glm::vec3      startOrigin{0.f};
    glm::vec3      point0{0.f}; // the aim's point before the camera turned
};
FlattpTest      test;                       // seat-shared: a test's own (one at a time)
const glm::vec3 testTurn{20.f, 15.f, 10.f}; // the camera's turn the test asks for (pitch, yaw, roll)

void check(bool ok, const char* what)
{
    if (ok)
    {
        Con_Printf("flattp: PASS %s\n", what);
    }
    test.tally.check(ok, "flattp", what);
}

void nextPhase(int phase)
{
    const float* o = cl_entities[cl.viewentity].origin;
    Con_Printf("flattp: step %d from %.0f %.0f %.0f, yaw %.0f, movetype %d\n",
               phase,
               o[0],
               o[1],
               o[2],
               cl.viewangles[YAW],
               sv.active && sv_player ? static_cast<int>(sv_player->v.movetype) : -1);
    test.phase   = phase;
    test.phaseAt = vr_gametime;
    test.frames  = 0;
    test.steady  = 0;
}

void shot()
{
    if (test.shots)
    {
        Cbuf_InsertText("screenshot\n");
    }
}

[[nodiscard]] float clearance(const glm::vec3& eye, float yaw)
{
    const glm::vec3 dir = hands::forward({0.f, yaw, 0.f});
    return worldtrace::world(eye, eye + dir * 2048.f).fraction * 2048.f;
}

// The yaw whose camera arm (the preferred shoulder's) is clearest, and then whose back is.
[[nodiscard]] float openYaw(const glm::vec3& eye)
{
    float best = 0.f, bestRoom = -1.f;
    for (int i = 0; i < dirCount * 2; i++)
    {
        const float yaw  = 180.f * static_cast<float>(i) / dirCount;
        const float room = allowedShare(eye, armFor({0.f, yaw, 0.f}, preferredSide())) * 4096.f +
                           clearance(eye, yaw + 180.f);
        if (room > bestRoom)
        {
            best     = yaw;
            bestRoom = room;
        }
    }
    return best;
}

// The yaw the nearest wall is at.
[[nodiscard]] float wallYaw(const glm::vec3& eye)
{
    float best = 0.f, bestRoom = 1e9f;
    for (int i = 0; i < dirCount; i++)
    {
        const float yaw  = 360.f * static_cast<float>(i) / dirCount;
        const float room = clearance(eye, yaw);
        if (room < bestRoom)
        {
            best     = yaw;
            bestRoom = room;
        }
    }
    return best;
}

// A yaw with a wall ahead to shoot at, some way off (the furthest such under 1200), the camera's arm clear behind and
// the gun's side of the view clear ahead as well as the middle.
[[nodiscard]] float targetYaw(const glm::vec3& eye)
{
    float best = 0.f, bestRoom = -1.f;
    for (int i = 0; i < dirCount * 2; i++)
    {
        const float     yaw      = 180.f * static_cast<float>(i) / dirCount;
        const glm::vec3 right    = hands::forward({0.f, yaw - 90.f, 0.f});
        const float     room     = za::min(clearance(eye, yaw), clearance(eye + right * 12.f, yaw));
        const bool      armClear = allowedShare(eye, armFor({0.f, yaw, 0.f}, preferredSide())) >= 0.999f;
        if (armClear && room > 128.f && room < 1200.f && room > bestRoom)
        {
            best     = yaw;
            bestRoom = room;
        }
    }
    return best;
}

// setpos leaves him in noclip: the test walks into the walls for real.
void walkMode()
{
    if (sv.active && sv_player && static_cast<int>(sv_player->v.movetype) == static_cast<int>(MOVETYPE_NOCLIP))
    {
        sv_player->v.movetype = static_cast<float>(MOVETYPE_WALK);
        noclip_anglehack      = false;
    }
}

void face(float pitch, float yaw)
{
    cl.viewangles[PITCH] = pitch;
    cl.viewangles[YAW]   = yaw;
    cl.viewangles[ROLL]  = 0.f;
}

// The camera this frame: in no wall, nothing between it and the eye.
void checkClear()
{
    if (!st().drawn)
    {
        return;
    }
    test.checked++;
    const trace_t tr      = worldtrace::world(st().cam, st().pivot);
    const bool    inWall  = worldtrace::clientSolid(st().cam);
    const bool    between = tr.startsolid || tr.allsolid || tr.fraction < 0.999f;
    if (inWall || between)
    {
        if (test.bad == 0)
        {
            q_snprintf(test.firstBad,
                       sizeof(test.firstBad),
                       "step %d frame %d: camera %.1f %.1f %.1f %s",
                       test.phase,
                       test.frames,
                       st().cam.x,
                       st().cam.y,
                       st().cam.z,
                       inWall ? "in a wall" : "behind a wall");
        }
        test.bad++;
    }
}

// The gun's shot (the visor crosshair's trace of the move's line) against the camera's crosshair point.
void checkAim(const char* when)
{
    glm::vec3           hit{0.f};
    float               offPx = 0.f;
    const hands::State& s     = hands::current();
    const glm::vec3     aim{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
    const glm::vec3     point = flatsight::crosshairHit(s, aim);
    const bool          known = flatxhair::lastHit(HAND_MAIN, hit, offPx);
    const float         range = glm::distance(point, st().cam);
    const float         miss  = glm::distance(hit, point);
    char                line[400];
    q_snprintf(line,
               sizeof(line),
               "%s: the shot lands %.2f units off the crosshair's point %.0f units away (%.1f px off the centre; "
               "point %.0f %.0f %.0f, hit %.0f %.0f %.0f, camera %.0f %.0f %.0f, muzzle %.0f %.0f %.0f)",
               when,
               miss,
               range,
               offPx,
               point.x,
               point.y,
               point.z,
               hit.x,
               hit.y,
               hit.z,
               st().cam.x,
               st().cam.y,
               st().cam.z,
               s.muzzle[HAND_MAIN].x,
               s.muzzle[HAND_MAIN].y,
               s.muzzle[HAND_MAIN].z);
    check(known && miss < 2.f + range * 0.01f && offPx < 6.f, line);
}

// A local game in, its player and view entity there (cl_entities is null with no map: the test touched it and crashed).
[[nodiscard]] bool inGame()
{
    return cls.state == ca_connected && cls.signon == SIGNONS && cl.worldmodel != nullptr && cl_entities != nullptr &&
           sv.active && sv_player != nullptr;
}

// A scene (vr_scenario, e.g. flat_tp_camera) asked for and its map not yet in or its things not yet placed.
[[nodiscard]] bool sceneLoading()
{
    return scenario::current()[0] != '\0' && !scenario::active();
}

// Step 1 begins where he stands now: the aim's spot (step 5 comes back to it).
void begin()
{
    const float* o = cl_entities[cl.viewentity].origin;
    q_snprintf(test.startPos, sizeof(test.startPos), "setpos %.1f %.1f %.1f\n", o[0], o[1], o[2]);
    test.startOrigin = geom::vec(o);
    walkMode();
    Cbuf_InsertText("vr_flat_tp 0\nvr_flat_tp_aim 0\n");
    nextPhase(1);
}

// Getting ready (the steps need a gun's crosshair: its hit is what step 5 waits on; the run script that armed him,
// flattp_test.sh, went with cleanup2): the map in, a gun in the main hand, alive, on the floor and still for a moment.
void readyFrame()
{
    FlattpTest& t = test;
    t.frames++;
    if (t.frames > readyFrames)
    {
        check(false, "timed out getting ready (a map in, a gun in the main hand, on the floor)");
        t.tally.verdict("flattp");
        t.phase = 0;
        return;
    }
    if (!inGame() || cl.stats[STAT_HEALTH] <= 0 || sceneLoading())
    {
        t.steady = 0;
        return;
    }
    sv_player->v.flags = static_cast<float>(static_cast<int>(sv_player->v.flags) | FL_GODMODE | FL_NOTARGET);
    const bool still   = (static_cast<int>(sv_player->v.flags) & FL_ONGROUND) != 0 &&
                         glm::length(geom::vec(sv_player->v.velocity)) < 1.f;
    t.steady           = still ? t.steady + 1 : 0;
    if (t.steady < settleFrames)
    {
        return; // (settled first: a scene's own gun, its `cmd impulse 154`, is in hand by then)
    }
    if (flatplay::heldIn(HAND_MAIN) < 0)
    {
        if (!t.armAsked)
        {
            Cbuf_InsertText("impulse 154\n");
            t.armAsked = true;
        }
        return;
    }
    begin();
}

void testFrame()
{
    FlattpTest& t = test;
    if (t.phase == 0)
    {
        return;
    }
    if (t.phase == readyPhase)
    {
        readyFrame();
        return;
    }
    t.frames++;
    char line[256];
    if (vr_gametime - t.phaseAt > phaseSeconds && t.phase != 99)
    {
        const float* o = cl_entities[cl.viewentity].origin;
        q_snprintf(line,
                   sizeof(line),
                   "timed out (step %d, frame %d: share %.3f of %.3f, ads %.2f, away %d, steady %d, origin %.0f %.0f %.0f, "
                   "yaw %.0f)",
                   t.phase,
                   t.frames,
                   st().share,
                   st().allowed,
                   flatsight::adsShare(),
                   away() ? 1 : 0,
                   t.steady,
                   o[0],
                   o[1],
                   o[2],
                   cl.viewangles[YAW]);
        check(false, line);
        Cbuf_InsertText("-forward\n-back\n-moveright\n-moveleft\nvr_flat_aim 0\n");
        nextPhase(99);
    }
    const glm::vec3 origin = geom::vec(cl_entities[cl.viewentity].origin);
    const glm::vec3 eye    = st().pivot;
    if (t.phase >= 2 && t.phase < 99)
    {
        checkClear();
    }
    switch (t.phase)
    {
        case 1: // the option off: the view leaves the hook exactly as it came
            t.offFrames++;
            t.offMoved += st().outOrg != st().inOrg || st().drawn ? 1 : 0;
            if (t.offFrames >= settleFrames)
            {
                q_snprintf(line,
                           sizeof(line),
                           "off: the view as it was on %d of %d frames, field of view x%.3f",
                           t.offFrames - t.offMoved,
                           t.offFrames,
                           fovScale());
                check(t.offMoved == 0 && fovScale() == 1.f && !away(), line);
                face(0.f, openYaw(st().inOrg));
                Cbuf_InsertText("vr_flat_tp 1\n");
                nextPhase(2);
            }
            break;
        case 2: // on, in the open: at the offsets
            t.steady = st().drawn && st().share >= 0.999f && st().side == preferredSide() ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                const glm::vec3 want = armFor({cl.viewangles[0], cl.viewangles[1], 0.f}, st().side).whole();
                const float     off  = glm::distance(st().cam - eye, want);
                q_snprintf(line,
                           sizeof(line),
                           "open: the camera %.2f units off where the offsets put it (%.1f off the eye, %.1f asked)",
                           off,
                           st().offLen,
                           glm::length(want));
                check(off < 0.5f && away(), line);
                shot();
                face(0.f, wallYaw(eye) + 180.f);
                Cbuf_InsertText("+back\n");
                t.lastOrigin = origin;
                nextPhase(3);
            }
            break;
        case 3: // backed into the nearest wall: pulled in
            t.steady     = glm::distance(origin, t.lastOrigin) < 0.05f && t.frames > 4 ? t.steady + 1 : 0;
            t.lastOrigin = origin;
            if (t.steady >= settleFrames)
            {
                const float asked = glm::length(armFor({cl.viewangles[0], cl.viewangles[1], 0.f}, st().side).whole());
                q_snprintf(line,
                           sizeof(line),
                           "wall: backed into it, the camera pulled in to %.1f of %.1f off the eye (share %.2f of "
                           "the arm, shoulder %.2f)",
                           st().offLen,
                           asked,
                           st().share,
                           st().side);
                check(st().offLen < asked - 1.f && st().drawn, line);
                shot();
                Cbuf_InsertText("-back\n+forward\n+moveright\n");
                t.yaw         = cl.viewangles[YAW];
                t.strafeRight = true;
                nextPhase(4);
            }
            break;
        case 4: // the walk: turning, strafing into the walls and corners
            t.yaw += walkTurn;
            face(0.f, t.yaw);
            t.phaseAt = vr_gametime; // (its length is counted in frames)
            if (t.frames % walkStrafeEvery == 0 && t.frames < walkFrames)
            {
                t.strafeRight = !t.strafeRight;
                Cbuf_InsertText(t.strafeRight ? "-moveleft\n+moveright\n" : "-moveright\n+moveleft\n");
            }
            if (t.frames >= walkFrames)
            {
                Cbuf_InsertText("-forward\n-moveright\n-moveleft\n");
                q_snprintf(line,
                           sizeof(line),
                           "walk: %d frames checked, %d with the camera in a wall or behind one%s%s",
                           t.checked,
                           t.bad,
                           t.bad ? ": first " : "",
                           t.firstBad);
                check(t.bad == 0 && t.checked >= walkFrames / 2, line);
                Cbuf_InsertText(t.startPos);
                nextPhase(5);
            }
            break;
        case 5:               // the aim: back where it started, facing a wall some way off with room behind
            if (t.yaw < 1e8f) // (not yet facing: back at the start for a few frames first)
            {
                t.steady = glm::distance(origin, t.startOrigin) < 1.f ? t.steady + 1 : 0;
                if (t.steady >= 3)
                {
                    walkMode();
                    face(0.f, targetYaw(eye));
                    t.yaw    = 1e9f;
                    t.steady = 0;
                }
                break;
            }
            {
                glm::vec3  hit{0.f};
                float      offPx = 0.f;
                const bool known = flatxhair::lastHit(HAND_MAIN, hit, offPx);
                t.steady         = known && glm::distance(hit, t.lastHit) < 0.2f &&
                                           cl.velocity[0] * cl.velocity[0] + cl.velocity[1] * cl.velocity[1] < 1.f
                                       ? t.steady + 1
                                       : 0;
                t.lastHit        = hit;
                if (t.steady >= settleFrames * 2 && outAsFar())
                {
                    checkAim("aim, third person");
                    Cbuf_InsertText("vr_flat_tp_aim 0\nvr_flat_aim 1\n");
                    nextPhase(6);
                }
                break;
            }
        case 6: // aiming down the sights, vr_flat_tp_aim 0: into his eyes
            t.steady = flatsight::adsShare() >= 1.f ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                q_snprintf(line,
                           sizeof(line),
                           "sights, first person: the camera %.2f off the eye, away %d, field of view x%.3f",
                           st().offLen,
                           away() ? 1 : 0,
                           fovScale());
                check(st().offLen < awayMin && !away() && fovScale() == 1.f, line);
                shot();
                Cbuf_InsertText("vr_flat_aim 0\n");
                nextPhase(7);
            }
            break;
        case 7: // and back out
            t.steady = flatsight::adsShare() <= 0.f && outAsFar() ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                q_snprintf(line, sizeof(line), "sights off: back out, %.1f off the eye", st().offLen);
                check(away() && st().offLen > 10.f, line);
                Cbuf_InsertText("vr_flat_tp_aim 1\nvr_flat_aim 1\n");
                nextPhase(8);
            }
            break;
        case 8: // aiming down the sights, vr_flat_tp_aim 1: kept out, drawn in, the field of view narrowed
            t.steady = flatsight::adsShare() >= 1.f ? t.steady + 1 : 0;
            if (t.steady >= settleFrames * 2)
            {
                const float asked = glm::length(armFor({cl.viewangles[0], cl.viewangles[1], 0.f}, st().side).whole());
                const float hip   = flatsight::hipFov() * fovScale();
                q_snprintf(line,
                           sizeof(line),
                           "sights, third person: the camera %.1f off the eye (%.1f asked), field of view %.1f of %.1f",
                           st().offLen,
                           asked,
                           r_refdef.basefov,
                           hip);
                check(away() && st().offLen <= asked + 0.5f && st().offLen > awayMin && r_refdef.basefov < hip - 1.f, line);
                checkAim("aim, third person sighted");
                shot();
                Cbuf_InsertText("vr_flat_aim 0\nvr_flat_tp_aim 0\n");
                nextPhase(9);
            }
            break;
        case 9: // out of the sights again: the aim's point as it is, then the camera turned (vr_flat_tp_pitch / _yaw / _roll)
            t.steady = flatsight::adsShare() <= 0.f && outAsFar() ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                Con_Printf("flattp: unturned: share %.4f allowed %.4f reach %.4f cam %.3f %.3f %.3f\n",
                           st().share,
                           st().allowed,
                           st().reach,
                           st().cam.x,
                           st().cam.y,
                           st().cam.z);
                t.point0 = flatsight::crosshairHit(hands::current(),
                                                   glm::vec3{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]});
                Cbuf_InsertText(
                    va("vr_flat_tp_pitch %g\nvr_flat_tp_yaw %g\nvr_flat_tp_roll %g\n", testTurn.x, testTurn.y, testTurn.z));
                nextPhase(10);
            }
            break;
        case 10: // turned: the drawn view turned by the offsets, the aim's ray as it was, the shot on the (moved) crosshair
        {
            glm::vec3  hit{0.f};
            float      offPx = 0.f;
            const bool known = flatxhair::lastHit(HAND_MAIN, hit, offPx);
            t.steady         = known && glm::distance(hit, t.lastHit) < 0.2f && turn() == testTurn ? t.steady + 1 : 0;
            t.lastHit        = hit;
            if (t.steady >= settleFrames * 2)
            {
                const glm::vec3 point = flatsight::crosshairHit(hands::current(),
                                                                glm::vec3{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]});
                const glm::vec3 drawn = geom::vec(r_refdef.viewangles) - st().inAngles;
                const glm::vec2 moved = aimShift();
                Con_Printf("flattp: turned: share %.4f allowed %.4f reach %.4f cam %.3f %.3f %.3f\n",
                           st().share,
                           st().allowed,
                           st().reach,
                           st().cam.x,
                           st().cam.y,
                           st().cam.z);
                q_snprintf(line,
                           sizeof(line),
                           "turned: the aim's point %.3f units from where it was unturned; the view turned %.1f %.1f %.1f "
                           "(asked %.0f %.0f %.0f), the crosshair moved %.3f %.3f of the screen's height",
                           glm::distance(point, t.point0),
                           drawn.x,
                           drawn.y,
                           drawn.z,
                           testTurn.x,
                           testTurn.y,
                           testTurn.z,
                           moved.x,
                           moved.y);
                check(glm::distance(point, t.point0) < 0.01f && glm::distance(drawn, testTurn) < 0.05f &&
                          glm::length(moved) > 0.05f && away(),
                      line);
                checkAim("aim, third person turned");
                shot();
                Cbuf_InsertText("vr_flat_aim 1\n");
                nextPhase(11);
            }
            break;
        }
        case 11: // sighted, turned: first person, the view on the look (the turn gone with the sights' travel)
            t.steady = flatsight::adsShare() >= 1.f ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                const glm::vec3 drawn = geom::vec(r_refdef.viewangles) - st().inAngles;
                q_snprintf(line,
                           sizeof(line),
                           "sights, turned: the camera %.2f off the eye, away %d, the view turned %.2f %.2f %.2f, "
                           "the crosshair moved %.3f",
                           st().offLen,
                           away() ? 1 : 0,
                           drawn.x,
                           drawn.y,
                           drawn.z,
                           glm::length(aimShift()));
                check(st().offLen < awayMin && !away() && glm::length(drawn) < 0.01f && glm::length(aimShift()) < 1e-4f,
                      line);
                shot();
                Cbuf_InsertText("vr_flat_aim 0\n");
                nextPhase(12);
            }
            break;
        case 12: // out again; then dead (not gibbed: impulse 195), vr_flat_tp_death 1
            t.steady = flatsight::adsShare() <= 0.f && outAsFar() ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                Cbuf_InsertText("vr_flat_tp_death 1\nvr_death_view 2\nimpulse 195\n");
                nextPhase(13);
            }
            break;
        case 13: // dead: the camera stays out, on the ragdoll's head (not the first-person death view), no dead roll
        {
            const bool settled = cl.stats[STAT_HEALTH] <= 0 && st().followBody &&
                                 glm::distance(st().pivot, st().followTo) < 2.f;
            t.steady           = settled ? t.steady + 1 : 0;
            if (t.steady >= settleFrames * 3)
            {
                glm::vec3  body{0.f};
                const bool found = deathview::bodyEyes(body);
                q_snprintf(line,
                           sizeof(line),
                           "dead: following the body %d (its head %.0f %.0f %.0f), the pivot %.1f off it, the camera "
                           "%.1f off the pivot, away %d, the death view in the head %d, the view's roll %.1f (the turn's %.0f)",
                           found ? 1 : 0,
                           body.x,
                           body.y,
                           body.z,
                           glm::distance(st().pivot, body),
                           st().offLen,
                           away() ? 1 : 0,
                           deathview::immersive() ? 1 : 0,
                           r_refdef.viewangles[ROLL],
                           testTurn.z);
                check(found && followingBody() && away() && st().offLen > 10.f && !deathview::immersive() &&
                          glm::distance(st().pivot, body) < liftMost + 2.f &&
                          za::abs(r_refdef.viewangles[ROLL] - testTurn.z) < 0.05f,
                      line);
                shot();
                Cbuf_InsertText("vr_flat_tp_pitch 0\nvr_flat_tp_yaw 0\nvr_flat_tp_roll 0\n");
                nextPhase(99);
            }
            break;
        }
        case 99:
            if (flatsight::adsShare() <= 0.f || t.frames > 200)
            {
                t.tally.verdict("flattp");
                Cbuf_InsertText("vr_flat_tp 0\n");
                t.phase = 0;
            }
            break;
        default:
            break;
    }
}

void flattpTest_f()
{
    if (!flatplay::active())
    {
        Con_Printf("flattp: flatscreen play only (start the game with -flatscreenmode)\n");
        return;
    }
    test       = FlattpTest{};
    test.shots = Cmd_Argc() > 1 && q_strcasecmp(Cmd_Argv(1), "shots") == 0;
    // (Nothing in and nothing coming: a map loading, or a scene's, is waited for, getting ready.)
    if (!sv.active && cls.state != ca_connected && !sceneLoading())
    {
        Con_Printf("flattp: no game: loading %s\n", testMap);
        Cbuf_InsertText(va("map %s\n", testMap)); // (ahead of what a script still has waiting)
    }
    test.phase = readyPhase; // (not nextPhase: it prints his place, and with no map there is none)
}

// ---------------------------------------------------------------------------------------------------------------------------
// vr_flat_tp_wall_test (vrtesthall, loaded if it is not in; god, notarget): his note 2026-12-07, "standing flush
// against a wall or climbing a ladder, sometimes rotating the camera causes the camera to jump forward all the way to
// the wall before going back to the correct distance, even if there's nothing behind the player". In each place (walked
// flush against the platform's plain south face; up its rungs and hanging there; backed into the hall's south-west
// corner) the look turns a full circle (2 degrees a frame) and every drawn frame is judged: with the space straight
// behind the eye open for the whole distance the camera stays at least wallKeep of it off the eye; with a wall within
// half the distance behind it is pulled in (no further back than wallPulled of it); never in a wall or one between it
// and the eye; never out by more than wallStep units in a frame (eased, no snap). (Walled: within half the distance
// straight behind both the eye and the full arm's shoulder.) Verdict "flattpwall: N passed, M failed".

constexpr const char* wallMap = "vrtesthall";
constexpr float wallKeep      = 0.85f; // the camera this share of vr_flat_tp_back off the eye at the least, open behind
constexpr float wallPulled    = 0.6f;  // and no further back than this share of it with a wall within half of it behind
constexpr float wallStep      = 3.f;   // units out a frame at the most (eased)
constexpr float wallTurn      = 2.f;   // degrees a frame
constexpr int   wallFrameMost = 72 * 20; // a step's give-up, in frames (a safety net: the steps wait on what they test)

enum class WallKind
{
    Flush,  // walked into the wall ahead
    Ladder, // walked into the rungs ahead, climbed until the feet are `high` up, then let go of the key
    Corner, // walked backwards into the corner behind
};

struct WallCase
{
    const char* name;
    WallKind    kind;
    glm::vec3   at; // setpos
    float       yaw;
    float       high; // (Ladder) the origin's height to stop climbing at
};

// vrtesthall (make_vrtesthall_map.py): the platform's south face y 320 (x 288..640), its rungs x 400..528 on it; the
// hall's south-west corner -640 -512.
const WallCase wallCases[] = {
    {"flush against the platform's south face", WallKind::Flush, {340.f, 260.f, 24.f}, 90.f, 0.f},
    {"on the platform's rungs", WallKind::Ladder, {464.f, 270.f, 24.f}, 90.f, 100.f},
    {"backed into the hall's south-west corner", WallKind::Corner, {-590.f, -462.f, 24.f}, 45.f, 0.f},
};
constexpr int wallCaseCount = static_cast<int>(sizeof(wallCases) / sizeof(wallCases[0]));

enum class WallStep
{
    Off,
    Ready,  // the map in, alive
    Placed, // setpos given: walking into the wall (or up the rungs)
    Settle, // still (and on the rungs), the camera out as far as it goes
    Circle, // the look turning a full circle
};

struct WallTest
{
    WallStep       step{WallStep::Off};
    int            index{0};
    int            frames{0};
    int            steady{0};
    float          tpWas{0.f};
    bool           mapAsked{false};
    glm::vec3      last{0.f};
    float          yaw{0.f};
    testkit::Tally tally;
    // the circle's frames
    int       judged{0}, openFrames{0}, blockedFrames{0}, badOpen{0}, badBlocked{0}, badClear{0}, badStep{0};
    float     minOpen{1e9f}, maxBlocked{0.f}, maxStep{0.f}, lastLen{-1.f};
    char      firstBad[200]{};
    bool      ladderLost{false};
    glm::vec3 settledAt{0.f}; // where he stood as the circle began, and how far off it he got during it
    float     drift{0.f};
};
WallTest wallTest; // seat-shared: a test's own (one at a time)

void wallNote(const char* fmt, float a, float b)
{
    if (wallTest.firstBad[0] == '\0')
    {
        q_snprintf(wallTest.firstBad, sizeof(wallTest.firstBad), fmt, a, b, wallTest.yaw, wallTest.frames);
    }
}

[[nodiscard]] bool onRungs()
{
    progs::ServerVm vm; // (the climber is found by its edict's number: the server's VM)
    bool            climbing = false;
    (void)climb::flatLadders(sv_player, climbing);
    return climbing;
}

void wallStart(int index)
{
    WallTest& t = wallTest;
    t.index     = index;
    t.frames    = 0;
    t.steady    = 0;
    t.judged = t.openFrames = t.blockedFrames = t.badOpen = t.badBlocked = t.badClear = t.badStep = 0;
    t.minOpen                                                                                     = 1e9f;
    t.maxBlocked = t.maxStep = 0.f;
    t.lastLen                = -1.f;
    t.firstBad[0]            = '\0';
    t.ladderLost             = false;
    t.drift                  = 0.f;
    const WallCase& c        = wallCases[index];
    Con_Printf("flattpwall: %s\n", c.name);
    Cbuf_InsertText(
        va("-forward\n-back\nsetpos %g %g %g\n%s\n", c.at.x, c.at.y, c.at.z, c.kind == WallKind::Corner ? "+back" : "+forward"));
    face(0.f, c.yaw);
    t.yaw  = c.yaw;
    t.step = WallStep::Placed;
}

void wallFinish()
{
    WallTest& t = wallTest;
    Cbuf_InsertText(va("-forward\n-back\nvr_flat_tp %g\n", t.tpWas));
    t.tally.verdict("flattpwall");
    t.step = WallStep::Off;
}

// One drawn frame of the circle judged (st(): the frame the view last drew).
void wallJudge()
{
    WallTest& t = wallTest;
    if (!st().drawn)
    {
        return;
    }
    t.judged++;
    const float     back = za::clamp(vr_flat_tp_back.value, 0.f, backMost);
    const glm::vec3 eye  = st().pivot;
    const glm::vec3 fwd  = hands::forward({0.f, st().aim.y, 0.f});
    // (what is behind: a plain line straight back, the distance and the margin, from the eye and from the shoulder)
    const auto lineBack = [&](const glm::vec3& from)
    { return worldtrace::world(from, from - fwd * (back + probe())).fraction * (back + probe()); };
    const float behind = lineBack(eye);
    const float len    = st().offLen;
    const float deep   = glm::dot(st().cam - eye, -fwd); // how far behind the eye the camera stands
    // the sweep's own distance (the eased camera may still be on its way out after a wall)
    const float swept   = glm::length(drawnIn(armFor(st().aim, st().side), st().reach).at(st().allowed));
    const bool  settled = outAsFar();
    if (behind >= back + probe() - 0.01f)
    {
        t.openFrames++;
        t.minOpen = za::min(t.minOpen, za::min(swept, settled ? len : swept));
        if (swept < back * wallKeep || (settled && len < back * wallKeep))
        {
            t.badOpen++;
            wallNote("open behind, the camera only %.1f off the eye (swept %.1f), yaw %.0f frame %d", len, swept);
        }
    }
    else if (const glm::vec3 shoulder = eye + armFor(st().aim, st().side).side;
             behind < back * 0.5f && lineBack(shoulder) < back * 0.5f)
    {
        // (walled behind the eye and behind the shoulder too: a shoulder turned away from the wall sees past it)
        t.blockedFrames++;
        t.maxBlocked = za::max(t.maxBlocked, deep);
        if (deep > back * wallPulled)
        {
            t.badBlocked++;
            wallNote("a wall %.1f behind, the camera still %.1f behind the eye, yaw %.0f frame %d", behind, deep);
        }
    }
    const trace_t tr = worldtrace::world(st().cam, eye);
    if (worldtrace::clientSolid(st().cam) || tr.startsolid || tr.allsolid || tr.fraction < 0.999f)
    {
        t.badClear++;
        wallNote("the camera in a wall or behind one (%.1f off the eye, trace %.3f), yaw %.0f frame %d", len, tr.fraction);
    }
    if (t.lastLen >= 0.f)
    {
        const float out = len - t.lastLen;
        t.maxStep       = za::max(t.maxStep, out);
        if (out > wallStep)
        {
            t.badStep++;
            wallNote("out %.1f units in a frame (to %.1f), yaw %.0f frame %d", out, len);
        }
    }
    t.lastLen = len;
    Con_DPrintf("flattpwall: yaw %.0f len %.1f behind %.1f deep %.1f swept %.1f share %.3f reach %.2f side %.2f\n",
                st().aim.y,
                len,
                behind,
                deep,
                swept,
                st().share,
                st().reach,
                st().side);
}

void wallTestFrame()
{
    WallTest& t = wallTest;
    if (t.step == WallStep::Off)
    {
        return;
    }
    t.frames++;
    char line[400];
    if (t.frames > wallFrameMost)
    {
        q_snprintf(line,
                   sizeof(line),
                   "timed out (%s, step %d)",
                   t.step == WallStep::Ready ? "getting ready" : wallCases[t.index].name,
                   static_cast<int>(t.step));
        t.tally.check(false, "flattpwall", line);
        if (t.step == WallStep::Ready || t.index + 1 >= wallCaseCount)
        {
            wallFinish();
        }
        else
        {
            wallStart(t.index + 1);
        }
        return;
    }
    if (t.step == WallStep::Ready)
    {
        if (!inGame() || cl.stats[STAT_HEALTH] <= 0)
        {
            return;
        }
        if (q_strcasecmp(cl.worldmodel->name, va("maps/%s.bsp", wallMap)) != 0)
        {
            if (!t.mapAsked)
            {
                t.mapAsked = true;
                Cbuf_InsertText(va("map %s\n", wallMap));
            }
            return;
        }
        sv_player->v.flags = static_cast<float>(static_cast<int>(sv_player->v.flags) | FL_GODMODE | FL_NOTARGET);
        Cbuf_InsertText("vr_flat_tp 1\n");
        wallStart(0);
        return;
    }
    const WallCase& c      = wallCases[t.index];
    const glm::vec3 origin = geom::vec(sv_player->v.origin);
    switch (t.step)
    {
        case WallStep::Placed: // walking into it (setpos leaves noclip: walked for real)
        {
            walkMode();
            face(0.f, c.yaw);
            const bool moved = glm::distance(origin, t.last) > 0.05f;
            t.last           = origin;
            if (c.kind == WallKind::Ladder)
            {
                if (onRungs() && origin.z >= c.high)
                {
                    Cbuf_InsertText("-forward\n");
                    t.steady = 0;
                    t.step   = WallStep::Settle;
                }
                break;
            }
            t.steady = !moved && t.frames > 4 && (static_cast<int>(sv_player->v.flags) & FL_ONGROUND) != 0 ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                Cbuf_InsertText("-forward\n-back\n"); // (standing there: the look turns, he doesn't walk off)
                t.steady = 0;
                t.step   = WallStep::Settle;
            }
            break;
        }
        case WallStep::Settle: // the camera out as far as the sweep allows, still (and on the rungs)
        {
            face(0.f, c.yaw);
            const bool moved = glm::distance(origin, t.last) > 0.05f;
            t.last           = origin;
            const bool rungs = c.kind != WallKind::Ladder || onRungs();
            t.steady         = !moved && rungs && st().drawn && outAsFar() ? t.steady + 1 : 0;
            if (t.steady >= settleFrames)
            {
                const float* o = cl_entities[cl.viewentity].origin;
                Con_Printf("flattpwall: settled at %.1f %.1f %.1f, the eye %.1f %.1f %.1f, the camera %.1f off it; turning a full circle\n",
                           o[0],
                           o[1],
                           o[2],
                           st().pivot.x,
                           st().pivot.y,
                           st().pivot.z,
                           st().offLen);
                t.frames    = 0;
                t.settledAt = origin;
                t.step      = WallStep::Circle;
            }
            break;
        }
        case WallStep::Circle:
        {
            if (t.frames > 1)
            {
                wallJudge(); // (the frame drawn with the last frame's look)
            }
            t.drift = za::max(t.drift, glm::distance(origin, t.settledAt));
            if (c.kind == WallKind::Ladder && !onRungs())
            {
                t.ladderLost = true;
            }
            if (t.frames * wallTurn > 360.f + wallTurn)
            {
                q_snprintf(line,
                           sizeof(line),
                           "%s: %d frames, %d open behind (nearest %.1f, %d short of %.0f%%), %d walled (deepest %.1f, "
                           "%d not pulled in), %d in or behind a wall, the most out in a frame %.2f (%d over %.0f), %.1f off his spot%s%s%s",
                           c.name,
                           t.judged,
                           t.openFrames,
                           t.minOpen,
                           t.badOpen,
                           wallKeep * 100.f,
                           t.blockedFrames,
                           t.maxBlocked,
                           t.badBlocked,
                           t.badClear,
                           t.maxStep,
                           t.badStep,
                           wallStep,
                           t.drift,
                           t.ladderLost ? ", came off the rungs" : "",
                           t.firstBad[0] ? "; first: " : "",
                           t.firstBad);
                const bool ok = t.badOpen == 0 && t.badBlocked == 0 && t.badClear == 0 && t.badStep == 0 &&
                                !t.ladderLost && t.drift < 4.f && t.openFrames >= 20 &&
                                (c.kind == WallKind::Ladder || t.blockedFrames >= 10);
                if (ok)
                {
                    Con_Printf("flattpwall: PASS %s\n", line);
                }
                t.tally.check(ok, "flattpwall", line);
                if (t.index + 1 >= wallCaseCount)
                {
                    wallFinish();
                }
                else
                {
                    wallStart(t.index + 1);
                }
                break;
            }
            t.yaw += wallTurn;
            face(0.f, t.yaw);
            break;
        }
        default:
            break;
    }
}

void flattpWallTest_f()
{
    if (!flatplay::active())
    {
        Con_Printf("flattpwall: flatscreen play only (start the game with -flatscreenmode)\n");
        return;
    }
    wallTest       = WallTest{};
    wallTest.tpWas = vr_flat_tp.value;
    if (!sv.active && cls.state != ca_connected && !sceneLoading())
    {
        Cbuf_InsertText(va("map %s\n", wallMap));
        wallTest.mapAsked = true;
    }
    wallTest.step = WallStep::Ready;
}

void toggle_f()
{
    if (!flatplay::active())
    {
        Con_Printf("Third-person camera: flatscreen play only (start the game with -flatscreenmode).\n");
        return;
    }
    Cvar_SetValueQuick(&vr_flat_tp, vr_flat_tp.value != 0.f ? 0.f : 1.f);
    Con_Printf("Third-person camera %s.\n", vr_flat_tp.value != 0.f ? "on" : "off");
}

void flattpStatus_f()
{
    Con_Printf("third-person camera: %s (vr_flat_tp %g; up: %d, away from the eyes: %d)\n",
               vr_flat_tp.value != 0.f ? "on" : "off",
               vr_flat_tp.value,
               on() ? 1 : 0,
               away() ? 1 : 0);
    Con_Printf("  offsets back %g right %g up %g, field of view x%g, probe %g; shoulder %s (now %.2f%s), auto swap %g\n",
               vr_flat_tp_back.value,
               vr_flat_tp_right.value,
               vr_flat_tp_up.value,
               vr_flat_tp_fov.value,
               vr_flat_tp_probe.value,
               preferredSide() > 0.f ? "right" : "left",
               st().side,
               st().swapped ? ", swapped" : "",
               vr_flat_tp_auto_swap.value);
    Con_Printf(
        "  out %.3f of the arm (its shoulder's leg %.3f out), %.1f off the eye; ease out %g s, shoulder %g s; sights: "
        "%s (scale %g); body %.2f opaque\n",
        st().share,
        st().reach,
        st().offLen,
        vr_flat_tp_ease_out.value,
        vr_flat_tp_ease_side.value,
        vr_flat_tp_aim.value != 0.f ? "stay in third person" : "first person",
        vr_flat_tp_aim_scale.value,
        bodyAlpha());
    // The sweep as it stands: how much of each leg is clear (the shoulder's, then the back's from the shoulder).
    if (st().drawn)
    {
        const Arm arm = armFor({cl.viewangles[0], cl.viewangles[1], 0.f}, st().side);
        Con_Printf(
            "  eye %.1f %.1f %.1f, camera %.1f %.1f %.1f; clear: the shoulder's leg %.1f of %.1f, the back's %.1f of %.1f; "
            "allowed %.3f of the arm\n",
            st().pivot.x,
            st().pivot.y,
            st().pivot.z,
            st().cam.x,
            st().cam.y,
            st().cam.z,
            worldtrace::ballClearAlong(st().pivot, st().pivot + arm.side, probe()),
            glm::length(arm.side),
            worldtrace::ballClearAlong(st().pivot + arm.side, st().pivot + arm.whole(), probe()),
            glm::length(arm.back),
            allowedShare(st().pivot, arm));
    }
}

} // namespace

bool on()
{
    return flatplay::active() && vr_flat_tp.value != 0.f && (cl.stats[STAT_HEALTH] > 0 || vr_flat_tp_death.value != 0.f) &&
           !cl.intermission && !flycam::on() && flatplay::orbit.dist <= 0.f;
}

bool followingBody()
{
    return cl.stats[STAT_HEALTH] <= 0 && on();
}

glm::vec2 aimShift()
{
    if (!on() || !st().drawn || st().outAngles == st().inAngles)
    {
        return glm::vec2{0.f};
    }
    // The look's line through the camera, on the turned view: a line through the eye of a view lands on one point
    // whatever its depth (the crosshair's ray starts on it, rayStart).
    const glm::vec3 d = hands::forward(st().inAngles);
    glm::vec3       fwd{}, right{}, up{};
    hands::angleVectors(st().outAngles, fwd, right, up);
    const float ahead = za::max(glm::dot(d, fwd), aheadLeast);
    const float half  = za::max(static_cast<float>(za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 179.f)) * 0.5f)),
                                1e-3f);
    return glm::vec2{glm::dot(d, right), -glm::dot(d, up)} / (ahead * 2.f * half);
}

bool away()
{
    return on() && st().drawn && st().offLen > awayMin;
}

glm::vec3 camera(const glm::vec3& eye, const glm::vec3& aim)
{
    if (!on())
    {
        return eye;
    }
    Memo& m = memo();
    if (m.frame == host_framecount && m.share == st().share && m.side == st().side && m.reach == st().reach &&
        m.eye == eye && m.aim == aim)
    {
        return m.cam;
    }
    m.frame = host_framecount;
    m.share = st().share;
    m.side  = st().side;
    m.reach = st().reach;
    m.eye   = eye;
    m.aim   = aim;
    m.cam   = flattpPlace(eye, aim, st().share, st().side, st().reach);
    return m.cam;
}

glm::vec3 rayStart(const glm::vec3& eye, const glm::vec3& aim, const glm::vec3& dir)
{
    if (!on())
    {
        return eye;
    }
    const glm::vec3 cam   = camera(eye, aim);
    const glm::vec3 level = cam + dir * za::max(0.f, glm::dot(eye - cam, dir));
    // (Beside his head along the ray: in a wall there, from as far as the camera's ray gets.)
    const trace_t tr = worldtrace::world(cam, level);
    return tr.fraction < 1.f ? cam + (level - cam) * za::max(0.f, tr.fraction - 0.01f) : level;
}

float fovScale()
{
    if (!on())
    {
        return 1.f;
    }
    const float k = vr_flat_tp_aim.value == 0.f ? 1.f - geom::smooth01(flatsight::adsShare()) : 1.f;
    return 1.f + (za::clamp(vr_flat_tp_fov.value, 0.5f, 1.5f) - 1.f) * k;
}

float bodyAlpha()
{
    if (!away())
    {
        return 1.f;
    }
    const float far = za::clamp(vr_flat_tp_fade.value, 0.f, 64.f);
    if (far <= headNear)
    {
        return 1.f;
    }
    const float lowest = za::clamp(vr_flat_tp_fade_min.value, 0.f, 1.f);
    return lowest + (1.f - lowest) * geom::smooth01((st().offLen - headNear) / (far - headNear));
}

void view(float* vieworg, float* viewangles, float bob)
{
    st().inOrg = st().outOrg = geom::vec(vieworg);
    st().inAngles = st().outAngles = geom::vec(viewangles);
    if (!on())
    {
        if (st().drawn)
        {
            reset();
        }
        return;
    }
    const double now = vr_gametime;
    const float  dt  = st().lastTime > -1e8 ? za::clamp(static_cast<float>(now - st().lastTime), 0.f, 0.1f) : 0.f;
    st().lastTime    = now;
    // The eye, its walk bob left out (the camera rides the body, not the bob); the arm in the look's frame (the pose's aim:
    // the angles the crosshair's point is measured with, not the drawn view's kick and roll).
    // Dead, following the ragdoll: the pivot on its head, Quake's dead roll (80) left out of the view.
    const bool following = followingBody();
    if (following)
    {
        st().inAngles.z = 0.f;
    }
    else
    {
        st().followSet = false;
    }
    const glm::vec3 eye = following ? followPivot(st().inOrg, dt) : st().inOrg - glm::vec3{0.f, 0.f, bob};
    const glm::vec3 aim{cl.viewangles[PITCH], cl.viewangles[YAW], 0.f};
    if (!st().drawn)
    {
        st().side  = preferredSide();
        st().share = 0.f; // (out from his eyes, eased: no pop as it comes on)
        st().reach = 1.f;
    }
    const float preferredShare = stepSide(eye, aim, dt);
    const Arm   full           = armFor(aim, st().side);
    const float tau            = za::clamp(vr_flat_tp_ease_out.value, 0.f, 2.f);
    // In at once (never further out than the sweep allows: no frame shows the inside of a wall), out eased: the
    // shoulder's offset (a wall at the shoulder draws in that alone), then the camera along the arm.
    // (On the preferred side its sweep was already made: the same arm; mid-swap or swapped, its own.)
    const bool  reuse    = preferredShare >= 0.f && st().side == preferredSide();
    const float shoulder = reuse ? shoulderShareOf(full, preferredShare) : shoulderShare(eye, full);
    st().reach = shoulder <= st().reach || tau <= 0.f ? shoulder : geom::approachExp(st().reach, shoulder, dt, tau);
    if (shoulder - st().reach < 1e-3f)
    {
        st().reach = shoulder;
    }
    const Arm arm = drawnIn(full, st().reach);
    // (the shoulder's leg all out and clear: allowedShare's sweep of the back's from there is this one)
    const float allowed = reuse && st().reach >= 1.f ? preferredShare : backShare(eye, arm);
    st().allowed        = allowed;
    st().reachTo        = shoulder;
    st().share = allowed <= st().share || tau <= 0.f ? allowed : geom::approachExp(st().share, allowed, dt, tau);
    if (allowed - st().share < 1e-3f)
    {
        st().share = allowed;
    }
    const glm::vec3 cam = worldtrace::pullOutOfSolid(eye, worldtrace::keepOff(eye, eye + arm.at(st().share), probe()));
    st().pivot          = eye;
    st().aim            = aim;
    st().cam            = cam;
    st().offLen         = glm::distance(cam, eye);
    st().drawn          = true;
    st().outOrg         = cam;
    vieworg[0]          = cam.x;
    vieworg[1]          = cam.y;
    vieworg[2]          = cam.z;
    // The view turned off the look (vr_flat_tp_pitch / _yaw / _roll): the drawn view only, the aim stays the look's.
    const glm::vec3 t = turn();
    st().outAngles    = st().inAngles + t;
    st().outAngles.x  = za::clamp(st().outAngles.x, -pitchMost, pitchMost);
    viewangles[0]     = st().outAngles.x;
    viewangles[1]     = st().outAngles.y;
    viewangles[2]     = st().outAngles.z;
}

void frame(bool modeOn)
{
    const float scale = modeOn ? fovScale() : 1.f;
    if (scale != st().lastFovScale)
    {
        st().lastFovScale = scale;
        vid.recalc_refdef = 1; // the field of view is chosen when the engine recalculates its view (gl_screen.c)
    }
    if (!modeOn && st().drawn)
    {
        reset();
    }
    testFrame();
    wallTestFrame();
}

void init()
{
    Cmd_AddCommand("vr_flat_tp_toggle", toggle_f);
    Cmd_AddCommand("vr_flat_tp_status", flattpStatus_f);
    Cmd_AddCommand("vr_flat_tp_test", flattpTest_f);
    Cmd_AddCommand("vr_flat_tp_wall_test", flattpWallTest_f);
}

} // namespace qvr::flattp

// view.c's V_CalcRefdef, after the lean (VR_FlatViewLean) and before the death view: the third-person camera
// (vr_flat_tp; vr_flattp.cpp). Outside flatscreen play, or with it off, the view is left exactly as it was.
extern "C" void VR_FlatThirdPersonView(float* vieworg, float* viewangles, float bob)
{
    qvr::flattp::view(vieworg, viewangles, bob);
}
