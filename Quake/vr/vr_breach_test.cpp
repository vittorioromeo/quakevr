// Geometry and gameplay regression cases for combat destruction. See Misc/quakevr/breach_test.sh.
#include "q_types.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "sys.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "vr_blastcarve.hpp"
#include "vr_breach.hpp"
#include "vr_entref.hpp"
#include "vr_geom.hpp"
#include "vr_brushes.hpp"
#include "vr_deform.hpp"
#include "vr_debris.hpp"
#include "vr_geomod.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_shared_world.hpp"
#include "vr_trace_server.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <string.h>

namespace qvr::geomodx
{
// A missile the player's main hand fires (`fn`: W_FireRocket, W_FireGrenade, W_FireSuperSpikes), as its trigger would; null: none made.
edict_t* fireMissile(edict_t* player, const char* fn)
{
    const func_t f = progs::findFunction(fn);
    if (!f)
    {
        return nullptr;
    }
    za::Vector<int> before;
    for (int i = 1; i < progs::serverEdictCount(); ++i)
    {
        if (!EDICT_NUM(i)->free && EDICT_NUM(i)->v.owner == EDICT_TO_PROG(player))
        {
            before.pushBack(i);
        }
    }
    progs::syncGameTime();
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_FLOAT(OFS_PARM0)     = 1.f; // (HAND_MAIN)
    PR_ExecuteProgram(f);
    for (int i = progs::serverEdictCount() - 1; i >= 1; --i)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.owner != EDICT_TO_PROG(player) || !e->v.touch)
        {
            continue;
        }
        bool old = false;
        for (const int b : before)
        {
            old = old || b == i;
        }
        if (!old)
        {
            return e;
        }
    }
    return nullptr;
}

