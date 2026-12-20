// vr_audiocarve_test.cpp -- the carved world in the acoustics' scene, its self-test (geomodaudio; vr_audiocarve.hpp;
// Misc/quakevr/geomodaudio_test.sh). `vr_geomodaudio_test` on a map you host, vr_geomod 1, ending on
// "geomodaudio: N passed, M failed": a thin wall with open space on both sides found before the player (server traces
// round him at eye height; the same wall 160 units along it), a scene of its own made from the map (as the live one),
// a listener 48 in front of the wall and a sound 48 behind it, at the hole's spot and at the intact one: both hidden
// (Steam Audio's direct occlusion, one ray). The wall blasted through (a sphere r 56 in its middle), the carved world's
// cells made (CarvedWorld, as the live scene's), put in: the sound through the hole heard, the intact one still hidden.
// A second blast in the same wall 100 the other way: only its cells made again; the first hole still open. Each
// change's cost said (here, on the pool, put in).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "cmd.h"
#include "common.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "sys.h"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_audiocarve_probe.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"

namespace qvr::audio
{

namespace
{

[[nodiscard]] trace_t svLine(const glm::vec3& a, const glm::vec3& b)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, MOVE_NOMONSTERS, progs::placementPlayer(Cmd_LocalSeat()));
}

[[nodiscard]] bool solidAt(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return SV_PointContents(v) == CONTENTS_SOLID;
}

// How thick the wall is at `p` along -n (its surface at p): 0 if not open 48 units behind it within 96.
[[nodiscard]] float thicknessAt(const glm::vec3& p, const glm::vec3& n)
{
    if (solidAt(p + n * 4.f) || !solidAt(p - n * 2.f))
    {
        return 0.f;
    }
    for (float t = 4.f; t <= 96.f; t += 2.f)
    {
        if (!solidAt(p - n * t))
        {
            const glm::vec3 behind = p - n * (t + 2.f);
            return svLine(behind, behind - n * 48.f).fraction >= 1.f ? t : 0.f;
        }
    }
    return 0.f;
}

bool findWall(TestWall& w)
{
    const glm::vec3 eye = geom::vec(progs::placementPlayer(Cmd_LocalSeat())->v.origin) + glm::vec3{0.f, 0.f, 22.f};
    for (int k = 0; k < 72; ++k)
    {
        const float     yaw = glm::radians(5.f * static_cast<float>(k));
        const glm::vec3 dir{za::cos(yaw), za::sin(yaw), 0.f};
        const trace_t   tr = svLine(eye, eye + dir * 1200.f);
        if (tr.fraction >= 1.f || tr.startsolid || tr.ent != qcvm->edicts || tr.fraction * 1200.f < 64.f ||
            za::fabs(tr.plane.normal[2]) > 0.05f)
        {
            continue;
        }
        const glm::vec3 n     = glm::normalize(glm::vec3{tr.plane.normal[0], tr.plane.normal[1], 0.f});
        const glm::vec3 p     = geom::vec(tr.endpos);
        const float     thick = thicknessAt(p, n);
        if (thick <= 0.f || thick > 64.f)
        {
            continue;
        }
        const glm::vec3 t{-n.y, n.x, 0.f};
        for (const float sgn : {1.f, -1.f})
        {
            const glm::vec3 q = p + t * 160.f * sgn;
            if (za::fabs(thicknessAt(q, n) - thick) <= 2.f && svLine(p + n * 48.f, q + n * 48.f).fraction >= 1.f &&
                svLine(p - n * (thick + 48.f), q - n * (thick + 48.f)).fraction >= 1.f)
            {
                w = TestWall{p, n, t * 160.f * sgn, thick};
                return true;
            }
        }
    }
    return false;
}

} // namespace

void carveTest_f()
{
    testkit::Tally t;
    const char*    name = "geomodaudio";
    if (!sv.active || !sv.worldmodel || !progs::placementPlayer(Cmd_LocalSeat()))
    {
        t.check(false, name, "no map hosted");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    TestWall              w;
    if (!t.check(findWall(w), name, "a thin wall with room on both sides found"))
    {
        t.verdict(name);
        return;
    }
    Con_Printf("geomodaudio: wall at %.0f %.0f %.0f n %.2f %.2f, %.0f thick\n",
               w.at.x,
               w.at.y,
               w.at.z,
               w.normal.x,
               w.normal.y,
               w.thick);
    const auto blast = [](const glm::vec3& at, double r)
    {
        deform::Carve s;
        s.kind = deform::ShapeKind::Sphere;
        s.a = s.b = glm::dvec3{at};
        s.radius  = r;
        deform::WorldCarveStats st;
        return deform::carveWorld(s, 2, st) && st.made > 0;
    };
    const auto run = carveProbe();
    if (!run)
    {
        t.check(false, name, "missing interactive audio probe");
        t.verdict(name);
        return;
    }
    run(t, sv.worldmodel, w, blast, [](const glm::vec3& a, const glm::vec3& b) { return svLine(a, b).fraction >= 1.f; });
}
} // namespace qvr::audio
