// vr_flatkick_stomp.cpp -- flatscreen play's stomp (kickstomp; his words 2026-12-01, words_1201flat2 item 2: "Can you make
// the kick action perform a stomp when looking almost straight down (add tolerance), so that I can stomp enemies on the
// ground? Should deal roughly the same damage as a punch and have a lower stamina cost than a front kick."; vr_flatkick.hpp
// stompWanted, stompAim; the drawn stomp in vr_flatkick.cpp leg(); the game's blow in vr_melee_bash.cpp VR_FlatStomp).
//
// vr_flat_kick_stomp_test: vrtesthall, god, notarget, flat-screen. 0) stompWanted's threshold (a pitch just over, just under,
// 350 read as 10 up). 1) A grunt put ahead and knocked down (vr_knockdown_test 0), lying still: him moved so the stomp's spot
// is on its body, looking stompLook degrees down: the kick key stomps (no front kick), the grunt takes a punch's damage
// (Fist Damage times the melee multiplier and quad's, times Stomp: Damage), the stamina the front kick's times Stomp:
// Stamina (less than a kick's). 2) A standing grunt just ahead (its box within the stomp's reach), looking down: a stomp
// that meets nothing (its health kept, the miss share paid). 3) A grunt killed (vr_test_hurt), its corpse lying still: the
// stomp lands on it. 4) Looking down a little under the threshold, nothing ahead: a front kick (the game's kick, no stomp).
// Each wait is a condition (the grunt there, down or dead and still, the kick running, the game's blow counted, the kick
// over); a wait past giveUp frames is a FAIL "timed out". Ends "flat_kick_stomp_test: N passed, M failed".

#include "vr_flatkick.hpp"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec2.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "client.h"
#include "server.h"
#include "world.h"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Atan2.hpp"

