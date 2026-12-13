// vr_ao_seat_test.cpp -- aoseat (archive/ROUND26.md "aoseat"): each splitscreen seat's dynamic ambient occlusion
// occluders are chosen round its own view (vr_ao.cpp's AoSeat), not round the first seat drawn's.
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
// Each step waits on its condition (every seat in play standing on the floor, then drawn so many times); a give-up
// after stepFrames frames fails.
// (seatfails, 2026-12-13) The players stand on the map's floor: setpos turns noclip on and leaves a player hanging
// where it put him, and the spots are 16 units over the floor. Since the bodies' feet find the ground under them
// (terrainik, 9caf94c0c4) a hanging player's copy reached down to the real floor, 16 units under his box's: the "stands
// on his own floor" checks failed (lowest shape -0.9, his floor 16.0) on a body drawn right. "noclip 0" after each
// setpos lets him down, and his box's floor is the map's. Verdict "ao_seat_test: N passed, M failed".

#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"

#include <string.h>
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
#include "vr_mpavatar.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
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
constexpr const char* besideSpot = "480 112 40 0 0 0"; // (aoseat2) seat 1 beside seat 2, both facing the grunt
// (seatfails) after a setpos: both seats let down onto the floor (setpos's noclip off)
constexpr const char* onTheFloor = "seat 1 noclip 0\nseat 2 noclip 0\n";

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    Together,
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

// Seat s's player as the server has him: walking (not setpos's noclip), on the ground.
[[nodiscard]] bool standing(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    const int           p = n ? n->cstate.viewentity : 0;
    if (!sv.active || p <= 0 || p > svs.maxclients)
    {
        return false;
    }
    const edict_t* e = svs.clients[p - 1].edict;
    return e && static_cast<int>(e->v.movetype) == MOVETYPE_WALK && (static_cast<int>(e->v.flags) & FL_ONGROUND) != 0;
}

// Every seat in play has stood on the floor for its last `n` draws (the draws count anew while one is still let down).
[[nodiscard]] bool drawn(const int n)
{
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (seat::plays(s) && !standing(s))
        {
            for (int i = 0; i < seat::maxSeats; i++)
            {
                test.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
            }
            return false;
        }
    }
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
[[nodiscard]] Key keyOf(const entity_t* e)
{
    Key k{};
    q_strlcpy(k.name, e->model ? e->model->name : "?", sizeof(k.name));
    if (char* copy = strchr(k.name, '#')) // (a skeletal copy drawn in its .mdl's place, "#rig2", "#rag": the .mdl)
    {
        *copy = 0;
    }
    k.x = static_cast<int>(za::floor(e->origin[0] / 8.f + 0.5f));
    k.y = static_cast<int>(za::floor(e->origin[1] / 8.f + 0.5f));
    k.z = static_cast<int>(za::floor(e->origin[2] / 8.f + 0.5f));
    return k;
}

[[nodiscard]] bool sameKey(const Key& a, const Key& b)
{
    return ZA_STRCMP(a.name, b.name) == 0 && a.x == b.x && a.y == b.y && a.z == b.z;
}

[[nodiscard]] bool keyLess(const Key& a, const Key& b)
{
    const int c = ZA_STRCMP(a.name, b.name);
    return c != 0 ? c < 0 : (a.x != b.x ? a.x < b.x : (a.y != b.y ? a.y < b.y : a.z < b.z));
}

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
        out.pushBack(keyOf(e));
    }
    za::quickSort(out.begin(), out.end(), keyLess);
}

// Seat 2's world occluders that seat 1's client has at all (its visible entities now): the server sends each client the
// entities its own view's PVS has, and seat 2's client kept one entity seat 1's never got (a secret door's brush, *23,
// 470 units ahead: not the occluders' choice).
void keepVisible(za::Vector<Key>& keys, int& dropped)
{
    za::Vector<Key> visible;
    for (int v = 0; v < cl_numvisedicts; v++)
    {
        if (cl_visedicts[v])
        {
            visible.pushBack(keyOf(cl_visedicts[v]));
        }
    }
    za::Vector<Key> kept;
    for (const Key& k : keys)
    {
        bool found = false;
        for (za::SizeT i = 0; i < visible.size() && !found; i++)
        {
            found = sameKey(k, visible[i]);
        }
        if (found)
        {
            kept.pushBack(k);
        }
    }
    dropped = static_cast<int>(keys.size() - kept.size());
    keys    = kept;
}

// Seat s's body shapes (its group's) are one entity's: no other player's copy among them. (Seat 2's copy, drawn by seat
// 1's client a second after he left, on the spot seat 1 takes: his posed body goes in your group too: ROUND26 aoseat.)
[[nodiscard]] bool oneBody(const int s)
{
    ao::SeatOccluder occ[maxRead];
    float            eye[3];
    int              frame = -1;
    const int        n     = za::min(ao::seatOccluders(s, occ, maxRead, eye, frame), maxRead);
    const entity_t*  body  = nullptr;
    for (int i = 0; i < n; i++)
    {
        if (occ[i].group == ao::playerGroup)
        {
            if (body && occ[i].owner != body)
            {
                return false;
            }
            body = occ[i].owner;
        }
    }
    return true;
}

