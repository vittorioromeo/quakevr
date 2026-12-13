// vr_spawnspread_test.cpp -- spawnspread (docs/vr-port/ROUND28.md): players arriving where another stands. With three
// or four seats `changelevel vrstart` left all but one dead on arrival: the hub has one start and no coop ones, the old
// search for a place beside it ran out after one, and the third player arrived in the first (both telefragged).
//
// vr_spawn_spread_test <seats 1-4> [desk]: run right before `map vrspawntest` in a local coop game (maxplayers 4);
// seats 2-4 join by mock pads, one after another, each onto a start another stands in (desk: seat 2 is the flat seat
// beside the headset, vr_coop_flatseat). Then every seat arrives in one frame, by a changelevel, on the hub, on id's
// start map and e1m1 (coop starts: everyone on one, as ever), on the destruction and tutorial maps and the test hall
// (one start each), and back on vrspawntest (Misc/quakevr/make_vrspawntest_map.py); there its start is moved to the
// two stations and every seat respawned: among a monster, a pit, a pillar, water, a teleporter and a changelevel
// trigger, and in a closet with no place beside its start. After each arrival: every player alive, their boxes apart
// (the closet: all in the start, each free to move through the others), on the floor, stuck in nothing, and on a map
// with one start in sight of it, facing as it does, in no liquid and in no trigger the start is not in. Verdict
// "spawn_spread_test: N passed, M failed", then it quits. Misc/quakevr/spawn_spread_test.sh runs it.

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
#include "world.h"
#include "bspfile.h"
#include "cvars/vr_cvars_misc_c.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

extern "C" void IN_MockPad(int k, qboolean on);

