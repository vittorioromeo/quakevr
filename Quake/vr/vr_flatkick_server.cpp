#include "vr_flatkick_pose.hpp"
#include "vr_flatkick_marker.hpp"
#include "vr_shared_world.hpp"
#include "vr_flatkick.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_api_host.h"
#include "q_limits.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_bodytrack.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "cmd.h"
#include "host.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "console.h"
#include "q_sound.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_engine_server.hpp"
#include "vr_trace_server.hpp"
#include "vr_hand.hpp"
#include "vr_geom.hpp"
#include "vr_hitmodel.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_units.hpp"
#include "vr_weapon_ids.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatkick
{

namespace pose
{
// The VM resolves one blow synchronously. Discard its active flags and diagnostic entity numbers with the world.
struct BlowState
{
    GameReport report{};
    FootBlow   foot{};
    bool       kicking{}, gameJump{}, flatBlow{};
};
seat::SharedWorld<BlowState, seat::Replication::Authoritative> blow{"kick contact"};

bool ready(int seat)
{
    const progs::ServerVm vm;
    return sv.active && progs::loopbackPlayer(seat);
}
void sampleAim(int seat, float yaw, float pitch, Kick& k)
{
    const progs::ServerVm vm;
    if (const edict_t* p = progs::loopbackPlayer(seat); p && k.stomp)
    {
        // (kickstomp: the foot comes down on the body stomped, else on his floor.)
        const Stomp s = stompAim(p, yaw, pitch);
        k.foot.ahead0 = stompAhead(p, pitch); // (stomp3: the crosshair's share in)
        k.foot.body   = s.found;
        k.aimFound    = s.found;
        k.aimZ        = s.at.z;
        k.aimRel      = s.at.z - p->v.origin[2];
        // (stomp2: the ground's normal under the spot, the world's: the sole lands flat on it.)
        vec3_t        a  = {s.at.x, s.at.y, s.at.z + 8.f};
        vec3_t        b  = {s.at.x, s.at.y, s.at.z - 40.f};
        const trace_t tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, const_cast<edict_t*>(p));
        if (!tr.allsolid && tr.fraction < 1.f && tr.plane.normal[2] > 0.7f)
        {
            k.groundN = geom::vec(tr.plane.normal);
        }
    }
    else if (p)
    {
        const Aim a = torsoAim(p, yaw, pitch);
        k.aimFound  = true;
        k.aimZ      = a.z;
        k.aimRel = a.z -
                   p->v.origin[2]; // (off his origin on the server: the drawn one trails it by a frame's rise in a jump)
    }
}

Contact hostedContact(int seat, int actor, const glm::vec3& from, const glm::vec3& to, float radius)
{
    const progs::ServerVm vm;
    const auto*           by = actor < 0                                 ? progs::loopbackPlayer(seat)
                               : actor > 0 && actor < sv.qcvm.num_edicts ? EDICT_NUM(actor)
                                                                         : nullptr;
    return contact(by, from, to, radius);
}
// ---- vr_flat_kick_test ----------------------------------------------------------------------------------------------
// A grunt put fresh ahead of him (vrtesthall, god, notarget) for every blow: kicks against two-handed shoves (both hands
// empty). 1) the push: vr_knockdown 0, KT_PUSH of each, the grunt's speed just after it (the kick's faster); 2) the
// stamina the game asks of each (the kick's vr_flat_kick_stamina times the shove's) and the kick's aim (the grunt's
// torso height, at it); 3) the knockdowns: vr_knockdown 1, the server's random numbers seeded alike, KT_ROLLS of each
// (the kick's more); 4) a kick with nothing in front (its aim at his own torso height); 5) the first kick as drawn
// (flatkick2): the knee high at the chamber's peak, bending the right way, no bone past the stretch limit, the foot near
// the middle of his view at full extension; 6) the blow states (gateStep); 7) quadkick: a kick with Quad Damage on (series
// 5): its damage and push asked vr_flat_kick_quad_damage / _push times the first plain kick's, the health lost quad's x4 on
// top; 8) a flat shove at a dog (lifted, as it leaps: it stands under
// the hands), a fiend and a zombie holds their next attack back, at a shambler it does not (series 6; shoved again when
// the hands miss it: its pose as it idles decides).
// `vr_flat_kick_test shots`: six screenshots through the second kick seen from
// his side (vr_flat_orbit) and six through the third in his own eyes (testShots; his review). Each wait is a condition
// (the monster there, the game's blow counted, its frames watched); a blow that never lands in testGiveUp frames is a
// FAIL "timed out". Ends "flat_kick_test: N passed, M failed".

constexpr int     pushTrials  = 3;
constexpr int     rollTrials  = 16;
constexpr int     watchFrames = 24; // the grunt watched after the blow (a knockdown starts within it)
constexpr int     speedFrames = 4;  // its speed read over the first of them
constexpr za::U64 rollSeed    = 1201u;

enum class Stage
{
    Wait,   // the map
    Spawn,  // a fresh grunt asked for
    Settle, // it is there: stamina full, a few frames
    Blow,   // the blow asked until the game counts it
    Watch,  // the grunt watched
    Gate,   // the states that stop a blow (gateStep)
    Done
};

struct KickTest
{
    int   seat{-1};
    bool  on{false};
    bool  shots{false};
    Stage stage{Stage::Wait};
    int   series{0}; // 0 push (kicks), 1 push (shoves), 2 rolls (kicks), 3 rolls (shoves), 4 the empty kick, 5 the
                     // quad kick, 6 shoves at `beasts`
    int   trial{0};
    int   frames{0};
    int   total{0};
    int   grunt{0};       // its edict number
    bool  spawned{false}; // the next grunt asked for
    int   countWas{0};
    float speed{0.f};
    bool  down{false}; // fell (its vr_knockdown 1) while watched
    int   downsWas{0}; // the game's knockdown rolls before the blow
    float speedSum[2]{0.f, 0.f};
    int   downs[2]{0, 0};
    float chanceSum[2]{0.f, 0.f}; // the knockdown rolls' chances (VR_Knockdown_Try's), summed
    int   rolls[2]{0, 0}; // ... the blows that rolled (a grunt the blow's own stagger toppled first never rolls)
    // quadkick: the first plain kick's (series 0) and the quad kick's (series 5): damage and push asked, health lost.
    float healthWas{0.f};
    float attackWas{0.f}; // its attack_finished before the blow (series 6)
    int   tries{0};       // the shoves that missed it
    float damage[2]{0.f, 0.f}, quadPush{0.f}, lost[2]{0.f, 0.f}, quadSpeed{0.f};
    float stamina[2]{0.f, 0.f};
    float push[2]{0.f, 0.f};
    float aimZ{0.f}, torsoZ{0.f}, wantZ{0.f};
    int   aimTarget{0};
    Kick  drawn;   // the first kick as drawn (its legPosed measures, his own view: no orbit)
    int   gate{0}; // gateStep's step
    int   kicksWas{0}, blockedWas{0};
    int   shot{0};
    float knockdownWas{1.f}; // vr_knockdown and vr_knockdown_chance before the test (put back at its end)
    float chanceWas{0.6f};
    float surpriseWas{1.f}; // vr_knockdown_surprise (off for the rolls: an unaware grunt, notarget's, always falls)
    float damageWas{0.f};   // vr_knockdown_damage (off for the rolls: the kick's harder blow's health lost raised its
                            // chance besides vr_flat_kick_knockdown, kickhit)
    testkit::Tally tally;
};

// The knockdowns' odds for the rolls: every monster's chance this much (the default 0.6 knocks a grunt down at almost
// every shove: both would always fall, the kick's extra chance unseen).
constexpr float rollChance = 0.3f;

KickTest kt; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool kickSeries(int s)
{
    return s == 0 || s == 2 || s == 4 || s == 5;
}

// quadkick: his Quad Damage on (30 s, quad's own field: no item, no sound) or off, on the server's player.
// Within the test's server VM scope.
float testServerTime()
{
    return static_cast<float>(qcvm->time);
}

void setQuad(bool on)
{
    if (!sv.active)
    {
        return;
    }
    // (On the server's VM, whichever is active here: the test's end may come with none.)
    qcvm_t* const was = qcvm;
    if (was != &sv.qcvm)
    {
        if (was)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    const edict_t* p = progs::loopbackPlayer(kt.seat);
    if (eval_t* q = p ? GetEdictFieldValueByName(const_cast<edict_t*>(p), "super_damage_finished") : nullptr)
    {
        q->_float = on ? testServerTime() + 30.f : 0.f;
    }
    if (was != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (was)
        {
            PR_SwitchQCVM(was);
        }
    }
}

// Series 6's: vr_test_spawn's number, how far ahead it stands, and whether the flat shove holds it back.
struct Beast
{
    const char* name;
    int         spawn;
    float       dist;
    bool        light;
};
constexpr Beast beasts[]{{"dog", 7, 50.f, true},
                         {"fiend", 9, 56.f, true},
                         {"zombie", 2, 44.f, true},
                         {"shambler", 3, 50.f, false}};
constexpr int   beastTries = 6;
constexpr int   beastCount = static_cast<int>(sizeof(beasts) / sizeof(beasts[0]));

[[nodiscard]] int trialsOf(int s)
{
    return s <= 1 ? pushTrials : s <= 3 ? rollTrials : s == 6 ? beastCount : 1;
}

// The server's edict `n` when it is a living monster, else null (on the server's VM).
[[nodiscard]] edict_t* liveMonster(int n)
{
    if (n <= 0 || n >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(n);
    return !e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f ? e : nullptr;
}

// The test's grunt: the nearest living monster within 120 units of him.
[[nodiscard]] int findGrunt(const edict_t* p)
{
    int   best  = 0;
    float bestD = 120.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = liveMonster(i);
        if (!e)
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

void testCheck(bool ok, const char* what)
{
    if (kt.tally.check(ok, "flat_kick_test", what))
    {
        Con_Printf("flat_kick_test: PASS %s\n", what);
    }
}

void testEnd()
{
    KickTest&   t     = kt;
    const float sp[2] = {t.speedSum[0] / pushTrials, t.speedSum[1] / pushTrials};
    Con_Printf(
        "flat_kick_test: push speed kick %.1f shove %.1f u/s; push asked kick %.2f shove %.2f; stamina kick %.1f shove %.1f; "
        "knockdowns kick %d/%d shove %d/%d\n",
        sp[0],
        sp[1],
        t.push[0],
        t.push[1],
        t.stamina[0],
        t.stamina[1],
        t.downs[0],
        rollTrials,
        t.downs[1],
        rollTrials);
    testCheck(sp[0] > sp[1] && sp[1] > 1.f, "the kick pushes the grunt faster than the two-handed shove");
    testCheck(t.push[0] > t.push[1], "the kick's push asked is over the shove's");
    const FlatScale ofKick = flatScale(true), ofShove = flatScale(false);
    const float     want = t.stamina[1] / ofShove.stamina * za::clamp(vr_flat_kick_stamina.value, 0.f, 10.f);
    testCheck(t.stamina[1] > 0.f && za::abs(t.stamina[0] - want) < 0.01f,
              "the kick costs vr_flat_kick_stamina times the two-handed shove's stamina before its flat-screen scale");
    // (The chance itself, not the falls counted: the seeded draws are not the same ones for both series once anything else
    // on the server draws in between: 8/16 against 9/16 was seen at 0.70 against 0.40, flatkick2.)
    // (Over the blows that rolled: a grunt the kick's own stagger toppled before the roll has none, the chance not asked.
    // Seen since vr_flat_shove_push 0.6, kickpush3: the first seeded kick, 15 of 16 rolled; the average over all 16 was
    // 0.388 against 0.413.)
    const float kickChance  = t.rolls[0] > 0 ? t.chanceSum[0] / static_cast<float>(t.rolls[0]) : 0.f;
    const float shoveChance = t.rolls[1] > 0 ? t.chanceSum[1] / static_cast<float>(t.rolls[1]) : 0.f;
    const float wantChance  = za::min(1.f,
                                      shoveChance * (ofKick.knockdown / ofShove.knockdown) *
                                          za::clamp(vr_flat_kick_knockdown.value, 0.f, 20.f));
    Con_Printf("flat_kick_test: knockdown chance kick %.3f (%d rolled) shove %.3f (%d rolled) (want %.3f)\n",
               kickChance,
               t.rolls[0],
               shoveChance,
               t.rolls[1],
               wantChance);
    testCheck(t.rolls[0] >= rollTrials / 2 && t.rolls[1] >= rollTrials / 2 && shoveChance > 0.f &&
                  kickChance > shoveChance && za::abs(kickChance - wantChance) < 0.01f,
              "the kick's knockdown chance scales from the original base, at defaults four times the shove's");
    // quadkick (his words 2026-12-01): with Quad Damage on, the kick's damage vr_flat_kick_quad_damage (1.5) times more
    // on top of quad's own x4 (T_Damage), its push vr_flat_kick_quad_push (1.5) times more.
    const float quadDmg  = za::max(0.f, vr_flat_kick_quad_damage.value);
    const float quadPush = za::max(0.f, vr_flat_kick_quad_push.value);
    Con_Printf(
        "flat_kick_test: quad kick: damage asked %.2f (plain %.2f, want %.2f), push asked %.2f (plain %.2f, want %.2f), "
        "health lost %.1f (plain %.1f), speed %.1f (plain %.1f)\n",
        t.damage[1],
        t.damage[0],
        t.damage[0] * quadDmg,
        t.quadPush,
        t.push[0],
        t.push[0] * quadPush,
        t.lost[1],
        t.lost[0],
        t.quadSpeed,
        sp[0]);
    testCheck(t.damage[0] > 0.f && za::abs(t.damage[1] - t.damage[0] * quadDmg) < 0.01f,
              "with quad the kick's damage is vr_flat_kick_quad_damage (1.5) times the plain kick's");
    testCheck(t.push[0] > 0.f && za::abs(t.quadPush - t.push[0] * quadPush) < 0.01f,
              "with quad the kick's push is vr_flat_kick_quad_push (1.5) times the plain kick's");
    testCheck(t.lost[0] > 0.f && t.lost[1] >= za::min(t.healthWas, t.lost[0] * 4.f * quadDmg) - 1.f,
              "with quad the grunt loses quad's x4 times the kick's 1.5 (or all its health)");
    setQuad(false);
    Con_Printf("flat_kick_test: aim z %.1f, the grunt's torso %.1f (want %.1f), target %d\n", t.aimZ, t.torsoZ, t.wantZ, t.aimTarget);
    testCheck(t.aimTarget > 0 && za::abs(t.aimZ - t.wantZ) < 0.5f && za::abs(t.torsoZ - t.wantZ) < 0.5f,
              "the kick aims at the grunt's torso height");
    // The drawn leg (flatkick2): the chamber high, the knee bending its way, the stretch within its limit, the foot
    // near the middle of his view at full extension.
    const Kick& d     = t.drawn;
    const float limit = za::clamp(vr_flat_kick_stretch.value, 1.f, 1.5f);
    Con_Printf(
        "flat_kick_test: drawn leg: knee rise %.2f of the thigh at the chamber, bend side min %.1f, longest bone x%.3f "
        "(limit x%.2f), foot on screen %s %.2f %.2f (z %.1f, aim %.1f)\n",
        d.kneeRise,
        d.bendMin < 1e8f ? d.bendMin : 0.f,
        d.stretchMax,
        limit,
        d.footSeen ? "at" : "unseen",
        d.footX,
        d.footY,
        d.footZ,
        t.aimZ);
    testCheck(d.kneeRise >= 0.6f,
              "the knee rises high at the chamber's peak (over 0.6 of the thigh above the hip: up to the chest)");
    testCheck(d.stretchMax > 0.f && d.bendMin < 1e8f && d.bendMin > 0.f,
              "the knee bends the right way (above the hip-to-foot line) through the chamber and the extension");
    testCheck(d.stretchMax > 0.f && d.stretchMax <= limit + 0.005f, "no leg bone longer than the stretch limit");
    // (kickhit: the foot's height follows the tunables, not a fixed share of the screen: his promoted reach 1.5, stretch
    // 1.5 and aim up 6 put it at -0.42 of the half-height, under the old 0.3. It goes to the torso aim plus
    // vr_flat_kick_aim_up; on the screen.)
    const float footWant = t.aimZ + za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    testCheck(d.footSeen && za::abs(d.footZ - footWant) < 1.5f && za::abs(d.footY) < 0.9f && za::abs(d.footX) < 0.6f,
              "at full extension the foot is on the screen at the torso aim plus vr_flat_kick_aim_up");
    Cbuf_AddText(
        va("vr_knockdown %g; vr_knockdown_chance %g; vr_knockdown_surprise %g; tune vr_knockdown_damage %g; vr_flat_orbit\n",
           t.knockdownWas,
           t.chanceWas,
           t.surpriseWas,
           t.damageWas));
    t.tally.verdict("flat_kick_test");
    t.on = false;
}

// The empty kick's check (series 4): nothing ahead, its aim at his own torso height.
void checkEmpty(const edict_t* p)
{
    const GameReport& r = gameReport();
    const float own = p->v.absmin[2] + (p->v.absmax[2] - p->v.absmin[2]) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f);
    Con_Printf("flat_kick_test: nothing ahead: aim z %.1f, his torso %.1f, target %d\n", r.aimZ, own, r.target);
    testCheck(r.target == 0 && za::abs(r.aimZ - za::clamp(own, p->v.absmin[2] + aimLowest, p->v.absmin[2] + aimMax())) < 0.5f,
              "with nothing ahead the kick goes at his own torso height");
}

// The pictures (`shots`): six through the second kick from his side (vr_flat_orbit), six through the third in his own
// eyes (the first-person view he plays in): halfway up, the chamber's peak (the hand-off), halfway out, full extension,
// halfway back, halfway down.
void testShots(const TestView& input)
{
    if (input.seat != kt.seat)
        return;
    KickTest& t = kt;
    // (Not the first kick's: the console is still going up through it.)
    if (!t.shots || t.series != 0 || (t.trial != 1 && t.trial != 2) || !input.kick.running)
    {
        return;
    }
    const float since = static_cast<float>(vr_gametime - input.kick.at);
    while (t.shot < shotCount && since >= shotTime(input.kick, t.shot))
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

// 6) The states that stop a blow (flatplay::blowBlocked; his words 2026-12-01): crouched (+flatcrouch), the kick
// refused and the shove not; lying down (vr_prone_toggle), both refused. Each step waits on its state (eased in), then
// presses both and looks 3 frames later; then lets go and waits for him to stand.
void gateStep(const TestView& input, KickTest& t)
{
    const Kick& k      = input.kick;
    const bool  shoves = input.view.shoving();
    const auto  press  = [&t, &k]
    {
        t.kicksWas   = k.kicks;
        t.blockedWas = k.blocked;
        Cbuf_AddText("vr_flat_kick_now; vr_flat_shove_now\n");
        t.gate++;
        t.frames = 0;
    };
    const auto next = [&t](const char* text)
    {
        Cbuf_AddText(text);
        t.gate++;
        t.frames = 0;
    };
    switch (t.gate)
    {
        case 0:
            next("+flatcrouch\n");
            return;
        case 1:
            if (t.frames >= 3 && input.view.crouchHeld() && input.view.crouchRatio() > 0.5f && !shoves && !input.kick.running)
            {
                press();
                return;
            }
            break;
        case 2:
            if (t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while crouching");
                testCheck(shoves, "the shove still works while crouching");
                next("-flatcrouch\n");
            }
            return;
        case 3:
            if (!shoves && input.view.crouchRatio() < 0.05f)
            {
                next("vr_prone_toggle\n");
                return;
            }
            break;
        case 4:
            if (input.view.proneRatio() > 0.95f)
            {
                press();
                return;
            }
            break;
        case 5:
            if (t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while lying down");
                testCheck(!shoves && input.view.shoveBlocked(), "no shove while lying down");
                next("vr_prone_toggle\n");
            }
            return;
        case 6:
            if (input.view.proneRatio() < 0.01f)
            {
                // (quadkick: on to the quad kick, series 5.)
                t.series = 5;
                t.trial  = 0;
                t.stage  = Stage::Spawn;
                t.frames = 0;
                return;
            }
            break;
        default:
            t.stage = Stage::Done;
            return;
    }
    if (t.frames > testGiveUp)
    {
        testCheck(false, va("timed out (the blow states' step %d)", t.gate));
        t.stage = Stage::Done;
    }
}

// One frame of the test, on the server's VM; true when it is over.
[[nodiscard]] bool testStep(const TestView& input, KickTest& t)
{
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(kt.seat);
    t.frames++;
    switch (t.stage)
    {
        case Stage::Wait:
            if (p)
            {
                Cbuf_AddText("vr_knockdown 0\n");
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        case Stage::Spawn:
            // (The last grunt killed first, then the next asked for once none is near: a kill asked with the spawn
            // could take the new one, the nearest.)
            // (Removed, not killed: its body left there tripped the next one, a knockdown of its own.)
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
            }
            if (!t.spawned && t.frames % 30 == 15)
            {
                Cbuf_AddText("vr_test_kill 1\n"); // (another still near: killed, every 30 frames while one is)
            }
            else if (!t.spawned && t.frames > 2 && findGrunt(p) == 0 && t.series != 4)
            {
                t.spawned     = true;
                const Beast b = t.series == 6 ? beasts[t.trial] : Beast{"grunt", 0, 44.f, true};
                Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist %g; impulse 241\n", b.spawn, b.dist));
            }
            else if (t.series == 4 ? t.frames > 2 && findGrunt(p) == 0 : t.spawned && (t.grunt = findGrunt(p)) > 0)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (no grunt ahead)");
                t.stage = Stage::Done;
            }
            break;
        case Stage::Settle:
            if (t.frames >= 3 && !input.kick.running && !input.view.shoving())
            {
                // (The grunt's torso as it stands, before the blow moves it: what the kick should go for.)
                if (const edict_t* g = liveMonster(t.grunt); g && t.series == 0 && t.trial == 0)
                {
                    t.wantZ = g->v.absmin[2] +
                              (g->v.absmax[2] - g->v.absmin[2]) * za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
                }
                t.countWas          = kickSeries(t.series) ? gameReport().kicks : gameReport().shoves;
                t.downsWas          = gameReport().downs;
                gameReport().chance = -1.f; // (a blow that never rolls shows it: kept out of the chance's average)
                const edict_t* g    = liveMonster(t.grunt);
                if (t.series != 6)
                {
                    t.healthWas = g ? g->v.health : 0.f;
                }
                if (eval_t* due = g && t.series == 6 ? GetEdictFieldValueByName(EDICT_NUM(t.grunt), "attack_finished") : nullptr)
                {
                    // (After him already: one woken by the blow waits a second by itself, Quake's HuntTarget.)
                    EDICT_NUM(t.grunt)->v.enemy = EDICT_TO_PROG(const_cast<edict_t*>(p));
                    due->_float = t.attackWas = testServerTime();
                }
                // Simulate a second shove on the same target without the first push carrying it out of reach.
                if (g && t.series == 1 && t.trial == 1)
                {
                    if (eval_t* last = GetEdictFieldValueByName(EDICT_NUM(t.grunt), "vr_parry_stagger_start"))
                        last->_float = testServerTime() - 0.4f;
                }
                setQuad(t.series == 5);
                // (`shots`: the second kick seen from his side, the third in his eyes; testShots.)
                if (t.shots && t.series == 0 && t.trial >= 1)
                {
                    Cbuf_AddText(t.trial == 1 ? "vr_flat_orbit 90 80 6\n" : "vr_flat_orbit\n");
                    t.shot = 0;
                }
                t.stage  = Stage::Blow;
                t.frames = 0;
                t.tries  = 0;
            }
            break;
        case Stage::Blow:
        {
            const int now = kickSeries(t.series) ? gameReport().kicks : gameReport().shoves;
            if (t.series == 6 && now != t.countWas && gameReport().hits == 0 && ++t.tries < beastTries)
            {
                t.countWas = now;
                t.frames   = 0;
            }
            else if (now != t.countWas)
            {
                t.stage     = Stage::Watch;
                t.frames    = 0;
                t.speed     = 0.f;
                t.down      = false;
                const int i = kickSeries(t.series) ? 0 : 1;
                if (t.series < 4) // (the empty kick lands on nothing: no stamina paid, no push)
                {
                    t.stamina[i] = gameReport().stamina;
                    t.push[i]    = gameReport().push;
                }
                if (t.series == 1 && t.trial < 2)
                {
                    edict_t*      grunt = liveMonster(t.grunt) ? EDICT_NUM(t.grunt) : nullptr;
                    const eval_t* start = grunt ? GetEdictFieldValueByName(grunt, "vr_parry_stagger_start") : nullptr;
                    const eval_t* end   = grunt ? GetEdictFieldValueByName(grunt, "vr_parry_stagger_until") : nullptr;
                    const float   duration = start && end ? end->_float - start->_float : 0.f;
                    Con_Printf("flat_kick_test: shove %d interrupt %.3f s\n", t.trial, duration);
                    testCheck(za::abs(duration - (t.trial ? 0.14f : 0.28f)) < 0.005f,
                              "shove interrupts a grunt with diminishing returns");
                }
                if (t.series == 6)
                {
                    const Beast&  b     = beasts[t.trial];
                    const eval_t* due   = liveMonster(t.grunt)
                                              ? GetEdictFieldValueByName(EDICT_NUM(t.grunt), "attack_finished")
                                              : nullptr;
                    const float   pause = due ? due->_float - testServerTime() : -1.f;
                    // (The two-handed shove's one second times its flat-screen damage, or an attack due later still.)
                    const float want = flatScale(false).damage * za::max(0.f, vr_flat_shove_damage.value);
                    Con_Printf("flat_kick_test: shove at a %s: its next attack %.2f s off (before %.2f)\n",
                               b.name,
                               pause,
                               t.attackWas - testServerTime());
                    testCheck(gameReport().hits > 0 && due &&
                                  (b.light ? za::abs(pause - want) < 0.05f : due->_float == t.attackWas),
                              va(b.light ? "a flat shove holds a %s's next attack back"
                                         : "a flat shove leaves a %s's attack alone",
                                 b.name));
                }
                if ((t.series == 0 && t.trial == 0) || t.series == 5) // (quadkick: the blow lands this frame)
                {
                    const int q = t.series == 5 ? 1 : 0;
                    t.damage[q] = gameReport().damage;
                    t.lost[q] = t.healthWas -
                                (t.grunt > 0 && t.grunt < qcvm->num_edicts ? EDICT_NUM(t.grunt)->v.health : t.healthWas);
                    if (q)
                    {
                        t.quadPush = gameReport().push;
                    }
                }
                if (t.series == 0 && t.trial == 0)
                {
                    t.aimZ      = gameReport().aimZ;
                    t.torsoZ    = gameReport().torsoZ;
                    t.aimTarget = gameReport().target == t.grunt ? gameReport().target : 0;
                }
                if (t.series == 4)
                {
                    checkEmpty(p);
                    t.stage  = Stage::Gate;
                    t.frames = 0;
                    t.gate   = 0;
                }
            }
            else if (t.frames > testGiveUp)
            {
                testCheck(false, "timed out (the blow never landed)");
                t.stage = Stage::Done;
            }
            else
            {
                if (edict_t* dog = t.series == 6 && t.trial == 0 && !input.view.shoving() ? liveMonster(t.grunt) : nullptr;
                    dog && (static_cast<int>(dog->v.flags) & FL_ONGROUND))
                {
                    dog->v.origin[2] += 16.f;
                    dog->v.velocity[2] = 100.f;
                    dog->v.flags       = static_cast<float>(static_cast<int>(dog->v.flags) & ~FL_ONGROUND);
                    SV_LinkEdict(dog, false);
                }
                // (Asked again each frame until it takes: a press while the last blow cools down does nothing.)
                Cbuf_AddText(kickSeries(t.series) ? "vr_flat_kick_now\n" : "vr_flat_shove_now\n");
            }
            break;
        }
        case Stage::Watch:
        {
            const edict_t* g = t.grunt > 0 && t.grunt < qcvm->num_edicts ? EDICT_NUM(t.grunt) : nullptr;
            if (g && !g->free)
            {
                if (t.frames <= speedFrames)
                {
                    t.speed = za::max(t.speed, glm::length(glm::vec2{g->v.velocity[0], g->v.velocity[1]}));
                }
                if (const eval_t* kd = GetEdictFieldValueByName(const_cast<edict_t*>(g), "vr_knockdown");
                    kd && kd->_float == 1.f) // (1 down; 2 getting up)
                {
                    t.down = true;
                }
            }
            if (t.frames >= watchFrames)
            {
                const int i = kickSeries(t.series) ? 0 : 1;
                if (t.series <= 1)
                {
                    t.speedSum[i] += t.speed;
                }
                // (The roll's own verdict: a grunt thrown into the hall's wall or a body falls whatever the roll said.)
                const bool rolled = gameReport().downs != t.downsWas;
                if (t.series == 0 && t.trial == 0)
                {
                    t.drawn = input.kick; // (the first kick as drawn, in his own view: the measures legPosed kept)
                }
                if (t.series > 1 && rolled)
                {
                    t.downs[i]++;
                }
                if ((t.series == 2 || t.series == 3) && gameReport().chance >= 0.f)
                {
                    t.chanceSum[i] += gameReport().chance;
                    t.rolls[i]++;
                }
                Con_Printf("flat_kick_test: %s %d: speed %.1f, chance %s, roll %s, %s\n",
                           t.series == 5          ? "quad kick"
                           : t.series == 6        ? beasts[t.trial].name
                           : kickSeries(t.series) ? "kick"
                                                  : "shove",
                           t.trial,
                           t.speed,
                           gameReport().chance >= 0.f ? va("%.3f", gameReport().chance) : "none (no roll)",
                           rolled ? "down" : "stagger",
                           t.down ? "knocked down" : "standing");
                if (t.series == 5)
                {
                    t.quadSpeed = t.speed;
                }
                if (++t.trial >= trialsOf(t.series))
                {
                    t.trial = 0;
                    t.series++;
                    if (t.series == 1 && t.shots)
                    {
                        Cbuf_AddText("vr_flat_orbit\n");
                    }
                    if (t.series == 2 || t.series == 3)
                    {
                        Cbuf_AddText(
                            va("vr_knockdown 1; vr_knockdown_chance %g; vr_knockdown_surprise 0; tune vr_knockdown_damage 0\n",
                               rollChance));
                        srvrandom::seedNow(rollSeed); // (the same draws for both series)
                    }
                    if (t.series == 4)
                    {
                        Cbuf_AddText("vr_knockdown 0\n");
                    }
                    if (t.series > 6)
                    {
                        setQuad(false);
                        t.stage = Stage::Done;
                        break;
                    }
                }
                t.stage  = Stage::Spawn;
                t.frames = 0;
            }
            break;
        }
        case Stage::Gate:
            gateStep(input, t);
            break;
        case Stage::Done:
            break;
    }
    return t.stage == Stage::Done;
}

static void kickTestFrame(const TestView& input)
{
    if (!kt.on || kt.seat != input.seat)
        return;

    KickTest& t = kt;
    if (++t.total > testGiveUp * 12)
    {
        testCheck(false, "timed out (the whole test)");
        testEnd();
        return;
    }
    if (sv.active && input.signedOn && testStep(input, t))
    {
        testEnd();
    }
}

void startKickTest(int seat)
{
    kt              = KickTest{};
    kt.seat         = seat;
    kt.on           = true;
    kt.shots        = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    kt.knockdownWas = vr_knockdown.value;
    kt.chanceWas    = vr_knockdown_chance.value;
    kt.surpriseWas  = vr_knockdown_surprise.value;
    kt.damageWas    = vr_knockdown_damage.value;
    Con_Printf("flat_kick_test: started\n");
}

// ---- vr_flat_kick_hit_test (kickhit) --------------------------------------------------------------------------------
// The blows' contact (his words 2026-12-01; archive/ROUND26.md "kickhit"), flat-screen, vrtesthall, god, notarget:
// 1) a grunt 44 ahead kicked rested, then out of stamina (vr_stamina_set 0, held): its travel over 2 s no farther
//    than rested (within hitTravelTol; the exhausted slide matched to the stagger's, VR_Knockdown_Try);
// 2) a crate and a barrel (vr_physics_spawn 36 ahead, vr_crate_health 9999: not broken) each kicked and shoved: each faster
//    than vr_flat_blow_prop_least after it; the kick on the crate stops the drawn foot at its mesh (within a few units)
//    and is a melee hit on it (its sound, its damage);
// 3) a kick and a shove at nothing: vr_flat_blow_miss_stamina of their stamina;
// 4) low stamina: the speed at none vr_flat_blow_tired_slow, between at half the threshold, 1 rested; the slowed kick's
//    blow lands as the slowed leg reaches out (its frames from the press);
// 5) a wall 30 units ahead (him moved there): the foot stops at it, a melee hit there (its sound, the wall jump's impact
//    alone; a dent);
// 6) the launch (kickpush3, his words 2026-12-01: "if I kick a dog it can fly for over 7-8 meters"): back where he
//    began, a dog and a grunt each kicked and shoved at the game's knockdown chance (seeded): each one's farthest over
//    3 s under hitLaunchMost metres (vr_flat_shove_push 0.6, the kick's times vr_flat_kick_push);
// 7) the running launch (kickmomentum, his words 2026-12-01: "add a cvar/tunable for the momentum transfer to ragdolls
//    when I kick/shove them, and make it 0.35x of what it is now by default"): the four again, each knocked down
//    (hitDown: every blow a ragdoll launch, no roll), standing at the default vr_flat_blow_momentum and at 1 (the same
//    launch speed, within hitStandTol, nothing carried), then running at hitRunSpeed at 1 (as before kickmomentum) and at
//    its default (the run's carry that share of the one at 1, a slower launch; each one's farthest under the one at 1
//    where the run at 1 threw it farther than standing: a kicked grunt's fall goes about as far at any launch).
// `shots`: a screenshot at the crate's and the wall's kicks (his review). Each wait a condition; FAIL "timed out" at
// hitGiveUp frames. Ends "flat_kick_hit_test: N passed, M failed".

constexpr int   hitGiveUp       = 600;
constexpr int   hitTravelFrames = 144;   // the grunt's travel read 2 s after the kick
constexpr int   hitPropFrames   = 36;    // a prop's speed watched over half a second
constexpr float hitTravelTol    = 0.6f;  // the exhausted kick's measured travel within this share of the rested one's
constexpr float hitCarryTol     = 0.1f;  // ... its stagger's planned carry within this share
constexpr float hitWallAhead    = 30.f;  // units from his origin to the wall
constexpr float hitSteady       = 0.01f; // the grunts' knockdown chance: a steady stagger (its whole carry, no fall)
constexpr int   hitLaunchFrames = 216;   // the launch series' farthest read over 3 s
constexpr float hitLaunchMost = 9.f; // metres: the farthest at most (a standing dog kicked: 18 m at Shove Strength 1, 8 at 0.6)
const char* const hitLaunchNames[4] = {"dog kicked", "dog shoved", "grunt kicked", "grunt shoved"};
// The launch series 10-29, by hitLaunchNames each: standing at the game's chance; then knocked down: standing, standing
// at momentum 1, running at 1, running at the default (HitLaunch).
constexpr int   hitLaunchLast  = 29;
constexpr float hitRunSpeed    = 320.f;  // units/s: the running blows' run at the enemy (his run's)
constexpr float hitStandTol    = 0.005f; // standing, the launch speed at momentum 1 within this share of the default's
constexpr float hitDown        = 100.f;  // vr_knockdown_chance for the momentum series: every blow knocks down
constexpr float hitTravelNoise = 0.15f;  // a ragdoll's farthest varies about 10% between like blows (seen)
const char* const hitLaunchKinds[5] = {"", " (down)", " (down, momentum 1)", " running (down, momentum 1)", " running (down)"};
const char* const hitProps[2] = {"vr_crate", "vr_barrel"};

enum class HitStage
{
    Wait,
    Spawn,  // the grunt or the prop asked for (by `series`)
    Settle, // there and still
    Blow,   // the blow asked until the game counts it
    Watch,  // what it did
    Done
};

struct HitTest
{
    int      seat{-1};
    float    yaw{};
    bool     on{false};
    bool     shots{false};
    HitStage stage{HitStage::Wait};
    int series{0}; // 0 grunt rested, 1 grunt out of stamina, 2-5 props (crate kick, crate shove, barrel kick, barrel
                   // shove), 6 miss kick, 7 miss shove, 8 low stamina, 9 the wall, 10-25 the launch (hitLaunchLast)
    int            frames{0};
    int            total{0};
    int            ent{0};
    bool           spawned{false};
    glm::vec3      from{0.f}, last{0.f};
    double         lastAt{0.0};
    int            still{0};
    float          speedMax{0.f};
    int            countWas{0};
    long long      decalsWas{0}; // (decals::laidCount: the ring drops its oldest and faded marks, so its size can fall)
    int            missedWas{0};
    float          healthWas{0.f};
    int            blowFrames{0};
    float          travel[2]{0.f, 0.f};
    float          carry[2]{0.f, 0.f};
    float          propSpeed[4]{0.f, 0.f, 0.f, 0.f};
    float          launch[20]{}; // the launch series' farthest, units (by series - 10)
    float          launchSpeed[20]{}, launchCarried[20]{}, launchRun[20]{}; // ... the game's (GameReport's), u/s
    float          run{0.f}; // the blow's run at the enemy, units/s (testRunSpeed)
    float          momentumWas{0.35f};
    glm::vec3      home{0.f}; // where he began (the launch series start there, the wall's move undone)
    float          crateHealthWas{0.f}, surpriseWas{1.f}, chanceWas{0.6f};
    float          travelMax{0.f}; // the grunt's farthest from where it stood (before it walks back)
    testkit::Tally tally;
};

HitTest ht; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool hitLaunch(int series)
{
    return series >= 10 && series <= hitLaunchLast;
}

[[nodiscard]] bool hitKicks(int series)
{
    return hitLaunch(series) ? (series - 10) % 2 == 0 : series != 3 && series != 5 && series != 7;
}

void hitCheck(bool ok, const char* what)
{
    if (ht.tally.check(ok, "flat_kick_hit_test", what))
    {
        Con_Printf("flat_kick_hit_test: PASS %s\n", what);
    }
}

[[nodiscard]] glm::vec2 level2(const glm::vec3& v)
{
    return {v.x, v.y};
}

// The loose prop (a Box3D body's mass) nearest 36 units ahead of him, within 24 (vr_physics_spawn's; on the server's VM).
[[nodiscard]] int propAhead(const edict_t* p)
{
    const glm::vec3 at    = geom::vec(p->v.origin) + levelFwdOf(ht.yaw) * 36.f;
    int             best  = 0;
    float           bestD = 24.f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e == p || (static_cast<int>(e->v.flags) & FL_MONSTER) || box3d::propMass(e) <= 0.f)
        {
            continue;
        }
        const float d = glm::length(level2(geom::vec(e->v.origin) - at));
        if (d < bestD)
        {
            bestD = d;
            best  = i;
        }
    }
    return best;
}

// Him `ahead` units short of the wall along his look (his origin moved; the client follows).
void hitToWall(edict_t* p)
{
    const glm::vec3 org = geom::vec(p->v.origin);
    const glm::vec3 fwd = levelFwdOf(ht.yaw);
    vec3_t          a, b;
    geom::store(org, a);
    geom::store(org + fwd * 2000.f, b);
    const trace_t tr = SV_Move(a, p->v.mins, p->v.maxs, b, MOVE_NOMONSTERS, p);
    const float free = tr.fraction * 2000.f + p->v.maxs[0]; // (the box's front at the wall: his origin its half-width short)
    geom::store(org + fwd * za::max(0.f, free - hitWallAhead), p->v.origin);
    SV_LinkEdict(p, false);
    Con_Printf("flat_kick_hit_test: the wall %.0f units ahead, moved %.0f to %.0f from it\n",
               free,
               free - hitWallAhead,
               hitWallAhead);
}

void hitEnd()
{
    HitTest& t = ht;
    Con_Printf(
        "flat_kick_hit_test: grunt travel rested %.1f, out of stamina %.1f; props kicked/shoved: crate %.1f/%.1f, barrel "
        "%.1f/%.1f u/s (least %.0f)\n",
        t.travel[0],
        t.travel[1],
        t.propSpeed[0],
        t.propSpeed[1],
        t.propSpeed[2],
        t.propSpeed[3],
        vr_flat_blow_prop_least.value);
    const float m2u = units::metresToUnits();
    Con_Printf(
        "flat_kick_hit_test: launch (farthest, m): dog kicked %.2f, shoved %.2f; grunt kicked %.2f, shoved %.2f "
        "(vr_flat_shove_push %g, vr_flat_kick_push %g)\n",
        t.launch[0] / m2u,
        t.launch[1] / m2u,
        t.launch[2] / m2u,
        t.launch[3] / m2u,
        vr_flat_shove_push.value,
        vr_flat_kick_push.value);
    for (int i = 0; i < 4; i++)
    {
        Con_Printf(
            "flat_kick_hit_test: %s knocked down (farthest, m): standing %.2f (momentum 1: %.2f); running at %.0f u/s "
            "%.2f at momentum 1, %.2f at %g (launch %.0f -> %.0f u/s)\n",
            hitLaunchNames[i],
            t.launch[4 + i] / m2u,
            t.launch[8 + i] / m2u,
            hitRunSpeed,
            t.launch[12 + i] / m2u,
            t.launch[16 + i] / m2u,
            t.momentumWas,
            t.launchSpeed[12 + i],
            t.launchSpeed[16 + i]);
    }
    t.run = 0.f;
    Cbuf_AddText(
        va("vr_crate_health %g; vr_knockdown_surprise %g; vr_knockdown_chance %g; vr_debug_stamina_hold 0; vr_stamina_set 1; "
           "tune vr_flat_blow_momentum %g\n",
           t.crateHealthWas,
           t.surpriseWas,
           t.chanceWas,
           t.momentumWas));
    t.tally.verdict("flat_kick_hit_test");
    t.on = false;
}

// What the blow did, checked once watched (or at once).
void hitChecks(const TestView& input, HitTest& t)
{
    const GameReport& r      = gameReport();
    const Kick&       k      = input.kick;
    const float       radius = za::clamp(vr_flat_kick_foot_radius.value, 0.f, 16.f);
    switch (t.series)
    {
        case 0:
        case 1:
        {
            t.travel[t.series] = t.travelMax;
            t.carry[t.series]  = r.staggerCarry;
            Con_Printf("flat_kick_hit_test: grunt %s: travel %.1f, its stagger's carry %.1f (staggers out of stamina %d)\n",
                       t.series ? "out of stamina" : "rested",
                       t.travel[t.series],
                       t.carry[t.series],
                       r.tiredStaggers);
            if (t.series == 1)
            {
                hitCheck(r.tiredStaggers >= 1, "out of stamina the kick still staggers the grunt as an active ragdoll");
                // (The same stagger's carry for both, within hitCarryTol; the travel measured besides, within hitTravelTol:
                // a stagger's grunt topples somewhere along its carry, 67-104 units seen rested.)
                // (kickpush3: no farther than rested, not alike: the carry goes by the push's square and the rested one's
                // is held at its limit; since vr_flat_shove_push 0.6 the exhausted one's (its push times
                // vr_bash_exhaust_push) is under it: 69 against 197.5, 193 at 1.)
                hitCheck(t.carry[0] > 1.f && t.carry[1] > 1.f && t.carry[1] <= (1.f + hitCarryTol) * t.carry[0],
                         "the stagger carries the grunt kicked out of stamina no farther than one kicked rested");
                hitCheck(t.travel[0] > 1.f && t.travel[1] > 1.f && t.travel[1] <= (1.f + hitTravelTol) * t.travel[0],
                         "the grunt kicked out of stamina goes no farther than one kicked rested");
            }
            return;
        }
        case 2:
        case 3:
        case 4:
        case 5:
        {
            const int i         = t.series - 2;
            t.propSpeed[i]      = t.speedMax;
            const edict_t* e    = t.ent > 0 && t.ent < qcvm->num_edicts ? EDICT_NUM(t.ent) : nullptr;
            const float    mass = e && !e->free ? box3d::propMass(const_cast<edict_t*>(e)) : 0.f;
            Con_Printf("flat_kick_hit_test: %s %s: %.1f u/s (%.1f kg), props pushed %d (first %d)\n",
                       hitProps[i / 2],
                       hitKicks(t.series) ? "kicked" : "shoved",
                       t.speedMax,
                       mass,
                       r.props,
                       r.propNum);
            hitCheck(r.props >= 1 && r.propNum == t.ent && t.speedMax > vr_flat_blow_prop_least.value,
                     va("the %s %s moves faster than vr_flat_blow_prop_least",
                        hitProps[i / 2],
                        hitKicks(t.series) ? "kicked" : "shoved"));
            if (t.series == 2)
            {
                const float health = e && !e->free ? e->v.health : 0.f;
                Con_Printf(
                    "flat_kick_hit_test: the crate's kick: struck %d (ent %d), hits played %d, damage %.1f, health %.0f -> %.0f; "
                    "the foot stopped %d at %d, %.1f units off its surface\n",
                    r.struck,
                    r.struckEnt,
                    r.struckSound,
                    r.struckDamage,
                    t.healthWas,
                    health,
                    k.stopped ? 1 : 0,
                    k.stopEnt,
                    k.stopGap);
                hitCheck(k.stopped && k.stopEnt == t.ent && k.stopGap > -1.f && k.stopGap < radius + 3.f,
                         "the kicking foot stops at the crate's mesh");
                hitCheck(r.struck == 2 && r.struckEnt == t.ent && r.struckSound > 0 && r.struckDamage > 0.f &&
                             health < t.healthWas,
                         "the kick on the crate is a melee hit (its sound, its damage)");
            }
            return;
        }
        case 6:
        case 7:
        {
            const float cost = vr_shove_stamina_cost_2h.value *
                               (t.series == 6 ? za::max(0.f, vr_flat_kick_stamina.value) : flatScale(false).stamina);
            const float want = cost * za::max(0.f, vr_flat_blow_miss_stamina.value);
            Con_Printf("flat_kick_hit_test: %s at nothing: missed %d, stamina asked %.2f (want %.2f)\n",
                       t.series == 6 ? "kick" : "shove",
                       r.missed - t.missedWas,
                       r.missPaid,
                       want);
            hitCheck(r.missed == t.missedWas + 1 && want > 0.f && za::abs(r.missPaid - want) < 0.01f,
                     t.series == 6 ? "a missed kick costs vr_flat_blow_miss_stamina of its stamina"
                                   : "a missed shove costs vr_flat_blow_miss_stamina of its stamina");
            return;
        }
        case 8:
        {
            const float want = timing(k.speed).impact() * 72.f;
            Con_Printf("flat_kick_hit_test: out of stamina: speed %.2f, the blow %d frames from the press (want %.0f)\n",
                       k.speed,
                       t.blowFrames,
                       want);
            hitCheck(za::abs(k.speed - za::clamp(vr_flat_blow_tired_slow.value, 0.1f, 1.f)) < 0.02f &&
                         za::abs(t.blowFrames - want) <= 4.f,
                     "out of stamina the kick plays at vr_flat_blow_tired_slow, its blow landing as the slowed leg reaches out");
            return;
        }
        case 9:
        {
            const long long decals = decals::laidCount();
            Con_Printf(
                "flat_kick_hit_test: the wall: struck %d (ent %d) at %.1f, hits played %d, decals laid %lld -> %lld; the foot "
                "stopped %d at %d, %.1f units off it\n",
                r.struck,
                r.struckEnt,
                r.struckDist,
                r.struckSound,
                t.decalsWas,
                decals,
                k.stopped ? 1 : 0,
                k.stopEnt,
                k.stopGap);
            hitCheck(k.stopped && k.stopEnt == 0 && k.stopGap > -1.f && k.stopGap < radius + 3.f,
                     "the kicking foot stops at the wall");
            Con_Printf("flat_kick_hit_test: the wall's sound: %d of a foot on %s\n", r.wallSounds, r.wallMaterial);
            hitCheck(r.struck == 1 && r.struckSound > 0 && decals > t.decalsWas,
                     "the kick on the wall is a melee hit (its sound, a dent)");
            hitCheck(r.wallSounds == 1 && !ZA_STRCMP(r.wallMaterial, "stone"),
                     "the kick on the stone wall is one sound, the wall jump's impact on stone");
            return;
        }
        default:
        {
            if (!hitLaunch(t.series))
            {
                return;
            }
            const int   j      = t.series - 10;
            const int   i      = j % 4;
            const int   kind   = j / 4; // hitLaunchKinds
            const float m2u    = units::metresToUnits();
            t.launch[j]        = t.travelMax;
            t.launchSpeed[j]   = r.launch;
            t.launchCarried[j] = r.carried;
            t.launchRun[j]     = r.run;
            Con_Printf(
                "flat_kick_hit_test: launch: %s%s: farthest %.1f units (%.2f m), launch %.0f u/s (carried %.0f), its roll's "
                "chance %.2f, downs so far %d (run %.0f u/s, vr_flat_blow_momentum %g)\n",
                hitLaunchNames[i],
                hitLaunchKinds[kind],
                t.travelMax,
                t.travelMax / m2u,
                r.launch,
                r.carried,
                r.chance,
                r.downs,
                t.run,
                vr_flat_blow_momentum.value);
            if (kind == 0)
            {
                hitCheck(t.travelMax > 1.f && t.travelMax < hitLaunchMost * m2u,
                         va("the %s goes somewhere but under %.0f m", hitLaunchNames[i], hitLaunchMost));
            }
            else if (kind == 2)
            {
                // (Standing, nothing carried: the same launch at either momentum.)
                const float was = t.launchSpeed[4 + i];
                hitCheck(was > 1.f && t.launchCarried[4 + i] == 0.f && r.carried == 0.f &&
                             za::abs(r.launch - was) <= hitStandTol * was,
                         va("standing, the %s's launch is the same at vr_flat_blow_momentum 1 as at its default",
                            hitLaunchNames[i]));
            }
            else if (kind == 4)
            {
                // (The run carried: vr_flat_blow_momentum of the one at 1. Its launch's share goes by the enemy's mass
                // too, which an armed grunt's weapon changes: carried 159-176 u/s seen at 0.35.)
                const float full = t.launchRun[12 + i];
                const float want = full * za::max(0.f, t.momentumWas);
                hitCheck(full > 1.f && za::abs(r.run - want) <= 0.01f * full + 0.5f && r.launch < t.launchSpeed[12 + i],
                         va("running, the %s's launch carries vr_flat_blow_momentum of the run's carry at 1 (a slower launch)",
                            hitLaunchNames[i]));
                // (The travel: less far where the run at 1 threw it farther than standing. Where it did not (a kicked
                // grunt's fall: 1.8-3.1 m at any launch, seen) only printed.)
                const float atOne = t.launch[12 + i];
                if (atOne > (1.f + hitTravelNoise) * t.launch[4 + i])
                {
                    hitCheck(t.travelMax > 1.f && t.travelMax < atOne,
                             va("running, the %s goes less far at the default vr_flat_blow_momentum than at 1",
                                hitLaunchNames[i]));
                }
                else
                {
                    Con_Printf(
                        "flat_kick_hit_test: running, the %s went no farther than standing at momentum 1: its "
                        "travel not compared\n",
                        hitLaunchNames[i]);
                }
            }
            return;
        }
    }
}

[[nodiscard]] bool hitStep(const TestView& input, HitTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(ht.seat);
    t.frames++;
    const bool prop  = t.series >= 2 && t.series <= 5;
    const bool grunt = t.series <= 1 || hitLaunch(t.series); // (a monster: the launch series' dog too)
    const auto next  = [&t]
    {
        t.series++;
        t.stage  = t.series > hitLaunchLast ? HitStage::Done : HitStage::Spawn;
        t.frames = 0;
    };
    switch (t.stage)
    {
        case HitStage::Wait:
            if (p)
            {
                Cbuf_AddText(va("vr_knockdown 1; vr_knockdown_surprise 0; vr_knockdown_chance %g; vr_crate_health 9999\n",
                                hitSteady));
                t.home   = geom::vec(p->v.origin);
                t.stage  = HitStage::Spawn;
                t.frames = 0;
            }
            break;
        case HitStage::Spawn:
            if (t.frames == 1)
            {
                t.spawned = false;
                if (t.ent > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.ent));
                    t.ent = 0;
                }
                // (Stamina: rested and held for all but the exhausted grunt and the low-stamina kick.)
                Cbuf_AddText(t.series == 1 || t.series == 8
                                 ? "vr_stamina_set 0; vr_debug_stamina_hold 1\n"
                                 : "vr_debug_stamina_hold 0; vr_stamina_set 1; vr_debug_stamina_hold 1\n");
                if (t.series == 10 && p)
                {
                    // (The launch: back where he began, the wall's move undone; the game's knockdown chance again.)
                    geom::store(t.home, p->v.origin);
                    SV_LinkEdict(p, false);
                    Cbuf_AddText(va("vr_knockdown_chance %g\n", t.chanceWas));
                }
                if (hitLaunch(t.series))
                {
                    // (kickmomentum: past the first four each knocked down, at hitLaunchKinds' momentum and run.)
                    const int kind = (t.series - 10) / 4;
                    t.run          = kind >= 3 ? hitRunSpeed : 0.f;
                    Cbuf_AddText(va("tune vr_flat_blow_momentum %g; vr_knockdown_chance %g\n",
                                    kind == 2 || kind == 3 ? 1.f : t.momentumWas,
                                    kind == 0 ? t.chanceWas : hitDown));
                }
                return false;
            }
            if (grunt)
            {
                if (!t.spawned && t.frames % 30 == 15 && findGrunt(p) != 0)
                {
                    Cbuf_AddText("vr_test_kill 1\n");
                }
                else if (!t.spawned && t.frames > 2 && findGrunt(p) == 0)
                {
                    t.spawned = true;
                    // (7: the firing range's dog; the launch series' first two of each four.)
                    Cbuf_AddText(va("vr_test_spawn %d; vr_test_spawn_dist 44; impulse 241\n",
                                    hitLaunch(t.series) && (t.series - 10) % 4 < 2 ? 7 : 0));
                }
                else if (t.spawned && (t.ent = findGrunt(p)) > 0)
                {
                    t.stage  = HitStage::Settle;
                    t.frames = 0;
                }
            }
            else if (prop)
            {
                if (!t.spawned && t.frames > 2)
                {
                    t.spawned = true;
                    Cbuf_AddText(va("vr_physics_spawn %s 36\n", hitProps[(t.series - 2) / 2]));
                }
                else if (t.spawned && (t.ent = propAhead(p)) > 0)
                {
                    t.stage  = HitStage::Settle;
                    t.frames = 0;
                    t.still  = 0;
                    t.last   = geom::vec(EDICT_NUM(t.ent)->v.origin);
                }
            }
            else if (t.frames > 2)
            {
                if (t.series == 9)
                {
                    hitToWall(p);
                }
                t.stage  = HitStage::Settle;
                t.frames = 0;
            }
            if (t.frames > hitGiveUp)
            {
                hitCheck(false, va("timed out (series %d: nothing to hit)", t.series));
                t.stage = HitStage::Done;
            }
            break;
        case HitStage::Settle:
        {
            if (t.series == 8 && t.frames <= 30)
            {
                // (The speed's own steps, 10 frames each for his hud's stats: none, half the threshold, rested; then
                // none again for the kick.)
                const float at   = za::clamp(vr_flat_blow_tired_at.value, 0.f, 1.f);
                const float slow = za::clamp(vr_flat_blow_tired_slow.value, 0.1f, 1.f);
                const float fast = za::clamp(vr_flat_blow_tired_fast.value, 0.1f, 1.f);
                const float now  = input.view.tiredSpeed();
                if (t.frames == 10)
                {
                    Con_Printf("flat_kick_hit_test: speed with no stamina %.2f\n", now);
                    hitCheck(za::abs(now - slow) < 0.02f, "with no stamina the blows' speed is vr_flat_blow_tired_slow");
                    Cbuf_AddText(va("vr_stamina_set %g\n", at * 0.5f));
                }
                else if (t.frames == 20)
                {
                    const float want = slow + (fast - slow) * 0.5f;
                    Con_Printf("flat_kick_hit_test: speed at half the threshold %.2f (want %.2f)\n", now, want);
                    hitCheck(za::abs(now - want) < 0.03f,
                             "at half vr_flat_blow_tired_at the speed is halfway from the tired to the exhausted");
                    Cbuf_AddText("vr_stamina_set 1\n");
                }
                else if (t.frames == 30)
                {
                    hitCheck(now == 1.f, "rested the blows play at full speed");
                    Cbuf_AddText("vr_stamina_set 0\n");
                }
                break;
            }
            if (prop && t.ent > 0)
            {
                const glm::vec3 now = geom::vec(EDICT_NUM(t.ent)->v.origin);
                t.still             = glm::length(now - t.last) < 0.05f ? t.still + 1 : 0;
                t.last              = now;
            }
            // (10 frames: the stamina set reaches his hud's stats; a prop still for 12.)
            if (t.frames >= 10 && !input.kick.running && !input.view.shoving() && (!prop || t.still >= 12 || t.frames > 300))
            {
                if (t.ent > 0)
                {
                    const edict_t* e = EDICT_NUM(t.ent);
                    t.from = t.last = geom::vec(e->v.origin);
                    t.healthWas     = e->v.health;
                    t.lastAt        = qcvm->time;
                }
                if (grunt)
                {
                    srvrandom::seedNow(rollSeed);
                }
                t.countWas           = hitKicks(t.series) ? gameReport().kicks : gameReport().shoves;
                gameReport().launch  = 0.f; // (the blow's own, not a stale one: kickmomentum)
                gameReport().carried = 0.f;
                gameReport().run     = 0.f;
                t.missedWas          = gameReport().missed;
                t.decalsWas          = decals::laidCount();
                t.blowFrames         = 0;
                t.stage              = HitStage::Blow;
                t.frames             = 0;
            }
            break;
        }
        case HitStage::Blow:
        {
            t.blowFrames++;
            const int now = hitKicks(t.series) ? gameReport().kicks : gameReport().shoves;
            if (now != t.countWas)
            {
                t.stage     = HitStage::Watch;
                t.frames    = 0;
                t.speedMax  = 0.f;
                t.travelMax = 0.f;
                if (t.shots && (t.series == 2 || t.series == 9))
                {
                    Cbuf_AddText("screenshot\n");
                }
                if (t.series >= 6 && !hitLaunch(t.series))
                {
                    t.frames = 1000; // (nothing to watch but the dent, a few frames on)
                }
            }
            else if (t.frames > hitGiveUp)
            {
                hitCheck(false, va("timed out (series %d: the blow never landed)", t.series));
                t.stage = HitStage::Done;
            }
            else if (t.blowFrames == 1 || !(hitKicks(t.series) ? input.kick.running : input.view.shoving()))
            {
                // (Asked once, again only if it did not take: the low-stamina kick's frames are counted from its press.)
                Cbuf_AddText(hitKicks(t.series) ? "vr_flat_kick_now\n" : "vr_flat_shove_now\n");
                if (t.blowFrames > 1)
                {
                    t.blowFrames = 1;
                }
            }
            break;
        }
        case HitStage::Watch:
        {
            if (grunt && t.ent > 0 && !EDICT_NUM(t.ent)->free)
            {
                const edict_t* e = EDICT_NUM(t.ent);
                const float    d = glm::length(level2(geom::vec(e->v.origin) - t.from));
                t.travelMax      = za::max(t.travelMax, d);
                if (hitLaunch(t.series) && t.frames % 18 == 0)
                {
                    // (Its path a quarter second at a time: the throw against its own run or leap after it.)
                    // (mpgame2: by its kind's name, series - 10 mod 4: past the first four it read past the table, a crash.)
                    Con_Printf("flat_kick_hit_test: launch: %s%s at %.2f s: %.0f units, %.0f u/s level, %s\n",
                               hitLaunchNames[(t.series - 10) % 4],
                               hitLaunchKinds[(t.series - 10) / 4],
                               t.frames / 72.f,
                               d,
                               glm::length(level2(geom::vec(e->v.velocity))),
                               static_cast<int>(e->v.flags) & FL_ONGROUND ? "on the ground" : "in the air");
                }
            }
            if (prop && t.ent > 0 && !EDICT_NUM(t.ent)->free)
            {
                const glm::vec3 now = geom::vec(EDICT_NUM(t.ent)->v.origin);
                const double    dt  = qcvm->time - t.lastAt;
                if (dt > 1e-4)
                {
                    t.speedMax = za::max(t.speedMax, glm::length(level2(now - t.last)) / static_cast<float>(dt));
                }
                t.last   = now;
                t.lastAt = qcvm->time;
            }
            const int frames = hitLaunch(t.series) ? hitLaunchFrames
                               : grunt             ? hitTravelFrames
                               : prop              ? hitPropFrames
                               : t.series == 9     ? 1006
                                                   : 1000;
            if (t.frames >= frames)
            {
                hitChecks(input, t);
                next();
            }
            break;
        }
        case HitStage::Done:
            break;
    }
    return t.stage == HitStage::Done;
}

