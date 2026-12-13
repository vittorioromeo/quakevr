// vr_seatmaps_test.cpp -- splitcrash (docs/vr-port/ROUND28.md): the level changed every way there is with 1-4 local
// seats in the game and the world carved (the crash of 2026-12-12: `changelevel` in two-seat splitscreen, both having
// drilled: the other seat's client state reset read the world just freed).
//
// vr_seat_maps_test <seats 1-4> [desk]: run right before `map e1m1` in a local coop game (maxplayers 4); seats 2-4 join
// by mock pads (desk: seat 2 is the flat seat beside the headset, vr_coop_flatseat). Before each change every seat
// bores a hole in a wall it sees (the drill's carve); then
//   changelevel to another map; changelevel with the last crater still being made; changelevel with the water's mesh
//   being made on the pool (watercrash: its job held asleep past the change, so the map is freed under it unless the
//   change waits for it); map (the same one); restart, typed by the last seat; a save (the coop autosave's name: the
//   one splitscreen keeps) and its load; disconnect, some frames in the menu, map; a demo played and stopped, map; the
//   game folders mounted again (a campaign switch's way), map;
// and after it: every seat signed on in the map asked for, its player in a slot and alive, nothing carved
// (a loaded game: as many boxes as it was saved with), no seat's client on another world than the server's in any
// frame. Verdict "seat_maps_test: N passed, M failed", then it quits the game with the seats in and the world carved.
// Misc/quakevr/seat_maps_test.sh runs it with every freed block unreadable (QVR_MEMGUARD): a read of the old world by
// any reset is a crash there, not a matter of luck.
//
// vr_seat_maps_test <seats 1-4> [desk] water <n>: (watercrash) n level changes, nothing carved, each made as the
// water's mesh was posted to the pool the frame before, its job asleep 0-28 ms first (4 ms more each time: the map
// freed at every point of the build, or after it).

#include "vr_api_fs.h"
#include "q_types.h"
#include "vr_seat.hpp"

#include "common.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_blastcarve.hpp"
#include "vr_geomod.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_water.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>

extern "C" void IN_MockPad(int k, qboolean on);

