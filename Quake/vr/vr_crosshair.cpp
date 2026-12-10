// vr_crosshair.cpp -- see vr_crosshair.hpp. From the old engine's show_crosshair (vr_showfn.cpp).
//
// vr_crosshair: 0 none, 1 a dot where the aim meets a wall, 2 a laser from the muzzle to the
// first thing it hits, 3 the same laser fading in and out. vr_crosshair_depth > 0 puts it at a
// fixed distance instead; vr_crosshair_size and vr_crosshair_alpha size and fade it. Weapons
// whose crosshair mode is "forbidden" (melee) have none.

#include "vr_crosshair.hpp"
#include "vr_hand.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "world.h"
#include "vr_hands.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_hue.hpp"
#include "vr_lines.hpp"
#include "vr_trace.hpp"
#include "vr_weapons.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_geom.hpp"
#include "client.h"

#include "Zancle/Math/Fmax.hpp"

namespace qvr::crosshair
{
namespace
{

enum Mode : int
{
    NONE        = 0,
    POINT       = 1,
    LINE        = 2,
    LINE_SMOOTH = 3
};

// Where the aim from `start` along `dir` meets the world (walls only, or also entities).
[[nodiscard]] glm::vec3 hitEnd(const glm::vec3& start, const glm::vec3& dir, bool entities)
{
    const glm::vec3 farEnd = start + dir * 4096.f;
    const auto tr = worldtrace::move(start, glm::vec3{0.f}, glm::vec3{0.f}, farEnd, entities ? MOVE_NORMAL : MOVE_NOMONSTERS);
    return tr ? worldtrace::endPos(*tr) : farEnd; // not hosting: no world to trace against
}

// ... or at vr_crosshair_depth's fixed distance.
[[nodiscard]] glm::vec3 aimEnd(const glm::vec3& start, const glm::vec3& dir, bool entities)
{
    return vr_crosshair_depth.value > 0.f ? start + dir * vr_crosshair_depth.value : hitEnd(start, dir, entities);
}

// Hand `h`'s crosshair's ray: from the game's muzzle along the shot's aim (false: no weapon with a crosshair there --
// the fists, a melee weapon whose crosshair mode is "forbidden").
[[nodiscard]] bool handRay(const hands::State& s, int h, glm::vec3& from, glm::vec3& dir)
{
    const int slot = weapons::heldSlot(h);
    if (!s.muzzleValid[h] || slot < 0 || slot == weapons::fistSlot() ||
        weapons::value(slot, weapons::Key::CrosshairMode) == 1.f)
    {
        return false;
    }
    from = s.muzzle[h];
    dir  = hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF));
    return true;
}

void queueFor(const hands::State& s)
{
    const int   mode  = static_cast<int>(vr_crosshair.value);
    const float size  = CLAMP(0.f, vr_crosshair_size.value, 32.f);
    const float alpha = CLAMP(0.f, vr_crosshair_alpha.value, 1.f);
    if (mode == NONE || size <= 0.f || alpha <= 0.f || !s.valid)
    {
        return;
    }

    // In the player's hue (vr_crosshair_hue; 0 its old red).
    const glm::vec4 red = hue::color(vr_crosshair_hue, 1.f, 1.f, alpha);
    const glm::vec4 faded{glm::vec3{red}, alpha * 0.01f};

    for (int h = 0; h < HAND_COUNT; h++)
    {
        // Where shots go: from the game's muzzle along its aim.
        glm::vec3 shotFrom, dir;
        if (!handRay(s, h, shotFrom, dir))
        {
            continue;
        }
        const glm::vec3 start = shotFrom;

        if (mode == POINT)
        {
            glm::vec3 end = aimEnd(shotFrom, dir, false);
            end.z += vr_crosshairy.value;
            const float dotSize = size * za::fmax(1.f, glm::distance(start, end) * 0.01f);
            lines::point(end, dotSize, red);
            continue;
        }

        glm::vec3 end = aimEnd(shotFrom, dir, true);
        end.z += vr_crosshairy.value * 10.f;

        const float width = size * 0.3f;
        if (mode == LINE)
        {
            lines::line(start, end, width, red, red);
        }
        else
        {
            const glm::vec3 midA = glm::mix(start, end, 0.15f);
            const glm::vec3 midB = glm::mix(start, end, 0.7f);
            lines::line(start, midA, width, faded, red);
            lines::line(midA, midB, width, red, red);
            lines::line(midB, end, width, red, faded);
        }
    }
}

} // namespace

void queue(const hands::State& s)
{
    queueFor(s);
}

bool target(glm::vec3& from, glm::vec3& dir, glm::vec3& at)
{
    const hands::State& s = hands::current();
    if (!s.valid)
    {
        return false;
    }
    if (flatplay::active())
    {
        const glm::vec3 aim = geom::vec(cl.viewangles);
        flatplay::crosshairRay(s, aim, from, dir);
        at = flatsight::crosshairHit(s, aim);
        return true;
    }
    if (!handRay(s, HAND_MAIN, from, dir) && !handRay(s, HAND_OFF, from, dir))
    {
        from = s.head;
        dir  = hands::forward(s.headAngles);
    }
    at = hitEnd(from, dir, false);
    return true;
}

} // namespace qvr::crosshair