namespace qvr::seat
{
namespace
{

using geom::vec;

constexpr const char* testName     = "spawn_spread_test";
constexpr int         giveUpFrames = 2880;  // a step's give-up (40 s of game time): a FAIL "timed out"
constexpr int         settleFrames = 36;    // frames every seat plays before an arrival is judged (a teledeath: 15)
constexpr float       placeReach   = 210.f; // a place's distance from its start, level (three places of 48, cornerwise)
constexpr float       floorReach   = 20.f;  // ... and its height from the start's (a step's)

struct Step
{
    const char* name;
    const char* map;     // the map the seats play then
    bool        respawn; // not a changelevel: the map's start put at `station`, every seat respawned
    glm::vec3   station; // (vrspawntest's stations: make_vrspawntest_map.py)
    bool        closet;  // no place beside it: everyone in it
};
constexpr const char* firstMap = "vrspawntest";
// clang-format off
constexpr Step steps[] = {
    {"changelevel vrstart",     "vrstart",     false, {},                   false},
    {"changelevel start",       "start",       false, {},                   false},
    {"changelevel e1m1",        "e1m1",        false, {},                   false},
    {"changelevel vrdestruct",  "vrdestruct",  false, {},                   false},
    {"changelevel vrtutorial",  "vrtutorial",  false, {},                   false},
    {"changelevel vrtesthall",  "vrtesthall",  false, {},                   false},
    {"changelevel vrspawntest", "vrspawntest", false, {},                   false},
    {"respawn among hazards",   "vrspawntest", true,  {-256.f, 0.f, 24.f},  false},
    {"respawn in a closet",     "vrspawntest", true,  {256.f, 192.f, 24.f}, true},
};
// clang-format on
constexpr int stepCount = static_cast<int>(sizeof(steps) / sizeof(steps[0]));

struct SpreadTest
{
    testkit::Tally tally;
    bool           on      = false;
    int            seats   = 2;
    bool           desk    = false;
    int            frames  = 0;
    int            settled = 0;  // frames with every seat signed on, on the step's map
    int            joined  = 1;  // seats whose join was asked
    int            step    = -1; // (-1: the seats joining one by one)
} spreadTest;                    // seat-shared: a test's own state

bool check(const bool ok, const char* what)
{
    if (spreadTest.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void finish()
{
    spreadTest.on = false;
    spreadTest.tally.verdict(testName);
    Cbuf_AddText("quit\n");
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] bool allSignedOn()
{
    for (int s = 0; s < spreadTest.seats; s++)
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

// An angle's difference in -180 .. 180.
[[nodiscard]] float turn(float d)
{
    while (d > 180.f)
    {
        d -= 360.f;
    }
    while (d < -180.f)
    {
        d += 360.f;
    }
    return d;
}

struct Box
{
    glm::vec3 lo, hi;
};

[[nodiscard]] bool overlap(const Box& a, const Box& b)
{
    return a.lo.x < b.hi.x && a.hi.x > b.lo.x && a.lo.y < b.hi.y && a.hi.y > b.lo.y && a.lo.z < b.hi.z && a.hi.z > b.lo.z;
}

[[nodiscard]] Box boxOf(const edict_t* p)
{
    return {vec(p->v.origin) + vec(p->v.mins), vec(p->v.origin) + vec(p->v.maxs)};
}

[[nodiscard]] trace_t moved(edict_t* p, const glm::vec3& to, const int type)
{
    vec3_t end = {to.x, to.y, to.z};
    return SV_Move(p->v.origin, p->v.mins, p->v.maxs, end, type, p);
}

// The map's starts: how many, and its only one when it has no coop starts (the place everyone arrives at or beside).
struct Starts
{
    int      count = 0;
    int      coop  = 0;
    edict_t* only  = nullptr;
};

[[nodiscard]] Starts startsOf()
{
    Starts st;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        const char* kind = PR_GetString(ed->v.classname);
        if (!ZA_STRCMP(kind, "info_player_coop"))
        {
            st.coop++;
            st.count++;
        }
        else if (!ZA_STRCMP(kind, "info_player_start"))
        {
            st.count++;
            st.only = ed;
        }
    });
    if (st.coop > 0)
    {
        st.only = nullptr;
    }
    return st;
}

// A player's standing on one of the map's starts (where a start put him: 1 over it, fallen to its floor).
[[nodiscard]] bool onAStart(const edict_t* p)
{
    bool on = false;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        const char* kind = PR_GetString(ed->v.classname);
        if (ZA_STRCMP(kind, "info_player_coop") && ZA_STRCMP(kind, "info_player_start"))
        {
            return;
        }
        const glm::vec3 d = vec(p->v.origin) - vec(ed->v.origin);
        on                = on || (za::abs(d.x) < 2.f && za::abs(d.y) < 2.f && d.z < 2.f && d.z > -64.f);
    });
    return on;
}

// A trigger the player's box is in that the start's box is not.
[[nodiscard]] const char* newTrigger(const edict_t* p, const Box& start)
{
    const char* found = nullptr;
    const Box   mine  = boxOf(p);
    progs::forEachEdict(svs.maxclients + 1,
                        [&](edict_t* ed)
    {
        const Box box{vec(ed->v.absmin), vec(ed->v.absmax)};
        // (not the bots' waypoints: one is dropped where a player stands, after he arrived)
        if (static_cast<int>(ed->v.solid) == SOLID_TRIGGER && overlap(box, mine) && !overlap(box, start) &&
            ZA_STRCMP(PR_GetString(ed->v.classname), "waypoint"))
        {
            found = PR_GetString(ed->v.classname);
        }
    });
    return found;
}

void describe(const int s, const edict_t* p, const char* why)
{
    Con_Printf("%s: seat %d: %s (health %.0f, at %.0f %.0f %.0f, yaw %.0f, in %s)\n",
               testName,
               s + 1,
               why,
               p ? p->v.health : -1.f,
               p ? p->v.origin[0] : 0.f,
               p ? p->v.origin[1] : 0.f,
               p ? p->v.origin[2] : 0.f,
               p ? p->v.angles[1] : 0.f,
               sv.name);
}

// The arrival that was made, judged with every seat playing.
void judge(const char* how, const bool closet, const bool meets)
{
    const progs::ServerVm vm;
    const SpreadTest&     t     = spreadTest;
    const Starts          st    = startsOf();
    int                   alive = 0, apart = 0, stood = 0, placed = 0, onStart = 0, through = 0;
    Box                   startBox{};
    glm::vec3             at{0.f};
    if (st.only)
    {
        at       = vec(st.only->v.origin) + glm::vec3{0.f, 0.f, 1.f};
        startBox = {at + glm::vec3{-17.f, -17.f, -25.f}, at + glm::vec3{17.f, 17.f, 33.f}};
    }
    for (int s = 0; s < t.seats; s++)
    {
        edict_t* p = playerOf(s);
        if (!p || p->v.health <= 0.f)
        {
            describe(s, p, "not alive");
            continue;
        }
        alive++;
        const glm::vec3 org = vec(p->v.origin);
        bool            off = true;
        for (int o = 0; o < t.seats; o++)
        {
            const edict_t* q = playerOf(o);
            if (o != s && q && overlap(boxOf(p), boxOf(q)))
            {
                off = false;
            }
        }
        apart += off ? 1 : 0;
        if (!off && !closet)
        {
            describe(s, p, "in another player");
        }
        const trace_t here  = moved(p, org, MOVE_NORMAL);
        const trace_t under = moved(p, org - glm::vec3{0.f, 0.f, 4.f}, MOVE_NOMONSTERS);
        if (!here.startsolid && !under.startsolid && under.fraction < 1.f && under.plane.normal[2] > 0.7f)
        {
            stood++;
        }
        else
        {
            describe(s, p, here.startsolid ? "stuck" : "not on a floor");
        }
        onStart += onAStart(p) ? 1 : 0;
        if (closet)
        {
            // (all in the start: each moves through the others, the closet's walls 16 away)
            const trace_t out = moved(p, org + glm::vec3{8.f, 0.f, 0.f}, MOVE_NORMAL);
            through += out.fraction == 1.f && !out.startsolid ? 1 : 0;
        }
        if (!st.only)
        {
            continue;
        }
        vec3_t      eyeA   = {at.x, at.y, at.z + 22.f};
        vec3_t      eyeB   = {org.x, org.y, org.z + 22.f};
        vec3_t      none   = {0.f, 0.f, 0.f};
        vec3_t      feet   = {org.x, org.y, org.z - 23.f};
        const bool  sight  = SV_Move(eyeA, none, none, eyeB, MOVE_NOMONSTERS, p).fraction == 1.f;
        const bool  facing = (t.desk && s == 0) || za::abs(turn(p->v.angles[1] - st.only->v.angles[1])) < 1.f;
        const bool  dry   = SV_PointContents(feet) == CONTENTS_EMPTY && SV_PointContents(p->v.origin) == CONTENTS_EMPTY;
        const bool  near  = glm::length(glm::vec3{org.x - at.x, org.y - at.y, 0.f}) < placeReach;
        const bool  level = za::abs(org.z - at.z) < floorReach + 64.f; // (a start hung over its floor: he fell to it)
        const char* trigger = newTrigger(p, startBox);
        if (sight && facing && dry && near && level && !trigger)
        {
            placed++;
        }
        else
        {
            describe(s,
                     p,
                     !sight    ? "out of the start's sight"
                     : !facing ? "not facing as the start"
                     : !dry    ? "in a liquid"
                     : !near   ? "far from the start"
                     : !level  ? "not on the start's floor"
                               : va("in a %s the start is not in", trigger));
        }
    }
    check(alive == t.seats, va("%d seats, %s: %d alive (in %s)", t.seats, how, alive, sv.name));
    if (closet)
    {
        check(onStart == t.seats, va("%d seats, %s: %d of them in the start, no place beside it", t.seats, how, onStart));
        check(through == t.seats, va("%d seats, %s: %d of them free to move through the others", t.seats, how, through));
    }
    else
    {
        check(apart == t.seats, va("%d seats, %s: %d of them apart from the others", t.seats, how, apart));
    }
    check(stood == t.seats, va("%d seats, %s: %d on the floor, stuck in nothing", t.seats, how, stood));
    if (st.only)
    {
        check(placed == t.seats,
              va("%d seats, %s: %d in sight of the only start, facing as it does, dry, in no trigger of their own",
                 t.seats,
                 how,
                 placed));
    }
    else
    {
        const int want = t.seats < st.count ? t.seats : st.count;
        check(onStart == want,
              va("%d seats, %s: %d on a start of the map's %d (wanted %d)", t.seats, how, onStart, st.count, want));
    }
    // two players apart meet as ever: the box of the one in the start, moved at the nearest other, stops at him (not
    // among the hazards: the monster stands between)
    if (st.only && meets && t.seats > 1 && apart == t.seats)
    {
        edict_t* a = nullptr;
        edict_t* b = nullptr;
        for (int s = 0; s < t.seats; s++)
        {
            edict_t* p = playerOf(s);
            a          = p && !a && onAStart(p) ? p : a;
        }
        for (int s = 0; s < t.seats && a; s++)
        {
            edict_t* p = playerOf(s);
            if (p && p != a &&
                (!b ||
                 glm::distance(vec(p->v.origin), vec(a->v.origin)) < glm::distance(vec(b->v.origin), vec(a->v.origin))))
            {
                b = p;
            }
        }
        const bool met = a && b && moved(a, vec(b->v.origin), MOVE_NORMAL).ent == b;
        check(met, va("%d seats, %s: the player in the start, moved at the nearest other, meets him", t.seats, how));
    }
}

// The map's start put at the station, and every seat killed and respawned in this frame, one after another (the
// game's `kill`: a player dead, his body left, then respawn's PutClientInServer).
void respawnAt(const glm::vec3& station)
{
    const progs::ServerVm vm;
    const Starts          st = startsOf();
    const func_t          fn = progs::findFunction("ClientKill");
    if (!check(st.only && fn, "the map's only start and the game's ClientKill found"))
    {
        return;
    }
    st.only->v.origin[0] = station.x;
    st.only->v.origin[1] = station.y;
    st.only->v.origin[2] = station.z;
    for (int s = 0; s < spreadTest.seats; s++)
    {
        if (edict_t* p = playerOf(s))
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(p);
            PR_ExecuteProgram(fn);
        }
    }
}

