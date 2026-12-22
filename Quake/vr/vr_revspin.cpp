// vr_revspin.cpp -- see vr_revspin.hpp (revspin, 2026-12-05).

#include "vr_revspin.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "client.h"
#include "host.h"
#include "q_sound.h"
#include "vr_api_host.h"
#include "vr_backend.hpp"
#include "vr_client.hpp"
#include "vr_handsource.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_timescale.hpp"
#include "cvars/vr_cvars_revolver.hpp"
#include "tunables/vr_tunables_revolver.hpp"
#include "vr_tunables_api.hpp"

#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_move.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_modelmetadata.hpp"

namespace qvr::revspin
{
namespace
{

constexpr int rvOpenBit = 4096;   // STAT_QVR_REVOLVER(2): its cylinder swung out (QC .vr_rv_hud; vr_view.cpp's)
constexpr int rvHeldBit = 131072; // and a revolver in that hand

enum class Phase
{
    Idle,
    Free,   // spinning on its momentum, friction slowing it
    Settle, // its last turn eased home (a catch's too: `caught`)
};

struct Spin
{
    Phase phase{Phase::Idle};
    float angle{0.f}; // degrees, + the barrel going down first
    float vel{0.f};   // degrees a second (Free)
    // Settle: from `from` at speed `v0` (its sign the way) to `target` over `length` seconds (a Hermite ease: no
    // overshoot, its speed falling to nothing at the end), `t` of it gone.
    float from{0.f}, v0{0.f}, target{0.f}, length{0.f}, t{0.f};
    bool  caught{false};
    bool  early{false}; // revspin2: the early stop's return home (vr_revolver_twirl_stop_speed)
    float seen{0.f};    // the angle the last ticks were counted at (forwardReached)
    int   halves{0};    // the multiples of 360 passed by the angle plus 180 (whooshes): the last seen
};

struct HandState
{
    Spin      spin;
    glm::mat3 gunInHand{1.f}; // the gun's axes (forward, left, up) in the hand's (setupWeapon, unspun)
    glm::vec3 lastFwd{0.f}, lastUp{0.f};
    bool      armed{true};
    double    flickAt{-10.0};  // realtime of the last flick taken
    float     flickDir{0.f};   // and its way
    double    firedAt{-10.0};  // realtime of the last shot (recoil lockout)
    bool      pressed{false};  // the trigger as last seen
    bool      suppress{false}; // the trigger pressed during a spin: its fire bit held back until let go
    float     open{0.f};       // revfingers: how open the hand is off the grip (0 holding .. 1 open), eased (handOpen)
    Kind      drawn{Kind::None}; // revspin2: your own gun drawn in it (noteDrawn), at host frame `drawnAt`
    int       drawnAt{-10};
    Kind      spinKind{Kind::None}; // the one spinning (its pivot)
    double    openAt{-10.0};        // realtime the revolver's cylinder was last seen out (the close lockout)
};

struct SeatState
{
    HandState hands[2];
    double    lastReal{-1.0};
    double    lastGame{-1.0};
};

SeatState seatStates[seat::maxSeats]; // seat-shared: one per seat (st() picks the current one)

// The self-test's observations (vr_revolver_twirl_test).
struct Observed
{
    int         flicks{0};                                   // flicks taken
    int         refusals{0};                                 // flicks refused
    const char* lastRefusal{""};                             // why the last one was
    int         shots[2]{0, 0};                              // shots fired (fired())
    float       lastRate{0.f};                               // the last flick's rate about the gun's pitch axis
    glm::vec3   indexTip[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // noteIndexTip's
    glm::vec3   drawnFwd[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // turnDrawn's: the gun's forward as drawn
    glm::vec3   heldFwd[2]{glm::vec3{0.f}, glm::vec3{0.f}};  // and unspun
    // revspin2
    int   earlyStops{0};          // early stops begun (vr_revolver_twirl_stop_speed)
    float earlyFrom{0.f};         // the last one's speed as it began
    Kind  turnedKind{Kind::None}; // the last gun turnDrawn turned
    float turnedPivot[3]{};       // and the pivot it turned it about (its frame)
    float dodgeMost{0.f};         // the most a finger's dodge differed from its pose (main hand, a joint)
    float dodgeDrawnAtMost{0.f};  // and how far the drawn curl had moved towards the dodge then
    int   dodgeFrames{0};         // frames with some finger dodging (over 0.05)
    int   dodgeFrame{-1};         // (the host frame last counted)
};
Observed observed; // seat-shared: the self-test's notes (one test at a time)

[[nodiscard]] SeatState& st()
{
    const seat::Seat* cur = &seat::current();
    for (int i = 0; i < seat::maxSeats; i++)
    {
        if (&seat::at(i) == cur)
        {
            return seatStates[i];
        }
    }
    return seatStates[0];
}

[[nodiscard]] int revolverBits(int hand)
{
    return cl.stats[hand == HAND_MAIN ? protocol::STAT_QVR_REVOLVER : protocol::STAT_QVR_REVOLVER2];
}

// revspin2: the gun in `hand` that may spin now: the heavy revolver (its stat's held bit), else your own nail pistol or
// flare gun drawn there this frame or the last (vr_revolver_twirl_pistols).
[[nodiscard]] Kind heldKind(int hand)
{
    if (revolverBits(hand) & rvHeldBit)
    {
        return Kind::Revolver;
    }
    const HandState& h     = st().hands[hand];
    const bool       fresh = h.drawnAt >= host_framecount - 2 && h.drawnAt <= host_framecount;
    return fresh && h.drawn != Kind::Revolver && vr_revolver_twirl_pistols.value != 0.f ? h.drawn : Kind::None;
}

[[nodiscard]] const char* kindName(Kind k)
{
    return k == Kind::Revolver     ? "heavy revolver"
           : k == Kind::NailPistol ? "nail pistol"
           : k == Kind::FlareGun   ? "flare gun"
                                   : "none";
}

// The spin's pivot in that gun's frame (forward, left, up from its model's origin, units).
[[nodiscard]] glm::vec3 pivotOf(Kind k)
{
    if (k == Kind::NailPistol)
    {
        return {vr_revolver_twirl_npistol_pivot_x.value,
                vr_revolver_twirl_npistol_pivot_y.value,
                vr_revolver_twirl_npistol_pivot_z.value};
    }
    if (k == Kind::FlareGun)
    {
        return {vr_revolver_twirl_flaregun_pivot_x.value,
                vr_revolver_twirl_flaregun_pivot_y.value,
                vr_revolver_twirl_flaregun_pivot_z.value};
    }
    return {vr_revolver_twirl_pivot_x.value, vr_revolver_twirl_pivot_y.value, vr_revolver_twirl_pivot_z.value};
}

// revspin2 (his note vrtesthall 16-49-09): a flick's turn (degrees a second about the gun's pitch, yaw and roll axes)
// nearly vertical for the gun: its sideways part (yaw and roll together) within vr_revolver_twirl_flick_lateral of the
// pitch axis. The cylinder's close (a lateral flick) is not. revflick (his note vrtesthall 18-49-20, "an upward flick
// seems almost impossible"): an up flick (pitch < 0) within vr_revolver_twirl_flick_lateral_up: the wrist bends up
// with the forearm rolling (his recorded up flicks: 15-40 degrees sideways, his down flicks 5-16).
// gemrev2 2.2: the one check of the turn's axis. vr_revolver_twirl_flick_cone tested the same angle first (the pitch
// part against all of the turn), so a lateral limit over the cone (45) was never reached; now the lateral limits alone
// decide, and the cone only names the refusal: further off than it, a roll or a wave rather than a sideways flick.
// Nullptr: the turn is about the gun's pitch closely enough.
[[nodiscard]] const char* offPitch(float pitch, float yaw, float roll)
{
    const float side = za::sqrt(yaw * yaw + roll * roll);
    const float most = pitch < 0.f ? vr_revolver_twirl_flick_lateral_up.value : vr_revolver_twirl_flick_lateral.value;
    const float off  = glm::degrees(za::atan2(side, za::abs(pitch)));
    if (off <= za::clamp(most, 0.f, 90.f))
    {
        return nullptr;
    }
    return off > za::clamp(vr_revolver_twirl_flick_cone.value, 0.f, 90.f)
               ? "not about the gun's pitch (a roll or a wave)"
               : "not vertical enough (a lateral flick: the cylinder's close)";
}

// revflick: the turn a flick must reach, by its way: down (rate > 0) vr_revolver_twirl_flick_speed, up
// vr_revolver_twirl_flick_speed_up (the wrist bends up about half as far as down: his up flicks peaked at 1060-2170
// deg/s, his downs at 1300-1970).
[[nodiscard]] float flickNeed(float rate)
{
    return za::max(rate < 0.f ? vr_revolver_twirl_flick_speed_up.value : vr_revolver_twirl_flick_speed.value, 1.f);
}

// A frame's turn of the hand (its forward and up then and now, on the body), in the gun's frame: degrees a second about
// its pitch axis (+: the barrel down), its up (yaw) and its barrel (roll); all of it; and the turn's angle (radians).
struct FlickTurn
{
    float rate{0.f}, yaw{0.f}, roll{0.f}, total{0.f}, turned{0.f};
};

[[nodiscard]] FlickTurn measureTurn(
    const glm::vec3& lastFwd,
    const glm::vec3& lastUp,
    const glm::vec3& fwd,
    const glm::vec3& up,
    const glm::mat3& gunInHand,
    float            dt)
{
    const glm::mat3 before{lastFwd, glm::cross(lastUp, lastFwd), lastUp};
    const glm::mat3 after{fwd, glm::cross(up, fwd), up};
    glm::quat       q = glm::quat_cast(after * glm::transpose(before));
    if (q.w < 0.f)
    {
        q = -q;
    }
    FlickTurn t;
    t.turned = 2.f * glm::acos(za::clamp(q.w, -1.f, 1.f));
    const glm::vec3 axis{q.x, q.y, q.z};
    const float     axisLen = glm::length(axis);
    const glm::vec3 turn    = axisLen > 1e-6f ? axis * (t.turned / axisLen) : glm::vec3{0.f};
    // The gun's left (its pitch axis: a turn about it by + takes the barrel down) on the body.
    t.rate  = glm::degrees(glm::dot(turn, glm::normalize(after * gunInHand[1]))) / dt;
    t.total = glm::degrees(glm::length(turn)) / dt;
    // (revspin2: its sideways parts, about the gun's up and its barrel)
    t.yaw  = glm::degrees(glm::dot(turn, glm::normalize(after * gunInHand[2]))) / dt;
    t.roll = glm::degrees(glm::dot(turn, glm::normalize(after * gunInHand[0]))) / dt;
    return t;
}

// The flick's verdict on a frame's turn: false while there's none to judge (too slow, or this turn already judged:
// the wrist must slow under half the lower of the two speeds to arm the next); else `refused` the reason it doesn't
// spin, or nullptr: taken (its time and way noted). `moving`: the hand's own speed (m/s, the wrist's lever out).
bool judgeFlick(HandState&       h,
                const FlickTurn& t,
                float            moving,
                double           now,
                bool             gestures,
                bool             canSpin,
                const char*      cannot,
                const char*&     refused)
{
    refused = nullptr;
    if (za::abs(t.rate) < 0.5f * za::min(flickNeed(1.f), flickNeed(-1.f)))
    {
        h.armed = true;
    }
    if (za::abs(t.rate) < flickNeed(t.rate) || !h.armed || !gestures)
    {
        return false;
    }
    h.armed         = false; // (this turn judged once, whatever comes of it)
    const float way = t.rate > 0.f ? 1.f : -1.f;
    const char* off = offPitch(t.rate, t.yaw, t.roll);
    refused         = !canSpin                                                   ? cannot
                      : t.turned > glm::radians(120.f)                           ? "a jump (tracking)"
                      : off                                                      ? off
                      : now - h.openAt < vr_revolver_twirl_close_lockout.value   ? "the cylinder just shut"
                      : moving > vr_revolver_twirl_still_speed.value             ? "the hand moving"
                      : now - h.firedAt < vr_revolver_twirl_recoil_lockout.value ? "just fired (recoil)"
                      : way != h.flickDir && now - h.flickAt < vr_revolver_twirl_return_time.value
                          ? "the wrist coming back"
                          : nullptr;
    if (!refused)
    {
        h.flickAt  = now;
        h.flickDir = way;
    }
    return true;
}

[[nodiscard]] glm::mat3 handBasis(const glm::vec3& rot)
{
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    return glm::mat3{f, -r, u};
}

void sound(int hand, const char* name, float volume, const hands::State* s)
{
    const float v = volume * za::clamp(vr_revolver_twirl_volume.value, 0.f, 1.f);
    if (v <= 0.f)
    {
        return;
    }
    if (sfx_t* sfx = S_PrecacheSound(name))
    {
        const glm::vec3 p = s->pos[hand];
        vec3_t          org{p.x, p.y, p.z};
        S_StartSound(cl.viewentity, 0, sfx, org, v, 1.f);
    }
}

// The next forward pose (a multiple of 360) `way` (+1, -1) of `a`, at least `least` degrees on.
[[nodiscard]] float nextForward(float a, float way, float least)
{
    return way > 0.f ? za::ceil((a + least) / 360.f) * 360.f : za::floor((a - least) / 360.f) * 360.f;
}

// Its last turn from where it is: home at the next forward `least` on, at the speed it has (a natural settle: its
// speed falling evenly to nothing there), or within the catch time (a catch, no slower than it spins).
void settle(Spin& sp, float speed, bool catching)
{
    const float way  = speed < 0.f ? -1.f : 1.f;
    const float fast = za::max(za::abs(speed), 1.f);
    sp.from          = sp.angle;
    sp.target        = nextForward(sp.angle, way, catching ? 0.5f : za::max(vr_revolver_twirl_settle_min.value, 0.f));
    const float d    = za::abs(sp.target - sp.from);
    sp.v0            = way * fast;
    // Monotone while the start's slope (speed times length) is at most 3 times the way (no overshoot, no coming back).
    sp.length = catching ? za::min(za::max(vr_revolver_twirl_catch_time.value, 0.01f), 3.f * d / fast) : 2.f * d / fast;
    sp.length = za::max(sp.length, 0.001f);
    sp.t      = 0.f;
    sp.caught = catching;
    sp.early  = false; // (gemrev2: a caught early return, or a settle after a re-flick, is no early stop)
    sp.phase  = Phase::Settle;
}

// revspin2 (his note vrtesthall 16-36-18): slowed under vr_revolver_twirl_stop_speed, straight home at the next forward
// it comes to, at vr_revolver_twirl_return_speed on average (the same monotone ease: never faster at its start than
// three times that average allows, so no overshoot), instead of a slow last turn held upside down.
void returnHome(Spin& sp, float speed)
{
    const float way  = speed < 0.f ? -1.f : 1.f;
    const float fast = za::max(za::abs(speed), 1.f);
    sp.from          = sp.angle;
    sp.target        = nextForward(sp.angle, way, 0.5f);
    const float d    = za::abs(sp.target - sp.from);
    sp.v0            = way * fast;
    // (a short way home still eased over a tenth of a second or so, when its speed allows: not snapped)
    const float ret = za::max(d / za::max(vr_revolver_twirl_return_speed.value, 30.f), 0.12f);
    sp.length       = za::max(za::min(ret, 3.f * d / fast), 0.001f);
    sp.t            = 0.f;
    sp.caught       = false;
    sp.early        = true;
    sp.phase        = Phase::Settle;
    observed.earlyStops++;
    observed.earlyFrom = fast;
}

[[nodiscard]] float settleAngle(const Spin& sp, float t)
{
    const float s  = za::clamp(t / sp.length, 0.f, 1.f);
    const float s2 = s * s, s3 = s2 * s;
    return sp.from + (s3 - 2.f * s2 + s) * sp.v0 * sp.length + (3.f * s2 - 2.f * s3) * (sp.target - sp.from);
}

[[nodiscard]] float settleSpeed(const Spin& sp)
{
    const float s = za::clamp(sp.t / sp.length, 0.f, 1.f);
    return (3.f * s * s - 4.f * s + 1.f) * sp.v0 + (6.f * s - 6.f * s * s) * (sp.target - sp.from) / sp.length;
}

[[nodiscard]] float speedOf(const Spin& sp)
{
    return sp.phase == Phase::Free ? sp.vel : sp.phase == Phase::Settle ? settleSpeed(sp) : 0.f;
}

void stop(Spin& sp)
{
    sp = Spin{};
}

void start(int hand, float way, const char* how)
{
    HandState&  h   = st().hands[hand];
    Spin&       sp  = h.spin;
    const float add = za::max(vr_revolver_twirl_flick_add.value, 0.f);
    const float top = za::max(vr_revolver_twirl_max_speed.value, 1.f);
    const float now = speedOf(sp);
    if (sp.phase == Phase::Idle)
    {
        sp       = Spin{};
        sp.phase = Phase::Free;
        sp.vel   = way * za::min(add, top);
    }
    else if (now * way >= 0.f) // the same way: faster (a last turn starts spinning again)
    {
        sp.vel   = way * za::min(za::abs(now) + add, top);
        sp.phase = Phase::Free;
        sp.early = false; // (gemrev2: spun again out of an early return: its next stop judged afresh)
    }
    else if (sp.phase == Phase::Free) // the other way: braked
    {
        sp.vel = now + way * za::min(add, za::abs(now));
    }
    if (vr_revolver_twirl_debug.value)
    {
        Con_Printf("revolver twirl: %s hand %s, %+.0f deg/s\n", hand == HAND_MAIN ? "main" : "off", how, speedOf(sp));
    }
}

// The trigger: during a spin it catches it (its press and release the catch's).
void trigger(int hand, const hands::State& s)
{
    HandState& h       = st().hands[hand];
    const bool pressed = client::attacking(hand);
    const bool edge    = pressed && !h.pressed;
    h.pressed          = pressed;
    if (h.spin.phase != Phase::Idle && pressed)
    {
        h.suppress = true;
        if (edge && !(h.spin.phase == Phase::Settle && h.spin.caught))
        {
            settle(h.spin, speedOf(h.spin), true);
            haptics::pulse(hand, 0.04f, za::clamp(vr_revolver_twirl_catch_haptic.value, 0.f, 1.f));
            sound(hand, "vr/revspin_catch.wav", 1.f, &s);
            if (vr_revolver_twirl_debug.value)
            {
                Con_Printf("revolver twirl: %s hand caught at %.0f deg, home in %.2f s\n",
                           hand == HAND_MAIN ? "main" : "off",
                           h.spin.angle,
                           h.spin.length);
            }
        }
    }
    if (!pressed)
    {
        h.suppress = false;
    }
}

// Whether the barrel came round to a forward pose (a multiple of 360) going from `from` to `to` degrees: the one it
// arrives at counts, the one it leaves does not, whichever way it turns (gemrev 3: a floor of the angle ticked as a
// backward spin left home, at -5 degrees, and only just past each turn after).
[[nodiscard]] bool forwardReached(float from, float to)
{
    return to > from ? za::floor(to / 360.f) > za::floor(from / 360.f) : za::ceil(to / 360.f) < za::ceil(from / 360.f);
}

// The turns passed: a tick in the hand each time the barrel comes round forward, a whoosh as it passes behind.
void turnsPassed(int hand, Spin& sp, const hands::State& s)
{
    const int  halves  = static_cast<int>(za::floor((sp.angle + 180.f) / 360.f));
    const bool reached = forwardReached(sp.seen, sp.angle);
    sp.seen            = sp.angle;
    if (reached)
    {
        haptics::pulse(hand, 0.012f, za::clamp(vr_revolver_twirl_tick_haptic.value, 0.f, 1.f));
    }
    if (halves != sp.halves)
    {
        sp.halves = halves;
        sound(hand, "vr/revspin_whoosh.wav", za::min(1.f, za::abs(speedOf(sp)) / 1440.f + 0.3f), &s);
    }
}

void step(int hand, float dt, const hands::State& s)
{
    Spin& sp = st().hands[hand].spin;
    if (sp.phase == Phase::Free)
    {
        sp.angle += sp.vel * dt;
        const float slow  = za::max(vr_revolver_twirl_friction.value, 0.f) * dt;
        sp.vel            = sp.vel > 0.f ? za::max(sp.vel - slow, 0.f) : za::min(sp.vel + slow, 0.f);
        const float home  = za::max(vr_revolver_twirl_settle_speed.value, 30.f);
        const float early = vr_revolver_twirl_stop_speed.value;
        if (early > home && za::abs(sp.vel) <= early)
        {
            returnHome(sp, sp.vel != 0.f ? sp.vel : early); // (revspin2: the early stop, before the slow last turn)
        }
        else if (za::abs(sp.vel) <= home)
        {
            // (at least half the settle speed: settle's own length then, kept above nothing on a target it is
            // already at with vr_revolver_twirl_settle_min 0, gemrev 2.12; it had divided by it again unclamped)
            settle(sp, sp.vel != 0.f ? (sp.vel < 0.f ? -1.f : 1.f) * za::max(za::abs(sp.vel), 0.5f * home) : home, false);
        }
    }
    else if (sp.phase == Phase::Settle)
    {
        sp.t += dt;
        if (sp.t >= sp.length)
        {
            if (vr_revolver_twirl_debug.value)
            {
                Con_Printf("revolver twirl: %s hand home (%s)\n",
                           hand == HAND_MAIN ? "main" : "off",
                           sp.caught  ? "caught"
                           : sp.early ? "stopped early"
                                      : "settled");
            }
            stop(sp);
            return;
        }
        sp.angle = settleAngle(sp, sp.t);
    }
    if (sp.phase != Phase::Idle)
    {
        turnsPassed(hand, sp, s);
    }
}

// revfingers (his request 2026-12-05): the hand off the grip while it spins. Open while it spins free (eased open over
// vr_revolver_twirl_hand_blend as it starts), closing over the blend's last stretch of its last turn or catch, closed
// as it comes home (a catch shorter than the blend: closing faster, to be shut as it arrives). Game time, as the spin.
void easeOpen(HandState& h, float dt)
{
    const Spin& sp     = h.spin;
    const float blend  = za::max(vr_revolver_twirl_hand_blend.value, 0.001f);
    const float left   = sp.phase == Phase::Settle ? za::max(sp.length - sp.t, 0.f) : 0.f;
    const float target = sp.phase == Phase::Free     ? 1.f
                         : sp.phase == Phase::Settle ? za::clamp(left / blend, 0.f, 1.f)
                                                     : 0.f;
    float       rate   = 1.f / blend;
    if (sp.phase == Phase::Settle && target < h.open)
    {
        rate = za::max(rate, h.open / za::max(left, dt > 0.f ? dt : 0.001f));
    }
    const float most = rate * dt;
    h.open           = target > h.open ? za::min(h.open + most, target) : za::max(h.open - most, target);
}

// The wrist's flicks about the gun's pitch axis (as the torch's, vr_flashlight.cpp flickFlip: its turn since the last
// frame on the body, the play space's turn taken out; in the player's real time).
void flicks(int hand, const hands::State& s, float dt, bool have, bool canSpin, const char* cannot)
{
    HandState& h = st().hands[hand];
    glm::vec3  fwd, right, up;
    hands::angleVectors(s.rot[hand], fwd, right, up);
    fwd                     = hands::rotateYaw(fwd, -s.turnYaw);
    up                      = hands::rotateYaw(up, -s.turnYaw);
    const glm::vec3 lastFwd = h.lastFwd, lastUp = h.lastUp;
    h.lastFwd = fwd;
    h.lastUp  = up;
    if (vr_revolver_twirl_debug.value >= 3.f && hand == HAND_MAIN)
    {
        Con_Printf("revolver twirl: trace have %d dt %.4f turned %.2f deg, can %d\n",
                   have ? 1 : 0,
                   dt,
                   glm::degrees(glm::acos(za::clamp(glm::dot(fwd, lastFwd), -1.f, 1.f))),
                   canSpin ? 1 : 0);
    }
    if (!have)
    {
        return;
    }
    const FlickTurn t = measureTurn(lastFwd, lastUp, fwd, up, h.gunInHand, dt);
    if (vr_revolver_twirl_debug.value >= 2.f && za::abs(t.rate) > 0.25f * flickNeed(t.rate))
    {
        Con_Printf("revolver twirl: %s hand pitch %+.0f deg/s of %.0f\n", hand == HAND_MAIN ? "main" : "off", t.rate, t.total);
    }
    // The hand's own speed, the wrist's turn at the controller (its lever) taken out: a flick moves the controller too.
    const float lever  = za::max(vr_revolver_twirl_wrist_lever.value, 0.f) * glm::radians(t.total);
    const float moving = za::max(glm::length(s.vel[hand]) * timescale::handScale() - lever, 0.f);
    const char* refused{nullptr};
    if (!judgeFlick(h, t, moving, realtime, handsource::gestures(hand), canSpin, cannot, refused))
    {
        return;
    }
    const float way   = t.rate > 0.f ? 1.f : -1.f;
    observed.lastRate = t.rate;
    if (vr_revolver_twirl_debug.value)
    {
        Con_Printf("revolver twirl: %s hand flick %s at %+.0f deg/s (of %.0f; yaw %+.0f, roll %+.0f), moving %.2f m/s: %s\n",
                   hand == HAND_MAIN ? "main" : "off",
                   way > 0.f ? "down" : "up",
                   t.rate,
                   t.total,
                   t.yaw,
                   t.roll,
                   moving,
                   refused ? refused : "taken");
    }
    if (refused)
    {
        observed.refusals++;
        observed.lastRefusal = refused;
        return;
    }
    observed.flicks++;
    start(hand, way, "flicked");
}

void twirl_f()
{
    const int hand = heldKind(HAND_MAIN) != Kind::None ? HAND_MAIN : heldKind(HAND_OFF) != Kind::None ? HAND_OFF : -1;
    if (hand < 0)
    {
        Con_Printf(
            "vr_revolver_twirl_now: no gun that spins in your hands (the heavy revolver; the nail pistol or the "
            "flare gun with vr_revolver_twirl_pistols)\n");
        return;
    }
    if (heldKind(hand) == Kind::Revolver && (revolverBits(hand) & rvOpenBit))
    {
        Con_Printf("vr_revolver_twirl_now: its cylinder is out\n");
        return;
    }
    const float way = Cmd_Argc() >= 2 && Q_atof(Cmd_Argv(1)) < 0.f ? -1.f : 1.f;
    start(hand, way, "spun (vr_revolver_twirl_now)");
}

void testFrame(const hands::State& s);
void test_f();
void test2Frame(); // (revspin2: vr_revspin2_test.inc)
void test2_f();

// The hand's open ease, smoothed (0 at rest .. 1 spinning), whatever vr_revolver_twirl_hand_open says (handOpen,
// indexBend, dodgeWeight).
[[nodiscard]] float spinEase(int hand)
{
    const float x = za::clamp(st().hands[hand].open, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_revolver_twirl_now", twirl_f);
    Cmd_AddCommand("vr_revolver_twirl_test", test_f);
    Cmd_AddCommand("vr_revolver_twirl2_test", test2_f);
}

void update(const hands::State& s)
{
    SeatState&   ss   = st();
    const double real = realtime;
    const float  dt   = static_cast<float>(real - ss.lastReal);
    // (Not s.valid: the hands are marked valid later in their update, after this.)
    const bool tracked = vrActive();
    const bool have    = tracked && ss.lastReal >= 0.0 && dt > 1e-4f && dt <= 0.1f;
    ss.lastReal        = tracked ? real : -1.0;
    const float gameDt = ss.lastGame >= 0.0 ? static_cast<float>(za::clamp(vr_gametime - ss.lastGame, 0.0, 0.1)) : 0.f;
    ss.lastGame        = vr_gametime;

    for (int hand = 0; hand < 2; hand++)
    {
        HandState& h    = ss.hands[hand];
        const Kind kind = heldKind(hand);
        const bool held = kind != Kind::None;
        const bool open = kind == Kind::Revolver && (revolverBits(hand) & rvOpenBit) != 0;
        const bool on   = vr_revolver_twirl.value != 0.f;
        if (open)
        {
            h.openAt = real; // (revspin2: the close lockout runs from the last frame it was out)
        }
        if (h.spin.phase != Phase::Idle && (!held || open || !on || kind != h.spinKind))
        {
            stop(h.spin); // (out of the hand, swung out, switched off, another gun: as it is held)
        }
        if (h.spin.phase == Phase::Idle)
        {
            h.spinKind = kind;
        }
        trigger(hand, s);
        if (vrActive())
        {
            flicks(hand,
                   s,
                   dt,
                   have,
                   held && !open && on,
                   !on     ? "off (vr_revolver_twirl)"
                   : !held ? "no gun that spins in the hand"
                           : "its cylinder out");
        }
        step(hand, gameDt, s);
        easeOpen(h, gameDt);
    }
    testFrame(s);
    test2Frame();
}

void noteIndexTip(int hand, const glm::vec3& inGun)
{
    if (hand >= 0 && hand < 2)
    {
        observed.indexTip[hand] = inGun;
    }
}

bool turnDrawn(int hand, Kind kind, const glm::vec3& handRot, glm::mat3& gunBasis, glm::vec3& gunPos)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    HandState& h            = st().hands[hand];
    h.gunInHand             = glm::transpose(handBasis(handRot)) * gunBasis;
    observed.heldFwd[hand]  = gunBasis[0];
    observed.drawnFwd[hand] = gunBasis[0];
    // (gemrev2: the frame of a switch the spin is still the old gun's, update stopping it only next frame: the new
    // gun is drawn as held, not turned about the old one's pivot)
    if (h.spin.phase == Phase::Idle || h.spin.angle == 0.f || kind != h.spinKind)
    {
        return false;
    }
    // About the trigger guard: its place in the gun's frame (forward, left, up from the model's origin, units), the
    // gun's own (revspin2).
    const glm::vec3 pivotLocal = pivotOf(h.spinKind);
    observed.turnedKind        = h.spinKind;
    observed.turnedPivot[0]    = pivotLocal.x;
    observed.turnedPivot[1]    = pivotLocal.y;
    observed.turnedPivot[2]    = pivotLocal.z;
    const glm::vec3 pivot      = gunPos + gunBasis * pivotLocal;
    const glm::mat3 turn    = glm::mat3_cast(glm::angleAxis(glm::radians(h.spin.angle), glm::normalize(gunBasis[1])));
    gunBasis                = turn * gunBasis;
    gunPos                  = pivot + turn * (gunPos - pivot);
    observed.drawnFwd[hand] = gunBasis[0];
    return true;
}

bool holdsFire(int hand)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const HandState& h = st().hands[hand];
    return h.spin.phase != Phase::Idle || h.suppress;
}

void fired(int hand)
{
    if (hand >= 0 && hand < 2)
    {
        st().hands[hand].firedAt = realtime;
        observed.shots[hand]++;
    }
}

float angle(int hand)
{
    return hand >= 0 && hand < 2 ? st().hands[hand].spin.angle : 0.f;
}

bool spinning(int hand)
{
    return hand >= 0 && hand < 2 && st().hands[hand].spin.phase != Phase::Idle;
}

float handOpen(int hand)
{
    if (hand < 0 || hand > 1)
    {
        return 0.f;
    }
    return za::clamp(vr_revolver_twirl_hand_open.value, 0.f, 1.f) * spinEase(hand);
}

Kind kindOf(const qmodel_s* model)
{
    if (!model)
    {
        return Kind::None;
    }
    if (modelmeta::is(model, modelmeta::Id::VRevolver))
    {
        return Kind::Revolver;
    }
    if (modelmeta::is(model, modelmeta::Id::VNailPistol) || modelmeta::is(model, modelmeta::Id::VNailPistolLava))
    {
        return Kind::NailPistol;
    }
    return modelmeta::is(model, modelmeta::Id::VFlareGun) ? Kind::FlareGun : Kind::None;
}

void noteDrawn(int hand, Kind kind)
{
    if (hand >= 0 && hand < 2)
    {
        HandState& h = st().hands[hand];
        h.drawn      = kind;
        h.drawnAt    = host_framecount;
    }
}

float indexBend(int hand, float& bend)
{
    bend = za::clamp(vr_revolver_twirl_index_bend.value, 0.f, 4.f);
    return hand >= 0 && hand < 2 ? spinEase(hand) : 0.f;
}

float dodgeWeight(int hand)
{
    if (hand < 0 || hand > 1 || vr_revolver_twirl_finger_ik.value == 0.f)
    {
        return 0.f;
    }
    return za::clamp(vr_revolver_twirl_finger_ik_strength.value, 0.f, 1.f) * spinEase(hand);
}

void noteDodge(int hand, int finger, float pose, float dodge, float drawn)
{
    (void)finger;
    if (hand != HAND_MAIN)
    {
        return;
    }
    const float off = za::abs(dodge - pose);
    if (off > 0.05f && observed.dodgeFrame != host_framecount)
    {
        observed.dodgeFrame = host_framecount;
        observed.dodgeFrames++;
    }
    if (off > observed.dodgeMost)
    {
        observed.dodgeMost        = off;
        observed.dodgeDrawnAtMost = (drawn - pose) / (dodge - pose); // (the share drawn: the weight)
    }
}

static void reset(const SeatCtx& ctx)
{
    seatStates[ctx.index()] = SeatState{}; // (the signing-on seat's: another player joining stops no one else's spin)
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets).
// seat-shared: a registration, no state
mem::Reset revspinClientStateReset{"revspin", mem::ResetEvent::ClientState, mem::ResetPhase::State, &reset};

// ---------------------------------------------------------------------------------------------------------------------
// vr_revolver_twirl_test (the VR mock): the heavy revolver in the main hand, the mock hand held still and flicked by
// absolute poses a frame at a time. A pitch flick spins it (its angle printed a frame at a time), a second flick the
// same way adds speed, one the other way brakes, left alone it comes home pointing forward; the trigger catches a spin
// sooner and fires nothing, the next press fires, and a flick just after that shot is refused (recoil); a flick with
// the hand moving is refused; a roll flick opens the cylinder and spins nothing; a pitch flick with it open is refused.
// Prints "revolver_twirl_test: N passed, M failed".

constexpr const char* testName = "revolver_twirl_test";
constexpr float       handX = 0.12f, handY = 1.5f, handZ = -0.4f; // the mock hand's place (tracking space, metres)

enum class T
{
    Off,
    Setup,
    Flick,     // the first flick
    Add,       // a second the same way
    Brake,     // one the other way
    Settle,    // left alone until home
    Catch,     // a flick, then the trigger
    Fire,      // the next press fires
    Recoil,    // a flick just after the shot
    Moving,    // a flick with the hand moving
    Roll,      // a roll flick: the cylinder out, no spin
    OpenFlick, // a pitch flick with it out
    Done,
};

struct Test
{
    T              phase{T::Off};
    int            frame{0}; // frames into the phase
    int            total{0};
    testkit::Tally tally;
    float          pitch{0.f}, roll{0.f}; // the mock hand's
    float          x{handX};
    float          mark{0.f}, mark2{0.f}; // a phase's notes
    int            count{0}, count2{0};
    float          lastAngle{0.f};
    float          caughtAt{0.f};   // its speed as the trigger caught it
    char           openAngle[32]{}; // vr_revolver_open_flick_angle before the roll
    char           stopSpeed[32]{}; // revspin2: vr_revolver_twirl_stop_speed before the test (0 in it: the slow last
                                    // turn's checks; vr_revolver_twirl2_test checks the early stop)
    bool shots{false};              // screenshots of the first spin (vr_revolver_twirl_test shots)
    int  shotsAt{0};
    // revfingers: the hand's drawn curls as sent (VrDrawnHand): at rest the middle, ring and little fingers' and the
    // index's means; the largest change of the three's a frame during the first spin; the least of them in it.
    float restFingers{-1.f}, restIndex{0.f}, fingerStep{0.f}, lastFingers{-1.f}, leastFingers{9.f};
};

// revfingers: the mean drawn curl of the main hand's middle, ring and little fingers as sent to the other players (-1:
// no jointed hand drawn), and the index's in `index`.
[[nodiscard]] float sentFingers(float& index)
{
    VrDrawnHand sent[2];
    view::netHands(sent);
    const VrDrawnHand& h = sent[HAND_MAIN];
    index                = (h.curl[1][0] + h.curl[1][1] + h.curl[1][2]) / 3.f;
    if (!(h.flags & VrDrawnHand::handBit))
    {
        return -1.f;
    }
    float sum = 0.f;
    for (int f = 2; f < VrDrawnHand::fingers; f++)
    {
        for (int j = 0; j < VrDrawnHand::joints; j++)
        {
            sum += h.curl[f][j];
        }
    }
    return sum / static_cast<float>(3 * VrDrawnHand::joints);
}
Test test; // seat-shared: the self-test (one at a time)

void pose()
{
    Cbuf_AddText(va("vr_mock_hand main %.3f %.3f %.3f %.2f 0 %.2f\n", test.x, handY, handZ, test.pitch, test.roll));
}

void next(T phase)
{
    test.phase = phase;
    test.frame = 0;
    test.count = test.count2 = 0;
}

// The mock trigger pressed or let go, the hand kept closed round the grip (vr_mock_button sets the finger sensors from
// the buttons: the grip's let go; revfingers).
void press(bool on)
{
    Cbuf_AddText(va("vr_mock_button main trigger %d\nvr_mock_fingers main %d 1 1 1\n", on ? 1 : 0, on ? 1 : 0));
}

// A flick of the mock wrist: `deg` a frame for `frames` frames (pitch: + up; roll), from the frame `at`.
bool flickFrames(int at, int frames, float deg, bool rollIt = false)
{
    if (test.frame >= at && test.frame < at + frames)
    {
        (rollIt ? test.roll : test.pitch) += deg;
        pose();
        return true;
    }
    return false;
}

// The wrist back level slowly (under half the flick speed), from the frame `at`. True while it moves.
bool comeBack(int at)
{
    if (test.frame < at || (test.pitch == 0.f && test.roll == 0.f))
    {
        return false;
    }
    const auto toward = [](float& v) { v = v > 0.f ? za::max(v - 2.f, 0.f) : za::min(v + 2.f, 0.f); };
    toward(test.pitch);
    toward(test.roll);
    pose();
    return true;
}

void finish()
{
    Cbuf_AddText("vr_mock_button main trigger 0\nvr_mock_fingers main 0 0\n");
    if (test.openAngle[0])
    {
        Cbuf_AddText(va("vr_revolver_open_flick_angle \"%s\"\n", test.openAngle)); // (put back)
    }
    Cbuf_AddText(va("vr_revolver_twirl_stop_speed \"%s\"\n", test.stopSpeed));
    test.tally.verdict(testName);
    test.phase = T::Off;
}

void testFrame(const hands::State& s)
{
    (void)s;
    if (test.phase == T::Off)
    {
        return;
    }
    test.frame++;
    test.total++;
    if (test.total > 72 * 60)
    {
        test.tally.check(false, testName, "timed out");
        finish();
        return;
    }
    const auto  check = [](bool ok, const char* what) { test.tally.check(ok, testName, what); };
    const float a     = angle(HAND_MAIN);
    const Spin& sp    = st().hands[HAND_MAIN].spin;
    const int   bits  = revolverBits(HAND_MAIN);
    switch (test.phase)
    {
        case T::Setup:
            // (Again every second until it is in the hand: the map may still be coming in.)
            if (test.frame % 72 == 1)
            {
                pose();
            }
            else if (test.frame > 90 && (bits & rvHeldBit) && !(bits & rvOpenBit))
            {
                check(!spinning(HAND_MAIN), "no spin with the hand still");
                // (gemrev 3) A tick as the barrel arrives forward, either way, none as it leaves home.
                check(!forwardReached(0.f, 5.f) && !forwardReached(0.f, -5.f) && forwardReached(355.f, 360.f) &&
                          forwardReached(-355.f, -360.f) && !forwardReached(360.f, 365.f) &&
                          !forwardReached(-360.f, -365.f) && forwardReached(5.f, -5.f) && forwardReached(-5.f, 5.f),
                      "a tick as it comes round forward either way, none leaving home");
#ifndef QVR_RELEASE // (a release's tunables are constants)
                {
                    // (gemrev 2.12) Slowed to its last turn exactly forward with vr_revolver_twirl_settle_min 0: its
                    // target is where it is, a length of nothing had made its speed NaN.
                    const float saved                  = vr_revolver_twirl_settle_min.value;
                    vr_revolver_twirl_settle_min.value = 0.f;
                    Spin probe;
                    probe.phase     = Phase::Free;
                    probe.angle     = 720.f;
                    probe.vel       = 1.f;
                    probe.seen      = 720.f; // (no tick or whoosh from the probe)
                    probe.halves    = 2;
                    Spin&      real = st().hands[HAND_MAIN].spin;
                    const Spin kept = real;
                    real            = probe;
                    step(HAND_MAIN, 0.f, s);
                    const Spin got                     = real;
                    real                               = kept;
                    vr_revolver_twirl_settle_min.value = saved;
                    const float v                      = settleSpeed(got);
                    check(got.phase == Phase::Settle && got.length > 0.f && v == v && settleAngle(got, 0.f) == 720.f,
                          "a last turn already home (settle_min 0) is no NaN");
                }
#endif
                Con_Printf(
                    "%s: the revolver in the main hand; its index fingertip at %.2f %.2f %.2f in the gun's frame "
                    "(the pivot: %g %g %g); flicking\n",
                    testName,
                    observed.indexTip[HAND_MAIN].x,
                    observed.indexTip[HAND_MAIN].y,
                    observed.indexTip[HAND_MAIN].z,
                    vr_revolver_twirl_pivot_x.value,
                    vr_revolver_twirl_pivot_y.value,
                    vr_revolver_twirl_pivot_z.value);
                // revfingers: the hand round the grip at rest (what the open fingers are measured from).
                test.restFingers = sentFingers(test.restIndex);
                test.lastFingers = test.restFingers;
                Con_Printf("%s: at rest the fingers' curl %.2f (index %.2f), hand open %.2f\n",
                           testName,
                           test.restFingers,
                           test.restIndex,
                           handOpen(HAND_MAIN));
                check(test.restFingers > 0.f && handOpen(HAND_MAIN) == 0.f, "at rest the hand holds the grip (not open)");
                if (test.shots)
                {
                    Cbuf_AddText("screenshot\n"); // (revfingers: at rest)
                }
                next(T::Flick);
            }
            else if (test.frame > 600)
            {
                check(false, "no heavy revolver in the main hand");
                finish();
            }
            break;

        case T::Flick:
            if (flickFrames(1, 4, -20.f))
            {
                break;
            }
            comeBack(8);
            if (spinning(HAND_MAIN))
            {
                if (test.shots && test.count % 3 == 0 && test.count < 15)
                {
                    Cbuf_AddText("screenshot\n"); // (vr_revolver_twirl_test shots: the spin's strip)
                }
                if (test.count < 12)
                {
                    Con_Printf("%s: frame %d angle %.1f (speed %+.0f deg/s)\n", testName, test.frame, a, speedOf(sp));
                }
                test.count++;
                test.mark = za::max(test.mark, za::abs(speedOf(sp)));
            }
            // revfingers: the fingers ease open as it spins (no jumps), the index staying in the guard.
            {
                float       index = 0.f;
                const float now   = sentFingers(index);
                test.fingerStep   = za::max(test.fingerStep, za::abs(now - test.lastFingers));
                test.lastFingers  = now;
                test.leastFingers = za::min(test.leastFingers, now);
                if (test.frame == 16)
                {
                    Con_Printf(
                        "%s: mid-spin the fingers' curl %.2f (rest %.2f), index %.2f (rest %.2f), hand open %.2f; "
                        "the most they moved in a frame %.2f\n",
                        testName,
                        now,
                        test.restFingers,
                        index,
                        test.restIndex,
                        handOpen(HAND_MAIN),
                        test.fingerStep);
                    check(handOpen(HAND_MAIN) > 0.9f * za::clamp(vr_revolver_twirl_hand_open.value, 0.f, 1.f),
                          "mid-spin the hand is open");
                    check(now < test.restFingers - 0.5f, "mid-spin the other fingers are off the grip (drawn and sent)");
                    check(za::abs(index - test.restIndex) < 0.2f, "mid-spin the index stays in the guard (the pivot)");
                    if (test.shots)
                    {
                        Cbuf_AddText("screenshot\n"); // (revfingers: mid-spin, the hand open)
                    }
                }
            }
            if (test.frame == 29)
            {
                check(test.fingerStep < 0.5f, "the fingers open smoothly (under 0.5 curl a frame)");
            }
            if (test.frame == 16 && spinning(HAND_MAIN))
            {
                VrDrawnHand sent[2];
                view::netHands(sent);
                glm::vec3       f, r, u;
                const glm::vec3 wa = sent[HAND_MAIN].weaponAngles;
                hands::angleVectors({-wa.x, wa.y, wa.z}, f, r, u); // (alias models' pitch the other way)
                const float off = glm::degrees(
                    glm::acos(za::clamp(glm::dot(observed.heldFwd[HAND_MAIN], observed.drawnFwd[HAND_MAIN]), -1.f, 1.f)));
                const float sent1 = glm::dot(f, observed.drawnFwd[HAND_MAIN]);
                Con_Printf("%s: sent to the other players: the gun's forward %.0f deg off its hold (spun %.0f), %.3f along the drawn one\n",
                           testName,
                           glm::degrees(glm::acos(za::clamp(glm::dot(f, observed.heldFwd[HAND_MAIN]), -1.f, 1.f))),
                           off,
                           sent1);
                check((sent[HAND_MAIN].flags & VrDrawnHand::weaponBit) && sent1 > 0.995f && off > 20.f,
                      "the other players are sent the gun as spun (the drawn weapon's turn)");
            }
            if (test.frame == 30)
            {
                check(spinning(HAND_MAIN), "a pitch flick spins it");
                check(observed.lastRate > 0.f ? a > 0.f : a < 0.f, "it spins the way of the flick");
                check(za::abs(a) > 90.f, "it has turned over a quarter turn in 0.4 s");
                test.lastAngle = a;
                test.mark2     = za::abs(speedOf(sp));
                next(T::Add);
            }
            break;

        case T::Add:
            if (test.frame == 1)
            {
                test.mark = za::abs(speedOf(sp));
            }
            if (flickFrames(2, 4, -20.f))
            {
                break;
            }
            comeBack(8);
            if (test.frame == 7)
            {
                Con_Printf("%s: speed %.0f before the second flick, %.0f after\n", testName, test.mark, za::abs(speedOf(sp)));
                check(spinning(HAND_MAIN) && za::abs(speedOf(sp)) > test.mark + 200.f,
                      "a second flick the same way adds speed");
            }
            if (test.frame == 40)
            {
                next(T::Brake);
            }
            break;

        case T::Brake:
            if (test.frame == 1)
            {
                test.mark = za::abs(speedOf(sp));
            }
            if (flickFrames(2, 4, 20.f)) // up: the other way
            {
                break;
            }
            comeBack(8);
            if (test.frame == 7)
            {
                Con_Printf("%s: speed %.0f before the opposite flick, %.0f after\n", testName, test.mark, za::abs(speedOf(sp)));
                check(za::abs(speedOf(sp)) < test.mark - 300.f, "a flick the other way brakes it");
                next(T::Settle);
            }
            break;

        case T::Settle:
            if (spinning(HAND_MAIN))
            {
                test.mark      = za::abs(a - test.lastAngle); // the last frame's step
                test.mark2     = sp.phase == Phase::Settle ? za::abs(sp.target - a) : 999.f;
                test.lastAngle = a;
                test.count++;
            }
            else
            {
                Con_Printf("%s: home after %d frames; its last step %.2f deg, %.2f deg short of forward the frame before\n",
                           testName,
                           test.count,
                           test.mark,
                           test.mark2);
                check(test.mark2 < 2.f, "it comes home pointing forward (within 2 deg the frame before)");
                check(test.mark < 3.f, "its last turn eases in (under 3 deg a frame at the end)");
                check(angle(HAND_MAIN) == 0.f && !holdsFire(HAND_MAIN), "home: as held, the trigger the gun's again");
                Con_Printf("%s: home: hand open %.3f\n", testName, handOpen(HAND_MAIN));
                check(handOpen(HAND_MAIN) < 0.05f, "home: the hand closed on the grip as it came home");
                next(T::Catch);
            }
            if (test.frame > 72 * 15)
            {
                check(false, "a spin left alone never stops");
                next(T::Catch);
            }
            break;

        case T::Catch:
            if (test.frame == 1)
            {
                test.shotsAt = observed.shots[HAND_MAIN];
            }
            if (flickFrames(2, 4, -20.f))
            {
                break;
            }
            comeBack(8);
            if (test.frame == 20)
            {
                check(spinning(HAND_MAIN), "a flick spins it again");
                press(true);
                test.count    = 0;
                test.caughtAt = za::abs(speedOf(sp));
            }
            if (test.frame > 20 && spinning(HAND_MAIN))
            {
                test.count++;
            }
            if (test.frame > 22 && !spinning(HAND_MAIN) && test.count2 == 0)
            {
                test.count2 = 1;
                // (left alone: its friction down to the settle speed, at least, before its last turn)
                const float alone = (test.caughtAt -
                                     za::max(vr_revolver_twirl_settle_speed.value, vr_revolver_twirl_stop_speed.value)) /
                                    za::max(vr_revolver_twirl_friction.value, 1.f) * 72.f;
                Con_Printf("%s: caught at %.0f deg/s: home %d frames after the trigger (left alone: over %.0f frames)\n",
                           testName,
                           test.caughtAt,
                           test.count,
                           alone);
                check(test.count <= static_cast<int>(vr_revolver_twirl_catch_time.value * 72.f) + 4,
                      "the trigger catches it within the catch time");
                check(static_cast<float>(test.count) < alone, "a catch ends it sooner than letting it spin");
                check(holdsFire(HAND_MAIN), "the catch's press is held back until let go");
                Con_Printf("%s: caught: hand open %.3f\n", testName, handOpen(HAND_MAIN));
                check(handOpen(HAND_MAIN) < 0.05f, "caught: the hand closed on the grip as it came home");
            }
            if (test.shots && test.frame == 24)
            {
                Cbuf_AddText("screenshot\n"); // (revfingers: the catch, the hand closing)
            }
            if (test.frame == 59)
            {
                float       index = 0.f;
                const float now   = sentFingers(index);
                Con_Printf("%s: caught, settled: the fingers' curl %.2f (rest %.2f)\n", testName, now, test.restFingers);
                check(za::abs(now - test.restFingers) < 0.2f, "caught: the fingers back on the grip as they were");
                if (test.shots)
                {
                    Cbuf_AddText("screenshot\n"); // (revfingers: caught, held again)
                }
            }
            if (test.frame == 60)
            {
                press(false);
            }
            if (test.frame == 90)
            {
                check(observed.shots[HAND_MAIN] == test.shotsAt, "the catch fires nothing");
                check(!holdsFire(HAND_MAIN), "let go: the trigger is the gun's again");
                next(T::Fire);
            }
            break;

        case T::Fire:
            if (test.frame == 2)
            {
                press(true);
            }
            if (test.frame == 8)
            {
                press(false);
            }
            if (observed.shots[HAND_MAIN] > test.shotsAt)
            {
                check(true, "the next press fires");
                next(T::Recoil);
            }
            else if (test.frame == 60)
            {
                check(false, "the next press fires");
                next(T::Recoil);
            }
            break;

        case T::Recoil:
            if (test.frame == 1)
            {
                test.count = observed.refusals;
            }
            if (flickFrames(2, 4, -20.f))
            {
                break;
            }
            comeBack(8);
            if (test.frame == 10)
            {
                check(!spinning(HAND_MAIN) && observed.refusals > test.count &&
                          !ZA_STRCMP(observed.lastRefusal, "just fired (recoil)"),
                      "a flick just after a shot is refused (recoil)");
            }
            if (test.frame == 72)
            {
                next(T::Moving);
            }
            break;

        case T::Moving:
            if (test.frame == 1)
            {
                test.count = observed.refusals;
            }
            // A swing (~4.3 m/s) with the flick in its middle.
            if (test.frame >= 2 && test.frame < 14)
            {
                test.x += 0.06f;
                test.pitch -= test.frame >= 7 && test.frame < 11 ? 20.f : 0.f;
                pose();
                break;
            }
            if (test.x > handX)
            {
                test.x = za::max(test.x - 0.005f, handX);
                pose();
            }
            comeBack(14);
            if (test.frame == 16)
            {
                check(!spinning(HAND_MAIN) && observed.refusals > test.count &&
                          !ZA_STRCMP(observed.lastRefusal, "the hand moving"),
                      "a flick with the hand moving is refused");
            }
            if (test.frame == 72)
            {
                next(T::Roll);
            }
            break;

        case T::Roll:
            // (The server sees under half of the mock controller's roll as its gun's: the open flick's angle lowered
            // for the test, put back at its end. What is tested is that a roll still opens it and spins nothing.)
            if (test.frame == 1)
            {
                q_strlcpy(test.openAngle, Cvar_VariableString("vr_revolver_open_flick_angle"), sizeof(test.openAngle));
                Cbuf_AddText("vr_revolver_open_flick_angle 60\n");
            }
            // The open flick: a roll towards the cylinder's side (tried one way, then the other: the other is the close
            // flick, nothing with it shut).
            // (240 degrees, sharply: the server sees under half of the controller's roll as its gun's, and needs
            // vr_revolver_open_flick_angle 120 in one go at 400 a second)
            if (flickFrames(2, 8, 30.f, true) || (!(bits & rvOpenBit) && flickFrames(150, 8, -30.f, true)))
            {
                break;
            }
            if (test.frame < 150 || test.frame >= 158)
            {
                comeBack(test.frame < 150 ? 12 : 160);
            }
            if (spinning(HAND_MAIN))
            {
                test.count2 = 1;
            }
            if (bits & rvOpenBit)
            {
                test.count = 1;
            }
            if (test.frame == 300)
            {
                check(test.count2 == 0, "a roll flick spins nothing");
                check(test.count == 1, "a roll flick still swings the cylinder out");
                next(T::OpenFlick);
            }
            break;

        case T::OpenFlick:
            if (test.frame == 1)
            {
                test.count = observed.refusals;
            }
            if (flickFrames(2, 4, -20.f))
            {
                break;
            }
            comeBack(8);
            if (test.frame == 12)
            {
                const bool open = (bits & rvOpenBit) != 0;
                check(!open || (!spinning(HAND_MAIN) && !ZA_STRCMP(observed.lastRefusal, "its cylinder out")),
                      "a pitch flick with the cylinder out is refused");
                next(T::Done);
            }
            break;

        case T::Done:
        case T::Off:
            finish();
            break;
    }
}

void test_f()
{
    test       = Test{};
    observed   = Observed{};
    test.phase = T::Setup;
    test.shots = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    // (revfingers) The hand closed round the grip, as a player holds it: the grip's sensor squeezed, the thumb resting,
    // the index on the trigger (no button pressed); let go at the end.
    Cbuf_AddText("vr_mock_fingers main 0 1 1 1\nvr_revolver_twirl_stop_speed 0\n");
    q_strlcpy(test.stopSpeed, Cvar_VariableString("vr_revolver_twirl_stop_speed"), sizeof(test.stopSpeed));
    Con_Printf("%s: starting (vr_revolver_twirl %g)\n", testName, vr_revolver_twirl.value);
}

#include "vr_revspin2_test.inc"
} // namespace

} // namespace qvr::revspin
