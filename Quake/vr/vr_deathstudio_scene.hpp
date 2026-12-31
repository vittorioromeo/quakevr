#pragma once
#include "vr_ragactive.hpp"
#include "vr_ragtool.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun_armed.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
namespace qvr::deathstudio
{
constexpr const char* testName      = "deathstudio";
constexpr const char* hallMap       = "vrtesthall";
constexpr double      cleanWait     = 0.25; // s: the hall cleared (QC's clean slate), then the subject made
constexpr double      settleWait    = 0.5;  // s: it stands this long before the blow
constexpr float       safeDamage    = 22.f; // a blow's damage at most without Gibs (health 1: no gib, a head's 1.5 too)
constexpr int         historyMost   = 1080; // samples (15 s at 72 Hz)
constexpr int         mostModels    = 64;
constexpr int         modelNameSize = 48;
constexpr int         testGiveUp    = 1100; // server frames a test death may take (a safety net: FAIL "timed out")
constexpr int         testWatch     = 90;   // server frames each test death is watched once its ragdoll is made
constexpr float       twoPi         = 6.2831853f;

// ---- The places in the test hall (Misc/quakevr/make_vrtesthall_map.py: its floor at z 0, the pool east, the
// platform north-east) ----

enum Place : int
{
    PlaceFloor,
    PlaceWall,
    PlaceLedge,
    PlaceWaterEdge,
    PlaceInWater,
    PlaceHigh,
    PlaceCount
};
struct PlaceSpot
{
    const char* label;
    glm::vec3   feet;
    float       yaw;
    const char* help;
};
// clang-format off
inline const PlaceSpot places[PlaceCount] = {
    {"Open floor", {0.f, 64.f, 0.f}, 270.f, "The hall's middle, nothing round him."},
    {"Wall behind", {604.f, 112.f, 0.f}, 180.f, "His back to the east wall, 20 units off it (a wall slump, a hand braced on it)."},
    {"Ledge behind", {340.f, 326.f, 192.f}, 90.f, "On the platform's south lip (192 units up), his back to the drop (a ledge hang)."},
    {"Water behind", {212.f, -256.f, 0.f}, 180.f, "The pool's west edge, his back to the water (falling in: the liquids)."},
    {"In deep water", {384.f, -256.f, -128.f}, 180.f, "Standing on the pool's floor, under water."},
    {"High in the air", {-256.f, 96.f, 0.f}, 270.f, "Lifted 280 units over the floor as the blow strikes (a fall from a height)."},
};
// clang-format on
constexpr float highLift = 280.f;

// ---- The causes ----

enum class How : za::U8
{
    Shot,   // hitscan (QVR_HITKIND_SHOT, not a projectile): pellets, a bullet
    Nail,   // a projectile (hit_proj): its inflictor's class
    Splash, // an explosion (T_RadiusDamage from its inflictor)
    Melee,  // a blow (QVR_HITKIND_MELEE)
    Cut,    // a sword's cut (QC VR_TestCut_Frame)
    World,  // the world's (inflictor and attacker world: no throw)
    Burn,   // set alight (VR_Burn_Ignite), its flames' ticks kill
    Poison  // bloodless ticks, no throw
};
struct Cause
{
    const char* name;  // the console's
    const char* label; // the window's
    How         how;
    float       damage;    // a real blow's (the throw: min(700, damage * 14) * vr_kill_push)
    const char* inflictor; // its inflictor's class (null: a plain one)
    int         zone;      // QC's hit zone (0 body, 1 head, 2 arm, 3 leg), -1: by where it strikes
    int         place;     // its place (-1: the one picked)
    float       height;    // where it strikes (of his height; -1: the one picked)
    const char* help;
};
// clang-format off
inline const Cause causes[] = {
    {"nail", "Nail", How::Nail, 9.f, "spike", -1, -1, -1.f, "A nail (9): a projectile, a light throw."},
    {"shotgun", "Shotgun, point-blank", How::Shot, 24.f, nullptr, -1, -1, -1.f, "A shotgun's six pellets at once (24): hitscan."},
    {"supershotgun", "Super shotgun", How::Shot, 56.f, nullptr, -1, -1, -1.f, "A super shotgun's fourteen pellets (56): a hard throw."},
    {"rocket", "Rocket", How::Splash, 110.f, "missile", -1, -1, -1.f, "A rocket bursting on him (110 splash): the hardest throw."},
    {"grenade", "Grenade", How::Splash, 110.f, "grenade", -1, -1, 0.05f, "A grenade bursting at his feet (110 splash): thrown up."},
    {"melee", "Melee (club)", How::Melee, 20.f, nullptr, -1, -1, -1.f, "A club's blow (20): blunt."},
    {"headshot", "Headshot", How::Shot, 24.f, nullptr, 1, -1, 0.92f, "A shot in the head: an almost pure collapse."},
#ifndef QVR_NO_TESTS // (its cut is VR_TestCut_Frame's, a test function)
    {"limbcut", "Limb cut", How::Cut, 0.f, nullptr, -1, -1, -1.f, "A sword's cut (the Cut picked): the dismemberment."},
#endif
    {"fall", "Fall from height", How::World, 10.f, nullptr, 0, PlaceHigh, -1.f, "Killed 280 units up: he falls dead (the air flail)."},
    {"burn", "Burn", How::Burn, 0.f, nullptr, -1, -1, -1.f, "Set alight: the flames' ticks kill him."},
    {"poison", "Poison", How::Poison, 2.f, "vr_poison", 0, -1, -1.f, "Bloodless ticks (2 every 0.4 s), no throw."},
    {"drown", "Drown", How::World, 10.f, nullptr, 0, PlaceInWater, -1.f, "Killed under water by the world (no throw): the liquids."},
};
// clang-format on
constexpr int causeCount = static_cast<int>(sizeof(causes) / sizeof(causes[0]));

// vr_test_cut's limbs (QC vr_limbs_test.qc VR_TestCut_Frame).
inline constexpr const char* cutNames[] =
    {"Left arm", "Right arm", "Left leg", "Right leg", "Both legs", "Left forearm", "Left shin", "Head"};
constexpr int cutCount = 8;

inline constexpr const char* motionNames[] = {"Standing", "Running at you"};

// ---- The behaviours the overlay names (what the drive's state says ran) ----

struct Chip
{
    const char* name;
    bool (*on)(const ragactive::State& s);
};
// clang-format off
inline const Chip chips[] = {
    {"muscle fade", [](const ragactive::State& s) { return s.death.on; }},
    {"collapse", [](const ragactive::State& s) { return s.death.collapse; }},
    {"procedural", [](const ragactive::State& s) { return s.death.on && s.death.proc; }},
    {"twitch", [](const ragactive::State& s) { return s.death.twitched > 0; }},
    {"pelvis pin", [](const ragactive::State& s) { return s.death.on && B3_IS_NON_NULL(s.pin.anchor); }},
    {"stumble", [](const ragactive::State& s) { return s.death.stumble; }},
    {"wound hold", [](const ragactive::State& s) { return s.death.woundArm >= 0; }},
    {"roll over", [](const ragactive::State& s) { return s.death.rollFrom >= 0.0; }},
    {"crawl", [](const ragactive::State& s) { return s.death.crawlFrom >= 0.0; }},
    {"cockroach", [](const ragactive::State& s) { return s.death.flailFrom >= 0.0; }},
    {"catch", [](const ragactive::State& s) { return s.env.catches > 0; }},
    {"wall slump", [](const ragactive::State& s) { return s.env.leaned; }},
    {"hand hold", [](const ragactive::State& s) { return s.env.holds > 0; }},
    {"grab", [](const ragactive::State& s) { return s.env.grabs > 0; }},
    {"curl", [](const ragactive::State& s) { return s.env.curl > 0.f; }},
    {"dismember", [](const ragactive::State& s) { return s.dismember.on; }},
    {"writhe", [](const ragactive::State& s) { return s.dismember.on && s.dismember.writheFrom >= 0.f; }},
    {"falling", [](const ragactive::State& s) { return s.mode == ragactive::Mode::Falling; }},
    {"water", [](const ragactive::State& s) { return s.swim.from >= 0.0 && s.swim.liquid == ragactive::Liquid::Water; }},
    {"slime", [](const ragactive::State& s) { return s.swim.from >= 0.0 && s.swim.liquid == ragactive::Liquid::Slime; }},
    {"lava", [](const ragactive::State& s) { return s.swim.from >= 0.0 && s.swim.liquid == ragactive::Liquid::Lava; }},
};
// clang-format on
constexpr int chipCount = static_cast<int>(sizeof(chips) / sizeof(chips[0]));

// ---- The studio's state ----

enum class Phase : za::U8
{
    Idle,
    Cleaning, // the hall cleared, the subject made at phaseAt
    Settling, // it stands until phaseAt, then the blow
    Ticking,  // a poison's ticks
    Watching  // struck: its death watched
};

struct Sample
{
    float                                     t;
    za::Array<float, ragactive::channelCount> ch;
    float                                     pin;
    float                                     mean;
};

struct Scene
{

