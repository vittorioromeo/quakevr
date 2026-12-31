// vr_fistcontact_test: held::fistContact's gap and inside test against a brute-force reference, on every gun model
// the server has loaded (fistcontact, ROUND26). The reference: each point's distance to every triangle of the drawn
// mesh (drawnVertices, as fistContact measures it) and inside by the mesh's winding number (double precision: a whole
// number on a closed mesh, a part on an open one, inside from one half). And held::fistTouches, the grab's yes or no by
// the box tree, against fistContact's gap, on the loaded brush boxes too: the main fist by them, on them and sunk in.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

using namespace qvr;

namespace
{

struct FistContactTestState
{
    za::Vector<glm::vec3> tris;   // the model's drawn triangles (three corners each)
    za::Vector<glm::vec4> sphere; // one sphere, a point
    za::Vector<glm::vec4> fist;   // the main fist posed in the world
    za::U32               seed{1};
};
FistContactTestState fct; // seat-shared: the test's buffers (one run at a time, on the server)

float nextUnit()
{
    fct.seed = fct.seed * 1664525u + 1013904223u;
    return static_cast<float>(fct.seed >> 8) / 16777216.f;
}

glm::vec3 randomDirection()
{
    for (;;)
    {
        const glm::vec3 v{nextUnit() * 2.f - 1.f, nextUnit() * 2.f - 1.f, nextUnit() * 2.f - 1.f};
        const float     l = glm::dot(v, v);
        if (l > 1e-4f && l <= 1.f)
        {
            return v / za::sqrt(l);
        }
    }
}

// The solid angle (over 4 pi) of triangle abc seen from p (Van Oosterom and Strackee), in doubles.
double windingOf(const glm::vec3& p, const glm::vec3& a3, const glm::vec3& b3, const glm::vec3& c3)
{
    const double ax = a3.x - p.x, ay = a3.y - p.y, az = a3.z - p.z;
    const double bx = b3.x - p.x, by = b3.y - p.y, bz = b3.z - p.z;
    const double cx = c3.x - p.x, cy = c3.y - p.y, cz = c3.z - p.z;
    const double la = za::sqrt(ax * ax + ay * ay + az * az), lb = za::sqrt(bx * bx + by * by + bz * bz),
                 lc  = za::sqrt(cx * cx + cy * cy + cz * cz);
    const double det = ax * (by * cz - bz * cy) - ay * (bx * cz - bz * cx) + az * (bx * cy - by * cx);
    const double div = la * lb * lc + (ax * bx + ay * by + az * bz) * lc + (bx * cx + by * cy + bz * cz) * la +
                       (cx * ax + cy * ay + cz * az) * lb;
    return 2.0 * za::atan2(det, div) / (4.0 * 3.141592653589793);
}

struct Reference
{
    float  distance{0.f};
    bool   inside{false};
    double winding{0.0};
};

// The point p's (the thing's space) nearest distance to the mesh and whether it is inside, brute force.
Reference reference(const glm::vec3& p, float outwards)
{
    Reference r;
    r.distance = 1e30f;
    double w   = 0.0;
    for (za::SizeT i = 0; i + 2 < fct.tris.size(); i += 3)
    {
        const glm::vec3& a = fct.tris[i];
        const glm::vec3& b = fct.tris[i + 1];
        const glm::vec3& c = fct.tris[i + 2];
        const glm::vec3  q = geom::closestOnTriangle(p, a, b, c);
        const float      d = glm::distance(p, q);
        if (d < r.distance)
        {
            r.distance = d;
        }
        w += windingOf(p, a, b, c);
    }
    r.winding = w * static_cast<double>(outwards);
    r.inside  = r.winding > 0.5;
    return r;
}

struct ModelTally
{
    int   points{0}, far{0}, wrongIn{0}, wrongOut{0}, distOff{0};
    int   fists{0}, fistFar{0}, fistWrong{0};
    float worst{0.f};
};

struct TouchTally
{
    int    asked{0}, yes{0}, sunk{0}, wrong{0}; // sunk: the yes of a fist farther in than its spheres reach
    double measured{0.0}, asking{0.0};          // seconds in fistContact, in fistTouches
};

// Whether the fist fct.fist touches `ent` within `allowed`: fistTouches' answer against fistContact's gap (returned).
float compareTouch(edict_t* ent, float allowed, TouchTally& t)
{
    held::FistContact c;
    const double      t0     = Sys_DoubleTime();
    const bool        want   = held::fistContact(ent, fct.fist, held::touchReach(allowed), c) && c.gap <= allowed;
    const double      t1     = Sys_DoubleTime();
    const bool        got    = held::fistTouches(ent, fct.fist, allowed);
    const double      t2     = Sys_DoubleTime();
    float             radius = 0.f;
    for (const glm::vec4& sp : fct.fist)
    {
        radius = za::max(radius, sp.w);
    }
    t.asked++;
    t.yes += want ? 1 : 0;
    t.sunk += want && c.gap < -radius ? 1 : 0;
    t.measured += t1 - t0;
    t.asking += t2 - t1;
    if (got != want && t.wrong++ < 4)
    {
        Con_Printf("  the fist %.6f units off, allowed %.6f: the grab says it %s\n",
                   c.gap,
                   allowed,
                   got ? "touches" : "doesn't touch");
    }
    return c.gap;
}

// The grab's yes or no for the main fist by `ent`, on it and in it (its corners are in fct.tris).
TouchTally testTouches(edict_t* ent, float m2u)
{
    TouchTally t;
    if (held::fist(1).empty() || fct.tris.size() < 12)
    {
        return t;
    }
    const float allowances[] = {-0.03f, -0.01f, 0.f, 0.01f, 0.05f}; // metres (vr_carry_grab_bias may be negative)
    const int   triCount     = static_cast<int>(fct.tris.size() / 3);
    for (int s = 0; s < 60; s++)
    {
        const int        tri     = static_cast<int>(nextUnit() * static_cast<float>(triCount)) % triCount;
        const glm::vec3* p       = &fct.tris[static_cast<za::SizeT>(tri) * 3];
        const glm::vec3  feature = s % 2 ? p[0] : (p[0] + p[1] + p[2]) / 3.f;
        const glm::vec3  pos     = feature + randomDirection() * (0.25f * nextUnit() * m2u);
        const glm::vec3  angles{nextUnit() * 360.f - 180.f, nextUnit() * 360.f - 180.f, nextUnit() * 360.f - 180.f};
        held::fistInWorld(1, pos, angles, fct.fist);
        const float gap = compareTouch(ent, allowances[s % 5] * m2u, t);
        if (s % 4 == 0 && gap < 64.f)
        {
            compareTouch(ent, gap, t); // (exactly as far as allowed: it touches; a hair farther: not)
            compareTouch(ent, gap - 1e-4f, t);
        }
    }
    return t;
}

// One model's checks on the edict `ent` (at the origin, unturned: its space the world's).
ModelTally testModel(edict_t* ent, float m2u, bool verbose)
{
    ModelTally t;
    fct.tris.clear();
    if (!held::drawnVertices(ent, fct.tris) || fct.tris.size() < 12)
    {
        t.points = -1;
        return t;
    }
    // The winding's sign as fistContact takes it (the enclosed volume's).
    float volume = 0.f;
    for (za::SizeT i = 0; i + 2 < fct.tris.size(); i += 3)
    {
        volume += glm::dot(fct.tris[i], glm::cross(fct.tris[i + 1], fct.tris[i + 2]));
    }
    const float outwards = volume < 0.f ? -1.f : 1.f;

    const float tol         = 0.02f * m2u; // 2 cm: near the surface the sign hardly matters to a touch
    const float distances[] = {0.005f, 0.01f, 0.02f, 0.05f, 0.1f, 0.2f, 0.3f};
    const int   triCount    = static_cast<int>(fct.tris.size() / 3);
    const int   samples     = 160;
    for (int s = 0; s < samples; s++)
    {
        // A feature of the mesh: a corner, an edge's middle or a face's middle (its thin parts, edges and corners).
        const int        tri     = static_cast<int>(nextUnit() * static_cast<float>(triCount)) % triCount;
        const glm::vec3* p       = &fct.tris[static_cast<za::SizeT>(tri) * 3];
        const int        kind    = s % 3;
        const glm::vec3  feature = kind == 0 ? p[s % 2] : kind == 1 ? (p[0] + p[1]) * 0.5f : (p[0] + p[1] + p[2]) / 3.f;
        for (const float dm : distances)
        {
            const glm::vec3 at = feature + randomDirection() * (dm * m2u);
            const Reference r  = reference(at, outwards);
            fct.sphere.clear();
            fct.sphere.pushBack(glm::vec4{at, 0.f});
            held::FistContact c;
            if (!held::fistContact(ent, fct.sphere, 64.f * m2u, c))
            {
                continue;
            }
            t.points++;
            const float got   = c.gap;
            const float want  = r.inside ? -r.distance : r.distance;
            const bool  gotIn = got < 0.f;
            if (za::fabs(za::fabs(got) - r.distance) > 0.01f)
            {
                t.distOff++;
            }
            if (r.distance > tol && gotIn != r.inside)
            {
                (r.inside ? t.wrongOut : t.wrongIn)++;
                t.worst = za::max(t.worst, za::fabs(got - want));
                if (!r.inside && r.distance > 0.05f * m2u)
                {
                    t.far++; // a point 5 cm or more outside read as sunk in: a fist that far would touch
                }
                if (verbose && t.wrongIn + t.wrongOut <= 4)
                {
                    Con_Printf("  %s: %.1f %.1f %.1f %.2f cm %s (winding %.3f) read as %.2f cm\n",
                               r.inside ? "inside" : "outside",
                               at.x,
                               at.y,
                               at.z,
                               r.distance / m2u * 100.f,
                               r.inside ? "in" : "out",
                               r.winding,
                               got / m2u * 100.f);
                }
            }
        }
    }

    // The main fist posed about the gun (when the hand model gave one): its least gap against the reference's.
    const za::Vector<glm::vec4>& fist = held::fist(1);
    if (!fist.empty())
    {
        for (int s = 0; s < 120; s++)
        {
            const int        tri     = static_cast<int>(nextUnit() * static_cast<float>(triCount)) % triCount;
            const glm::vec3* p       = &fct.tris[static_cast<za::SizeT>(tri) * 3];
            const glm::vec3  feature = s % 2 ? p[0] : (p[0] + p[1] + p[2]) / 3.f;
            const glm::vec3  pos     = feature + randomDirection() * ((0.02f + 0.25f * nextUnit()) * m2u);
            const glm::vec3  angles{nextUnit() * 360.f - 180.f, nextUnit() * 360.f - 180.f, nextUnit() * 360.f - 180.f};
            held::fistInWorld(1, pos, angles, fct.fist);
            float want = 1e30f;
            for (const glm::vec4& sp : fct.fist)
            {
                const Reference r = reference(glm::vec3{sp}, outwards);
                want              = za::min(want, (r.inside ? -r.distance : r.distance) - sp.w);
            }
            held::FistContact c;
            if (!held::fistContact(ent, fct.fist, 64.f * m2u, c))
            {
                continue;
            }
            t.fists++;
            if (za::fabs(c.gap - want) > tol)
            {
                t.fistWrong++;
                if (want > 0.05f * m2u && c.gap <= 0.f)
                {
                    t.fistFar++; // the fist 5 cm or more off read as touching
                }
            }
        }
    }
    return t;
}

[[nodiscard]] bool gunModel(const char* name)
{
    return ZA_STRSTR(name, "progs/v_") || ZA_STRSTR(name, "progs/w_") || ZA_STRSTR(name, "progs/g_");
}

// An ammo or health box, a crate (their faces are wound the other way round than a gun's triangles).
[[nodiscard]] bool boxModel(const char* name)
{
    return ZA_STRSTR(name, "maps/b_");
}

} // namespace

