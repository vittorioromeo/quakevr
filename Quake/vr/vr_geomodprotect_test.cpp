// vr_geomodprotect_test.cpp -- protected progression's self-test (geomodprotect; vr_geomod.hpp "Protected progression";
// Misc/quakevr/geomodprotect_test.sh). vr_geomodprotect_test on|off on a map you host, vr_geomod 1, ending on
// "geomodprotect_<phase>: N passed, M failed":
//   on  -- (vr_geomod_protect 1) the map's zones listed; for the first key door, secret door, lift and train it has:
//          the nearest wall round it (world-only traces from its middle, 8 ways across), blasted three times
//          deeper and deeper (spheres r 24, detail 1, at 6, 20 and 40 units in); then a trace into it from its old
//          surface stops past the surface (the layer stripped) and no deeper than vr_geomod_protect_depth (the core),
//          on the core's texture -- never a hole.
//   off -- (vr_geomod_protect 0, a fresh load of the map) the same walls blasted the same: the trace goes deeper than
//          the depth (holes as before the protection).
//   hug -- (geomodprotect2, e1m1) the green armour room's wall he faced opens; the secret door *23's own wall doesn't.
//   extreme -- (geomodprotect2, vr_geomod 2) no zones; a key door's and a secret door's walls open; no door stays.
// `vr_geomodprotect_test look <kind>` puts the player before that kind's wall facing it (screenshots; 6: hug's wall).

#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "edict.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_hull.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomodprotect_test.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

namespace qvr::geomodprotect
{

namespace
{

// A world-only trace (the carved world as this game has it), a point.
[[nodiscard]] trace_t worldLine(const glm::dvec3& a, const glm::dvec3& b)
{
    trace_t     tr{};
    const float s[3] = {static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z)};
    const float e[3] = {static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z)};
    const float z[3] = {0.f, 0.f, 0.f};
    if (!geomodnet::worldTrace(s, z, z, e, tr))
    {
        // (no carved box reached: the map's own hull 0)
        tr          = trace_t{};
        tr.fraction = 1.f;
        tr.allsolid = true;
        VectorCopy(e, tr.endpos);
        vec3_t  p1{s[0], s[1], s[2]}, p2{e[0], e[1], e[2]};
        hull_t* h = &sv.worldmodel->hulls[0];
        (void)SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, p1, p2, &tr);
    }
    return tr;
}

