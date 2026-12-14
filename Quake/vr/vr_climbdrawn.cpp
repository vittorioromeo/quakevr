// vr_climbdrawn.cpp -- see vr_climbdrawn.hpp.

#include "vr_climbdrawn.hpp"

#include "q_defs.h"
#include "q_types.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "client.h"

#include "vr_api_host.h"
#include "vr_avatar.hpp"
#include "vr_climb.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_modelcollide.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_timescale.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "cvars/vr_cvars_climb.hpp"

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::climbdrawn
{
namespace
{

constexpr float probe = 32.f;  // units: how far a way out of the level is looked for (the depth's most)
constexpr float after = 0.75f; // seconds an episode is still measured after the last hold let go (the hand easing back)
constexpr float backNear   = 1.f; // units: the drawn hand this near its place from the controller is back
constexpr int   landFrames = 5;   // frames of a hold counted as its landing

struct Hand
{
    float     fist{0.f}, gun{0.f}, arm{0.f}; // the deepest in the level this episode (units)
    float     landing{0.f}; // the deepest of the three in a hold's first landFrames frames (what it came down into)
    int       landed{0};    // frames of this hold so far
    float     step{0.f};    // the drawn hand's largest step in a frame against its controller (units)
    float     back{-1.f};   // seconds after the hold let go that it was back at its controller's place
    bool      held{false};  // it held a ledge this episode
    bool      armed{false}; // with a weapon drawn in it
    double    letGo{-1.0};
    glm::vec3 rest{0.f}; // the drawn hand from its controller before the episode (its own place)
    glm::vec3 last{0.f};
    bool      lastValid{false};
};
struct Watch
{
    bool                  on{false};
    double                until{0.0};
    Hand                  hand[2];
    glm::vec3             idle[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    za::Vector<glm::vec4> surface;
    za::Vector<glm::vec3> points;
};
Watch watch; // seat-shared: a debug log of one seat at a time (vr_climb_debug_drawn)

[[nodiscard]] bool solid(const glm::vec3& p)
{
    const trace_t tr = worldtrace::world(p, p + glm::vec3{0.f, 0.f, 0.01f});
    return tr.startsolid || tr.allsolid;
}

// How deep `p` is in the level: the least way out of it, straight up or level along an axis (0: not in it; `probe` at
// most). (A hand in a ledge is under its top or behind its face: one of the five.)
[[nodiscard]] float depth(const glm::vec3& p)
{
    if (!solid(p))
    {
        return 0.f;
    }
    constexpr glm::vec3 ways[] = {{0.f, 0.f, 1.f}, {1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}};
    float best = probe;
    for (const glm::vec3& way : ways)
    {
        const glm::vec3 from = p + way * probe;
        if (const trace_t tr = worldtrace::world(from, p); !tr.startsolid && !tr.allsolid && tr.fraction < 1.f)
        {
            best = za::min(best, (1.f - tr.fraction) * probe);
        }
    }
    return best;
}

void measure(int h, Hand& out, double now)
{
    const hands::State& s = hands::current();
    glm::vec3           pos{0.f}, rot{0.f};
    if (!view::drawnHandPose(h, pos, rot))
    {
        out.lastValid = false;
        return;
    }
    if (view::drawnHandSurface(h, watch.surface, nullptr))
    {
        for (const glm::vec4& v : watch.surface)
        {
            out.fist = za::max(out.fist, depth(glm::vec3{v}));
        }
    }
    glm::vec3 from{0.f};
    // (a weapon in it, by the stats: an empty hand's "weapon" is its own model)
    if (cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2] != 0 &&
        modelcollide::drawnWeaponPoints(h, watch.points, from))
    {
        out.armed = true;
        for (const glm::vec3& p : watch.points)
        {
            out.gun = za::max(out.gun, depth(p));
        }
    }
    if (avatar::Skeleton sk; avatar::skeleton(sk))
    {
        for (int i = 0; i <= 5; i++) // (the forearm's axis, the elbow to the wrist)
        {
            out.arm = za::max(out.arm, depth(glm::mix(sk.elbow[h], sk.wrist[h], static_cast<float>(i) / 5.f)));
        }
    }
    const glm::vec3 off = pos - s.pos[h];
    if (out.lastValid)
    {
        out.step = za::max(out.step, glm::distance(off, out.last));
    }
    out.last      = off;
    out.lastValid = true;
    if (climb::holding(h))
    {
        out.held  = true;
        out.letGo = -1.0;
        out.back  = -1.f;
    }
    else if (out.held)
    {
        if (out.letGo < 0.0)
        {
            out.letGo = now;
        }
        if (out.back < 0.f && glm::distance(off, out.rest) < backNear)
        {
            out.back = static_cast<float>(now - out.letGo);
        }
    }
}

} // namespace

void frame()
{
    if (vr_climb_debug_drawn.value == 0.f || cls.state != ca_connected || !cls.signon)
    {
        watch.on = false;
        return;
    }
    const double now  = vr_gametime;
    const bool   busy = climb::holding(HAND_OFF) || climb::holding(HAND_MAIN) || climb::mantling();
    if (!watch.on)
    {
        // (each hand's own place from its controller while nothing holds: what "back" means)
        for (int h = 0; h < 2; h++)
        {
            if (glm::vec3 pos{0.f}, rot{0.f}; !busy && view::drawnHandPose(h, pos, rot))
            {
                watch.idle[h] = pos - hands::current().pos[h];
            }
        }
        if (!busy)
        {
            return;
        }
        watch.on = true;
        for (int h = 0; h < 2; h++)
        {
            watch.hand[h]      = Hand{};
            watch.hand[h].rest = watch.idle[h];
        }
    }
    if (busy)
    {
        watch.until = now + after;
    }
    const float cm = 100.f / units::metresToUnits();
    for (int h = 0; h < 2; h++)
    {
        Hand&       d    = watch.hand[h];
        const float fist = d.fist, gun = d.gun, arm = d.arm;
        d.fist = d.gun = d.arm = 0.f;
        measure(h, d, now);
        if ((vr_climb_debug_drawn.value == 2.f || vr_climb_debug_drawn.value == 4.f) &&
            (d.held || d.fist > 0.f || d.gun > 0.f || d.arm > 0.f))
        {
            Con_Printf("climbdrawnframe: %s %s%s fist %.1f gun %.1f arm %.1f cm, from its controller %.1f %.1f %.1f\n",
                       h == HAND_MAIN ? "main" : "off",
                       climb::holding(h) ? "holds" : "free",
                       climb::mantling() ? " mantling" : "",
                       d.fist * cm,
                       d.gun * cm,
                       d.arm * cm,
                       d.last.x,
                       d.last.y,
                       d.last.z);
        }
        // (A hold's first frames apart: the hand, slammed down, as it took hold -- on its way out of what it came into.)
        if (!climb::holding(h))
        {
            d.landed = 0;
        }
        else if (++d.landed <= landFrames)
        {
            d.landing = za::max(d.landing, za::max(d.fist, za::max(d.gun, d.arm)));
            d.fist = d.gun = d.arm = 0.f;
        }
        d.fist = za::max(d.fist, fist);
        d.gun  = za::max(d.gun, gun);
        d.arm  = za::max(d.arm, arm);
    }
    if (now < watch.until)
    {
        return;
    }
    watch.on = false;
    for (int h = 0; h < 2; h++)
    {
        const Hand& d = watch.hand[h];
        if (!d.held)
        {
            continue;
        }
        // (One line a hand that held: the deepest its drawn fist, weapon and forearm were in the level from the hold to
        // `after` past it, its largest step in a frame against the controller, and when it was back at its own place.)
        Con_Printf("climbdrawn: %s %s fist %.1f gun %.1f arm %.1f cm deep, landing %.1f cm, step %.2f units, back %.2f s\n",
                   h == HAND_MAIN ? "main" : "off",
                   d.armed ? "armed" : "empty",
                   d.fist * cm,
                   d.gun * cm,
                   d.arm * cm,
                   d.landing * cm,
                   d.step,
                   d.back);
    }
    watch.surface.clear();
    watch.points.clear();
}

} // namespace qvr::climbdrawn