// Seat s's occluders against its own view, entities and body; `grunt`: whether they must take in the grunt (1), must
// not (0). Its world keys into `keys`.
void checkSeat(const int s, const int grunt, za::Vector<Key>* keys)
{
    const int         failedBefore = test.tally.failed;
    ao::SeatOccluder  occ[maxRead];
    float             eye[3];
    int               frame = -1;
    const int         n     = ao::seatOccluders(s, occ, maxRead, eye, frame);
    const seat::Scope in(seat::at(s));
    const entity_t*   player = &cl_entities[cl.viewentity];
    Con_Printf(
        "ao_seat_test: seat %d: %d occluders chosen in frame %d (now %d) round %.0f %.0f %.0f, its view at %.0f %.0f %.0f "
        "angles %.1f %.1f\n",
        s + 1,
        n,
        frame,
        host_framecount,
        static_cast<double>(eye[0]),
        static_cast<double>(eye[1]),
        static_cast<double>(eye[2]),
        static_cast<double>(r_refdef.vieworg[0]),
        static_cast<double>(r_refdef.vieworg[1]),
        static_cast<double>(r_refdef.vieworg[2]),
        static_cast<double>(r_refdef.viewangles[0]),
        static_cast<double>(r_refdef.viewangles[1]));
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
    for (int i = 0; i < n && i < maxRead && test.tally.failed > failedBefore; i++) // (on a failure: what it chose)
    {
        const entity_t* e = occ[i].owner;
        Con_Printf("ao_seat_test:   seat %d occ %s group %g at %.0f %.0f %.0f ent %d\n",
                   s + 1,
                   e && e->model ? e->model->name : "?",
                   static_cast<double>(occ[i].group),
                   e ? static_cast<double>(e->origin[0]) : 0.0,
                   e ? static_cast<double>(e->origin[1]) : 0.0,
                   e ? static_cast<double>(e->origin[2]) : 0.0,
                   e && e >= cl_entities && e < cl_entities + cl_max_edicts ? static_cast<int>(e - cl_entities) : -1);
    }
    if (keys)
    {
        worldKeys(occ, za::min(n, maxRead), *keys);
    }
}

[[nodiscard]] int playerOf(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n ? n->cstate.viewentity : 0;
}

// (aoseat2) Seat s's client has the other seat's copy's body posed and drawn, and among its occluders.
[[nodiscard]] bool copySeen(const int s)
{
    ao::SeatOccluder  occ[maxRead];
    float             eye[3];
    int               frame = -1;
    const int         n     = za::min(ao::seatOccluders(s, occ, maxRead, eye, frame), maxRead);
    const seat::Scope in(seat::at(s));
    for (int i = 0; i < n; i++)
    {
        if (occ[i].owner && mpavatar::copyBody(occ[i].owner) == occ[i].owner)
        {
            return true;
        }
    }
    return false;
}