// Whether world brush `brush` holds every point within `r` of p (26 ways round it): p deeper than r in that wall
// (geomodprotect2: one brush, so its own open faces -- its core's -- are as far: not a trace along its open edge).
[[nodiscard]] bool deepIn(const glm::dvec3& p, double r, int brush)
{
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            for (int zz = -1; zz <= 1; ++zz)
            {
                const glm::dvec3 d{static_cast<double>(x), static_cast<double>(y), static_cast<double>(zz)};
                const double     len = glm::length(d);
                int              c   = 0;
                const int        b   = hull::worldSolidAt(p + (len > 0.0 ? d / len * r : d), c);
                if (c != CONTENTS_SOLID || b != brush)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

[[nodiscard]] bool inside(const geomod::ProtectZone& z, const glm::dvec3& p)
{
    return p.x >= z.lo.x && p.y >= z.lo.y && p.z >= z.lo.z && p.x <= z.hi.x && p.y <= z.hi.y && p.z <= z.hi.z;
}

// The wall nearest a zone's element (its middle: the zone's less the radius) with a core behind it (breakable, solid
// all round a point a few units past the depth: not a corner the trace would run along), its point and normal; false:
// none within the zone. Traces 8 ways across (a lift's: its shaft's walls), each also moved aside up to 48 units.
// (geomodprotect2: the zone holds the blasts' whole way in, 64 units: a zone thin across its door's wall reaches its
// frame along the wall, not the walls facing it.)
bool wallOf(const geomod::ProtectZone& z, double depth, glm::dvec3& at, glm::dvec3& normal)
{
    const glm::dvec3 mid  = (z.lo + z.hi) * 0.5;
    const double     r    = za::max(z.hi.x - z.lo.x, z.hi.y - z.lo.y) * 0.5;
    double           best = 1e30;
    for (int k = 0; k < 8; ++k)
    {
        const double     yaw  = glm::radians(45.0 * k);
        const glm::dvec3 dir  = k < 8 ? glm::dvec3{glm::cos(yaw), glm::sin(yaw), 0.0} : glm::dvec3{0.0, 0.0, -1.0};
        const glm::dvec3 side = k < 8 ? glm::dvec3{-dir.y, dir.x, 0.0} : glm::dvec3{1.0, 0.0, 0.0};
        const glm::dvec3 up   = k < 8 ? glm::dvec3{0.0, 0.0, 1.0} : glm::dvec3{0.0, 1.0, 0.0};
        for (int s = 0; s < 13; ++s)
        {
            const double     a    = s == 0 ? 0.0 : 16.0 * ((s - 1) % 3 + 1) * ((s - 1) / 3 % 2 ? -1.0 : 1.0);
            const glm::dvec3 from = mid + (s == 0 ? glm::dvec3{0.0} : (s - 1) / 6 ? up * a : side * a);
            const trace_t    tr   = worldLine(from, from + dir * r);
            if (tr.allsolid || tr.startsolid || tr.fraction >= 1.f)
            {
                continue;
            }
            const double     d = tr.fraction * r + glm::length(from - mid) * 0.5;
            const glm::dvec3 n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
            const glm::dvec3 p{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
            int              contents = 0;
            const int        brush    = hull::worldSolidAt(p - n * 1.0, contents);
            if (brush < 0 || geomod::kindOf(brush) != 0 || !deepIn(p - n * (depth + 4.0), depth + 2.0, brush) ||
                tr.fraction * r <= 2.0 || d >= best || !inside(z, p - n * (depth + 4.0)) || !inside(z, p - n * 64.0))
            {
                continue; // (bedrock, the sky: never carved anyway; a corner; a nearer one found)
            }
            // In the open: 48 units clear in front of it, the brush models too (not a door's pocket, behind the door).
            float            s0[3] = {0.f, 0.f, 0.f}, s1[3] = {0.f, 0.f, 0.f};
            float            zero[3] = {0.f, 0.f, 0.f};
            const glm::dvec3 a0 = p + n * 1.0, a1 = p + n * 48.0;
            for (int c = 0; c < 3; ++c)
            {
                s0[c] = static_cast<float>(a0[c]);
                s1[c] = static_cast<float>(a1[c]);
            }
            const trace_t clear = SV_Move(s0, zero, zero, s1, MOVE_NOMONSTERS, progs::placementPlayer(Cmd_LocalSeat()));
            if (clear.startsolid || clear.fraction < 1.f)
            {
                continue;
            }
            best   = d;
            at     = p;
            normal = n;
        }
    }
    return best < 1e29;
}

// How far into the wall at `at` (normal `n`) a trace from its old surface goes now (260: through it all), and the
// texture where it stops.
double depthAt(const glm::dvec3& at, const glm::dvec3& n, char (&tex)[16])
{
    const glm::dvec3 from = at + n * 4.0;
    const trace_t    tr   = worldLine(from, at - n * 256.0);
    tex[0]                = '\0';
    if (tr.fraction >= 1.f)
    {
        return 260.0;
    }
    const glm::dvec3 end{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    const glm::dvec3 hn{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    (void)geomod::textureAt(end - hn * 0.5, hn, tex);
    return glm::dot(at - end, n);
}

constexpr geomod::ProtectKind tested[] =
    {geomod::ProtectKind::KeyDoor, geomod::ProtectKind::SecretDoor, geomod::ProtectKind::Lift, geomod::ProtectKind::Train};

// The walls the last on/off phase blasted, by kind (look's).
constexpr int kinds = static_cast<int>(geomod::ProtectKind::Count);
struct Blasted
{
    glm::dvec3 at{0.0}, n{0.0};
    bool       valid{false};
};
Blasted blasted[kinds + 1]; // seat-shared: the server's test walls, not a player's (the last: hug's armour-room wall)

// Three blasts deeper and deeper into the wall at `at` (spheres r 24 at 6, 20 and 40 units in); the pieces made.
int blastThrice(const glm::dvec3& at, const glm::dvec3& n)
{
    int made = 0;
    for (const double in : {6.0, 20.0, 40.0})
    {
        deform::Carve s;
        s.kind = deform::ShapeKind::Sphere;
        s.a = s.b = at - n * in;
        s.radius  = 24.0;
        deform::WorldCarveStats st;
        if (deform::carveWorld(s, 1, st) && st.made > 0)
        {
            made += st.made;
        }
    }
    return made;
}

// The zones holding `p`, listed on the console; how many.
int zonesAt(const za::Vector<geomod::ProtectZone>& zones, const glm::dvec3& p)
{
    int in = 0;
    for (const geomod::ProtectZone& z : zones)
    {
        if (inside(z, p))
        {
            ++in;
            Con_Printf("geomodprotect: (%.0f %.0f %.0f) in the %s *%d's zone (%.0f %.0f %.0f)..(%.0f %.0f %.0f)\n",
                       p.x,
                       p.y,
                       p.z,
                       geomod::protectKindName(z.kind),
                       z.model,
                       z.lo.x,
                       z.lo.y,
                       z.lo.z,
                       z.hi.x,
                       z.hi.y,
                       z.hi.z);
        }
    }
    return in;
}

// geomodprotect2 (his flat session 2026-12-11: "why there is a reinforced concrete wall where the green armor is ... I
// think there is a secret door on the other side ... keeping that door reinforced without it spreading to the wall in
// front"): e1m1's green armour's room, between the room he stood in (424 493 24, facing +x) and the secret door *23
// (737..751, 481..543: the lift *22 behind it). The wall he faced, blasted three times deeper, opens (no zone holds
// it); the secret door's own wall (its frame) stays protected.
void hugPhase(testkit::Tally& t, const char* name)
{
    if (q_strcasecmp(sv.name, "e1m1"))
    {
        t.check(false, name, "on e1m1");
        return;
    }
    Cvar_SetValueQuick(&vr_geomod_protect, 1.f);
    const double                          depth = vr_geomod_protect_depth.value;
    const za::Vector<geomod::ProtectZone> zones = geomod::protectedZones();
    // The armour room's near wall, as he faced it, at the armour's height (its origin 688 480 80; 24 up).
    const glm::dvec3 armour{688.0, 480.0, 104.0}, eye{424.0, 480.0, 104.0};
    const trace_t    tr = worldLine(eye, armour), back = worldLine(armour, eye);
    const glm::dvec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]},
        n{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
    const double thick = tr.fraction < 1.f && back.fraction < 1.f ? back.endpos[0] - at.x : 0.0;
    t.check(tr.fraction < 1.f && n.x < -0.9 && thick > 0.0, name, "the armour room's near wall in front of him");
    int held = 0;
    for (double in = depth + 4.0; in < thick - depth - 4.0; in += 8.0)
    {
        held += zonesAt(zones, at - n * in);
    }
    char what[128];
    q_snprintf(what, sizeof(what), "the armour room's wall (x %.0f, %.0f thick) is in no zone (%d)", at.x, thick, held);
    t.check(held == 0, name, what);
    blasted[kinds] = Blasted{at, n, true}; // (look 6: this wall)
    char tex[16];
    int  made = 0;
    for (double in = 6.0; in < thick + 20.0; in += 14.0) // (rocket after rocket into the same hole, through it)
    {
        deform::Carve s;
        s.kind = deform::ShapeKind::Sphere;
        s.a = s.b = at - n * in;
        s.radius  = 24.0;
        deform::WorldCarveStats st;
        made += deform::carveWorld(s, 1, st) ? st.made : 0;
    }
    const double  d    = depthAt(at, n, tex);
    const trace_t open = worldLine(eye, armour);
    Con_Printf(
        "geomodprotect: the armour room's wall at (%.0f %.0f %.0f), %.0f thick: carved %d pieces, now %.1f deep "
        "on %s; the armour %s\n",
        at.x,
        at.y,
        at.z,
        thick,
        made,
        d,
        tex[0] ? tex : "(nothing)",
        open.fraction >= 1.f ? "in sight" : "behind the wall still");
    q_snprintf(what, sizeof(what), "the armour room's wall carved through (%.1f deep; %.0f thick)", d, thick);
    t.check(open.fraction >= 1.f, name, what);
    // The secret door *23's own wall: still protected.
    const geomod::ProtectZone* door = nullptr;
    for (const geomod::ProtectZone& z : zones)
    {
        door = door ? door : (z.model == 23 && z.kind == geomod::ProtectKind::SecretDoor ? &z : nullptr);
    }
    // ... the wall it sits in, beside it (where it slides, y 543..605) and past that (its frame), blasted from the
    // armour room toward the lift's shaft behind it: no way through.
    t.check(door != nullptr, name, "the secret door *23's zone");
    for (const double y : {575.0, 640.0})
    {
        const glm::dvec3 from{700.0, y, 136.0}, to{830.0, y, 136.0};
        const trace_t    fr = worldLine(from, to);
        const glm::dvec3 wat{fr.endpos[0], fr.endpos[1], fr.endpos[2]},
            wn{fr.plane.normal[0], fr.plane.normal[1], fr.plane.normal[2]};
        if (fr.fraction >= 1.f || fr.startsolid || wn.x > -0.9)
        {
            q_snprintf(what, sizeof(what), "the secret door *23's wall at y %.0f in front of the armour room", y);
            t.check(false, name, what);
            continue;
        }
        blasted[static_cast<int>(geomod::ProtectKind::SecretDoor)] = Blasted{wat, wn, true};
        (void)blastThrice(wat, wn);
        const double  dd   = depthAt(wat, wn, tex);
        const trace_t shut = worldLine(from, to);
        Con_Printf("geomodprotect: the secret door *23's wall at (%.0f %.0f %.0f): now %.1f deep on %s; %s\n",
                   wat.x,
                   wat.y,
                   wat.z,
                   dd,
                   tex[0] ? tex : "(nothing)",
                   shut.fraction < 1.f ? "no way through" : "a way through");
        q_snprintf(what, sizeof(what), "the secret door *23's wall at y %.0f: no way through, on the core", y);
        t.check(shut.fraction < 1.f && !q_strcasecmp(tex, geomod::coreName), name, what);
    }
}

// geomodprotect2's Extreme (vr_geomod 2, his words: "destroy pretty much anything, even locked doors. There will be no
// reinforced concrete"): no zone kept to; the walls by the first key door and secret door (the zones Normal would
// have) blasted three times deeper open; no door group stays for its key or for being secret.
void extremePhase(testkit::Tally& t, const char* name)
{
    t.check(geomod::extreme(), name, "vr_geomod 2 (Extreme)");
    t.check(geomod::protectedZones().empty(), name, "no zones kept to");
    za::Vector<geomod::ProtectZone> zones;
    geomod::protectZones(sv.worldmodel, za::max(0.0, static_cast<double>(vr_geomod_protect_radius.value)), zones);
    const double depth = vr_geomod_protect_depth.value;
    int          walls = 0;
    for (const geomod::ProtectKind k : {geomod::ProtectKind::KeyDoor, geomod::ProtectKind::SecretDoor})
    {
        const geomod::ProtectZone* z = nullptr;
        for (const geomod::ProtectZone& c : zones)
        {
            z = z ? z : (c.kind == k ? &c : nullptr);
        }
        glm::dvec3 at{}, n{};
        if (!z || !wallOf(*z, depth, at, n))
        {
            Con_Printf("geomodprotect: no %s wall on this map\n", geomod::protectKindName(k));
            continue;
        }
        ++walls;
        blasted[static_cast<int>(k)] = Blasted{at, n, true};
        const int    made            = blastThrice(at, n);
        char         tex[16];
        const double d = depthAt(at, n, tex);
        Con_Printf("geomodprotect: extreme: %s *%d wall at (%.0f %.0f %.0f): carved %d pieces, now %.1f deep on %s\n",
                   geomod::protectKindName(k),
                   z->model,
                   at.x,
                   at.y,
                   at.z,
                   made,
                   d,
                   tex[0] ? tex : "(nothing)");
        char what[96];
        q_snprintf(what, sizeof(what), "%s: carved past the depth (%.1f > %.0f)", geomod::protectKindName(k), d, depth + 4.0);
        t.check(d > depth + 4.0 && q_strcasecmp(tex, geomod::coreName), name, what);
    }
    t.check(walls >= 1, name, "a key door's or secret door's wall found");
    za::Vector<geomoddoors::Group> gs;
    geomoddoors::groups(gs);
    int kept = 0, off = 0;
    for (const geomoddoors::Group& g : gs)
    {
        kept += g.stay == geomoddoors::Stay::Key || g.stay == geomoddoors::Stay::Secret ? 1 : 0;
        off += g.stay == geomoddoors::Stay::No ? 1 : 0;
    }
    char what[96];
    q_snprintf(what,
               sizeof(what),
               "no door stays for a key or a secret (%d do; %d of %d can come off)",
               kept,
               off,
               static_cast<int>(gs.size()));
    t.check(kept == 0 && off > 0, name, what);
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    char        name[64];
    q_snprintf(name, sizeof(name), "geomodprotect_%s", phase);
    testkit::Tally t;
    if (!sv.active || !progs::placementPlayer(Cmd_LocalSeat()) || !geomod::enabled())
    {
        Con_Printf("vr_geomodprotect_test on|off|hug|extreme|look <kind>: a game you host, vr_geomod 1\n");
        t.check(false, name, "no hosted game with vr_geomod 1");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    if (!strcmp(phase, "hug"))
    {
        hugPhase(t, name);
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "extreme"))
    {
        extremePhase(t, name);
        t.verdict(name);
        return;
    }
    const bool on = !strcmp(phase, "on");
    if (!strcmp(phase, "look"))
    {
        const int  k     = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
        const bool found = k >= 0 && k <= kinds && blasted[k].valid;
        if (found)
        {
            // (as far out from it as there is room, up to 96)
            const glm::dvec3 at = blasted[k].at, n = blasted[k].n;
            const trace_t    tr   = worldLine(at + n * 2.0, at + n * 98.0);
            const double     room = za::max(24.0, tr.fraction * 96.0 - 12.0);
            const double     side = Cmd_Argc() > 3 ? atof(Cmd_Argv(3)) : 0.0; // (along the wall: look <kind> <side>)
            const glm::dvec3 eye  = at + n * room + glm::dvec3{-n.y, n.x, 0.0} * side;
            const glm::dvec3 view = at - eye;
            edict_t*         pl   = progs::placementPlayer(Cmd_LocalSeat());
            pl->v.origin[0]       = static_cast<float>(eye.x);
            pl->v.origin[1]       = static_cast<float>(eye.y);
            pl->v.origin[2]       = static_cast<float>(eye.z - 22.0);
            pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
            pl->v.angles[1] = pl->v.v_angle[1] = static_cast<float>(glm::degrees(glm::atan(view.y, view.x)));
            pl->v.angles[0] = pl->v.v_angle[0] = 0.f;
            pl->v.fixangle                     = 1.f;
            SV_LinkEdict(pl, false);
        }
        t.check(found, name, "the kind's blasted wall (an on or off phase first)");
        t.verdict(name);
        return;
    }
    if (!on && strcmp(phase, "off"))
    {
        Con_Printf("vr_geomodprotect_test on|off|look <kind>\n");
        t.check(false, name, "no such phase");
        t.verdict(name);
        return;
    }
    Cvar_SetValueQuick(&vr_geomod_protect, on ? 1.f : 0.f);
    const double depth = vr_geomod_protect_depth.value;
    // The zones (the same list with the protection off: listed to find the same walls).
    Cvar_SetValueQuick(&vr_geomod_protect, 1.f);
    za::Vector<geomod::ProtectZone> zones = geomod::protectedZones();
    Cvar_SetValueQuick(&vr_geomod_protect, on ? 1.f : 0.f);
    int count[static_cast<int>(geomod::ProtectKind::Count)]{};
    for (const geomod::ProtectZone& z : zones)
    {
        ++count[static_cast<int>(z.kind)];
    }
    Con_Printf("geomodprotect: %s: %d zones (key doors %d, secret doors %d, lifts %d, trains %d, buttons %d, gates %d)\n",
               sv.name,
               static_cast<int>(zones.size()),
               count[0],
               count[1],
               count[2],
               count[3],
               count[4],
               count[5]);
    t.check(!zones.empty(), name, "the map has protected elements");
    t.check(on == !geomod::protectedZones().empty(), name, on ? "the zones kept to" : "no zones kept to (off)");
    int walls = 0;
    for (const geomod::ProtectKind k : tested)
    {
        const geomod::ProtectZone* z = nullptr;
        for (const geomod::ProtectZone& c : zones)
        {
            z = z ? z : (c.kind == k ? &c : nullptr);
        }
        glm::dvec3 at{}, n{};
        if (!z || !wallOf(*z, vr_geomod_protect_depth.value, at, n))
        {
            Con_Printf("geomodprotect: no %s wall on this map\n", geomod::protectKindName(k));
            continue;
        }
        ++walls;
        blasted[static_cast<int>(k)] = Blasted{at, n, true};
        char before[16];
        (void)depthAt(at, n, before);
        if (on)
        {
            for (const double in : {1.0, depth + 2.0, 30.0})
            {
                geomod::protectProbe(at - n * in); // (what the wall is made of there: the log's)
            }
        }
        int made = 0;
        for (const double in : {6.0, 20.0, 40.0})
        {
            deform::Carve s;
            s.kind = deform::ShapeKind::Sphere;
            s.a = s.b = at - n * in;
            s.radius  = 24.0;
            deform::WorldCarveStats st;
            if (deform::carveWorld(s, 1, st) && st.made > 0)
            {
                made += st.made;
            }
        }
        char         tex[16];
        const double d = depthAt(at, n, tex);
        Con_Printf(
            "geomodprotect: %s *%d wall at (%.0f %.0f %.0f) n (%.2f %.2f %.2f), was %s: carved %d pieces, now %.1f "
            "deep on %s\n",
            geomod::protectKindName(k),
            z->model,
            at.x,
            at.y,
            at.z,
            n.x,
            n.y,
            n.z,
            before,
            made,
            d,
            tex[0] ? tex : "(nothing)");
        char what[96];
        if (on)
        {
            q_snprintf(what, sizeof(what), "%s: no hole (%.1f <= %.0f deep)", geomod::protectKindName(k), d, depth + 1.5);
            t.check(d <= depth + 1.5, name, what);
            q_snprintf(what, sizeof(what), "%s: the surface layer stripped (%.1f > 1)", geomod::protectKindName(k), d);
            t.check(d > 1.0, name, what);
            q_snprintf(what, sizeof(what), "%s: the core's look under it", geomod::protectKindName(k));
            t.check(!q_strcasecmp(tex, geomod::coreName), name, what);
        }
        else
        {
            q_snprintf(what, sizeof(what), "%s: carved past the depth (%.1f > %.0f)", geomod::protectKindName(k), d, depth + 4.0);
            t.check(d > depth + 4.0, name, what);
        }
    }
    t.check(walls >= 2, name, "two kinds' walls found at least");
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodprotect_test", test_f);
}

} // namespace qvr::geomodprotect
