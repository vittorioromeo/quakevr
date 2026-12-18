// vr_geomoddoors_test.cpp -- doors blown off their hinges: the self-test (geomoddoors; Misc/quakevr/geomoddoors_test.sh).
// vr_geomoddoors_test <phase> on e1m1 (vr_geomod 1), each phase ending on "geomoddoors_<phase>: N passed, M failed":
//   before  -- which doors can come off: the first double door (*1, *2) and three more; the rising pillar (*3), the slime
//              bridge (*15, open air over it) are no door panels, the secret doors (*10 ...) stay, the lift (*8), the spikes (*34
//              ...) are too small; a player's box can't pass the first double door. A trigger_counter (count 5) is made
//              its master's target: what it fires is counted.
//   key     -- the door *17 given a key (vr_itemId) for a moment: a blast of 500 at it leaves it standing; taken away.
//   blast   -- two blasts (120 each) 8 units before the first double door: both leaves off after the second (inert:
//              not solid, not drawn, used no more, their sounds stopped), each broken into 6 to 8 pieces (geomoddoors2:
//              solid Box3D props of their own models) thrown away from the blast, the counter used once (5 -> 4); the
//              doorway no longer shut by the door; a third blast there does nothing more to the door (the counter
//              still 4). The pieces watched (geomoddoors: bodies at rest).
//   rest    -- the pieces at rest (on the ground, Box3D's), inside the map.
//   block   -- a resting solid piece stops a player's box and a missile's trace (Quake's collision: SOLID_BBOX).
//   rocketbit / rocketbitcheck -- a real rocket fired at it bursts on it (the blast within 64 units of it, the rocket
//              gone), not past it.
//   rebreak -- a blast at a piece breaks it again (3 or 4 pieces, solid), a blast at one of those again: the last
//              break's pieces are debris (not solid, vr_rigid 1).
//   fade    -- (once "debris gone") the debris faded and removed.
//   sound / soundoff / soundcheck -- the door *5 opened (its movement's sound playing), blown off while it moves: its
//              sound stops (svc_stopsound) and stays stopped.
//   loopuse <model> [away] / loopbreak <how> <leaf> <opening|closing> / loopcheck / loopchannels -- (any map, the sound
//              on: Misc/quakevr/doorloop_test.sh) the player walks up to a door, it is broken while it opens or
//              shuts (a rocket, a blast, the command), and this client's channels play nothing of it after; a loop
//              on any of the client's dynamic channels stops with S_StopSound.
//   frame   -- the door *38's frame carved: its top first (under vr_geomod_door_frame: it stays), then its sides (over:
//              it falls out at the frame check, in pieces, its counter of fell 1).
//   loaded  -- after save and load: the first double door and *38 still off (no solid entity draws their models), as
//              many pieces as before the save, each Box3D's prop again.
//   keyreal -- (any map) the first door needing a key there: the blow command and a blast of 500 leave it standing.

#include "q_types.h"
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec2.hpp>
#include <math.h>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "q_sound.h"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_mock.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_api_progs.h"
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_held.hpp"
#include "vr_physics.hpp"
#include "vr_physsound.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_server.hpp"
#include "vr_geomoddoors_test.hpp"

namespace qvr::geomoddoors
{

namespace
{

constexpr const char* counterName = "gmdoors_counter";

// What the phases hand on to the later ones.
struct Carry
{
    int       bit{0};  // block: the resting solid piece
    int       held{0}; // doorgrab: the piece taken or faced
    float     heldMass{0.f};
    char      heldModel[MAX_QPATH]{};
    float     massSum{0.f}; // props: the pieces' masses at 1.00x
    glm::vec3 bitAt{0.f};   // ... where it lies
    int       rocket{0};    // rocketbit: the rocket
    int       debris{0};    // rebreak: the debris made
    int       soundDoor{0}; // sound: the door *5's master
    int       pieces[maxPieces]{};
    int       pieceCount{0};
    int       savedBits{-1};                  // frame, count: the pieces before the save
    float     doorLo{0.f}, doorHi{128.f};     // the broken door's bottom and top (rest: the pieces near its floor)
    char      leaves[2][16]{};                // its leaves' models (loaded: still off)
    glm::vec3 doorBoxLo{0.f}, doorBoxHi{0.f}; // blast: the broken door's box, its thin axis (through: its doorway)
    int       doorThin{0};
    double    throughAt{0.0}; // through: when the player was stood before the doorway
    int       player{0};      // as: the player the phases act for (0: the host's own)
    int       keep[64]{};     // keepmark: the light pieces that must stay (kept)
    int       keepCount{-1};
    glm::vec3 wedgedPlayer{0.f}, wedgedThing{0.f}; // wedged: where the player and the thing were
};
Carry carry; // seat-shared: the self-test's, between its phases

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

// The standing doors (SOLID_BSP) drawing brush model `model` ("*1").
[[nodiscard]] int doorsDrawing(const char* model)
{
    int doors = 0;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (e->v.modelindex && !strcmp(PR_GetString(e->v.model), model) && static_cast<int>(e->v.solid) == SOLID_BSP)
        {
            doors++;
        }
    });
    return doors;
}

// The pieces of door *sub (0: any) after `depth` breaks (-1: any).
struct Bits
{
    int                  count{0}, solid{0}, cosmetic{0};
    za::Vector<edict_t*> all;
};
[[nodiscard]] Bits bitsOf(int sub, int depth = -1)
{
    Bits b;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        frac::Recipe r;
        if (e->free || !isBit(e) || !frac::parse(PR_GetString(e->v.model), r) || (sub && r.sub != sub) ||
            (depth >= 0 && r.depth != depth))
        {
            return;
        }
        b.count++;
        b.solid += static_cast<int>(e->v.solid) == SOLID_BBOX ? 1 : 0;
        b.cosmetic += bitCosmetic(e) ? 1 : 0;
        b.all.pushBack(e);
    });
    return b;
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

// Quake's player box moved from `a` to `b`: `type` MOVE_NORMAL (the world and the solid entities, the player passed) or
// MOVE_NOMONSTERS (the world and the doors: the pieces aside).
[[nodiscard]] trace_t boxTrace(const glm::vec3& a, const glm::vec3& b, edict_t* pl, int type = MOVE_NORMAL)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    return SV_Move(s, mins, maxs, e, type, pl);
}

