// vr_agfeet.cpp -- the armed humanoids' feet kept on the floor (vr_agfeet.hpp; ROUND29.md "agpose").

#include "vr_agfeet.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "sys.h"
#include "tunables/vr_tunables_agrunt.hpp"
#include "vr_client_metrics.hpp"
#include "vr_client_scene.hpp"
#include "vr_clientstamp.hpp"
#include "vr_geom.hpp"
#include "vr_geom_closest.hpp"
#include "vr_rigpose.hpp"

#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

using namespace qvr;

namespace
{

constexpr float d2r = geom::pi / 180.f;

// (lengths in the model's units, a humanoid 56 tall; times in seconds)
constexpr float riseOff = 2.6f; // a foot this high over its place at rest: its pose lifts it (a firing stance's is 2 up)
constexpr float foldLeast = 0.5f; // an ankle moved from its pose's place stays this share of its leg's length under its hip,
constexpr float foldAway = 5.f; // ... wholly from this far on
constexpr float heelMost = 5.f; // a heel comes up at most this far, its toes down, for a leg too short for its foot's place
constexpr float turnOff  = 20.f;                 // degrees its body turns on a planted foot before it steps
constexpr float stepSlow = 0.28f;                // a step's time, the body still or slow,
constexpr float stepFast = 0.13f;                // ... at its fastest
constexpr float stepWay  = 9.f;                  // units the body goes in a step's time, between the two
constexpr float liftLow = 2.6f, liftHigh = 4.5f; // how high a step goes: a short one, one of 12 units or more
constexpr float liftRun = 3.f;                   // ... a running body's this much higher
constexpr float upBy    = 0.24f,
                goFrom = 0.2f; // shares of a step: its foot is up by the first and goes on from the second (down alike)
constexpr float liftedBy = 0.8f;  // units its lift is then
constexpr float dragFrom = 2.5f;  // a foot drawn this far from its place (its joints' limits) is dragged along
constexpr float leadMost = 8.f;   // a step lands at most this far ahead of its pose's place
constexpr float hurry    = 2.f;   // a foot this many times past its step's begin doesn't wait for the other
constexpr float landAt   = 0.65f; // ... its place settled at this share of the step
constexpr float leadTurn = 18.f;  // ... and turned on by this many degrees
constexpr float clearBy  = 1.f;   // a foot its pose lifts goes this much higher yet,
constexpr float clearRun = 2.5f;  // ... a running body's
constexpr float runFrom = 50.f, runFull = 100.f; // units/s: it runs, a little, wholly
constexpr float missMost   = 2.f;    // a foot its joints hold this far off its place is as one at its leg's end
constexpr float strideOff  = 0.3f;   // ... a running body's, as its other foot is in the air
constexpr float strideSoon = 0.012f; // s: a body faster than runFull strides this much of its way earlier
constexpr float strideAt = 4.5f; // a running body's heel this high (its leg at its end), its other foot in the air: a stride,
constexpr float strideTo = 8.f;     // ... to land this far ahead of its hip
constexpr float flightFrom = 0.03f; // s neither foot is on the floor before the one longer up comes down before its hip,
constexpr float landFrom   = 0.3f;  // ... from this share of a step on (it is up already): 0.12 s in the air with it
constexpr float flightHigh = 4.f;   // ... the lower of the two at most this high meanwhile
constexpr float apart      = 4.5f;  // units from side to side (of its body) a foot in the air keeps from the other
constexpr float inSoon     = 0.045f; // s: ... a body that goes that way this much of it earlier
constexpr float inMost  = 6.5f; // ... and one that stands is at most this far in from its hip: the body goes on over it
constexpr float inLand  = 2.5f; // ... one that comes down, this far
constexpr float landFor = 0.08f;    // ... s its body goes on to that side meanwhile
constexpr float reachLeast = 6.f;   // ... and this far from under its hip at least, its heel up if it must
constexpr float apartSpeed = 600.f; // ... put there this fast at most (units/s)
constexpr float letGo      = 0.06f; // a lifted foot goes back to its pose's place over this
constexpr float speedEase  = 0.07f; // the body's speed, smoothed
constexpr float fallSpeed  = 90.f;  // units/s up or down: thrown, falling: no floor to stand on
constexpr float jump       = 48.f;  // units in a frame: put elsewhere
constexpr float stale      = 0.25f; // not drawn for this long: afresh
constexpr float settleFrom = 1.5f, settleAfter = 0.5f; // still for so long, a foot this far off steps back into its stance

struct Foot
{
    glm::vec2 at{0.f};    // its middle (between ankle and toes) in the world as drawn
    float     yaw{0.f};   // its way in the world (degrees)
    glm::vec2 want{0.f};  // its pose's place then
    float     step{-1.f}; // a step's share done (-1: none)
    glm::vec2 from{0.f}, to{0.f};
    float     fromYaw{0.f}, lift{0.f};
    float     heel{0.f};     // how high its heel is, for its leg's reach
    glm::vec2 gap{0.f};      // from its place to where its joints let it be drawn (drawnAt)
    float     aloft{0.f};    // s it has been off the floor
    bool      kept{false};   // it stands (or comes down) though its pose has it up: neither foot was on the floor
    bool      stride{false}; // its step is a running body's own stride, to before its hip
    float     high{0.f};     // how high it is over the floor, its lift not counted
    float     down{0.f};     // how far under its pose it is, to the floor: a stance's own frames hold one up
};

struct Numbers
{
    int    solves{0}, steps{0};
    double spent{0.0};
};
mem::ClientMetrics<Numbers> numbers;

struct Stand
{
    int          ent{0};
    int          frame{-1};
    int          claimed{-1}; // the frame claim() last had it for
    ClientStamp  drawn;       // when
    glm::vec3    at{0.f};     // its place then,
    float        yaw{0.f};
    glm::vec3    vel{0.f};    // ... its speed, smoothed
    float        turn{0.f};   // ... and its turn's (degrees/s)
    float        flight{0.f}; // s neither foot has been on the floor
    float        still{0.f};  // s its body hasn't moved
    int          lastStep{1}; // the foot that stepped last
    Foot         foot[2];
    agfeet::Look look;
    Numbers      own; // since count()
};

struct Stands
{
    Stand all[rigpose::maxArmedPosed];
};
mem::ClientScene<Stands> stands{"agfeet"};

[[nodiscard]] Stand* standOf(int ent)
{
    for (Stand& s : stands.get().all)
    {
        if (s.ent == ent)
        {
            return &s;
        }
    }
    return nullptr;
}

[[nodiscard]] Stand* standMade(int ent)
{
    Stand* old = nullptr;
    for (Stand& s : stands.get().all)
    {
        if (s.ent == ent)
        {
            return &s;
        }
        if (!old && (s.ent == 0 || za::max(s.frame, s.claimed) < host_framecount - 600))
        {
            old = &s;
        }
    }
    if (old)
    {
        *old     = Stand{};
        old->ent = ent;
    }
    return old;
}

[[nodiscard]] float wrap(float deg)
{
    return za::remainder(deg, 360.f);
}

[[nodiscard]] float smooth(float t)
{
    const float u = za::clamp(t, 0.f, 1.f);
    return u * u * (3.f - 2.f * u);
}

[[nodiscard]] glm::vec2 flatOf(const glm::vec3& v)
{
    return {v.x, v.y};
}

// A turn on the floor by `deg`, made once for all that turns with it.
struct Turn
{
    float c, s;
    explicit Turn(float deg) : c(za::cos(deg * d2r)), s(za::sin(deg * d2r))
    {
    }
    [[nodiscard]] glm::vec2 operator()(const glm::vec2& v) const
    {
        return {c * v.x - s * v.y, s * v.x + c * v.y};
    }
    [[nodiscard]] glm::vec2 back(const glm::vec2& v) const // the other way
    {
        return {c * v.x + s * v.y, c * v.y - s * v.x};
    }
};

// Foot `i` begins a step.
void begin(Stand& st, int i)
{
    Foot& f  = st.foot[i];
    f.step   = f.lift > liftedBy ? goFrom : 0.f; // (one up already goes on at once)
    f.stride = false;
    f.kept   = false;
    f.from = f.to = f.at;
    f.fromYaw     = f.yaw;
    st.lastStep   = i;
    st.own.steps++;
}

// How far from under its hip a leg's ankle reaches with its foot flat on the floor.
[[nodiscard]] float reachOnFloor(const agfeet::Leg& leg)
{
    const float most = leg.thigh + leg.shin;
    const float down = za::min(leg.hip.z - (leg.ankle.z - za::max(leg.rise, 0.f)), most);
    return za::sqrt(most * most - down * down);
}

// How far down from `A` a leg's ankle has to go: a run kicks its heel up to its hip, and moved from there to a side or
// on the leg would turn over. The further `A` is from its pose's place, the lower it stays under the hip.
[[nodiscard]] float tooHigh(const agfeet::Leg& leg, const glm::vec3& A)
{
    const float low = foldLeast * (leg.thigh + leg.shin), own = za::min(leg.hip.z - leg.ankle.z, low);
    const float away = glm::length(flatOf(A - leg.ankle)) / foldAway;
    return za::max(A.z - leg.hip.z + own + (low - own) * za::min(away, 1.f), 0.f);
}

// A leg's ankle to `A`: its heel up as far as it is out of its reach, then drawn in under the hip. True: drawn in.
[[nodiscard]] bool withinReach(const agfeet::Leg& leg, glm::vec3& A)
{
    const float     most = (leg.thigh + leg.shin) * 0.995f;
    const glm::vec2 out{A.x - leg.hip.x, A.y - leg.hip.y};
    const float     far  = glm::length(out);
    const float     down = leg.hip.z - A.z;
    if (far * far + down * down <= most * most)
    {
        return false;
    }
    A.z += za::clamp(down - za::sqrt(za::max(most * most - far * far, 0.f)), 0.f, heelMost);
    const float low   = leg.hip.z - A.z;
    const float reach = za::sqrt(za::max(most * most - low * low, 0.f));
    if (far <= reach + 0.01f)
    {
        return false;
    }
    A.x = leg.hip.x + out.x * (reach / far);
    A.y = leg.hip.y + out.y * (reach / far);
    return true;
}

} // namespace