void spreadTest_f()
{
    spreadTest       = SpreadTest{};
    spreadTest.on    = true;
    spreadTest.seats = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 2, 1, maxSeats);
    spreadTest.desk  = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "desk");
    spreadTest.seats = spreadTest.desk ? 2 : spreadTest.seats;
    Con_Printf("%s: %d seats%s started (it runs once the map is up)\n",
               testName,
               spreadTest.seats,
               spreadTest.desk ? " (seat 1 in the headset)" : "");
}

} // namespace

void spreadTestFrame()
{
    SpreadTest& t = spreadTest;
    if (!t.on)
    {
        return;
    }
    const char* now = t.step < 0 ? "the seats joining" : steps[t.step].name;
    if (++t.frames > giveUpFrames)
    {
        check(false, va("timed out (%s, %d of %d seats asked in, in %s)", now, t.joined, t.seats, sv.name));
        finish();
        return;
    }
    if (t.step < 0 && t.joined < t.seats && sv.active && signedOn(t.joined - 1))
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
    const char* map = t.step >= 0 ? steps[t.step].map : firstMap;
    if (sv.active && t.frames >= 3 && t.step >= 0 && steps[t.step].respawn && ZA_STRCMP(sv.name, map))
    {
        check(false,
              va("%d seats, %s: the map left for %s (a player put in the changelevel trigger)", t.seats, now, sv.name));
        finish();
        return;
    }
    // (frame 3: the step's command has run)
    const bool playing = t.frames >= 3 && t.joined == t.seats && allSignedOn() && !ZA_STRCMP(sv.name, map);
    t.settled          = playing ? t.settled + 1 : 0;
    if (t.settled < settleFrames)
    {
        return;
    }
    judge(t.step < 0 ? "joining one by one" : steps[t.step].name,
          t.step >= 0 && steps[t.step].closet,
          t.step < 0 || !steps[t.step].respawn);
    if (++t.step >= stepCount)
    {
        finish();
        return;
    }
    const Step& next = steps[t.step];
    Con_Printf("%s: %s\n", testName, next.name);
    if (next.respawn)
    {
        respawnAt(next.station);
    }
    else
    {
        Cbuf_AddText(va("changelevel %s\n", next.map));
    }
    t.frames  = 0;
    t.settled = 0;
}

void registerSpreadCommands()
{
    Cmd_AddCommand("vr_spawn_spread_test", spreadTest_f);
}

} // namespace qvr::seat