namespace qvr::seat
{
namespace
{

constexpr const char* testName     = "seat_maps_test";
constexpr int         giveUpFrames = 2880; // a stage's give-up (40 s of game time): a FAIL "timed out"
constexpr int         settleFrames = 36;   // frames every seat plays a map before the next carve
constexpr int         betweenMaps  = 36;   // frames in the menu, or of the demo, before the next map
constexpr double      boreRadius   = 12.0;
constexpr int         waterHoldMs  = 300; // the water's mesh's job asleep this long: past the level change

enum class Way
{
    Changelevel,
    ChangelevelBusy,  // the last crater under way
    ChangelevelWater, // the water's mesh being made on the pool (watercrash)
    MapSame,
    Restart,
    SaveLoad,
    Disconnect,
    Demo,
    Remount,
    Count
};

struct WayInfo
{
    const char* name;
    const char* command;
    const char* map;  // where the seats are then
    const char* then; // the command once out of the game (null: the first one loads the map)
};
constexpr WayInfo ways[] = {
    {"changelevel", "changelevel vrstart\n", "vrstart", nullptr},
    {"changelevel, a crater under way", "changelevel e1m1\n", "e1m1", nullptr},
    {"changelevel, the water's mesh being made", "changelevel e1m1\n", "e1m1", nullptr},
    {"map", "map e1m1\n", "e1m1", nullptr},
    {"restart", "restart\n", "e1m1", nullptr},
    {"save and load", "save autosave/coop~seatmaps; load autosave/coop~seatmaps\n", "e1m1", nullptr},
    {"disconnect", "disconnect\n", "e1m1", "map e1m1\n"},
    {"a demo", "playdemo demo1\n", "e1m1", "stopdemo; map e1m1\n"},
    {"the game folders mounted again", "vr_seat_maps_test remount\n", "e1m1", "map e1m1\n"},
};
static_assert(sizeof(ways) / sizeof(ways[0]) == static_cast<int>(Way::Count));

enum class Stage
{
    Off,
    Play,   // the seats in (joining the first time), then settled: the last change judged
    Carve,  // each seat's hole, one after another
    Between // out of the game: the menu or the demo
};

struct MapsTest
{
    testkit::Tally tally;
    Stage          stage       = Stage::Off;
    int            seats       = 2;
    bool           desk        = false;
    int            frames      = 0;
    int            settled     = 0; // frames with every seat signed on
    int            joined      = 1; // seats whose join was asked
    int            way         = -1;
    int            carver      = 0;
    bool           boring      = false; // the carver's hole asked
    int            boxes       = 0;     // the carve's boxes before the change
    int            staleWays   = 0;     // frames a seat's client had another world than the server's
    int            staleSeat   = -1;
    int            waterLoads  = 0;     // `water <n>`: that many changes as the water's mesh is made, nothing else
    int            waterDone   = 0;     // ... of them made
    int            waterJoined = 0;     // water::floodBuildsJoined() before the change
    int            waterMet    = 0;     // `water <n>`: builds still on the pool as their map went
    bool           waterAsked  = false; // a build asked for (waterBuilding)
} mapsTest;                             // seat-shared: a test's own state

bool check(const bool ok, const char* what)
{
    if (mapsTest.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void finish()
{
    mapsTest.stage = Stage::Off;
    mapsTest.tally.verdict(testName);
    Cbuf_AddText("quit\n"); // (the seats in, the world carved: the last way out of a map)
}

void go(const Stage s)
{
    mapsTest.stage   = s;
    mapsTest.frames  = 0;
    mapsTest.settled = 0;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] bool allSignedOn()
{
    for (int s = 0; s < mapsTest.seats; s++)
    {
        if (!signedOn(s))
        {
            return false;
        }
    }
    return sv.active;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    const int slot = serverSlot(s);
    return slot >= 0 && slot < svs.maxclients && svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
}

// Seat `s` bores into the first wall round it that takes a hole.
[[nodiscard]] bool boreBy(const int s)
{
    const progs::ServerVm vm;
    edict_t*              p = playerOf(s);
    if (!p)
    {
        return false;
    }
    const glm::vec3 eye{p->v.origin[0], p->v.origin[1], p->v.origin[2] + 22.f};
    constexpr int   turns = 16;
    for (int k = 0; k < turns; k++)
    {
        const float     yaw = glm::radians(360.f * static_cast<float>(k) / turns + 90.f * static_cast<float>(s));
        const glm::vec3 dir{glm::cos(yaw), glm::sin(yaw), 0.f};
        const trace_t   tr = worldtrace::serverLine(eye, eye + dir * 2048.f, p);
        if (tr.fraction >= 1.f || tr.startsolid)
        {
            continue;
        }
        const glm::dvec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const glm::dvec3 normal{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        if (blastcarve::bore(at, normal, boreRadius) == blastcarve::Outcome::Queued)
        {
            return true;
        }
    }
    return false;
}

// The change that was made, judged with every seat playing again.
void judge()
{
    const MapsTest& t = mapsTest;
    if (t.way < 0)
    {
        check(inPlay() == t.seats, va("%d seats in play", t.seats));
        return;
    }
    const WayInfo& w    = ways[t.way];
    int            live = 0;
    // (alive on the hub too, which has one start and no coop ones: spawnspread, ROUND28.md)
    for (int s = 0; s < t.seats; s++)
    {
        const edict_t* p  = playerOf(s);
        const bool     ok = p && p->v.health > 0.f;
        live += ok ? 1 : 0;
        if (!ok)
        {
            Con_Printf("%s: seat %d: slot %d, health %.0f, deadflag %.0f, at %.0f %.0f %.0f\n",
                       testName,
                       s + 1,
                       serverSlot(s),
                       p ? p->v.health : -1.f,
                       p ? p->v.deadflag : -1.f,
                       p ? p->v.origin[0] : 0.f,
                       p ? p->v.origin[1] : 0.f,
                       p ? p->v.origin[2] : 0.f);
        }
    }
    check(!ZA_STRCMP(sv.name, w.map) && live == t.seats,
          va("%d seats, %s: %d of them play %s (in %s)", t.seats, w.name, live, w.map, sv.name));
    if (static_cast<Way>(t.way) == Way::ChangelevelWater)
    {
        const int joined = water::floodBuildsJoined() - t.waterJoined;
        if (t.waterLoads > 0)
        {
            mapsTest.waterMet += joined;
        }
        else
        {
            check(joined == 1,
                  va("%d seats, %s: its build waited for before its map went (%d waited for)", t.seats, w.name, joined));
        }
    }
    const int want = static_cast<Way>(t.way) == Way::SaveLoad ? t.boxes : 0;
    check(geomod::boxCount() == want,
          va("%d seats, %s: %d carved boxes of %d before (wanted %d)", t.seats, w.name, geomod::boxCount(), t.boxes, want));
    check(t.staleWays == 0,
          va("%d seats, %s: no seat's client on another world than the server's (%d frames, seat %d)",
             t.seats,
             w.name,
             t.staleWays,
             t.staleSeat + 1));
}

void change()
{
    MapsTest& t = mapsTest;
    t.way++;
    const WayInfo& w = ways[t.way];
    t.boxes          = geomod::boxCount();
    t.staleWays      = 0;
    t.staleSeat      = -1;
    t.waterJoined    = water::floodBuildsJoined();
    if (t.waterLoads == 0)
    {
        check(t.boxes > 0, va("%d seats, before %s: the world carved (%d boxes)", t.seats, w.name, t.boxes));
    }
    Con_Printf("%s: %s\n", testName, w.name);
    if (static_cast<Way>(t.way) == Way::Restart)
    {
        Cbuf_AddText(va("seat %d %s", t.seats, w.command)); // (the last seat current while the memory is cleared)
    }
    else
    {
        Cbuf_AddText(w.command);
    }
    go(w.then ? Stage::Between : Stage::Play);
}

void playStage()
{
    MapsTest& t = mapsTest;
    if (t.way < 0 && t.joined < t.seats && sv.active && signedOn(t.joined - 1))
    {
        if (t.desk)
        {
            Cvar_SetQuick(&vr_coop_flatseat, "1");
        }
        else
        {
            IN_MockPad(t.joined - 1, true);
            Cbuf_AddText(va("seat_join %d\n", t.joined - 1));
        }
        t.joined++;
        return;
    }
    // (frame 3: the command has run; a load puts the carve back in its own frame)
    t.settled = t.frames >= 3 && t.joined == t.seats && allSignedOn() ? t.settled + 1 : 0;
    if (t.settled < settleFrames)
    {
        return;
    }
    judge();
    if (t.way >= 0)
    {
        t.staleWays = 0;
    }
    for (int s = 0; s < t.seats; s++)
    {
        edict_t* p = playerOf(s);
        if (p)
        {
            p->v.flags = static_cast<float>(static_cast<int>(p->v.flags) | FL_NOTARGET | FL_GODMODE);
        }
    }
    t.carver = 0;
    t.boring = false;
    go(Stage::Carve);
}

// Whether the build of the water's mesh this asked for (its job asleep `holdMs` first) was posted by the last scene (a
// crater's own build is let finish first), and with `busy` is still on the pool (else asked again).
[[nodiscard]] bool waterBuilding(const int holdMs, const bool busy)
{
    MapsTest& t = mapsTest;
    if (t.waterAsked && !water::floodBuildAsked())
    {
        t.waterAsked = false;
        if (!busy || water::floodBuildBusy())
        {
            return true;
        }
    }
    if (!t.waterAsked)
    {
        water::testForceFloodBuild(holdMs);
        t.waterAsked = true;
    }
    return false;
}

// `water <n>`: the next change as the water's mesh is made, or the verdict after the last.
void waterStage()
{
    MapsTest& t = mapsTest;
    if (t.waterDone >= t.waterLoads)
    {
        check(true,
              va("%d seats: %d level changes as the water's mesh was made (%d of its builds still on the pool then)",
                 t.seats,
                 t.waterDone,
                 t.waterMet));
        finish();
        return;
    }
    if (!waterBuilding(4 * (t.waterDone % 8), false))
    {
        return;
    }
    t.waterDone++;
    t.way = static_cast<int>(Way::ChangelevelWater) - 1;
    change();
}

void carveStage()
{
    MapsTest& t = mapsTest;
    if (t.waterLoads > 0)
    {
        waterStage();
        return;
    }
    if (!t.boring)
    {
        if (t.carver >= t.seats)
        {
            if (t.way + 1 >= static_cast<int>(Way::Count))
            {
                check(geomod::boxCount() > 0, va("%d seats, before quit: the world carved", t.seats));
                finish();
                return;
            }
            if (static_cast<Way>(t.way + 1) == Way::ChangelevelWater && !waterBuilding(waterHoldMs, true))
            {
                return;
            }
            change();
            return;
        }
        if (!check(boreBy(t.carver), va("seat %d bores a hole (in %s)", t.carver + 1, sv.name)))
        {
            finish();
            return;
        }
        t.boring = true;
        return;
    }
    const bool last = t.carver == t.seats - 1;
    const bool busy = static_cast<Way>(t.way + 1) == Way::ChangelevelBusy && last && geomod::boxCount() > 0;
    if (busy && blastcarve::pendingStep() > 0)
    {
        check(true, va("%d seats: seat %d's crater under way (step %d)", t.seats, t.carver + 1, blastcarve::pendingStep()));
        change();
        return;
    }
    if (blastcarve::pending() > 0 || geomod::staging())
    {
        return;
    }
    t.boring = false;
    t.carver++;
}

void betweenStage()
{
    MapsTest&  t    = mapsTest;
    const bool demo = static_cast<Way>(t.way) == Way::Demo;
    if (sv.active || (demo && (!cls.demoplayback || !cl.worldmodel)))
    {
        return;
    }
    if (++t.settled < betweenMaps)
    {
        return;
    }
    Cbuf_AddText(ways[t.way].then);
    go(Stage::Play);
}

// The game folders mounted again, as a campaign switch does: the models reset, no seat's client left on one.
void remount()
{
    VR_ReloadVRGameKeepCampaign();
    int left = 0;
    for (int s = 0; s < maxSeats; s++)
    {
        const clientseat_t* n = CL_SeatNetIfMade(s);
        left += n && n->cstate.worldmodel ? 1 : 0;
    }
    check(left == 0, va("the models reset: no seat's client keeps a world (%d do)", left));
}

void mapsTest_f()
{
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "remount"))
    {
        remount();
        return;
    }
    mapsTest       = MapsTest{};
    mapsTest.seats = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 2, 1, maxSeats);
    mapsTest.desk  = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "desk");
    mapsTest.seats = mapsTest.desk ? 2 : mapsTest.seats;
    if (Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(Cmd_Argc() - 2), "water"))
    {
        mapsTest.waterLoads = za::clamp(Q_atoi(Cmd_Argv(Cmd_Argc() - 1)), 1, 1000);
    }
    go(Stage::Play);
    Con_Printf("%s: %d seats%s started (it runs once the map is up)\n",
               testName,
               mapsTest.seats,
               mapsTest.desk ? " (seat 1 in the headset)" : "");
}

} // namespace

void mapsTestFrame()
{
    MapsTest& t = mapsTest;
    if (t.stage == Stage::Off)
    {
        return;
    }
    if (++t.frames > giveUpFrames)
    {
        check(false,
              va("timed out (stage %d, %s, %d of %d seats asked in, carver %d)",
                 static_cast<int>(t.stage),
                 t.way >= 0 ? ways[t.way].name : "the first map",
                 t.joined,
                 t.seats,
                 t.carver + 1));
        finish();
        return;
    }
    for (int s = 0; s < maxSeats && sv.active; s++)
    {
        const clientseat_t* n = CL_SeatNetIfMade(s);
        if (n && n->cstate.worldmodel && n->cstate.worldmodel != sv.worldmodel)
        {
            t.staleWays++;
            t.staleSeat = s;
        }
    }
    switch (t.stage)
    {
        case Stage::Off:
            return;
        case Stage::Play:
            playStage();
            return;
        case Stage::Carve:
            carveStage();
            return;
        case Stage::Between:
            betweenStage();
            return;
    }
}

void registerMapsCommands()
{
    Cmd_AddCommand("vr_seat_maps_test", mapsTest_f);
}

} // namespace qvr::seat