glm::vec3 agfeet::kneeFor(const Leg& leg, const glm::vec3& A)
{
    const float     l1 = leg.thigh, l2 = leg.shin;
    const glm::vec3 d = A - leg.hip;
    const float     l = za::clamp(glm::length(d), za::fabs(l1 - l2) + 0.5f, l1 + l2);
    const glm::vec3 u = d / l;
    // (bent about its pose's knee's hinge: a straight leg's own bend says nothing)
    const glm::vec3 bend = geom::safeNormalize(glm::cross(leg.hinge, u), glm::vec3{1.f, 0.f, 0.f}, 1e-4f);
    const float     up   = (l1 * l1 - l2 * l2 + l * l) / (2.f * l);
    const float     out  = za::sqrt(za::max(l1 * l1 - up * up, 0.f));
    return leg.hip + u * up + bend * out;
}

bool agfeet::plant(int ent, const Leg (&pose)[2], const Place& at, bool loose, Target& out)
{
    const float past = vr_agrunt_feet_step.value;
    Stand*      st   = past > 0.f ? standOf(ent) : nullptr;
    if (!st)
    {
        return false;
    }
    const double    t0     = Sys_DoubleTime();
    const float     dt     = static_cast<float>(za::min(st->drawn.age(), 1.0));
    const float     scale  = za::max(at.scale, 0.01f);
    const glm::vec2 origin = glm::vec2{at.origin.x, at.origin.y};
    const Turn      body{at.yaw};
    glm::vec2       want[2];
    float           wantYaw[2];
    for (int i = 0; i < 2; i++)
    {
        const glm::vec3 way = pose[i].toe - pose[i].ankle;
        want[i]             = origin + body(flatOf(pose[i].sole)) * scale;
        wantYaw[i]          = wrap(at.yaw + za::atan2(way.y, way.x) / d2r);
    }
    const bool fresh = st->frame < 0 || dt > stale || glm::distance(want[0], st->foot[0].want) > jump ||
                       glm::distance(want[1], st->foot[1].want) > jump;
    if (fresh)
    {
        for (int i = 0; i < 2; i++)
        {
            st->foot[i]    = Foot{};
            st->foot[i].at = st->foot[i].want = want[i];
            st->foot[i].yaw                   = wantYaw[i];
        }
        st->vel  = glm::vec3{0.f};
        st->turn = st->still = st->flight = 0.f;
    }
    else if (dt > 0.f)
    {
        const float k = 1.f - za::exp(-dt / speedEase);
        st->vel += ((at.origin - st->at) / dt - st->vel) * k;
        st->turn += (wrap(at.yaw - st->yaw) / dt - st->turn) * k;
        // Where each foot's place under the body goes, by the body's way and turn (not its frames': a stance changed).
        glm::vec2 vel[2];
        for (int i = 0; i < 2; i++)
        {
            const glm::vec2 arm = (want[i] - origin) * (st->turn * d2r);
            vel[i]              = glm::vec2{st->vel.x - arm.y, st->vel.y + arm.x};
            st->foot[i].want    = want[i];
        }
        const float speed        = za::max(glm::length(vel[0]), glm::length(vel[1])) / scale;
        st->still                = speed < 4.f ? st->still + dt : 0.f;
        const bool      floating = loose || za::fabs(st->vel.z) > fallSpeed;
        const float     stepTime = za::clamp(stepWay / za::max(speed, 1.f), stepFast, stepSlow);
        const float     keep     = za::exp(-dt / letGo);
        const float     runs     = za::clamp((speed - runFrom) / (runFull - runFrom), 0.f, 1.f);
        const float     clear    = clearBy + (clearRun - clearBy) * runs;
        const float     soon     = strideSoon * za::max(speed - runFull, 0.f);
        const glm::vec2 left     = body({0.f, 1.f}); // (its body's: its hips turn to and fro as it runs)
        bool            ends[2]{};    // (as far as a running body's leg goes back, or under it as it goes sideways)
        bool            dragged[2]{}; // (its leg at its end: it steps at once)
        bool            aloft[2]{};   // (its pose lifts it, and it goes with it)
        for (int i = 0; i < 2; i++)
        {
            Foot& f             = st->foot[i];
            dragged[i]          = st->look.why[i] == agfeet::Why::Dragged || st->look.missed[i] > missMost;
            const glm::vec2 hip = origin + body(flatOf(pose[i].hip)) * scale;
            const glm::vec2 out = i == 1 ? left : -left;
            const float     in = glm::dot(hip - f.at, out) / scale, inWay = za::max(glm::dot(vel[i], out) / scale, 0.f);
            ends[i] = f.step < 0.f && (dragged[i] || st->look.missed[i] > strideOff || f.heel > strideAt - soon ||
                                       in + inWay * inSoon > inMost);
            // (one that stands though its pose lifts it goes with its pose as its leg is at its end)
            const bool up = pose[i].rise > riseOff;
            f.kept        = f.kept && !floating && (up || f.step >= 0.f) && !ends[i];
            aloft[i]      = floating || (up && !f.kept);
        }
        // Both feet up in their poses: a run's own flight is short and low. The foot longer up comes down before its
        // hip, to stand there till its leg is at its end.
        st->flight = floating ? 0.f : st->flight + dt;
        if (aloft[0] && aloft[1] && st->flight > flightFrom)
        {
            const int i = st->foot[0].aloft > st->foot[1].aloft ? 0 : 1;
            begin(*st, i);
            st->foot[i].step   = landFrom;
            st->foot[i].stride = st->foot[i].kept = true;
            aloft[i]                              = false;
        }
        for (int i = 0; i < 2; i++)
        {
            Foot&       f     = st->foot[i];
            const Foot& other = st->foot[1 - i];
            // (`p` far enough to its own side of the other foot, the other at `o`)
            const glm::vec2 out   = i == 1 ? left : -left;
            const auto      aside = [&](const glm::vec2& p, const glm::vec2& o)
            { return out * za::max(apart * scale - glm::dot(p - o, out), 0.f); };
            const auto keepApart = [&]
            {
                const glm::vec2 by  = aside(f.at, other.at);
                const float     len = glm::length(by), way = apartSpeed * scale * dt;
                f.at += len > way ? by * (way / len) : by;
            };
            st->look.why[i] = agfeet::Why::Held;
            f.aloft += dt;
            if (aloft[i])
            {
                st->look.why[i] = agfeet::Why::Pose;
                // (up first, then to its pose's place: it stood elsewhere)
                const float up = floating ? 1.f : za::clamp(2.f * (f.high + f.lift) / clear - 0.6f, 0.f, 1.f);
                // (... to its own side of where the other one is or comes down)
                const glm::vec2 to = floating ? want[i] : want[i] + aside(want[i], other.step >= 0.f ? other.to : other.at);
                f.at += (to - f.at) * ((1.f - keep) * up);
                f.yaw  = wrap(f.yaw + wrap(wantYaw[i] - f.yaw) * ((1.f - keep) * up));
                f.step = -1.f;
                f.lift += (floating ? -f.lift : clear - f.lift) * (1.f - keep); // (clear of the floor as it goes)
                if (!floating)
                {
                    keepApart();
                }
                continue;
            }
            // A running body outruns its frames' cycle: past a standing foot as far as its leg goes, the other foot up
            // in its pose yet. No leg tows a foot over the floor: it swings forward and lands before its hip.
            if (f.step < 0.f && pose[1 - i].rise > riseOff && runs > 0.f && ends[i])
            {
                begin(*st, i);
                f.stride = true;
            }
            if (f.step >= 0.f)
            {
                st->look.why[i] = agfeet::Why::Step;
                // (to where its pose's place will be half a step after it lands)
                f.step            = za::min(f.step + dt / (f.kept ? stepFast : stepTime), 1.f);
                const float ahead = stepTime * (1.5f - f.step);
                glm::vec2   lead  = vel[i] * ahead;
                const float most  = (leadMost * scale) + glm::length(vel[i]) * stepTime * (1.f - f.step);
                const float len   = glm::length(lead);
                lead              = len > most ? lead * (most / len) : lead;
                if (f.stride)
                {
                    const glm::vec2 way = vel[i] / za::max(glm::length(vel[i]), 1.f);
                    const glm::vec2 hip = origin + body(flatOf(pose[i].hip)) * scale;
                    lead = way * (strideTo * scale - glm::dot(want[i] - hip, way)) + vel[i] * (stepTime * (1.f - f.step));
                }
                // (up first, down last)
                const float go = f.kept ? landFrom : goFrom;
                const float s  = smooth((f.step - go) / (1.f - goFrom - go));
                f.to           = f.step < landAt ? want[i] + lead : f.to; // (it comes down where it was going)
                if (f.step < 1.f - goFrom)
                {
                    // (... within its leg's reach, not far in under the body, and to its own side of the other foot;
                    // one that goes with its pose keeps to its side of this one instead)
                    const glm::vec2 heel = body(flatOf(pose[i].ankle - pose[i].sole)) * scale;
                    const glm::vec2 hip = origin + body(flatOf(pose[i].hip)) * scale + vel[i] * (stepTime * (1.f - f.step));
                    const glm::vec2 off   = f.to + heel - hip;
                    const float     reach = za::max(reachOnFloor(pose[i]), reachLeast) * scale;
                    f.to += off * (za::min(reach / za::max(glm::length(off), 0.01f), 1.f) - 1.f);
                    const float way = za::clamp(glm::dot(vel[i], out) * landFor, 0.f, strideTo * scale);
                    f.to += out * za::max(way - inLand * scale - glm::dot(f.to - hip, out), 0.f);
                    f.to += aloft[1 - i] ? glm::vec2{0.f} : aside(f.to, other.at);
                }
                f.at  = f.from + (f.to - f.from) * s;
                f.yaw = wrap(
                    f.fromYaw + wrap(wantYaw[i] + za::clamp(st->turn * ahead, -leadTurn, leadTurn) - f.fromYaw) * s);
                const float far = za::min(glm::distance(f.from, f.to) / (12.f * scale), 1.f);
                const float hop = (liftLow + (liftHigh + liftRun * runs - liftLow) * far) *
                                  smooth(za::min(f.step, 1.f - f.step) / upBy);
                // (one already up stays up)
                f.lift = za::max(other.aloft > 0.f ? za::min(hop, flightHigh) : hop, f.step < 0.5f ? f.lift * keep : 0.f);
                if (!aloft[1 - i] && f.step < 1.f - goFrom)
                {
                    keepApart();
                }
                // (a stride its joints stop short comes down there)
                const bool shortOf = f.stride && f.step > landAt && glm::length(f.gap) > missMost;
                if (f.step >= 1.f || (shortOf && f.lift < clear))
                {
                    f.step  = -1.f;
                    f.lift  = 0.f;
                    f.aloft = st->flight = 0.f;
                    f.at += f.gap; // (it stands where it is drawn: no creeping on to a place it cannot reach)
                }
                continue;
            }
            f.lift *= keep;
            f.aloft = st->flight = 0.f;
        }
        for (int i = 0; i < 2; i++)
        {
            // (the lower of two in the air comes down as far as a run's is)
            Foot&       f     = st->foot[i];
            const Foot& other = st->foot[1 - i];
            const float high  = za::max(pose[i].rise, 0.f) + f.lift;
            const bool  lower = !floating && other.aloft > 0.f && high <= pose[1 - i].rise + other.lift;
            if (st->look.why[i] == agfeet::Why::Pose)
            {
                f.down += ((lower ? za::max(high - flightHigh, 0.f) : za::min(pose[i].rise, 0.f)) - f.down) * (1.f - keep);
            }
            else
            {
                // (down from where it was, whatever its pose does meanwhile)
                const float rest = za::min(pose[i].rise, 0.f);
                f.down           = pose[i].rise - (rest + (f.high - rest) * keep);
            }
            f.high = pose[i].rise - f.down;
        }
        // The foot most out of its place steps, the other down (or, far out of it, about to come down); the one that
        // stepped last only with the other in place.
        const float under = za::max(st->foot[0].step, st->foot[1].step);
        if (!floating && (under < 0.f || under > landAt) && !aloft[0] && !aloft[1])
        {
            // (a moving body's steps follow each other: begun as early as the other's step takes)
            const float rest = st->still > settleAfter ? settleFrom : za::max(past - speed * stepTime, settleFrom);
            float       bad[2];
            for (int i = 0; i < 2; i++)
            {
                const Foot& f = st->foot[i];
                bad[i]        = za::max(glm::distance(f.at, want[i]) / (scale * rest),
                                        za::fabs(wrap(f.yaw - wantYaw[i])) / turnOff);
                bad[i]        = dragged[i] || (ends[i] && runs > 0.f) ? za::max(bad[i], hurry + 0.1f) : bad[i];
            }
            const int next = 1 - st->lastStep;
            const int foot = bad[next] > 1.f ? next : 1 - next;
            if (st->foot[foot].step < 0.f && bad[foot] > (under < 0.f ? 1.f : hurry))
            {
                begin(*st, foot);
            }
        }
    }
    st->frame = host_framecount;
    st->drawn.mark();
    st->at      = at.origin;
    st->yaw     = at.yaw;
    out.legs.on = 1.f;
    for (int i = 0; i < 2; i++)
    {
        Foot&           f     = st->foot[i];
        const glm::vec2 local = body.back(f.at - origin) / scale;
        const glm::vec3 way   = pose[i].toe - pose[i].ankle;
        const Turn      by{wrap(f.yaw - wantYaw[i])};
        const glm::vec2 turn = by(flatOf(way));
        const glm::vec2 back = by(flatOf(pose[i].ankle - pose[i].sole)); // (its ankle from its sole)
        glm::vec3       flat{local.x + back.x, local.y + back.y, pose[i].ankle.z - f.down + f.lift};
        const float under = za::min(tooHigh(pose[i], flat),
                                    za::max(f.high + f.lift - (st->look.why[i] == agfeet::Why::Pose ? flightHigh : 0.f), 0.f));
        flat.z -= under;
        glm::vec3  ankle = flat, drawn{0.f};
        const bool in    = withinReach(pose[i], ankle);
        f.heel           = ankle.z - flat.z;
        if (in)
        {
            st->look.why[i] = st->look.why[i] == Why::Held ? Why::Dragged : st->look.why[i];
            drawn           = glm::vec3{ankle.x - flat.x, ankle.y - flat.y, 0.f};
            f.at            = origin + body(flatOf(ankle) - back) * scale;
        }
        out.up[i]         = za::clamp(f.lift / clearRun, 0.f, 1.f);
        out.legs.hip[i]   = pose[i].hip;
        out.legs.knee[i]  = kneeFor(pose[i], ankle);
        out.legs.ankle[i] = ankle;
        out.legs.toe[i]   = flat + drawn + glm::vec3{turn.x, turn.y, way.z}; // (on the floor, its heel up or not)
        out.sole[i]       = glm::vec3{local.x + drawn.x, local.y + drawn.y, pose[i].sole.z - f.down + f.lift - under};
    }
    st->own.solves++;
    st->own.spent += Sys_DoubleTime() - t0;
    return true;
}