// Whether it passes all the way.
[[nodiscard]] bool boxPasses(const glm::vec3& a, const glm::vec3& b, edict_t* pl, int type = MOVE_NORMAL)
{
    const trace_t tr = boxTrace(a, b, pl, type);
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

[[nodiscard]] bool carve(const deform::Carve& s, const char* what)
{
    deform::WorldCarveStats st;
    const bool              ok = deform::carveWorld(s, 2, st) && st.made > 0;
    Con_Printf("geomoddoors: carved %s: %d promoted, %d cut, %d made\n", what, st.promoted, st.cut, st.made);
    return ok;
}

[[nodiscard]] glm::vec3 middleOf(const edict_t* e)
{
    return (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) * 0.5f;
}

// A horizontal way to `e` along which a missile's trace from `reach` units out starts clear and meets it first; false:
// none of the four.
[[nodiscard]] bool clearSide(edict_t* e, edict_t* pl, float reach, glm::vec3& from)
{
    const glm::vec3 c = middleOf(e);
    for (const glm::vec3 d :
         {glm::vec3{1.f, 0.f, 0.f}, glm::vec3{-1.f, 0.f, 0.f}, glm::vec3{0.f, 1.f, 0.f}, glm::vec3{0.f, -1.f, 0.f}})
    {
        const glm::vec3 p = c + d * reach;
        vec3_t          s{p.x, p.y, p.z}, to{c.x, c.y, c.z};
        const trace_t   tr = SV_Move(s, vec3_origin, vec3_origin, to, MOVE_MISSILE, pl);
        if (!tr.startsolid && tr.ent == e)
        {
            from = p;
            return true;
        }
    }
    return false;
}

// Whether the client plays a sound on entity `num`.
[[nodiscard]] bool playing(int num)
{
    for (int i = 0; i < total_channels && i < MAX_CHANNELS; i++)
    {
        if (snd_channels[i].sfx && snd_channels[i].entnum == num)
        {
            return true;
        }
    }
    return false;
}

// The looping sounds (a sample with a cue point) the client plays on entity `num`.
[[nodiscard]] int loopsOn(int num)
{
    int loops = 0;
    for (int i = 0; i < total_channels && i < MAX_CHANNELS; i++)
    {
        if (snd_channels[i].sfx && snd_channels[i].entnum == num)
        {
            const sfxcache_t* const sc = S_LoadSound(snd_channels[i].sfx);
            loops += sc && sc->loopstart >= 0 ? 1 : 0;
        }
    }
    return loops;
}

// The player stood `away` units before door `g`'s open face, at its middle: 32 is inside its touch field (it opens as
// for a player walking up, in the server's frame: a sound started from a console command is lost, the frame's
// broadcast is cleared before the world runs), 150 is outside (it shuts again after its wait).
void standBefore(const Group& g, edict_t* pl, float away)
{
    const glm::vec3 spot = blastSpot(g), mid = (g.lo + g.hi) * 0.5f;
    glm::vec3       at = spot;
    at[g.thin] += spot[g.thin] < mid[g.thin] ? 8.f - away : away - 8.f;
    at.z = g.lo.z + 25.f;
    geom::store(at, pl->v.origin);
    VectorCopy(vec3_origin, pl->v.velocity);
    SV_LinkEdict(pl, false);
}

// doorloop: vr_geomoddoors_test loopbreak <how> <leaf> <opening|closing>: the door loopuse opened broken while it moves
// that way, by a blast before leaf <leaf> (how "blast": a rocket's or a grenade's, T_RadiusDamage's), a real rocket
// flown into it ("rocket": it bursts a frame or two later) or the command ("command"). Before it: it moves that way,
// and this client plays its movement's sound on each leaf (the sound on).
void loopBreakPhase(testkit::Tally& t, const char* name, const za::Vector<Group>& gs, edict_t* pl)
{
    const char* const how     = Cmd_Argc() > 2 ? Cmd_Argv(2) : "blast";
    const int         leaf    = Cmd_Argc() > 3 ? atoi(Cmd_Argv(3)) : 0;
    const bool        closing = Cmd_Argc() > 4 && !strcmp(Cmd_Argv(4), "closing");
    const Group*      g       = nullptr;
    for (const Group& x : gs)
    {
        g = x.master == carry.soundDoor ? &x : g;
    }
    t.check(g && leaf >= 0 && leaf < g->count, name, "the door loopuse opened stands");
    if (!g || leaf < 0 || leaf >= g->count)
    {
        return;
    }
    int moving = 0, heard = 0;
    for (int i = 0; i < g->count; i++)
    {
        edict_t* const  e    = EDICT_NUM(g->pieces[i]);
        const int       ofs  = progs::fields().pos2;
        const glm::vec3 open = ofs >= 0 ? progs::fieldVec(e, ofs) : glm::vec3{0.f};
        const float     to   = glm::dot(geom::vec(e->v.velocity), open - geom::vec(e->v.origin));
        moving += glm::length(geom::vec(e->v.velocity)) > 0.f && (to > 0.f) != closing ? 1 : 0;
        heard += loopsOn(g->pieces[i]) > 0 ? 1 : 0;
    }
    Con_Printf("geomoddoors: %s: %d of %d leaves %s, this client plays a loop on %d (sound %s)\n",
               how,
               moving,
               g->count,
               closing ? "closing" : "opening",
               heard,
               shm ? "on" : "off");
    t.check(moving == g->count, name, closing ? "every leaf is closing" : "every leaf is opening");
    t.check(!shm || heard == g->count, name, "this client plays each leaf's movement's loop");
    // (before what of the leaf still shows in its doorway: the rest is in the wall, behind it for a blast)
    const edict_t* e    = EDICT_NUM(g->pieces[leaf]);
    const int      wide = 1 - g->thin;
    glm::vec3      spot = blastSpot(*g), mid = (g->lo + g->hi) * 0.5f;
    glm::vec3      out{0.f};
    out[g->thin]       = spot[g->thin] < mid[g->thin] ? -1.f : 1.f;
    spot[wide]         = (za::max(e->v.absmin[wide], g->lo[wide]) + za::min(e->v.absmax[wide], g->hi[wide])) * 0.5f;
    const int silenced = stats().silenced;
    int       standing = 0;
    for (const Group& x : gs)
    {
        standing += x.count;
    }
    if (!strcmp(how, "command"))
    {
        t.check(detach(g->master, spot, 1.f, Why::Command, pl), name, "taken off by the command");
    }
    else if (!strcmp(how, "rocket"))
    {
        // A first hit before the real rocket finishes the moving door.
        blastAt(spot, 120.f, pl);
        t.check(stats().silenced == silenced, name, "one hit leaves the moving door on its hinges");
        edict_t* r = geomodx::fireMissile(pl, "W_FireRocket");
        t.check(r != nullptr, name, "a rocket fired");
        if (r)
        {
            geom::store(spot + out * 24.f, r->v.origin);
            geom::store(-out * 1000.f, r->v.velocity);
            SV_LinkEdict(r, false);
        }
        return;
    }
    else
    {
        blastAt(spot, 500.f, pl);
    }
    // The 500 blast takes off every door in its reach, not this one alone (doorgrab4: in the destruction yard the
    // lights room's door too, since that room was built; "the sounds of 3 entities" where the door has 2 leaves): the
    // sounds stopped are counted against the leaves that came off, and this door must be among them.
    za::Vector<Group> left;
    groups(left);
    int  stand = 0, others = 0;
    bool mine = false;
    for (const Group& x : left)
    {
        stand += x.count;
        mine = mine || x.master == g->master;
    }
    for (const Group& x : gs)
    {
        bool still = x.master == g->master;
        for (const Group& y : left)
        {
            still = still || y.master == x.master;
        }
        if (!still)
        {
            others++;
            Con_Printf("geomoddoors: the blast took another door off too (entity %d, %d leaves, %.0f units from it)\n",
                       x.master,
                       x.count,
                       static_cast<double>(glm::distance(glm::clamp(spot, x.lo, x.hi), spot)));
        }
    }
    Con_Printf(
        "geomoddoors: the break stopped the sounds of %d entities (the door has %d leaves; %d leaves came off, %d "
        "other doors)\n",
        stats().silenced - silenced,
        g->count,
        standing - stand,
        others);
    t.check(!mine && stats().silenced - silenced == standing - stand,
            name,
            "the server stopped each leaf's sounds (of every door the break took off)");
}

[[nodiscard]] edict_t* solidOf(int depth)
{
    for (edict_t* e : bitsOf(0, depth).all)
    {
        if (static_cast<int>(e->v.solid) == SOLID_BBOX)
        {
            return e;
        }
    }
    return nullptr;
}

// The double door `g` blown by a blast before it: in pieces, inert, silent, thrown away, its doorway open. `e1m1`: its
// counter (before's) fired once, never again.
void blastPhase(testkit::Tally& t, const char* name, const Group& g, edict_t* pl, bool e1m1)
{
    carry.doorLo    = g.lo.z;
    carry.doorHi    = g.hi.z;
    carry.doorBoxLo = g.lo;
    carry.doorBoxHi = g.hi;
    carry.doorThin  = g.thin;
    q_strlcpy(carry.leaves[0], PR_GetString(EDICT_NUM(g.pieces[0])->v.model), sizeof(carry.leaves[0]));
    q_strlcpy(carry.leaves[1], PR_GetString(EDICT_NUM(g.pieces[1])->v.model), sizeof(carry.leaves[1]));
    const glm::vec3 at   = blastSpot(g);
    const char*     m0   = PR_GetString(EDICT_NUM(g.pieces[0])->v.model);
    const char*     m1   = PR_GetString(EDICT_NUM(g.pieces[1])->v.model);
    const int       made = stats().bodies, silenced = stats().silenced;
    // Exercise the first hit on the doors alone. Keep the same crater and entity allocation order for the
    // debris tests. A separate pair of real rockets exercises both full impacts.
    blast(pl, at, 120.f);
    serverFrame();
    t.check(doorsDrawing(m0) && doorsDrawing(m1) && stats().blown == 0 && stats().fired == 0,
            name,
            "both leaves still on after one rocket and no target fired");
    blastAt(at, 120.f, pl);
    t.check(doorsDrawing(m0) == 0 && doorsDrawing(m1) == 0, name, "both leaves off: no door draws them");
    const Bits b0 = bitsOf(atoi(m0 + 1)), b1 = bitsOf(atoi(m1 + 1));
    Con_Printf("geomoddoors: %s in %d pieces (%d solid), %s in %d (%d solid)\n", m0, b0.count, b0.solid, m1, b1.count, b1.solid);
    t.check(b0.count >= 6 && b0.count <= 8 && b1.count >= 6 && b1.count <= 8, name, "each leaf broken into 6 to 8 pieces");
    Con_Printf("geomoddoors: the break took %.2f ms (main thread: its pieces made, their models built)\n",
               static_cast<double>(stats().lastBreakMs));
    t.check(stats().blown == 1 && stats().bodies == made + b0.count + b1.count, name, "one group blown, its pieces");
    for (int i = 0; i < g.count; i++)
    {
        const edict_t* e = EDICT_NUM(g.pieces[i]);
        t.check(static_cast<int>(e->v.solid) == SOLID_NOT && e->v.modelindex == 0.f &&
                    static_cast<int>(e->v.movetype) == MOVETYPE_NONE,
                name,
                "a leaf left inert (not solid, not drawn, still)");
    }
    t.check(stats().silenced >= silenced + 2, name, "the leaves' sounds stopped as they came off");
    bool solidProps = b0.solid == b0.count && b1.solid == b1.count;
    for (edict_t* e : b0.all)
    {
        solidProps = solidProps && static_cast<int>(e->v.movetype) == MOVETYPE_TOSS &&
                     progs::fieldFloat(e, progs::fields().vr_rigid) == 2.f;
    }
    t.check(solidProps, name, "the pieces are solid rigid bodies (SOLID_BBOX, vr_rigid 2: Box3D's)");
    const glm::vec3 c    = (g.lo + g.hi) * 0.5f;
    const float     away = (c[g.thin] - at[g.thin]) * stats().lastThrow[g.thin];
    t.check(away > 0.f && glm::length(stats().lastThrow) > 100.f, name, "thrown away from the blast");
    if (e1m1)
    {
        t.check(stats().fired == 1 && counterCount() == 4.f, name, "its target fired once (the counter 5 -> 4)");
    }
    glm::vec3 p, q;
    doorway(g, p, q);
    t.check(boxPasses(p, q, pl, MOVE_NOMONSTERS) && boxPasses(q, p, pl, MOVE_NOMONSTERS),
            name,
            "the door no longer shuts its doorway");
    const int fired = stats().fired;
    blastAt(at, 120.f, pl);
    t.check(stats().fired == fired && stats().blown == 1 && (!e1m1 || counterCount() == 4.f),
            name,
            "a third blast there fires nothing more");
}

void blockPhase(testkit::Tally& t, const char* name, edict_t* pl)
{
    edict_t*  e = nullptr;
    glm::vec3 from{0.f};
    for (edict_t* s : bitsOf(0).all)
    {
        if (!e && static_cast<int>(s->v.solid) == SOLID_BBOX && clearSide(s, pl, 64.f, from))
        {
            e = s;
        }
    }
    t.check(e != nullptr, name, "a solid piece a missile's trace meets first");
    if (!e)
    {
        return;
    }
    const glm::vec3 c = middleOf(e);
    Con_Printf("geomoddoors: piece %d (%s) at %.0f %.0f %.0f, box %.0f %.0f %.0f\n",
               NUM_FOR_EDICT(e),
               PR_GetString(e->v.model),
               c.x,
               c.y,
               c.z,
               e->v.size[0],
               e->v.size[1],
               e->v.size[2]);
    // A player's box walking into it at its own height, from as near as it starts clear: first the way the missile's
    // trace came, then from its other sides. (A walk the level stops says nothing about the piece: ad_sepulcher's, at
    // seeds 7 and 19, lay behind a wall a missile's thin trace passes and a player's box does not: seedfails.)
    const glm::vec3 first   = glm::normalize(glm::vec3{from.x - c.x, from.y - c.y, 0.f});
    const float     half    = 0.5f * za::max(e->v.size[0], e->v.size[1]);
    bool            reached = false, blocked = false;
    for (int k = 0; k < 48 && !reached; k++)
    {
        const int       turn  = k / 12; // (quarter turns from the first way)
        const glm::vec3 side  = (turn & 1) ? glm::vec3{-first.y, first.x, 0.f} : first;
        const glm::vec3 way   = turn >= 2 ? -side : side;
        const float     reach = 20.f + 16.f * static_cast<float>(k % 4);
        glm::vec3       p     = c + way * (reach + half);
        p.z         = c.z + 8.f * static_cast<float>((k % 12) / 4); // (its middle, then higher: clear of the floor)
        glm::vec3 q = c - way * half;
        q.z         = p.z;
        vec3_t        ps{p.x, p.y, p.z}, qs{q.x, q.y, q.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
        const trace_t w = SV_Move(ps, mins, maxs, qs, MOVE_NORMAL, pl);
        if (!w.startsolid)
        {
            blocked = w.fraction < 1.f && w.ent && isBit(w.ent);
            reached = blocked || w.fraction >= 1.f || !w.ent || NUM_FOR_EDICT(w.ent) != 0;
            Con_Printf("geomoddoors: a player's box from %.0f %.0f %.0f stopped at %.2f by %s\n",
                       p.x,
                       p.y,
                       p.z,
                       w.fraction,
                       w.ent ? PR_GetString(w.ent->v.classname) : "nothing");
        }
    }
    t.check(reached && blocked, name, "a player's box walking into it stops at it (or at a piece beside it)");
    carry.bit   = NUM_FOR_EDICT(e);
    carry.bitAt = c;
}

void rebreakPhase(testkit::Tally& t, const char* name, edict_t* pl)
{
    edict_t* one = solidOf(1);
    t.check(one != nullptr, name, "a first break's piece");
    if (one)
    {
        const int rebroken = stats().rebroken, pieces = bitsOf(0).count;
        blastAt(middleOf(one), 150.f, pl);
        const int broken = stats().rebroken - rebroken;
        Con_Printf("geomoddoors: rebreak: %d broken, the last in %d; %d pieces, %d before\n",
                   broken,
                   stats().lastRebreak,
                   bitsOf(0).count,
                   pieces);
        t.check(broken > 0 && stats().lastRebreak >= 3 && stats().lastRebreak <= 4,
                name,
                "a blast at it breaks it again (3 or 4 pieces; it, or ones beside it in a pile: the hardest hit first)");
        // (each broken piece gone, 3-4 in its place)
        t.check(bitsOf(0).count >= pieces + 2 * broken && bitsOf(0).count <= pieces + 3 * broken,
                name,
                "the broken pieces gone, their pieces there");
        const Bits two = bitsOf(0, 2);
        t.check(two.count >= 3 && two.solid == two.count, name, "its pieces solid (a second break's)");
    }
    edict_t* second = solidOf(2);
    t.check(second != nullptr, name, "a second break's piece");
    if (second)
    {
        blastAt(middleOf(second), 150.f, pl);
        const Bits three = bitsOf(0, 3);
        Con_Printf("geomoddoors: the last break: %d pieces, %d rubble\n", three.count, three.cosmetic);
        bool loose = three.count >= 3 && three.solid == 0;
        for (edict_t* e : three.all)
        {
            // (doorgrab: light pieces a hand takes, or rubble; none in a player's way)
            loose = loose && (bitLight(e) || bitCosmetic(e)) && static_cast<int>(e->v.solid) != SOLID_BBOX &&
                    progs::fieldFloat(e, progs::fields().vr_rigid) == 1.f;
        }
        t.check(loose, name, "the last break's pieces are light or rubble (not solid, vr_rigid 1)");
        carry.debris = three.count;
    }
}

void framePhase(testkit::Tally& t, const char* name, const Group* f)
{
    t.check(f && f->stay == Stay::No, name, "the door *38 can come off");
    if (!f)
    {
        return;
    }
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
    t.check(gone1 > 0.f && gone1 < static_cast<float>(vr_geomod_door_frame.value) && doorsDrawing("*38") == 1 &&
                stats().fell == 0,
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
    const int pieces = bitsOf(38).count;
    t.check(stats().fell == 1 && doorsDrawing("*38") == 0 && pieces >= 6 && pieces <= 8,
            name,
            "its sides too: it falls out (in pieces)");
}

// doorgrab -----------------------------------------------------------------------------------------------------------
constexpr int   solidTouchable = 5;     // SOLID_NOT_BUT_TOUCHABLE (the game's)
constexpr int   forceGrabbable = 32768; // FL_FORCEGRABBABLE
constexpr float crateKg        = 40.f;  // the small crate's (props.txt), 32 units a side
constexpr float crateUnits     = 32.f * 32.f * 32.f;

[[nodiscard]] edict_t* holderOf(edict_t* e)
{
    const int ofs = progs::fields().carry_player;
    const int p   = ofs >= 0 ? progs::fieldInt(e, ofs) : 0;
    return p ? PROG_TO_EDICT(p) : nullptr;
}

// What piece `e` should weigh: its cell's volume (frac's) in small crates, times its door's material's and Door Debris
// Weight (`times`).
[[nodiscard]] float wantedMass(edict_t* e, float times)
{
    frac::Recipe r;
    frac::Info   inf;
    char         tex[16];
    if (!frac::parse(PR_GetString(e->v.model), r) || !frac::info(r, inf))
    {
        return 0.f;
    }
    // (a quarter of a crate of its volume: a door is a panel; never over 100 kg: vr_geomod_door_hollow, _bit_kg_max)
    return za::min(inf.volume / crateUnits * crateKg * hollow() * (bodyTexture(e, tex) ? textureDensity(tex) : 1.25f),
                   100.f) *
           times;
}

// The pieces set up as props, weighing by their size and material: each solid one as a crate, each light one as a
// crate's board; each one's mass its volume's in small crates (within 15%: its hull's against its cell's), Box3D's
// body the same; all at `times` Door Debris Weight.
void propsPhase(testkit::Tally& t, const char* name, float times)
{
    const Bits  b     = bitsOf(0);
    const auto& f     = progs::fields();
    bool        crate = b.solid > 0, board = true, close = b.count > 0, body = true;
    float       sum = 0.f, want = 0.f, least = 1e9f, most = 0.f;
    int         light = 0;
    for (edict_t* e : b.all)
    {
        const float m = box3d::propMass(e), x = wantedMass(e, times), have = box3d::propBodyMass(NUM_FOR_EDICT(e));
        sum += m;
        want += x;
        close = close && x > 0.f && m > x * 0.98f && m < x * 1.02f;
        body  = body && (holderOf(e) || bitCosmetic(e) || (have > m * 0.98f && have < m * 1.02f));
        if (bitSolid(e))
        {
            crate = crate && progs::fieldInt(e, f.handtouch) == static_cast<int>(progs::bindings().Carry_Handtouch) &&
                    progs::fieldFloat(e, f.carry_rigid) == 2.f && progs::fieldInt(e, f.vr_impact) != 0 &&
                    (holderOf(e) ||
                     (progs::fieldFloat(e, f.vr_rigid) == 2.f && static_cast<int>(e->v.movetype) == MOVETYPE_TOSS));
            least = za::min(least, m);
            most  = za::max(most, m);
        }
        else if (bitLight(e))
        {
            light++;
            board = board &&
                    (holderOf(e) ||
                     (static_cast<int>(e->v.solid) == solidTouchable && progs::fieldFloat(e, f.vr_rigid) == 1.f)) &&
                    (static_cast<int>(e->v.flags) & forceGrabbable) != 0 &&
                    progs::fieldInt(e, f.handtouch) == static_cast<int>(progs::bindings().Carry_Handtouch);
        }
    }
    Con_Printf(
        "geomoddoors: %d pieces (%d solid, %d light, %d rubble) weigh %.1f kg together (%.1f by their volume) "
        "at %.2fx, the solid ones %.1f to %.1f kg\n",
        b.count,
        b.solid,
        light,
        b.cosmetic,
        static_cast<double>(sum),
        static_cast<double>(want),
        static_cast<double>(weight()),
        static_cast<double>(least),
        static_cast<double>(most));
    t.check(weight() == times, name, "Door Debris Weight as asked");
    t.check(crate, name, "each solid piece set up as a crate (the carry's handtouch, vr_rigid 2, carry_rigid 2, its impact)");
    t.check(board, name, "each light piece as a crate's board (touchable, force grabbable, vr_rigid 1)");
    t.check(close, name, "each weighs its volume in small crates (40 kg) times its material's and the setting's (2%)");
    t.check(body, name, "each lying piece's Box3D body weighs that now");
    carry.massSum = sum / za::max(times, 1e-3f);
}

// The pieces cut from piece `parent` (their names its name and a step more).
[[nodiscard]] float childrenMass(const char* parent, int& count)
{
    float           sum = 0.f;
    const za::SizeT n   = strlen(parent);
    count               = 0;
    for (edict_t* e : bitsOf(0).all)
    {
        const char* nm = PR_GetString(e->v.model);
        if (!strncmp(nm, parent, n) && nm[n] == '-')
        {
            sum += box3d::propMass(e);
            count++;
        }
    }
    return sum;
}

// The player put `away` units before piece `e`, looking at its middle (the flat grab's crosshair on it).
bool faceBit(edict_t* e, edict_t* pl, float gap)
{
    const glm::vec3 mid = middleOf(e), half = (geom::vec(e->v.absmax) - geom::vec(e->v.absmin)) * 0.5f;
    const float     z = e->v.absmin[2] + 27.f;
    glm::vec3       best{0.f};
    bool            found = false;
    float           near  = 0.f;
    for (const glm::vec3 dir :
         {glm::vec3{-1.f, 0.f, 0.f}, glm::vec3{1.f, 0.f, 0.f}, glm::vec3{0.f, -1.f, 0.f}, glm::vec3{0.f, 1.f, 0.f}})
    {
        const float     reach = (dir.x != 0.f ? half.x : half.y) + 16.f + gap;
        const glm::vec3 at{mid.x + dir.x * reach, mid.y + dir.y * reach, z};
        // (Of the free sides, the one from which the thing as it is drawn is nearest the chest: a panel lying tilted
        // fills a corner of its box, and from the far side no arm reaches it -- doorgrab3, 53 units.)
        const float off = held::surfaceDistance(e, at + glm::vec3{0.f, 0.f, 8.f});
        if ((!found || off < near) && boxPasses(at + glm::vec3{0.f, 0.f, 2.f}, at, pl) &&
            boxPasses(at + dir * 16.f, at, pl) && boxPasses(at, at, pl))
        {
            best  = at;
            near  = off;
            found = true;
        }
    }
    if (!found)
    {
        return false;
    }
    // (Down to what he stands on there, the floor or a piece: a piece lying on a heap put him in the air, the hand was
    // aimed while he fell, and it ended units below the piece, on a neighbour or on nothing: seedfails.)
    const trace_t down = boxTrace(best, best - glm::vec3{0.f, 0.f, 96.f}, pl);
    if (!down.startsolid && down.fraction < 1.f)
    {
        best.z = down.endpos[2];
    }
    const glm::vec3 eye = best + glm::vec3{0.f, 0.f, 24.f}, to = mid - eye;
    // (Quake's view angles: the pitch positive looking down)
    vec3_t angles{-glm::degrees(atan2f(to.z, glm::length(glm::vec2{to.x, to.y}))), glm::degrees(atan2f(to.y, to.x)), 0.f};
    geom::store(best, pl->v.origin);
    // This is a teleport. If a settling chip overlaps the new position,
    // SV_CheckStuck must search here, not restore a position across the map.
    VectorCopy(pl->v.origin, pl->v.oldorigin);
    VectorCopy(vec3_origin, pl->v.velocity);
    VectorCopy(angles, pl->v.angles);
    VectorCopy(angles, pl->v.v_angle);
    pl->v.fixangle = 1.f;
    SV_LinkEdict(pl, false);
    Con_Printf("geomoddoors: the player at %.0f %.0f %.0f looking %.0f down, yaw %.0f, the piece's middle %.0f units off\n",
               static_cast<double>(best.x),
               static_cast<double>(best.y),
               static_cast<double>(best.z),
               static_cast<double>(angles[0]),
               static_cast<double>(angles[1]),
               static_cast<double>(glm::length(to)));
    return true;
}

// Whether the hand `reach` puts on piece `e` from where the player stands gets to it and to it alone: no other piece a
// fist's size from its way there, nor a wall. In a heap the hand took the neighbour it met first, or none (craterfloor).
bool handGetsTo(edict_t* e, edict_t* pl)
{
    constexpr float fist = 7.f, inset = 4.f; // (inset: the script's reach)
    const glm::vec3 chest = geom::vec(pl->v.origin) + glm::vec3{0.f, 0.f, 8.f};
    glm::vec3       to    = middleOf(e);
    (void)held::surfaceDistance(e, chest, &to);
    if (glm::distance(chest, to) < 0.01f || worldtrace::serverLine(chest, to, nullptr).fraction < 1.f)
    {
        return false;
    }
    const glm::vec3 at = to + glm::normalize(to - chest) * inset;
    for (edict_t* b : bitsOf(0).all)
    {
        for (const float t : {0.4f, 0.6f, 0.8f, 1.f})
        {
            const float d = b == e ? fist : held::surfaceDistance(b, glm::mix(chest, at, t));
            if (d < fist && (d >= 0.f || glm::distance(middleOf(b), at) < 24.f))
            {
                return false;
            }
        }
    }
    return true;
}

// reach: the mock hand's last way to the thing: so many frames for so many units, slowing down to nothing at its end.
constexpr int   reachSteps = 24;
constexpr float reachWay   = 8.f;

// Where `player`'s hand (0 off, 1 main) goes for its fist to press on `e`, coming from `from` by way of `to` (the point
// of the surface nearest `from`): the fist's middle goes along that line until a sphere of it is `press` units in, at
// most `inset` units past the surface. The grip asks for the fist (held::grabTouch), and the hand's point is its front
// top: the point sent to the surface left the fist short of it. Without a fist (not known) the hand's point, as the
// grip does then. `back`: the way the fist came (a unit vector from the thing).
[[nodiscard]] glm::vec3 handForFist(
    edict_t*         e,
    edict_t*         player,
    int              hand,
    const glm::vec3& from,
    const glm::vec3& to,
    float            inset,
    glm::vec3&       back)
{
    constexpr float            press = 0.4f, step = 0.25f;
    const float                away = glm::distance(from, to);
    const glm::vec3            way  = away > 0.01f ? (to - from) / away : glm::vec3{0.f};
    za::Vector<glm::vec4>      fist;
    const progs::FieldOffsets& f = progs::fields();
    held::fistInWorld(player, hand, glm::vec3{0.f}, progs::fieldVec(player, hand == 0 ? f.offhandrot : f.handrot), fist);
    back = -way;
    if (fist.empty() || away <= 0.01f)
    {
        return to + way * inset;
    }
    glm::vec3 middle{0.f};
    for (const glm::vec4& s : fist)
    {
        middle += glm::vec3{s} / static_cast<float>(fist.size());
    }
    za::Vector<glm::vec4> at;
    float                 past = -za::min(away, 12.f);
    for (; past < inset; past += step)
    {
        at.clear();
        for (const glm::vec4& s : fist)
        {
            at.pushBack(glm::vec4{to + way * past + glm::vec3{s} - middle, s.w});
        }
        held::FistContact c;
        if (held::fistContact(e, at, 1.f, c) && c.gap <= -press)
        {
            break;
        }
    }
    return to + way * past - middle;
}

// Where `player`'s hand (0 off, 1 main), already at `e`, goes to stay on it: a touched piece slides a little way off,
// and a player's hand follows it as the grip closes. False: the fist is pressed into it as it is, or nowhere near.
[[nodiscard]] bool handOnto(edict_t* e, edict_t* player, int hand, glm::vec3& at)
{
    constexpr float            press = 0.4f, near = 6.f;
    const progs::FieldOffsets& f = progs::fields();
    za::Vector<glm::vec4>      fist;
    held::FistContact          c;
    at = progs::fieldVec(player, hand == 0 ? f.offhandpos : f.handpos);
    held::fistInWorld(player, hand, at, progs::fieldVec(player, hand == 0 ? f.offhandrot : f.handrot), fist);
    if (fist.empty() || !held::fistContact(e, fist, near, c) || c.gap <= -press || c.gap > near ||
        glm::distance(c.from, c.at) < 0.01f)
    {
        return false;
    }
    at += glm::normalize(c.at - c.from) * (c.gap + press);
    return true;
}

// through: the monsters standing in the player's way, from where he sets out to past the doorway, made passable. The
// walk asks whether the door's pieces let him by; at seed 3 one of e1m1's grunts stood before the doorway and
// stopped him (seedfails).
void clearMonsters(const glm::vec3& lo, const glm::vec3& hi, int thin)
{
    glm::vec3 from = lo - glm::vec3{16.f}, to = hi + glm::vec3{16.f};
    from[thin] -= 58.f;
    to[thin] += 24.f;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || static_cast<int>(e->v.solid) == SOLID_NOT)
        {
            return;
        }
        const glm::vec3 a = geom::vec(e->v.absmin), b = geom::vec(e->v.absmax);
        if (a.x < to.x && b.x > from.x && a.y < to.y && b.y > from.y && a.z < to.z && b.z > from.z)
        {
            e->v.solid = SOLID_NOT;
            SV_LinkEdict(e, false);
            Con_Printf("geomoddoors: %s %d stood in the way: passable now\n", PR_GetString(e->v.classname), NUM_FOR_EDICT(e));
        }
    });
}

