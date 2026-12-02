// vr_seatlocal.cpp -- seatlocal (docs/vr-port/SPLITSCREEN.md section 40): vr_seat_local_test <seats>, the seat matrix:
// with 2, 3 or 4 seats in play (flatscreen, seats 2-4 joined by mock pads), each seat in turn is the one something
// happens to, and only that seat's own effects may change; every other seat's stay as they were:
//   knock    the server's knock on his hand (QVR_SVC_HANDIMPACT, a parried blow): his hand wobbles (his item 1)
//   haptic   the server's buzz for his controller (QVR_SVC_HAPTIC): due on his seat's controllers
//   hit      T_Damage on him: his damage flash and view kick, his hands' flinch (painknock: hitflinch), his screen's
//            blood (vr_blood: bloodseat), his own body and hands drawn wounded (his item 3), his
//            pad's rumble (the sounds his seat hears best: his own pain; his item 4; needs the mix: -Sound)
//   speed    his player running fast (his velocity held at a sprint's): his view's field of view widens (his item 6)
//   torch    his flashlight key (seat N vr_flashlight_toggle): his torch's beam
//   bonus    his pickup flash (seat N bf): his screen's bonus tint
// Verdict "seat_local_test: N passed, M failed".

#include "vr_api_progs.h"
#include "q_types.h"
#include "vr_hand.hpp"
#include "vr_seat.hpp"

#include "common.h"
#include "net.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "q_sound.h"
#include "client.h"
#include "glquake.h"
#include "vr_blood.hpp"
#include "vr_flashlight.hpp"
#include "vr_flatspeedfov.hpp"
#include "vr_input.hpp"
#include "vr_painknock.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

extern "C" void   IN_MockPad(int k, qboolean on);
extern "C" void   IN_MockPadTriggers(int k, float left, float right);
extern "C" cvar_t scr_fov; // gl_screen.c

