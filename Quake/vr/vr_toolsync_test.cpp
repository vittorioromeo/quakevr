// vr_toolsync_test.cpp -- toolsync2 (docs/vr-port/TOOLGUN.md, "Sync: tool actions"): vr_toolsync_split_test, the toolgun
// on two splitscreen seats. Coop e1m1, flat-screen, seat 2 joined by a mock pad; each seat's toolgun driven its own way
// (vr_toolgun_test_aim's beam, its trigger as its hand's button: the seat's own actions, submitted for its own player):
//   tools   both seats hold the toolgun, seat 1 on Spawn and seat 2 on the Physgun at once (each its own tool), then
//           swapped (seat 2 Spawn, seat 1 Physgun)
//   spawn   seat 2 spawns a Wooden Crate on the floor ahead: the server has it, served for seat 2's player; both
//           seats' views have it where the server has it
//   byfist  (sysaudit) both seats' players take an explosive box by its drawn surface alike: a hand just inside its
//           drawn top is on it as a prop, 8 units over it not (seat 2's went by its hand box on the entity box)
//   physgun seat 1 takes it with the physgun and lifts it (the beam turned up): it rises on the server and in both
//           views; let go, it falls back down
//   putaway (sysaudit) seat 1 takes and lifts it again, then its toolgun goes away mid-hold (the server's weapon first):
//           its DragEnd is still served, the crate falls and is not left pinned
//   remove  seat 2 removes it (the Remove tool): gone from the server and from both views
//   leave   (sysaudit2) seat 2 spawns another, lifts it with its physgun and leaves the game mid-hold: the server lets
//           go of it (toolgun::clientDropped), it falls back down, not pinned
// Every wait is on its condition (a stage's give-up: FAIL "timed out"). Verdict "toolsync_split_test: N passed, M failed".

#include "vr_api_progs.h"
#include "q_types.h"
#include "vr_seat.hpp"
#include "vr_holsterzones.hpp"
#include "vr_magholster.hpp"

#include "common.h"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "vr_progs.hpp"
#include "vr_box3d.hpp"
#include "vr_grab.hpp"
#include "vr_hand.hpp"
#include "vr_testkit.hpp"
#include "vr_toolact.hpp"
#include "vr_toolgun.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

extern "C" void IN_MockPad(int k, qboolean on);

namespace qvr::seat
{
namespace
{
constexpr int   giveUpFrames = 2880; // a stage's give-up (40 s of game time): a FAIL "timed out"
constexpr float seenNear     = 8.f;  // units: a view's copy of the crate this near the server's
constexpr float lifted       = 16.f; // units the physgun lifts it at least
constexpr int   settleFrames = 36;   // frames a view's copy is given to follow the server once it has it

struct ToolsyncTest
{
    testkit::Tally tally;
    bool           on         = false;
    bool           leaveRound = false; // sysaudit2: the second crate's round (seat 2 leaves holding it)
    int            stage      = 0;
    int            frames     = 0;   // frames in this stage
    int            crate      = 0;   // the crate's entity
    float          floorZ     = 0.f; // its origin's z as spawned
    float          topZ       = 0.f; // the highest the server had it while held
    int            served     = 0;   // toolact::served(op) before the step
    glm::vec3      ahead{0.f}; // where seat 2's beam is aimed (below the floor ahead of it: the beam meets the floor)
} toolsyncTest;                // seat-shared: a test's own state

bool check(const bool ok, const char* what)
{
    if (toolsyncTest.tally.check(ok, "toolsync_split_test", what))
    {
        Con_Printf("toolsync_split_test: PASS %s\n", what);
    }
    return ok;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return svs.clients[i].edict;
        }
    }
    return nullptr;
}

[[nodiscard]] bool holdsToolgun(const int s)
{
    edict_t* const p = playerOf(s);
    return p && static_cast<int>(p->v.weapon) == toolgun::weaponId;
}

