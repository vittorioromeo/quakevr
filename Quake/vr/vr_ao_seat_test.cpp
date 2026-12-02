// vr_ao_seat_test.cpp -- aoseat (ROUND26.md "aoseat"): each splitscreen seat's dynamic ambient occlusion occluders are
// chosen round its own view (vr_ao.cpp's AoSeat), not round the first seat drawn's.
//
// vr_ao_seat_test [desk] (Misc/quakevr/ao_seat_test.sh): run in a local coop game on e1m1 at skill 2 (maxplayers 4), or
// right before its map command: the test waits for the game. Seat 2 joins (by a mock pad, -flatscreenmode; `desk`: as
// the desk seat beside the headset's seat 1, vr_coop_flatseat 1), both unseen by the monsters (notarget). Seat 2 stands
// before the start's grunt (616 72, skill 2's), seat 1 far away in the north (-272 2928: beyond the occluders' 2048
// units of it). Then, for each seat:
// - its occluders were chosen this frame or the last, round its own view (their eye its own, within an eye's offset);
// - each occluder's model is one of its own client's visible entities (not another seat's tables);
// - its own body's shapes (its group) stand round its own player, never round a grunt (an armour's plates were posed
//   as a body: aoseat (b)); no armour entity is an occluder, and armour is drawn in its wearer's group;
// - seat 2's occluders take in the grunt, seat 1's don't.
// Then seat 2 leaves and (not desk) seat 1 stands on seat 2's spot, looking the same way: its occluders (the world's:
// not its own body's, no player's) are the ones seat 2 had there, the same view in single player.
// Each step waits on its condition (every seat in play drawn so many times); a give-up after stepFrames frames fails.
// Verdict "ao_seat_test: N passed, M failed".

#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "input.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "gl_model.h"
#include "host.h"
#include "strl_fn.h"
#include "vr_agarmor.hpp"
#include "vr_ao.hpp"
#include "vr_api_render.h"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr::ao
{

namespace
{

constexpr int   stepFrames  = 72 * 40; // a step's give-up (fixed frames: 40 s of game time)
constexpr int   drawsWanted = 12;      // each seat's draws after a move before its occluders are read
constexpr int   maxRead     = 64;
constexpr float eyeSlack    = 8.f; // the view's eye against the occluders' (the other eye, the frame's step)
// e1m1 (skill 2): the grunt at the start, seat 2's spot facing it, seat 1's far in the north (a deathmatch start).
constexpr float       gruntAt[2] = {616.f, 72.f};
constexpr const char* nearSpot   = "480 48 40 0 0 0";
constexpr const char* farSpot    = "-272 2928 -40 0 0 0";

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    WaitLeft,
    Single,
};

// An occluder's model and where its entity stands (rounded): the world's occluders a view chose, compared across runs.
struct Key
{
    char name[64];
    int  x, y, z;
};

// seat-shared: vr_ao_seat_test's own state machine
struct AoSeatTest
{
    testkit::Tally  tally;
    Step            step                    = Step::Off;
    bool            desk                    = false;
    int             frames                  = 0;
    int             phase                   = 0;
    int             drawnAt[seat::maxSeats] = {};
    za::Vector<Key> seen; // seat 2's world occluders on its spot
} test;

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, "ao_seat_test", what))
    {
        Con_Printf("ao_seat_test: PASS %s\n", what);
    }
    return ok;
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    test.phase  = 0;
    for (int i = 0; i < seat::maxSeats; i++)
    {
        test.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
    }
}

[[nodiscard]] bool drawn(const int n)
{
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (seat::plays(s) && V_SeatViewOf(s)->drawnframes - test.drawnAt[s] < n)
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] bool isPlayer(const entity_t* e)
{
    return e->model && ZA_STRCMP(e->model->name, "progs/player.mdl") == 0;
}

[[nodiscard]] float flatDistance(const float* a, const float* b)
{
    return glm::length(glm::vec2{a[0] - b[0], a[1] - b[1]});
}