namespace qvr::seat
{
namespace
{
enum class Case
{
    Knock,
    Haptic,
    Hit,
    Speed,
    Torch,
    Bonus,
    Parry,
    Count
};

constexpr const char* caseNames[] = {"knock", "haptic", "hit", "speed", "torch", "bonus", "parry"};
constexpr int         parryFrames = 72; // frames his pad's left trigger is held (the crossed-arms guard in, held)
constexpr float handStill    = 0.05f;   // units: another seat's drawn hand may move this little (its own hands at rest)
constexpr float turnStill    = 0.25f;   // degrees: ... and turn this little
constexpr float guardMoves   = 2.f;     // units: the actor's hands move at least this far into the guard
constexpr int   giveUpFrames = 2880;    // a stage's give-up (40 s of game time): a FAIL "timed out"
constexpr int   watchFrames  = 40;      // frames a case's effects are watched after it is done (0.55 s)
constexpr int   settleFrames = 72;      // frames between cases (the knock's 0.6 s, the flashes' fade)
constexpr int   speedFrames  = 90;      // frames his velocity is held (the speed FOV's ease in)
constexpr float sprint       = 900.f;   // units a second along the floor (the speed FOV's curve tops out under it)

struct Seen
{
    bool  knocked       = false;
    int   hapticsBefore = 0, hapticsAfter = 0;
    float damageFlash = 0.f, kick = 0.f;
    bool  flinched  = false;             // hitflinch: his drawn hands knocked by a hit (painknock::knocked)
    bool  bloodied  = false;             // bloodseat: a hit's blood on his screen (blood::hitShown)
    int   ownBefore = -2, ownAfter = -2; // the most of his own body's and hands' drawn masks (wounds::ownDrawn)
    float rumbleBefore = 0.f, rumble = 0.f;
    float fov = 0.f, fovMax = 0.f, speedMax = 0.f, multMax = 0.f;
    bool  torch = false;
    float bonus = 0.f;
    // parry (splitfix3): his drawn hands from his eye at the start, the most they moved and turned since
    glm::vec3 handFrom[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 turnFrom[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      handKnown[2]{false, false};
    float     handMove = 0.f, handTurn = 0.f;
};

struct LocalTest
{
    testkit::Tally tally;
    bool           on     = false;
    int            seats  = 2;
    int            stage  = 0;
    int            frames = 0;
    int            joined = 1; // seats signed on so far
    int            actor  = 0; // the seat it happens to
    int            kase   = 0; // the case (Case)
    int            sub    = 0; // the case's step
    bool           sound  = false;
    int            only   = -1; // the one case run (-1: all)
    Seen           seen[maxSeats];
} localTest; // seat-shared: a test's own state

// The mock pad driving seat `s` (parry: each seat's own pad, as with real controllers): seats 2-4 the pads that joined
// them (0..), seat 1 the next one, which no seat has (in_sdl.c IN_PadSeat: the lowest unseated pad drives seat 1).
[[nodiscard]] int seatlocalPadOf(const int s)
{
    return s == 0 ? localTest.seats - 1 : s - 1;
}

// The current seat's drawn hand `h` from its eye (its pose as last drawn), and its turn.
[[nodiscard]] bool handFromEye(const int h, glm::vec3& at, glm::vec3& turn)
{
    glm::vec3 pos, rot;
    if (!view::drawnHandPose(h, pos, rot))
    {
        return false;
    }
    at   = pos - glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    turn = rot;
    return true;
}

[[nodiscard]] float turnBetween(const glm::vec3& a, const glm::vec3& b)
{
    float most = 0.f;
    for (int i = 0; i < 3; i++)
    {
        float d = za::abs(a[i] - b[i]);
        d       = d > 180.f ? 360.f - d : d;
        most    = za::max(most, d);
    }
    return most;
}

bool check(const bool ok, const char* what)
{
    if (localTest.tally.check(ok, "seat_local_test", what))
    {
        Con_Printf("seat_local_test: PASS %s\n", what);
    }
    return ok;
}

void finish()
{
    for (int s = maxSeats - 1; s >= 1; s--)
    {
        if (plays(s))
        {
            Cbuf_AddText(va("seat_leave %d\n", s + 1));
        }
    }
    for (int k = 0; k < maxSeats; k++) // (the seats' pads, and seat 1's: parry)
    {
        IN_MockPad(k, false);
    }
    localTest.on = false;
    localTest.tally.verdict("seat_local_test");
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

// QC's T_Damage of `target` by `attacker` (vr_seatsync.cpp's way: its wound and gore broadcast).
void damage(edict_t* target, edict_t* attacker, const float amount)
{
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!fn || !target || !attacker)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(target);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(target);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(attacker);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(attacker);
    G_FLOAT(OFS_PARM3)     = amount;
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

// The field of view seat `s` drew its view with last (its refdef: the live one while it is current).
[[nodiscard]] float drawnFov(const int s)
{
    return &current() == &at(s) ? r_refdef.basefov : at(s).refdef.basefov;
}

[[nodiscard]] int ownDrawnMost(const int s)
{
    return za::max(wounds::ownDrawn(s, 0), za::max(wounds::ownDrawn(s, 1), wounds::ownDrawn(s, 2)));
}

[[nodiscard]] float rumbleOf(const int s)
{
    float lo = 0.f, hi = 0.f;
    S_GetSeatFreqLevels(s, &lo, &hi);
    return hi;
}

// Every seat's state now, into its Seen (the watch: the most of each over the case's frames).
void watch(const bool first)
{
    LocalTest& t = localTest;
    for (int s = 0; s < t.seats; s++)
    {
        Seen&       w = t.seen[s];
        const Scope in(at(s));
        w.knocked      = w.knocked || view::handKnocked(HAND_MAIN) || view::handKnocked(HAND_OFF);
        w.hapticsAfter = input::hapticsPending();
        w.damageFlash  = za::max(w.damageFlash, static_cast<float>(cl.cshifts[CSHIFT_DAMAGE].percent));
        w.kick         = za::max(w.kick, V_SeatViewOf(s)->dmg_time);
        w.flinched     = w.flinched || painknock::knocked();
        w.bloodied     = w.bloodied || blood::hitShown();
        w.ownAfter     = za::max(w.ownAfter, ownDrawnMost(s));
        w.rumble       = za::max(w.rumble, rumbleOf(s));
        w.fov          = drawnFov(s);
        w.fovMax       = first ? w.fov : za::max(w.fovMax, w.fov);
        w.multMax      = za::max(w.multMax, flatspeedfov::multiplier());
        w.speedMax = za::max(w.speedMax, za::sqrt(cl.velocity[0] * cl.velocity[0] + cl.velocity[1] * cl.velocity[1]));
        glm::vec3 lens, dir;
        float     range = 0.f, cosOuter = 0.f;
        w.torch = w.torch || flashlight::beamNow(lens, dir, range, cosOuter);
        w.bonus = za::max(w.bonus, static_cast<float>(cl.cshifts[CSHIFT_BONUS].percent));
        for (int h = 0; h < 2; h++)
        {
            glm::vec3 handAt, turn;
            if (!handFromEye(h, handAt, turn))
            {
                continue;
            }
            if (first || !w.handKnown[h])
            {
                w.handFrom[h]  = handAt;
                w.turnFrom[h]  = turn;
                w.handKnown[h] = true;
                continue;
            }
            w.handMove = za::max(w.handMove, glm::distance(handAt, w.handFrom[h]));
            w.handTurn = za::max(w.handTurn, turnBetween(turn, w.turnFrom[h]));
        }
    }
}

void begin()
{
    LocalTest& t = localTest;
    for (int s = 0; s < t.seats; s++)
    {
        Seen& w = t.seen[s];
        w       = Seen{};
        const Scope in(at(s));
        w.hapticsBefore = w.hapticsAfter = input::hapticsPending();
        w.ownBefore                      = ownDrawnMost(s);
        w.rumbleBefore                   = rumbleOf(s);
    }
    watch(true);
}

// The case's verdict for every seat: the actor's effect seen, every other seat's not.
void judge()
{
    LocalTest&  t    = localTest;
    const Case  c    = static_cast<Case>(t.kase);
    const float base = za::clamp(scr_fov.value, 10.f, 170.f);
    for (int s = 0; s < t.seats; s++)
    {
        const Seen& w       = t.seen[s];
        const bool  actor   = s == t.actor;
        bool        changed = false;
        char        what[160];
        switch (c)
        {
            case Case::Knock:
                changed = w.knocked;
                q_snprintf(what, sizeof(what), "hand wobbled %d", w.knocked ? 1 : 0);
                break;
            case Case::Haptic:
                changed = w.hapticsAfter > w.hapticsBefore;
                q_snprintf(what, sizeof(what), "buzzes due %d -> %d", w.hapticsBefore, w.hapticsAfter);
                break;
            case Case::Hit:
            {
                const bool wounded      = w.ownAfter >= 0;
                const bool newlyWounded = w.ownBefore < 0 && wounded;
                // (his rumble: his own pain; another seat may hear a little of the hit nearest it: under a quarter of his)
                const Seen& a         = t.seen[t.actor];
                const float actorRise = a.rumble - a.rumbleBefore;
                const bool  rumbled   = actor ? actorRise > 0.01f
                                              : w.rumble - w.rumbleBefore > za::max(0.01f, 0.25f * actorRise);
                if (actor)
                {
                    changed = w.damageFlash > 0.f && w.kick > 0.f && w.flinched && w.bloodied && wounded &&
                              (!t.sound || rumbled);
                }
                else
                {
                    changed = w.damageFlash > 0.f || w.kick > 0.f || w.flinched || w.bloodied || newlyWounded ||
                              (t.sound && rumbled);
                }
                q_snprintf(what,
                           sizeof(what),
                           "rumble %.3f>%.3f flash %.0f kick %.2f flinch %d blood %d mask %d>%d (%d %d %d)%s",
                           static_cast<double>(w.rumbleBefore),
                           static_cast<double>(w.rumble),
                           static_cast<double>(w.damageFlash),
                           static_cast<double>(w.kick),
                           w.flinched ? 1 : 0,
                           w.bloodied ? 1 : 0,
                           w.ownBefore,
                           w.ownAfter,
                           wounds::ownDrawn(s, 0),
                           wounds::ownDrawn(s, 1),
                           wounds::ownDrawn(s, 2),
                           t.sound ? "" : " (not judged)");
                break;
            }
            case Case::Speed:
                changed = w.fovMax > base + 1.f;
                q_snprintf(what,
                           sizeof(what),
                           "fov to %.2f of %.2f, speed to %.0f, x%.3f",
                           static_cast<double>(w.fovMax),
                           static_cast<double>(base),
                           static_cast<double>(w.speedMax),
                           static_cast<double>(w.multMax));
                break;
            case Case::Torch:
                changed = w.torch;
                q_snprintf(what, sizeof(what), "torch beam %d", w.torch ? 1 : 0);
                break;
            case Case::Bonus:
                changed = w.bonus > 0.f;
                q_snprintf(what, sizeof(what), "bonus tint %.0f", static_cast<double>(w.bonus));
                break;
            case Case::Parry:
                changed = actor ? w.handMove > guardMoves
                                : (w.handMove > handStill || w.handTurn > turnStill || !w.handKnown[0] || !w.handKnown[1]);
                q_snprintf(what,
                           sizeof(what),
                           "hands moved %.3f, turned %.2f (drawn %d %d)",
                           static_cast<double>(w.handMove),
                           static_cast<double>(w.handTurn),
                           w.handKnown[0] ? 1 : 0,
                           w.handKnown[1] ? 1 : 0);
                break;
            case Case::Count:
                break;
        }
        check(actor ? changed : !changed,
              va("%d seats, %s on seat %d: seat %d %s (%s)",
                 t.seats,
                 caseNames[t.kase],
                 t.actor + 1,
                 s + 1,
                 actor ? "shows it" : "unchanged",
                 what));
    }
}

// The case done to the actor (sub 0), then its frames watched.
void act()
{
    LocalTest& t = localTest;
    edict_t*   p = playerOf(t.actor);
    const int  n = t.actor + 1;
    switch (static_cast<Case>(t.kase))
    {
        case Case::Knock:
        {
            const float dir[3] = {0.f, 1.f, 0.f};
            server::sendHandImpact(p, HAND_MAIN, 4.f, dir);
            server::sendHandImpact(p, HAND_OFF, 4.f, dir);
            break;
        }
        case Case::Haptic:
            server::sendHaptic(p, HAND_MAIN, 30.f, 0.1f, 160.f, 0.5f);
            break; // (due in 30 s: still waiting when judged)
        case Case::Hit:
        {
            if (p)
            {
                p->v.health = za::max(p->v.health, 500.f);
            }
            damage(p, playerOf((t.actor + 1) % t.seats), 10.f);
            break;
        }
        case Case::Speed:
            break; // (held every frame: below)
        case Case::Torch:
            Cbuf_AddText(va("seat %d vr_flashlight_toggle\n", n));
            break;
        case Case::Bonus:
            Cbuf_AddText(va("seat %d bf\n", n));
            break;
        case Case::Parry:
            IN_MockPadTriggers(seatlocalPadOf(t.actor), 1.f, 0.f);
            break; // (his pad's left trigger: +offhandattack)
        case Case::Count:
            break;
    }
}

void holdSpeed()
{
    edict_t* p = playerOf(localTest.actor);
    if (!p)
    {
        return;
    }
    // Back and forth along x a frame each way: as fast as a sprint, staying where he is (no wall stops it).
    p->v.velocity[0] = (localTest.frames & 1) ? sprint : -sprint;
    VR_FindRadius_MayMove(p); // (findradiusmoving's movers)
    p->v.velocity[1] = 0.f;
}

[[nodiscard]] bool speedFovsSettled()
{
    for (int s = 0; s < localTest.seats; s++)
    {
        const Scope in(at(s));
        if (flatspeedfov::multiplier() != 1.f)
        {
            return false;
        }
    }
    return true;
}

void caseStage()
{
    LocalTest& t        = localTest;
    const Case c        = static_cast<Case>(t.kase);
    const int  watchFor = c == Case::Speed ? speedFrames : c == Case::Parry ? parryFrames : watchFrames;
    switch (t.sub)
    {
        case 0:
            if (t.only >= 0 && t.kase != t.only)
            {
                t.sub    = 3; // (not this one: on to the next)
                t.frames = settleFrames;
                return;
            }
            wounds::clearOwnDrawn();
            if (c == Case::Parry && t.actor == 0)
            {
                // (splitfix3: every seat's hands empty, each seat on its own pad -- seat 1's too, the one no seat
                // joined with -- and the hands' breathing and bob off: a seat at rest draws its hands still)
                IN_MockPad(seatlocalPadOf(0), true);
                for (int s = 0; s < t.seats; s++)
                {
                    Cbuf_AddText(va("seat %d impulse 150; seat %d impulse 170\n", s + 1, s + 1));
                }
                Cbuf_AddText("vr_flat_bob 0\n");
            }
            t.sub    = 1;
            t.frames = 0;
            return;
        case 1:
            if (t.frames < (c == Case::Parry ? 72 : 3)) // (each seat's own drawn wounds seen once before; the fists out)
            {
                return;
            }
            begin();
            act();
            t.sub    = 2;
            t.frames = 0;
            return;
        case 2:
            if (c == Case::Speed)
            {
                holdSpeed();
            }
            watch(false);
            if (t.frames < watchFor)
            {
                return;
            }
            judge();
            if (c == Case::Torch)
            {
                Cbuf_AddText(va("seat %d vr_flashlight_toggle\n", t.actor + 1)); // (off again)
            }
            if (c == Case::Parry)
            {
                IN_MockPadTriggers(seatlocalPadOf(t.actor), 0.f, 0.f); // (let go: the guard down again over the settle)
            }
            if (c == Case::Speed)
            {
                if (edict_t* p = playerOf(t.actor))
                {
                    p->v.velocity[0] = p->v.velocity[1] = 0.f; // (stopped: no friction's coast down from a sprint)
                }
            }
            t.sub    = 3;
            t.frames = 0;
            return;
        default:
            // (seatlocal2: and every seat's speed FOV eased back to its own: the sprint's ease out outlasted the settle
            // with two seats, so seat 2's case started with seat 1's view still a little wide, x1.011)
            if (t.frames < settleFrames || !speedFovsSettled())
            {
                return;
            }
            t.sub    = 0;
            t.frames = 0;
            if (++t.actor >= t.seats)
            {
                t.actor = 0;
                if (++t.kase >= static_cast<int>(Case::Count))
                {
                    finish();
                }
            }
            return;
    }
}

void localStage()
{
    LocalTest& t = localTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0) || t.frames < 36)
            {
                return;
            }
            t.stage  = 1;
            t.frames = 0;
            return;
        case 1:
            if (t.joined >= t.seats)
            {
                for (int s = 0; s < t.seats; s++)
                {
                    Cbuf_AddText(va("seat %d notarget\n", s + 1));
                }
                Cbuf_AddText("vr_flat_holsters 0\n");
                t.stage  = 2;
                t.frames = 0;
                return;
            }
            if (t.frames == 1)
            {
                IN_MockPad(t.joined - 1, true);
                Cbuf_AddText(va("seat_join %d\n", t.joined - 1));
            }
            if (signedOn(t.joined) && t.frames > 36)
            {
                t.joined++;
                t.frames = 0;
            }
            return;
        case 2:
            if (t.frames < 72)
            {
                return;
            }
            check(t.joined == t.seats && inPlay() >= t.seats, va("%d seats in play", t.seats));
            t.stage  = 3;
            t.frames = 0;
            return;
        default:
            caseStage();
            return;
    }
}

void localTest_f()
{
    localTest       = LocalTest{};
    localTest.seats = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 2, 2, maxSeats);
    localTest.sound = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "sound");
    for (int i = 2; i < Cmd_Argc(); i++) // (a case's name: that case alone)
    {
        for (int k = 0; k < static_cast<int>(Case::Count); k++)
        {
            localTest.only = !ZA_STRCMP(Cmd_Argv(i), caseNames[k]) ? k : localTest.only;
        }
    }
    localTest.on = true;
    Con_Printf("seat_local_test: %d seats started (it runs once the map is up)%s\n",
               localTest.seats,
               localTest.sound ? ", the rumble judged" : "");
}

