#include "q_types.h"
#include "common.h"
#include "mathlib.h"
#include "vr_api_phys.h"
#include "vr_toolgun.hpp"
#include "vr_geom.hpp"
#include "vr_trace_client.hpp"
#include "vr_geomodtrace_sites.hpp"
#include "Zancle/Base/Memset.hpp"
#include <glm/geometric.hpp>
namespace qvr::geomodtrace
{
void clientTool(testkit::Tally& all, const Wall& w)
{
    site(all,
         "geomodtrace_toolgun",
         w,
         [](const glm::vec3& a, const glm::vec3& d)
    {
        int target = 0;
        return toolgun::testAimReach(a, d, target);
    });
}
void clientSites(testkit::Tally& all, const Wall& w, const char* only)
{
    const auto want     = [&](const char* s) { return !only[0] || !q_strcasecmp(only, s); };
    const auto lineDist = [](const trace_t& tr) { return tr.startsolid ? 0.f : tr.fraction * lineLen; };
    if (want("teleport"))
    {
        site(all,
             "geomodtrace_teleport",
             w,
             [&](const glm::vec3& a, const glm::vec3& d)
        {
            const auto tr = worldtrace::move(a, glm::vec3{-16.f}, glm::vec3{16.f}, a + d * lineLen, MOVE_NOMONSTERS);
            return tr ? lineDist(*tr) + 16.f : 0.f; // (its front face: 16 before its middle)
        },
             12.f); // (the player's box against walls is the narrower one, vr_hull_width: a little into the wall)
    }
    if (want("cllines"))
    {
        site(all, "geomodtrace_cllines_world", w, [&](const glm::vec3& a, const glm::vec3& d) {
            return lineDist(worldtrace::world(a, a + d * lineLen));
        });
        site(all, "geomodtrace_cllines_worldonly", w, [&](const glm::vec3& a, const glm::vec3& d) {
            return lineDist(worldtrace::worldOnly(a, a + d * lineLen));
        });
        site(all, "geomodtrace_cllines_line", w, [&](const glm::vec3& a, const glm::vec3& d) {
            return worldtrace::line(a, a + d * lineLen) * lineLen;
        });
    }
    if (want("clcarved"))
    {
        site(all,
             "geomodtrace_clcarved",
             w,
             [&](const glm::vec3& a, const glm::vec3& d)
        {
            const glm::vec3 b = a + d * lineLen;
            trace_t         tr;
            ZA_MEMSET(&tr, 0, sizeof(tr));
            const float s[3]{a.x, a.y, a.z}, e[3]{b.x, b.y, b.z};
            return VR_ClientCarvedLine(s, e, &tr) ? lineDist(tr) : lineDist(worldtrace::worldOnly(a, b));
        });
        site(all,
             "geomodtrace_chase",
             w,
             [&](const glm::vec3& a, const glm::vec3& d)
        {
            vec3_t s{a.x, a.y, a.z}, e{a.x + d.x * lineLen, a.y + d.y * lineLen, a.z + d.z * lineLen}, hit{0.f, 0.f, 0.f};
            TraceLine(s, e, hit);
            return VectorLength(hit) == 0.f ? lineLen : glm::length(geom::vec(hit) - a);
        });
    }
    if (want("contents"))
    {
        testkit::Tally t;
        const char*    site = "geomodtrace_contents";
        const int      hole = worldtrace::clientContents(w.at - w.normal * 8.f);
        const int      wall = worldtrace::clientContents(w.at + w.side - w.normal * 8.f);
        Con_Printf("%s: 8 into the hole %d, into the intact wall %d\n", site, hole, wall);
        t.check(hole == CONTENTS_EMPTY, site, "the hole empty");
        t.check(wall == CONTENTS_SOLID, site, "the intact wall solid");
        t.verdict(site);
        all.passed += t.passed;
        all.failed += t.failed;
    }
}
} // namespace qvr::geomodtrace