static void hitTestFrame(const TestView& input)
{
    if (!ht.on || ht.seat != input.seat)
        return;
    ht.yaw     = input.yaw;
    HitTest& t = ht;
    if (++t.total > hitGiveUp * 40) // (30 series; the launch's 20 about 300 frames each)
    {
        hitCheck(false, "timed out (the whole test)");
        hitEnd();
        return;
    }
    if (sv.active && input.signedOn && hitStep(input, t))
    {
        hitEnd();
    }
}

// One synchronous host dispatch per seat. Keep the two view-only checks
// at their original positions relative to the simulated strikes.
void testFrame(const TestView& input)
{
    kickTestFrame(input);
    input.view.aimTestFrame();
    hitTestFrame(input);
    jumpTestFrame(input);
    disarmTestFrame(input);
    tiltTestFrame(input);
    stompTestFrame(input);
    input.view.stompGunTestFrame();
    spotTestFrame(input, input.markerLines);
    restaggerTestFrame(input);
}

void startHitTest(int seat)
{
    ht                = HitTest{};
    ht.seat           = seat;
    ht.on             = true;
    ht.shots          = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    ht.crateHealthWas = vr_crate_health.value;
    ht.surpriseWas    = vr_knockdown_surprise.value;
    ht.chanceWas      = vr_knockdown_chance.value;
    ht.momentumWas    = vr_flat_blow_momentum.value;
    Con_Printf("flat_kick_hit_test: started\n");
}