// coopspawn (2026-12-01; beta7: on vrtesthall, one info_player_start and no coop start, a joining seat telefragged the
// host: client.cpp VR_DMSpotBeside found no place beside a start standing on the floor). vr_coop_spawn_test <players
// 2-4> [local seats 1-4, default the players]: the local seats join one by one (mock pads), the rest are remote clients
// (mp_test.py coopspawn); once `players` are in the game and have stood a second: nobody is dead (no telefrag), each
// stands within spawnRadius of a start, no two players' boxes overlap. Verdict "coop_spawn_test: N passed, M failed".
struct SpawnTest
{
    testkit::Tally tally;
    bool           on      = false;
    int            players = 2;
    int            seats   = 2;
    int            stage   = 0;
    int            frames  = 0;
    int            joined  = 1;
} spawnTest; // seat-shared: a test's own state

constexpr float spawnRadius = 160.f; // units from a start (VR_DMSpotBeside's places: 48 to 144 off it)

bool spawnCheck(const bool ok, const char* what)
{
    if (spawnTest.tally.check(ok, "coop_spawn_test", what))
    {
        Con_Printf("coop_spawn_test: PASS %s\n", what);
    }
    return ok;
}

// The players in the game (signed on and spawned), local seats and remote clients alike.
int spawnedPlayers(edict_t** out)
{
    int n = 0;
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].spawned && svs.clients[i].edict)
        {
            out[n++] = svs.clients[i].edict;
        }
    }
    return n;
}

