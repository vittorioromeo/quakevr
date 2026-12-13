// vr_geomoddoors_test.cpp -- doors blown off their hinges: the self-test (geomoddoors; Misc/quakevr/geomoddoors_test.sh).
// vr_geomoddoors_test <phase> on e1m1 (vr_geomod 1), each phase ending on "geomoddoors_<phase>: N passed, M failed":
//   before  -- which doors can come off: the first double door (*1, *2) and three more; the rising pillar (*3), the slime
//              bridge (*15, open air over it) are no door panels, the secret doors (*10 ...) stay, the lift (*8), the spikes (*34
//              ...) are too small; a player's box can't pass the first double door. A trigger_counter (count 5) is made
//              its master's target: what it fires is counted.
//   key     -- the door *17 given a key (vr_itemId) for a moment: a blast of 500 at it leaves it standing; taken away.
//   blast   -- a rocket's blast (120) 8 units before the first double door: both leaves off at the frame's end (inert:
//              not solid, not drawn, used no more, their sounds stopped), each broken into 6 to 8 pieces (geomoddoors2:
//              solid Box3D props of their own models) thrown away from the blast, the counter used once (5 -> 4); the
//              doorway no longer shut by the door; a second blast there does nothing more to the door (the counter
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
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "q_sound.h"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_deform.hpp"
#include "vr_geom.hpp"
#include "vr_geomod.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomoddoors_frac.hpp"
#include "vr_geomodx_test.hpp"
#include "vr_physsound.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomoddoors_test.hpp"

namespace qvr::geomoddoors
{

namespace
{

constexpr const char* counterName = "gmdoors_counter";

// What the phases hand on to the later ones.
struct Carry
{
    int       bit{0};       // block: the resting solid piece
    glm::vec3 bitAt{0.f};   // ... where it lies
    int       rocket{0};    // rocketbit: the rocket
    int       debris{0};    // rebreak: the debris made
    int       soundDoor{0}; // sound: the door *5's master
    int       pieces[maxPieces]{};
    int       pieceCount{0};
    int       savedBits{-1};              // frame, count: the pieces before the save
    float     doorLo{0.f}, doorHi{128.f}; // the broken door's bottom and top (rest: the pieces near its floor)
    char      leaves[2][16]{};            // its leaves' models (loaded: still off)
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

// Whether Quake's player box passes from `a` to `b`: `type` MOVE_NORMAL (the world and the solid entities, the player
// passed) or MOVE_NOMONSTERS (the world and the doors: the pieces aside).
[[nodiscard]] bool boxPasses(const glm::vec3& a, const glm::vec3& b, edict_t* pl, int type = MOVE_NORMAL)
{
    vec3_t        s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    const trace_t tr = SV_Move(s, mins, maxs, e, type, pl);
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
    if (!strcmp(how, "command"))
    {
        t.check(detach(g->master, spot, 1.f, Why::Command, pl), name, "taken off by the command");
    }
    else if (!strcmp(how, "rocket"))
    {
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
    t.check(stats().silenced == silenced + g->count, name, "the server stopped each leaf's sounds");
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
    carry.doorLo = g.lo.z;
    carry.doorHi = g.hi.z;
    q_strlcpy(carry.leaves[0], PR_GetString(EDICT_NUM(g.pieces[0])->v.model), sizeof(carry.leaves[0]));
    q_strlcpy(carry.leaves[1], PR_GetString(EDICT_NUM(g.pieces[1])->v.model), sizeof(carry.leaves[1]));
    const glm::vec3 at   = blastSpot(g);
    const char*     m0   = PR_GetString(EDICT_NUM(g.pieces[0])->v.model);
    const char*     m1   = PR_GetString(EDICT_NUM(g.pieces[1])->v.model);
    const int       made = stats().bodies, silenced = stats().silenced;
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
        solidProps = solidProps && static_cast<int>(e->v.movetype) == MOVETYPE_BOUNCE &&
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
            "a second blast there fires nothing more");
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
    // A player's box walking into it at its own height, from as near as it starts clear.
    const glm::vec3 way   = glm::normalize(glm::vec3{from.x - c.x, from.y - c.y, 0.f});
    const float     half  = 0.5f * za::max(e->v.size[0], e->v.size[1]);
    bool            tried = false, blocked = false;
    for (int k = 0; k < 12 && !tried; k++)
    {
        const float reach = 20.f + 16.f * static_cast<float>(k % 4);
        glm::vec3   p     = c + way * (reach + half);
        p.z               = c.z + 8.f * static_cast<float>(k / 4); // (its middle, then higher: clear of the floor)
        glm::vec3 q       = c - way * half;
        q.z               = p.z;
        vec3_t        ps{p.x, p.y, p.z}, qs{q.x, q.y, q.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
        const trace_t w = SV_Move(ps, mins, maxs, qs, MOVE_NORMAL, pl);
        if (!w.startsolid)
        {
            tried   = true;
            blocked = w.fraction < 1.f && w.ent && isBit(w.ent);
            Con_Printf("geomoddoors: a player's box from %.0f %.0f %.0f stopped at %.2f by %s\n",
                       p.x,
                       p.y,
                       p.z,
                       w.fraction,
                       w.ent ? PR_GetString(w.ent->v.classname) : "nothing");
        }
    }
    t.check(tried && blocked, name, "a player's box walking into it stops at it (or at a piece beside it)");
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
        Con_Printf("geomoddoors: the last break: %d pieces, %d debris\n", three.count, three.cosmetic);
        bool loose = three.count >= 3 && three.cosmetic == three.count;
        for (edict_t* e : three.all)
        {
            loose = loose && static_cast<int>(e->v.solid) == SOLID_NOT &&
                    progs::fieldFloat(e, progs::fields().vr_rigid) == 1.f;
        }
        t.check(loose, name, "the last break's pieces are debris (not solid, vr_rigid 1)");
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
                        !strncmp(phase, "loop", 4);
    if (!sv.active || !progs::localPlayer() || (!anyMap && strcmp(sv.name, "e1m1") != 0))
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
            props += box3d::isBox3DProp(NUM_FOR_EDICT(e)) ? 1 : 0;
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
        const Bits three = bitsOf(0, 3);
        Con_Printf("geomoddoors: %d faded, %d of the last break left\n", stats().faded, three.count);
        t.check(stats().faded >= carry.debris && carry.debris > 0 && three.count == 0, name, "the debris faded and gone");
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
            props += box3d::isBox3DProp(NUM_FOR_EDICT(e)) ? 1 : 0;
        }
        Con_Printf("geomoddoors: after the load %d pieces (%d before the save), %d Box3D's\n", b.count, carry.savedBits, props);
        t.check(b.count > 0 && b.count == carry.savedBits, name, "the pieces there as saved");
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
        t.check(!groupOf(gs, "*1"), name, "the rocket blew the first double door off its hinges");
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