namespace
{
using blastcarve::Material;
using blastcarve::Plan;

bool sameTool(const Plan& a, const Plan& b)
{
    if (a.lo != b.lo || a.hi != b.hi || a.facets.size() != b.facets.size() || a.shape.kind != b.shape.kind ||
        a.shape.radius != b.shape.radius || a.seed != b.seed)
        return false;
    for (za::SizeT i = 0; i < a.facets.size(); ++i)
        if (a.facets[i].n != b.facets[i].n || a.facets[i].d != b.facets[i].d)
            return false;
    return true;
}

bool inside(const Plan& p, const glm::dvec3& at)
{
    const auto      outside = [&](za::SizeT i) { return glm::dot(at, p.facets[i].n) > p.facets[i].d; };
    const za::SizeT stride  = p.shape.kind == deform::ShapeKind::Courses     ? 3
                              : p.shape.kind == deform::ShapeKind::Splinters ? 2
                                                                             : 0;
    const auto      count   = p.facets.size() - 2 * stride;
    for (za::SizeT i = 0; i < count; ++i)
        if (outside(i))
            return false;
    for (za::SizeT i = count; i < p.facets.size(); i += stride)
        for (za::SizeT j = i + 1; j < i + stride; ++j)
            if (outside(i) && outside(j))
                return false;
    return true;
}

void fractures(testkit::Tally& t, const char* name)
{
    const auto       check = t.named(name);
    const glm::dvec3 at{32, 0, 0}, normal{0, -1, 0};
    brushes::Face    face;
    face.vAxis       = {0, 0, 1};
    const auto tool  = [&](Material m, double r = 0.6) { return blastcarve::plan(at, normal, 36., r, m, face); };
    const auto plain = tool(Material::Unknown, 0.0);
    for (int i = 0; i < static_cast<int>(Material::Count); ++i)
    {
        const auto m = static_cast<Material>(i);
        const auto p = tool(m);
        check(sameTool(p, tool(m)), "same texture and position make identical planes");
        check(sameTool(plain, tool(m, 0.0)), "smooth mode preserves the plain crater");
        check(p.facets.size() >= 8 && p.facets.size() <= 24, "bounded plane count");
        check(inside(p, at - normal * 8.0), "the opening reaches the struck point");
        check(sameTool(p, tool(Material::Stone)) == (m == Material::Unknown || m == Material::Stone),
              "only unclassified walls use the original stone fracture");
        for (const auto& f : p.facets)
            check(glm::abs(glm::length(f.n) - 1.0) < 1e-8, "unit half-space normals");
    }
    const glm::dvec3 up{0, 0, 1};
    const auto       floor = blastcarve::plan(at, up, 36., 0.6);
    for (int i = 0; i < static_cast<int>(Material::Count); ++i)
        check(sameTool(floor, blastcarve::plan(at, up, 36., 0.6, static_cast<Material>(i), face)),
              "floors have sloping sides");
    const auto u = face.uAxis, v = face.vAxis;
    const auto wood = tool(Material::Wood);
    const auto pane = tool(Material::Glass);
    check(pane.shape.kind == deform::ShapeKind::Splinters && pane.facets.size() == 14, "glass has two attached shards");
    check(inside(pane, at - normal) && inside(pane, at - normal * 16.), "shards leave an open centre");
    const auto along = at - normal + u * 39.0, across = at - normal + v * 39.0;
    check(inside(wood, along) && !inside(wood, across), "long cut along the timber");
    face.uAxis        = v;
    face.vAxis        = -u;
    const auto turned = tool(Material::Wood);
    check(!inside(turned, along) && inside(turned, across), "split rotates with texture coordinates");
    const auto brick = tool(Material::Brick);
    // The cap's four widest corners are at the ends of the middle courses.
    const auto shallow = blastcarve::chip(at, normal, -normal, 36., 3., false, 0.6, Material::Brick, face);
    for (double dx : {-1., 1.})
        for (double dz : {-1., 1.})
        {
            // The seeded chips move both boundaries. Intersect the actual planes at the front cap.
            const auto extent = [&](int i, const glm::dvec3& axis)
            {
                const auto& f = shallow.facets[i];
                return (f.d - glm::dot(f.n, at + normal)) / glm::dot(f.n, axis) - 0.001;
            };
            const auto corner = at + normal + v * dx * extent(dx < 0 ? 2 : 3, v * dx) +
                                u * dz * extent(dz < 0 ? 9 : 6, u * dz);
            check(inside(shallow, corner) && glm::distance(corner, at) < shallow.shape.radius,
                  "brick promotion includes protruding trim");
        }
    const auto wall    = brushes::box(at - glm::dvec3{96, 0, 96}, at + glm::dvec3{96, 16, 96}, "brick");
    auto       parts   = deform::decomposeChunk(wall, brick.facets, "brick", brick.shape.kind);
    const auto remains = [&](const glm::dvec3& x)
    {
        for (const auto& b : parts)
        {
            bool in = true;
            for (const auto& f : b.faces)
                in = in && glm::dot(x, f.normal) <= f.dist;
            if (in)
                return true;
        }
        return false;
    };
    check(brick.shape.kind == deform::ShapeKind::Courses && parts.size() == 8, "brick wall has four real corners");
    check(!remains(at - normal + v * 40.0) && remains(at - normal + v * 40.0 + u * 24.0), "middle course is wider");
    check(remains(at - normal + v * 24.0 + u * 24.0) != remains(at - normal + v * 24.0 - u * 24.0),
          "staggered vertical joints");
    parts = deform::decomposeChunk(wall, wood.facets, "wood", wood.shape.kind);
    int  slivers[2]{};
    bool matches = true;
    for (int x = -56; x <= 56; ++x)
        for (int z = -24; z <= 24; ++z)
        {
            const auto point = at - normal + u * double(x) + v * double(z);
            const bool solid = remains(point);
            matches          = matches && solid != inside(wood, point);
            bool core        = true;
            for (int j = 0; j < 10; ++j)
                core = core && glm::dot(point, wood.facets[j].n) < wood.facets[j].d;
            if (solid && core)
                ++slivers[x > 0];
        }
    check(wood.shape.kind == deform::ShapeKind::Splinters && slivers[0] && slivers[1], "two solid teeth in the cut");
    check(matches && !remains(at - normal), "timber collision matches the split, including its open centre");
    // Broad-phase bounds include the edge of a nearby block, but a tapered
    // shot passes beside it. The caps alone would split that block in three.
    const auto nearMiss = blastcarve::chip(at, normal, -normal, 6., 12., false, 0., Material::Metal, face);
    const auto beside   = brushes::box(at + glm::dvec3{5., -2., 5.}, at + glm::dvec3{24., 16., 21.}, "stone");
    parts               = deform::decomposeChunk(beside, nearMiss.facets, "stone", nearMiss.shape.kind);
    check(parts.size() == 1 && remains(at + glm::dvec3{10., 4., 9.}), "a near miss keeps one whole block");
    // Shave a corner off a pillar already at the brush face limit. The chip adds a
    // plane while leaving every original face with area. The whole rest must survive.
    brushes::Brush pillar;
    for (int i = 0; i < brushes::maxFaces; ++i)
    {
        brushes::Face side;
        side.dist = 32.;
        if (i < 2)
        {
            side.normal = {0., 0., i ? 1. : -1.};
        }
        else
        {
            side.normal.z = 0.;
            geom::portableSinCos(6.283185307179586 * (i - 2) / (brushes::maxFaces - 2), side.normal.y, side.normal.x);
        }
        brushes::defaultAlignment(side);
        pillar.faces.pushBack(side);
    }
    const auto                     diagonal = glm::normalize(glm::dvec3{1., 0., 1.});
    za::Vector<deform::FacetPlane> corner;
    corner.pushBack({diagonal, -56. * diagonal.x});
    for (const auto& f : brushes::box(glm::dvec3{-40.}, glm::dvec3{40.}, "stone").faces)
        corner.pushBack({f.normal, f.dist});
    parts = deform::decomposeChunk(pillar, corner, "stone");
    check(remains({0., 0., 0.}) && remains({-27., 0., -27.}) && !remains({-29., 0., -29.}),
          "a nick cannot erase a many-sided pillar");
    for (const auto& part : parts)
        check(!brushes::invalid(part), "pillar pieces fit the brush limits");
    // Splitting the tallest axis again and again would keep the same 14 sides: once, off its long top, is enough.
    pillar.faces[1].dist = 2048.;
    parts                = deform::decomposeChunk(pillar, corner, "stone");
    check(parts.size() <= 3 && remains({0., 0., 2047.}) && !remains({-29., 0., -29.}),
          "a tall pillar needs only one split across the sides");
    for (int i = 0; i < 12; ++i)
    {
        const auto dir  = glm::normalize(glm::dvec3{(i - 5) * 0.17, 1.0, i * 0.05});
        const auto side = glm::normalize(glm::cross(normal, dir));
        const auto bore = blastcarve::chip(at, normal, dir, 6., 24., true, 0., Material::Metal, face);
        check(inside(bore, at + dir * 23.9) && !inside(bore, at + dir * 24.1), "angled bore ends at its cap");
        check(!inside(bore, at + side * 7.5) && inside(bore, at + dir * 23.9 + side * 7.5), "exit wider than entry");
        const auto pit = blastcarve::chip(at, normal, dir, 6., 24., false, 0., Material::Metal, face);
        check(inside(pit, at + side * 5.) && !inside(pit, at + dir * 23.9 + side * 5.), "blind pit tapers inward");
        glm::dvec3 lo{}, hi{};
        deform::shapeBounds(bore.shape, lo, hi);
        brushes::Brush hull;
        for (const auto& f : bore.facets)
        {
            brushes::Face plane;
            plane.normal = f.n;
            plane.dist   = f.d;
            hull.faces.pushBack(plane);
        }
        bool held = true;
        brushes::forEachPolygon(hull,
                                [&](int, const glm::dvec3* points, int n)
        {
            for (int j = 0; j < n; ++j)
                held = held && glm::clamp(points[j], lo, hi) == points[j] &&
                       glm::clamp(points[j], bore.lo, bore.hi) == points[j];
        });
        check(held, "promotion covers every vertex");
        check((bore.hi.y - bore.lo.y) < 26. && bore.lo.y < 0., "bore does not promote the exit diameter past both caps");
    }
}

// vr_breach_test strike axe 20 1 x y z dx dy dz. A real line through the current collision world.
// 'fire' launches an actual super nail, then places it on the same line like geomodx's rocket fixture.
glm::vec3 argVec(int i)
{
    return glm::vec3{Q_atof(Cmd_Argv(i)), Q_atof(Cmd_Argv(i + 1)), Q_atof(Cmd_Argv(i + 2))};
}

void strike(testkit::Tally& t, const char* name, bool fire)
{
    using breach::Weapon;
    const auto check = t.named(name);
    if (!check(Cmd_Argc() >= 11, "strike <weapon> <damage> <count> <from> <direction>"))
        return;
    const glm::vec3 from = argVec(5), v = argVec(8);
    auto*           player = progs::placementPlayer(Cmd_LocalSeat());
    if (!check(player && glm::length(v) > 0.1f, "a player and a direction"))
        return;
    const auto dir  = glm::normalize(v);
    const auto line = worldtrace::serverLine(from, from + dir * breach::beamReach, player);
    if (!check(line.fraction < 1.f && !line.startsolid && line.ent, "the current surface"))
        return;
    const auto at = geom::vec(line.endpos);
    const auto n  = geom::vec(line.plane.normal);
    char       texture[16]{};
    (void)geomod::textureAt(glm::dvec3{at}, glm::dvec3{n}, texture);
    Con_Printf("breach: hit %s at %.2f %.2f %.2f normal %.2f %.2f %.2f ent %d\n",
               texture,
               at.x,
               at.y,
               at.z,
               n.x,
               n.y,
               n.z,
               NUM_FOR_EDICT(line.ent));
    if (fire)
    {
        auto* missile = fireMissile(player, "W_FireSuperSpikes");
        if (!check(missile != nullptr, "a super nail fired"))
            return;
        for (int i = 0; i < 3; ++i)
        {
            missile->v.origin[i]   = from[i];
            missile->v.velocity[i] = dir[i] * 1000.f;
        }
        SV_LinkEdict(missile, false);
        return;
    }
    const char* weapons[] = {"pellet", "nail", "super", "bolt", "axe", "blade", "blunt"};
    int         which     = -1;
    for (int i = 0; i < 7; ++i)
        if (!strcmp(Cmd_Argv(2), weapons[i]))
            which = i;
    const int   count   = Q_atoi(Cmd_Argv(4));
    const float damage  = Q_atof(Cmd_Argv(3));
    const bool  quad    = !strcmp(Cmd_Argv(11), "quad");
    const bool  monster = !strcmp(Cmd_Argv(11), "monster");
    if (!check(which >= 0 && count > 0 && count <= 32768, "weapon and count"))
        return;
    auto* shooter = !strcmp(Cmd_Argv(11), "trap") ? EDICT_NUM(0) : player;
    if (monster)
    {
        if (!check(which == 0 && progs::spareEdicts() > 64, "monster pellets"))
            return;
        shooter          = ED_Alloc();
        shooter->v.flags = FL_MONSTER;
    }
    const double start = Sys_DoubleTime();
    for (int i = 0; i < count; ++i)
        breach::hit(static_cast<Weapon>(which), shooter, line.ent, at, n, at - from, damage, quad);
    if (monster)
        ED_Free(shooter);
    if (count > 256)
        Con_Printf("breach: %d contacts, %.3f us each\n", count, (Sys_DoubleTime() - start) * 1e6 / count);
}

void status(testkit::Tally& t, const char* name)
{
    const auto s = breach::stats();
    Con_Printf("breach: %d hits, %d spots, %d queued, %d cuts, %d exits, %d continued, %d refused, depth %.2f radius %.2f residual %.2f\n",
               s.hits,
               s.spots,
               s.queued,
               s.cuts,
               s.exits,
               s.continued,
               s.refused,
               s.lastDepth,
               s.lastRadius,
               s.lastDamage);
    const int   values[] = {s.hits, s.cuts, s.exits, s.continued, s.refused};
    const char* what[]   = {"hits", "cuts", "exits", "shots continued", "refused"};
    for (int i = 0; i < 5 && i + 2 < Cmd_Argc(); ++i)
        t.check(Q_atoi(Cmd_Argv(i + 2)) == values[i], name, what[i]);
    t.check(s.continued <= s.exits && s.exits <= s.cuts && s.cuts <= s.queued, name, "only published holes pass shots");
}

seat::SharedWorld<EntRef, seat::Replication::Authoritative> dummy{"breach test target"};
void                                                        target(testkit::Tally& t, const char* name)
{
    if (!t.check(Cmd_Argc() == 5 && progs::spareEdicts() > 64, name, "target <position>"))
        return;
    if (edict_t* previous = dummy.get().get())
        ED_Free(previous);
    auto*      e    = ED_Alloc();
    const auto at   = argVec(2);
    e->v.movetype   = MOVETYPE_NONE;
    e->v.solid      = SOLID_BBOX;
    e->v.health     = 1000.f;
    e->v.takedamage = DAMAGE_YES;
    for (int i = 0; i < 3; ++i)
    {
        e->v.origin[i] = at[i];
        e->v.mins[i]   = -6.f;
        e->v.maxs[i]   = 6.f;
        e->v.size[i]   = 12.f;
    }
    SV_LinkEdict(e, false);
    dummy.get() = EntRef{e};
}

void hurt(testkit::Tally& t, const char* name)
{
    auto* e = dummy.get().get();
    if (!t.check(Cmd_Argc() == 4 && e, name, "hurt <min> <max> with a target"))
        return;
    const float taken = 1000.f - e->v.health;
    Con_Printf("breach: target took %.2f\n", taken);
    t.check(taken >= Q_atof(Cmd_Argv(2)) && taken <= Q_atof(Cmd_Argv(3)), name, "actual damage behind cover");
    ED_Free(e);
}

void loose(testkit::Tally& t, const char* name)
{
    int count = 0;
    for (int i = 0; i < debris::looseLimit; ++i)
    {
        if (auto* e = debris::looseAt(i))
        {
            ++count;
            Con_Printf("breach: prop %d %s ent %d at %.1f %.1f %.1f\n",
                       i,
                       PR_GetString(e->v.classname),
                       NUM_FOR_EDICT(e),
                       e->v.origin[0],
                       e->v.origin[1],
                       e->v.origin[2]);
            t.check(progs::fieldFloatOr(e, progs::fields().vr_rigid, 0.f) <= 1.f && static_cast<int>(e->v.solid) != SOLID_BBOX,
                    name,
                    "never blocks movement");
        }
    }
    Con_Printf("breach: %d loose props\n", count);
    t.check(count <= debris::looseLimit, name, "prop cap");
    if (Cmd_Argc() > 2)
        t.check(count == Q_atoi(Cmd_Argv(2)), name, "props in play");
}

// Pick up a piece from a published edit using the carry code and throw it down a known line.
void toss(testkit::Tally& t, const char* name)
{
    auto*      player  = progs::placementPlayer(Cmd_LocalSeat());
    auto*      prop    = debris::looseAt(Q_atoi(Cmd_Argv(2)));
    const auto start   = progs::findFunction("VR_Carry_Start");
    const auto release = progs::findFunction("VR_Carry_Release");
    const auto launch  = progs::findFunction("VR_Carry_Throw");
    if (!t.check(Cmd_Argc() == 9 && player && prop && start && release && launch, name, "toss <slot> <position> <velocity>"))
        return;
    const auto& fields  = progs::fields();
    const auto  carrier = [&] { return progs::fieldInt(prop, fields.carry_player); };
    if (!t.check(fields.carry_player >= 0 && !carrier(), name, "free prop"))
        return;
    const int self = pr_global_struct->self, other = pr_global_struct->other;
    progs::syncGameTime();
    const int owner = EDICT_TO_PROG(player), item = EDICT_TO_PROG(prop);
    pr_global_struct->self = owner;
    G_INT(OFS_PARM0)       = owner;
    G_FLOAT(OFS_PARM1)     = 1.f;
    G_INT(OFS_PARM2)       = item;
    PR_ExecuteProgram(start);
    t.check(carrier() == owner && static_cast<int>(prop->v.solid) == SOLID_NOT, name, "held in the main hand");
    pr_global_struct->self = owner;
    G_FLOAT(OFS_PARM0)     = 1.f;
    G_INT(OFS_PARM1)       = item;
    PR_ExecuteProgram(release);
    t.check(!carrier() && static_cast<int>(prop->v.movetype) == MOVETYPE_TOSS, name, "released into physics");
    geom::store(argVec(3), prop->v.origin);
    pr_global_struct->self = owner;
    // The QC signature takes the thrower as self.
    G_INT(OFS_PARM0) = item;
    progs::setVecParm(OFS_PARM1, argVec(6));
    PR_ExecuteProgram(launch);
    SV_LinkEdict(prop, false);
    t.check(prop->v.owner == owner, name, "armed by a fast throw");
    pr_global_struct->self  = self;
    pr_global_struct->other = other;
}

void probe(testkit::Tally& t, const char* name)
{
    if (!t.check(Cmd_Argc() >= 10, name, "probe <from> <to> <min travel> <max travel>"))
        return;
    const auto from = argVec(2), to = argVec(5);
    auto*      player = progs::placementPlayer(Cmd_LocalSeat());
    auto       tr     = worldtrace::serverLine(from, to, player);
    // Use this player's actual standing hull, including any VR hull adjustment.
    if (!strcmp(Cmd_Argv(10), "player"))
    {
        if (!t.check(player != nullptr, name, "a player to move"))
            return;
        tr = worldtrace::serverBox(from, to, player->v.mins, player->v.maxs, player, MOVE_NORMAL);
    }
    const float distance = tr.startsolid ? 0.f : glm::length(to - from) * tr.fraction;
    Con_Printf("breach: travel %.3f, entity %d, normal %.2f %.2f %.2f\n",
               distance,
               tr.ent ? NUM_FOR_EDICT(tr.ent) : -1,
               tr.plane.normal[0],
               tr.plane.normal[1],
               tr.plane.normal[2]);
    t.check(distance >= Q_atof(Cmd_Argv(8)) && distance <= Q_atof(Cmd_Argv(9)), name, "actual line travel");
}
} // namespace

QVR_DEBUG_CMD void breachTest()
{
    if (!progs::serverReady() || Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_breach_test <phase> (a local game)\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           phase = Cmd_Argv(1);
    char                  name[64];
    q_snprintf(name, sizeof(name), "breach_%s", phase);
    testkit::Tally t;
    if (!strcmp(phase, "fractures"))
        fractures(t, name);
    else if (!strcmp(phase, "strike") || !strcmp(phase, "fire"))
        strike(t, name, !strcmp(phase, "fire"));
    else if (!strcmp(phase, "check"))
        status(t, name);
    else if (!strcmp(phase, "loose"))
        loose(t, name);
    else if (!strcmp(phase, "toss"))
        toss(t, name);
    else if (!strcmp(phase, "target"))
        target(t, name);
    else if (!strcmp(phase, "hurt"))
        hurt(t, name);
    else if (!strcmp(phase, "probe"))
        probe(t, name);
    else
        t.check(false, name, "known test phase");
    t.verdict(name);
}
} // namespace qvr::geomodx