void agfeet::claim(int ent)
{
    if (vr_agrunt_feet_step.value > 0.f)
    {
        if (Stand* st = standMade(ent))
        {
            st->claimed = host_framecount;
        }
    }
}

bool agfeet::saveState(int ent, unsigned char* out)
{
    static_assert(sizeof(Stand) <= stateBytes, "the check's room for it");
    const Stand* st = standOf(ent);
    if (!st)
    {
        return false;
    }
    Stand copy     = *st;
    copy.own.spent = 0.0; // (a time: never the same twice)
    ZA_MEMCPY(out, static_cast<const void*>(&copy), sizeof(copy));
    return true;
}

void agfeet::loadState(int ent, const unsigned char* in)
{
    if (Stand* st = standOf(ent))
    {
        ZA_MEMCPY(static_cast<void*>(st), in, sizeof(*st));
    }
}

void agfeet::count(int ent)
{
    if (Stand* st = standOf(ent))
    {
        numbers.solves += st->own.solves;
        numbers.steps += st->own.steps;
        numbers.spent += st->own.spent;
        st->own = Numbers{};
    }
}

void agfeet::drawnAt(int ent, const glm::vec3 (&sole)[2], const Place& at)
{
    Stand* st = standOf(ent);
    if (!st)
    {
        return;
    }
    for (int i = 0; i < 2; i++)
    {
        const glm::vec2 is  = glm::vec2{at.origin.x, at.origin.y} + Turn{at.yaw}(flatOf(sole[i])) * at.scale;
        const glm::vec2 off = is - st->foot[i].at;
        const float     len = glm::length(off) / at.scale;
        st->look.missed[i]  = len;
        st->foot[i].gap     = off;
        st->look.why[i]     = st->look.why[i] == Why::Held && len > 0.3f ? Why::Missed : st->look.why[i];
        if (len > dragFrom)
        {
            st->foot[i].at += off * ((len - dragFrom) / len);
            st->foot[i].gap = off * (dragFrom / len);
        }
    }
}

namespace qvr::agfeet
{
bool lookOfImpl(int ent, Look& out)
{
    for (const Stand& s : stands.get().all)
    {
        if (s.ent == ent && ent > 0)
        {
            out = s.look;
            return true;
        }
    }
    return false;
}
} // namespace qvr::agfeet

// vr_agfeet_info: the armed humanoids' feet solved, their steps, what a solve costs.
static void info_f()
{
    const Numbers& n = numbers;
    Con_Printf("agfeet: %d solves, %d steps, %.2f us each\n", n.solves, n.steps, n.solves ? 1e6 * n.spent / n.solves : 0.0);
}

void agfeet::registerCommands()
{
    Cmd_AddCommand("vr_agfeet_info", info_f);
}
