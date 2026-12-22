// vr_geomodledge_test.cpp -- blasted ledges and ladders stop being climbable (geomodledge; his note 2026-12-10:
// "Destroying brush-based ladders and general geometry that counts as a ledge doesn't seem to have the ledge
// removed/adjusted"; Misc/quakevr/geomodledge_test.sh). vr_geomodledge_test <phase> on maps/vrmantle.bsp (blocks along
// x, block i at x 160i..160i+96, y 0..96, its lip along y 0 facing -y, tops 48 64 80 96 128 160), vr_geomod 1, each
// phase ending on "geomodledge_<phase>: N passed, M failed" (vr_climb's hold search: climb::tryHold):
//   before -- block 1's lip (top 64) taken at x 224 and 172 (the world's), mantled onto at 224; block 2's face at 48
//             (top 80) no hold; a ladder volume (vr_climb_ladder, a trigger like AD's trigger_ladder) on block 5's face
//             held at z 112 and 56.
//   carve  -- a sphere (r 28) at block 1's lip at x 224; a vertical cylinder (r 90, z 48 up) taking block 2's front
//             down to a step at 48; a sphere (r 20) through block 5's face behind the ladder at z 128.
//   after  -- block 1: nothing at 224 (exact; leniency: nothing within 6 of it), the world's lip at 172 still taken,
//   the
//             promoted lip left at 191 (the box from 188) taken on its piece; block 2: the new step's lip at 48 taken
//             (a piece) and mantled onto; the ladder: no hold at the hole (z 124), still held at 56 (a volume rung).
// The ladder volume is made by `before` (an edict: SOLID_TRIGGER, .vr_climb_ladder 1), as AD's are.

#include "q_types.h"
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "vr_climb.hpp"
#include "vr_deform.hpp"
#include "vr_edictindex.hpp"
#include "vr_geomod.hpp"
#include "vr_ledges.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomodledge_test.hpp"