// The world's occluders of seat s as keys (sorted): not its own body's shapes, no player's model.
void worldKeys(const ao::SeatOccluder* occ, const int n, za::Vector<Key>& out)
{
    out.clear();
    for (int i = 0; i < n; i++)
    {
        const entity_t* e = occ[i].owner;
        if (!e || occ[i].group == ao::playerGroup || isPlayer(e))
        {
            continue;
        }
        Key k{};
        q_strlcpy(k.name, e->model ? e->model->name : "?", sizeof(k.name));
        k.x = static_cast<int>(za::floor(e->origin[0] / 8.f + 0.5f));
        k.y = static_cast<int>(za::floor(e->origin[1] / 8.f + 0.5f));
        k.z = static_cast<int>(za::floor(e->origin[2] / 8.f + 0.5f));
        out.pushBack(k);
    }
    za::quickSort(out.begin(),
                  out.end(),
                  [](const Key& a, const Key& b)
    {
        const int c = ZA_STRCMP(a.name, b.name);
        return c != 0 ? c < 0 : (a.x != b.x ? a.x < b.x : (a.y != b.y ? a.y < b.y : a.z < b.z));
    });
}

// Seat s's occluders against its own view, entities and body; `grunt`: whether they must take in the grunt (1), must
// not (0). Its world keys into `keys`.
void checkSeat(const int s, const int grunt, za::Vector<Key>* keys)
{
    ao::SeatOccluder  occ[maxRead];
    float             eye[3];
    int               frame = -1;
    const int         n     = ao::seatOccluders(s, occ, maxRead, eye, frame);
    const seat::Scope in(seat::at(s));
    const entity_t*   player = &cl_entities[cl.viewentity];
    Con_Printf("ao_seat_test: seat %d: %d occluders chosen in frame %d (now %d) round %.0f %.0f %.0f, its view at %.0f %.0f %.0f\n",
               s + 1,
               n,
               frame,
               host_framecount,
               static_cast<double>(eye[0]),
               static_cast<double>(eye[1]),
               static_cast<double>(eye[2]),
               static_cast<double>(r_refdef.vieworg[0]),
               static_cast<double>(r_refdef.vieworg[1]),
               static_cast<double>(r_refdef.vieworg[2]));
    check(frame >= host_framecount - 2,
          va("seat %d's occluders were chosen lately (frame %d, now %d)", s + 1, frame, host_framecount));
    const float off = glm::length(
        glm::vec3{eye[0] - r_refdef.vieworg[0], eye[1] - r_refdef.vieworg[1], eye[2] - r_refdef.vieworg[2]});
    check(off <= eyeSlack,
          va("seat %d's occluders were chosen round its own view (%.1f units from it)", s + 1, static_cast<double>(off)));
    check(n > 0, va("seat %d has occluders (%d)", s + 1, n));
    int foreign = 0, bodyAway = 0, armour = 0, nearGrunt = 0, body = 0;
    for (int i = 0; i < n && i < maxRead; i++)
    {
        const entity_t* e   = occ[i].owner;
        bool            own = false;
        for (int v = 0; v < cl_numvisedicts && !own; v++)
        {
            own = cl_visedicts[v] == e;
        }
        foreign += own ? 0 : 1;
        if (!e)
        {
            continue;
        }
        armour += agarmor::sourceOf(e) ? 1 : 0;
        if (occ[i].group == ao::playerGroup)
        {
            body++;
            bodyAway += flatDistance(e->origin, player->origin) > 64.f ? 1 : 0;
        }
        else if (!isPlayer(e) && flatDistance(e->origin, gruntAt) < 48.f)
        {
            nearGrunt++;
        }
    }
    check(foreign == 0, va("seat %d's occluders are its own client's visible entities (%d not)", s + 1, foreign));
    check(bodyAway == 0,
          va("seat %d's own body's shapes (%d) stand round its own player (%d away)", s + 1, body, bodyAway));
    check(armour == 0, va("seat %d: no armour is an occluder (%d)", s + 1, armour));
    if (grunt >= 0)
    {
        check((nearGrunt > 0) == (grunt == 1),
              va("seat %d's occluders %s the grunt it %s (%d at it)",
                 s + 1,
                 grunt ? "take in" : "leave out",
                 grunt ? "faces" : "is far from",
                 nearGrunt));
    }
    // An armour on a visible grunt: drawn in its wearer's group (its wearer's occluder never darkens it).
    int armours = 0, wrongGroup = 0;
    for (int v = 0; v < cl_numvisedicts; v++)
    {
        const entity_t* e = cl_visedicts[v];
        if (const entity_t* wearer = e ? agarmor::sourceOf(e) : nullptr)
        {
            armours++;
            float a[4], w[4];
            VR_AliasAO(e, a);
            VR_AliasAO(wearer, w);
            wrongGroup += a[0] != w[0] ? 1 : 0;
        }
    }
    Con_Printf("ao_seat_test: seat %d sees %d armour entities\n", s + 1, armours);
    check(wrongGroup == 0,
          va("seat %d: armour is drawn in its wearer's occlusion group (%d of %d not)", s + 1, wrongGroup, armours));
    if (keys)
    {
        worldKeys(occ, za::min(n, maxRead), *keys);
    }
}