// The crate on the server (false: gone, or another entity in its slot).
[[nodiscard]] bool serverCrate(glm::vec3& out)
{
    const progs::ServerVm vm;
    const int             n = toolsyncTest.crate;
    if (n <= 0 || n >= qcvm->num_edicts || EDICT_NUM(n)->free ||
        ZA_STRCMP(PR_GetString(EDICT_NUM(n)->v.classname), "vr_crate"))
    {
        return false;
    }
    out = glm::vec3{EDICT_NUM(n)->v.origin[0], EDICT_NUM(n)->v.origin[1], EDICT_NUM(n)->v.origin[2]};
    return true;
}

// Seat s's view of the crate: in its latest update from the server (false: not there).
[[nodiscard]] bool seenBy(const int s, glm::vec3& out)
{
    const Scope in(at(s));
    const int   n = toolsyncTest.crate;
    if (n <= 0 || n >= cl.num_entities || !cl_entities[n].model || cl_entities[n].msgtime != cl.mtime[0])
    {
        return false;
    }
    out = glm::vec3{cl_entities[n].origin[0], cl_entities[n].origin[1], cl_entities[n].origin[2]};
    return true;
}

// Both views have the crate within seenNear of the server's.
[[nodiscard]] bool bothSee(float& worst)
{
    glm::vec3 sv0;
    worst = 0.f;
    if (!serverCrate(sv0))
    {
        return false;
    }
    for (int s = 0; s < 2; s++)
    {
        glm::vec3 c;
        if (!seenBy(s, c))
        {
            return false;
        }
        worst = za::max(worst, glm::distance(c, sv0));
    }
    return worst < seenNear;
}

[[nodiscard]] bool neitherSees()
{
    glm::vec3 c{0.f};
    return !seenBy(0, c) && !seenBy(1, c);
}

// Seat s: its tool, its beam's point (or its hand's: off), its trigger.
void seatDo(const int s, const int tool, const bool aim, const glm::vec3& point, const int trigger)
{
    const Scope in(at(s));
    if (tool >= 0 && toolgun::currentToolIndex() != tool)
    {
        toolgun::setTool(tool);
    }
    toolgun::testAim(aim, point);
    if (trigger >= 0)
    {
        toolgun::testTrigger(trigger != 0);
    }
}

[[nodiscard]] int seatTool(const int s)
{
    const Scope in(at(s));
    return toolgun::currentToolIndex();
}

void next(const int stage)
{
    toolsyncTest.stage  = stage;
    toolsyncTest.frames = 0;
}

void finish()
{
    for (int s = 0; s < 2; s++)
    {
        if (plays(s))
        {
            seatDo(s, -1, false, glm::vec3{0.f}, 0);
        }
    }
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(0, false);
    toolsyncTest.on = false;
    toolsyncTest.tally.verdict("toolsync_split_test");
}

constexpr int spawnTool   = static_cast<int>(toolgun::Tool::Spawn);
constexpr int removeTool  = static_cast<int>(toolgun::Tool::Remove);
constexpr int physgunTool = static_cast<int>(toolgun::Tool::Physgun);

// The crate seat 2 spawned: a vr_crate near its beam's point that was not there before (0: none yet).
[[nodiscard]] int findCrate()
{
    const progs::ServerVm vm;
    for (int n = svs.maxclients + 1; n < qcvm->num_edicts; n++)
    {
        edict_t* e = EDICT_NUM(n);
        if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "vr_crate") && e->v.spawnflags == 0.f &&
            glm::distance(glm::vec3{e->v.origin[0], e->v.origin[1], 0.f},
                          glm::vec3{toolsyncTest.ahead.x, toolsyncTest.ahead.y, 0.f}) < 48.f)
        {
            return n;
        }
    }
    return 0;
}

