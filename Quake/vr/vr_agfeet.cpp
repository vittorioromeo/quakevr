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
constexpr float heelMost = 5.f; // a heel comes up at most this far, its toes down, for a leg too short for its foot's place
constexpr float turnOff  = 20.f;                 // degrees its body turns on a planted foot before it steps
constexpr float stepSlow = 0.28f;                // a step's time, the body still or slow,
constexpr float stepFast = 0.13f;                // ... at its fastest
constexpr float stepWay  = 9.f;                  // units the body goes in a step's time, between the two
constexpr float liftLow = 2.6f, liftHigh = 4.5f; // how high a step goes: a short one, one of 12 units or more
constexpr float upBy   = 0.24f,
                goFrom = 0.2f; // shares of a step: its foot is up by the first and goes on from the second (down alike)
constexpr float dragFrom = 2.5f; // a foot drawn this far from its place (its joints' limits) is dragged along
constexpr float missMost = 2.f;  // ... this far off it, it is as one at its leg's end: it steps at once
constexpr float leadMost = 8.f;  // a step lands at most this far ahead of its pose's place,
constexpr float reachLeast = 6.f; // ... within its leg's reach (this far from under its hip at least, its heel up if it must),
constexpr float apart     = 4.5f;  // ... and this far to its own side of the other foot: they never cross
constexpr float hurry     = 2.f;   // a foot this many times past its step's begin doesn't wait for the other
constexpr float landAt    = 0.65f; // ... its place settled at this share of the step
constexpr float leadTurn  = 18.f;  // ... and turned on by this many degrees
constexpr float clearBy   = 1.f;   // a foot its pose lifts goes this much higher yet
constexpr float backFor   = 0.06f; // a lifted foot goes back to its pose's place over this
constexpr float speedEase = 0.07f; // the body's speed, smoothed
constexpr float fallSpeed = 90.f;  // units/s up or down: thrown, falling: no floor to stand on
constexpr float jump      = 48.f;  // units in a frame: put elsewhere
constexpr float stale     = 0.25f; // not drawn for this long: afresh
constexpr float settleFrom = 1.5f, settleAfter = 0.5f; // still for so long, a foot this far off steps back into its stance

struct Foot
{
    glm::vec2 at{0.f};    // its middle (between ankle and toes) in the world as drawn
    float     yaw{0.f};   // its way in the world (degrees)
    glm::vec2 want{0.f};  // its pose's place then
    float     step{-1.f}; // a step's share done (-1: none)
    glm::vec2 from{0.f}, to{0.f};
    float     fromYaw{0.f}, lift{0.f};
    glm::vec2 gap{0.f};  // from its place to where its joints let it be drawn (drawnAt)
    float     down{0.f}; // how far under its pose it is, to the floor: a stance's own frames hold one up
};

constexpr int   speeds = 7; // vr_agfeet_info: a firing body's speeds, up to each of these and over the last
constexpr float speedTo[speeds - 1] = {5.f, 15.f, 25.f, 35.f, 50.f, 80.f};

struct Numbers
{
    int    solves{0}, steps{0}, landed{0};
    double spent{0.0};
    float  at[speeds]{};           // s its body stood in its stance at each speed
    float  went{0.f}, turned{0.f}; // units, degrees its body went and turned meanwhile
    float  far{0.f}, took{0.f};    // units and s of the steps landed
};
struct AllNumbers
{
    Numbers kind[7]; // (by armedRigs' rows)
};
mem::ClientMetrics<AllNumbers> numbers;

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