// (aoseat2) The other seat's copy as seat s's occluders: its body's shapes in a group of its own (not seat s's body's),
// one group for them all, standing on his own floor; his hands, weapons, holsters and gear no occluders of their own,
// drawn in his body's group; seat s's own body shapes still one entity's, its own player's.
void checkCopy(const int s)
{
    ao::SeatOccluder  occ[maxRead];
    float             eye[3];
    int               frame = -1;
    const int         n     = za::min(ao::seatOccluders(s, occ, maxRead, eye, frame), maxRead);
    const int         other = playerOf(1 - s);
    const seat::Scope in(seat::at(s));
    const entity_t*   body   = nullptr;
    float             floorZ = -1e9f;
    int               shapes = 0, inYours = 0, groups = 0, gear = 0;
    float             group = 0.f, low = 1e9f;
    for (int i = 0; i < n; i++)
    {
        const entity_t* e = occ[i].owner;
        float           f = -1e9f;
        const entity_t* b = e ? mpavatar::copyBody(e, &f) : nullptr;
        if (!b)
        {
            continue;
        }
        if (b != e)
        {
            gear++;
            continue;
        }
        body   = b;
        floorZ = f;
        shapes++;
        inYours += occ[i].group == ao::playerGroup ? 1 : 0;
        groups += shapes > 1 && occ[i].group != group ? 1 : 0;
        group = occ[i].group;
        low   = za::min(low, occ[i].low);
    }
    const float hisFloor = other > 0 ? cl_entities[other].origin[2] - 24.f : -1e9f;
    Con_Printf(
        "ao_seat_test: seat %d sees seat %d's copy: %d body shapes in group %g, lowest at %.1f, his floor %.1f "
        "(the copy's %.1f)\n",
        s + 1,
        2 - s,
        shapes,
        static_cast<double>(group),
        static_cast<double>(low),
        static_cast<double>(hisFloor),
        static_cast<double>(floorZ));
    check(shapes >= 3, va("seat %d: seat %d's copy's body is an occluder (%d shapes)", s + 1, 2 - s, shapes));
    check(inYours == 0,
          va("seat %d: none of seat %d's copy's shapes are in its own body's group (%d were)", s + 1, 2 - s, inYours));
    check(groups == 0 && group > ao::playerGroup,
          va("seat %d: seat %d's copy's shapes share one group of their own (%g; %d others)",
             s + 1,
             2 - s,
             static_cast<double>(group),
             groups));
    check(za::abs(floorZ - hisFloor) < 0.5f && low >= hisFloor - 8.f && low <= hisFloor + 4.f,
          va("seat %d: seat %d's copy stands on his own floor (lowest shape %.1f, his floor %.1f)",
             s + 1,
             2 - s,
             static_cast<double>(low),
             static_cast<double>(hisFloor)));
    check(gear == 0,
          va("seat %d: seat %d's copy's hands, weapons and gear are no occluders of their own (%d)", s + 1, 2 - s, gear));
    int parts = 0, wrong = 0;
    if (body)
    {
        float b[4];
        VR_AliasAO(body, b);
        for (int v = 0; v < cl_numvisedicts; v++)
        {
            const entity_t* e = cl_visedicts[v];
            if (e && e != body && mpavatar::copyBody(e) == body)
            {
                float a[4];
                VR_AliasAO(e, a);
                parts++;
                wrong += a[0] != b[0] ? 1 : 0;
            }
        }
        check(b[0] == group,
              va("seat %d: seat %d's copy's body is drawn in its shapes' group (%g)", s + 1, 2 - s, static_cast<double>(b[0])));
    }
    check(parts > 0 && wrong == 0,
          va("seat %d: seat %d's copy's parts are drawn in his body's group (%d of %d not)", s + 1, 2 - s, wrong, parts));
    check(oneBody(s), va("seat %d's own body's shapes are one entity's (not his copy's)", s + 1));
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
            Cbuf_AddText(onTheFloor);
            go(Step::Placed);
            return;
        case Step::Placed:
            if (!drawn(drawsWanted))
            {
                return;
            }
            if (t.phase == 1) // (vr_ao_hash and vr_ao_show ran with both seats in play)
            {
                Cbuf_AddText(va("seat 1 setpos %s\n", besideSpot));
                Cbuf_AddText(onTheFloor);
                go(Step::Together);
                return;
            }
            checkSeat(0, 0, nullptr);
            checkSeat(1, 1, &t.seen);
            Con_Printf("ao_seat_test: seat 2 saw %d world occluders on its spot\n", static_cast<int>(t.seen.size()));
            Cbuf_AddText("vr_ao_hash\nvr_ao_show\n");
            t.phase = 1;
            return;
        case Step::Together:
            if (!drawn(drawsWanted) || !copySeen(0) || !copySeen(1))
            {
                return;
            }
            checkCopy(0);
            checkCopy(1);
            finish();
            return;
        case Step::WaitLeft:
        {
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
            Cbuf_AddText(va("seat 1 setpos %s\nseat 1 noclip 0\n", nearSpot));
            go(Step::Single);
            return;
        }
        case Step::Single:
        {
            if (!drawn(drawsWanted) || !oneBody(0))
            {
                return;
            }
            za::Vector<Key> single;
            checkSeat(0, 1, &single);
            // Seat 2's world occluders that stood still since (seat 1's client has them where seat 2's had them), the
            // map's own submodels ("*N") left out: each is among seat 1's. (Not both ways: the start's thrown weapons
            // come and go; and a secret door's submodel, *23, seat 2's build took and seat 1's never did, its client's
            // entity the same: its networked VR data, not the choice; ROUND26 aoseat.)
            int moved = 0, missing = 0;
            {
                const seat::Scope in(seat::at(0));
                keepVisible(t.seen, moved);
            }
            int compared = 0;
            for (const Key& k : t.seen)
            {
                if (k.name[0] == '*')
                {
                    continue;
                }
                compared++;
                bool found = false;
                for (za::SizeT i = 0; i < single.size() && !found; i++)
                {
                    found = sameKey(k, single[i]);
                }
                if (!found)
                {
                    missing++;
                    Con_Printf("ao_seat_test:   seat 2 chose %s at %d %d %d, seat 1 alone did not\n",
                               k.name,
                               k.x * 8,
                               k.y * 8,
                               k.z * 8);
                }
            }
            Con_Printf("ao_seat_test: %d of seat 2's world occluders moved or are not seat 1's client's\n", moved);
            check(compared >= 3 && missing == 0,
                  va("seat 1 alone on seat 2's spot chooses seat 2's still world occluders (%d of %d missing; it has %d)",
                     missing,
                     compared,
                     static_cast<int>(single.size())));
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
