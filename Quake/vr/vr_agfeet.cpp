// vr_agfeet.cpp -- the armed humanoids' feet kept on the floor (vr_agfeet.hpp; archive/ROUND29.md "agpose").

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
// A step takes a grunt vr_agrunt_feet_step, a bigger one longer (by its leg), and for `standsFor` s its body goes on
// over the foot it lands on: half of that ahead of its hip, the rest behind, as far as its leg reaches.
constexpr float standsFor = 0.7f;
constexpr float wayMost   = 8.2f;                 // ... this far ahead of a grunt's hip at most
constexpr float heelUsed  = 3.5f;                 // ... its heel this far up behind
constexpr float legOf     = 20.2f;                // the grunt's leg
constexpr float leastWay  = 5.f;                  // it lands this far ahead of its hip at least, its body on its way,
constexpr float leastPast = 9.f;                  // ... and stands until this far behind it
constexpr float reachUsed = 0.98f;                // of a leg's length: never at full stretch
constexpr float wideFrom = 26.f, wideCut = 0.27f; // a grunt's feet further apart than this: that much less of the rest
constexpr float fastest  = 0.2f;                  // s a step takes at least
constexpr float goesFrom = 8.f, goesBy = 22.f;    // units/s: from its stance's own places to under its hips
constexpr float turnMost = 38.f;                  // degrees its body turns on a planted foot before it steps,
constexpr float turnLead = 26.f;                  // ... which lands turned on as far as this
constexpr float gapLeast = 1.f; // units its feet may come together from side to side as it turns on them
constexpr float liftLow = 3.4f, liftHigh = 4.4f; // how high a grunt's step goes: a short one, one of 24 units or more
constexpr float upBy   = 0.22f,
                goFrom = 0.2f; // shares of a step: its foot is up by the first and goes on from the second (down alike)
constexpr float dragFrom   = 2.5f; // a foot drawn this far from its place (its joints' limits) is dragged along
constexpr float missMost   = 2.f;  // ... this far off it, it is as one at its leg's end: it steps at once
constexpr float reachLeast = 6.f;  // units from under its hip a step may land at least, its heel up if it must,
constexpr float apart      = 4.5f; // ... and this far to its own side of the other foot: they never cross

constexpr float hurry     = 0.6f;  // of a step's time, when it makes haste
constexpr float late      = 0.12f; // s a foot past its time doesn't wait for the other to come down any more
constexpr float landAt    = 0.65f; // ... its place settled at this share of the step
constexpr float clearBy   = 1.f;   // a foot its pose lifts goes this much higher yet
constexpr float backFor   = 0.06f; // a lifted foot goes back to its pose's place over this
constexpr float speedEase = 0.2f;  // the body's speed and its turn, smoothed (its thinking moves it by fits),
constexpr float knowsFrom = 0.1f;  // s it is watched before it steps: which way it goes
constexpr float fallEase  = 0.07f; // ... up and down
constexpr float fallSpeed = 90.f;  // units/s up or down: thrown, falling: no floor to stand on
constexpr float jump      = 48.f;  // units in a frame: put elsewhere
constexpr float stale     = 0.25f; // not drawn for this long: afresh
constexpr float settleFrom = 4.f, settleAfter = 0.6f; // still for so long, a foot this far off steps back into its stance