void finish()
{
    if (test.desk)
    {
        Cvar_Set("vr_coop_flatseat", "0");
    }
    for (int s = seat::maxSeats - 1; s >= 1; s--)
    {
        if (seat::plays(s))
        {
            seat::leaveSeat(s);
        }
        IN_MockPad(s - 1, false);
    }
    go(Step::WaitLeft);
}

void testFrame()
{
    AoSeatTest& t = test;
    t.frames++;
    if (t.frames > stepFrames)
    {
        check(false, va("timed out (step %d, phase %d)", static_cast<int>(t.step), t.phase));
        t.step = Step::Off;
        t.tally.verdict("ao_seat_test");
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(sv.active && svs.maxclients >= 2 && signedOn(0) && !cls.demoplayback))
            {
                return;
            }
            if (t.desk)
            {
                Cvar_Set("vr_coop_flatseat", "1");
            }
            else
            {
                IN_MockPad(0, true);
                check(seat::joinPad(0) == 1, "seat 2 joins by a pad");
            }
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            if (!signedOn(1) || !seat::plays(1))
            {
                return;
            }
            Cbuf_AddText("seat 1 notarget\nseat 2 notarget\n");
            Cbuf_AddText(va("seat 1 setpos %s\nseat 2 setpos %s\n", farSpot, nearSpot));
            go(Step::Placed);
            return;
        case Step::Placed:
            if (!drawn(drawsWanted))
            {
                return;
            }
            checkSeat(0, 0, nullptr);
            checkSeat(1, 1, &t.seen);
            Con_Printf("ao_seat_test: seat 2 saw %d world occluders on its spot\n", static_cast<int>(t.seen.size()));
            Cbuf_AddText("vr_ao_hash\n");
            finish();
            return;
        case Step::WaitLeft:
            if (seat::inPlay() > 1)
            {
                return;
            }
            check(true, "seat 2 left: one seat plays");
            if (t.desk)
            {
                t.step = Step::Off;
                t.tally.verdict("ao_seat_test");
                return;
            }
            Cbuf_AddText(va("seat 1 setpos %s\n", nearSpot));
            go(Step::Single);
            return;
        case Step::Single:
        {
            if (!drawn(drawsWanted))
            {
                return;
            }
            za::Vector<Key> single;
            checkSeat(0, 1, &single);
            bool same = single.size() == t.seen.size();
            for (za::SizeT i = 0; same && i < single.size(); i++)
            {
                const Key &a = single[i], &b = t.seen[i];
                same = ZA_STRCMP(a.name, b.name) == 0 && a.x == b.x && a.y == b.y && a.z == b.z;
            }
            for (za::SizeT i = 0; !same && i < za::max(single.size(), t.seen.size()); i++)
            {
                const Key* a = i < single.size() ? &single[i] : nullptr;
                const Key* b = i < t.seen.size() ? &t.seen[i] : nullptr;
                Con_Printf("ao_seat_test:   single %s %d %d %d | seat 2 %s %d %d %d\n",
                           a ? a->name : "-",
                           a ? a->x : 0,
                           a ? a->y : 0,
                           a ? a->z : 0,
                           b ? b->name : "-",
                           b ? b->x : 0,
                           b ? b->y : 0,
                           b ? b->z : 0);
            }
            check(same,
                  va("seat 1 alone on seat 2's spot chooses seat 2's world occluders (%d, seat 2 had %d)",
                     static_cast<int>(single.size()),
                     static_cast<int>(t.seen.size())));
            Cbuf_AddText("vr_ao_hash\n");
            t.step = Step::Off;
            t.tally.verdict("ao_seat_test");
            return;
        }
    }
}

void seatTest_f()
{
    test      = AoSeatTest{};
    test.desk = Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "desk") == 0;
    go(Step::WaitGame);
    Con_Printf("ao_seat_test: started%s\n", test.desk ? " (the desk seat)" : "");
}

} // namespace

void registerSeatTest()
{
    Cmd_AddCommand("vr_ao_seat_test", seatTest_f);
}

void seatTestFrame()
{
    if (test.step != Step::Off)
    {
        testFrame();
    }
}

} // namespace qvr::ao