namespace qvr::held
{

void fistContactTest_f()
{
    if (!sv.active)
    {
        Con_Printf("fistcontact: no server (load a map first)\n");
        testkit::verdict("fistcontact", 0, 1);
        return;
    }
    const bool  verbose = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) > 0;
    const float m2u     = units::metresToUnits();
    fct.seed            = 12345u;
    qcvm_t* const old   = qcvm; // (a console command: the server's VM for the edict)
    if (old != &sv.qcvm)
    {
        if (old)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    edict_t*       ent = ED_Alloc();
    testkit::Tally tally;
    TouchTally     touches;
    int            all = 0, allFar = 0, allWrong = 0, allFists = 0, allFistFar = 0, allFistWrong = 0;
    const double   t0 = Sys_DoubleTime();
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        const qmodel_t* model = sv.models[i];
        const bool      gun   = model && model->type == mod_alias && gunModel(model->name);
        if (!gun && !(model && model->type == mod_brush && boxModel(model->name)))
        {
            continue;
        }
        ent->v.modelindex = static_cast<float>(i);
        ent->v.model      = PR_SetEngineString(sv.model_precache[i]);
        ent->v.frame      = 0.f;
        ent->v.origin[0] = ent->v.origin[1] = ent->v.origin[2] = 0.f;
        ent->v.angles[0] = ent->v.angles[1] = ent->v.angles[2] = 0.f;
        ModelTally t;
        if (gun)
        {
            t = testModel(ent, m2u, verbose);
        }
        else if (!held::drawnVertices(ent, fct.tris))
        {
            continue;
        }
        if (t.points < 0)
        {
            continue;
        }
        const TouchTally touch = testTouches(ent, m2u);
        // (some must be sunk in, or the thing's inside is taken for its outside, by both alike)
        const bool touchOk = touch.wrong == 0 && (touch.sunk > 0 || touch.asked == 0);
        Con_Printf("fistcontact: %s: the grab's yes or no: %d asked, %d touching (%d sunk in), %d wrong: %s\n",
                   model->name,
                   touch.asked,
                   touch.yes,
                   touch.sunk,
                   touch.wrong,
                   touchOk ? "PASS" : "FAIL");
        tally.check(touchOk);
        touches.asked += touch.asked;
        touches.yes += touch.yes;
        touches.sunk += touch.sunk;
        touches.wrong += touch.wrong;
        touches.measured += touch.measured;
        touches.asking += touch.asking;
        if (!gun)
        {
            continue;
        }
        const bool ok = t.far == 0 && t.fistFar == 0 && t.distOff == 0;
        Con_Printf(
            "fistcontact: %s: %d points, %d outside read inside (%d 5 cm or more off), %d inside read outside, %d "
            "distances off, worst %.2f cm; fists %d, %d off by over 2 cm (%d 5 cm or more off read touching): %s\n",
            model->name,
            t.points,
            t.wrongIn,
            t.far,
            t.wrongOut,
            t.distOff,
            t.worst / m2u * 100.f,
            t.fists,
            t.fistWrong,
            t.fistFar,
            ok ? "PASS" : "FAIL");
        tally.check(ok);
        all += t.points;
        allFar += t.far;
        allWrong += t.wrongIn + t.wrongOut;
        allFists += t.fists;
        allFistFar += t.fistFar;
        allFistWrong += t.fistWrong;
    }
    ED_Free(ent);
    if (old != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (old)
        {
            PR_SwitchQCVM(old);
        }
    }
    if (tally.passed + tally.failed == 0)
    {
        Con_Printf("fistcontact: no gun model loaded\n");
        tally.check(false);
    }
    if (touches.yes == 0 || touches.yes == touches.asked)
    {
        Con_Printf("fistcontact: the grab's yes or no wasn't tried both ways (no jointed hand model?)\n");
        tally.check(false);
    }
    Con_Printf(
        "fistcontact: the grab's yes or no: %d asked, %d touching (%d sunk in), %d wrong; %.2f us each, the gap measured "
        "%.0f us\n",
        touches.asked,
        touches.yes,
        touches.sunk,
        touches.wrong,
        touches.asking * 1e6 / za::max(touches.asked, 1),
        touches.measured * 1e6 / za::max(touches.asked, 1));
    Con_Printf(
        "fistcontact: totals: %d points, %d signs wrong, %d far read inside; %d fists, %d off, %d far read touching "
        "(%.1f s)\n",
        all,
        allWrong,
        allFar,
        allFists,
        allFistWrong,
        allFistFar,
        Sys_DoubleTime() - t0);
    tally.verdict("fistcontact");
}

} // namespace qvr::held