// sysaudit (byfist): an explosive box (carried, not force-grabbable) is taken by its drawn surface for both seats'
// players alike: a hand point just inside the middle of its drawn top is on it as a carried prop (grab::Kind::Prop:
// held::grabTouch, the fist or the hand's point against the drawn surface), one 8 units over it is not on it. Before,
// only the first player was tested by the drawn surface; the second by the hand's 5-unit box against the entity's box
// (Kind::Box: with a fist, on it with the hand visibly off it). Synchronous: a box spawned high over seat 1, each
// player's main hand point set for the query and put back, the box removed.
void grabCheck()
{
    const progs::ServerVm vm;
    const func_t          spawnFn = progs::findFunction("misc_explobox");
    const int             pos     = progs::handFields(HAND_MAIN).pos;
    edict_t* const        p1      = playerOf(0);
    if (!spawnFn || pos < 0 || !p1)
    {
        check(false, "byfist: misc_explobox's spawn function, the hand field, seat 1's player");
        return;
    }
    edict_t* const box = ED_Alloc();
    box->v.classname   = PR_SetEngineString("misc_explobox");
    for (int k = 0; k < 3; k++)
    {
        box->v.origin[k] = p1->v.origin[k];
    }
    box->v.origin[2] += 256.f;
    pr_global_struct->self = EDICT_TO_PROG(box);
    pr_global_struct->time = qcvm->time;
    PR_ExecuteProgram(spawnFn);
    const qmodel_t* model = box->free ? nullptr : sv.models[static_cast<int>(box->v.modelindex)];
    if (!model)
    {
        check(false, "byfist: an explosive box spawned");
        return;
    }
    const glm::vec3 mid{box->v.origin[0] + 0.5f * (model->mins[0] + model->maxs[0]),
                        box->v.origin[1] + 0.5f * (model->mins[1] + model->maxs[1]),
                        0.f};
    const glm::vec3 above{mid.x, mid.y, box->v.origin[2] + model->maxs[2] + 8.f};
    const glm::vec3 on{mid.x, mid.y, box->v.origin[2] + model->maxs[2] - 1.f}; // (just inside its drawn top)
    for (int s = 0; s < 2; s++)
    {
        edict_t* const  p     = playerOf(s);
        const glm::vec3 saved = progs::fieldVec(p, pos);
        progs::setFieldVec(p, pos, above);
        const bool offTaken = static_cast<bool>(grab::touch(box, p, HAND_MAIN));
        progs::setFieldVec(p, pos, on);
        const grab::Candidate onIt = grab::touch(box, p, HAND_MAIN);
        progs::setFieldVec(p, pos, saved);
        check(!offTaken && onIt && onIt.kind == grab::Kind::Prop,
              va("byfist: seat %d's player (entity %d): a hand 8 units over the explosive box's drawn top is %s; just "
                 "inside it %s, as a %s",
                 s + 1,
                 NUM_FOR_EDICT(p),
                 offTaken ? "on it" : "not on it",
                 onIt ? "on it" : "not on it",
                 grab::name(onIt.kind)));
    }
    ED_Free(box);
}

// sysaudit2 (Holsters 1, 5): the holster zones and the magnetic holster's presses are each seat's own. Seat 1 publishes
// its right hip holster far off and asks for the magnetic return; seat 2 sees neither (its own zones, its own presses),
// seat 1 sees both. Synchronous: a frame's publish and the pending bits, polled at once (heldpose polls the rest).
void holsterSeatsCheck()
{
    const glm::vec3 far{12345.f, -6789.f, 4321.f};
    const glm::vec3 x{1.f, 0.f, 0.f}, y{0.f, 1.f, 0.f}, z{0.f, 0.f, 1.f};
    glm::vec3       seen1{0.f}, seen2{0.f};
    bool            drawn1 = false, drawn2 = false;
    int             bits1 = 0, bits2 = 0;
    {
        const Scope in(at(0));
        (void)magholster::poll();
        zones::publish(0, far, x, y, z, far, true);
        Cmd_ExecuteString("vr_magholster_return", src_command);
    }
    {
        const Scope in(at(1));
        drawn2 = zones::drawnAt(0, seen2);
        bits2  = magholster::poll();
    }
    {
        const Scope in(at(0));
        drawn1 = zones::drawnAt(0, seen1);
        bits1  = magholster::poll();
    }
    const bool mine   = drawn1 && glm::distance(seen1, far) < 1.f;
    const bool theirs = drawn2 && glm::distance(seen2, far) < 1.f;
    check(mine && !theirs && (bits1 & 4) != 0 && (bits2 & 4) == 0,
          va("holster seats: seat 1's published hip holster %s to seat 1, %s to seat 2; seat 1's magnetic return "
             "polled by seat 1 %s, by seat 2 %s",
             mine ? "seen" : "NOT seen",
             theirs ? "SEEN" : "not seen",
             (bits1 & 4) ? "yes" : "NO",
             (bits2 & 4) ? "YES" : "no"));
}