// vr_geomoddoors_test's doorgrab phases; false: not one of them.
[[nodiscard]] bool grabPhase(testkit::Tally& t, const char* name, const char* phase, edict_t* pl)
{
    edict_t* held = carry.held > 0 && carry.held < qcvm->num_edicts ? EDICT_NUM(carry.held) : nullptr;
    if (!strcmp(phase, "props"))
    {
        propsPhase(t, name, Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 1.f);
    }
    else if (!strcmp(phase, "hold") || !strcmp(phase, "holdlight"))
    {
        // (hold: a solid piece; holdlight: a light piece, a last break's.) The piece in the player's hand after the
        // script's steps (face, reach: the mock hand on its drawn surface; the grip pressed: the hand's own touch takes
        // it, VR_Carry_Handtouch -- doorgrab3; before, a hand's point stopped at a solid piece's entity box and the
        // test handed it over): the faced one, or one the hand's touch took; from here on the phases follow that one.
        edict_t* e = held && !held->free && isBit(held) && holderOf(held) == pl ? held : nullptr;
        for (edict_t* b : bitsOf(0).all)
        {
            e = !e && holderOf(b) == pl ? b : e;
        }
        t.check(e != nullptr, name, "a piece is in the player's hand");
        if (e)
        {
            Con_Printf("geomoddoors: the hand has a %s piece of %.1f kg (%s)\n",
                       bitSolid(e) ? "solid" : "light",
                       static_cast<double>(box3d::propMass(e)),
                       e == held ? "the faced one" : "another than the faced one");
            carry.held     = NUM_FOR_EDICT(e);
            carry.heldMass = box3d::propMass(e);
            q_strlcpy(carry.heldModel, PR_GetString(e->v.model), sizeof(carry.heldModel));
            t.check(holderOf(e) == pl && static_cast<int>(e->v.solid) == SOLID_NOT,
                    name,
                    "the hand has it (carried, not solid)");
            t.check(bitSolid(e) == !strcmp(phase, "hold") && bitLight(e) == !strcmp(phase, "holdlight"),
                    name,
                    "still the kind it was (in the hand)");
        }
    }
    else if (!strcmp(phase, "holding"))
    {
        const bool mine = held && !held->free && isBit(held) && holderOf(held) == pl;
        t.check(mine, name, "the hand still has it");
        if (mine)
        {
            const float away = glm::distance(geom::vec(held->v.origin), geom::vec(pl->v.origin));
            Con_Printf("geomoddoors: the held piece %.0f units from the player, %.1f kg in the hand, alpha %g\n",
                       static_cast<double>(away),
                       static_cast<double>(box3d::propMass(held)),
                       static_cast<double>(progs::fieldFloatOr(held, progs::fields().alpha, 0.f)));
            t.check(away < 80.f, name, "it follows the hand");
            t.check(glm::abs(box3d::propMass(held) - carry.heldMass) < carry.heldMass * 0.01f,
                    name,
                    "it weighs in the hand what it did lying");
            t.check(held->v.ltime <= 0.f && progs::fieldFloatOr(held, progs::fields().alpha, 0.f) == 0.f,
                    name,
                    "it does not fade in the hand");
        }
    }
    else if (!strcmp(phase, "holdbreak"))
    {
        const bool mine = held && !held->free && isBit(held) && holderOf(held) == pl;
        t.check(mine, name, "the hand has a piece");
        if (mine)
        {
            const int rebroken = stats().rebroken;
            blastAt(middleOf(held) + glm::vec3{0.f, 0.f, 4.f}, 200.f, pl);
            int         count = 0, others = 0;
            const float sum = childrenMass(carry.heldModel, count);
            progs::forEachEdict(1, [&](edict_t* e) { others += !e->free && holderOf(e) == pl ? 1 : 0; });
            Con_Printf("geomoddoors: the held piece (%.1f kg) broken in %d weighing %.1f kg together; %d broken by the blast\n",
                       static_cast<double>(carry.heldMass),
                       count,
                       static_cast<double>(sum),
                       stats().rebroken - rebroken);
            t.check(count >= 3 && count <= 4, name, "a blast breaks the piece in the hand (3 or 4 pieces)");
            t.check(held->free || !isBit(held) || strcmp(PR_GetString(held->v.model), carry.heldModel) != 0,
                    name,
                    "it is gone");
            t.check(others == 0, name, "the hand lets go (nothing carried)");
            t.check(sum > carry.heldMass * 0.97f && sum < carry.heldMass * 1.03f,
                    name,
                    "its pieces weigh together what it did (3%)");
        }
    }
    else if (!strcmp(phase, "face"))
    {
        // face <light|heavy|bit|crate|prop> [gap]: the lightest or heaviest solid piece at rest, a light piece (a
        // board's kind: the heaviest the hand gets to with no other piece in its way, else the heaviest), or the wooden
        // crate nearest the player (the yardstick: the same steps on a crate)
        const char* const    what  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "light";
        const bool           heavy = !strcmp(what, "heavy") || !strcmp(what, "bit");
        const bool           bit   = !strcmp(what, "bit");
        const float          gap   = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 6.f;
        edict_t*             e     = nullptr;
        za::Vector<edict_t*> tried;
        const bool           other = !strcmp(what, "crate") || !strcmp(what, "prop");
        if (other)
        {
            float near = 1e9f;
            progs::forEachEdict(1,
                                [&](edict_t* c)
            {
                const float d = glm::distance(geom::vec(c->v.origin), geom::vec(pl->v.origin));
                // (crate: the wooden crate; prop: a light thing a hand carries that is no door's piece -- a rock,
                // a brick, a crate's board: the same set-up as a light piece, VR_LightProp_Setup)
                const bool is = !strcmp(what, "crate")
                                    ? !strcmp(PR_GetString(c->v.classname), "vr_crate")
                                    : !isBit(c) && progs::handCarried(c) &&
                                          (static_cast<int>(c->v.flags) & physics::FL_FORCEGRABBABLE) != 0 && !holderOf(c);
                if (!c->free && is && d < near)
                {
                    near = d;
                    e    = c;
                }
            });
            e = e && faceBit(e, pl, gap) ? e : nullptr;
        }
        bool clear = bit; // (a light piece: those the hand gets to first)
        for (int i = 0; i < (bit ? 64 : 16) && !e && !other; i++)
        {
            edict_t* best = nullptr;
            float    mass = 0.f;
            for (edict_t* b : bitsOf(0).all)
            {
                bool seen = false;
                for (const edict_t* x : tried)
                {
                    seen = seen || x == b;
                }
                const float m = box3d::propMass(b);
                if (!seen && (bit ? bitLight(b) : static_cast<int>(b->v.solid) == SOLID_BBOX) && !holderOf(b) &&
                    glm::length(geom::vec(b->v.velocity)) < 4.f && (!best || (heavy ? m > mass : m < mass)))
                {
                    best = b;
                    mass = m;
                }
            }
            if (!best && clear)
            {
                clear = false;
                tried.clear();
                continue;
            }
            if (!best)
            {
                break;
            }
            tried.pushBack(best);
            e = faceBit(best, pl, gap) && (!clear || handGetsTo(best, pl)) ? best : nullptr;
        }
        t.check(e != nullptr, name, "a piece at rest with room beside it");
        if (e)
        {
            carry.held     = NUM_FOR_EDICT(e);
            carry.heldMass = box3d::propMass(e);
            carry.bitAt    = geom::vec(e->v.origin);
            q_strlcpy(carry.heldModel, PR_GetString(e->v.model), sizeof(carry.heldModel));
            Con_Printf("geomoddoors: facing a %s of %.1f kg, %.0f x %.0f x %.0f units\n",
                       !isBit(e)     ? PR_GetString(e->v.classname)
                       : bitSolid(e) ? "solid piece"
                                     : "light piece",
                       static_cast<double>(carry.heldMass),
                       static_cast<double>(e->v.absmax[0] - e->v.absmin[0]),
                       static_cast<double>(e->v.absmax[1] - e->v.absmin[1]),
                       static_cast<double>(e->v.absmax[2] - e->v.absmin[2]));
        }
    }
    else if (!strcmp(phase, "reach"))
    {
        // reach <main|off|both> [inset]: the mock hand(s) put on the faced thing as a player takes it, the right hand
        // on its right side and the left on its left (seen from the player), `inset` units inside its box. The script
        // then presses the grips: the hand's own touch takes it (VR_Carry_Handtouch), nothing handed over by the test.
        // reach <main|off|both> <inset> on: the hand(s) there already stay on it (handOnto) as the grip closes; a hand
        // that has it is left alone.
        const bool        on    = Cmd_Argc() > 4 && !strcmp(Cmd_Argv(4), "on");
        const char* const which = Cmd_Argc() > 2 ? Cmd_Argv(2) : "main";
        const float       inset = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 2.f;
        const bool        there = held && !held->free;
        t.check(there, name, "a faced thing to reach for");
        if (there)
        {
            // Each hand goes from the player's chest toward the thing's middle (the right hand a hand's width to its
            // right of it, the left to its left) and stops `inset` units inside its box's near face: where a player
            // standing before it puts his hands on it. (The engine's hand touch traces from the body to the hand.)
            const glm::vec3 mid = middleOf(held), lo = geom::vec(held->v.absmin), hi = geom::vec(held->v.absmax);
            const float     yaw = glm::radians(pl->v.v_angle[1]);
            const glm::vec3 side{sinf(yaw), -cosf(yaw), 0.f}; // the player's right
            const glm::vec3 chest = geom::vec(pl->v.origin) + glm::vec3{0.f, 0.f, 8.f};
            const float apart = za::min(6.f,
                                        za::max(glm::abs(side.x) * (hi.x - lo.x) + glm::abs(side.y) * (hi.y - lo.y), 0.f) *
                                            0.25f);
            struct Move
            {
                const char* hand;
                glm::vec3   at, back;
            };
            za::Vector<Move> moves;
            // (commands inserted run in reverse order of insertion: each goes to the buffer's front)
            for (const char* hand : {"off", "main"})
            {
                if (strcmp(which, "both") != 0 && strcmp(which, hand) != 0)
                {
                    continue;
                }
                if (on)
                {
                    const int  ofs2h = progs::fields().carry_2h;
                    const bool has   = holderOf(held) == pl &&
                                       (!strcmp(hand, "main") || (ofs2h >= 0 && progs::fieldFloat(held, ofs2h) != 0.f));
                    glm::vec3  at{0.f};
                    if (!has && handOnto(held, pl, !strcmp(hand, "main") ? 1 : 0, at))
                    {
                        Cbuf_InsertText(va("vr_mock_hand_to %s %f %f %f\n",
                                           hand,
                                           static_cast<double>(at.x),
                                           static_cast<double>(at.y),
                                           static_cast<double>(at.z)));
                    }
                    continue;
                }
                // Each hand goes to the part of the thing nearest it as it is drawn (a hand's width to the right and
                // left of the chest with both), then `inset` units into it: on its surface, not in its middle
                // (doorgrab3: the fist takes a thing by its drawn surface, held::grabTouch; `inset` units inside the
                // entity box of a crate turned 120 degrees, or of a panel lying tilted, was 4 to 20 units off it).
                const glm::vec3 from = chest + side * (strcmp(which, "both") != 0 ? 0.f
                                                       : !strcmp(hand, "main")    ? apart
                                                                                  : -apart);
                glm::vec3       to   = mid;
                (void)held::surfaceDistance(held, from, &to);
                // (on along the way to that point: into a convex thing, as every crate and every piece of a door is)
                glm::vec3       back{0.f};
                const glm::vec3 at = handForFist(held, pl, !strcmp(hand, "main") ? 1 : 0, from, to, inset, back);
                // Capture the intended contact before the first physics step. The hand can
                // legitimately touch two nearby fragments, or push one before gripping.
                Con_Printf("geomoddoors: %s target %d at %.1f %.1f %.1f, reach %.1f %.1f %.1f, player z %.1f height %.1f speed %.1f\n",
                           hand,
                           NUM_FOR_EDICT(held),
                           to.x,
                           to.y,
                           to.z,
                           at.x,
                           at.y,
                           at.z,
                           pl->v.origin[2],
                           pl->v.maxs[2] - pl->v.mins[2],
                           glm::length(geom::vec(pl->v.velocity)));
                for (auto* piece : bitsOf(0).all)
                {
                    const float gap = held::surfaceDistance(piece, at);
                    if (gap >= 0.f && gap <= 12.f)
                        Con_Printf("geomoddoors: near reach %d surface %.2f speed %.1f\n",
                                   NUM_FOR_EDICT(piece),
                                   gap,
                                   glm::length(geom::vec(piece->v.velocity)));
                }
                Con_Printf("geomoddoors: the %s hand reaches %.0f units from the chest\n",
                           hand,
                           static_cast<double>(glm::distance(at, chest)));
                if (pl == progs::placementPlayer(Cmd_LocalSeat()))
                {
                    moves.pushBack(Move{hand, at, back});
                }
                else
                {
                    // (as: a remote player's hand is his own client's: the multiplayer test sends him the line)
                    Con_Printf("geomoddoors: for player %d: vr_mock_hand_to %s %.2f %.2f %.2f\n",
                               NUM_FOR_EDICT(pl),
                               hand,
                               static_cast<double>(at.x),
                               static_cast<double>(at.y),
                               static_cast<double>(at.z));
                }
            }
            // (As a reaching hand arrives, at most 1.3 m/s and slowing down, both hands at once: put there in one frame
            // it is a punch, and a 2 kg piece flew 41 units up before the grip closed -- seedfails; at one speed to the
            // end it shoved the piece 3 to 11 units off. The last line is the first inserted. Only when the mock's hand
            // goes by its place: from its last one a step a frame would overshoot.)
            const int steps = vr_mock_hand_to_absolute.value != 0.f ? reachSteps : 0;
            for (int k = 0; k <= steps && !moves.empty(); k++)
            {
                const float left = static_cast<float>(k) / static_cast<float>(reachSteps);
                if (k > 0)
                {
                    Cbuf_InsertText("wait\n");
                }
                for (const Move& m : moves)
                {
                    const glm::vec3 p = m.at + m.back * (reachWay * left * left);
                    Cbuf_InsertText(va("vr_mock_hand_to %s %f %f %f\n",
                                       m.hand,
                                       static_cast<double>(p.x),
                                       static_cast<double>(p.y),
                                       static_cast<double>(p.z)));
                }
            }
        }
    }
    else if (!strcmp(phase, "take"))
    {
        // take: the game's VR_Carry_Start, the main hand takes the faced thing where the hand is now, unless its own
        // touch took it already (the weight table's steps: Misc/quakevr/doorweigh_table.sh; the tests take by touch)
        const func_t fn    = progs::findFunction("VR_Carry_Start");
        const bool   there = held && !held->free && fn &&
                             holderOf(held) != pl; // (in the hand already by its touch: nothing to do)
        t.check(held && !held->free && fn, name, "a faced thing to take");
        if (there)
        {
            const int self         = pr_global_struct->self;
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(pl);
            G_INT(OFS_PARM0)       = EDICT_TO_PROG(pl);
            G_FLOAT(OFS_PARM1)     = 1.f; // (the main hand)
            G_INT(OFS_PARM2)       = EDICT_TO_PROG(held);
            PR_ExecuteProgram(fn);
            pr_global_struct->self = self;
        }
    }
    else if (!strcmp(phase, "pull"))
    {
        // pull <main|off|both> <toward> <up>: the mock hand(s) moved that many units toward the player (negative: away,
        // a push) and up, one step of a pull, a lift or a throw's swing (the script repeats it frame by frame)
        const char* const which  = Cmd_Argc() > 2 ? Cmd_Argv(2) : "main";
        const float       toward = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 0.f;
        const float       up     = Cmd_Argc() > 4 ? static_cast<float>(atof(Cmd_Argv(4))) : 0.f;
        const float       yaw    = glm::radians(pl->v.v_angle[1]);
        const glm::vec3   by{-cosf(yaw) * toward, -sinf(yaw) * toward, up};
        for (const char* hand : {"off", "main"})
        {
            if (!strcmp(which, "both") || !strcmp(which, hand))
            {
                Cbuf_InsertText(va("vr_mock_hand_to %s by %f %f %f\n",
                                   hand,
                                   static_cast<double>(by.x),
                                   static_cast<double>(by.y),
                                   static_cast<double>(by.z)));
            }
        }
    }
    else if (!strcmp(phase, "took"))
    {
        // took <hands 0|1|2> [note]: the faced thing is in that many of the player's hands (0: in none)
        const int   hands = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 1;
        const bool  there = held && !held->free;
        const int   ofs2h = progs::fields().carry_2h;
        const bool  mine  = there && holderOf(held) == pl;
        const bool  both  = mine && ofs2h >= 0 && progs::fieldFloat(held, ofs2h) != 0.f;
        const float moved = there ? glm::distance(geom::vec(held->v.origin), carry.bitAt) : 0.f;
        Con_Printf("geomoddoors: the %.1f kg thing is in %s, %.0f units from where it lay (%.0f up)%s%s\n",
                   static_cast<double>(there ? box3d::propMass(held) : 0.f),
                   both   ? "both hands"
                   : mine ? "one hand"
                          : "no hand",
                   static_cast<double>(moved),
                   static_cast<double>(there ? held->v.origin[2] - carry.bitAt.z : 0.f),
                   Cmd_Argc() > 3 ? ": " : "",
                   Cmd_Argc() > 3 ? Cmd_Argv(3) : "");
        if (there)
        {
            Con_Printf("geomoddoors: the thing is entity %d (%s) at %.1f %.1f %.1f\n",
                       NUM_FOR_EDICT(held),
                       PR_GetString(held->v.model),
                       static_cast<double>(held->v.origin[0]),
                       static_cast<double>(held->v.origin[1]),
                       static_cast<double>(held->v.origin[2]));
            const progs::FieldOffsets& f  = progs::fields();
            const glm::vec3            lo = geom::vec(held->v.absmin), hi = geom::vec(held->v.absmax);
            const glm::vec3            m = progs::fieldVec(pl, f.handpos), o = progs::fieldVec(pl, f.offhandpos);
            Con_Printf("geomoddoors: the main hand %.1f, the off hand %.1f units from its box\n",
                       static_cast<double>(glm::distance(glm::clamp(m, lo, hi), m)),
                       static_cast<double>(glm::distance(glm::clamp(o, lo, hi), o)));
        }
        // (What the player's hands have instead: pieces lie in a heap, and the fist takes the one it meets first.)
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (!e->free && e != held && holderOf(e) == pl)
            {
                Con_Printf("geomoddoors: the hands have entity %d (%s, %.1f kg) instead\n",
                           NUM_FOR_EDICT(e),
                           PR_GetString(e->v.classname),
                           static_cast<double>(box3d::propMass(e)));
            }
        });
        t.check(there, name, "the thing is there");
        t.check((mine ? (both ? 2 : 1) : 0) == hands,
                name,
                hands == 2   ? "both hands have it"
                : hands == 1 ? "one hand has it"
                             : "no hand has it");
    }
    else if (!strcmp(phase, "mark"))
    {
        if (held && !held->free)
        {
            carry.bitAt = geom::vec(held->v.origin);
        }
    }
    else if (!strcmp(phase, "went"))
    {
        // went <least along> <least up> <most> [note]: the faced thing's way since the mark (or the last went): along
        // the ground and up, each at least that, no further than `most` in all (0: any)
        const float along = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 0.f;
        const float up    = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 0.f;
        const float most  = Cmd_Argc() > 4 ? static_cast<float>(atof(Cmd_Argv(4))) : 0.f;
        const bool  there = held && !held->free;
        t.check(there, name, "the thing is there");
        if (there)
        {
            const glm::vec3 d    = geom::vec(held->v.origin) - carry.bitAt;
            const float     flat = glm::length(glm::vec2{d.x, d.y});
            Con_Printf("geomoddoors: the %.1f kg thing went %.1f units along, %.1f up, in %s%s%s\n",
                       static_cast<double>(box3d::propMass(held)),
                       static_cast<double>(flat),
                       static_cast<double>(d.z),
                       holderOf(held) == pl ? "the player's hand"
                       : holderOf(held)     ? "another's hand"
                                            : "no hand",
                       Cmd_Argc() > 5 ? ": " : "",
                       Cmd_Argc() > 5 ? Cmd_Argv(5) : "");
            t.check(flat >= along, name, "it went along the ground");
            t.check(d.z >= up, name, "it went up");
            t.check(most <= 0.f || glm::length(d) <= most, name, "no further than it may");
            carry.bitAt = geom::vec(held->v.origin);
        }
    }
    else if (!strcmp(phase, "moved"))
    {
        // moved <least> <held 0|1>: the faced piece `least` units or more from where it lay, in a hand or not
        const float least = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) : 4.f;
        const bool  hand  = Cmd_Argc() > 3 && atoi(Cmd_Argv(3)) != 0;
        const bool  there = held && !held->free && isBit(held);
        t.check(there, name, "the piece is there");
        if (there)
        {
            const float moved = glm::distance(geom::vec(held->v.origin), carry.bitAt);
            Con_Printf("geomoddoors: the %.1f kg piece moved %.0f units, %s\n",
                       static_cast<double>(carry.heldMass),
                       static_cast<double>(moved),
                       holderOf(held) ? "in a hand" : "in no hand");
            t.check(moved >= least, name, "it moved");
            t.check((holderOf(held) == pl) == hand, name, hand ? "the player's hands have it" : "no hand has it");
            carry.bitAt = geom::vec(held->v.origin);
        }
    }
    else if (!strcmp(phase, "as"))
    {
        // as <player's entity>: the phases after this act for that player (a remote one: the multiplayer test's; his
        // mock hand is his own client's, reach prints its line for him). 0: the host's own again.
        const int  num = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
        const bool ok  = num == 0 || (num >= 1 && num <= svs.maxclients && svs.clients[num - 1].active);
        carry.player   = ok ? num : 0;
        Con_Printf("geomoddoors: the phases act for player %d\n",
                   carry.player ? carry.player : NUM_FOR_EDICT(progs::placementPlayer(Cmd_LocalSeat())));
        t.check(ok, name, "a player in the game");
    }
    else if (!strcmp(phase, "through"))
    {
        // through: the player stood 58 units before the low side of the doorway the blown door stood in, facing
        // through it (the script then walks him). through check: he is out of its far side (his box's back past the
        // door's far face): its pieces, lying in and past it, did not keep him (noteHeldUp, vr_box3d_standing.cpp).
        const int       thin = carry.doorThin;
        const glm::vec3 lo = carry.doorBoxLo, hi = carry.doorBoxHi;
        const bool      door = hi[thin] > lo[thin];
        t.check(door, name, "a door was blown (blast)");
        if (door && Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "check"))
        {
            const float past = pl->v.origin[thin] - pl->v.maxs[thin] - hi[thin];
            Con_Printf("geomoddoors: the player's back is %.0f units past the doorway's far side, %.2f s after he set out\n",
                       static_cast<double>(past),
                       qcvm->time - carry.throughAt);
            if (past <= 0.f)
            {
                // What stops him: the first thing his box meets on the way on.
                glm::vec3 on = geom::vec(pl->v.origin);
                on[thin] += 64.f;
                const trace_t tr = boxTrace(geom::vec(pl->v.origin), on, pl);
                Con_Printf(
                    "geomoddoors: he is at %.0f %.0f %.0f, the doorway %.0f %.0f %.0f to %.0f %.0f %.0f; ahead: %s %d (%s) at "
                    "%.0f units%s, its side %.2f %.2f %.2f\n",
                    static_cast<double>(pl->v.origin[0]),
                    static_cast<double>(pl->v.origin[1]),
                    static_cast<double>(pl->v.origin[2]),
                    static_cast<double>(lo.x),
                    static_cast<double>(lo.y),
                    static_cast<double>(lo.z),
                    static_cast<double>(hi.x),
                    static_cast<double>(hi.y),
                    static_cast<double>(hi.z),
                    tr.ent ? PR_GetString(tr.ent->v.classname) : "nothing",
                    tr.ent ? NUM_FOR_EDICT(tr.ent) : 0,
                    tr.ent ? PR_GetString(tr.ent->v.model) : "",
                    static_cast<double>(tr.fraction * 64.f),
                    tr.startsolid ? " (he is in it)" : "",
                    static_cast<double>(tr.plane.normal[0]),
                    static_cast<double>(tr.plane.normal[1]),
                    static_cast<double>(tr.plane.normal[2]));
            }
            t.check(past > 0.f, name, "the player walked through the doorway, out of its far side");
        }
        else if (door)
        {
            glm::vec3 p = (lo + hi) * 0.5f;
            p[thin]     = lo[thin] - 58.f;
            p.z         = lo.z - pl->v.mins[2];
            vec3_t angles{0.f, thin == 0 ? 0.f : 90.f, 0.f};
            geom::store(p, pl->v.origin);
            geom::store(glm::vec3{0.f}, pl->v.velocity);
            VectorCopy(angles, pl->v.angles);
            VectorCopy(angles, pl->v.v_angle);
            pl->v.fixangle = 1.f;
            SV_LinkEdict(pl, false);
            clearMonsters(lo, hi, thin);
            carry.throughAt = qcvm->time;
        }
    }
    else if (!strcmp(phase, "keepmark"))
    {
        // keepmark: more light pieces lie about than vr_geomod_door_bits_light keeps: which must stay by the rule
        // (keepOf: the ones just let go of, then the highest ranks) is noted for `kept`.
        struct Row
        {
            int  num;
            Keep k;
        };
        za::Vector<Row> rows;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (!e->free && bitLight(e) && !holderOf(e) && e->v.ltime <= 0.f)
            {
                rows.pushBack(Row{NUM_FOR_EDICT(e), keepOf(e)});
            }
        });
        za::stableSort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
            return a.k.exempt != b.k.exempt ? a.k.exempt : a.k.score > b.k.score;
        });
        const int most  = za::max(static_cast<int>(vr_geomod_door_bits_light.value), 0);
        int       let   = 0;
        carry.keepCount = 0;
        for (const Row& r : rows)
        {
            const bool stays = r.k.exempt || carry.keepCount < most;
            let += r.k.exempt ? 1 : 0;
            Con_Printf("geomoddoors: light piece %d: size %.1f, a player %.0f units off, %s: rank %.1f, %s\n",
                       r.num,
                       static_cast<double>(r.k.size),
                       static_cast<double>(r.k.player),
                       r.k.exempt       ? "just let go of"
                       : r.k.held >= 0. ? "once in a hand"
                                        : "never in a hand",
                       static_cast<double>(r.k.score),
                       stays ? "stays" : "goes");
            if (stays && carry.keepCount < 64)
            {
                carry.keep[carry.keepCount++] = r.num;
            }
        }
        Con_Printf("geomoddoors: %d light pieces lie about, %d kept at most: %d stay (%d just let go of)\n",
                   static_cast<int>(rows.size()),
                   most,
                   carry.keepCount,
                   let);
        t.check(static_cast<int>(rows.size()) > carry.keepCount && carry.keepCount > 0,
                name,
                "more light pieces lie about than are kept");
        t.check(let > 0 && held && keepOf(held).exempt, name, "the one just let go of is not to be picked");
    }
    else if (!strcmp(phase, "kept"))
    {
        // kept: after the fade the light pieces lying about are the ones keepmark named, whole
        int lying = 0, there = 0;
        progs::forEachEdict(1, [&](edict_t* e) { lying += !e->free && bitLight(e) && !holderOf(e) ? 1 : 0; });
        for (int i = 0; i < carry.keepCount; i++)
        {
            edict_t* e = EDICT_NUM(carry.keep[i]);
            there += !e->free && bitLight(e) && e->v.ltime <= 0.f && progs::fieldFloatOr(e, progs::fields().alpha, 0.f) == 0.f
                         ? 1
                         : 0;
        }
        Con_Printf("geomoddoors: %d light pieces lie about, %d of the %d that were to stay\n", lying, there, carry.keepCount);
        t.check(carry.keepCount > 0 && there == carry.keepCount, name, "every piece the rule keeps is there, whole");
        t.check(lying == carry.keepCount, name, "the others faded and gone");
        t.check(held && !held->free && bitLight(held), name, "the one just let go of is there");
    }
    else if (!strcmp(phase, "letby"))
    {
        // letby: the give-way rule's limits asked of the hook a player's move asks (VR_DragPasses), his pass window
        // opened by hand. The faced solid piece beside him is passed only once he is let by; with him over it (what
        // holds him up, whether Quake calls it his ground or not) it stays solid.
        // letby dragged: the piece he drags with H gives way to no other player let by; another piece does.
        const int num = NUM_FOR_EDICT(pl);
        if (Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "dragged"))
        {
            box3d::PropDragHold hold;
            bool                drags = false;
            for (int hand = 0; hand < 3 && !drags; hand++)
            {
                drags = box3d::propDragHold(num, hand, hold);
            }
            t.check(drags && bitSolid(EDICT_NUM(hold.num)), name, "the player drags a door's solid piece with H");
            if (drags)
            {
                const int other = num + 1; // (another player's number; nobody need be there: the rule is asked)
                edict_t*  free  = nullptr;
                progs::forEachEdict(1, [&](edict_t* e) {
                    free = !free && !e->free && bitSolid(e) && NUM_FOR_EDICT(e) != hold.num && !holderOf(e) ? e : free;
                });
                box3d::giveWayOpen(other, true);
                const bool dragged = box3d::givesWayTo(other, hold.num);
                const bool lying   = free && box3d::givesWayTo(other, NUM_FOR_EDICT(free));
                box3d::giveWayOpen(other, false);
                Con_Printf("geomoddoors: another player let by: the dragged piece %d %s, piece %d lying there %s\n",
                           hold.num,
                           dragged ? "gives way" : "stays solid",
                           free ? NUM_FOR_EDICT(free) : 0,
                           lying ? "gives way" : "stays solid");
                t.check(!dragged, name, "the piece a player drags gives way to no other player");
                t.check(lying, name, "a piece nobody has does");
            }
        }
        else
        {
            const bool solid = held && !held->free && bitSolid(held);
            t.check(solid, name, "a faced solid piece");
            if (solid)
            {
                const bool before = VR_DragPasses(pl, held) != 0;
                box3d::giveWayOpen(num, true);
                const bool      beside = VR_DragPasses(pl, held) != 0;
                const glm::vec3 was    = geom::vec(pl->v.origin);
                const float     flags  = pl->v.flags;
                const glm::vec3 mid    = middleOf(held);
                geom::store(glm::vec3{mid.x, mid.y, held->v.absmax[2] - pl->v.mins[2] + 1.f}, pl->v.origin);
                pl->v.flags     = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_ONGROUND);
                const bool over = VR_DragPasses(pl, held) != 0;
                geom::store(glm::vec3{mid.x, mid.y, held->v.absmax[2] - pl->v.mins[2] - 6.f}, pl->v.origin);
                const bool inTop = VR_DragPasses(pl, held) != 0;
                geom::store(was, pl->v.origin);
                pl->v.flags = flags;
                box3d::giveWayOpen(num, false);
                Con_Printf("geomoddoors: piece %d: before he is let by %s; let by, beside it %s, over it %s, 6 units into its top %s\n",
                           NUM_FOR_EDICT(held),
                           before ? "passed" : "solid",
                           beside ? "passed" : "solid",
                           over ? "passed" : "solid",
                           inTop ? "passed" : "solid");
                t.check(!before, name, "a piece is solid to a player not let by");
                t.check(beside, name, "let by, he passes the piece beside him");
                t.check(!over && !inTop, name, "let by, what is under his feet stays solid");
            }
        }
    }
    else if (!strcmp(phase, "wedged"))
    {
        // wedged: the faced solid prop sunk 6 units into the floor with the player put in it (his box's middle at
        // its middle); the next frame's unstickProps says what it does with it (vr_debug_box3d 1: the script reads
        // it). wedged check: both put back.
        const bool there = held && !held->free && box3d::propMass(held) > 0.f;
        t.check(there, name, "a faced solid prop");
        if (there && Cmd_Argc() > 2 && !strcmp(Cmd_Argv(2), "check"))
        {
            Con_Printf("geomoddoors: the wedged thing %d went %.2f units since, %s\n",
                       NUM_FOR_EDICT(held),
                       static_cast<double>(
                           glm::distance(geom::vec(held->v.origin), carry.wedgedThing - glm::vec3{0.f, 0.f, 6.f})),
                       box3d::propWedged(NUM_FOR_EDICT(held)) ? "wedged still" : "wedged no more");
            geom::store(carry.wedgedThing, held->v.origin);
            geom::store(carry.wedgedPlayer, pl->v.origin);
            VectorCopy(vec3_origin, held->v.velocity);
            SV_LinkEdict(held, false);
            SV_LinkEdict(pl, false);
        }
        else if (there)
        {
            carry.wedgedThing   = geom::vec(held->v.origin);
            carry.wedgedPlayer  = geom::vec(pl->v.origin);
            const glm::vec3 mid = middleOf(held);
            // (his box's middle at its middle: in it from every side, not on its top)
            geom::store(glm::vec3{mid.x, mid.y, mid.z - 6.f - 0.5f * (pl->v.mins[2] + pl->v.maxs[2])}, pl->v.origin);
            held->v.origin[2] -= 6.f;
            VectorCopy(pl->v.origin, pl->v.oldorigin); // (SV_CheckStuck puts a stuck player back where he was)
            VectorCopy(vec3_origin, pl->v.velocity);
            SV_LinkEdict(held, false);
            SV_LinkEdict(pl, false);
            Con_Printf("geomoddoors: thing %d sunk 6 units into the floor, the player stood in it: %s\n",
                       NUM_FOR_EDICT(held),
                       box3d::propWedged(NUM_FOR_EDICT(held)) ? "wedged in the level" : "not wedged");
            t.check(box3d::propWedged(NUM_FOR_EDICT(held)), name, "sunk into the floor it is wedged in the level");
        }
    }
    else
    {
        return false;
    }
    return true;
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    char        name[64];
    q_snprintf(name, sizeof(name), "geomoddoors_%s", phase);
    testkit::Tally t;
    // (any map: keyreal; adbreak and the phases after it, on an Arcane Dimensions map under -game ad -game quakevr)
    const bool anyMap = !strcmp(phase, "keyreal") || !strcmp(phase, "adbreak") || !strcmp(phase, "rest") ||
                        !strcmp(phase, "block") || !strcmp(phase, "rebreak") || !strcmp(phase, "fade") ||
                        !strcmp(phase, "count") || !strcmp(phase, "loaded") || !strcmp(phase, "bitsound") ||
                        !strncmp(phase, "loop", 4) || !strcmp(phase, "props") || !strncmp(phase, "hold", 4) ||
                        !strcmp(phase, "face") || !strcmp(phase, "moved") || !strcmp(phase, "reach") ||
                        !strcmp(phase, "took") || !strcmp(phase, "mark") || !strcmp(phase, "went") ||
                        !strcmp(phase, "pull") || !strcmp(phase, "as") || !strcmp(phase, "through") ||
                        !strcmp(phase, "keepmark") || !strcmp(phase, "kept") || !strcmp(phase, "letby") ||
                        !strcmp(phase, "wedged");
    if (!sv.active || !progs::placementPlayer(Cmd_LocalSeat()) || (!anyMap && strcmp(sv.name, "e1m1") != 0))
    {
        Con_Printf(
            "vr_geomoddoors_test before|key|blast|rest|block|rocketbit|rocketbitcheck|rebreak|fade|sound|soundoff|"
            "soundcheck|frame|loaded|rocket|rocketcheck|keyreal|adbreak <model>|count|loopuse <model> [away]|loopbreak "
            "<rocket|blast|command> <leaf> <opening|closing>|loopcheck|loopchannels: a game you host on e1m1 (the loop phases, keyreal, adbreak, "
            "rest, block, rebreak, fade, count, loaded: any map), vr_geomod 1\n");
        t.check(false, name, "not hosting e1m1");
        t.verdict(name);
        return;
    }
    const progs::ServerVm vm;
    // (as: the phases act for another player in the game)
    edict_t*          pl = carry.player >= 1 && carry.player <= svs.maxclients && svs.clients[carry.player - 1].active
                               ? EDICT_NUM(carry.player)
                               : progs::placementPlayer(Cmd_LocalSeat());
    za::Vector<Group> gs;
    groups(gs);
    const Group* a = groupOf(gs, "*1");
    if (grabPhase(t, name, phase, pl))
    {
    }
    else if (!strcmp(phase, "before"))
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
            const int ofs = progs::fields().vr_itemId;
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
            t.check(stats().blown == blown && doorsDrawing("*17") == 1 && bitsOf(17).count == 0,
                    name,
                    "a blast of 500 leaves the key door standing");
            for (int i = 0; i < g->count; i++)
            {
                progs::fieldFloat(EDICT_NUM(g->pieces[i]), ofs) = 0.f;
            }
        }
    }
    else if (!strcmp(phase, "blast"))
    {
        t.check(a != nullptr, name, "the first double door stands");
        if (a)
        {
            blastPhase(t, name, *a, pl, true);
        }
    }
    else if (!strcmp(phase, "rest"))
    {
        const Bits b      = bitsOf(0);
        int        ground = 0, inMap = 0, props = 0;
        for (edict_t* e : b.all)
        {
            const glm::vec3 mid = middleOf(e);
            ground += (static_cast<int>(e->v.flags) & FL_ONGROUND) != 0 || glm::length(geom::vec(e->v.velocity)) < 4.f
                          ? 1
                          : 0;
            inMap += mid.z > carry.doorLo - 64.f && mid.z < carry.doorHi + 32.f ? 1 : 0;
            props += box3d::isBox3DProp(NUM_FOR_EDICT(e)) || holderOf(e) ? 1 : 0; // (in a hand: the hold's)
        }
        Con_Printf("geomoddoors: %d pieces: %d at rest, %d near the floor, %d Box3D's\n", b.count, ground, inMap, props);
        t.check(b.count >= 12, name, "the pieces there");
        t.check(ground == b.count, name, "every piece at rest");
        t.check(inMap == b.count, name, "every piece inside the map, near the floor");
        t.check(props == b.count, name, "every piece Box3D's prop");
    }
    else if (!strcmp(phase, "block"))
    {
        blockPhase(t, name, pl);
    }
    else if (!strcmp(phase, "rocketbit"))
    {
        edict_t*  e = carry.bit ? EDICT_NUM(carry.bit) : nullptr;
        glm::vec3 from{0.f};
        if (!e || e->free || !isBit(e) || !clearSide(e, pl, 96.f, from))
        {
            e = nullptr; // (block's piece walled in by the pile: another solid one with a clear side)
            for (edict_t* s : bitsOf(0).all)
            {
                e = !e && static_cast<int>(s->v.solid) == SOLID_BBOX && clearSide(s, pl, 96.f, from) ? s : e;
            }
        }
        t.check(e != nullptr, name, "a solid piece with a clear side (block's, or another)");
        edict_t* r = e ? geomodx::fireMissile(pl, "W_FireRocket") : nullptr;
        t.check(r != nullptr, name, "a rocket fired");
        if (e && r)
        {
            const glm::vec3 c = middleOf(e);
            geom::store(from, r->v.origin);
            geom::store(glm::normalize(c - from) * 1000.f, r->v.velocity);
            SV_LinkEdict(r, false);
            carry.rocket = NUM_FOR_EDICT(r);
            carry.bitAt  = c;
        }
    }
    else if (!strcmp(phase, "rocketbitcheck"))
    {
        const edict_t* r = carry.rocket ? EDICT_NUM(carry.rocket) : nullptr;
        float          d = 1e9f;
        for (edict_t* e : bitsOf(0).all)
        {
            const glm::vec3 at = glm::clamp(stats().lastBlast, geom::vec(e->v.absmin), geom::vec(e->v.absmax));
            d                  = za::min(d, glm::distance(at, stats().lastBlast));
        }
        Con_Printf("geomoddoors: the rocket burst %.0f units from the piece it was fired at, %.0f from a piece's box\n",
                   glm::distance(stats().lastBlast, carry.bitAt),
                   d);
        t.check(r && (r->free || static_cast<int>(r->v.movetype) == MOVETYPE_NONE ||
                      static_cast<int>(r->v.solid) == SOLID_NOT),
                name,
                "the rocket burst");
        t.check(d < 16.f, name, "it burst on a piece (it did not pass through)");
    }
    else if (!strcmp(phase, "rebreak"))
    {
        rebreakPhase(t, name, pl);
    }
    else if (!strcmp(phase, "fade"))
    {
        // (doorgrab: the light pieces past vr_geomod_door_bits_light, here 0: all but the one in the hand)
        const Bits three  = bitsOf(0, 3);
        int        inHand = 0;
        for (edict_t* e : three.all)
        {
            inHand += holderOf(e) ? 1 : 0;
        }
        Con_Printf("geomoddoors: %d faded, %d of the last break left (%d in a hand)\n", stats().faded, three.count, inHand);
        t.check(stats().faded >= carry.debris - inHand && carry.debris > 0 && three.count == inHand,
                name,
                "the light pieces past the most kept faded and gone, but the one in the hand");
    }
    else if (!strcmp(phase, "sound"))
    {
        const Group* g = groupOf(gs, "*5");
        t.check(g && g->stay == Stay::No, name, "the door *5 stands");
        if (g)
        {
            edict_t*  m    = EDICT_NUM(g->master);
            const int self = pr_global_struct->self, other = pr_global_struct->other;
            pr_global_struct->time  = qcvm->time;
            pr_global_struct->self  = EDICT_TO_PROG(m);
            pr_global_struct->other = EDICT_TO_PROG(pl);
            (void)progs::setGlobalEnt("activator", pl);
            PR_ExecuteProgram(m->v.use);
            pr_global_struct->self  = self;
            pr_global_struct->other = other;
            carry.soundDoor         = g->master;
            carry.pieceCount        = g->count;
            for (int i = 0; i < g->count; i++)
            {
                carry.pieces[i] = g->pieces[i];
            }
            t.check(glm::length(geom::vec(m->v.velocity)) > 0.f, name, "it opens (moves)");
        }
    }
    else if (!strcmp(phase, "soundoff"))
    {
        const bool heard = carry.soundDoor && playing(carry.soundDoor);
        Con_Printf("geomoddoors: the door %d %s (sound %s)\n",
                   carry.soundDoor,
                   heard ? "plays its sound" : "is silent",
                   shm ? "on" : "off");
        t.check(!shm || heard, name, "the moving door plays its sound");
        const int silenced = stats().silenced;
        t.check(carry.soundDoor && detach(carry.soundDoor, geom::vec(pl->v.origin), 1.f, Why::Command, pl),
                name,
                "blown off while it moves");
        t.check(stats().silenced == silenced + carry.pieceCount, name, "its sounds stopped");
    }
    else if (!strcmp(phase, "soundcheck"))
    {
        bool quiet = carry.pieceCount > 0;
        for (int i = 0; i < carry.pieceCount; i++)
        {
            quiet = quiet && !playing(carry.pieces[i]);
        }
        t.check(quiet, name, "its sound stays stopped");
    }
    else if (!strcmp(phase, "loopuse"))
    {
        // doorloop: vr_geomoddoors_test loopuse <model> [away]: the player walks up to that door (it opens), or stands
        // `away` units before it (150: it shuts again after its wait).
        const Group* g = groupOf(gs, Cmd_Argc() > 2 ? Cmd_Argv(2) : "");
        t.check(g && g->stay == Stay::No, name, "the door stands and can come off");
        carry.soundDoor = carry.pieceCount = 0;
        if (g)
        {
            standBefore(*g, pl, Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 32.f);
            carry.soundDoor  = g->master;
            carry.pieceCount = g->count;
            for (int i = 0; i < g->count; i++)
            {
                carry.pieces[i] = g->pieces[i];
            }
        }
    }
    else if (!strcmp(phase, "loopbreak"))
    {
        loopBreakPhase(t, name, gs, pl);
    }
    else if (!strcmp(phase, "loopcheck"))
    {
        // ... and after: no door stands there, each leaf inert and silent on this client, whatever it played.
        bool off = carry.pieceCount > 0;
        for (const Group& g : gs)
        {
            off = off && g.master != carry.soundDoor;
        }
        t.check(off, name, "the door is off its hinges");
        int loops = 0, sounds = 0;
        for (int i = 0; i < carry.pieceCount; i++)
        {
            loops += loopsOn(carry.pieces[i]);
            sounds += playing(carry.pieces[i]) ? 1 : 0;
        }
        Con_Printf("geomoddoors: after the break this client plays %d loops, %d sounds on its leaves\n", loops, sounds);
        t.check(loops == 0, name, "this client plays no loop on its leaves");
        t.check(sounds == 0, name, "nor any other sound of theirs");
    }
    else if (!strcmp(phase, "loopchannels"))
    {
        // doorloop: a loop started on every dynamic channel of this client, each stopped as svc_stopsound stops it:
        // none plays on (S_StopSound never looked at the last four: a door's loop that had landed there went on).
        sfx_t* const            sfx = S_PrecacheSound("doors/hydro1.wav");
        const sfxcache_t* const sc  = sfx ? S_LoadSound(sfx) : nullptr;
        t.check(!shm || (sc && sc->loopstart >= 0), name, "doors/hydro1.wav loops");
        if (shm && sc && sc->loopstart >= 0)
        {
            constexpr int base = 20000; // (entity numbers no map reaches)
            for (int i = 0; i < MAX_DYNAMIC_CHANNELS; i++)
            {
                S_StartSound(base + i, 2, sfx, pl->v.origin, 1.f, 1.f);
            }
            int started = 0, last = 0, left = 0;
            for (int i = NUM_AMBIENTS; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
            {
                const bool mine = snd_channels[i].sfx == sfx && snd_channels[i].entnum >= base;
                started += mine ? 1 : 0;
                last += mine && i >= MAX_DYNAMIC_CHANNELS ? 1 : 0;
            }
            for (int i = 0; i < MAX_DYNAMIC_CHANNELS; i++)
            {
                S_StopSound(base + i, 2);
                left += loopsOn(base + i);
            }
            Con_Printf("geomoddoors: %d loops started (%d on the last %d channels), %d left after their stops\n",
                       started,
                       last,
                       NUM_AMBIENTS,
                       left);
            t.check(started >= MAX_DYNAMIC_CHANNELS - 8 && last > 0, name, "a loop on the dynamic channels, the last ones too");
            t.check(left == 0, name, "none plays on after its stop");
        }
    }
    else if (!strcmp(phase, "frame"))
    {
        framePhase(t, name, groupOf(gs, "*38"));
        carry.savedBits = bitsOf(0).count;
    }
    else if (!strcmp(phase, "loaded"))
    {
        const bool e1m1 = !strcmp(sv.name, "e1m1");
        t.check(carry.leaves[0][0] && doorsDrawing(carry.leaves[0]) == 0 && doorsDrawing(carry.leaves[1]) == 0 &&
                    (!e1m1 || doorsDrawing("*38") == 0),
                name,
                "still off their hinges after the load");
        const Bits b     = bitsOf(0);
        int        props = 0;
        for (edict_t* e : b.all)
        {
            props += box3d::isBox3DProp(NUM_FOR_EDICT(e)) || holderOf(e) ? 1 : 0; // (in a hand: the hold's)
        }
        Con_Printf("geomoddoors: after the load %d pieces (%d before the save), %d Box3D's\n", b.count, carry.savedBits, props);
        t.check(b.count > 0 && b.count == carry.savedBits, name, "the pieces there as saved");
        if (carry.held > 0)
        {
            // (doorgrab: saved with a piece in the hand)
            edict_t* h = carry.held < qcvm->num_edicts ? EDICT_NUM(carry.held) : nullptr;
            t.check(h && !h->free && isBit(h) && holderOf(h) == pl, name, "the piece in the hand still in it");
        }
        t.check(props == b.count, name, "each Box3D's again");
        t.check(!groupOf(gs, carry.leaves[0]) && (!e1m1 || !groupOf(gs, "*38")), name, "no group of them stands");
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
        t.check(!groupOf(gs, "*1"), name, "the second rocket blew the first double door off its hinges");
        t.check(stats().blown >= 1 && stats().bodies >= 12, name, "its leaves broken in pieces");
    }
    else if (!strcmp(phase, "adbreak"))
    {
        // An AD map's double door (its model's group: AD's func_door in the native game) blown as e1m1's first is.
        const char*  model = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        const Group* g     = groupOf(gs, model);
        t.check(g && g->stay == Stay::No && g->count == 2, name, "the double door can come off");
        if (g && g->count == 2)
        {
            Con_Printf("geomoddoors: %s's door %d (%s)\n", sv.name, g->master, PR_GetString(EDICT_NUM(g->master)->v.classname));
            watch(true);
            blastPhase(t, name, *g, pl, false);
        }
    }
    else if (!strcmp(phase, "count"))
    {
        carry.savedBits = bitsOf(0).count;
        Con_Printf("geomoddoors: %d pieces before the save\n", carry.savedBits);
        t.check(carry.savedBits > 0, name, "pieces there");
    }
    else if (!strcmp(phase, "bitsound"))
    {
        // (yardmaps) vr_geomoddoors_test bitsound [material]: every piece lying about sounds as its door's texture
        // reads (physsound::materialOfTexture), and as `material` if given
        const Bits  all  = bitsOf(0);
        const char* want = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
        int         same = 0, asked = 0;
        char        tex[16]{};
        const char* heardName = "none";
        for (edict_t* e : all.all)
        {
            const bool has = bodyTexture(e, tex);
            const int  mi  = static_cast<int>(e->v.modelindex);
            const physsound::Material heard = physsound::materialOf(e, mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr);
            heardName = physsound::materialName(heard);
            same += has && heard == physsound::materialOfTexture(tex) ? 1 : 0;
            asked += !strcmp(heardName, want) ? 1 : 0;
        }
        Con_Printf("geomoddoors: %d pieces, the last of %s: it sounds %s; %d as their texture reads\n",
                   all.count,
                   tex[0] ? tex : "?",
                   heardName,
                   same);
        t.check(all.count > 0, name, "pieces there");
        t.check(same == all.count, name, "each piece sounds as its door's texture reads");
        if (want[0])
        {
            t.check(asked == all.count, name, "they sound as asked");
        }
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
        Con_Printf("vr_geomoddoors_test: no such phase\n");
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