struct Foot
{
    glm::vec2 at{0.f};    // its middle (between ankle and toes) in the world as drawn
    float     yaw{0.f};   // its way in the world (degrees)
    glm::vec2 want{0.f};  // its pose's place then
    float     step{-1.f}; // a step's share done (-1: none)
    float     took{0.f};  // ... s it takes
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
    float        known{0.f};  // s it has been watched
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

// Where a foot stands, or comes down.
[[nodiscard]] glm::vec2 standsAt(const Foot& f)
{
    return f.step < 0.f ? f.at : f.to;
}

// How far from under its hip a leg's ankle reaches, its foot flat on the floor or its heel `up`.
[[nodiscard]] float reachOnFloor(const agfeet::Leg& leg, float up)
{
    const float most = (leg.thigh + leg.shin) * reachUsed;
    const float down = za::min(leg.hip.z - (leg.ankle.z - za::max(leg.rise, 0.f)) - up, most);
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
    const float takes = vr_agrunt_feet_step.value;
    Stand*      st    = takes > 0.f ? standOf(ent) : nullptr;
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
        st->turn = st->still = st->known = 0.f;
    }
    else if (dt > 0.f)
    {
        st->known += dt;
        const float     k    = za::max(1.f - za::exp(-dt / speedEase), za::min(dt / st->known, 1.f));
        const glm::vec3 went = (at.origin - st->at) / dt;
        // Don't finish a sidestep in the old direction when the body has already reversed.
        const float follow = glm::dot(flatOf(went), flatOf(st->vel)) < 0.f ? za::max(k, 1.f - za::exp(-dt / backFor)) : k;
        st->vel += glm::vec3{(went.x - st->vel.x) * follow,
                             (went.y - st->vel.y) * follow,
                             (went.z - st->vel.z) * (1.f - za::exp(-dt / fallEase))};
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
        const float size = (pose[0].thigh + pose[0].shin) / legOf;
        // Each foot's stride: the middle of it, under its hip for a body on its way and its stance's own place for one
        // that only turns (its ankle's, from the origin, unturned), and how far it goes ahead of that and past it.
        const float     moves    = smooth((goes - goesFrom) / goesBy);
        const glm::vec2 way      = goes > 1.f ? flatOf(st->vel) / (goes * scale) : glm::vec2{0.f};
        const glm::vec2 wayLocal = body.back(way);
        glm::vec2       mid[2];
        float           ahead[2], behind[2], swing[2], due[2];
        const glm::vec2 left = body({0.f, 1.f});
        for (int i = 0; i < 2; i++)
        {
            const glm::vec2 hip   = flatOf(pose[i].hip);
            const glm::vec2 off   = flatOf(pose[i].ankle) - hip;
            const float     along = glm::dot(off, wayLocal);
            const glm::vec2 side  = off - wayLocal * along;
            const float     flat = reachOnFloor(pose[i], 0.f), raised = reachOnFloor(pose[i], heelUsed);
            const float     wide = za::min(glm::length(side), 0.7f * flat);
            mid[i]               = flatOf(pose[i].sole) -
                                   (wayLocal * along + side * (1.f - wide / za::max(glm::length(side), 0.01f))) * moves;
            ahead[i]             = za::min(za::max(goes * standsFor * 0.5f, leastWay), wayMost * size);
            ahead[i]  = za::min(ahead[i], za::max(za::sqrt(za::max(flat * flat - wide * wide, 0.f)), reachLeast));
            behind[i] = za::min(za::max(za::min(goes * standsFor, 2.f * wayMost * size) - ahead[i], leastPast),
                                za::max(za::sqrt(za::max(raised * raised - wide * wide, 0.f)), reachLeast));
            swing[i] = za::max(za::min(takes * za::sqrt(size), 0.95f * (ahead[i] + behind[i]) / za::max(goes, 1.f)), fastest);
        }
        const float keep = za::exp(-dt / backFor);
        bool        dragged[2]{}; // (its leg at its end: it steps at once)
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
                f.took          = za::min(f.took, swing[i]);

                f.step           = za::min(f.step + dt / f.took, 1.f);
                const float rest = f.took * (1.f - f.step); // s until it lands
                const float on   = st->turn * rest + za::clamp(st->turn * standsFor * 0.5f, -turnLead, turnLead);
                if (f.step < landAt) // (it comes down where it was going: ahead of the middle its stride has by then)
                {
                    const Turn      then{at.yaw + on};
                    const glm::vec2 there = origin + flatOf(st->vel) * rest;

                    f.to = there + then(mid[i]) * scale + way * (ahead[i] * scale * za::min(goes / goesFrom, 1.f));
                    // (not quite as wide as its legs reach: a very little less, the author, 2026-12-25)
                    const glm::vec2 spread = f.to - standsAt(st->foot[1 - i]);
                    const float     wide   = za::max(glm::length(spread), 0.01f);
                    f.to -= spread * (za::max(wide - wideFrom * size * scale, 0.f) * wideCut / wide);
                    // (to its own side of the other foot as it lands and as its body has turned on over it)
                    for (const float turned : {on, st->turn * rest})
                    {
                        const glm::vec2 side = Turn{at.yaw + turned}({0.f, i == 1 ? 1.f : -1.f});
                        f.to += side * za::max(apart * scale - glm::dot(f.to - standsAt(st->foot[1 - i]), side), 0.f);
                    }
                }
                const float s   = smooth((f.step - goFrom) / (1.f - 2.f * goFrom)); // (up first, down last)
                f.at            = f.from + (f.to - f.from) * s;
                f.yaw           = wrap(f.fromYaw + wrap(wantYaw[i] + on - f.fromYaw) * s);
                const float far = za::min(glm::distance(f.from, f.to) / (24.f * scale), 1.f);
                f.lift          = za::sqrt(za::max(size, 1.f)) * (liftLow + (liftHigh - liftLow) * far) *
                                  smooth(za::min(f.step, 1.f - f.step) / upBy);
                if (f.step >= 1.f)
                {
                    st->own.landed++;
                    st->own.far += glm::distance(f.from, f.at) / scale;
                    st->own.took += f.took;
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
        // Which foot steps: the one whose time comes first (s until its body has gone past it or turned on it as far as
        // it may), and early enough that the other can follow when its own comes: one of them always stands.
        const float under = za::max(st->foot[0].step, st->foot[1].step);
        if (!floating && (under < 0.f || under > landAt) && pose[0].rise <= riseOff && pose[1].rise <= riseOff)
        {
            constexpr float never   = 1e6f;
            const glm::vec2 apartBy = st->foot[1].at - st->foot[0].at;
            // (as it stands now or turned on for a step more; put down crossed, as a run's frames have them: at once)
            const float turned = za::fabs(st->turn) > 10.f ? st->turn * swing[0] : 0.f;
            const float gap = za::min(glm::dot(apartBy, left), glm::dot(apartBy, Turn{at.yaw + turned}({0.f, 1.f}))) / scale;
            float off[2];
            for (int i = 0; i < 2; i++)
            {
                const Foot&     f     = st->foot[i];
                const glm::vec2 from  = (f.at - (origin + body(mid[i]) * scale)) / scale;
                const float     askew = wrap(f.yaw - wantYaw[i]);
                off[i]                = glm::length(from) + za::fabs(askew) * 0.2f;
                due[i]                = goes > leastWay ? (glm::dot(from, way) + behind[i]) / goes : never;
                // (its leg at its end whatever way its body goes)
                const glm::vec2 leg = (f.at - origin) / scale +
                                      body(flatOf(pose[i].ankle - pose[i].sole) - flatOf(pose[i].hip));
                due[i]              = glm::length(leg) > reachOnFloor(pose[i], heelUsed) + 1.f ? 0.f : due[i];
                if (za::fabs(st->turn) > 10.f || za::fabs(askew) > turnMost)
                {
                    due[i] = za::min(due[i],
                                     (turnMost + askew * (st->turn > 0.f ? 1.f : -1.f)) / za::max(za::fabs(st->turn), 1.f));
                }
                due[i] = dragged[i] ? -late : due[i];
                due[i] = st->still > settleAfter && off[i] > settleFrom ? za::min(due[i], 0.f) : due[i];
            }
            // (a body going sideways: its leading foot opens before the other closes up to it, which has no room else)
            const float sideways = glm::dot(way, left);
            const bool  sidles   = goes > leastWay && za::fabs(sideways) > 0.5f;
            const int   lead = sidles ? (sideways > 0.f ? 1 : 0) : (off[1] > off[0] ? 1 : 0), trail = 1 - lead;
            if (gap < gapLeast)
            {
                due[lead] = za::min(due[lead], 0.f);
            }
            const float room = za::fabs(glm::dot(standsAt(st->foot[lead]) - standsAt(st->foot[trail]), left)) / scale - apart;
            if (sidles && room < 0.9f * (ahead[trail] + behind[trail]))
            {
                if (due[trail] - swing[lead] < due[lead])
                {
                    due[lead] = due[trail] - swing[lead];
                }
                due[trail] = za::max(due[trail], due[lead] + swing[lead]);
            }
            const int  foot   = due[0] < due[1] || (due[0] == due[1] && st->lastStep == 1) ? 0 : 1;
            const int  other  = 1 - foot;
            Foot&      f      = st->foot[foot];
            const bool begins = under < 0.f ? due[foot] <= 0.f || due[other] < swing[foot] : due[foot] <= -late;
            // (crossed as they stand, or both at their legs' ends: it makes haste)
            const bool crossed = glm::dot(apartBy, left) < 0.f;
            if (f.step < 0.f && begins && (st->known > knowsFrom || crossed))
            {
                f.step = 0.f;
                f.took = swing[foot] * (crossed || gap < 0.f || due[other] < 0.05f ? hurry : 1.f);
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
