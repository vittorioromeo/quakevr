// vr_deform.cpp -- the Red Faction-like world-deformation experiment (path 1; vr_deform.hpp). Destructible
// geometry is fine `func_qvr_brush` chunks (vr_brushes.hpp): vr_test_chunkwall raises a wall out of them, and the
// vr_test_carve_* commands subtract a shape (sphere, capsule, cylinder) from the chunks near the crosshair.
// Removing a chunk drops its entity, and with it its collision, its reserved-slot draw and its baked light
// (vr_brushes.hpp: an id is reused after its brush goes), so the hole is real -- walkable and shootable -- and
// visible, and the neighbours relight through it (M2 falls out of the brush-light machinery). The navmesh (M3) and
// vis (M4) come later. docs/vr-port/DEFORMATION.md.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_brushes.hpp"
#include "vr_trace.hpp"
#include "vr_progs.hpp"
#include "vr_deform.hpp"

namespace qvr::deform
{
namespace
{

[[nodiscard]] bool serverReady()
{
    if (!sv.active || !sv.worldmodel)
    {
        Con_Printf("deform: no local game (host one, or play single-player)\n");
        return false;
    }
    return true;
}

// Where the player looks: the eye, and the horizontal forward (the wall and the carve face that way).
struct Aim
{
    glm::dvec3 eye{0.0};
    glm::dvec3 fwd{1.0, 0.0, 0.0};  // horizontal, unit
    glm::dvec3 side{0.0, 1.0, 0.0}; // horizontal, unit, fwd x up
};

[[nodiscard]] Aim aim(edict_t* player)
{
    Aim a;
    a.eye = glm::dvec3{player->v.origin[0] + player->v.view_ofs[0], player->v.origin[1] + player->v.view_ofs[1],
                       player->v.origin[2] + player->v.view_ofs[2]};
    vec3_t f{}, r{}, u{};
    AngleVectors(player->v.angles, f, r, u);
    a.fwd = glm::dvec3{f[0], f[1], 0.0};
    if (glm::length(a.fwd) < 1e-9)
    {
        a.fwd = glm::dvec3{1.0, 0.0, 0.0};
    }
    a.fwd = glm::normalize(a.fwd);
    a.side = glm::normalize(glm::cross(a.fwd, glm::dvec3{0.0, 0.0, 1.0}));
    return a;
}

// ---------------------------------------------------------------------------------------------------------------------
// The carve shapes. A shape is a spine (a point for a sphere, a segment for a capsule/cylinder) and a radius; the
// chunks whose bounds it reaches go. At M1's chunk sizes the tests are on the chunks' axis-aligned bounds, so a hole
// is chunk-granular; the smooth-sphere tessellation (cutting the chunks at the shape) is the later refinement.

enum class ShapeKind
{
    Sphere,
    Capsule, // a segment swept by a radius: round ends
    Cylinder // the same segment, flat ends
};

struct Carve
{
    ShapeKind  kind = ShapeKind::Sphere;
    glm::dvec3 a{0.0};    // spine start (sphere: the centre)
    glm::dvec3 b{0.0};    // spine end (sphere: equal to a)
    double     radius{0.0};
};

// Does the sphere (c, r) reach the axis-aligned box lo..hi? (the closest point of the box to c, within r)
[[nodiscard]] bool sphereBox(const glm::dvec3& c, double r, const glm::dvec3& lo, const glm::dvec3& hi)
{
    const double qx = c.x < lo.x ? lo.x : (c.x > hi.x ? hi.x : c.x);
    const double qy = c.y < lo.y ? lo.y : (c.y > hi.y ? hi.y : c.y);
    const double qz = c.z < lo.z ? lo.z : (c.z > hi.z ? hi.z : c.z);
    const double dx = qx - c.x, dy = qy - c.y, dz = qz - c.z;
    return dx * dx + dy * dy + dz * dz <= r * r;
}

// Does the segment a..b meet the box lo..hi? (the slab method; t stays within 0..1)
[[nodiscard]] bool segmentBox(const glm::dvec3& a, const glm::dvec3& b, const glm::dvec3& lo, const glm::dvec3& hi)
{
    const glm::dvec3 d = b - a;
    double           tmin = 0.0, tmax = 1.0;
    for (int i = 0; i < 3; ++i)
    {
        const double ai = a[i], di = d[i];
        if (glm::abs(di) < 1e-12)
        {
            if (ai < lo[i] || ai > hi[i])
            {
                return false;
            }
            continue;
        }
        double t1 = (lo[i] - ai) / di, t2 = (hi[i] - ai) / di;
        if (t1 > t2)
        {
            const double tmp = t1;
            t1               = t2;
            t2               = tmp;
        }
        tmin = glm::max(tmin, t1);
        tmax = glm::min(tmax, t2);
        if (tmin > tmax)
        {
            return false;
        }
    }
    return true;
}

// Does the shape reach the chunk's bounds? The sphere is exact; the capsule/cylinder test the spine segment against
// the bounds grown by the radius (conservative at the corners, fine at chunk sizes), and the cylinder also clips the
// chunk to the segment's length so its ends are flat rather than rounded.
[[nodiscard]] bool reaches(const Carve& s, const glm::dvec3& lo, const glm::dvec3& hi)
{
    if (s.kind == ShapeKind::Sphere)
    {
        return sphereBox(s.a, s.radius, lo, hi);
    }
    const glm::dvec3 grow{s.radius};
    if (!segmentBox(s.a, s.b, lo - grow, hi + grow))
    {
        return false;
    }
    if (s.kind == ShapeKind::Cylinder)
    {
        const glm::dvec3 axis = s.b - s.a;
        const double     len  = glm::length(axis);
        if (len > 1e-9)
        {
            const glm::dvec3 dir    = axis / len;
            const glm::dvec3 centre = (lo + hi) * 0.5;
            const double     t      = glm::dot(centre - s.a, dir);
            const double     ext    = glm::abs(hi.x - lo.x) * glm::abs(dir.x) +
                   glm::abs(hi.y - lo.y) * glm::abs(dir.y) + glm::abs(hi.z - lo.z) * glm::abs(dir.z);
            if (t - ext > len || t + ext < 0.0)
            {
                return false; // (past a flat end)
            }
        }
    }
    return true;
}

// The shape the crosshair meets: traced to where it hits geometry (serverLine is SV_Move, so it meets the chunk
// brush models as well as the world), or 512 out in front when nothing is hit. A capsule/cylinder lies along the
// view, centred there; a sphere is that point.
[[nodiscard]] Carve carveFromView(edict_t* player, ShapeKind kind, double radius, double length)
{
    const Aim   a = aim(player);
    const glm::vec3 start{float(a.eye.x), float(a.eye.y), float(a.eye.z)};
    const glm::vec3 dir{float(a.fwd.x), float(a.fwd.y), float(a.fwd.z)};
    const trace_t   tr = worldtrace::serverLine(start, start + dir * 8192.0f, player);
    glm::dvec3      centre;
    if (tr.fraction < 1.f)
    {
        centre = glm::dvec3{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    }
    else
    {
        centre = a.eye + a.fwd * 512.0;
    }

    Carve s;
    s.kind   = kind;
    s.radius = radius;
    if (kind == ShapeKind::Sphere)
    {
        s.a = s.b = centre;
    }
    else
    {
        s.a = centre - a.fwd * (length * 0.5);
        s.b = centre + a.fwd * (length * 0.5);
    }
    return s;
}

// Remove the chunks the shape reaches (collected first: forEach must not be edited under). Returns how many went.
int carve(const Carve& s)
{
    za::Vector<int> doomed;
    brushes::forEach([&](const brushes::Brush& b) {
        glm::dvec3 lo{}, hi{};
        if (brushes::bounds(b, lo, hi) && reaches(s, lo, hi))
        {
            doomed.pushBack(b.id);
        }
    });
    int removed = 0;
    for (const int id : doomed)
    {
        if (brushes::remove(id))
        {
            ++removed;
        }
    }
    return removed;
}

[[nodiscard]] const char* shapeName(ShapeKind kind)
{
    switch (kind)
    {
        case ShapeKind::Sphere:
            return "sphere";
        case ShapeKind::Capsule:
            return "capsule";
        case ShapeKind::Cylinder:
            return "cylinder";
    }
    return "shape";
}

// The shared body of the vr_test_carve_* commands: read the radius (and length), carve the shape, report.
void carve_f(ShapeKind kind)
{
    if (!serverReady())
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
    if (!player)
    {
        Con_Printf("deform: no player\n");
        return;
    }

    double radius = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 48.0;
    if (radius < 1.0)
    {
        radius = 1.0;
    }
    double length = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 128.0;
    if (length < 1.0)
    {
        length = 1.0;
    }

    const Carve s = carveFromView(player, kind, radius, length);
    const int   removed = carve(s);
    if (kind == ShapeKind::Sphere)
    {
        Con_Printf("deform: carved %s r=%g at (%.0f %.0f %.0f) -- removed %d chunks\n", shapeName(kind), radius,
                   s.a.x, s.a.y, s.a.z, removed);
    }
    else
    {
        Con_Printf("deform: carved %s r=%g len=%g along the view -- removed %d chunks\n", shapeName(kind), radius,
                   length, removed);
    }
}

void carveSphere_f()
{
    carve_f(ShapeKind::Sphere);
}

void carveCapsule_f()
{
    carve_f(ShapeKind::Capsule);
}

void carveCylinder_f()
{
    carve_f(ShapeKind::Cylinder);
}

// vr_test_chunkwall [distance] [width] [height] [thickness] [chunk] [texture]: a wall of fine chunks raised ahead
// of the player, facing them, standing on the floor where there is one. The chunks are ordinary runtime brushes, so
// the wall is solid, lit and drawn like the map's own geometry -- and the carve commands take it apart.
void chunkWall_f()
{
    if (!serverReady())
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = progs::playerEdict();
    if (!player)
    {
        Con_Printf("deform: no player\n");
        return;
    }

    double distance = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 160.0;
    double width = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 192.0;
    double height = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 128.0;
    double thick = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 24.0;
    double chunk = Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 32.0;
    if (chunk < 4.0)
    {
        chunk = 4.0;
    }
    const char* tex = Cmd_Argc() > 6 ? Cmd_Argv(6) : brushes::currentTexture();

    const Aim   a = aim(player);
    glm::dvec3  centre = a.eye + a.fwd * distance;

    // Stand it on the floor (as vr_brush_here does): trace down from the centre.
    {
        const glm::vec3 start{float(centre.x), float(centre.y), float(centre.z)};
        const trace_t   tr = worldtrace::serverLine(start, start - glm::vec3{0.f, 0.f, 1024.f}, player);
        if (tr.fraction < 1.f && tr.plane.normal[2] > 0.999f)
        {
            centre.z = tr.plane.dist + height * 0.5;
        }
    }

    // A proper turn (det +1, so no brush comes out inside-out): local X -> side (width), local Y -> fwd
    // (thickness), local Z -> up (height). side = fwd x up makes (side, fwd, up) right-handed.
    glm::dmat3 R{};
    R[0] = a.side;
    R[1] = a.fwd;
    R[2] = glm::dvec3{0.0, 0.0, 1.0};

    const int nx = int(width / chunk);
    const int ny = int(height / chunk);
    int       made = 0;
    for (int i = 0; i < nx; ++i)
    {
        for (int j = 0; j < ny; ++j)
        {
            const glm::dvec3 lc{(i + 0.5) * chunk - width * 0.5, 0.0, (j + 0.5) * chunk - height * 0.5};
            const glm::dvec3 half{chunk * 0.5, thick * 0.5, chunk * 0.5};
            brushes::Brush   b = brushes::box(lc - half, lc + half, tex);
            brushes::rotate(b, R, glm::dvec3{0.0}, true);
            brushes::translate(b, centre);
            if (brushes::create(b) != 0)
            {
                ++made;
            }
        }
    }
    Con_Printf("deform: chunk wall -- %d chunks (%dx%d of %g, %g thick) %g ahead\n", made, nx, ny, chunk, thick,
               distance);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_test_chunkwall", chunkWall_f);
    Cmd_AddCommand("vr_test_carve_sphere", carveSphere_f);
    Cmd_AddCommand("vr_test_carve_capsule", carveCapsule_f);
    Cmd_AddCommand("vr_test_carve_cylinder", carveCylinder_f);
}

} // namespace qvr::deform