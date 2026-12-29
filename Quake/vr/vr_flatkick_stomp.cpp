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
// stomp2: the downed grunt's stomp sampled each frame: its parts in order (raise, hold, stomp, settle, recover), each
// its tunable's time, the raised foot still through the hold, the game's stomp sent on the foot's contact frame (its
// damage counted then, not at the press), the sole within soleTilt of the ground's normal at the contact.
// `vr_flat_kick_stomp_test shots`: six screenshots of that stomp from his side (shotTime: half up, the top, half down,
// the contact, settled, half back).
// stomp3 (words_1201flat5 item 1): the impact's sound by material (flesh on the bodies, the floor's texture on a miss); the
// ragdolls pushed down and along; 5) a corpse stomped on a limb (limbSpot: box3d::limbAt under the spot) for Corpse Limb
// Damage times the damage, a torso's and a living body's without it; the spot's Ahead leaning to the crosshair (Aim
// Share; the game's and the drawn foot's the same); on the downed grunt's stomp: the two swooshes (the knee up's
// quieter) at the raise's and the stomp's first frames, the hands' shift easing back through the recovery (no frame's
// step over the curve's steepest, none at the end), the ankle with no jump from the contact on, the torso's twist.
// Each wait is a condition (the grunt there, down or dead and still, the kick running, the game's blow counted, the kick
// over); a wait past giveUp frames is a FAIL "timed out". Ends "flat_kick_stomp_test: N passed, M failed".