    bool flagsSet{false};
    // The choice.
    za::Array<int, mostModels> models{};      // toolgun spawnables (-1: an armed kind's row)
    za::Array<int, mostModels> armedKind{};   // the armed monsters' kind (-1: a plain one)
    int                        armedGen{-1};  // the armed catalogue's listed (relisted on a change)
    int                        weapon{0};     // an armed subject's (QC WID_*: 0 its own, -1 fists)
    int                        weaponFor{-1}; // the row the weapon was picked for
    int                        lastShots{0};  // 0 by vr_agrunt_deathgun_shots_chance, 1 always, 2 never
    // The armed subject's gun (deathgun, QC .vr_ag_dg_*): held dying (until when), its last shots, dropped at once.
    bool                                                  gunArmed{false};
    bool                                                  gunHeld{false};
    bool                                                  gunAtOnce{false};
    float                                                 gunHold{0.f};
    int                                                   gunShots{0};
    int                                                   gunFired{0};
    za::Array<za::Array<char, modelNameSize>, mostModels> modelNames{};
    bool                                                  modelPicked{false}; // (the grunt picked once listed)
    int                                                   modelCount{0};
    bool                                                  listed{false};
    int                                                   model{0};
    int                                                   place{PlaceFloor};
    int                                                   cause{0};
    int                                                   cut{0};
    int                                                   motion{0};
    float   fromYaw{0.f}; // degrees: the blow comes from his facing turned by this (0 his front)
    float   height{0.6f}; // of his height
    float   side{0.f};    // across him, -1 his left .. 1 his right (as you face him)
    bool    gibs{false};
    za::U32 seed{1};
    // The run.
    Phase     phase{Phase::Idle};
    double    phaseAt{0.0};
    int       subject{0};
    int       placeUsed{PlaceFloor};
    int       causeUsed{0};
    double    struckAt{-1.0};
    double    lastTime{-1.0};
    int       ticks{0};
    bool      died{false}, ragdolled{false}, gibbed{false};
    int       deadFrames{0}, ragFrames{0}; // server frames since it died, since its ragdoll was made
    glm::vec3 shotFrom{0.f}, shotAt{0.f};

    za::Array<Sample, historyMost> history{};
    int                            historyN{0};
    za::Array<float, chipCount>    seenAt{};
};
#ifdef QVR_SERVER_TU
void  tick(Scene& scene, int seat);
void  selectPoint(Scene& scene, const glm::vec3& direction, const glm::vec3& camera);
void  endWatch(int seat);
float deathKind(int subject);
bool  focus(int subject, glm::vec3& at);
void  drawPhysics(int subject, const ragtool::physics::Show& settings);
#endif
// An armed row's weapon when first picked: a shotgun if it holds one (its last shots), else its own (0).
[[nodiscard]] inline int defaultWeapon(int kind)
{
    return toolgun::armed::fits(kind, 4) != 0 ? 4 : 0;
}


[[nodiscard]] inline const Cause& causeOf(int i)
{
    return causes[za::clamp(i, 0, causeCount - 1)];
}


} // namespace qvr::deathstudio