void stageFrame()
{
    ToolsyncTest& t     = toolsyncTest;
    float         worst = 0.f;
    glm::vec3     c{0.f};
    switch (t.stage)
    {
        case 0: // the map up, seat 1 signed on; seat 2 joins on a mock pad
            if (!sv.active || !signedOn(0) || t.frames < 36)
            {
                return;
            }
            IN_MockPad(0, true);
            Cbuf_AddText("seat_join 0\n");
            next(1);
            return;
        case 1:
            if (!signedOn(1) || !playerOf(1) || t.frames < 36)
            {
                return;
            }
            Cbuf_AddText(
                "seat 1 god; seat 1 notarget; seat 2 god; seat 2 notarget; seat 1 impulse 169; seat 2 impulse 169\n");
            next(2);
            return;
        case 2: // both hold the toolgun: seat 1 on Spawn, seat 2 on the Physgun, at once
            if (!holdsToolgun(0) || !holdsToolgun(1) || t.frames < 36)
            {
                return;
            }
            seatDo(0, spawnTool, false, glm::vec3{0.f}, -1);
            seatDo(1, physgunTool, false, glm::vec3{0.f}, -1);
            check(seatTool(0) == spawnTool && seatTool(1) == physgunTool,
                  "seat 1 on Spawn and seat 2 on the Physgun at once");
            seatDo(1, spawnTool, false, glm::vec3{0.f}, -1);
            seatDo(0, physgunTool, false, glm::vec3{0.f}, -1);
            check(seatTool(0) == physgunTool && seatTool(1) == spawnTool, "swapped: seat 1 on the Physgun, seat 2 on Spawn");
            {
                // Seat 2's beam to the floor 96 units ahead of it (aimed under it: the beam meets the floor first).
                const progs::ServerVm vm;
                edict_t* const        p   = playerOf(1);
                const float           yaw = p->v.angles[1] * (3.14159265f / 180.f);
                t.ahead                   = glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]} +
                                            glm::vec3{za::cos(yaw) * 96.f, za::sin(yaw) * 96.f, -64.f};
            }
            Cbuf_AddText("seat 2 vr_toolgun_select Wooden Crate\n");
            seatDo(1, spawnTool, true, t.ahead, -1);
            next(3);
            return;
        case 3: // seat 2 fires
            if (t.frames < 10)
            {
                return;
            }
            t.served = toolact::served(toolact::Op::Spawn);
            seatDo(1, spawnTool, true, t.ahead, 1);
            next(4);
            return;
        case 4:
            if (t.frames == 2)
            {
                seatDo(1, spawnTool, true, t.ahead, 0);
            }
            t.crate = t.frames > 2 ? findCrate() : 0; // (its trigger let go first)
            if (!t.crate)
            {
                return;
            }
            check(toolact::served(toolact::Op::Spawn) > t.served,
                  va("seat 2 spawned a crate (entity %d), its Spawn action served", t.crate));
            next(5);
            return;
        case 5: // both views have it where the server has it
            if (!bothSee(worst))
            {
                return;
            }
            if (serverCrate(c))
            {
                t.floorZ = c.z;
                t.topZ   = c.z;
            }
            check(true, va("both seats see the crate where the server has it (within %.1f units)", worst));
            if (t.leaveRound)
            {
                seatDo(1, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, -1);
                next(30);
                return;
            }
            grabCheck();
            holsterSeatsCheck();
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, -1);
            next(6);
            return;
        case 6: // seat 1 takes it with the physgun
            if (t.frames < 10)
            {
                return;
            }
            t.served = toolact::served(toolact::Op::DragStart);
            (void)serverCrate(c);
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, 1);
            next(7);
            return;
        case 7:
            if (t.frames < 3)
            {
                return;
            }
            {
                const Scope in(at(0));
                if (toolgun::physgunHeld() != t.crate)
                {
                    return;
                }
            }
            check(toolact::served(toolact::Op::DragStart) > t.served, "seat 1's physgun holds the crate (DragStart served)");
            (void)serverCrate(c);
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 72.f}, -1); // (the beam turned up: it rises)
            next(8);
            return;
        case 8:
            if (serverCrate(c))
            {
                t.topZ = za::max(t.topZ, c.z);
            }
            if (t.topZ < t.floorZ + lifted || t.frames < settleFrames || !bothSee(worst))
            {
                return;
            }
            check(true,
                  va("lifted %.0f units on the server; both views with it (within %.1f units)", t.topZ - t.floorZ, worst));
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 72.f}, 0); // (let go)
            next(9);
            return;
        case 9: // it falls back down, both views with it
            if (!serverCrate(c) || c.z > t.floorZ + 4.f || t.frames < settleFrames || !bothSee(worst))
            {
                return;
            }
            {
                const Scope in(at(0));
                check(toolgun::physgunHeld() == 0, "seat 1 let go of it");
            }
            check(true,
                  va("it fell back down (z %.1f, spawned at %.1f); both views with it (within %.1f units)", c.z, t.floorZ, worst));
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, -1);
            next(20);
            return;
        case 20: // sysaudit: seat 1 takes it again and lifts it, then puts the toolgun away while holding it
            if (t.frames < 10)
            {
                return;
            }
            (void)serverCrate(c);
            t.topZ = t.floorZ;
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, 1);
            next(21);
            return;
        case 21:
        {
            const Scope in(at(0));
            if (t.frames < 3 || toolgun::physgunHeld() != t.crate)
            {
                return;
            }
        }
            (void)serverCrate(c);
            seatDo(0, physgunTool, true, c + glm::vec3{0.f, 0.f, 72.f}, -1);
            next(22);
            return;
        case 22:
            if (serverCrate(c))
            {
                t.topZ = za::max(t.topZ, c.z);
            }
            if (t.topZ < t.floorZ + lifted || t.frames < settleFrames)
            {
                return;
            }
            t.served = toolact::served(toolact::Op::DragEnd);
            {
                // Put away mid-hold, the trigger still held: the server's weapon changes first (as any switch: the
                // seat's view learns it from the next stats), so its DragEnd comes from a player without the toolgun.
                const progs::ServerVm vm;
                playerOf(0)->v.weapon = 0.f; // (WID_FIST)
            }
            next(23);
            return;
        case 23: // the server let go of it: it falls back down (before: refused, "the player holds no toolgun", pinned)
            if (holdsToolgun(0) || !serverCrate(c) || c.z > t.floorZ + 4.f || t.frames < settleFrames)
            {
                return;
            }
            check(toolact::served(toolact::Op::DragEnd) > t.served,
                  va("toolgun put away mid-hold: its DragEnd served, the crate fell back down (z %.1f)", c.z));
            {
                const progs::ServerVm vm;
                check(!box3d::isPinned(t.crate), "the crate is not left pinned");
            }
            seatDo(0, physgunTool, false, glm::vec3{0.f}, 0);
            seatDo(1, removeTool, true, c + glm::vec3{0.f, 0.f, 8.f}, -1);
            next(10);
            return;
        case 10: // seat 2 removes it
            if (t.frames < 10)
            {
                return;
            }
            check(seatTool(1) == removeTool && seatTool(0) == physgunTool, "seat 2 on Remove, seat 1 still on the Physgun");
            t.served = toolact::served(toolact::Op::Remove);
            (void)serverCrate(c);
            seatDo(1, removeTool, true, c + glm::vec3{0.f, 0.f, 8.f}, 1);
            next(11);
            return;
        case 11:
            if (t.frames == 2)
            {
                (void)serverCrate(c);
                seatDo(1, removeTool, true, c + glm::vec3{0.f, 0.f, 8.f}, 0);
            }
            if (serverCrate(c) || t.frames < 3)
            {
                return;
            }
            check(toolact::served(toolact::Op::Remove) > t.served, "seat 2 removed it (Remove served)");
            next(12);
            return;
        case 12:
            if (!neitherSees())
            {
                return;
            }
            check(true, "gone from both views");
            if (!t.leaveRound)
            {
                // sysaudit2 (leave): seat 2 spawns another, takes it with its physgun and leaves mid-hold
                t.leaveRound = true;
                seatDo(1, spawnTool, true, t.ahead, -1);
                next(3);
                return;
            }
            finish();
            return;
        case 30: // seat 2 takes the second crate with its physgun
            if (t.frames < 10)
            {
                return;
            }
            t.served = toolact::served(toolact::Op::DragStart);
            (void)serverCrate(c);
            seatDo(1, physgunTool, true, c + glm::vec3{0.f, 0.f, 8.f}, 1);
            next(31);
            return;
        case 31:
            if (t.frames < 3 || toolact::served(toolact::Op::DragStart) <= t.served)
            {
                return;
            }
            (void)serverCrate(c);
            t.topZ = t.floorZ;
            seatDo(1, physgunTool, true, c + glm::vec3{0.f, 0.f, 72.f}, -1);
            next(32);
            return;
        case 32:
            if (serverCrate(c))
            {
                t.topZ = za::max(t.topZ, c.z);
            }
            if (t.topZ < t.floorZ + lifted || t.frames < settleFrames)
            {
                return;
            }
            Cbuf_AddText("seat_leave 2\n"); // (its trigger still held, the crate up on its beam)
            next(33);
            return;
        case 33: // the server let go of it with his leaving: it falls back down (before: pinned in the air for good)
            if (plays(1) || !serverCrate(c) || c.z > t.floorZ + 4.f || t.frames < settleFrames)
            {
                return;
            }
            {
                const progs::ServerVm vm;
                check(!box3d::isPinned(t.crate),
                      va("seat 2 left holding a crate up with its physgun: the crate fell back down (z %.1f), not left "
                         "pinned",
                         c.z));
            }
            finish();
            return;
        default:
            return;
    }
}

void toolsyncSplit_f()
{
    toolsyncTest    = ToolsyncTest{};
    toolsyncTest.on = true;
    Con_Printf("toolsync_split_test: started (it runs once the map is up)\n");
}
} // namespace

void toolsyncTestFrame()
{
    ToolsyncTest& t = toolsyncTest;
    if (!t.on)
    {
        return;
    }
    if (++t.frames > giveUpFrames)
    {
        glm::vec3  c{0.f};
        const bool there = serverCrate(c);
        check(false,
              va("timed out (stage %d, crate %d %s at z %.1f, floor %.1f; seat 2 %s)",
                 t.stage,
                 t.crate,
                 there ? "there" : "gone",
                 c.z,
                 t.floorZ,
                 plays(1) ? "plays" : "left"));
        finish();
        return;
    }
    stageFrame();
}

void registerToolsyncCommands()
{
    Cmd_AddCommand("vr_toolsync_split_test", toolsyncSplit_f); // toolsync2: the toolgun on two splitscreen seats
}

} // namespace qvr::seat