// Units a held jumping kick's foot meets a box past the foot's own radius: across (a gun held out of its box: an
// armed grunt's, its weapon kicked as a punch strikes it) and up or down.
constexpr float holdPad   = 16.f;
constexpr float holdPadUp = 4.f;

// The segment `a`..`b` meets the box `lo`..`hi` (the slabs' test).
[[nodiscard]] bool segmentMeetsBox(const glm::vec3& a, const glm::vec3& b, const glm::vec3& lo, const glm::vec3& hi)
{
    float           t0 = 0.f, t1 = 1.f;
    const glm::vec3 d = b - a;
    for (int i = 0; i < 3; i++)
    {
        if (za::abs(d[i]) < 1e-6f)
        {
            if (a[i] < lo[i] || a[i] > hi[i])
            {
                return false;
            }
            continue;
        }
        float u0 = (lo[i] - a[i]) / d[i];
        float u1 = (hi[i] - a[i]) / d[i];
        if (u0 > u1)
        {
            const float s = u0;
            u0            = u1;
            u1            = s;
        }
        t0 = za::max(t0, u0);
        t1 = za::min(t1, u1);
        if (t0 > t1)
        {
            return false;
        }
    }
    return true;
}

void resolveFootPath(const edict_t* p, float yaw, float aimZ, const VrKick* kick, glm::vec3& from, glm::vec3& to)
{
    if (kick && kick->kind() == VrKick::Kind::Posed)
    {
        const glm::vec3 origin = geom::vec(p->v.origin);
        from                   = origin + kick->hip;
        to                     = origin + kick->foot;
    }
    else
        footPathEstimate(p, yaw, aimZ, from, to);
}