namespace qvr::flatkick
{
namespace
{

// stompAim: a body lies on his floor when its box's bottom is no more than this over his feet (and its top not under
// them by more than floorUnder); the foot meets it at its box's top, no higher than this over his feet (a corpse's box
// may keep its standing height).
constexpr float lyingOver  = 24.f;
constexpr float floorUnder = 16.f;
constexpr float topMost    = 20.f;

StompReport stompRep; // seat-shared: the game's last stomp (the server's; the tests read it)

[[nodiscard]] float knockdownOf(const edict_t* e)
{
    const eval_t* kd = e ? GetEdictFieldValueByName(const_cast<edict_t*>(e), "vr_knockdown") : nullptr;
    return kd ? kd->_float : 0.f;
}

// ---- vr_flat_kick_stomp_test ----------------------------------------------------------------------------------------

constexpr int   giveUp      = 600;   // frames any one wait may take
constexpr int   stillFrames = 12;    // the body seen still this many frames before the stomp
constexpr float stillMove   = 0.25f; // units a frame its box's middle may move and be still
constexpr float lyingHeight = 32.f; // units: the downed grunt's box (its ragdoll's) under this tall: lying on the floor
constexpr float stompLook   = 75.f; // degrees down he looks for the stomps
constexpr float standGap    = 36.f; // units from him to the standing grunt's middle (the boxes 4 apart)
constexpr float slack       = 0.01f;

enum class Kind
{
    Down,     // the knocked-down grunt: stomped
    Standing, // a standing grunt just ahead: not stomped
    Corpse,   // a dead grunt's corpse: stomped
    Level     // under the threshold, nothing ahead: a front kick
};
constexpr Kind kinds[]   = {Kind::Down, Kind::Standing, Kind::Corpse, Kind::Level};
constexpr int  kindCount = 4;

enum class Stage
{
    Wait,   // the map, him there
    Spawn,  // the last grunt removed, a fresh one asked for
    Prep,   // knocked down or killed: waiting for it to lie still (standing: on its feet)
    Settle, // on the ground, the last kick over
    Kick,   // the kick asked until it runs
    Run     // the kick running; the game's blow
};

struct Result
{
    bool  stomp{false};                 // the running kick was a stomp (stomping(), at its start)
    int   stomps{0}, hits{0}, kicks{0}; // the game's stomps, their hits, its front kicks through it
    int   target{0};
    float asked{0.f}, damage{0.f}, stamina{0.f}, punch{0.f};
    float healthBefore{0.f}, healthAfter{0.f};
};

struct StompTest
{
    bool           on{false};
    Stage          stage{Stage::Wait};
    int            kick{0};
    int            frames{0};
    int            total{0};
    int            grunt{0};
    bool           spawned{false};
    int            still{0};
    glm::vec3      lastMid{0.f};
    float          pitch{0.f}, yaw{0.f};
    glm::vec3      home{0.f};
    float          homeYaw{0.f};
    StompReport    before;
    int            kicksWas{0};
    Result         results[kindCount];
    testkit::Tally tally;
};

StompTest stt; // seat-shared: a test's own (one at a time)

void check(bool ok, const char* what)
{
    if (stt.tally.check(ok, "flat_kick_stomp_test", what))
    {
        Con_Printf("flat_kick_stomp_test: PASS %s\n", what);
    }
}

[[nodiscard]] edict_t* edictAt(int n)
{
    return n > 0 && n < qcvm->num_edicts && !EDICT_NUM(n)->free ? EDICT_NUM(n) : nullptr;
}

// The nearest living monster within 120 units of him.
[[nodiscard]] int nearGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 120.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

[[nodiscard]] glm::vec3 boxMid(const edict_t* e)
{
    return 0.5f * (geom::vec(e->v.absmin) + geom::vec(e->v.absmax));
}

// Him moved so that `g`'s box middle is `ahead` units in front of him (level), facing it.
void placeBy(edict_t* p, const edict_t* g, float ahead, StompTest& t)
{
    const glm::vec3 mid = boxMid(g);
    glm::vec2       d   = glm::vec2{mid.x, mid.y} - glm::vec2{p->v.origin[0], p->v.origin[1]};
    d                   = glm::length(d) > 1.f ? glm::normalize(d) : glm::vec2{1.f, 0.f};
    p->v.origin[0]      = mid.x - d.x * ahead;
    p->v.origin[1]      = mid.y - d.y * ahead;
    p->v.velocity[0] = p->v.velocity[1] = 0.f;
    SV_LinkEdict(p, false);
    t.yaw = glm::degrees(za::atan2(d.y, d.x));
}

void checkThreshold()
{
    const float at = vr_flat_kick_stomp_pitch.value;
    Con_Printf("flat_kick_stomp_test: threshold %.1f deg down\n", at);
    check(stompWanted(at + 1.f) && !stompWanted(at - 1.f), "the kick stomps from Stomp: Look Down From, not under it");
    check(!stompWanted(350.f) && stompWanted(360.f - 280.f), "a pitch sent as 0..360 is read as -180..180 (350: 10 up)");
}

void finish()
{
    StompTest&  t                = stt;
    const char* names[kindCount] = {"downed grunt", "standing grunt", "corpse", "level kick"};
    for (int i = 0; i < kindCount; i++)
    {
        const Result& r = t.results[i];
        Con_Printf(
            "flat_kick_stomp_test: %s: stomp %d, game stomps %d hits %d kicks %d, target %d, damage asked %.2f (a punch's %.2f), "
            "health %.1f -> %.1f (lost %.1f), stamina %.2f\n",
            names[i],
            r.stomp ? 1 : 0,
            r.stomps,
            r.hits,
            r.kicks,
            r.target,
            r.asked,
            r.punch,
            r.healthBefore,
            r.healthAfter,
            r.damage,
            r.stamina);
    }
    const Result& d         = t.results[0];
    const Result& s         = t.results[1];
    const Result& c         = t.results[2];
    const Result& l         = t.results[3];
    const float   kickCost  = vr_shove_stamina_cost_2h.value * za::max(0.f, vr_flat_kick_stamina.value);
    const float   stompCost = kickCost * za::clamp(vr_flat_kick_stomp_stamina.value, 0.f, 10.f);
    const float   missCost  = stompCost * za::clamp(vr_flat_blow_miss_stamina.value, 0.f, 1.f);
    Con_Printf("flat_kick_stomp_test: stamina: front kick %.2f, stomp %.2f, a stomp's miss %.2f\n", kickCost, stompCost, missCost);
    check(d.stomp && d.stomps == 1 && d.kicks == 0, "looking down at the downed grunt the kick key stomps (no front kick)");
    check(d.hits == 1 && d.target > 0, "the stomp lands on the downed grunt");
    check(za::abs(d.asked - d.punch * vr_flat_kick_stomp_damage.value) < slack && d.punch > 0.f,
          "the stomp deals a punch's damage times Stomp: Damage");
    check(d.damage > 0.f, "the downed grunt loses health to the stomp");
    check(vr_shove_stamina.value == 0.f || (za::abs(d.stamina - stompCost) < slack && d.stamina < kickCost),
          "the stomp costs the front kick's stamina times Stomp: Stamina, less than a kick");
    check(s.stomp && s.stomps == 1 && s.hits == 0 && s.target == 0, "a standing grunt in front is not stomped");
    check(s.healthAfter == s.healthBefore, "the standing grunt keeps its health");
    check(vr_shove_stamina.value == 0.f || za::abs(s.stamina - missCost) < slack,
          "a stomp that meets nothing pays the miss share");
    check(c.stomp && c.hits == 1 && c.target > 0, "the stomp lands on a corpse");
    check(!l.stomp && l.stomps == 0 && l.kicks == 1,
          "looking down a little under the threshold the kick key kicks (kickaim's tilt)");
    t.tally.verdict("flat_kick_stomp_test");
    t.on = false;
}

[[nodiscard]] bool stepTest(StompTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::localPlayer();
    t.frames++;
    const Kind kind = kinds[t.kick];
    if (t.stage == Stage::Settle || t.stage == Stage::Kick || t.stage == Stage::Run)
    {
        cl.viewangles[PITCH] = t.pitch;
        cl.viewangles[YAW]   = t.yaw;
    }
    switch (t.stage)
    {
        case Stage::Wait:
            if (p && cl.onground && t.frames > 2)
            {
                checkThreshold();
                t.home    = geom::vec(p->v.origin);
                t.homeYaw = cl.viewangles[YAW];
                t.stage   = Stage::Spawn;
                t.frames  = 0;
            }
            break;
        case Stage::Spawn:
            if (t.frames == 1)
            {
                t.spawned            = false;
                cl.viewangles[PITCH] = 0.f;
                if (p)
                {
                    p->v.origin[0]   = t.home.x;
                    p->v.origin[1]   = t.home.y;
                    p->v.origin[2]   = t.home.z;
                    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
                    SV_LinkEdict(p, false);
                }
                cl.viewangles[YAW] = t.homeYaw;
                if (t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
            }
            if (kind == Kind::Level)
            {
                if (t.frames > 2 && p && nearGrunt(p) == 0)
                {
                    t.pitch  = za::max(0.f, vr_flat_kick_stomp_pitch.value - 5.f);
                    t.yaw    = cl.viewangles[YAW];
                    t.stage  = Stage::Settle;
                    t.frames = 0;
                }
            }
            else if (!t.spawned && t.frames > 2 && p && nearGrunt(p) == 0)
            {
                t.spawned = true;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241\n");
            }
            // (Started first: a fresh monster takes no damage until its start, a few frames after its spawn; one
            // knocked down before it never starts and would never take the stomp.)
            else if (t.spawned && p && (t.grunt = nearGrunt(p)) > 0 && EDICT_NUM(t.grunt)->v.takedamage != 0.f)
            {
                if (kind == Kind::Down)
                {
                    Cbuf_AddText("vr_knockdown_test 0\n");
                }
                else if (kind == Kind::Corpse)
                {
                    Cbuf_AddText(va("vr_test_hurt %g\n", EDICT_NUM(t.grunt)->v.health + 5.f)); // (a kill, not a gibbing)
                }
                t.stage   = Stage::Prep;
                t.frames  = 0;
                t.still   = 0;
                t.lastMid = boxMid(EDICT_NUM(t.grunt));
            }
            break;
        case Stage::Prep:
        {
            edict_t* g = edictAt(t.grunt);
            if (!g || !p)
            {
                break;
            }
            const glm::vec3 mid   = boxMid(g);
            const bool      moved = glm::length(mid - t.lastMid) > stillMove;
            t.lastMid             = mid;
            bool ready            = false;
            if (kind == Kind::Down)
            {
                ready = knockdownOf(g) == 1.f && g->v.absmax[2] - g->v.absmin[2] < lyingHeight;
                if (knockdownOf(g) != 1.f && t.frames % 30 == 0)
                {
                    Cbuf_AddText("vr_knockdown_test 0\n"); // (asked again: the first came before it was ready)
                }
            }
            else if (kind == Kind::Corpse)
            {
                ready = g->v.health <= 0.f;
            }
            else
            {
                ready = g->v.health > 0.f && (static_cast<int>(g->v.flags) & FL_ONGROUND);
            }
            t.still = ready && !moved ? t.still + 1 : 0;
            if (t.still >= stillFrames)
            {
                placeBy(p, g, kind == Kind::Standing ? standGap : za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f), t);
                t.pitch       = stompLook;
                const Stomp s = stompAim(p, t.yaw);
                Con_Printf(
                    "flat_kick_stomp_test: kick %d: grunt %d (health %.0f, knockdown %g, takedamage %g) box z %.1f..%.1f, his "
                    "bottom %.1f; the stomp's aim: found %d target %d at %.1f %.1f %.1f\n",
                    t.kick,
                    t.grunt,
                    g->v.health,
                    knockdownOf(g),
                    g->v.takedamage,
                    g->v.absmin[2],
                    g->v.absmax[2],
                    p->v.absmin[2],
                    s.found ? 1 : 0,
                    s.target,
                    s.at.x,
                    s.at.y,
                    s.at.z);
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        }
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
            }
            if (!cl.onground || busy())
            {
                t.frames = 2;
            }
            else if (t.frames >= 4)
            {
                t.before         = stompReport();
                t.kicksWas       = gameReport().kicks;
                Result&        r = t.results[t.kick];
                const edict_t* g = edictAt(t.grunt);
                r.healthBefore   = g ? g->v.health : 0.f;
                t.stage          = Stage::Kick;
                t.frames         = 0;
            }
            break;
        case Stage::Kick:
            if (busy())
            {
                t.results[t.kick].stomp = stomping();
                t.stage                 = Stage::Run;
                t.frames                = 0;
            }
            else
            {
                Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            }
            break;
        case Stage::Run:
        {
            const StompReport& sr    = stompReport();
            const int          kicks = gameReport().kicks - t.kicksWas;
            if (!busy() && (sr.stomps != t.before.stomps || kicks > 0))
            {
                Result& r = t.results[t.kick];
                r.stomps  = sr.stomps - t.before.stomps;
                r.hits    = sr.hits - t.before.hits;
                r.kicks   = kicks;
                if (r.stomps > 0)
                {
                    r.target  = sr.target;
                    r.asked   = sr.asked;
                    r.damage  = sr.damage;
                    r.stamina = sr.stamina;
                    r.punch   = sr.punch;
                }
                const edict_t* g = edictAt(t.grunt);
                r.healthAfter    = g ? g->v.health : 0.f;
                if (kind == Kind::Down && r.target != t.grunt)
                {
                    r.target = -r.target; // (another body met: not the downed grunt)
                }
                if (++t.kick >= kindCount)
                {
                    return true;
                }
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        }
    }
    if (t.frames > giveUp)
    {
        check(false,
              va("timed out (kick %d, stage %d, grunt %d, spawned %d, busy %d)",
                 t.kick,
                 static_cast<int>(t.stage),
                 t.grunt,
                 t.spawned ? 1 : 0,
                 busy() ? 1 : 0));
        return true;
    }
    return false;
}

void stompTest_f()
{
    stt    = StompTest{};
    stt.on = true;
    Con_Printf("flat_kick_stomp_test: started\n");
}

} // namespace

Stomp stompAim(const edict_s* player, float yaw)
{
    Stomp s;
    if (!player)
    {
        return s;
    }
    const float     y = glm::radians(yaw);
    const glm::vec3 fwd{za::cos(y), za::sin(y), 0.f};
    const float     floor = player->v.absmin[2];
    s.spot                = glm::vec3{player->v.origin[0], player->v.origin[1], floor} +
                            fwd * za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f);
    s.at                  = s.spot;
    float best            = za::clamp(vr_flat_kick_stomp_radius.value, 0.f, 96.f) + 1e-3f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == player || e->v.takedamage == 0.f)
        {
            continue;
        }
        // (Lying: knocked down, or a monster's corpse; a standing enemy never.)
        const bool corpse = e->v.health <= 0.f && (static_cast<int>(e->v.flags) & FL_MONSTER);
        if (!corpse && knockdownOf(e) == 0.f)
        {
            continue;
        }
        if (e->v.absmin[2] > floor + lyingOver || e->v.absmax[2] < floor - floorUnder)
        {
            continue;
        }
        const glm::vec2 near{za::clamp(s.spot.x, e->v.absmin[0], e->v.absmax[0]),
                             za::clamp(s.spot.y, e->v.absmin[1], e->v.absmax[1])};
        const float     d = glm::length(near - glm::vec2{s.spot.x, s.spot.y});
        if (d < best)
        {
            best     = d;
            s.found  = true;
            s.target = i;
            s.at     = {near.x, near.y, za::clamp(e->v.absmax[2], floor, floor + topMost)};
        }
    }
    return s;
}

StompReport& stompReport()
{
    return stompRep;
}

void stompTestInit()
{
    Cmd_AddCommand("vr_flat_kick_stomp_test", stompTest_f); // Debug > Tests (kickstomp)
}

void stompTestFrame()
{
    StompTest& t = stt;
    if (!t.on || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    if (++t.total > giveUp * 12 || stepTest(t))
    {
        if (t.total > giveUp * 12)
        {
            check(false, "timed out (the whole test)");
        }
        cl.viewangles[PITCH] = 0.f;
        finish();
    }
}

} // namespace qvr::flatkick