namespace qvr::geomodledge
{

namespace
{

// The ladder volume `before` made (0: none yet).
int ladderNum = 0; // seat-shared: the server's test edict, not a player's

constexpr float ladderX = 848.f; // block 5's middle
constexpr float holdY   = 2.f;   // a hold on a lip along y 0: holdInset in over the top

// The local player put standing (or hanging: his feet at `feetZ`) at x, y, facing +y.
void place(edict_t* pl, float x, float y, float feetZ)
{
    pl->v.origin[0]   = x;
    pl->v.origin[1]   = y;
    pl->v.origin[2]   = feetZ - pl->v.mins[2];
    pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
    pl->v.angles[0] = pl->v.angles[2] = 0.f;
    pl->v.angles[1]                   = 90.f;
    SV_LinkEdict(pl, false);
}

// A grip at `hand` (exact or with Grab Leniency): what it takes, printed.
[[nodiscard]] bool grip(edict_t* pl, const glm::vec3& hand, bool lenient, climb::TryHold& h)
{
    const bool found = climb::tryHold(pl, hand, lenient, h);
    if (found)
    {
        Con_Printf("geomodledge: grip %.0f %.0f %.0f%s: hold %.1f %.1f %.1f top %.1f on %d%s, mantle %s\n",
                   hand.x,
                   hand.y,
                   hand.z,
                   lenient ? " (lenient)" : "",
                   h.hold.x,
                   h.hold.y,
                   h.hold.z,
                   h.top,
                   h.entNum,
                   h.volume ? " (ladder volume)" : "",
                   h.mantle ? "yes" : "no");
    }
    else
    {
        Con_Printf("geomodledge: grip %.0f %.0f %.0f%s: none\n", hand.x, hand.y, hand.z, lenient ? " (lenient)" : "");
    }
    return found;
}

// The ladder volume against block 5's face: 32 wide, 8 deep, the block's height.
void makeLadder()
{
    const int ofs = progs::fields().vr_climb_ladder;
    if (ofs < 0)
    {
        return;
    }
    edict_t* e          = ED_Alloc();
    e->v.solid          = SOLID_TRIGGER;
    e->v.movetype       = MOVETYPE_NONE;
    e->v.origin[0]      = ladderX;
    e->v.origin[1]      = -4.f;
    e->v.origin[2]      = 0.f;
    const float mins[3] = {-16.f, -4.f, 0.f}, maxs[3] = {16.f, 4.f, 160.f};
    VectorCopy(mins, e->v.mins);
    VectorCopy(maxs, e->v.maxs);
    VectorSubtract(maxs, mins, e->v.size);
    progs::setFieldFloat(e, ofs, 1.f);
    edictindex::fieldStored(e, ofs); // (as the game's own store tells it)
    SV_LinkEdict(e, false);
    ladderNum = NUM_FOR_EDICT(e);
}

QVR_DEBUG_CMD void test_f()
{
    const char* phase = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    char        name[64];
    q_snprintf(name, sizeof(name), "geomodledge_%s", phase);
    testkit::Tally t;
    if (!sv.active || !progs::placementPlayer(Cmd_LocalSeat()) || strcmp(sv.name, "vrmantle") != 0)
    {
        Con_Printf("vr_geomodledge_test before|carve|after: a game you host on map vrmantle, vr_geomod 1\n");
        t.check(false, name, "not on vrmantle");
        t.verdict(name);
        return;
    }
    if (!strcmp(phase, "after") && ledges::rebuildHeld())
    {
        // (The carved pieces' ledges are made a moment after the last carve, of(): asked for in the carve's own frame,
        // the pieces had none. Asked again each frame until they are due.)
        Cbuf_InsertText("wait\nvr_geomodledge_test after\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              pl = progs::placementPlayer(Cmd_LocalSeat());
    climb::TryHold        h;
    if (!strcmp(phase, "before"))
    {
        place(pl, 224.f, -18.f, 0.f);
        t.check(grip(pl, {224.f, holdY, 65.f}, false, h) && h.entNum == 0 &&
                    glm::distance(h.hold, glm::vec3{224.f, holdY, 65.f}) < 2.f,
                name,
                "block 1's lip taken at 224");
        t.check(h.mantle, name, "mantled onto block 1 from 224");
        t.check(grip(pl, {172.f, holdY, 65.f}, false, h) && h.entNum == 0, name, "block 1's lip taken at 172");
        place(pl, 368.f, -18.f, 0.f);
        t.check(!grip(pl, {368.f, holdY, 49.f}, false, h), name, "no hold on block 2's face at 48");
        if (!ladderNum)
        {
            makeLadder();
        }
        t.check(ladderNum > 0, name, "the ladder volume made");
        place(pl, ladderX, -30.f, 0.f);
        t.check(grip(pl, {ladderX, -4.f, 112.f}, false, h) && h.volume, name, "the ladder held at 112");
        t.check(grip(pl, {ladderX, -4.f, 56.f}, false, h) && h.volume, name, "the ladder held at 56");
    }
    else if (!strcmp(phase, "carve"))
    {
        const auto carve = [&](deform::ShapeKind kind, const glm::dvec3& a, const glm::dvec3& b, double r, const char* what)
        {
            deform::Carve s;
            s.kind   = kind;
            s.a      = a;
            s.b      = b;
            s.radius = r;
            deform::WorldCarveStats st;
            const bool              ok = deform::carveWorld(s, 2, st) && st.made > 0;
            Con_Printf("geomodledge: carved %s: %d promoted, %d pieces, %d cut, %d made\n",
                       what,
                       st.promoted,
                       st.pieces,
                       st.cut,
                       st.made);
            t.check(ok, name, what);
        };
        carve(deform::ShapeKind::Sphere, {224.0, 0.0, 64.0}, {224.0, 0.0, 64.0}, 28.0, "block 1's lip");
        carve(deform::ShapeKind::Cylinder, {368.0, -40.0, 48.0}, {368.0, -40.0, 200.0}, 90.0, "block 2's step");
        carve(deform::ShapeKind::Sphere, {ladderX, 0.0, 128.0}, {ladderX, 0.0, 128.0}, 20.0, "the ladder's wall");
        t.check(geomod::boxCount() == 3, name, "three carved boxes");
    }
    else if (!strcmp(phase, "after"))
    {
        place(pl, 224.f, -18.f, 0.f);
        const glm::vec3 gone{224.f, holdY, 65.f};
        t.check(!grip(pl, gone, false, h), name, "nothing at block 1's carved lip (exact)");
        t.check(!grip(pl, gone, true, h) || glm::distance(h.hold, gone) > 6.f, name, "nothing at it with leniency");
        t.check(grip(pl, {172.f, holdY, 65.f}, false, h) && h.entNum == 0, name, "the world's lip still taken at 172");
        t.check(grip(pl, {191.f, holdY, 65.f}, false, h) && h.entNum > 0, name, "the promoted lip taken at 191 (a piece)");
        place(pl, 368.f, -18.f, 0.f);
        t.check(grip(pl, {368.f, holdY, 49.f}, false, h) && h.entNum > 0 && glm::abs(h.top - 48.f) < 1.f,
                name,
                "the new step's lip at 48 taken");
        t.check(h.mantle, name, "mantled onto the new step");
        place(pl, ladderX, -30.f, 0.f);
        t.check(!grip(pl, {ladderX, -4.f, 124.f}, false, h), name, "no ladder hold at the hole");
        t.check(grip(pl, {ladderX, -4.f, 56.f}, false, h) && h.volume, name, "the ladder still held at 56");
    }
    else
    {
        Con_Printf("vr_geomodledge_test before|carve|after\n");
        t.check(false, name, "no such phase");
    }
    t.verdict(name);
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomodledge_test", test_f);
}

} // namespace qvr::geomodledge