// Units from `org` to the nearest player start (info_player_start, info_player_coop); a big number with none.
float startDistance(const glm::vec3& org)
{
    float best = 1e9f;
    for (int e = 1; e < qcvm->num_edicts; e++)
    {
        const edict_t* ed = EDICT_NUM(e);
        if (ed->free)
        {
            continue;
        }
        const char* kind = PR_GetString(ed->v.classname);
        if (ZA_STRCMP(kind, "info_player_start") != 0 && ZA_STRCMP(kind, "info_player_coop") != 0)
        {
            continue;
        }
        best = za::min(best, glm::length(org - glm::vec3{ed->v.origin[0], ed->v.origin[1], ed->v.origin[2]}));
    }
    return best;
}

void spawnFinish()
{
    for (int s = maxSeats - 1; s >= 1; s--)
    {
        if (plays(s))
        {
            Cbuf_AddText(va("seat_leave %d\n", s + 1));
        }
    }
    for (int k = 0; k < maxSeats; k++)
    {
        IN_MockPad(k, false);
    }
    spawnTest.on = false;
    spawnTest.tally.verdict("coop_spawn_test");
}

void spawnJudge()
{
    const progs::ServerVm vm; // (the starts' classnames: the server's strings)
    edict_t*              who[MAX_SCOREBOARD]{};
    const int             n = spawnedPlayers(who);
    spawnCheck(n == spawnTest.players, va("%d players in the game (%d local seats)", spawnTest.players, spawnTest.seats));
    for (int i = 0; i < n; i++)
    {
        const edict_t*  p = who[i];
        const glm::vec3 org{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
        spawnCheck(p->v.health > 0.f && p->v.deadflag == 0.f,
                   va("player %d alive (health %.0f, deadflag %.0f): not telefragged", i + 1, p->v.health, p->v.deadflag));
        const float far = startDistance(org);
        spawnCheck(far <= spawnRadius,
                   va("player %d at %.0f %.0f %.0f, %.0f units from a start (at most %.0f)", i + 1, org.x, org.y, org.z, far, spawnRadius));
        for (int j = i + 1; j < n; j++)
        {
            const edict_t* q       = who[j];
            const bool     overlap = za::abs(p->v.origin[0] - q->v.origin[0]) < 32.f &&
                                     za::abs(p->v.origin[1] - q->v.origin[1]) < 32.f &&
                                     za::abs(p->v.origin[2] - q->v.origin[2]) < 50.f;
            spawnCheck(!overlap,
                       va("players %d and %d apart (%.0f units)",
                          i + 1,
                          j + 1,
                          glm::length(org - glm::vec3{q->v.origin[0], q->v.origin[1], q->v.origin[2]})));
        }
    }
}

void spawnTestFrame()
{
    SpawnTest& t = spawnTest;
    if (!t.on)
    {
        return;
    }
    if (++t.frames > giveUpFrames)
    {
        edict_t* who[MAX_SCOREBOARD]{};
        spawnCheck(false,
                   va("timed out (stage %d, joined %d of %d seats, %d of %d players in)",
                      t.stage,
                      t.joined,
                      t.seats,
                      spawnedPlayers(who),
                      t.players));
        spawnFinish();
        return;
    }
    switch (t.stage)
    {
        case 0: // the host in
            if (sv.active && signedOn(0) && t.frames >= 36)
            {
                t.stage  = 1;
                t.frames = 0;
            }
            return;
        case 1: // the local seats, one by one
            if (t.joined >= t.seats)
            {
                t.stage  = 2;
                t.frames = 0;
                return;
            }
            if (t.frames == 1)
            {
                IN_MockPad(t.joined - 1, true);
                Cbuf_AddText(va("seat_join %d\n", t.joined - 1));
            }
            if (signedOn(t.joined) && t.frames > 36)
            {
                t.joined++;
                t.frames = 0;
            }
            return;
        case 2: // every player in (the remote ones too), then a second stood
        {
            edict_t* who[MAX_SCOREBOARD]{};
            if (spawnedPlayers(who) < t.players)
            {
                t.frames = 0;
                return;
            }
            if (t.frames < 72)
            {
                return;
            }
            spawnJudge();
            spawnFinish();
            return;
        }
        default:
            return;
    }
}

void spawnTest_f()
{
    spawnTest         = SpawnTest{};
    spawnTest.players = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 2, 2, MAX_SCOREBOARD);
    spawnTest.seats   = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : spawnTest.players,
                                  1,
                                  za::min(maxSeats, spawnTest.players));
    spawnTest.on      = true;
    Con_Printf("coop_spawn_test: %d players, %d local seats started (it runs once the map is up)\n",
               spawnTest.players,
               spawnTest.seats);
}
} // namespace

void localTestFrame()
{
    spawnTestFrame(); // coopspawn
    LocalTest& t = localTest;
    if (!t.on)
    {
        return;
    }
    if (++t.frames > giveUpFrames)
    {
        check(false,
              va("timed out (stage %d, joined %d of %d, case %s, seat %d, step %d)",
                 t.stage,
                 t.joined,
                 t.seats,
                 caseNames[za::clamp(t.kase, 0, static_cast<int>(Case::Count) - 1)],
                 t.actor + 1,
                 t.sub));
        finish();
        return;
    }
    localStage();
}

void registerLocalCommands()
{
    Cmd_AddCommand("vr_seat_local_test", localTest_f);
    Cmd_AddCommand("vr_coop_spawn_test", spawnTest_f); // coopspawn
}

} // namespace qvr::seat
