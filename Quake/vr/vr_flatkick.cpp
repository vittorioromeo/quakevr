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
#include "world.h"
#include "console.h"
#include "client.h"
#include "render.h"
#include "Zancle/Base/IntTypes.hpp"
#include "vr_box3d.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_weapon_ids.h"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatkick
{
namespace
{

constexpr glm::vec3 kickUp{0.f, 0.f, 1.f};
// The kick's reach in height (the foot's aim, units over the kicker's box bottom): a leg reaches no higher, no lower.
constexpr float aimLowest = 10.f;
constexpr float aimHighest = 50.f;

// The kicking leg's chain is solved this share short of straight (its length times its stretch): the knee keeps a little
// bend, on its own side, and never pops through.
constexpr float straightShare = 0.985f;

// The kick's parts' times (seconds), vr_flat_kick_anim_speed times faster. Two chained motions (flatkick2, his words
// 2026-12-01: "knee gets raised up to the torso, and then I extend the leg and kick"): the chamber, then the extension,
// which starts `handoff` of the chamber's time before the chamber ends (a combo: one flows into the other); then the
// hold, the retraction (back to the chamber) and the recovery (the foot down).
struct Times
{
    float chamber, extend, hold, retract, recover, handoff;
    [[nodiscard]] float extendStart() const { return chamber * (1.f - handoff); }
    [[nodiscard]] float impact() const { return extendStart() + extend; }
    [[nodiscard]] float retractStart() const { return impact() + hold; }
    [[nodiscard]] float recoverStart() const { return za::max(chamber, retractStart() + retract); }
    [[nodiscard]] float total() const { return recoverStart() + recover; }
};

[[nodiscard]] Times times(float speed)
{
    const float k = 1.f / (za::clamp(vr_flat_kick_anim_speed.value, 0.25f, 4.f) * za::clamp(speed, 0.1f, 1.f));
    return {za::clamp(vr_flat_kick_chamber_time.value, 0.02f, 1.f) * k, za::clamp(vr_flat_kick_extend_time.value, 0.02f, 1.f) * k,
        za::clamp(vr_flat_kick_hold_time.value, 0.f, 1.f) * k, za::clamp(vr_flat_kick_retract_time.value, 0.02f, 1.f) * k,
        za::clamp(vr_flat_kick_recover_time.value, 0.02f, 1.f) * k, za::clamp(vr_flat_kick_handoff.value, 0.f, 0.8f)};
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

// Where the kick is: the leg's way from standing to the chamber (c) and from the chamber to out (e); the body's (the
// trunk, the hands, the view) on their own curves: into the chamber (bc) and into the extension (be); and the impact's
// jolt (j, 0..1, after the leg reaches out). A body amount is mix(bc * its chamber value, its extension value, be).
struct Phase
{
    float c{0.f}, e{0.f}, bc{0.f}, be{0.f}, j{0.f};
    [[nodiscard]] float body(float chamberValue, float extendValue) const { return glm::mix(bc * chamberValue, extendValue, be); }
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
    int blocked{0};         // presses refused by flatplay::blowBlocked (crouching, lying down, ...)
    // The drawn leg as posed through this kick (legPosed; the report and vr_flat_kick_test):
    float kneeRise{0.f};    // the knee's highest over the hip in the chamber, a share of the thigh
    float bendMin{1e9f};    // the knee's least way off the hip-to-foot line to its bend's side (units; over 0: the right way)
    float stretchMax{0.f};  // the longest of the thigh and the shin over its own length
    bool footSeen{false};   // the foot at full extension (the first frame from the impact) on the view:
    float footX{0.f}, footY{0.f}; // ... -1..1 from the centre to the edges (y up)
    float footZ{0.f};       // ... its height (the world)
    bool extended{false};   // the leg at full extension (the first frame from the impact, whatever the camera; kick2h):
    float footYaw{0.f};     // ... the hip-to-foot line's level yaw off the view's (degrees, + to his left)
    float bodyYaw{0.f};     // ... the body's yaw off the view then (the long gun's stance turn, flatsight::stanceYaw)
    float speed{1.f};       // its animation's speed, set at the press (kickhit: flatplay::tiredSpeed, low stamina's)
    // kickhit: the foot's path as drawn (leg, its last frame; footPath, the game's): the hip and the full extension off
    // the player's origin; and the foot stopped at a wall or a prop (contact) through this kick.
    bool pathSeen{false};
    glm::vec3 hipOff{0.f}, extOff{0.f};
    bool stopped{false};
    float stopGap{0.f};     // ... the foot's centre from the surface met at full extension (units)
    int stopEnt{-1};        // ... what it met (0 the world)
};

[[nodiscard]] Kick& st()
{
    return seat::part<Kick>(seat::current(), seat::Part::FlatKick);
}

// The kick's parts as it plays (its own speed, low stamina's).
[[nodiscard]] Times times()
{
    return times(st().speed);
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
    const float t = static_cast<float>(vr_gametime - k.at);
    // The chamber's share (`ease` into it): up over the chamber, held through the extension, down over the recovery.
    const auto chambered = [&w, t](float ease) {
        if(t < w.chamber)
        {
            return easeOut(t / w.chamber, ease);
        }
        return t < w.recoverStart() ? 1.f : 1.f - easeInOut((t - w.recoverStart()) / w.recover, vr_flat_kick_recover_ease.value);
    };
    // The extension's: out from its start (the hand-off), held, back over the retraction.
    const auto extended = [&w, t](float ease) {
        if(t < w.extendStart())
        {
            return 0.f;
        }
        if(t < w.impact())
        {
            return easeOut((t - w.extendStart()) / w.extend, ease);
        }
        return t < w.retractStart() ? 1.f : 1.f - easeInOut((t - w.retractStart()) / w.retract, vr_flat_kick_retract_ease.value);
    };
    p.c = chambered(vr_flat_kick_chamber_ease.value);
    p.e = extended(vr_flat_kick_extend_ease.value);
    p.bc = chambered(vr_flat_kick_body_chamber_ease.value);
    p.be = extended(vr_flat_kick_body_extend_ease.value);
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

// The player's origin as drawn (the avatar's legs are posed off it).
[[nodiscard]] glm::vec3 drawnOrigin()
{
    return geom::vec(cl_entities[cl.viewentity].origin);
}

// The kick at or past its full extension (its impact's time).
[[nodiscard]] bool t0Impact(const Kick& k)
{
    return static_cast<float>(vr_gametime - k.at) >= times(k.speed).impact();
}

// The seat whose player is `player` (the local one's: seat 0 with one seat), null if none draws him (a client's).
[[nodiscard]] const Kick* kickOf(const edict_t* player)
{
    if(!player)
    {
        return nullptr;
    }
    int s = seat::seatOfPlayer(NUM_FOR_EDICT(const_cast<edict_t*>(player)));
    if(s < 0 && player == progs::localPlayer())
    {
        s = 0;
    }
    return s >= 0 ? &seat::part<Kick>(seat::at(s), seat::Part::FlatKick) : nullptr;
}

GameReport report; // seat-shared: the game's last kick (the server's; the tests read it)
bool kicking = false; // seat-shared: while the game's VR_FlatKick runs (one call, on the server)
bool flatBlow = false; // seat-shared: while a flat blow lands (VR_FlatShove's VR_Bash_Land, on the server)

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
    Con_Printf("flatkick: running %d sent %d kicks %d leg %d aim %s %.1f; phase c %.2f e %.2f body %.2f %.2f j %.2f\n",
        k.running ? 1 : 0, k.sent ? 1 : 0, k.kicks, k.side, k.aimFound ? "found" : "none", k.aimZ, p.c, p.e, p.bc, p.be, p.j);
    Con_Printf("flatkick: drawn leg: knee rise %.2f of the thigh, bend side min %.1f, longest bone x%.3f, foot on screen %s %.2f %.2f "
               "(z %.1f)\n",
        k.kneeRise, k.bendMin < 1e8f ? k.bendMin : 0.f, k.stretchMax, k.footSeen ? "at" : "unseen", k.footX, k.footY, k.footZ);
    Con_Printf("flatkick: the hip-to-foot line at full extension %.1f deg off the view (the body %.1f off it)\n", k.footYaw, k.bodyYaw);
    const GameReport& r = report;
    Con_Printf("flatkick: game kicks %d shoves %d aim z %.1f torso %.1f target %d hits %d push %.2f stamina %.1f chance %.3f\n",
        r.kicks, r.shoves, r.aimZ, r.torsoZ, r.target, r.hits, r.push, r.stamina, r.chance);
}

// ---- vr_flat_kick_test ----------------------------------------------------------------------------------------------
// A grunt put fresh ahead of him (vrtesthall, god, notarget) for every blow: kicks against two-handed shoves (both hands
// empty). 1) the push: vr_knockdown 0, KT_PUSH of each, the grunt's speed just after it (the kick's faster); 2) the
// stamina the game asks of each (the kick's vr_flat_kick_stamina times the shove's) and the kick's aim (the grunt's
// torso height, at it); 3) the knockdowns: vr_knockdown 1, the server's random numbers seeded alike, KT_ROLLS of each
// (the kick's more); 4) a kick with nothing in front (its aim at his own torso height); 5) the first kick as drawn
// (flatkick2): the knee high at the chamber's peak, bending the right way, no bone past the stretch limit, the foot near
// the middle of his view at full extension. `vr_flat_kick_test shots`: six screenshots through the second kick seen from
// his side (vr_flat_orbit) and six through the third in his own eyes (testShots; his review). Each wait is a condition
// (the monster there, the game's blow counted, its frames watched); a blow that never lands in testGiveUp frames is a
// FAIL "timed out". Ends "flat_kick_test: N passed, M failed".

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
    Gate,      // the states that stop a blow (gateStep)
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
    float chanceSum[2]{0.f, 0.f}; // the knockdown rolls' chances (VR_Knockdown_Try's), summed
    float stamina[2]{0.f, 0.f};
    float push[2]{0.f, 0.f};
    float aimZ{0.f}, torsoZ{0.f}, wantZ{0.f};
    int aimTarget{0};
    Kick drawn;                  // the first kick as drawn (its legPosed measures, his own view: no orbit)
    int gate{0};                 // gateStep's step
    int kicksWas{0}, blockedWas{0};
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
    // (The chance itself, not the falls counted: the seeded draws are not the same ones for both series once anything else
    // on the server draws in between: 8/16 against 9/16 was seen at 0.70 against 0.40, flatkick2.)
    const float kickChance = t.chanceSum[0] / rollTrials;
    const float shoveChance = t.chanceSum[1] / rollTrials;
    const float wantChance = za::min(1.f, shoveChance * za::clamp(vr_flat_kick_knockdown.value, 0.f, 20.f));
    Con_Printf("flat_kick_test: knockdown chance kick %.3f shove %.3f (want %.3f)\n", kickChance, shoveChance, wantChance);
    testCheck(shoveChance > 0.f && kickChance > shoveChance && za::abs(kickChance - wantChance) < 0.01f,
        "the kick's knockdown chance is vr_flat_kick_knockdown (1.75) times the shove's");
    Con_Printf("flat_kick_test: aim z %.1f, the grunt's torso %.1f (want %.1f), target %d\n", t.aimZ, t.torsoZ, t.wantZ, t.aimTarget);
    testCheck(t.aimTarget > 0 && za::abs(t.aimZ - t.wantZ) < 0.5f && za::abs(t.torsoZ - t.wantZ) < 0.5f,
        "the kick aims at the grunt's torso height");
    // The drawn leg (flatkick2): the chamber high, the knee bending its way, the stretch within its limit, the foot near
    // the middle of his view at full extension.
    const Kick& d = t.drawn;
    const float limit = za::clamp(vr_flat_kick_stretch.value, 1.f, 1.5f);
    Con_Printf("flat_kick_test: drawn leg: knee rise %.2f of the thigh at the chamber, bend side min %.1f, longest bone x%.3f "
               "(limit x%.2f), foot on screen %s %.2f %.2f (z %.1f, aim %.1f)\n",
        d.kneeRise, d.bendMin < 1e8f ? d.bendMin : 0.f, d.stretchMax, limit, d.footSeen ? "at" : "unseen", d.footX, d.footY, d.footZ, t.aimZ);
    testCheck(d.kneeRise >= 0.6f, "the knee rises high at the chamber's peak (over 0.6 of the thigh above the hip: up to the chest)");
    testCheck(d.stretchMax > 0.f && d.bendMin < 1e8f && d.bendMin > 0.f,
        "the knee bends the right way (above the hip-to-foot line) through the chamber and the extension");
    testCheck(d.stretchMax > 0.f && d.stretchMax <= limit + 0.005f, "no leg bone longer than the stretch limit");
    testCheck(d.footSeen && za::abs(d.footY) < 0.3f && za::abs(d.footX) < 0.6f,
        "at full extension the foot is near the middle of the screen (within 0.3 of the half-height)");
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

// The pictures (`shots`): six through the second kick from his side (vr_flat_orbit), six through the third in his own
// eyes (the first-person view he plays in): halfway up, the chamber's peak (the hand-off), halfway out, full extension,
// halfway back, halfway down.
void testShots()
{
    KickTest& t = kt;
    // (Not the first kick's: the console is still going up through it.)
    if(!t.shots || t.series != 0 || (t.trial != 1 && t.trial != 2) || !st().running)
    {
        return;
    }
    const Times w = times();
    const float at[] = {w.chamber * 0.5f, w.extendStart(), w.extendStart() + w.extend * 0.5f, w.impact(),
        w.retractStart() + w.retract * 0.5f, w.recoverStart() + w.recover * 0.5f};
    const float since = static_cast<float>(vr_gametime - st().at);
    while(t.shot < static_cast<int>(sizeof(at) / sizeof(at[0])) && since >= at[t.shot])
    {
        Cbuf_AddText("screenshot\n");
        t.shot++;
    }
}

// 6) The states that stop a blow (flatplay::blowBlocked; his words 2026-12-01): crouched (+flatcrouch), the kick refused
// and the shove not; lying down (vr_prone_toggle), both refused. Each step waits on its state (eased in), then presses
// both and looks 3 frames later; then lets go and waits for him to stand.
void gateStep(KickTest& t)
{
    const Kick& k = st();
    const bool shoves = flatplay::shoving(HAND_OFF) || flatplay::shoving(HAND_MAIN);
    const auto press = [&t, &k] {
        t.kicksWas = k.kicks;
        t.blockedWas = k.blocked;
        Cbuf_AddText("vr_flat_kick_now; vr_flat_shove_now\n");
        t.gate++;
        t.frames = 0;
    };
    const auto next = [&t](const char* text) {
        Cbuf_AddText(text);
        t.gate++;
        t.frames = 0;
    };
    switch(t.gate)
    {
        case 0:
            next("+flatcrouch\n");
            return;
        case 1:
            if(t.frames >= 3 && flatplay::crouchHeld() && flatplay::crouchRatio() > 0.5f && !shoves && !busy())
            {
                press();
                return;
            }
            break;
        case 2:
            if(t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while crouching");
                testCheck(shoves, "the shove still works while crouching");
                next("-flatcrouch\n");
            }
            return;
        case 3:
            if(!shoves && flatplay::crouchRatio() < 0.05f)
            {
                next("vr_prone_toggle\n");
                return;
            }
            break;
        case 4:
            if(flatplay::proneRatio() > 0.95f)
            {
                press();
                return;
            }
            break;
        case 5:
            if(t.frames >= 3)
            {
                testCheck(k.kicks == t.kicksWas && k.blocked > t.blockedWas, "no kick while lying down");
                testCheck(!shoves && flatplay::blowBlocked(false) != nullptr, "no shove while lying down");
                next("vr_prone_toggle\n");
            }
            return;
        case 6:
            if(flatplay::proneRatio() < 0.01f)
            {
                t.stage = Stage::Done;
                return;
            }
            break;
        default:
            t.stage = Stage::Done;
            return;
    }
    if(t.frames > testGiveUp)
    {
        testCheck(false, va("timed out (the blow states' step %d)", t.gate));
        t.stage = Stage::Done;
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
                // (`shots`: the second kick seen from his side, the third in his eyes; testShots.)
                if(t.shots && t.series == 0 && t.trial >= 1)
                {
                    Cbuf_AddText(t.trial == 1 ? "vr_flat_orbit 90 80 6\n" : "vr_flat_orbit\n");
                    t.shot = 0;
                }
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
                    t.stage = Stage::Gate;
                    t.frames = 0;
                    t.gate = 0;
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
                if(t.series == 0 && t.trial == 0)
                {
                    t.drawn = st(); // (the first kick as drawn, in his own view: the measures legPosed kept)
                }
                if(t.series > 1 && rolled)
                {
                    t.downs[i]++;
                }
                if(t.series == 2 || t.series == 3)
                {
                    t.chanceSum[i] += report.chance;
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
        case Stage::Gate:
            gateStep(t);
            break;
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

// ---- vr_flat_kick_aim_test (kick2h) ---------------------------------------------------------------------------------
// The kick straight ahead whatever the hands hold (his words 2026-12-01: in the two-handed stance "it goes too far
// outwards to the right"). vrtesthall, nothing ahead; a kick each with both hands empty (impulse 81: both drop), the axe in
// the main hand (impulse 152: one-handed, no stance) and the super shotgun in it (impulse 155: the two-handed stance, the
// body turned off the view). Each waits on its hands (the weapon there, the stance fully in or out), kicks, and checks the
// hip-to-foot line at full extension within aimYawMost degrees of the view's forward (and, in the stance, the body turned:
// the case it is for). `shots`: a screenshot from above at each full extension (vr_flat_orbit). Ends
// "flat_kick_aim_test: N passed, M failed"; a wait that never ends in testGiveUp frames is a FAIL "timed out".

struct AimCase
{
    const char* name;
    const char* setup;
    int wid;     // the main hand's weapon (STAT_QVR_WEAPON); -1: both hands empty
    bool stance; // the two-handed stance turns the body
};

constexpr AimCase aimCases[] = {
    {"no weapon", "impulse 81\n", -1, false},
    {"one-handed (axe)", "impulse 152\n", WID_AXE, false},
    {"two-handed stance (super shotgun)", "impulse 155\n", WID_SUPER_SHOTGUN, true},
};
constexpr int aimCaseCount = static_cast<int>(sizeof(aimCases) / sizeof(aimCases[0]));
constexpr float aimYawMost = 4.f;   // degrees off the view's forward at most (the foot's own vr_flat_kick_foot_out ~1.5)
constexpr float aimStanceLeast = 5.f; // degrees the stance turns the body at least (its case's own check)

enum class AimStage
{
    Wait,   // the map
    Setup,  // the case's hands asked for
    Ready,  // ... until they are so, the stance in or out
    Kick,   // the kick asked until it starts
    Extend, // ... until full extension
    Back,   // ... until it is over
    Done
};

struct AimTest
{
    bool on{false};
    bool shots{false};
    AimStage stage{AimStage::Wait};
    int which{0};
    int frames{0};
    int total{0};
    int kicksWas{0};
    testkit::Tally tally;
};

AimTest aimTst; // seat-shared: a test's own (one at a time)

[[nodiscard]] bool aimHandsReady(const AimCase& c)
{
    const bool hands = c.wid < 0 ? flatsight::handEmpty(HAND_MAIN) && flatsight::handEmpty(HAND_OFF)
                                 : cl.stats[protocol::STAT_QVR_WEAPON] == c.wid && !flatsight::handEmpty(HAND_MAIN) && flatsight::handEmpty(HAND_OFF);
    return hands && (c.stance ? flatsight::stanceRaw() >= 1.f : flatsight::stanceRaw() <= 0.f);
}

void aimTestStep(AimTest& t)
{
    const AimCase& c = aimCases[t.which];
    const Kick& k = st();
    t.frames++;
    switch(t.stage)
    {
        case AimStage::Wait:
            if(sv.active && cls.signon == SIGNONS && progs::localPlayer())
            {
                t.stage = AimStage::Setup;
                t.frames = 0;
            }
            return;
        case AimStage::Setup:
            Cbuf_AddText(c.setup);
            t.stage = AimStage::Ready;
            t.frames = 0;
            return;
        case AimStage::Ready:
            // (A few frames for the hands' own ease after the weapon and the stance are there.)
            if(t.frames >= 3 && aimHandsReady(c) && !busy() && !flatplay::shoving(HAND_OFF) && !flatplay::shoving(HAND_MAIN))
            {
                if(t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit 180 50 -90 65\n");
                }
                t.kicksWas = k.kicks;
                t.stage = AimStage::Kick;
                t.frames = 0;
                return;
            }
            break;
        case AimStage::Kick:
            if(k.kicks != t.kicksWas)
            {
                t.stage = AimStage::Extend;
                t.frames = 0;
                return;
            }
            Cbuf_AddText("vr_flat_kick_now\n"); // (asked each frame until it takes)
            break;
        case AimStage::Extend:
            if(k.extended)
            {
                Con_Printf("flat_kick_aim_test: %s: the foot %.1f deg off the view's forward at full extension (the body %.1f off it, "
                           "main hand weapon %d)\n",
                    c.name, k.footYaw, k.bodyYaw, cl.stats[protocol::STAT_QVR_WEAPON]);
                const bool ok = za::abs(k.footYaw) <= aimYawMost;
                if(t.tally.check(ok, "flat_kick_aim_test", va("%s: the kick goes straight ahead (within %g deg)", c.name, aimYawMost)))
                {
                    Con_Printf("flat_kick_aim_test: PASS %s: the kick goes straight ahead\n", c.name);
                }
                if(c.stance &&
                    t.tally.check(za::abs(k.bodyYaw) >= aimStanceLeast, "flat_kick_aim_test", va("%s: the stance turns the body", c.name)))
                {
                    Con_Printf("flat_kick_aim_test: PASS %s: the stance turns the body\n", c.name);
                }
                if(t.shots)
                {
                    Cbuf_AddText("screenshot\n");
                }
                t.stage = AimStage::Back;
                t.frames = 0;
                return;
            }
            break;
        case AimStage::Back:
            if(!busy())
            {
                if(t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit\n");
                }
                t.which++;
                t.stage = t.which < aimCaseCount ? AimStage::Setup : AimStage::Done;
                t.frames = 0;
                return;
            }
            break;
        case AimStage::Done:
            return;
    }
    if(t.frames > testGiveUp)
    {
        t.tally.check(false, "flat_kick_aim_test", va("%s: timed out (stage %d)", c.name, static_cast<int>(t.stage)));
        t.stage = AimStage::Done;
    }
}

void aimTestFrame()
{
    AimTest& t = aimTst;
    if(!t.on)
    {
        return;
    }
    if(++t.total <= testGiveUp * 6)
    {
        aimTestStep(t);
    }
    else
    {
        t.tally.check(false, "flat_kick_aim_test", "timed out (the whole test)");
        t.stage = AimStage::Done;
    }
    if(t.stage == AimStage::Done)
    {
        if(t.shots)
        {
            Cbuf_AddText("vr_flat_orbit\n");
        }
        t.tally.verdict("flat_kick_aim_test");
        t.on = false;
    }
}

void aimTest_f()
{
    aimTst = AimTest{};
    aimTst.on = true;
    aimTst.shots = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "shots");
    Con_Printf("flat_kick_aim_test: started\n");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_flat_kick_now", kickNow_f);     // the kick key's kick, the console's way (tests)
    Cmd_AddCommand("vr_flat_kick_report", report_f);   // Debug > Reports
    Cmd_AddCommand("vr_flat_kick_test", kickTest_f);   // Debug > Tests
    Cmd_AddCommand("vr_flat_kick_aim_test", aimTest_f); // Debug > Tests (kick2h)
}

void press(const char* from)
{
    Kick& k = st();
    if(vr_flat_kick.value == 0.f || !flatplay::active())
    {
        return;
    }
    if(const char* why = flatplay::blowBlocked(true))
    {
        k.blocked++;
        if(vr_flatplay_debug.value)
        {
            Con_Printf("flatkick (%s): not while %s\n", from, why);
        }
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
    k.speed = flatplay::tiredSpeed(); // (kickhit: slower on low stamina; the blow lands as the slowed leg reaches out)
    const Times w = times();
    k.running = true;
    k.sent = false;
    k.at = vr_gametime;
    k.stopped = false;
    k.stopEnt = -1;
    k.ready = vr_gametime + za::max(za::clamp(vr_flat_kick_cooldown.value, 0.f, 5.f), w.total());
    k.side = vr_flat_kick_leg.value != 0.f ? 1 : 0;
    k.kicks++;
    k.kneeRise = 0.f;
    k.bendMin = 1e9f;
    k.stretchMax = 0.f;
    k.footSeen = false;
    k.extended = false;
    aimAtPress(k);
    if(vr_flatplay_debug.value)
    {
        Con_Printf("flatkick (%s): the %s leg, aim %s %.1f\n", from, k.side ? "right" : "left", k.aimFound ? "at" : "none", k.aimZ);
    }
}

void frame(bool on)
{
    testFrame();
    aimTestFrame();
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
    if(p.bc <= 0.f && p.be <= 0.f)
    {
        return;
    }
    const glm::vec3 fwd = levelFwdOf(cl.viewangles[YAW]);
    const glm::vec3 right{fwd.y, -fwd.x, 0.f};
    // (His words: in the chamber "pull my hands backwards a little bit", on the extension "pull my hands down even further".)
    const float back = p.body(za::clamp(vr_flat_kick_hands_back_chamber.value, -24.f, 24.f), za::clamp(vr_flat_kick_hands_back.value, -24.f, 24.f));
    const float down = p.body(za::clamp(vr_flat_kick_hands_down_chamber.value, -24.f, 24.f), za::clamp(vr_flat_kick_hands_down.value, -24.f, 24.f));
    const float apart = p.bc * za::clamp(vr_flat_kick_hands_apart.value, -12.f, 12.f);
    for(int h = 0; h < HAND_COUNT; h++)
    {
        s.pos[h] += -fwd * back - kickUp * down + right * (h == HAND_MAIN ? apart : -apart);
    }
}

bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch)
{
    const Kick& k = st();
    const Phase p = phase();
    const float length = thigh + shin;
    if(!k.running || side != k.side || p.c <= 0.f || length < 1.f)
    {
        return false;
    }
    // Straight ahead on the view's level frame, not the body's (kick2h, his words 2026-12-01: in the two-handed stance "it
    // goes too far outwards to the right"): a long gun's stance turns the hips and legs vr_flat_stance_turn (and
    // vr_flat_ads_turn sighted) off the view (flatsight::stanceYaw), and the leg went out along them. The torso aim
    // (torsoAim) is the view's too.
    const glm::vec3 fwd = levelFwdOf(cl.viewangles[YAW]);
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    const glm::vec3 out = (side == 0 ? left : -left) * za::clamp(vr_flat_kick_foot_out.value, -12.f, 12.f);
    // The chamber (his words: "my knee almost touches my chest"): the thigh up ahead vr_flat_kick_chamber_knee degrees
    // over level, the shin folded back vr_flat_kick_chamber_fold off its line, the foot under the knee.
    const float rise = glm::radians(za::clamp(vr_flat_kick_chamber_knee.value, -30.f, 80.f));
    const float shinAt = rise - glm::radians(za::clamp(vr_flat_kick_chamber_fold.value, 30.f, 170.f));
    const glm::vec3 thighDir = fwd * za::cos(rise) + kickUp * za::sin(rise);
    const glm::vec3 chamber = hip + thighDir * thigh + (fwd * za::cos(shinAt) + kickUp * za::sin(shinAt)) * shin + out;
    // Out: the leg reaching vr_flat_kick_reach of its length (over 1: stretched, within vr_flat_kick_stretch) to the
    // torso height it goes for, vr_flat_kick_aim_up over it.
    const float most = za::clamp(vr_flat_kick_stretch.value, 1.f, 1.5f);
    const float r = length * za::min(za::clamp(vr_flat_kick_reach.value, 0.5f, 1.5f), most * straightShare);
    const float wantZ = (k.aimFound ? k.aimZ : hip.z + length * za::clamp(vr_flat_kick_height.value, -0.5f, 1.f)) +
                        za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f);
    const float dz = za::clamp(wantZ - hip.z, -0.6f * r, 0.9f * r);
    glm::vec3 extended = hip + fwd * za::sqrt(za::max(0.f, r * r - dz * dz)) + kickUp * dz + out;
    // kickhit (his words 2026-12-01: "Kicking against geometry makes the foot go through, it should correctly stop at the
    // geometry"; "Kicking a large prop should also ... not go through its mesh"): the foot's way from the hip out stops
    // vr_flat_kick_foot_radius short of a wall or a prop's mesh it meets (the game's blow there is a melee hit: footPath).
    {
        Kick& km = st();
        const glm::vec3 base = drawnOrigin();
        km.pathSeen = true;
        km.hipOff = hip - base;
        km.extOff = extended - base;
        if(p.e > 0.f && sv.active)
        {
            const progs::ServerVm vm;
            const Contact c = contact(progs::localPlayer(), hip, extended, za::clamp(vr_flat_kick_foot_radius.value, 0.f, 16.f));
            if(c.hit)
            {
                extended = glm::mix(hip, extended, c.stop);
                if(t0Impact(km))
                {
                    km.stopped = true;
                    km.stopEnt = c.ent;
                    km.stopGap = glm::dot(extended - c.point, c.normal);
                }
            }
        }
    }
    target = glm::mix(target, glm::mix(chamber, extended, p.e), p.c);
    // The knee where the thigh points in the chamber, then up over the leg as it goes out (above the hip-to-foot line:
    // a front kick's, whatever the leg's angle).
    kneeDir = glm::normalize(glm::mix(kneeDir, glm::normalize(glm::mix(thighDir, kickUp, p.e)), p.c));
    // The stretch (his words: "some IK stretch ... to ensure that the kick actually reaches forward"): the thigh and the
    // shin lengthen alike as the foot goes past straightShare of the leg, up to vr_flat_kick_stretch.
    stretch = za::clamp(glm::length(target - hip) / (length * straightShare), 1.f, most);
    return true;
}

void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin)
{
    Kick& k = st();
    if(!k.running || side != k.side || thigh < 1e-3f || shin < 1e-3f)
    {
        return;
    }
    const Times w = times();
    const float t = static_cast<float>(vr_gametime - k.at);
    k.stretchMax = za::max(k.stretchMax, za::max(glm::distance(hip, knee) / thigh, glm::distance(knee, foot) / shin));
    if(t <= w.extendStart())
    {
        k.kneeRise = za::max(k.kneeRise, (knee.z - hip.z) / thigh);
    }
    // The knee's side: off the hip-to-foot line, towards that line's up (a front kick's knee is over it throughout).
    const glm::vec3 d = foot - hip;
    if(const float len = glm::length(d); phase().c >= 0.5f && len > 1e-3f)
    {
        const glm::vec3 dir = d / len;
        const glm::vec3 upSide = kickUp - dir * glm::dot(kickUp, dir);
        if(glm::length(upSide) > 1e-3f)
        {
            const glm::vec3 off = (knee - hip) - dir * glm::dot(knee - hip, dir);
            k.bendMin = za::min(k.bendMin, glm::dot(off, glm::normalize(upSide)));
        }
    }
    // The foot at full extension on his view (the frame's own: r_refdef), the first frame from the impact.
    if(!k.footSeen && t >= w.impact())
    {
        vec3_t f, r, u;
        AngleVectors(r_refdef.viewangles, f, r, u);
        const glm::vec3 to = foot - geom::vec(r_refdef.vieworg);
        const float ahead = glm::dot(to, geom::vec(f));
        const float tx = za::tan(glm::radians(r_refdef.fov_x * 0.5f));
        const float ty = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
        if(ahead > 1.f && tx > 1e-3f && ty > 1e-3f)
        {
            k.footSeen = true;
            k.footX = glm::dot(to, geom::vec(r)) / ahead / tx;
            k.footY = glm::dot(to, geom::vec(u)) / ahead / ty;
            k.footZ = foot.z;
        }
    }
    // Its way at full extension (kick2h): the hip-to-foot line against the view's forward, whatever the camera.
    if(!k.extended && t >= w.impact())
    {
        k.extended = true;
        k.footYaw = geom::yawDelta(geom::yawOf(foot - hip), cl.viewangles[YAW]);
        k.bodyYaw = flatsight::stanceYaw();
    }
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
    // (His words: in the chamber "slightly tilt my torso back", on the extension "tilt my torso back even further".)
    return -phase().body(za::clamp(vr_flat_kick_lean_chamber.value, -45.f, 45.f), za::clamp(vr_flat_kick_lean.value, -45.f, 45.f));
}

void view(float yaw, glm::vec3& angles, glm::vec3& shift)
{
    const Phase p = phase();
    if(p.bc <= 0.f && p.be <= 0.f && p.j <= 0.f)
    {
        return;
    }
    // A small move with the chamber, the snap with the extension, the jolt on the impact.
    const float follow = za::clamp(vr_flat_kick_cam_follow.value, 0.f, 2.f);
    const float rollSide = st().side == 1 ? 1.f : -1.f;
    const float pitch = p.body(za::clamp(vr_flat_kick_cam_chamber_pitch.value, -20.f, 20.f), za::clamp(vr_flat_kick_cam_pitch.value, -20.f, 20.f));
    const float back = p.body(za::clamp(vr_flat_kick_cam_chamber_back.value, -16.f, 16.f), za::clamp(vr_flat_kick_cam_back.value, -16.f, 16.f));
    const float down = p.body(za::clamp(vr_flat_kick_cam_chamber_down.value, -16.f, 16.f), za::clamp(vr_flat_kick_cam_down.value, -16.f, 16.f));
    angles.x += follow * pitch + p.j * za::clamp(vr_flat_kick_cam_impact_pitch.value, -20.f, 20.f);
    angles.z += follow * p.be * rollSide * za::clamp(vr_flat_kick_cam_roll.value, -20.f, 20.f);
    const glm::vec3 fwd = levelFwdOf(yaw);
    shift += -fwd * (follow * back + p.j * za::clamp(vr_flat_kick_cam_impact_back.value, -16.f, 16.f)) - kickUp * (follow * down);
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

bool gameFlatBlow()
{
    return flatBlow;
}

void setGameFlatBlow(bool on)
{
    flatBlow = on;
}

Contact contact(const edict_s* player, const glm::vec3& from, const glm::vec3& to, float radius)
{
    Contact c;
    const glm::vec3 d = to - from;
    const float len = glm::length(d);
    if(len < 1e-3f || !sv.active)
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
    const trace_t tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, const_cast<edict_t*>(player));
    float best = 1e30f;
    if(!tr.allsolid && tr.fraction < 1.f)
    {
        best = tr.fraction * (len + radius);
        c.hit = true;
        c.ent = tr.ent ? NUM_FOR_EDICT(tr.ent) : 0;
        c.point = geom::vec(tr.endpos);
        c.normal = geom::vec(tr.plane.normal);
    }
    // A loose prop's mesh (box3d's hull), when nearer.
    box3d::PropHit ph;
    if(box3d::castProps(from, end, player ? NUM_FOR_EDICT(const_cast<edict_t*>(player)) : 0, ph) && ph.num > 0 && ph.fraction * (len + radius) < best)
    {
        best = ph.fraction * (len + radius);
        c.hit = true;
        c.prop = true;
        c.ent = ph.num;
        c.point = ph.point;
        c.normal = glm::length(ph.normal) > 1e-3f ? glm::normalize(ph.normal) : -dir;
    }
    if(c.hit)
    {
        c.dist = best;
        c.stop = za::clamp((best - radius) / len, 0.f, 1.f);
    }
    return c;
}

void footPath(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to)
{
    const glm::vec3 org = geom::vec(player->v.origin);
    if(const Kick* k = kickOf(player); k && k->pathSeen)
    {
        from = org + k->hipOff;
        to = org + k->extOff;
        return;
    }
    // (Not drawn here, a remote client's: his hip a little under his origin, the leg about 1.4 thigh-and-shin lengths of
    // a man's 28 units out, as the drawn kick's.)
    constexpr float hipUnder = 4.f;
    constexpr float reach = 40.f;
    from = org - kickUp * hipUnder;
    const float dz = za::clamp(aimZ + za::clamp(vr_flat_kick_aim_up.value, -24.f, 32.f) - from.z, -0.6f * reach, 0.9f * reach);
    to = from + levelFwdOf(yaw) * za::sqrt(za::max(0.f, reach * reach - dz * dz)) + kickUp * dz;
}

int pushProps(const glm::vec3& from, const glm::vec3& to, const glm::vec3& across, float speed, float mass, int& first)
{
    first = 0;
    const glm::vec3 d = to - from;
    if(glm::length(d) < 1e-3f || speed <= 0.f)
    {
        return 0;
    }
    const glm::vec3 dir = glm::normalize(d);
    int pushed[3]{0, 0, 0};
    int count = 0;
    for(int i = 0; i < 3; i++)
    {
        const glm::vec3 side = across * static_cast<float>(i - 1);
        if(i != 1 && glm::length(across) < 1e-3f)
        {
            continue;
        }
        box3d::PropHit ph;
        if(!box3d::castProps(from + side, to + side, 0, ph) || ph.num <= 0 || ph.num == pushed[0] || ph.num == pushed[1] || ph.num == pushed[2])
        {
            continue;
        }
        // (A monster's ragdoll, down or staggering, is the blow's own to push: VR_Bash_Hit.)
        if(static_cast<int>(EDICT_NUM(ph.num)->v.flags) & (FL_MONSTER | FL_CLIENT))
        {
            continue;
        }
        if(box3d::push(EDICT_NUM(ph.num), ph.point, dir * speed, za::max(0.f, mass)))
        {
            pushed[i] = ph.num;
            first = first ? first : ph.num;
            count++;
            if(vr_flatplay_debug.value)
            {
                Con_Printf("flat blow: prop %d (%s, %.1f kg) pushed at %.0f u/s by %.0f kg\n", ph.num,
                    PR_GetString(EDICT_NUM(ph.num)->v.classname), box3d::propMass(EDICT_NUM(ph.num)), speed, mass);
            }
        }
    }
    return count;
}

} // namespace qvr::flatkick