// kicks: what a held jumping kick's foot meets now (the local server's): a living monster or a damageable box on the
// foot's path (footPath: the drawn hip to the full extension), its edict number; 0 none (or no server here).
[[nodiscard]] int holdMeets(int seat, float yaw, float aimRel, const VrKick& kick)
{
    if (!sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(seat);
    if (!p)
    {
        return 0;
    }
    glm::vec3 from, to;
    // A local preview runs before submitting this move. Use its current sample immediately.
    resolveFootPath(p, yaw, p->v.origin[2] + aimRel, &kick, from, to);
    const float     foot = za::max(0.f, vr_flat_kick_foot_radius.value);
    const glm::vec3 pad{foot + holdPad, foot + holdPad, foot + holdPadUp};
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == p)
        {
            continue;
        }
        const int  solid   = static_cast<int>(e->v.solid);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        if ((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX) ||
            (monster ? e->v.health <= 0.f : static_cast<int>(e->v.takedamage) == DAMAGE_NO))
        {
            continue;
        }
        if (segmentMeetsBox(from, to, geom::vec(e->v.absmin) - pad, geom::vec(e->v.absmax) + pad))
        {
            return i;
        }
    }
    return 0;
}

// kicks: the ground under the player, falling, within vr_flat_kick_jump_retract_height units of his feet (the local
// server's hull traced down that far), or he is on it. jumpkick2 (his words 2026-12-04: "it goes back a little bit too
// soon before hitting the ground, so if you could give me a tweakable to configure the ground distance where the leg
// begins retracting"): was the drop of his fall within the retraction's time (vr_flat_kick_retract_time; 20.8 u at a
// standing jump's 186 u/s), now a set height.
[[nodiscard]] bool holdLanding(int seat)
{
    if (!sv.active)
    {
        return false;
    }
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(seat);
    if (!p || p->v.velocity[2] > 0.f)
    {
        return false; // (rising: the ground is not coming)
    }
    const float drop = za::clamp(vr_flat_kick_jump_retract_height.value, 0.f, 256.f);
    if (drop <= 0.f)
    {
        return false; // (0: held till he is on the ground)
    }
    vec3_t        end = {p->v.origin[0], p->v.origin[1], p->v.origin[2] - drop};
    const trace_t tr  = SV_Move(p->v.origin, p->v.mins, p->v.maxs, end, MOVE_NOMONSTERS, p);
    return !tr.allsolid && tr.fraction < 1.f && tr.plane.normal[2] > 0.7f;
}

