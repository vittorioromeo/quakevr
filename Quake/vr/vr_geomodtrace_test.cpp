// vr_geomodtrace_test.cpp -- the world's traces through the carved world's holes (geomodtraces; vr_geomod.hpp;
// Misc/quakevr/geomodtrace_test.sh). `vr_geomodtrace_test` on a map you host, vr_geomod 1: a flat wall in front of the
// player found (server traces round him at eye height: a world wall 64..600 away, the same plane 104 units aside), a
// hole carved into it (a sphere r 56, 16 units in: open past the old surface by 70 or so, a player wide), then each site's
// line from 32 in front of the wall, along its normal, through the hole's middle and through the wall 104 aside:
// through the hole it must reach over 24 past the old surface, through the intact wall stop within 2 of it. Before the
// carve the line at the hole's spot stops at the surface (the test would see the hole missing). One verdict a site,
// "geomodtrace_<site>: N passed, M failed", then "geomodtrace: N passed, M failed". The sites:
//   svmove    -- SV_Move, a point (QC's traceline: the AI's sight, autoaim, the guns' shot lines and sights)
//   toolgun   -- the toolgun's aim as the spawn tool's ghost takes it (the world, then the things before it: the carve's
//                pieces by their shapes, not their group's box across the hole)
//   teleport  -- worldtrace::move with a 32-unit box, the player's width (the teleport's aim and drop, the crosshair)
//   cllines   -- worldtrace::world, worldOnly, line (hands against walls, the flat wall search, laser sights, decals,
//                the flashlight, coop markers)
//   clcarved  -- VR_ClientCarvedLine (the tips' and world panels' sight lines) and chase.c's TraceLine (the chase
//                camera, monsters' leg IK): a hit's impact, none through the hole
//   contents  -- worldtrace::clientContents: empty in the hole, solid in the intact wall

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "console.h"
#include "world.h"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_phys.h"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_trace.hpp"
#include "vr_geomodtrace_test.hpp"

namespace qvr::geomodtrace
{

namespace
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

// SV_Move with a point from a to b (MOVE_NOMONSTERS), passing the player.
[[nodiscard]] trace_t svLine(const glm::vec3& a, const glm::vec3& b)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, MOVE_NOMONSTERS, progs::localPlayer());
}

// How far past the old surface the line from `from` (front in front of it) along -normal got: its stop's distance
// less front.
[[nodiscard]] float past(float distance)
{
    return distance - front;
}

// A flat world wall before the player at eye height, the same plane `aside` along it (either way).
bool findWall(Wall& w, float skipYaw)
{
    const edict_t*  pl  = progs::localPlayer();
    const glm::vec3 eye = geom::vec(pl->v.origin) + glm::vec3{0.f, 0.f, 22.f};
    for (int k = 0; k < 24; ++k)
    {
        const float     yaw = glm::radians(skipYaw + 15.f * static_cast<float>(k));
        const glm::vec3 dir{za::cos(yaw), za::sin(yaw), 0.f};
        const trace_t   tr = svLine(eye, eye + dir * 600.f);
        if (tr.fraction >= 1.f || tr.startsolid || tr.ent != qcvm->edicts || tr.fraction * 600.f < 64.f ||
            za::fabs(tr.plane.normal[2]) > 0.05f)
        {
            continue;
        }
        const glm::vec3 n = glm::normalize(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], 0.f});
        const glm::vec3 p = geom::vec(tr.endpos);
        const glm::vec3 t{-n.y, n.x, 0.f};
        // The hole's spot: a line along -n from in front of it meets the same plane there.
        const auto onPlane = [&](const glm::vec3& q)
        {
            const trace_t h = svLine(q + n * front, q + n * (front - lineLen));
            return h.fraction < 1.f && h.ent == qcvm->edicts && !h.startsolid &&
                   za::fabs(h.fraction * lineLen - front) < 1.f;
        };
        if (!onPlane(p))
        {
            continue;
        }
        for (const float sgn : {1.f, -1.f})
        {
            // the intact spot and the way to it in front of the wall clear
            const glm::vec3 q = p + t * aside * sgn;
            if (onPlane(q) && svLine(p + n * front, q + n * front).fraction >= 1.f)
            {
                w = Wall{p, n, t * aside * sgn};
                return true;
            }
        }
    }
    return false;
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

