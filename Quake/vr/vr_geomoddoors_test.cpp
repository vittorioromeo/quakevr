// vr_geomoddoors_test.cpp -- doors blown off their hinges: the self-test (geomoddoors; Misc/quakevr/geomoddoors_test.sh).
// vr_geomoddoors_test <phase> on e1m1 (vr_geomod 1), each phase ending on "geomoddoors_<phase>: N passed, M failed":
//   before  -- which doors can come off: the first double door (*1, *2) and three more; the rising pillar (*3), the slime
//              bridge (*15, open air over it) are no door panels, the secret doors (*10 ...) stay, the lift (*8), the spikes (*34
//              ...) are too small; a player's box can't pass the first double door. A trigger_counter (count 5) is made
//              its master's target: what it fires is counted.
//   key     -- the door *17 given a key (vr_itemId) for a moment: a blast of 500 at it leaves it standing; taken away.
//   blast   -- a rocket's blast (120) 8 units before the first double door: both pieces off at the frame's end (inert:
//              not solid, not drawn, used no more), two bodies (Box3D props) of their models thrown away from the blast,
//              the counter used once (5 -> 4); the doorway passes a player's box both ways; a second blast there does
//              nothing more (the counter still 4). The bodies watched (geomoddoors: bodies at rest).
//   rest    -- the bodies at rest away from the doorway, inside the map.
//   frame   -- the door *38's frame carved: its top first (under vr_geomod_door_frame: it stays), then its sides (over:
//              it falls out at the frame check, one body, its counter of fell 1).
//   loaded  -- after save and load: the first double door and *38 still off (no solid entity draws their models), their
//              bodies there and Box3D's props again.
//   keyreal -- (any map) the first door needing a key there: the blow command and a blast of 500 leave it standing.

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "Zancle/Container/Vector.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomoddoors_test.hpp"

namespace qvr::geomoddoors
{

namespace
{

constexpr const char* counterName = "gmdoors_counter";

// The group whose master draws `model` ("*1"); null if none stands.
[[nodiscard]] const Group* groupOf(const za::Vector<Group>& gs, const char* model)
{
    for (const Group& g : gs)
    {
        if (!strcmp(PR_GetString(EDICT_NUM(g.master)->v.model), model))
        {
            return &g;
        }
    }
    return nullptr;
}

// The entities drawing brush model `model` ("*1"): standing doors (SOLID_BSP) and bodies.
void drawers(const char* model, int& doors, int& bodies, edict_t** body)
{
    doors = bodies = 0;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (!e->v.modelindex || strcmp(PR_GetString(e->v.model), model) != 0)
        {
            return;
        }
        if (static_cast<int>(e->v.solid) == SOLID_BSP)
        {
            doors++;
        }
        if (isBody(e))
        {
            bodies++;
            if (body)
            {
                *body = e;
            }
        }
    });
}

[[nodiscard]] float counterCount()
{
    const int ofs = progs::fields().count;
    float     out = -1.f;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (ofs >= 0 && !strcmp(PR_GetString(e->v.targetname), counterName))
        {
            out = progs::fieldFloat(e, ofs);
        }
    });
    return out;
}

// Whether Quake's player box passes from `a` to `b` (the world and the solid entities, the player passed).
[[nodiscard]] bool boxPasses(const glm::vec3& a, const glm::vec3& b, edict_t* pl)
{
    vec3_t        s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    const trace_t tr = SV_Move(s, mins, maxs, e, MOVE_NORMAL, pl);
    return !tr.startsolid && !tr.allsolid && tr.fraction >= 1.f;
}

// The doorway of `g`: points 40 units before and behind its middle, a player's height over its floor.
void doorway(const Group& g, glm::vec3& a, glm::vec3& b)
{
    glm::vec3 c = (g.lo + g.hi) * 0.5f;
    c.z         = g.lo.z + 25.f;
    a = b = c;
    a[g.thin] -= 40.f;
    b[g.thin] += 40.f;
}

// A blast of `damage` at `at` (a rocket by the player): blastcarve::blast's, its doors' step at once.
void blastAt(const glm::vec3& at, float damage, edict_t* pl)
{
    edict_t* e = ED_Alloc();
    geom::store(at, e->v.origin);
    e->v.owner = EDICT_TO_PROG(pl);
    SV_LinkEdict(e, false);
    (void)blastcarve::blast(e, damage, qcvm->edicts);
    ED_Free(e);
    serverFrame();
}

