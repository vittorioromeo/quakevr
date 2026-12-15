#pragma once
#include "common.h"
#include "vr_testkit.hpp"
#include "console.h"
#include "Zancle/Math/Fabs.hpp"
#include <glm/vec3.hpp>
namespace qvr::geomodtrace
{
constexpr float front   = 32.f;  // the lines start this far in front of the wall
constexpr float aside   = 104.f; // the intact wall's spot: this far along the wall from the hole's
constexpr float through = 24.f;  // a line through the hole reaches past the old surface by more than this
constexpr float stopTol = 2.f;   // a line at the intact wall stops within this of the surface
constexpr float lineLen = 160.f;

struct Wall
{
    glm::vec3 at{0.f};     // the hole's spot on the old surface
    glm::vec3 normal{0.f}; // out of the wall (level)
    glm::vec3 side{0.f};   // the intact spot: at + side
};

// How far past the old surface the line from `from` (front in front of it) along -normal got: its stop's distance
// less front.
[[nodiscard]] inline float past(float distance)
{
    return distance - front;
}

// One site's two lines: `reach(from, dir)` is how far the line from `from` along `dir` got (lineLen: nothing met); the
// intact wall's stop within `tol` of its surface.
template <typename F>
void site(testkit::Tally& all, const char* name, const Wall& w, F&& reach, float tol = stopTol)
{
    testkit::Tally  t;
    const glm::vec3 dir  = -w.normal;
    const float     hole = past(reach(w.at + w.normal * front, dir));
    const float     wall = past(reach(w.at + w.side + w.normal * front, dir));
    Con_Printf("%s: through the hole %.1f past the old surface, the intact wall %.1f\n", name, hole, wall);
    char what[96];
    q_snprintf(what, sizeof(what), "through the hole: %.1f past the surface (want > %.0f)", hole, through);
    t.check(hole > through, name, what);
    q_snprintf(what, sizeof(what), "the intact wall: %.1f past the surface (want within %.0f)", wall, tol);
    t.check(za::fabs(wall) <= tol, name, what);
    t.verdict(name);
    all.passed += t.passed;
    all.failed += t.failed;
}

void clientTool(testkit::Tally& all, const Wall& w);
void clientSites(testkit::Tally& all, const Wall& w, const char* only);
} // namespace qvr::geomodtrace