void test_f()
{
    testkit::Tally all;
    const char*    name = "geomodtrace";
    if (!sv.active || !cl.worldmodel || !progs::localPlayer())
    {
        all.check(false, name, "no map hosted");
        all.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    const char*           only = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const auto            want = [&](const char* s) { return !only[0] || !q_strcasecmp(only, s); };
    // The wall and its hole: the first wall whose carve opens it to SV_Move (a protected one's left: the next).
    Wall w;
    bool carved = false;
    for (int attempt = 0; attempt < 4 && !carved; ++attempt)
    {
        if (!findWall(w, 7.f * static_cast<float>(attempt) + 90.f * static_cast<float>(attempt)))
        {
            continue;
        }
        const float before = past(svLine(w.at + w.normal * front, w.at + w.normal * (front - lineLen)).fraction * lineLen);
        all.check(za::fabs(before) <= stopTol, name, "before the carve the line stops at the wall");
        deform::Carve s;
        s.kind = deform::ShapeKind::Sphere;
        s.a = s.b = glm::dvec3{w.at - w.normal * 16.f};
        s.radius  = 56.0;
        deform::WorldCarveStats st;
        if (!deform::carveWorld(s, 2, st) || st.made <= 0)
        {
            continue;
        }
        carved = past(svLine(w.at + w.normal * front, w.at + w.normal * (front - lineLen)).fraction * lineLen) > through;
        Con_Printf("geomodtrace: wall at %.0f %.0f %.0f n %.2f %.2f, carved %d pieces (%d promoted), open %s\n",
                   w.at.x,
                   w.at.y,
                   w.at.z,
                   w.normal.x,
                   w.normal.y,
                   st.made,
                   st.promoted,
                   carved ? "yes" : "no");
    }
    if (!all.check(carved, name, "a wall found and its hole carved"))
    {
        all.verdict(name);
        return;
    }
    const auto lineDist = [](const trace_t& tr) { return tr.startsolid ? 0.f : tr.fraction * lineLen; };
    if (want("svmove"))
    {
        site(all, "geomodtrace_svmove", w, [&](const glm::vec3& a, const glm::vec3& d) {
            return lineDist(svLine(a, a + d * lineLen));
        });
    }
    if (want("toolgun"))
    {
        site(all,
             "geomodtrace_toolgun",
             w,
             [&](const glm::vec3& a, const glm::vec3& d)
        {
            int target = 0;
            return toolgun::testAimReach(a, d, target);
        });
        // The case it was: an entity's box (the pieces' group's) reaching into the hole, which the aim took as its stop.
        const glm::vec3 in    = w.at - w.normal * 8.f;
        int             boxes = 0;
        for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
        {
            const edict_t* e = EDICT_NUM(i);
            if (!e->free && e->v.modelindex != 0.f && in.x >= e->v.absmin[0] && in.y >= e->v.absmin[1] &&
                in.z >= e->v.absmin[2] && in.x <= e->v.absmax[0] && in.y <= e->v.absmax[1] && in.z <= e->v.absmax[2])
            {
                ++boxes;
            }
        }
        Con_Printf("geomodtrace_toolgun: %d entity boxes hold the hole's inside (the old pick stopped there)\n", boxes);
        all.check(boxes > 0, "geomodtrace_toolgun", "a piece's box reaches into the hole (the case is met)");
    }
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
    all.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodtrace_test", test_f);
}

} // namespace qvr::geomodtrace