// jumpkick2: units from the player's feet down to the ground (his hull traced 512 down), -1 none that near (or no
// server here); `fall` his fall's speed (+ down).
[[nodiscard]] float groundBelow(int seat, float& fall)
{
    fall = 0.f;
    if (!sv.active)
    {
        return -1.f;
    }
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(seat);
    if (!p)
    {
        return -1.f;
    }
    constexpr float reach = 512.f;
    fall                  = -p->v.velocity[2];
    vec3_t        end     = {p->v.origin[0], p->v.origin[1], p->v.origin[2] - reach};
    const trace_t tr      = SV_Move(p->v.origin, p->v.mins, p->v.maxs, end, MOVE_NOMONSTERS, p);
    return tr.allsolid || tr.fraction >= 1.f ? -1.f : tr.fraction * reach;
}


} // namespace pose
using namespace pose;
Aim torsoAim(const edict_s* player, float yaw, float pitch)
{
    Aim a;
    if (!player)
    {
        return a;
    }
    // kickaim: the camera's tilt (the flat kick's front is the view's yaw: no yaw tilt there).
    const Tilt tilt       = aimTilt(yaw, yaw, pitch);
    a.tiltPitch           = tilt.pitch;
    a.tiltYaw             = tilt.yaw;
    const float tiltRad   = glm::radians(tilt.pitch);
    const float torso     = za::clamp(vr_flat_kick_aim_torso.value, 0.f, 1.f);
    const float bottom    = player->v.absmin[2];
    const auto  reachable = [bottom](float z) { return za::clamp(z, bottom + aimLowest, bottom + aimMax()); };
    // (Looking down: as low as the tilt brings the foot, a body on the floor in reach.)
    const float lowest = tilt.pitch > 0.f ? za::max(aimFloor, aimLowest - pathReach * za::sin(tiltRad)) : aimLowest;
    // (Nothing there: his own box's vr_flat_kick_aim_own share; kickaim2 raised the targets' share alone.)
    a.z = reachable(bottom + (player->v.absmax[2] - bottom) * za::clamp(vr_flat_kick_aim_own.value, 0.f, 1.f));
    const glm::vec3 org = geom::vec(player->v.origin);
    // (The cone's axis: the level look (kickdisarm2: narrowed to vr_flat_kick_aim_cone 25), turned by the tilt's yaw.)
    const glm::vec3 fwd = levelFwdOf(yaw + tilt.yaw);
    // (kickaim2: range 0 is the sweep's own reach plus the margin: nothing aimed at that the kick cannot meet.)
    const float range   = vr_flat_kick_aim_range.value > 0.f
                              ? za::clamp(vr_flat_kick_aim_range.value, 0.f, 400.f)
                              : sweepFar(player, yaw) + za::clamp(vr_flat_kick_aim_margin.value, 0.f, 64.f);
    const float cosCone = za::cos(glm::radians(za::clamp(vr_flat_kick_aim_cone.value, 0.f, 90.f)));
    float       best    = 1e9f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == player)
        {
            continue;
        }
        const int  solid   = static_cast<int>(e->v.solid);
        const bool monster = (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        if ((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX) ||
            (monster ? e->v.health <= 0.f : static_cast<int>(e->v.takedamage) == DAMAGE_NO))
        {
            continue;
        }
        // (Within a leg's reach in height: its box over his feet and under his eyes.)
        if (e->v.absmax[2] < bottom + lowest || e->v.absmin[2] > bottom + aimMax())
        {
            continue;
        }
        glm::vec3 d        = 0.5f * (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) - org;
        d.z                = 0.f;
        const float centre = glm::length(d);
        const float radius = 0.5f * za::max(e->v.absmax[0] - e->v.absmin[0], e->v.absmax[1] - e->v.absmin[1]);
        const float dist   = za::max(0.f, centre - radius);
        if (dist > range || dist >= best || (centre > 1.f && glm::dot(d / centre, fwd) < cosCone))
        {
            continue;
        }
        best     = dist;
        a.found  = true;
        a.target = i;
        a.dist   = dist;
        a.z      = reachable(e->v.absmin[2] + (e->v.absmax[2] - e->v.absmin[2]) * torso);
    }
    // kickaim: the foot's line from the hip (pathReach long, to the height above plus vr_flat_kick_aim_up) turned by
    // the tilt's pitch; the height it then goes for. (No tilt: the height as it was.)
    // mpgame: looking up it follows the camera (Camera Up Share) up to Aim: Highest.
    a.z = tiltedZ(a.z, org.z, bottom, tilt.pitch);
    return a;
}

