// vr_flatkick.cpp -- flatscreen play's front kick (vr_flatkick.hpp; flatkick, his words 2026-12-01; FLATPLAY.md, "The
// front kick"). The drawn kick (the leg, the hands, the trunk, the view) on the kick's own clock, the game told as the
// leg reaches out (impulse 19: vr_melee_bash.cpp VR_FlatKick, the two-handed shove's blow with the kick's numbers), the
// torso-height aim both share, and vr_flat_kick_test.

#include "vr_flatkick.hpp"
#include "vr_api_host.h"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_flatplay.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_seat.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr glm::vec3 kickUp{0.f, 0.f, 1.f};
// The kick's reach in height (the foot's aim, units over the kicker's box bottom): a leg reaches no higher, no lower.
constexpr float aimLowest = 10.f;
constexpr float aimHighest = 50.f;

// The kick's parts' times (seconds), vr_flat_kick_anim_speed times faster.
struct Times
{
    float chamber, extend, hold, retract, recover;
    [[nodiscard]] float impact() const { return chamber + extend; }
    [[nodiscard]] float total() const { return chamber + extend + hold + retract + recover; }
};

[[nodiscard]] Times times()
{
    const float k = 1.f / za::clamp(vr_flat_kick_anim_speed.value, 0.25f, 4.f);
    return {za::clamp(vr_flat_kick_chamber_time.value, 0.02f, 1.f) * k, za::clamp(vr_flat_kick_extend_time.value, 0.02f, 1.f) * k,
        za::clamp(vr_flat_kick_hold_time.value, 0.f, 1.f) * k, za::clamp(vr_flat_kick_retract_time.value, 0.02f, 1.f) * k,
        za::clamp(vr_flat_kick_recover_time.value, 0.02f, 1.f) * k};
}

// 0..1 eased out (fast first: the snap) by power `p` (1 linear).
[[nodiscard]] float easeOut(float u, float p)
{
    return 1.f - za::pow(1.f - za::clamp(u, 0.f, 1.f), za::clamp(p, 1.f, 8.f));
}
// 0..1 eased in and out by power `p`.
[[nodiscard]] float easeInOut(float u, float p)
{
    u = za::clamp(u, 0.f, 1.f);
    p = za::clamp(p, 1.f, 8.f);
    return u < 0.5f ? 0.5f * za::pow(2.f * u, p) : 1.f - 0.5f * za::pow(2.f * (1.f - u), p);
}

// Where the kick is: the leg's way from standing to the chamber (c) and from the chamber to out (e), the whole body's
// share (k: the lean, the hands, the view), and the impact's jolt (j, 0..1, after the leg reaches out).
struct Phase
{
    float c{0.f}, e{0.f}, k{0.f}, j{0.f};
};

// A seat's kick (seat::Part::FlatKick).
struct Kick
{
    bool running{false};
    bool sent{false};       // the game told (impulse 19)
    double at{-1e9};        // its start (vr_gametime)
    double ready{-1e9};     // the key kicks again from here
    int side{1};            // the kicking leg (0 the body's left, 1 its right)
    bool aimFound{false};
    float aimZ{0.f};        // the torso height it goes for (world), with aimFound
    int kicks{0};
};

[[nodiscard]] Kick& st()
{
    return seat::part<Kick>(seat::current(), seat::Part::FlatKick);
}

[[nodiscard]] Phase phase()
{
    Phase p;
    const Kick& k = st();
    if(!k.running)
    {
        return p;
    }
    const Times w = times();
    float t = static_cast<float>(vr_gametime - k.at);
    if(t < w.chamber)
    {
        p.c = easeOut(t / w.chamber, vr_flat_kick_chamber_ease.value);
    }
    else if((t -= w.chamber) < w.extend)
    {
        p.c = 1.f;
        p.e = easeOut(t / w.extend, vr_flat_kick_extend_ease.value);
    }
    else if((t -= w.extend) < w.hold)
    {
        p.c = p.e = 1.f;
    }
    else if((t -= w.hold) < w.retract)
    {
        p.c = 1.f;
        p.e = 1.f - easeInOut(t / w.retract, vr_flat_kick_retract_ease.value);
    }
    else if((t -= w.retract) < w.recover)
    {
        p.c = 1.f - easeInOut(t / w.recover, vr_flat_kick_recover_ease.value);
    }
    p.k = 0.5f * (p.c + p.e);
    // The impact's jolt: in over its first fifth, settled (squared) by vr_flat_kick_cam_settle.
    const float since = static_cast<float>(vr_gametime - k.at) - w.impact();
    const float settle = za::clamp(vr_flat_kick_cam_settle.value, 0.02f, 1.f);
    if(since >= 0.f && since < settle)
    {
        const float x = since / settle;
        p.j = za::min(1.f, x / 0.2f) * (1.f - x) * (1.f - x);
    }
    return p;
}