// Group `g`'s first piece's blast spot: 8 units before its face on its open side, half way up.
[[nodiscard]] glm::vec3 blastSpot(const Group& g)
{
    glm::vec3 c = (g.lo + g.hi) * 0.5f;
    c.z         = g.lo.z + 48.f;
    glm::vec3 a = c, b = c;
    a[g.thin] = g.lo[g.thin] - 8.f;
    b[g.thin] = g.hi[g.thin] + 8.f;
    vec3_t pa{a.x, a.y, a.z};
    return SV_PointContents(pa) == CONTENTS_EMPTY ? a : b;
}

// The model names of the pieces of group `g`.
[[nodiscard]] const char* pieceModel(const Group& g, int i)
{
    return PR_GetString(EDICT_NUM(g.pieces[i])->v.model);
}

[[nodiscard]] bool carve(const deform::Carve& s, const char* what)
{
    deform::WorldCarveStats st;
    const bool              ok = deform::carveWorld(s, 2, st) && st.made > 0;
    Con_Printf("geomoddoors: carved %s: %d promoted, %d cut, %d made\n", what, st.promoted, st.cut, st.made);
    return ok;
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    char        name[64];
    q_snprintf(name, sizeof(name), "geomoddoors_%s", phase);
    testkit::Tally t;
    const bool     anyMap = !strcmp(phase, "keyreal");
    if (!sv.active || !progs::localPlayer() || (!anyMap && strcmp(sv.name, "e1m1") != 0))
    {
        Con_Printf(
            "vr_geomoddoors_test before|key|blast|rest|frame|loaded|rocket|rocketcheck|keyreal: a game you host on e1m1, vr_geomod 1\n");
        t.check(false, name, "not hosting e1m1");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    edict_t*              pl = progs::localPlayer();
    za::Vector<Group>     gs;
    groups(gs);
    const Group* a = groupOf(gs, "*1");
    if (!strcmp(phase, "before"))
    {
        int off = 0;
        for (const Group& g : gs)
        {
            off += g.stay == Stay::No ? 1 : 0;
        }
        Con_Printf("geomoddoors: %d groups, %d can come off\n", static_cast<int>(gs.size()), off);
        t.check(a && a->stay == Stay::No && a->count == 2, name, "the first double door (*1, *2) can come off");
        t.check(off == 4, name, "four door groups can come off (*1, *5, *17, *38)");
        const auto stays = [&](const char* model, Stay why, const char* what)
        {
            const Group* g = groupOf(gs, model);
            t.check(g && g->stay == why, name, what);
        };
        stays("*3", Stay::Flat, "the rising pillar (*3) stays: no door panel");
        stays("*15", Stay::Flat, "the slime bridge (*15) stays");
        stays("*8", Stay::Small, "the lift (*8, 16 high) stays");
        stays("*10", Stay::Secret, "the secret door *10 stays");
        stays("*34", Stay::Small, "the trap's spike *34 stays: too small");
        if (a)
        {
            glm::vec3 p, q;
            doorway(*a, p, q);
            t.check(!boxPasses(p, q, pl), name, "a player's box can't pass the shut double door");
            // Its master's target: a counter, to count what its opening fires.
            edict_t* c = box3d::spawnClass("trigger_counter",
                                           (a->lo + a->hi) * 0.5f + glm::vec3{0.f, 0.f, 200.f},
                                           glm::vec3{0.f},
                                           nullptr,
                                           "count",
                                           5.f);
            if (c)
            {
                c->v.targetname                = PR_SetEngineString(counterName);
                EDICT_NUM(a->master)->v.target = PR_SetEngineString(counterName);
            }
            t.check(c && counterCount() == 5.f, name, "the counter made (count 5) as the door's target");
        }
        watch(true);
    }
    else if (!strcmp(phase, "key"))
    {
        const Group* g = groupOf(gs, "*17");
        t.check(g && g->stay == Stay::No, name, "the door *17 can come off");
        if (g)
        {
            const int ofs    = progs::fields().vr_itemId;
            const int master = g->master;
            for (int i = 0; i < g->count; i++)
            {
                progs::fieldFloat(EDICT_NUM(g->pieces[i]), ofs) = 1.f;
            }
            za::Vector<Group> keyed;
            groups(keyed);
            const Group* k = groupOf(keyed, "*17");
            t.check(k && k->stay == Stay::Key, name, "given a key it needs it");
            const int blown = stats().blown;
            blastAt(blastSpot(*g), 500.f, pl);
            int doors = 0, bodies = 0;
            drawers("*17", doors, bodies, nullptr);
            t.check(stats().blown == blown && doors == 1 && bodies == 0, name, "a blast of 500 leaves the key door standing");
            for (int i = 0; i < g->count; i++)
            {
                progs::fieldFloat(EDICT_NUM(g->pieces[i]), ofs) = 0.f;
            }
            (void)master;
        }
    }
    else if (!strcmp(phase, "blast"))
    {
        t.check(a != nullptr, name, "the first double door stands");
        if (a)
        {
            const Group     g    = *a;
            const glm::vec3 at   = blastSpot(g);
            const char*     m0   = pieceModel(g, 0);
            const char*     m1   = pieceModel(g, 1);
            const int       made = stats().bodies;
            blastAt(at, 120.f, pl);
            int      doors = 0, bodies = 0;
            edict_t* b0 = nullptr;
            edict_t* b1 = nullptr;
            drawers(m0, doors, bodies, &b0);
            t.check(doors == 0 && bodies == 1, name, "the first piece off: no door draws it, a body does");
            drawers(m1, doors, bodies, &b1);
            t.check(doors == 0 && bodies == 1, name, "the second piece off");
            t.check(stats().blown == 1 && stats().bodies == made + 2, name, "one group blown, two bodies");
            for (int i = 0; i < g.count; i++)
            {
                const edict_t* e = EDICT_NUM(g.pieces[i]);
                t.check(static_cast<int>(e->v.solid) == SOLID_NOT && e->v.modelindex == 0.f &&
                            static_cast<int>(e->v.movetype) == MOVETYPE_NONE,
                        name,
                        "a piece left inert (not solid, not drawn, still)");
            }
            t.check(b0 && b1 && static_cast<int>(b0->v.movetype) == MOVETYPE_BOUNCE &&
                        progs::fieldFloat(b0, progs::fields().vr_rigid) != 0.f,
                    name,
                    "the bodies are rigid bodies (Box3D's at the frame's end)");
            const glm::vec3 c    = (g.lo + g.hi) * 0.5f;
            const float     away = (c[g.thin] - at[g.thin]) * stats().lastThrow[g.thin];
            Con_Printf("geomoddoors: thrown at %.0f %.0f %.0f from %.0f %.0f %.0f\n",
                       stats().lastThrow.x,
                       stats().lastThrow.y,
                       stats().lastThrow.z,
                       at.x,
                       at.y,
                       at.z);
            t.check(away > 0.f && glm::length(stats().lastThrow) > 100.f, name, "thrown away from the blast");
            t.check(stats().fired == 1 && counterCount() == 4.f, name, "its target fired once (the counter 5 -> 4)");
            glm::vec3 p, q;
            doorway(g, p, q);
            t.check(boxPasses(p, q, pl) && boxPasses(q, p, pl), name, "a player's box passes the doorway both ways");
            blastAt(at, 120.f, pl);
            t.check(stats().fired == 1 && stats().blown == 1 && counterCount() == 4.f,
                    name,
                    "a second blast there fires nothing more");
        }
    }
    else if (!strcmp(phase, "rest"))
    {
        int      doors = 0, bodies = 0;
        edict_t* b = nullptr;
        for (const char* m : {"*1", "*2"})
        {
            drawers(m, doors, bodies, &b);
            if (!b)
            {
                t.check(false, name, "a body");
                continue;
            }
            const glm::vec3 lo = geom::vec(b->v.absmin), hi = geom::vec(b->v.absmax);
            const glm::vec3 mid = (lo + hi) * 0.5f;
            Con_Printf("geomoddoors: %s's body at rest round %.0f %.0f %.0f (box %.0f %.0f %.0f .. %.0f %.0f %.0f)\n",
                       m,
                       mid.x,
                       mid.y,
                       mid.z,
                       lo.x,
                       lo.y,
                       lo.z,
                       hi.x,
                       hi.y,
                       hi.z);
            // the double door stood at 208..256 512..640 0..128
            const bool off = mid.x < 200.f || mid.x > 264.f || hi.z - lo.z < 100.f;
            t.check(off, name, "a body at rest off the doorway (or lying down)");
            t.check(mid.z > -64.f && mid.z < 160.f, name, "a body at rest inside the map, near the floor");
            t.check((static_cast<int>(b->v.flags) & FL_ONGROUND) != 0, name, "a body asleep");
            t.check(box3d::isBox3DProp(NUM_FOR_EDICT(b)), name, "a body Box3D's prop");
        }
    }
    else if (!strcmp(phase, "frame"))
    {
        const Group* f = groupOf(gs, "*38");
        t.check(f && f->stay == Stay::No, name, "the door *38 can come off");
        if (f)
        {
            const Group g     = *f;
            const float x     = (g.lo.x + g.hi.x) * 0.5f;
            int         n     = 0;
            const float gone0 = frameGone(g, &n);
            Con_Printf("geomoddoors: *38's frame: %d points, %.0f%% gone\n", n, gone0 * 100.f);
            t.check(n >= 8 && gone0 == 0.f, name, "its frame whole");
            deform::Carve top;
            top.kind   = deform::ShapeKind::Cylinder;
            top.a      = glm::dvec3{x, g.lo.y - 16.f, g.hi.z + 8.f};
            top.b      = glm::dvec3{x, g.hi.y + 16.f, g.hi.z + 8.f};
            top.radius = 18.0;
            t.check(carve(top, "its top"), name, "its top carved");
            serverFrame();
            const float gone1 = frameGone(g, &n);
            Con_Printf("geomoddoors: *38's frame after its top: %.0f%% gone\n", gone1 * 100.f);
            int doors = 0, bodies = 0;
            drawers("*38", doors, bodies, nullptr);
            t.check(gone1 > 0.f && gone1 < static_cast<float>(vr_geomod_door_frame.value) && doors == 1 && stats().fell == 0,
                    name,
                    "the top alone: under the share, it stays");
            for (const float y : {g.lo.y - 10.f, g.hi.y + 10.f})
            {
                deform::Carve side;
                side.kind   = deform::ShapeKind::Cylinder;
                side.a      = glm::dvec3{x, y, g.lo.z + 2.f};
                side.b      = glm::dvec3{x, y, g.hi.z + 4.f};
                side.radius = 18.0;
                t.check(carve(side, "a side"), name, "a side carved");
            }
            serverFrame();
            Con_Printf("geomoddoors: *38's frame after its sides: %.0f%% gone\n", stats().lastFrameGone * 100.f);
            drawers("*38", doors, bodies, nullptr);
            t.check(stats().fell == 1 && doors == 0 && bodies == 1, name, "its sides too: it falls out (one body)");
        }
    }
    else if (!strcmp(phase, "loaded"))
    {
        for (const char* m : {"*1", "*2", "*38"})
        {
            int      doors = 0, bodies = 0;
            edict_t* b = nullptr;
            drawers(m, doors, bodies, &b);
            Con_Printf("geomoddoors: %s after the load: %d standing, %d bodies\n", m, doors, bodies);
            t.check(doors == 0 && bodies == 1, name, "still off its hinges after the load, its body there");
            t.check(b && box3d::isBox3DProp(NUM_FOR_EDICT(b)), name, "its body Box3D's again");
        }
        t.check(!groupOf(gs, "*1") && !groupOf(gs, "*38"), name, "no group of them stands");
    }
    else if (!strcmp(phase, "rocket"))
    {
        // A real rocket (W_FireRocket from the player's main hand) 96 units before the first double door's open face,
        // flying into it (the screenshots' scene: geomoddoors_shots.sh).
        const Group* g = groupOf(gs, "*1");
        t.check(g != nullptr, name, "the first double door stands");
        edict_t* r = g ? geomodx::fireMissile(pl, "W_FireRocket") : nullptr;
        t.check(r != nullptr, name, "a rocket fired");
        if (g && r)
        {
            const glm::vec3 spot = blastSpot(*g), c = (g->lo + g->hi) * 0.5f;
            glm::vec3       out{0.f};
            out[g->thin] = spot[g->thin] < c[g->thin] ? -1.f : 1.f;
            geom::store(spot + out * 96.f + glm::vec3{0.f, 0.f, 16.f}, r->v.origin);
            geom::store(-out * 1000.f, r->v.velocity);
            SV_LinkEdict(r, false);
        }
    }
    else if (!strcmp(phase, "rocketcheck"))
    {
        t.check(!groupOf(gs, "*1"), name, "the rocket blew the first double door off its hinges");
        t.check(geomoddoors::stats().blown >= 1 && geomoddoors::stats().bodies >= 2, name, "two bodies thrown");
    }
    else if (!strcmp(phase, "keyreal"))
    {
        const Group* k = nullptr;
        for (const Group& g : gs)
        {
            k = !k && g.stay == Stay::Key ? &g : k;
        }
        t.check(k != nullptr, name, "a door here needs a key");
        if (k)
        {
            const Group g = *k;
            Con_Printf("geomoddoors: key door %d (%s)\n", g.master, PR_GetString(EDICT_NUM(g.master)->v.model));
            t.check(!detach(g.master, geom::vec(pl->v.origin), 1.f, Why::Command, pl), name, "the blow command refused");
            blastAt(blastSpot(g), 500.f, pl);
            t.check(static_cast<int>(EDICT_NUM(g.master)->v.solid) == SOLID_BSP && EDICT_NUM(g.master)->v.modelindex > 0.f,
                    name,
                    "a blast of 500 leaves it standing");
        }
    }
    else
    {
        Con_Printf("vr_geomoddoors_test before|key|blast|rest|frame|loaded|keyreal\n");
        t.check(false, name, "no such phase");
    }
    t.verdict(name);
}

} // namespace

void registerTestCommands()
{
    Cmd_AddCommand("vr_geomoddoors_test", test_f);
}

} // namespace qvr::geomoddoors