GameReport& gameReport()
{
    return blow.get().report;
}

bool gameKicking()
{
    return blow.get().kicking;
}

void setGameKicking(bool on, bool jump)
{
    blow.get().kicking  = on;
    blow.get().gameJump = on && jump;
    if (on)
    {
        blow.get().report.jump = blow.get().gameJump;
    }
}

Physical physical(const edict_s* player)
{
    const auto* pose = server::impulseKick(player);
    if (!pose)
        return {};
    const auto& k   = *pose;
    const float len = glm::length(k.hip);
    if (!(len > 0.f && len <= 13.f && VrKick::inReach(k.foot)))
        return {};
    Physical leg;
    leg.active        = true;
    leg.power         = za::clamp(len / 8.f, 0.f, 1.55f);
    leg.dir           = k.hip / len;
    const float floor = player->v.absmin[2] + 1.f;
    leg.to            = glm::vec3{player->v.origin[0], player->v.origin[1], floor} + k.foot;
    leg.from          = leg.to - leg.dir * 16.f;
    leg.from.z        = za::max(floor + 1.f, leg.from.z);
    auto*      pass   = const_cast<edict_t*>(player);
    const auto wall   = worldtrace::serverLine(geom::vec(player->v.origin), leg.to, pass);
    if (wall.startsolid || wall.fraction < 1.f)
        leg.to = geom::vec(wall.endpos);
    leg.from = geom::vec(worldtrace::serverLine(leg.to, leg.from, pass).endpos);
    return leg;
}