#include "vr_flatkick_pose.hpp"
#include "vr_api_host.h"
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
#include "host.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "vr_box3d.hpp"
#include "vr_hand.hpp"
#include "vr_geom.hpp"
#include "vr_trace_server.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::flatkick
{
namespace
{

// His eyes over his box's floor, as his crosshair looks from them (stompAhead): the head his moves send (.headpos: a
// flat-screen player's at his body's own eye height, deskcam's flatplay::eyeLift, and crouched with his crouch), or
// Quake's view height without one (a bot, a headset-less client of old).
[[nodiscard]] float eyeOverFloor(const edict_s* player)
{
    edict_t*        p   = const_cast<edict_t*>(player); // (progs' field reads take the edict as the VM's)
    const int       ofs = progs::fields().headpos;
    const glm::vec3 h   = ofs >= 0 ? progs::fieldVec(p, ofs) : glm::vec3{0.f};
    return (h != glm::vec3{0.f} ? h.z : player->v.origin[2] + player->v.view_ofs[2]) - player->v.absmin[2];
}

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
constexpr float soleTilt    = 10.f; // stomp2: degrees the sole may lie off the ground's normal at the contact

enum class FlatkickStompKind
{
    Down,      // the knocked-down grunt: stomped
    Standing,  // a standing grunt just ahead: not stomped
    Corpse,    // a dead grunt's corpse: stomped
    Level,     // under the threshold, nothing ahead: a front kick
    CorpseLimb // stomp3: a corpse stomped on a limb (its ragdoll's): the limb's damage multiplier
};
constexpr FlatkickStompKind kinds[]   = {FlatkickStompKind::Down,
                                         FlatkickStompKind::Standing,
                                         FlatkickStompKind::Corpse,
                                         FlatkickStompKind::Level,
                                         FlatkickStompKind::CorpseLimb};
constexpr int               kindCount = 5;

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
    // stomp3: the game's stomp's sound, push, limb and spot (StompReport's).
    const char* material{""};
    int         sounds{0};
    bool        pushed{false};
    glm::vec3   pushWant{0.f}, pointVel{0.f};
    int         limbPiece{-1};
    float       limbMul{1.f};
    float       ahead{0.f};
    float       quad{1.f};
    glm::vec3   fwd{1.f, 0.f, 0.f}; // his level forward then
    bool        limbAimed{false};   // (CorpseLimb) a limb found under the spot before the stomp
    int         wounds{0};          // kicks: the wound events the foot's hit sent (GameReport::footWounds)
};

// stomp2: the downed grunt's stomp sampled each frame of its run: its parts (stompStage) in order, their frames, the
// raised foot held still, the game's stomp counted, the foot at its contact.
struct Phases
{
    int       first[6]{-1, -1, -1, -1, -1, -1}; // the run's frame each part was first seen
    int       count[6]{0, 0, 0, 0, 0, 0};       // frames seen in each
    int       last{0};                          // the part seen last
    bool      ordered{true};                    // never back to an earlier part, none skipped
    int       frame{0};                         // the run's frames
    bool      holdSeen{false};
    glm::vec3 holdFoot{0.f};
    float     holdMove{0.f};   // the ankle's most way off where the hold started (units)
    int       damageFrame{-1}; // host_framecount when the game's stomp was seen counted
    StompFoot foot;            // the foot at the contact
    int       shot{0};         // `shots`: screenshots taken (shotTime)
    // stomp3: host_framecount each part was first seen; the hands' shifts (handsShift) frame to frame: the largest
    // (the peak), the largest step from the recovery on (to the first frame after the stomp), the last shift drawn;
    // the ankle's largest step a frame from the contact on; the torso's twist at most and on its last frame.
    int       firstHost[6]{-1, -1, -1, -1, -1, -1};
    bool      handsSeen{false};
    glm::vec3 hands[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     handPeak{0.f}, recoverStep{0.f}, lastShift{0.f};
    bool      footSeen{false};
    glm::vec3 lastFoot{0.f};
    float     footStep{0.f};
    float     twistMax{0.f}, twistLast{0.f};
    bool      wasRunning{false};
};

struct StompTest
{
    int            seat{-1};
    bool           on{false};
    bool           shots{false};
    Phases         ph;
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

[[nodiscard]] edict_t* flatkickStompEdictAt(int n)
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

// stomp3: him moved so that the stomp's spot (`ahead` in front of him) is `at`, facing it.
void placeAt(edict_t* p, const glm::vec3& at, float ahead, StompTest& t)
{
    glm::vec2 d      = glm::vec2{at.x, at.y} - glm::vec2{p->v.origin[0], p->v.origin[1]};
    d                = glm::length(d) > 1.f ? glm::normalize(d) : glm::vec2{1.f, 0.f};
    p->v.origin[0]   = at.x - d.x * ahead;
    p->v.origin[1]   = at.y - d.y * ahead;
    p->v.velocity[0] = p->v.velocity[1] = 0.f;
    SV_LinkEdict(p, false);
    t.yaw = glm::degrees(za::atan2(d.y, d.x));
}

// stomp3: a point over corpse `g`'s ragdoll where the stomp's foot would meet a limb (box3d::limbAt: a limb's joint,
// not the torso or the head), at the height stompAim's foot meets it (its box's top, at most topMost over his feet).
[[nodiscard]] bool limbSpot(const edict_t* p, edict_t* g, glm::vec3& out)
{
    const float floor = p->v.absmin[2];
    const float z     = za::clamp(g->v.absmax[2], floor, floor + topMost);
    const int   head  = static_cast<int>(box3d::limbInfo(g, 3, -1));
    for (float x = g->v.absmin[0] + 1.f; x < g->v.absmax[0]; x += 2.f)
    {
        for (float y = g->v.absmin[1] + 1.f; y < g->v.absmax[1]; y += 2.f)
        {
            const glm::vec3 at{x, y, z};
            const int       bone = box3d::limbAt(g, at);
            if (bone > 0 && bone < 24 && bone != head) // (VR_LIMB_JOINTS 24)
            {
                out = at;
                return true;
            }
        }
    }
    return false;
}

void checkThreshold()
{
    const float at = vr_flat_kick_stomp_pitch.value;
    Con_Printf("flat_kick_stomp_test: threshold %.1f deg down\n", at);
    check(stompWanted(at + 1.f) && !stompWanted(at - 1.f), "the kick stomps from Stomp: Look Down From, not under it");
    check(!stompWanted(350.f) && stompWanted(360.f - 280.f), "a pitch sent as 0..360 is read as -180..180 (350: 10 up)");
}

void checkPhases(const TestView& input);
void checkAim(const TestView& input, const Result& d);

void finish(const TestView& input)
{
    StompTest&  t                = stt;
    const char* names[kindCount] = {"downed grunt", "standing grunt", "corpse", "level kick", "corpse's limb"};
    for (int i = 0; i < kindCount; i++)
    {
        const Result& r = t.results[i];
        Con_Printf(
            "flat_kick_stomp_test: %s: sound %s (%d sent), pushed %d (asked %.0f %.0f %.0f u/s; the point then %.0f %.0f "
            "%.0f u/s), limb %d x%.2f (aimed %d), ahead %.1f\n",
            names[i],
            r.material[0] ? r.material : "none",
            r.sounds,
            r.pushed ? 1 : 0,
            r.pushWant.x,
            r.pushWant.y,
            r.pushWant.z,
            r.pointVel.x,
            r.pointVel.y,
            r.pointVel.z,
            r.limbPiece,
            r.limbMul,
            r.limbAimed ? 1 : 0,
            r.ahead);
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
    // kicks (his words 2026-12-03: "Stomping, however, should still cause bleeding, especially ... on a knockdown enemy").
    Con_Printf("flat_kick_stomp_test: the downed grunt's stomp sent %d wound events\n", d.wounds);
    check(d.wounds > 0, "the stomp on the downed grunt still makes it bleed (a wound event)");
    check(vr_shove_stamina.value == 0.f || (za::abs(d.stamina - stompCost) < slack && d.stamina < kickCost),
          "the stomp costs the front kick's stamina times Stomp: Stamina, less than a kick");
    check(s.stomp && s.stomps == 1 && s.hits == 0 && s.target == 0, "a standing grunt in front is not stomped");
    check(s.healthAfter == s.healthBefore, "the standing grunt keeps its health");
    check(vr_shove_stamina.value == 0.f || za::abs(s.stamina - missCost) < slack,
          "a stomp that meets nothing pays the miss share");
    check(c.stomp && c.hits == 1 && c.target > 0, "the stomp lands on a corpse");
    check(!l.stomp && l.stomps == 0 && l.kicks == 1,
          "looking down a little under the threshold the kick key kicks (kickaim's tilt)");
    // stomp3's checks on the game's side.
    const auto  same     = [](const char* a, const char* b) { return a && b && q_strcasecmp(a, b) == 0; };
    const float stompDmg = vr_flat_kick_stomp_damage.value;
    check(same(d.material, "flesh") && same(c.material, "flesh") && d.sounds > 0 && c.sounds > 0,
          "a stomp on a body sounds of flesh (the downed grunt, the corpse)");
    check(same(s.material, "wood") || same(s.material, "metal") || same(s.material, "stone"),
          "a stomp on the floor sounds of the floor's texture (wood, metal or stone)");
    // (box3d::push gives the struck point at least the asked speed along the push, down and a little along his facing;
    // the part's own spin and settle add their own sideways.)
    const auto pushedRight = [](const Result& r)
    {
        const float want = glm::length(r.pushWant);
        return r.pushed && r.pushWant.z < 0.f && glm::dot(r.pushWant, r.fwd) > 0.f && want > 1.f &&
               glm::dot(r.pointVel, r.pushWant / want) >= 0.9f * want;
    };
    check(pushedRight(d) && pushedRight(c),
          "the stomped ragdoll is pushed down and along the stomp at the asked speed (the downed grunt, the corpse)");
    const Result& lr = t.results[4];
    check(lr.limbAimed && lr.hits == 1 && lr.target > 0 && lr.limbPiece >= 0 &&
              za::abs(lr.limbMul - vr_flat_kick_stomp_limb_damage.value) < slack &&
              za::abs(lr.asked - lr.punch * stompDmg * lr.quad * vr_flat_kick_stomp_limb_damage.value) < slack,
          "a stomp on a corpse's limb deals Stomp: Corpse Limb Damage times its damage");
    check(za::abs(d.limbMul - 1.f) < slack && d.limbPiece < 0 &&
              za::abs(c.asked - c.punch * stompDmg * c.quad * (c.limbPiece >= 0 ? c.limbMul : 1.f)) < slack,
          "the limb multiplier is a corpse's limb's only (not a living body's, not a corpse's torso)");
    checkAim(input, d);
    checkPhases(input);
    t.tally.verdict("flat_kick_stomp_test");
    t.on = false;
}

// stomp2: one frame of the downed grunt's stomp (`counted`: the game's stomp counted by now).
void samplePhases(const TestView& input, StompTest& t, bool counted)
{
    Phases&          ph = t.ph;
    const int        s  = pose::stageAt(input.kick, vr_gametime);
    const StompFoot& f  = input.kick.foot;
    if (s > 0)
    {
        if (s < ph.last || s > ph.last + 1)
        {
            ph.ordered = false;
        }
        if (ph.first[s] < 0)
        {
            ph.first[s]     = ph.frame;
            ph.firstHost[s] = host_framecount;
        }
        // (stomp3: the ankle frame to frame from the contact on: it follows the body down, then back, no jump.)
        if (s >= 4 && f.drawn)
        {
            if (ph.footSeen)
            {
                ph.footStep = za::max(ph.footStep, glm::distance(f.at, ph.lastFoot));
            }
            ph.footSeen = true;
            ph.lastFoot = f.at;
        }
        ph.twistLast = input.view.torsoTwist();
        ph.twistMax  = za::max(ph.twistMax, ph.twistLast);
        ph.count[s]++;
        ph.last = s;
        if (s == 2 && f.drawn)
        {
            if (!ph.holdSeen)
            {
                ph.holdSeen = true;
                ph.holdFoot = f.at;
            }
            ph.holdMove = za::max(ph.holdMove, glm::distance(f.at, ph.holdFoot));
        }
        if (f.contact)
        {
            ph.foot = f;
        }
        Posed ps;
        while (t.shots && ph.shot < shotCount && pose::legPose(input.kick, ps) &&
               ps.since >= pose::shotTime(input.kick, ph.shot))
        {
            Cbuf_AddText("screenshot\n");
            ph.shot++;
        }
    }
    // stomp3: the hands' shifts frame to frame, while it runs and on the first frame after (back to none).
    if (s > 0 || ph.wasRunning)
    {
        float     step = 0.f;
        glm::vec3 now[2]{input.view.handsShift(HAND_MAIN), input.view.handsShift(HAND_OFF)};
        for (int h = 0; h < 2; h++)
        {
            step        = za::max(step, ph.handsSeen ? glm::distance(now[h], ph.hands[h]) : 0.f);
            ph.handPeak = za::max(ph.handPeak, glm::length(now[h]));
            ph.hands[h] = now[h];
        }
        if (s == 5 || (s == 0 && ph.wasRunning))
        {
            ph.recoverStep = za::max(ph.recoverStep, step);
        }
        if (s > 0)
        {
            ph.lastShift = za::max(glm::length(now[0]), glm::length(now[1]));
        }
        ph.handsSeen = true;
    }
    ph.wasRunning = s > 0;
    if (counted && ph.damageFrame < 0)
    {
        ph.damageFrame = host_framecount;
    }
    ph.frame++;
}

// stomp2's checks on the downed grunt's stomp.
void checkPhases(const TestView& input)
{
    const Phases&    ph    = stt.ph;
    const auto       times = pose::timing(input.kick.speed, true);
    const StompTimes w{times.chamber, times.top, times.extend, times.hold, times.recover};
    const StompFoot& f     = ph.foot;
    const float      fps   = 72.f;
    const auto       spent = [&](int a, int b)
    { return ph.first[a] >= 0 && ph.first[b] >= 0 ? ph.first[b] - ph.first[a] : -1; };
    Con_Printf(
        "flat_kick_stomp_test: stomp parts (frames): raise %d, hold %d, stomp %d, settle %d, recover %d (want %.1f %.1f "
        "%.1f %.1f %.1f); ordered %d; the raised foot moved %.2f u through the hold\n",
        ph.count[1],
        spent(2, 3),
        spent(3, 4),
        spent(4, 5),
        ph.count[5],
        w.raise * fps,
        w.hold * fps,
        w.stomp * fps,
        w.settle * fps,
        w.recover * fps,
        ph.ordered ? 1 : 0,
        ph.holdMove);
    Con_Printf(
        "flat_kick_stomp_test: contact frame %d, the game told at frame %d, its stomp counted at frame %d; the sole %.1f "
        "deg off the ground's normal (pitch %.1f, roll %.1f, yaw %.1f); the ankle %.1f u off its target (%.1f ahead, "
        "%.1f out, %.1f over his floor)\n",
        f.contactFrame,
        f.sentFrame,
        ph.damageFrame,
        f.tilt,
        f.pitch,
        f.roll,
        f.yaw,
        glm::distance(f.foot, f.target),
        f.ahead,
        f.side,
        f.over);
    const bool all = ph.first[1] >= 0 && ph.first[2] >= 0 && ph.first[3] >= 0 && ph.first[4] >= 0 && ph.first[5] >= 0;
    check(all && ph.ordered, "the stomp plays its parts in order: raise, hold, stomp, settle, recover");
    check(spent(2, 3) >= 1 && za::abs(static_cast<float>(spent(2, 3)) - w.hold * fps) <= 1.5f && ph.holdMove < 0.5f,
          "the knee holds raised for Hold Time (the foot still)");
    check(za::abs(static_cast<float>(ph.count[1]) - w.raise * fps) <= 2.5f &&
              za::abs(static_cast<float>(spent(3, 4)) - w.stomp * fps) <= 1.5f &&
              za::abs(static_cast<float>(spent(4, 5)) - w.settle * fps) <= 1.5f &&
              za::abs(static_cast<float>(ph.count[5]) - w.recover * fps) <= 2.5f,
          "the raise, the stomp, the settle and the recovery take their tunables' times");
    check(f.contact && f.sentFrame == f.contactFrame, "the game's stomp is sent on the foot's contact frame");
    check(ph.damageFrame >= f.contactFrame && ph.damageFrame - f.contactFrame <= 2,
          "the stomp's damage lands with the contact (not at the press)");
    check(f.contact && f.tilt <= soleTilt,
          "at the contact the sole lies flat on the ground (within 10 degrees of its normal)");
    // stomp3: the swooshes, the smooth recovery, the twist.
    Con_Printf(
        "flat_kick_stomp_test: swooshes: knee up at frame %d (the raise from %d) volume %.2f, stomp at frame %d (the stomp "
        "from %d) volume %.2f; the hands' shift at most %.2f u, its largest step a frame from the recovery on %.2f u, the "
        "last drawn %.2f u; the ankle's largest step a frame from the contact %.2f u; the twist at most %.1f deg, last "
        "%.1f deg\n",
        f.swooshUpFrame,
        ph.firstHost[1],
        f.swooshUpVolume,
        f.swooshDownFrame,
        ph.firstHost[3],
        f.swooshDownVolume,
        ph.handPeak,
        ph.recoverStep,
        ph.lastShift,
        ph.footStep,
        ph.twistMax,
        ph.twistLast);
    check(f.swooshUpFrame >= 0 && za::abs(f.swooshUpFrame - ph.firstHost[1]) <= 1 && f.swooshDownFrame >= 0 &&
              za::abs(f.swooshDownFrame - ph.firstHost[3]) <= 1,
          "a swoosh plays as the knee comes up and another as the foot comes down");
    check(za::abs(f.swooshUpVolume - vr_flat_kick_stomp_swoosh_up.value) < slack &&
              za::abs(f.swooshDownVolume - vr_flat_kick_stomp_swoosh_down.value) < slack &&
              f.swooshUpVolume < f.swooshDownVolume,
          "the knee up's swoosh is quieter than the stomp's (their Swoosh Volume tunables)");
    // (The recovery's steepest frame of an ease in and out by power p over n frames: about p / n of the way.)
    const float recoverFrames = za::max(1.f, w.recover * fps);
    const float stepMost = ph.handPeak * za::clamp(vr_flat_kick_stomp_recover_ease.value, 1.f, 8.f) / recoverFrames + 0.05f;
    check(ph.handPeak > 0.5f && ph.recoverStep <= stepMost && ph.lastShift <= stepMost,
          "the hands ease back through the recovery (no frame jumps more than the curve's steepest step, none at the end)");
    check(ph.footStep < 4.f, "the foot moves on smoothly from the contact through the recovery (under 4 u a frame)");
    check(za::abs(ph.twistMax - vr_flat_kick_stomp_twist.value) < 0.5f && za::abs(ph.twistLast) < 1.f,
          "the torso twists to the left through the stomp (Torso Twist) and back by its end");
}

// stomp3: the stomp's target leans towards the crosshair: stompAhead against its formula; the game's spot and the drawn
// foot's the same.
void checkAim(const TestView& input, const Result& d)
{
    const progs::ServerVm vm;
    const edict_t*        p = progs::loopbackPlayer(input.seat);
    if (!p)
    {
        check(false, "the aim's checks: no player");
        return;
    }
    const float base  = za::clamp(vr_flat_kick_stomp_ahead.value, -16.f, 48.f);
    const float share = za::clamp(vr_flat_kick_stomp_aim_share.value, 0.f, 1.f);
    const float eye   = eyeOverFloor(p);
    const auto  want  = [&](float pitch)
    { return za::clamp(base + share * (eye / za::tan(glm::radians(pitch)) - base), -16.f, 48.f); };
    const float steep = stompAhead(p, 85.f), shallow = stompAhead(p, 55.f);
    Con_Printf(
        "flat_kick_stomp_test: aim: Ahead %.1f, share %.2f, eyes %.1f over his floor: 85 deg down %.1f (want %.1f), 55 "
        "deg %.1f (want %.1f); the game's spot %.1f, the drawn foot's %.1f\n",
        base,
        share,
        eye,
        steep,
        want(85.f),
        shallow,
        want(55.f),
        d.ahead,
        stt.ph.foot.ahead0);
    check(share > 0.f && za::abs(steep - want(85.f)) < slack && za::abs(shallow - want(55.f)) < slack && shallow > steep,
          "the stomp's target leans Aim Share of the way to where the crosshair meets the floor");
    check(za::abs(d.ahead - stt.ph.foot.ahead0) < 0.5f && za::abs(d.ahead - want(stompLook)) < 0.5f,
          "the game's stomp and the drawn foot aim at the same spot");
}

[[nodiscard]] bool stepTest(const TestView& input, StompTest& t)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(input.seat);
    t.frames++;
    const FlatkickStompKind kind = kinds[t.kick];
    if (t.stage == Stage::Settle || t.stage == Stage::Kick || t.stage == Stage::Run)
    {
        input.pitch = t.pitch;
        input.yaw   = t.yaw;
    }
    switch (t.stage)
    {
        case Stage::Wait:
            if (p && input.grounded && t.frames > 2)
            {
                checkThreshold();
                t.home    = geom::vec(p->v.origin);
                t.homeYaw = input.yaw;
                t.stage   = Stage::Spawn;
                t.frames  = 0;
            }
            break;
        case Stage::Spawn:
            if (t.frames == 1)
            {
                t.spawned   = false;
                input.pitch = 0.f;
                if (p)
                {
                    p->v.origin[0]   = t.home.x;
                    p->v.origin[1]   = t.home.y;
                    p->v.origin[2]   = t.home.z;
                    p->v.velocity[0] = p->v.velocity[1] = p->v.velocity[2] = 0.f;
                    SV_LinkEdict(p, false);
                }
                input.yaw = t.homeYaw;
                if (t.grunt > 0)
                {
                    Cbuf_AddText(va("vr_test_remove %d\n", t.grunt));
                    t.grunt = 0;
                }
            }
            if (kind == FlatkickStompKind::Level)
            {
                if (t.frames > 2 && p && nearGrunt(p) == 0)
                {
                    t.pitch  = za::max(0.f, vr_flat_kick_stomp_pitch.value - 5.f);
                    t.yaw    = input.yaw;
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
                if (kind == FlatkickStompKind::Down)
                {
                    Cbuf_AddText("vr_knockdown_test 0\n");
                }
                else if (kind == FlatkickStompKind::Corpse || kind == FlatkickStompKind::CorpseLimb)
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
            edict_t* g = flatkickStompEdictAt(t.grunt);
            if (!g || !p)
            {
                break;
            }
            const glm::vec3 mid   = boxMid(g);
            const bool      moved = glm::length(mid - t.lastMid) > stillMove;
            t.lastMid             = mid;
            bool ready            = false;
            if (kind == FlatkickStompKind::Down)
            {
                ready = knockdownOf(g) == 1.f && g->v.absmax[2] - g->v.absmin[2] < lyingHeight;
                if (knockdownOf(g) != 1.f && t.frames % 30 == 0)
                {
                    Cbuf_AddText("vr_knockdown_test 0\n"); // (asked again: the first came before it was ready)
                }
            }
            else if (kind == FlatkickStompKind::Corpse || kind == FlatkickStompKind::CorpseLimb)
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
                // (stomp3: the spot's Ahead with the crosshair's share at the stomp's look.)
                const float ahead = stompAhead(p, stompLook);
                glm::vec3   limb{0.f};
                if (kind == FlatkickStompKind::CorpseLimb && limbSpot(p, g, limb))
                {
                    placeAt(p, limb, ahead, t);
                    t.results[t.kick].limbAimed = true;
                }
                else
                {
                    placeBy(p, g, kind == FlatkickStompKind::Standing ? standGap : ahead, t);
                }
                t.pitch       = stompLook;
                const Stomp s = stompAim(p, t.yaw, t.pitch);
                Con_Printf(
                    "flat_kick_stomp_test: kick %d: grunt %d (health %.0f, knockdown %g, takedamage %g) box z %.1f..%.1f, his "
                    "bottom %.1f; the stomp's aim: found %d target %d at %.1f %.1f %.1f (%s)\n",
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
                    s.at.z,
                    s.target > 0 ? PR_GetString(EDICT_NUM(s.target)->v.classname) : "-");
                t.stage  = Stage::Settle;
                t.frames = 0;
            }
            break;
        }
        case Stage::Settle:
            if (t.frames == 1)
            {
                Cbuf_AddText("vr_stamina_set 1\n");
                if (kind == FlatkickStompKind::Down && t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit 90 80 6\n"); // (stomp2's strip: from his side)
                }
            }
            if (!input.grounded || input.kick.running)
            {
                t.frames = 2;
            }
            else if (t.frames >= 4)
            {
                t.before         = stompReport();
                t.kicksWas       = gameReport().kicks;
                Result&        r = t.results[t.kick];
                const edict_t* g = flatkickStompEdictAt(t.grunt);
                r.healthBefore   = g ? g->v.health : 0.f;
                t.stage          = Stage::Kick;
                t.frames         = 0;
            }
            break;
        case Stage::Kick:
            if (input.kick.running)
            {
                t.results[t.kick].stomp = input.kick.stomp;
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
            if (kind == FlatkickStompKind::Down)
            {
                samplePhases(input, t, sr.stomps != t.before.stomps);
            }
            if (!input.kick.running && (sr.stomps != t.before.stomps || kicks > 0))
            {
                Result& r = t.results[t.kick];
                r.stomps  = sr.stomps - t.before.stomps;
                r.hits    = sr.hits - t.before.hits;
                r.kicks   = kicks;
                if (r.stomps > 0)
                {
                    r.target    = sr.target;
                    r.asked     = sr.asked;
                    r.damage    = sr.damage;
                    r.stamina   = sr.stamina;
                    r.punch     = sr.punch;
                    r.material  = sr.material;
                    r.sounds    = sr.sounds;
                    r.pushed    = sr.pushed;
                    r.pushWant  = sr.pushWant;
                    r.pointVel  = sr.pointVel;
                    r.limbPiece = sr.limbPiece;
                    r.limbMul   = sr.limbMul;
                    r.ahead     = sr.ahead;
                    r.wounds    = r.hits > 0 ? gameReport().footWounds : 0;
                    r.quad      = sr.quad;
                    r.fwd       = glm::vec3{za::cos(glm::radians(t.yaw)), za::sin(glm::radians(t.yaw)), 0.f};
                }
                const edict_t* g = flatkickStompEdictAt(t.grunt);
                r.healthAfter    = g ? g->v.health : 0.f;
                if (kind == FlatkickStompKind::Down && t.shots)
                {
                    Cbuf_AddText("vr_flat_orbit\n"); // (the side view off)
                }
                if ((kind == FlatkickStompKind::Down || kind == FlatkickStompKind::CorpseLimb) && r.target != t.grunt)
                {
                    r.target = -r.target; // (another body met: not the downed grunt or the corpse aimed at)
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
                 input.kick.running ? 1 : 0));
        return true;
    }
    return false;
}

void stompTest_f()
{
    stt      = StompTest{};
    stt.seat = Cmd_LocalSeat();
    if (stt.seat < 0)
        return;
    stt.on    = true;
    stt.shots = Cmd_Argc() > 1 && q_strcasecmp(Cmd_Argv(1), "shots") == 0;
    Con_Printf("flat_kick_stomp_test: started\n");
}

} // namespace

float stompAhead(const edict_s* player, float pitch)
{
    return stompFromEye(player ? eyeOverFloor(player) : 0.f, pitch);
}

Stomp stompAim(const edict_s* player, float yaw, float pitch)
{
    Stomp s;
    if (!player)
    {
        return s;
    }
    const float     y = glm::radians(yaw);
    const glm::vec3 fwd{za::cos(y), za::sin(y), 0.f};
    const float     floor = player->v.absmin[2];
    s.spot         = glm::vec3{player->v.origin[0], player->v.origin[1], floor} + fwd * stompAhead(player, pitch);
    const auto leg = physical(player);
    if (leg.active)
        s.spot = glm::vec3{leg.to.x, leg.to.y, floor};
    // Clip the sole to the first actual surface, including props extending beyond their pickup boxes.
    s.from = s.spot + glm::vec3{0.f, 0.f, topMost + 6.f};
    // The leg must get to the top of the downward stroke before it can hit anything below it.
    const auto reach = worldtrace::serverLine(geom::vec(player->v.origin), s.from, const_cast<edict_t*>(player));
    if (reach.allsolid || reach.fraction < 1.f)
    {
        s.from = s.at = geom::vec(reach.endpos);
        return s;
    }
    s.contact = contact(player, s.from, s.spot, 4.f, true);
    if (s.contact.hit && s.contact.ent > 0)
    {
        const int      n       = s.contact.ent;
        const edict_t* e       = EDICT_NUM(n);
        const bool     fixture = e->v.takedamage && !(static_cast<int>(e->v.flags) & (FL_MONSTER | FL_CLIENT));
        if (fixture || box3d::isBox3DProp(n) ||
            (leg.active && box3d::isRagdoll(n) && (e->v.health <= 0.f || knockdownOf(e) != 0.f)))
        {
            s.found  = true;
            s.target = n;
            s.at     = s.contact.point;
            return s;
        }
    }
    s.at       = s.spot;
    float best = za::clamp(vr_flat_kick_stomp_radius.value, 0.f, leg.active ? 8.f : 96.f) + 1e-3f;
    for (int i = 1; i < qcvm->num_edicts; i++)
    {
        const edict_t* e = EDICT_NUM(i);
        if (e->free || e == player)
        {
            continue;
        }
        // (Lying: knocked down, or a monster's corpse; a standing enemy never. stomp3: or a loose prop lying there.)
        const bool corpse = e->v.health <= 0.f && (static_cast<int>(e->v.flags) & FL_MONSTER);
        const bool body   = e->v.takedamage != 0.f && (corpse || knockdownOf(e) != 0.f);
        if (!body && !box3d::isBox3DProp(i))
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
        if (d < best && (!s.contact.hit || s.contact.point.z <= e->v.absmax[2] || s.contact.ent == i))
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

void stompTestFrame(const TestView& input)
{
    StompTest& t = stt;
    if (!t.on || t.seat != input.seat || !sv.active || !input.signedOn)
    {
        return;
    }
    if (++t.total > giveUp * 12 || stepTest(input, t))
    {
        if (t.total > giveUp * 12)
        {
            check(false, "timed out (the whole test)");
        }
        input.pitch = 0.f;
        finish(input);
    }
}

} // namespace qvr::flatkick