[[nodiscard]] glm::vec3 levelFwdOf(float yawDeg)
{
    const float y = glm::radians(yawDeg);
    return {za::cos(y), za::sin(y), 0.f};
}

// The drawn kick's aim, as the press finds it: the local game's (torsoAim on the server's VM); a client of another
// server draws the kick at vr_flat_kick_height.
void aimAtPress(Kick& k)
{
    k.aimFound = false;
    if(!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    if(const edict_t* p = progs::localPlayer())
    {
        const Aim a = torsoAim(p, cl.viewangles[YAW]);
        k.aimFound = true;
        k.aimZ = a.z;
    }
}

GameReport report; // seat-shared: the game's last kick (the server's; the tests read it)
bool kicking = false; // seat-shared: while the game's VR_FlatKick runs (one call, on the server)

// vr_flat_kick_now: the kick key's kick, from the console (the tests' button).
void kickNow_f()
{
    press("vr_flat_kick_now");
}

// vr_flat_kick_report: the kick as drawn and the game's last one.
void report_f()
{
    const Kick& k = st();
    const Phase p = phase();
    Con_Printf("flatkick: running %d sent %d kicks %d leg %d aim %s %.1f; phase c %.2f e %.2f k %.2f j %.2f\n", k.running ? 1 : 0,
        k.sent ? 1 : 0, k.kicks, k.side, k.aimFound ? "found" : "none", k.aimZ, p.c, p.e, p.k, p.j);
    const GameReport& r = report;
    Con_Printf("flatkick: game kicks %d shoves %d aim z %.1f torso %.1f target %d hits %d push %.2f stamina %.1f chance %.3f\n",
        r.kicks, r.shoves, r.aimZ, r.torsoZ, r.target, r.hits, r.push, r.stamina, r.chance);
}

// ---- vr_flat_kick_test ----------------------------------------------------------------------------------------------
// A grunt put fresh ahead of him (vrtesthall, god, notarget) for every blow: kicks against two-handed shoves (both hands
// empty). 1) the push: vr_knockdown 0, KT_PUSH of each, the grunt's speed just after it (the kick's faster); 2) the
// stamina the game asks of each (the kick's vr_flat_kick_stamina times the shove's) and the kick's aim (the grunt's
// torso height, at it); 3) the knockdowns: vr_knockdown 1, the server's random numbers seeded alike, KT_ROLLS of each
// (the kick's more); 4) a kick with nothing in front (its aim at his own torso height). `vr_flat_kick_test shots`: a
// screenshot at each part of the second kick (the console is still going up through the first), seen from his side
// (vr_flat_orbit; his review). Each wait is a condition (the monster there, the game's blow counted, its frames watched); a blow that never
// lands in testGiveUp frames is a FAIL "timed out". Ends "flat_kick_test: N passed, M failed".

constexpr int pushTrials = 3;
constexpr int rollTrials = 16;
constexpr int watchFrames = 24;   // the grunt watched after the blow (a knockdown starts within it)
constexpr int speedFrames = 4;    // its speed read over the first of them
constexpr int testGiveUp = 900;
constexpr za::U64 rollSeed = 1201u;

enum class Stage
{
    Wait,      // the map
    Spawn,     // a fresh grunt asked for
    Settle,    // it is there: stamina full, a few frames
    Blow,      // the blow asked until the game counts it
    Watch,     // the grunt watched
    Done
};

struct KickTest
{
    bool on{false};
    bool shots{false};
    Stage stage{Stage::Wait};
    int series{0};       // 0 push (kicks), 1 push (shoves), 2 rolls (kicks), 3 rolls (shoves), 4 the empty kick
    int trial{0};
    int frames{0};
    int total{0};
    int grunt{0};        // its edict number
    bool spawned{false}; // the next grunt asked for
    int countWas{0};
    float speed{0.f};
    bool down{false};    // fell (its vr_knockdown 1) while watched
    int downsWas{0};     // the game's knockdown rolls before the blow
    float speedSum[2]{0.f, 0.f};
    int downs[2]{0, 0};
    float stamina[2]{0.f, 0.f};
    float push[2]{0.f, 0.f};
    float aimZ{0.f}, torsoZ{0.f}, wantZ{0.f};
    int aimTarget{0};
    int shot{0};
    float knockdownWas{1.f};     // vr_knockdown and vr_knockdown_chance before the test (put back at its end)
    float chanceWas{0.6f};
    float surpriseWas{1.f};      // vr_knockdown_surprise (off for the rolls: an unaware grunt, notarget's, always falls)
    testkit::Tally tally;
};

// The knockdowns' odds for the rolls: every monster's chance this much (the default 0.6 knocks a grunt down at almost
// every shove: both would always fall, the kick's extra chance unseen).
constexpr float rollChance = 0.3f;

KickTest kt; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool kickSeries(int s)
{
    return s == 0 || s == 2 || s == 4;
}

[[nodiscard]] int trialsOf(int s)
{
    return s <= 1 ? pushTrials : s <= 3 ? rollTrials : 1;
}

// The server's edict `n` when it is a living monster, else null (on the server's VM).
[[nodiscard]] edict_t* liveMonster(int n)
{
    if(n <= 0 || n >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(n);
    return !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? e : nullptr;
}

// The test's grunt: the nearest living monster within 120 units of him.
[[nodiscard]] int findGrunt(const edict_t* p)
{
    int best = 0;
    float bestD = 120.f;
    for(int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = liveMonster(i);
        if(!e)
        {
            continue;
        }
        const float d = glm::length(geom::vec(e->v.origin) - geom::vec(p->v.origin));
        if(d < bestD)
        {
            bestD = d;
            best = i;
        }
    }
    return best;
}

void testCheck(bool ok, const char* what)
{
    if(kt.tally.check(ok, "flat_kick_test", what))
    {
        Con_Printf("flat_kick_test: PASS %s\n", what);
    }
}

void testEnd()
{
    KickTest& t = kt;
    const float sp[2] = {t.speedSum[0] / pushTrials, t.speedSum[1] / pushTrials};
    Con_Printf("flat_kick_test: push speed kick %.1f shove %.1f u/s; push asked kick %.2f shove %.2f; stamina kick %.1f shove %.1f; "
               "knockdowns kick %d/%d shove %d/%d\n",
        sp[0], sp[1], t.push[0], t.push[1], t.stamina[0], t.stamina[1], t.downs[0], rollTrials, t.downs[1], rollTrials);
    testCheck(sp[0] > sp[1] && sp[1] > 1.f, "the kick pushes the grunt faster than the two-handed shove");
    testCheck(t.push[0] > t.push[1], "the kick's push asked is over the shove's");
    const float want = t.stamina[1] * za::clamp(vr_flat_kick_stamina.value, 0.f, 10.f);
    testCheck(t.stamina[1] > 0.f && za::abs(t.stamina[0] - want) < 0.01f, "the kick costs vr_flat_kick_stamina (1.5) times the two-handed shove's stamina");
    testCheck(t.downs[0] > t.downs[1], "the kick's knockdown roll knocks the grunt down more often than the shove's (same seed)");
    Con_Printf("flat_kick_test: aim z %.1f, the grunt's torso %.1f (want %.1f), target %d\n", t.aimZ, t.torsoZ, t.wantZ, t.aimTarget);
    testCheck(t.aimTarget > 0 && za::abs(t.aimZ - t.wantZ) < 0.5f && za::abs(t.torsoZ - t.wantZ) < 0.5f,
        "the kick aims at the grunt's torso height");
    Cbuf_AddText(va("vr_knockdown %g; vr_knockdown_chance %g; vr_knockdown_surprise %g; vr_flat_orbit\n", t.knockdownWas,
        t.chanceWas, t.surpriseWas));
    t.tally.verdict("flat_kick_test");
    t.on = false;
}

// The empty kick's check (series 4): nothing ahead, its aim at his own torso height.
void checkEmpty(const edict_t* p)
{
    const GameReport& r = report;
    const float own = p->v.absmin[2] + (p->v.absmax[2] - p->v.absmin[2]) * za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
    Con_Printf("flat_kick_test: nothing ahead: aim z %.1f, his torso %.1f, target %d\n", r.aimZ, own, r.target);
    testCheck(r.target == 0 && za::abs(r.aimZ - za::clamp(own, p->v.absmin[2] + aimLowest, p->v.absmin[2] + aimHighest)) < 0.5f,
        "with nothing ahead the kick goes at his own torso height");
}

// The first kick's pictures (`shots`): from his side at each part, and in his eyes at the impact.
void testShots()
{
    KickTest& t = kt;
    // (The second kick's: the console is still going up through the first.)
    if(!t.shots || t.series != 0 || t.trial != 1 || !st().running)
    {
        return;
    }
    const Times w = times();
    const float at[] = {w.chamber * 0.8f, w.impact(), w.impact() + w.hold * 0.9f, w.impact() + w.hold + w.retract * 0.6f,
        w.total() - w.recover * 0.3f};
    const float since = static_cast<float>(vr_gametime - st().at);
    while(t.shot < static_cast<int>(sizeof(at) / sizeof(at[0])) && since >= at[t.shot])
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

// One frame of the test, on the server's VM; true when it is over.
[[nodiscard]] bool testStep(KickTest& t)
{
    const progs::ServerVm vm;
    const edict_t* p = progs::localPlayer();
    t.frames++;
    switch(t.stage)
    {
        case Stage::Wait:
            if(p)
            {
                if(t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit 90 80 6\n");
                }
                Cbuf_AddText("vr_knockdown 0\n");
                t.stage = Stage::Spawn;
                t.frames = 0;
            }
            break;
        case Stage::Spawn:
            // (The last grunt killed first, then the next asked for once none is near: a kill asked with the spawn
            // could take the new one, the nearest.)
            // (Removed, not killed: its body left there tripped the next one, a knockdown of its own.)
            if(t.frames == 1)
            {
                t.spawned = false;
                if(t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
            }
            if(!t.spawned && t.frames % 30 == 15)
            {
                Cbuf_AddText("vr_test_kill 1\n"); // (another still near: killed, every 30 frames while one is)
            }
            else if(!t.spawned && t.frames > 2 && findGrunt(p) == 0 && t.series != 4)
            {
                t.spawned = true;
                Cbuf_AddText("vr_test_spawn 0; vr_test_spawn_dist 44; impulse 241\n");
            }
            else if(t.series == 4 ? t.frames > 2 && findGrunt(p) == 0 : t.spawned && (t.grunt = findGrunt(p)) > 0)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
                t.stage = Stage::Settle;
                t.frames = 0;
            }
            else if(t.frames > testGiveUp)
            {
                testCheck(false, "timed out (no grunt ahead)");
                t.stage = Stage::Done;
            }
            break;
        case Stage::Settle:
            if(t.frames >= 3 && !busy() && !flatplay::shoving(0) && !flatplay::shoving(1))
            {
                // (The grunt's torso as it stands, before the blow moves it: what the kick should go for.)
                if(const edict_t* g = liveMonster(t.grunt); g && t.series == 0 && t.trial == 0)
                {
                    t.wantZ = g->v.absmin[2] + (g->v.absmax[2] - g->v.absmin[2]) * za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
                }
                t.countWas = kickSeries(t.series) ? report.kicks : report.shoves;
                t.downsWas = report.downs;
                t.stage = Stage::Blow;
                t.frames = 0;
            }
            break;
        case Stage::Blow:
        {
            const int now = kickSeries(t.series) ? report.kicks : report.shoves;
            if(now != t.countWas)
            {
                t.stage = Stage::Watch;
                t.frames = 0;
                t.speed = 0.f;
                t.down = false;
                const int i = kickSeries(t.series) ? 0 : 1;
                if(t.series < 4) // (the empty kick lands on nothing: no stamina paid, no push)
                {
                    t.stamina[i] = report.stamina;
                    t.push[i] = report.push;
                }
                if(t.series == 0 && t.trial == 0)
                {
                    t.aimZ = report.aimZ;
                    t.torsoZ = report.torsoZ;
                    t.aimTarget = report.target == t.grunt ? report.target : 0;
                }
                if(t.series == 4)
                {
                    checkEmpty(p);
                    t.stage = Stage::Done;
                }
            }
            else if(t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the blow never landed)");
                t.stage = Stage::Done;
            }
            else
            {
                // (Asked again each frame until it takes: a press while the last blow cools down does nothing.)
                Cbuf_AddText(kickSeries(t.series) ? "vr_flat_kick_now\n" : "vr_flat_shove_now\n");
            }
            break;
        }
        case Stage::Watch:
        {
            const edict_t* g = t.grunt > 0 && t.grunt < qcvm->num_edicts ? EDICT_NUM(t.grunt) : nullptr;
            if(g && !g->free)
            {
                if(t.frames <= speedFrames)
                {
                    t.speed = za::max(t.speed, glm::length(glm::vec2{g->v.velocity[0], g->v.velocity[1]}));
                }
                if(const eval_t* kd = GetEdictFieldValueByName(const_cast<edict_t*>(g), "vr_knockdown"); kd && kd->_float == 1.f) // (1 down; 2 getting up)
                {
                    t.down = true;
                }
            }
            if(t.frames >= watchFrames)
            {
                const int i = kickSeries(t.series) ? 0 : 1;
                if(t.series <= 1)
                {
                    t.speedSum[i] += t.speed;
                }
                // (The roll's own verdict: a grunt thrown into the hall's wall or a body falls whatever the roll said.)
                const bool rolled = report.downs != t.downsWas;
                if(t.series > 1 && rolled)
                {
                    t.downs[i]++;
                }
                Con_Printf("flat_kick_test: %s %d: speed %.1f, chance %.3f, roll %s, %s\n", kickSeries(t.series) ? "kick" : "shove",
                    t.trial, t.speed, report.chance, rolled ? "down" : "stagger", t.down ? "knocked down" : "standing");
                if(++t.trial >= trialsOf(t.series))
                {
                    t.trial = 0;
                    t.series++;
                    if(t.series == 1 && t.shots)
                    {
                        Cbuf_AddText("vr_flat_orbit\n");
                    }
                    if(t.series == 2 || t.series == 3)
                    {
                        Cbuf_AddText(va("vr_knockdown 1; vr_knockdown_chance %g; vr_knockdown_surprise 0\n", rollChance));
                        srvrandom::seedNow(rollSeed); // (the same draws for both series)
                    }
                    if(t.series == 4)
                    {
                        Cbuf_AddText("vr_knockdown 0\n");
                    }
                }
                t.stage = Stage::Spawn;
                t.frames = 0;
            }
            break;
        }
        case Stage::Done:
            break;
    }
    return t.stage == Stage::Done;
}

void testFrame()
{
    KickTest& t = kt;
    if(!t.on)
    {
        return;
    }
    if(++t.total > testGiveUp * 12)
    {
        testCheck(false, "timed out (the whole test)");
        testEnd();
        return;
    }
    if(sv.active && cls.signon == SIGNONS && testStep(t))
    {
        testEnd();
    }
}

void kickTest_f()
{
    kt = KickTest{};
    kt.on = true;
    kt.shots = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    kt.knockdownWas = vr_knockdown.value;
    kt.chanceWas = vr_knockdown_chance.value;
    kt.surpriseWas = vr_knockdown_surprise.value;
    Con_Printf("flat_kick_test: started\n");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_kick_now", kickNow_f);     // the kick key's kick, the console's way (tests)
    Cmd_AddCommand("vr_flat_kick_report", report_f);   // Debug > Reports
    Cmd_AddCommand("vr_flat_kick_test", kickTest_f);   // Debug > Tests
}

void press(const char* from)
{
    Kick& k = st();
    if(vr_flat_kick.value == 0.f || !flatplay::active())
    {
        return;
    }
    if(k.running || vr_gametime < k.ready)
    {
        if(vr_flatplay_debug.value)
        {
            Con_Printf("flatkick (%s): %s\n", from, k.running ? "one runs" : "cooling down");
        }
        return;
    }
    const Times w = times();
    k.running = true;
    k.sent = false;
    k.at = vr_gametime;
    k.ready = vr_gametime + za::max(za::clamp(vr_flat_kick_cooldown.value, 0.f, 5.f), w.total());
    k.side = vr_flat_kick_leg.value != 0.f ? 1 : 0;
    k.kicks++;
    aimAtPress(k);
    if(vr_flatplay_debug.value)
    {
        Con_Printf("flatkick (%s): the %s leg, aim %s %.1f\n", from, k.side ? "right" : "left", k.aimFound ? "at" : "none", k.aimZ);
    }
}

void frame(bool on)
{
    testFrame();
    Kick& k = st();
    if(!on)
    {
        k.running = false;
        return;
    }
    testShots();
    if(!k.running)
    {
        return;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - k.at);
    if(!k.sent && t >= w.impact())
    {
        k.sent = true;
        Cbuf_InsertText("impulse 19\n"); // (the game's VR_FlatKick: weapons.cpp's impulses)
    }
    if(t >= za::max(w.total(), w.impact() + za::clamp(vr_flat_kick_cam_settle.value, 0.02f, 1.f)))
    {
        k.running = false;
    }
}

bool busy()
{
    return st().running;
}

void apply(hands::State& s)
{
    const Phase p = phase();
    if(p.k <= 0.f)
    {
        return;
    }
    const glm::vec3 fwd = levelFwdOf(cl.viewangles[YAW]);
    const glm::vec3 right{fwd.y, -fwd.x, 0.f};
    const float back = za::clamp(vr_flat_kick_hands_back.value, -24.f, 24.f);
    const float down = za::clamp(vr_flat_kick_hands_down.value, -24.f, 24.f);
    const float apart = za::clamp(vr_flat_kick_hands_apart.value, -12.f, 12.f);
    for(int h = 0; h < HAND_COUNT; h++)
    {
        s.pos[h] += p.k * (-fwd * back - kickUp * down + right * (h == HAND_MAIN ? apart : -apart));
    }
}

bool leg(int side, const glm::vec3& hip, float reach, const glm::vec3& fwd, const glm::vec3& left, glm::vec3& target,
    glm::vec3& kneeDir)
{
    const Kick& k = st();
    const Phase p = phase();
    if(!k.running || side != k.side || p.c <= 0.f || reach < 1.f)
    {
        return false;
    }
    const glm::vec3 out = side == 0 ? left : -left;
    // The chamber: the foot drawn up under the raised knee, in front of the hip.
    const glm::vec3 chamber = hip + fwd * (reach * za::clamp(vr_flat_kick_chamber_fwd.value, -0.5f, 1.f)) -
                              kickUp * (reach * za::clamp(vr_flat_kick_chamber_down.value, 0.1f, 1.f)) +
                              out * za::clamp(vr_flat_kick_foot_out.value, -12.f, 12.f);
    // Out: the leg reaching vr_flat_kick_reach of its length to the torso height it goes for.
    const float r = reach * za::clamp(vr_flat_kick_reach.value, 0.5f, 1.f);
    const float wantZ = (k.aimFound ? k.aimZ : hip.z + reach * za::clamp(vr_flat_kick_height.value, -0.5f, 0.8f)) +
                        za::clamp(vr_flat_kick_aim_up.value, -24.f, 24.f);
    const float dz = za::clamp(wantZ - hip.z, -0.6f * r, 0.8f * r);
    const glm::vec3 extended = hip + fwd * za::sqrt(za::max(0.f, r * r - dz * dz)) + kickUp * dz +
                               out * za::clamp(vr_flat_kick_foot_out.value, -12.f, 12.f);
    const glm::vec3 posed = glm::mix(chamber, extended, p.e);
    target = glm::mix(target, posed, p.c);
    // The knee up and forward in the chamber, along the leg out.
    const glm::vec3 kneeWant = glm::normalize(fwd + kickUp * za::clamp(vr_flat_kick_knee_up.value, 0.f, 3.f) * (1.f - 0.6f * p.e));
    kneeDir = glm::normalize(glm::mix(kneeDir, kneeWant, p.c));
    return true;
}

float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes)
{
    const Kick& k = st();
    const Phase p = phase();
    if(!k.running || side != k.side || p.c <= 0.f)
    {
        return 0.f;
    }
    // The sole to the target: the toes up off the shin (vr_flat_kick_toes_up: 0 along it, 1 straight up).
    const float up = za::clamp(vr_flat_kick_toes_up.value, 0.f, 1.f);
    toes = glm::normalize(shinDir * (1.f - up) + kickUp * up + glm::vec3{0.f, 0.f, 1e-3f});
    return za::clamp(0.4f * p.c + 0.6f * p.e, 0.f, 1.f);
}

float torsoLean()
{
    return -phase().k * za::clamp(vr_flat_kick_lean.value, -45.f, 45.f);
}

void view(float yaw, glm::vec3& angles, glm::vec3& shift)
{
    const Phase p = phase();
    if(p.k <= 0.f && p.j <= 0.f)
    {
        return;
    }
    const float follow = za::clamp(vr_flat_kick_cam_follow.value, 0.f, 2.f);
    const float k = p.k * follow;
    const float rollSide = st().side == 1 ? 1.f : -1.f;
    angles.x += k * za::clamp(vr_flat_kick_cam_pitch.value, -20.f, 20.f) + p.j * za::clamp(vr_flat_kick_cam_impact_pitch.value, -20.f, 20.f);
    angles.z += k * rollSide * za::clamp(vr_flat_kick_cam_roll.value, -20.f, 20.f);
    const glm::vec3 fwd = levelFwdOf(yaw);
    shift += -fwd * (k * za::clamp(vr_flat_kick_cam_back.value, -16.f, 16.f) + p.j * za::clamp(vr_flat_kick_cam_impact_back.value, -16.f, 16.f)) -
             kickUp * (k * za::clamp(vr_flat_kick_cam_down.value, -16.f, 16.f));
}

Aim torsoAim(const edict_s* player, float yaw)
{
    Aim a;
    if(!player)
    {
        return a;
    }
    const float torso = za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
    const float bottom = player->v.absmin[2];
    const auto reachable = [bottom](float z) { return za::clamp(z, bottom + aimLowest, bottom + aimHighest); };
    a.z = reachable(bottom + (player->v.absmax[2] - bottom) * torso);
    const glm::vec3 org = geom::vec(player->v.origin);
    const glm::vec3 fwd = levelFwdOf(yaw);
    const float range = za::clamp(vr_flat_kick_aim_range.value, 0.f, 400.f);
    const float cosCone = za::cos(glm::radians(za::clamp(vr_flat_kick_aim_cone.value, 0.f, 90.f)));
    float best = 1e9f;
    for(int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if(e->free || e == player)
        {
            continue;
        }
        const int solid = static_cast<int>(e->v.solid);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        if((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX) || (monster ? e->v.health <= 0.f : static_cast<int>(e->v.takedamage) == DAMAGE_NO))
        {
            continue;
        }
        // (Within a leg's reach in height: its box over his feet and under his eyes.)
        if(e->v.absmax[2] < bottom + aimLowest || e->v.absmin[2] > bottom + aimHighest)
        {
            continue;
        }
        glm::vec3 d = 0.5f * (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) - org;
        d.z = 0.f;
        const float centre = glm::length(d);
        const float radius = 0.5f * za::max(e->v.absmax[0] - e->v.absmin[0], e->v.absmax[1] - e->v.absmin[1]);
        const float dist = za::max(0.f, centre - radius);
        if(dist > range || dist >= best || (centre > 1.f && glm::dot(d / centre, fwd) < cosCone))
        {
            continue;
        }
        best = dist;
        a.found = true;
        a.target = i;
        a.dist = dist;
        a.z = reachable(e->v.absmin[2] + (e->v.absmax[2] - e->v.absmin[2]) * torso);
    }
    return a;
}

GameReport& gameReport()
{
    return report;
}

bool gameKicking()
{
    return kicking;
}

void setGameKicking(bool on)
{
    kicking = on;
}

} // namespace qvr::flatkick