bool pushFoot(const Contact& hit, const glm::vec3& dir, float speed)
{
    if (!hit.prop || speed <= 0.f ||
        !box3d::push(EDICT_NUM(hit.ent), hit.point, dir * speed, za::max(0.f, vr_flat_blow_prop_mass.value)))
        return false;
    if (vr_flatplay_debug.value)
        Con_Printf("flatkick: foot pushed %s at %.1f u/s\n", PR_GetString(EDICT_NUM(hit.ent)->v.classname), speed);
    return true;
}

int trackedFlags(const edict_s* player)
{
    const auto* pose = server::impulseKick(player);
    return pose ? pose->flags : 0;
}
float blowYaw(const edict_s* player, float viewYaw)
{
    const auto* pose   = server::impulseKick(player, &viewYaw);
    const int   sector = pose ? pose->flags >> 4 : 0;
    return sector ? viewYaw + float(sector - 8) * 15.f : viewYaw;
}

bool jumpKick(const edict_s* player)
{
    if (server::impulseKick(player))
        return false;
    if (const VrMove* m = server::clientMove(player); m && (m->kick.flags & VrKick::active))
        return (m->kick.flags & VrKick::jump) != 0;
    return player && !(static_cast<int>(player->v.flags) & FL_ONGROUND);
}