// How far from under its hip a leg's ankle reaches with its foot flat on the floor.
[[nodiscard]] float reachOnFloor(const agfeet::Leg& leg)
{
    const float most = leg.thigh + leg.shin;
    const float down = za::min(leg.hip.z - (leg.ankle.z - za::max(leg.rise, 0.f)), most);
    return za::sqrt(most * most - down * down);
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

bool agfeet::plant(int ent, const Leg (&pose)[2], const Place& at, bool loose, float stands, Target& out)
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
        st->turn = st->still = 0.f;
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
        const float speed    = za::max(glm::length(vel[0]), glm::length(vel[1])) / scale;
        st->still            = speed < 4.f ? st->still + dt : 0.f;
        const bool  floating = loose || za::fabs(st->vel.z) > fallSpeed;
        const float goes     = glm::length(flatOf(st->vel)) / scale;
        int         fast     = 0;
        while (fast < speeds - 1 && goes >= speedTo[fast])
        {
            fast++;
        }
        st->own.at[fast] += dt;
        st->own.went += goes * dt;
        st->own.turned += za::fabs(st->turn) * dt;
        const float     stepTime = za::clamp(stepWay / za::max(speed, 1.f), stepFast, stepSlow);
        const float     keep     = za::exp(-dt / backFor);
        const glm::vec2 left     = body({0.f, 1.f});
        bool            dragged[2]{}; // (its leg at its end: it steps at once)
        for (int i = 0; i < 2; i++)
        {
            Foot& f         = st->foot[i];
            dragged[i]      = st->look.why[i] == agfeet::Why::Dragged || st->look.missed[i] > missMost;
            st->look.why[i] = agfeet::Why::Held;
            if (floating || pose[i].rise > riseOff)
            {
                st->look.why[i] = agfeet::Why::Pose;
                // (up first, then to its pose's place: it stood elsewhere)
                const float up = floating ? 1.f : za::clamp(2.f * f.lift / clearBy - 0.6f, 0.f, 1.f);
                f.at += (want[i] - f.at) * ((1.f - keep) * up);
                f.yaw  = wrap(f.yaw + wrap(wantYaw[i] - f.yaw) * ((1.f - keep) * up));
                f.step = -1.f;
                f.lift += (floating ? -f.lift : clearBy - f.lift) * (1.f - keep); // (clear of the floor as it goes)
                continue;
            }
            if (f.step >= 0.f)
            {
                st->look.why[i] = agfeet::Why::Step;
                // (to where its pose's place will be half a step after it lands)
                f.step            = za::min(f.step + dt / stepTime, 1.f);
                const float ahead = stepTime * (1.5f - f.step);
                glm::vec2   lead  = vel[i] * ahead;
                const float most  = (leadMost * scale) + glm::length(vel[i]) * stepTime * (1.f - f.step);
                const float len   = glm::length(lead);
                lead              = len > most ? lead * (most / len) : lead;
                if (f.step < landAt) // (it comes down where it was going)
                {
                    const glm::vec2 heel = body(flatOf(pose[i].ankle - pose[i].sole)) * scale;
                    const glm::vec2 hip = origin + body(flatOf(pose[i].hip)) * scale + vel[i] * (stepTime * (1.f - f.step));
                    const glm::vec2 off   = want[i] + lead + heel - hip;
                    const float     reach = za::max(reachOnFloor(pose[i]), reachLeast) * scale;
                    const glm::vec2 side  = i == 1 ? left : -left;
                    f.to = want[i] + lead + off * (za::min(reach / za::max(glm::length(off), 0.01f), 1.f) - 1.f);
                    f.to += side * za::max(apart * scale - glm::dot(f.to - st->foot[1 - i].at, side), 0.f);
                }
                const float s = smooth((f.step - goFrom) / (1.f - 2.f * goFrom)); // (up first, down last)
                f.at          = f.from + (f.to - f.from) * s;
                f.yaw         = wrap(
                    f.fromYaw + wrap(wantYaw[i] + za::clamp(st->turn * ahead, -leadTurn, leadTurn) - f.fromYaw) * s);
                const float far = za::min(glm::distance(f.from, f.to) / (12.f * scale), 1.f);
                f.lift          = (liftLow + (liftHigh - liftLow) * far) * smooth(za::min(f.step, 1.f - f.step) / upBy);
                if (f.step >= 1.f)
                {
                    st->own.landed++;
                    st->own.far += glm::distance(f.from, f.at) / scale;
                    st->own.took += stepTime;
                    f.step = -1.f;
                    f.lift = 0.f;
                    f.at += f.gap; // (it stands where it is drawn: no creeping on to a place it cannot reach)
                }
                continue;
            }
            f.lift *= keep;
        }
        for (int i = 0; i < 2; i++)
        {
            const float to = st->look.why[i] == agfeet::Why::Pose ? 0.f : za::max(pose[i].rise, 0.f);
            st->foot[i].down += (to - st->foot[i].down) * (1.f - keep);
        }
        // The foot most out of its place steps, the other down (or, far out of it, about to come down); the one that
        // stepped last only with the other in place.
        const float under = za::max(st->foot[0].step, st->foot[1].step);
        if (!floating && (under < 0.f || under > landAt) && pose[0].rise <= riseOff && pose[1].rise <= riseOff)
        {
            // (a moving body's steps follow each other: begun as early as the other's step takes)
            const float rest = st->still > settleAfter ? settleFrom : za::max(past - speed * stepTime, settleFrom);
            // (put down crossed, as a run's frames have them: one steps at once)
            const bool crossed = glm::dot(st->foot[1].at - st->foot[0].at, left) < 0.f;
            float      bad[2];
            for (int i = 0; i < 2; i++)
            {
                const Foot& f = st->foot[i];
                bad[i]        = za::max(glm::distance(f.at, want[i]) / (scale * rest),
                                        za::fabs(wrap(f.yaw - wantYaw[i])) / turnOff);
                bad[i]        = dragged[i] ? za::max(bad[i], hurry + 0.1f) : bad[i];
                bad[i]        = crossed ? za::max(bad[i], 1.1f) : bad[i];
            }
            const int next = 1 - st->lastStep;
            const int foot = bad[next] > 1.f ? next : 1 - next;
            Foot&     f    = st->foot[foot];
            if (f.step < 0.f && bad[foot] > (under < 0.f ? 1.f : hurry))
            {
                f.step = 0.f;
                f.from = f.to = f.at;
                f.fromYaw     = f.yaw;
                st->lastStep  = foot;
                st->own.steps++;
            }
        }
    }
    st->frame = host_framecount;
    st->drawn.mark();
    st->at      = at.origin;
    st->yaw     = at.yaw;
    out.legs.on = 1.f;
    out.on      = stands;
    for (int i = 0; i < 2; i++)
    {
        Foot&           f     = st->foot[i];
        const glm::vec2 local = body.back(f.at - origin) / scale;
        const glm::vec3 way   = pose[i].toe - pose[i].ankle;
        const Turn      by{wrap(f.yaw - wantYaw[i])};
        const glm::vec2 turn = by(flatOf(way));
        const glm::vec2 back = by(flatOf(pose[i].ankle - pose[i].sole)); // (its ankle from its sole)
        const glm::vec3 flat{local.x + back.x, local.y + back.y, pose[i].ankle.z - f.down + f.lift};
        glm::vec3       ankle = flat, drawn{0.f};
        if (withinReach(pose[i], ankle))
        {
            st->look.why[i] = st->look.why[i] == Why::Held ? Why::Dragged : st->look.why[i];
            drawn           = glm::vec3{ankle.x - flat.x, ankle.y - flat.y, 0.f};
            f.at            = origin + body(flatOf(ankle) - back) * scale;
        }
        out.legs.hip[i]   = pose[i].hip;
        out.legs.knee[i]  = kneeFor(pose[i], ankle);
        out.legs.ankle[i] = ankle;
        out.legs.toe[i]   = flat + drawn + glm::vec3{turn.x, turn.y, way.z}; // (on the floor, its heel up or not)
        out.sole[i]       = glm::vec3{local.x + drawn.x, local.y + drawn.y, pose[i].sole.z - f.down + f.lift};
    }
    st->own.solves++;
    st->own.spent += Sys_DoubleTime() - t0;
    return true;
}