float trackedStaminaMul(const edict_s* player)
{
    return trackedFlags(player) ? za::clamp(vr_bodytrack_slime_stamina.value, 0.f, 10.f) : 1.f;
}

float gameStaminaMul(const edict_s* player)
{
    return !blow.get().kicking ? 1.f
                               : za::max(0.f, vr_flat_kick_stamina.value) * trackedStaminaMul(player) *
                                     (blow.get().gameJump ? za::max(0.f, vr_flat_kick_jump_stamina.value) : 1.f);
}

float gamePushMul()
{
    return !blow.get().kicking ? 1.f
                               : za::max(0.f, vr_flat_kick_push.value) *
                                     (blow.get().gameJump ? za::max(0.f, vr_flat_kick_jump_push.value) : 1.f);
}

float gameDamageMul()
{
    return !blow.get().kicking ? 1.f
                               : za::max(0.f, vr_flat_kick_damage.value) *
                                     (blow.get().gameJump ? za::max(0.f, vr_flat_kick_jump_damage.value) : 1.f);
}

FlatScale flatScale(bool kick)
{
    if (kick)
    {
        return {.damage    = za::max(0.f, vr_flat_kick_scale_damage.value),
                .knockdown = za::max(0.f, vr_flat_kick_scale_knockdown.value)};
    }
    return {.stamina   = za::max(0.f, vr_flat_shove_scale_stamina.value),
            .push      = za::max(0.f, vr_flat_shove_scale_push.value),
            .damage    = za::max(0.f, vr_flat_shove_scale_damage.value),
            .knockdown = za::max(0.f, vr_flat_shove_scale_knockdown.value)};
}

bool gameFlatBlow()
{
    return blow.get().flatBlow;
}

void setGameFlatBlow(bool on)
{
    blow.get().flatBlow = on;
}

float testRunSpeed(const edict_s* player)
{
    return ht.on && ht.run > 0.f && player && player == progs::loopbackPlayer(ht.seat) ? ht.run : 0.f;
}

FootBlow& gameFoot()
{
    return blow.get().foot;
}

float gameStrikeSpeed()
{
    return za::max(0.f, vr_flat_kick_strike_speed.value) *
           (blow.get().gameJump ? za::max(0.f, vr_flat_kick_jump_push.value) : 1.f);
}

Contact contact(const edict_s* player, const glm::vec3& from, const glm::vec3& to, float radius, bool strike)
{
    Contact         c;
    const glm::vec3 d   = to - from;
    const float     len = glm::length(d);
    if (len < 1e-3f || !sv.active)
    {
        return c;
    }
    const glm::vec3 dir = d / len;
    const glm::vec3 end = to + dir * radius; // (the foot's front: its centre goes to `to`)
    // The world and the brush entities (a door, a breakable): the line's own trace (Quake's boxes of the rest left out:
    // a prop's is its pickup box, not its shape).
    vec3_t a, b;
    geom::store(from, a);
    geom::store(end, b);
    // The animation preview only needs solid surfaces. A real strike also meets the same shot targets as a punch,
    // including wall torches that are deliberately non-solid to players.
    constexpr int melee = MOVE_HITMODEL | (static_cast<int>(hitmodel::Class::Melee) << MOVE_HITMODEL_CLASS_SHIFT);
    const trace_t tr = SV_Move(a, vec3_origin, vec3_origin, b, strike ? melee : MOVE_NOMONSTERS, const_cast<edict_t*>(player));
    float best = 1e30f;
    if (!tr.allsolid && tr.fraction < 1.f)
    {
        const bool solid = !tr.ent || tr.ent == qcvm->edicts || static_cast<int>(tr.ent->v.solid) == SOLID_BSP;
        // The monster sweep owns living targets. Prop pickup boxes are not physical contact surfaces.
        c.hit = solid || (tr.ent->v.takedamage && progs::fieldFloatOr(tr.ent, progs::fields().vr_shot_radius, 0.f) > 0.f);
        c.prop = !solid && c.hit;
        if (c.hit || !box3d::isBox3DProp(NUM_FOR_EDICT(tr.ent)))
            best = tr.fraction * (len + radius);
        c.ent    = tr.ent ? NUM_FOR_EDICT(tr.ent) : 0;
        c.point  = geom::vec(tr.endpos);
        c.normal = geom::vec(tr.plane.normal);
    }
    // A loose prop's mesh (box3d's hull), when nearer.
    box3d::PropHit ph;
    if (box3d::castProps(from, end, player ? NUM_FOR_EDICT(const_cast<edict_t*>(player)) : 0, ph, strike ? radius : 0.f) &&
        ph.num > 0 && ph.fraction * (len + radius) < best)
    {
        best     = ph.fraction * (len + radius);
        c.hit    = true;
        c.prop   = true;
        c.ent    = ph.num;
        c.point  = ph.point;
        c.normal = glm::length(ph.normal) > 1e-3f ? glm::normalize(ph.normal) : -dir;
    }
    if (c.hit)
    {
        c.dist = best;
        c.stop = za::clamp((best - radius) / len, 0.f, 1.f);
    }
    if (strike && vr_flatplay_debug.value >= 2.f)
        Con_Printf("foot strike: %.1f %.1f %.1f to %.1f %.1f %.1f met %s at %.1f %.1f %.1f\n",
                   from.x,
                   from.y,
                   from.z,
                   to.x,
                   to.y,
                   to.z,
                   c.hit ? PR_GetString(EDICT_NUM(c.ent)->v.classname) : "nothing",
                   c.point.x,
                   c.point.y,
                   c.point.z);
    return c;
}

void footPath(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to)
{
    const VrMove* move = server::clientMove(player);
    resolveFootPath(player, yaw, aimZ, move ? &move->kick : nullptr, from, to);
}

void footPathEstimate(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to)
{
    // (pathHipUnder, pathReach.)
    const glm::vec3 org   = geom::vec(player->v.origin);
    constexpr float reach = pathReach;
    from                  = org - kickUp * pathHipUnder;
    const float dz = za::clamp(aimZ + za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f) - from.z, -0.6f * reach, 0.9f * reach);
    to = from + levelFwdOf(yaw) * za::sqrt(za::max(0.f, reach * reach - dz * dz)) + kickUp * dz;
}

int pushProps(const glm::vec3& from, const glm::vec3& to, const glm::vec3& across, float speed, float mass, int& first)
{
    first             = 0;
    const glm::vec3 d = to - from;
    if (glm::length(d) < 1e-3f || speed <= 0.f)
    {
        return 0;
    }
    const glm::vec3 dir = glm::normalize(d);
    int             pushed[3]{0, 0, 0};
    int             count = 0;
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 side = across * static_cast<float>(i - 1);
        if (i != 1 && glm::length(across) < 1e-3f)
        {
            continue;
        }
        box3d::PropHit ph;
        if (!box3d::castProps(from + side, to + side, 0, ph) || ph.num <= 0 || ph.num == pushed[0] ||
            ph.num == pushed[1] || ph.num == pushed[2])
        {
            continue;
        }
        // A shape cast does not include BSP walls, including those between a side sample and the prop.
        const auto wall = worldtrace::serverLine(from + side, ph.point);
        if (wall.allsolid || wall.fraction < 1.f)
            continue;
        // (A monster's ragdoll, down or staggering, is the blow's own to push: VR_Bash_Hit.)
        if (static_cast<int>(EDICT_NUM(ph.num)->v.flags) & (FL_MONSTER | FL_CLIENT))
        {
            continue;
        }
        if (box3d::push(EDICT_NUM(ph.num), ph.point, dir * speed, za::max(0.f, mass)))
        {
            pushed[i] = ph.num;
            first     = first ? first : ph.num;
            count++;
            if (vr_flatplay_debug.value)
            {
                Con_Printf("flat blow: prop %d (%s, %.1f kg) pushed at %.0f u/s by %.0f kg\n",
                           ph.num,
                           PR_GetString(EDICT_NUM(ph.num)->v.classname),
                           box3d::propMass(EDICT_NUM(ph.num)),
                           speed,
                           mass);
            }
        }
    }
    return count;
}


extern constexpr Host
    operations{.sampleAim     = pose::sampleAim,
               .contact       = pose::hostedContact,
               .holdMeets     = pose::holdMeets,
               .holdLanding   = pose::holdLanding,
               .groundBelow   = pose::groundBelow,
               .ready         = pose::ready,
               .testFrame     = pose::testFrame,
               .testShots     = pose::testShots,
               .startKickTest = pose::startKickTest,
               .startHitTest  = pose::startHitTest,
               .spotPrint     = spotPrint,
               .aimHeights    = aimHeights,
               .sampleMarker  = sampleMarker,
               .lastKick      = []() -> const GameReport& { return gameReport(); },
               .lastStomp     = []() -> const StompReport& { return stompReport(); }};
} // namespace qvr::flatkick