void agfeet::letGo(int ent)
{
    if (Stand* st = standOf(ent))
    {
        st->frame = -1;
        st->look  = Look{};
    }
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

void agfeet::count(int ent, int row)
{
    if (Stand* st = standOf(ent))
    {
        Numbers&       n = numbers.kind[row];
        const Numbers& m = st->own;
        n.solves += m.solves;
        n.steps += m.steps;
        n.landed += m.landed;
        n.spent += m.spent;
        n.went += m.went;
        n.turned += m.turned;
        n.far += m.far;
        n.took += m.took;
        for (int i = 0; i < speeds; i++)
        {
            n.at[i] += m.at[i];
        }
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

// vr_agfeet_info: the armed humanoids' feet solved, their steps, what a solve costs; a line a kind: how fast its body
// goes in its stance, its steps.
static void info_f()
{
    constexpr const char* names[] = {"grunt", "enforcer", "knight", "death knight", "Death Guard", "crossbow knight", "ogre"};
    int    solves = 0, steps = 0;
    double spent = 0.0;
    for (const Numbers& n : numbers.kind)
    {
        solves += n.solves;
        steps += n.steps;
        spent += n.spent;
    }
    Con_Printf("agfeet: %d solves, %d steps, %.2f us each\n", solves, steps, solves ? 1e6 * spent / solves : 0.0);
    for (int i = 0; i < 7; i++)
    {
        const Numbers& n    = numbers.kind[i];
        float          time = 0.f;
        for (const float at : n.at)
        {
            time += at;
        }
        if (time <= 0.f)
        {
            continue;
        }
        Con_Printf("agfeet: %s, %.1f s in its stance: %.0f units/s, %.0f degrees/s; share of it at under",
                   names[i],
                   time,
                   n.went / time,
                   n.turned / time);
        for (int s = 0; s < speeds; s++)
        {
            Con_Printf(s < speeds - 1 ? " %.0f: %.0f%%," : " more: %.0f%%",
                       s < speeds - 1 ? speedTo[s] : 100.f * n.at[s] / time,
                       100.f * n.at[s] / time);
        }
        const float landed = static_cast<float>(za::max(n.landed, 1));
        Con_Printf("; %.2f steps/s, %.1f units and %.2f s each\n",
                   static_cast<float>(n.steps) / time,
                   n.far / landed,
                   n.took / landed);
    }
}

void agfeet::registerCommands()
{
    Cmd_AddCommand("vr_agfeet_info", info_f);
}
