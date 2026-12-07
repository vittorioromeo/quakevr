// vr_deathstudio.cpp -- the Death Studio (his words 2026-12-04: "Please create an easy way to visualize and tweak these
// "animations" in flatscreen ... I want both basic tweaks (e.g. an "intensity" slider that affects the whole animation),
// and more specific tweaks to control aspects of each animation (e.g. limb-specific intensity, duration multiplier,
// chance of playing, etc...)"): an ImGui window over flat-screen play (vr_deathstudio [open|close|toggle|test]; Debug >
// Tools > Flatscreen: Death Studio; Debug > Ragdoll Tool) on the humanoids' active-ragdoll deaths (vr_ragactive.cpp).
//
// It loads the test hall (vrtesthall: an open floor, a wall, the platform's ledge, the pool), makes the player a
// god-mode, notarget onlooker and stages the humanoid picked (the toolgun's monsters whose ragdoll is driven) at the
// place picked; Play kills it by the cause picked (the game's own damage: T_Damage and T_RadiusDamage through the
// progs, its blow's kind, its inflictor's class, its hit zone and where it strikes; a limb cut through QC's
// VR_TestCut_Frame; a burn through VR_Burn_Ignite), its death's rolls from a seed of its own (the server's random
// stream and its ragdoll's roll: ragtest::Force::seed), so Replay plays the same death again. Slow motion is
// host_timescale; the pause holds the server (VR_RagtoolHolds), a step runs one frame. The camera orbits the subject
// (right drag orbits, middle drag pans, the wheel zooms); a left click on the standing subject sets where the blow
// strikes (from the camera's side) as the dial and the height do. The overlay names the behaviours that ran (the state
// the drive keeps: the stumble, the hand on the wound, the crawl, the cockroach's flail, the catch, the lean, the
// holds, the grab, the dismemberment, the liquids) and draws the four channels' strengths over the death's time.
//
// Tweaks: the global multipliers vr_ragdoll_active_death_intensity / _duration / _force and each channel's
// (vr_ragdoll_active_death_legs / _torso / _arms / _head), read in vr_ragactive.cpp's deathGains; each behaviour's own
// settings (the existing vr_ragdoll_active_* cvars and tunables, found by name: a row whose setting is missing is not
// shown). Reset puts them back to their defaults; Save as Defaults for Review writes the changed ones to
// quakevr/proposed_defaults/deathstudio_<time>.cfg (nothing becomes a shipped default without his say).

#include "vr_deathstudio.hpp"
#include "vr_avatar.hpp"
#include "cvar_type.h"
#include "keys_seat.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "host.h"
#include "world.h"
#include "SDL_stdinc.h"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_k.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "cvars/vr_cvars_test.hpp"
#include "vr_armourstudio.hpp"
#include "vr_box3d.hpp"
#include "vr_cvars_util.hpp"
#include "vr_files.hpp"
#include "vr_flatplay.hpp"
#include "vr_flycam.hpp"
#include "vr_geom.hpp"
#include "vr_imgui.hpp"
#include "vr_lines.hpp"
#include "vr_progs.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragtest.hpp"
#include "vr_ragtool.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_rigstudio.hpp"
#include "vr_seat.hpp"
#include "vr_srvrandom.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_tunables_api.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "vr_waveeditor.hpp"
#include "vr_weaponstudio.hpp"

#include "thirdparty/imgui/imgui.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_runtime.h"

#include "SDL_events.h"
#include "SDL_mouse.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

extern "C" int VR_IsActive(void);

namespace qvr::deathstudio
{

namespace
{

using geom::vec;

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
const PlaceSpot places[PlaceCount] = {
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
const Cause causes[] = {
    {"nail", "Nail", How::Nail, 9.f, "spike", -1, -1, -1.f, "A nail (9): a projectile, a light throw."},
    {"shotgun", "Shotgun, point-blank", How::Shot, 24.f, nullptr, -1, -1, -1.f, "A shotgun's six pellets at once (24): hitscan."},
    {"supershotgun", "Super shotgun", How::Shot, 56.f, nullptr, -1, -1, -1.f, "A super shotgun's fourteen pellets (56): a hard throw."},
    {"rocket", "Rocket", How::Splash, 110.f, "missile", -1, -1, -1.f, "A rocket bursting on him (110 splash): the hardest throw."},
    {"grenade", "Grenade", How::Splash, 110.f, "grenade", -1, -1, 0.05f, "A grenade bursting at his feet (110 splash): thrown up."},
    {"melee", "Melee (club)", How::Melee, 20.f, nullptr, -1, -1, -1.f, "A club's blow (20): blunt."},
    {"headshot", "Headshot", How::Shot, 24.f, nullptr, 1, -1, 0.92f, "A shot in the head: an almost pure collapse."},
    {"limbcut", "Limb cut", How::Cut, 0.f, nullptr, -1, -1, -1.f, "A sword's cut (the Cut picked): the dismemberment."},
    {"fall", "Fall from height", How::World, 10.f, nullptr, 0, PlaceHigh, -1.f, "Killed 280 units up: he falls dead (the air flail)."},
    {"burn", "Burn", How::Burn, 0.f, nullptr, -1, -1, -1.f, "Set alight: the flames' ticks kill him."},
    {"poison", "Poison", How::Poison, 2.f, "vr_poison", 0, -1, -1.f, "Bloodless ticks (2 every 0.4 s), no throw."},
    {"drown", "Drown", How::World, 10.f, nullptr, 0, PlaceInWater, -1.f, "Killed under water by the world (no throw): the liquids."},
};
// clang-format on
constexpr int causeCount = static_cast<int>(sizeof(causes) / sizeof(causes[0]));

// vr_test_cut's limbs (QC vr_limbs_test.qc VR_TestCut_Frame).
const char* const cutNames[] = {"Left arm", "Right arm", "Left leg", "Right leg", "Both legs", "Left forearm", "Left shin", "Head"};
constexpr int cutCount = 8;

const char* const motionNames[] = {"Standing", "Running at you"};

// ---- The behaviours the overlay names (what the drive's state says ran) ----

struct Chip
{
    const char* name;
    bool (*on)(const ragactive::State& s);
};
// clang-format off
const Chip chips[] = {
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

// ---- The tweaks: each behaviour's settings, by name (settingByName: a cvar, or a development build's tunable) ----

enum class Knob : za::U8
{
    None,
    Toggle,    // on (1) or off (0)
    Chance,    // 0..1: 0 off
    Threshold, // units/s: 0 off
    Strength,
    Time
};
struct Setting
{
    Knob        knob;
    const char* cvar;
    const char* label;
    float       lo, hi;
    const char* format;
};
struct Behaviour
{
    const char*           name;
    za::Array<Setting, 4> settings;
    const char*           help;
};
// clang-format off
const Behaviour behaviours[] = {
    {"Muscle fade", {{{Knob::Time, "vr_ragdoll_active_fade", "Lasts (x his death)", 0.25f, 3.f, "%.2fx"}}}, "How long the muscles hold, times his death animation's length: the legs give first, then the torso, the arms, the head."},
    {"Pelvis pin", {{{Knob::Strength, "vr_ragdoll_active_pin", "Pull (body weights)", 0.f, 2.f, "%.2f"}, {Knob::Time, "vr_ragdoll_active_pin_time", "Fades over (s)", 0.05f, 1.5f, "%.2f s"}}}, "His pelvis pulled along his death animation's at first (its throw back or forward kept)."},
    {"Headshot collapse", {{{Knob::Strength, "vr_ragdoll_active_headshot", "Strength left", 0.f, 1.f, "%.2f"}}}, "The strength a headshot or a beheading leaves: an almost pure collapse."},
    {"Stumble", {{{Knob::Threshold, "vr_ragdoll_active_stumble", "From (units/s)", 0.f, 320.f, "%.0f"}}}, "Dying on the move at least this fast, he stumbles on a step (Motion: Running at you)."},
    {"Wound hold", {{{Knob::Chance, "vr_ragdoll_active_wound", "Chance", 0.f, 1.f, "%.2f"}}}, "Hit in the body or a limb: a free hand goes to the wound."},
    {"Crawl", {{{Knob::Chance, "vr_ragdoll_active_crawl", "Chance", 0.f, 1.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_crawl_force", "Pull (body weights)", 0.f, 3.f, "%.2f"}, {Knob::Time, "vr_ragdoll_active_crawl_time", "Lasts (s)", 0.5f, 10.f, "%.1f s"}}}, "Lying face down, he crawls a few seconds on his arms."},
    {"Cockroach", {{{Knob::Toggle, "vr_ragdoll_active_crawl_back", "On", 0.f, 1.f, nullptr}}}, "One to crawl lying on his back flails there (his limbs pawing the air) instead of rolling over; as long as the crawl."},
    {"Catch / brace", {{{Knob::Toggle, "vr_ragdoll_active_env_brace", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_env_arms", "Arms", 0.f, 2.f, "%.2fx"}}}, "Falling onto a floor, a wall or a crate within reach: his arms go out and take the landing."},
    {"Wall slump", {{{Knob::Toggle, "vr_ragdoll_active_env_lean", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_env_slide", "Held up (body weights)", 0.f, 1.5f, "%.2f"}}}, "Dying with a wall behind him: a hand braced on it, he slides down it (Place: Wall behind)."},
    {"Ledge hang", {{{Knob::Toggle, "vr_ragdoll_active_env_ledge", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_env_grip", "Grip (body weights)", 0.f, 3.f, "%.2f"}, {Knob::Time, "vr_ragdoll_active_env_hang", "Hangs (s)", 0.1f, 6.f, "%.1f s"}}}, "Falling past a ledge's lip near a hand: he grabs it and hangs a moment (Place: Ledge behind)."},
    {"Grab", {{{Knob::Chance, "vr_ragdoll_active_grab", "Chance", 0.f, 1.f, "%.2f"}}}, "Falling, he grabs another near him."},
    {"Round him (all)", {{{Knob::Toggle, "vr_ragdoll_active_env", "On", 0.f, 1.f, nullptr}}}, "What is round him at all: the catch, the lean, the ledge, the grab."},
    {"Dismember writhe", {{{Knob::Toggle, "vr_ragdoll_active_dismember", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_writhe", "Writhe", 0.f, 3.f, "%.2fx"}, {Knob::Time, "vr_ragdoll_active_dismember_time", "Writhes (s)", 0.f, 10.f, "%.1f s"}, {Knob::Time, "vr_ragdoll_active_balance_time", "Balance (s)", 0.1f, 5.f, "%.1f s"}}}, "Losing a limb: his free hand to the stump and a writhe; on one leg a try at his balance (Cause: Limb cut)."},
    {"Liquids", {{{Knob::Toggle, "vr_ragdoll_active_liquids", "On", 0.f, 1.f, nullptr}, {Knob::Time, "vr_ragdoll_active_paddle", "Paddles (s)", 0.5f, 15.f, "%.1f s"}, {Knob::Time, "vr_ragdoll_active_flail", "Lava flail (s)", 0.2f, 6.f, "%.1f s"}}}, "Dying in water he paddles, his head held up; in lava or slime he flails (Place: In deep water, Water behind)."},
    {"Air flail", {{{Knob::Toggle, "vr_ragdoll_active_death_air", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_air_flail", "Flail", 0.f, 3.f, "%.2fx"}, {Knob::Strength, "vr_ragdoll_active_launch_spin", "Launch spin", 0.f, 3.f, "%.2fx"}}}, "Sent flying or falling from a height: his limbs flail, his body turned by the blow."},
    {"Procedural death", {{{Knob::Chance, "vr_ragdoll_active_baked", "Baked animation chance", 0.f, 1.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_proc_push", "Topple push (m/s)", 0.f, 8.f, "%.1f"}, {Knob::Strength, "vr_ragdoll_active_proc_steps", "Steps (most)", 0.f, 6.f, "%.0f"}, {Knob::Time, "vr_ragdoll_active_proc_collapse", "Knees give (x)", 0.2f, 3.f, "%.2fx"}}}, "Most deaths: no baked animation but a reel from the killing blow's way, a few stumbling steps, his knees giving, a topple (the baked one by its chance)."},
    {"Blow forces", {{{Knob::Strength, "vr_ragdoll_active_proc_light", "Nails, small hits", 0.f, 3.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_proc_shot", "Shotgun pellets", 0.f, 3.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_proc_blast", "Explosions", 0.f, 3.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_proc_melee", "Blunt blows", 0.f, 3.f, "%.2f"}}}, "A procedural death's force by the killing blow's kind (blades: vr_ragdoll_active_proc_blade)."},
    {"Twitches", {{{Knob::Chance, "vr_ragdoll_active_twitch_chance", "Chance", 0.f, 1.f, "%.2f"}, {Knob::Strength, "vr_ragdoll_active_twitch", "Spasms", 0.f, 12.f, "%.0f"}, {Knob::Strength, "vr_ragdoll_active_twitch_strength", "Strength", 0.f, 3.f, "%.2f"}}}, "Settled, the body may twitch a few weakening times (not a headshot's)."},
    {"Gun kept (armed)", {{{Knob::Toggle, "vr_agrunt_deathgun", "On", 0.f, 1.f, nullptr}, {Knob::Time, "vr_agrunt_deathgun_hold_min", "Holds at least (s)", 0.f, 5.f, "%.1f s"}, {Knob::Time, "vr_agrunt_deathgun_hold_max", "Holds at most (s)", 0.f, 8.f, "%.1f s"}}}, "An armed humanoid's ordinary death: his gun stays in his hand a while, then he lets go (sudden deaths drop it at once). Armed humanoids only: not among the studio's subjects yet."},
    {"Last shots (armed)", {{{Knob::Chance, "vr_agrunt_deathgun_shots_chance", "Chance", 0.f, 1.f, "%.2f"}, {Knob::Strength, "vr_agrunt_deathgun_shots", "Shots (most)", 1.f, 10.f, "%.0f"}, {Knob::Strength, "vr_agrunt_deathgun_wild", "Wild (deg)", 0.f, 60.f, "%.0f"}, {Knob::Strength, "vr_agrunt_deathgun_shots_hit", "Shots/nails (x chance)", 0.f, 4.f, "%.2fx"}}}, "Dying with a loaded gun he may squeeze off a few last shots as he falls, ever wilder (killed by shotgun pellets, nails or lightning: the chance times Shots/nails, at most 1). Armed humanoids only."},
    {"Dying stagger", {{{Knob::Toggle, "vr_ragdoll_active_proc_stagger", "On", 0.f, 1.f, nullptr}, {Knob::Strength, "vr_ragdoll_active_death_flail", "Arms flail", 0.f, 2.f, "%.2fx"}}}, "A procedural death's steps (a burning or poisoned one's too) are a shove's balance steps away from the blow, his feet on the floor, his arms flailing; then his legs give. Off: the old stumble, held up as he stepped."},
};
// clang-format on
constexpr int behaviourCount = static_cast<int>(sizeof(behaviours) / sizeof(behaviours[0]));

// The global multipliers (vr_ragactive.cpp deathGains).
const Setting globals[] = {
    {Knob::Strength, "vr_ragdoll_active_death_intensity", "Intensity", 0.f, 3.f, "%.2fx"},
    {Knob::Time, "vr_ragdoll_active_death_duration", "Duration", 0.2f, 5.f, "%.2fx"},
    {Knob::Strength, "vr_ragdoll_active_death_force", "Force", 0.f, 4.f, "%.2fx"},
};
const Setting channels[ragactive::channelCount] = {
    {Knob::Strength, "vr_ragdoll_active_death_legs", "Legs", 0.f, 3.f, "%.2fx"},
    {Knob::Strength, "vr_ragdoll_active_death_torso", "Torso", 0.f, 3.f, "%.2fx"},
    {Knob::Strength, "vr_ragdoll_active_death_arms", "Arms", 0.f, 3.f, "%.2fx"},
    {Knob::Strength, "vr_ragdoll_active_death_head", "Head", 0.f, 3.f, "%.2fx"},
};
const char* const channelNames[ragactive::channelCount] = {"legs", "torso", "arms", "head"};
const ImU32       channelColours[ragactive::channelCount] =
    {IM_COL32(240, 90, 80, 255), IM_COL32(240, 210, 70, 255), IM_COL32(110, 220, 100, 255), IM_COL32(90, 200, 240, 255)};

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

struct Studio
{
    bool open{false};
    bool askClose{false};
    bool wantMap{false};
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
    // The play.
    float speed{1.f};
    bool  paused{false};
    int   steps{0};
    bool  timescaleSet{false};
    // The camera.
    float     camYaw{200.f}, camPitch{12.f}, camDist{150.f};
    glm::vec2 pan{0.f};
    glm::vec3 focus{0.f};
    bool      haveFocus{false};
    glm::vec3 camOrg{0.f}, camFwd{1.f, 0.f, 0.f}, camRight{0.f, -1.f, 0.f}, camUp{0.f, 0.f, 1.f};
    bool      camSet{false};
    // The overlay.
    bool                                 showOverlay{true};
    bool                                 showBones{false}, showTargets{true};
    za::Array<Sample, historyMost>       history{};
    int                                  historyN{0};
    za::Array<float, chipCount>          seenAt{};
    za::Array<float, behaviourCount * 4> remembered{}; // a chance or threshold put back when its row is ticked on
    // The test (vr_deathstudio test) and the shot (vr_deathstudio shot).
    int            test{0}; // 0 none; else the step
    int            testCause{0};
    int            testFrames{0};
    testkit::Tally tally;
    int            shot{0}; // 0 none; 1 waiting for its time, 2.. frames paused before its screenshot
    float          shotTime{0.f};
    int            pendingPlay{-1};     // a play asked for before the hall was loaded
    bool           expandAll{false};    // every behaviour's settings shown (vr_deathstudio expand: the shots)
    bool           scrollTweaks{false}; // the window scrolled to the tweaks once
    int            camPlace{-1};        // the place the camera was last set round
};
Studio st; // seat-shared: the Death Studio, one debug tool (as the Reload Studio) on the server's subject

[[nodiscard]] bool inGame()
{
    return sv.active && svs.maxclients >= 1 && cls.state == ca_connected && cls.signon == SIGNONS;
}

[[nodiscard]] edict_t* player()
{
    edict_t* const own = progs::seatPlayer();
    return own ? own : progs::playerEdict();
}

[[nodiscard]] edict_t* subjectEnt()
{
    if (st.subject <= 0 || st.subject >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(st.subject);
    return e->free ? nullptr : e;
}

void listModels()
{
    toolgun::armed::refresh(); // (asked of QC once a map: the armed kinds listed once it answers)
    if (st.listed && st.armedGen == toolgun::armed::generation())
    {
        return;
    }
    st.listed     = true;
    st.armedGen   = toolgun::armed::generation();
    st.modelCount = 0;
    for (int i = 0; i < toolgun::spawnableCount() && st.modelCount < mostModels; i++)
    {
        if (ZA_STRCMP(toolgun::spawnableSection(i), "Monsters") != 0 || !toolgun::spawnableAvailable(i) ||
            !box3d::activeKindNamed(toolgun::spawnableClass(i)))
        {
            continue;
        }
        // (Its label kept: the toolgun's is one buffer, written again by the next call. The grunt first picked.)
        q_strlcpy(st.modelNames[static_cast<za::SizeT>(st.modelCount)].data(), toolgun::spawnableLabel(i), modelNameSize);
        if (!st.modelPicked && !ZA_STRCMP(toolgun::spawnableClass(i), "monster_army"))
        {
            st.model       = st.modelCount;
            st.modelPicked = true;
        }
        st.armedKind[static_cast<za::SizeT>(st.modelCount)] = -1;
        st.models[static_cast<za::SizeT>(st.modelCount++)]  = i;
    }
    // The armed humanoids (the toolgun's Armed Humanoid page's kinds: the grunt, the enforcer, the knights, AD's), each
    // holding the weapon picked (deathgun: the gun kept dying, the last shots, the sudden deaths' drops).
    for (int k = 0; k < toolgun::armed::kindCount() && st.modelCount < mostModels; k++)
    {
        q_snprintf(st.modelNames[static_cast<za::SizeT>(st.modelCount)].data(),
                   modelNameSize,
                   "Armed %s",
                   toolgun::armed::kindName(k));
        st.armedKind[static_cast<za::SizeT>(st.modelCount)] = k;
        st.models[static_cast<za::SizeT>(st.modelCount++)]  = -1;
    }
    st.model = za::clamp(st.model, 0, za::max(st.modelCount - 1, 0));
}

[[nodiscard]] int armedOf(int row)
{
    return row >= 0 && row < st.modelCount ? st.armedKind[static_cast<za::SizeT>(row)] : -1;
}

// An armed row's weapon when first picked: a shotgun if it holds one (its last shots), else its own (0).
[[nodiscard]] int defaultWeapon(int kind)
{
    return toolgun::armed::fits(kind, 4) != 0 ? 4 : 0;
}

// The Last Shots choice as the chance (vr_agrunt_deathgun_shots_chance's while it is "by chance").
[[nodiscard]] float lastShotsChance()
{
    return st.lastShots == 1 ? 1.f : st.lastShots == 2 ? 0.f : vr_agrunt_deathgun_shots_chance.value;
}

[[nodiscard]] const char* modelName(int row)
{
    return row >= 0 && row < st.modelCount ? st.modelNames[static_cast<za::SizeT>(row)].data() : "?";
}

[[nodiscard]] const Cause& causeOf(int i)
{
    return causes[za::clamp(i, 0, causeCount - 1)];
}

[[nodiscard]] int placeFor(int cause)
{
    const Cause& c = causeOf(cause);
    return c.place >= 0 ? c.place : st.place;
}

// ---- The progs' calls (the game's own damage) ----

void runGame(func_t fn)
{
    const int oldSelf = pr_global_struct->self, oldOther = pr_global_struct->other;
    pr_global_struct->time = sv.qcvm.time;
    pr_global_struct->self = EDICT_TO_PROG(player());
    PR_ExecuteProgram(fn);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

[[nodiscard]] func_t gameFn(const char* name)
{
    const func_t fn = progs::findFunction(name);
    if (!fn)
    {
        Con_Printf("deathstudio: no %s in the progs\n", name);
    }
    return fn;
}

// A global entity of the progs set to the world (hit_targ: as VR_TestKill_Frame leaves it).
void clearGlobalEnt(const char* name)
{
    const qcvm_t& vm = sv.qcvm;
    for (int i = 0; i < vm.progs->numglobaldefs; i++)
    {
        const ddef_t& def = vm.globaldefs[i];
        if ((def.type & ~DEF_SAVEGLOBAL) == ev_entity && def.s_name >= 0 && def.s_name < vm.stringssize &&
            !ZA_STRCMP(vm.strings + def.s_name, name))
        {
            reinterpret_cast<int*>(vm.globals)[def.ofs] = 0;
            return;
        }
    }
}

void hitEnd()
{
    if (const func_t fn = gameFn("VR_Hit_End"))
    {
        runGame(fn);
    }
    clearGlobalEnt("hit_targ");
}

void hitBegin(float kind, const glm::vec3& at, const glm::vec3& dir, bool projectile)
{
    if (projectile)
    {
        if (const func_t fn = gameFn("VR_Hit_BeginProjectile"))
        {
            progs::setVecParm(OFS_PARM0, at);
            progs::setVecParm(OFS_PARM1, dir);
            runGame(fn);
        }
        return;
    }
    if (const func_t fn = gameFn("VR_Hit_Begin"))
    {
        G_FLOAT(OFS_PARM0) = kind;
        G_FLOAT(OFS_PARM1) = -1.f;
        progs::setVecParm(OFS_PARM2, at);
        progs::setVecParm(OFS_PARM3, dir);
        runGame(fn);
    }
}

void hitBloodless(const glm::vec3& at, const glm::vec3& dir)
{
    if (const func_t fn = gameFn("VR_Hit_BeginBloodless"))
    {
        progs::setVecParm(OFS_PARM0, at);
        progs::setVecParm(OFS_PARM1, dir);
        runGame(fn);
    }
}

void hitZone(edict_t* t, int zone, const glm::vec3& at)
{
    if (const func_t fn = gameFn("VR_Hit_SetZone"))
    {
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(t);
        G_FLOAT(OFS_PARM1) = static_cast<float>(zone);
        progs::setVecParm(OFS_PARM2, at);
        runGame(fn);
    }
}

void damage(edict_t* t, edict_t* inflictor, edict_t* attacker, float amount)
{
    if (const func_t fn = gameFn("T_Damage"))
    {
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(t);
        G_INT(OFS_PARM1)   = EDICT_TO_PROG(inflictor);
        G_INT(OFS_PARM2)   = EDICT_TO_PROG(attacker);
        G_FLOAT(OFS_PARM3) = amount;
        runGame(fn);
    }
}

void radiusDamage(edict_t* inflictor, edict_t* attacker, float amount)
{
    if (const func_t fn = gameFn("T_RadiusDamage"))
    {
        G_INT(OFS_PARM0)   = EDICT_TO_PROG(inflictor);
        G_INT(OFS_PARM1)   = EDICT_TO_PROG(attacker);
        G_FLOAT(OFS_PARM2) = amount;
        G_INT(OFS_PARM3)   = EDICT_TO_PROG(attacker); // (spared: the onlooker, in god mode anyway)
        runGame(fn);
    }
}

// A QC test aid on `t` alone (QC's vr_test_only), as vr_ragtest.cpp's qcTest.
void qcTestOn(edict_t* t, cvar_t& cvar, const char* frame, float value)
{
    const func_t only = gameFn("VR_TestOnly"), fn = gameFn(frame);
    if (!only || !fn)
    {
        return;
    }
    G_INT(OFS_PARM0) = EDICT_TO_PROG(t);
    runGame(only);
    Cvar_SetValueQuick(&cvar, value);
    runGame(fn);
    Cvar_SetValueQuick(&cvar, 0.f);
    G_INT(OFS_PARM0) = EDICT_TO_PROG(EDICT_NUM(0));
    runGame(only);
}

// A point inflictor of class `classname` at `at` (freed after the blow).
[[nodiscard]] edict_t* makeInflictor(const char* classname, const glm::vec3& at)
{
    edict_t* e     = ED_Alloc();
    e->v.classname = PR_SetEngineString(classname ? classname : "vr_deathstudio_blow");
    e->v.origin[0] = at.x;
    e->v.origin[1] = at.y;
    e->v.origin[2] = at.z;
    e->v.owner     = EDICT_TO_PROG(player());
    SV_LinkEdict(e, false);
    return e;
}

// ---- The blow ----

// His facing turned by fromYaw: the way from him to where the blow comes from (level).
[[nodiscard]] glm::vec3 sourceSide(const edict_t* e)
{
    const float a = glm::radians(e->v.angles[1] + st.fromYaw);
    return glm::vec3{za::cos(a), za::sin(a), 0.f};
}

// Where the blow strikes him (on his box's face towards it) and its way (from the source through him).
void aimOn(const edict_t* e, float height, glm::vec3& at, glm::vec3& dir)
{
    const glm::vec3 s = sourceSide(e);
    const glm::vec3 across{s.y, -s.x, 0.f}; // (his left as you face him .. his right)
    const float     half = 0.5f * (e->v.maxs[0] - e->v.mins[0]);
    const float     lo = e->v.absmin[2], hi = e->v.absmax[2];
    at  = glm::vec3{e->v.origin[0], e->v.origin[1], lo + (hi - lo) * za::clamp(height, 0.f, 1.f)} + s * (half * 0.9f) +
          across * (st.side * half * 0.8f);
    dir = -s;
}

[[nodiscard]] int zoneOf(float height, float side)
{
    return height >= 0.84f ? 1 : height <= 0.4f ? 3 : za::abs(side) >= 0.55f ? 2 : 0;
}

void moveSubject(edict_t* e, const glm::vec3& origin)
{
    e->v.origin[0]   = origin.x;
    e->v.origin[1]   = origin.y;
    e->v.origin[2]   = origin.z;
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    e->v.flags = static_cast<float>(static_cast<int>(e->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(e, false);
}

void strike()
{
    edict_t* t = subjectEnt();
    if (!t || t->v.health <= 0.f)
    {
        Con_Printf("deathstudio: no subject to strike\n");
        st.phase = Phase::Idle;
        return;
    }
    const Cause&          c   = causeOf(st.causeUsed);
    const int             num = st.subject;
    const cvars::Override shots{vr_agrunt_deathgun_shots_chance, lastShotsChance()}; // (rolled as he dies)
    // Its death's rolls: the server's stream and its ragdoll's (Replay: the same again).
    srvrandom::seedNow(st.seed);
    ragtest::Force& f = ragtest::forceDeath(num);
    f.seeded          = true;
    f.seed            = st.seed;
    f.still           = st.motion == 0;
    f.walk            = glm::vec3{0.f};
    if (st.motion == 1)
    {
        const float yaw = glm::radians(t->v.angles[1]);
        f.walk = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * za::max(1.5f * vr_ragdoll_active_stumble.value, 160.f);
    }
    if (st.placeUsed == PlaceHigh)
    {
        moveSubject(t, vec(t->v.origin) + glm::vec3{0.f, 0.f, highLift});
    }
    st.gunArmed        = progs::fields().vr_ag_prop >= 0 && progs::fieldInt(t, progs::fields().vr_ag_prop) != 0;
    const float height = c.height >= 0.f ? c.height : st.height;
    glm::vec3   at{0.f}, dir{0.f};
    aimOn(t, height, at, dir);
    st.shotAt       = at;
    st.shotFrom     = at - dir * 48.f;
    st.struckAt     = sv.qcvm.time;
    st.phase        = Phase::Watching;
    const int fType = progs::fields().vr_ar_type, fMask = progs::fields().vr_ar_mask;
    if (fType >= 0 && fMask >= 0)
    {
        progs::setFieldFloat(t, fType, 0.f); // (no armour to soak the blow: as VR_TestKill_Frame)
        progs::setFieldFloat(t, fMask, 0.f);
    }
    edict_t* const pl = player();
    switch (c.how)
    {
        case How::Cut:
            qcTestOn(t, vr_test_cut, "VR_TestCut_Frame", static_cast<float>(st.cut + 1));
            return;
        case How::Burn:
            if (const func_t fn = gameFn("VR_Burn_Ignite"))
            {
                t->v.health      = 3.f; // (its flames' first ticks kill)
                G_INT(OFS_PARM0) = EDICT_TO_PROG(t);
                G_INT(OFS_PARM1) = EDICT_TO_PROG(pl);
                progs::setVecParm(OFS_PARM2, at);
                progs::setVecParm(OFS_PARM3, dir);
                G_FLOAT(OFS_PARM4) = 0.f;
                runGame(fn);
            }
            return;
        case How::Poison:
            t->v.health = 6.f;
            st.ticks    = 0;
            st.phaseAt  = sv.qcvm.time;
            st.phase    = Phase::Ticking;
            return;
        default:
            break;
    }
    t->v.health        = 1.f;
    const float amount = st.gibs ? c.damage : za::min(c.damage, safeDamage);
    // Without Gibs a hard blow's damage is held under a gib's, its throw kept as the real blow's (vr_kill_push scaled
    // by the throw's share: min(700, damage * 14), QC T_Damage).
    const float           ratio = za::min(700.f, c.damage * 14.f) / za::max(za::min(700.f, amount * 14.f), 1.f);
    const cvars::Override push{vr_kill_push, vr_kill_push.value * ratio};
    hitEnd();
    if (c.how == How::World)
    {
        hitBloodless(at, dir);
        damage(t, EDICT_NUM(0), EDICT_NUM(0), amount);
        hitEnd();
        return;
    }
    const int zone = c.zone >= 0 ? c.zone : zoneOf(height, st.side);
    if (c.how == How::Splash)
    {
        edict_t* const inf = makeInflictor(c.inflictor, at - dir * 4.f);
        hitBegin(6.f, at, dir, false);       // (QVR_HITKIND_SPLASH)
        radiusDamage(inf, pl, amount + 8.f); // (its share lost to the 16 units to his middle: 0.5 a unit)
        hitEnd();
        ED_Free(inf);
        return;
    }
    edict_t* const inf = makeInflictor(c.inflictor, at - dir * 24.f);
    hitBegin(c.how == How::Melee ? 1.f : 5.f, at, dir, c.how == How::Nail);
    hitZone(t, zone, at);
    damage(t, inf, pl, amount);
    hitEnd();
    ED_Free(inf);
}

// A poison's next tick (bloodless, no throw: the attacker the world).
void poisonTick()
{
    edict_t* t = subjectEnt();
    if (!t || t->v.health <= 0.f)
    {
        st.phase = Phase::Watching;
        return;
    }
    if (sv.qcvm.time < st.phaseAt)
    {
        return;
    }
    const Cause&          c = causeOf(st.causeUsed);
    const cvars::Override shots{vr_agrunt_deathgun_shots_chance, lastShotsChance()};
    glm::vec3             at{0.f}, dir{0.f};
    aimOn(t, 0.6f, at, dir);
    edict_t* const inf = makeInflictor(c.inflictor, vec(t->v.origin));
    // Its poison for the tick (rvrag M6): the killing blow is known as a poison's by the subject's .vr_adpoison being
    // the inflictor (VR_Ragdoll_NoteDeathBlow, as AD's poison ticks); put back after it.
    const int fPoison = progs::fields().vr_adpoison;
    const int was     = fPoison >= 0 ? progs::fieldInt(t, fPoison) : 0;
    if (fPoison >= 0)
    {
        progs::fieldInt(t, fPoison) = EDICT_TO_PROG(inf);
    }
    hitEnd();
    hitBloodless(at, dir);
    damage(t, inf, EDICT_NUM(0), c.damage);
    hitEnd();
    if (fPoison >= 0 && !t->free)
    {
        progs::fieldInt(t, fPoison) = was;
    }
    ED_Free(inf);
    st.ticks++;
    st.phaseAt = sv.qcvm.time + 0.4;
}

// ---- The run ----

void resetWatch()
{
    st.struckAt   = -1.0;
    st.historyN   = 0;
    st.died       = false;
    st.ragdolled  = false;
    st.gibbed     = false;
    st.deadFrames = 0;
    st.ragFrames  = 0;
    st.gunArmed   = false;
    st.gunHeld    = false;
    st.gunAtOnce  = false;
    st.gunHold    = 0.f;
    st.gunShots   = 0;
    st.gunFired   = 0;
    for (float& s : st.seenAt)
    {
        s = -1.f;
    }
}

// A fresh subject at its place, then the blow (cause `cause`, the seed now).
void play(int cause)
{
    if (!inGame() || ZA_STRCMP(sv.name, hallMap) != 0)
    {
        if (st.open && st.wantMap)
        {
            st.pendingPlay = cause; // (played once the hall is loaded)
            return;
        }
        Con_Printf("deathstudio: not in the test hall yet (%s)\n", hallMap);
        return;
    }
    const progs::ServerVm vm;
    listModels();
    if (st.modelCount == 0)
    {
        Con_Printf("deathstudio: no humanoid with a driven ragdoll to spawn\n");
        return;
    }
    st.causeUsed = za::clamp(cause, 0, causeCount - 1);
    st.cause     = st.causeUsed;
    st.placeUsed = placeFor(st.causeUsed);
    resetWatch();
    Cbuf_InsertText("vr_knockdown_test 20\nvr_scene_clean all\n"); // (every monster and what lay about removed)
    st.subject = 0;
    st.phase   = Phase::Cleaning;
    st.phaseAt = sv.qcvm.time + cleanWait;
    st.paused  = false;
    st.steps   = 0;
}

void makeSubject()
{
    const int        row = za::clamp(st.model, 0, st.modelCount - 1);
    const PlaceSpot& at  = places[st.placeUsed];
    srvrandom::seedNow(st.seed ^ 0x5eedu);
    const progs::ToolSpawn plain; // (the plain monster, never its armed replacement)
    const int              kind = armedOf(row);
    if (kind >= 0 && st.weaponFor != row)
    {
        st.weapon    = defaultWeapon(kind);
        st.weaponFor = row;
    }
    edict_t* e = kind >= 0 ? toolgun::armed::spawnAt(kind, st.weapon, 0, at.feet, at.yaw)
                           : toolgun::spawnEntryAt(st.models[static_cast<za::SizeT>(row)], at.feet, at.yaw);
    if (!e)
    {
        Con_Printf("deathstudio: %s could not be spawned\n", modelName(row));
        st.phase = Phase::Idle;
        return;
    }
    st.subject = NUM_FOR_EDICT(e);
    st.phase   = Phase::Settling;
    st.phaseAt = sv.qcvm.time + settleWait;
    if (!st.haveFocus || st.test != 0 || st.camPlace != st.placeUsed)
    {
        st.camPlace  = st.placeUsed;
        st.camYaw    = at.yaw + 150.f;
        st.pan       = glm::vec2{st.camDist * 0.3f, 0.f};
        st.haveFocus = false;
    }
}

// The armed subject's gun as deathgun keeps it (QC .vr_ag_prop, .vr_ag_dg_until, _shots, _fired, _since).
void sampleGun(edict_t* t)
{
    const int prop = progs::fields().vr_ag_prop;
    if (!t || t->free || prop < 0)
    {
        return;
    }
    const int until = progs::fields().vr_ag_dg_until, since = progs::fields().vr_ag_dg_since;
    const int shots = progs::fields().vr_ag_dg_shots, fired = progs::fields().vr_ag_dg_fired;
    if (!st.died)
    {
        st.gunArmed = st.gunArmed || progs::fieldInt(t, prop) != 0; // (armed until he dies: also seen as struck)
        return;
    }
    if (!st.gunArmed || until < 0 || st.gunHeld || st.gunAtOnce)
    {
        if (st.gunHeld && fired >= 0)
        {
            st.gunFired = za::max(st.gunFired, static_cast<int>(progs::fieldFloat(t, fired)));
        }
        return;
    }
    const float u = progs::fieldFloat(t, until);
    if (u > 0.f)
    {
        st.gunHeld  = true;
        st.gunHold  = u - progs::fieldFloatOr(t, since, u);
        st.gunShots = shots >= 0 ? static_cast<int>(progs::fieldFloat(t, shots)) : 0;
    }
    else
    {
        st.gunAtOnce = true; // (a sudden death's: an explosion, a headshot, gibbed, its gun arm cut)
    }
}

void sample()
{
    edict_t* const t = subjectEnt();
    if (st.struckAt < 0.0)
    {
        return;
    }
    if (t && t->v.health <= 0.f)
    {
        st.died = true;
    }
    st.deadFrames += st.died ? 1 : 0;
    sampleGun(t);
    const ragactive::State* s = st.subject > 0 ? box3d::activeState(st.subject) : nullptr;
    if (st.subject > 0 && box3d::isRagdoll(st.subject))
    {
        st.ragdolled = true;
    }
    st.ragFrames += st.ragdolled ? 1 : 0;
    st.gibbed = st.died && !st.ragdolled && (st.deadFrames > 60 || !t); // (thrown into gibs: no ragdoll made)
    if (!s || st.historyN >= historyMost)
    {
        return;
    }
    const float t0 = static_cast<float>(sv.qcvm.time - st.struckAt);
    for (int i = 0; i < chipCount; i++)
    {
        float& seen = st.seenAt[static_cast<za::SizeT>(i)];
        if (seen < 0.f && chips[i].on(*s))
        {
            seen = t0;
        }
    }
    if (!s->death.on && !s->on)
    {
        return;
    }
    Sample& h = st.history[static_cast<za::SizeT>(st.historyN++)];
    h.t       = t0;
    for (int ch = 0; ch < ragactive::channelCount; ch++)
    {
        h.ch[static_cast<za::SizeT>(ch)] = ragactive::deathChannel(*s, static_cast<ragactive::Channel>(ch), sv.qcvm.time);
    }
    h.pin = s->pin.force > 0.f ? ragactive::fadeAt(s->pin.fade, static_cast<float>(sv.qcvm.time - s->begun)) * s->pin.force
                               : 0.f;
    h.mean = ragtool::physics::sample(st.subject).strength;
}

// Each client frame: the hall, the run's steps (by the server's time), the samples.
void runFrame()
{
    if (!inGame())
    {
        return;
    }
    if (st.wantMap)
    {
        if (ZA_STRCMP(sv.name, hallMap) != 0)
        {
            return;
        }
        st.wantMap = false;
        if (st.pendingPlay >= 0)
        {
            const int c    = st.pendingPlay;
            st.pendingPlay = -1;
            play(c);
            return;
        }
    }
    if (ZA_STRCMP(sv.name, hallMap) != 0)
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t* const        p = player();
    if (!st.flagsSet || !(static_cast<int>(p->v.flags) & FL_NOTARGET))
    {
        p->v.flags  = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | FL_NOTARGET);
        st.flagsSet = true;
    }
    const bool newFrame = sv.qcvm.time != st.lastTime;
    st.lastTime         = sv.qcvm.time;
    if (!newFrame)
    {
        return;
    }
    switch (st.phase)
    {
        case Phase::Cleaning:
            if (sv.qcvm.time >= st.phaseAt)
            {
                makeSubject();
            }
            break;
        case Phase::Settling:
            if (sv.qcvm.time >= st.phaseAt)
            {
                strike();
            }
            break;
        case Phase::Ticking:
            poisonTick();
            break;
        default:
            break;
    }
    sample();
}

// ---- The tweaks ----

[[nodiscard]] cvar_t* settingVar(const Setting& s)
{
    return s.cvar ? settingByName(s.cvar) : nullptr;
}

// One setting's row; `slot` its remembered value's (a chance or threshold ticked off and on again).
void settingRow(const Setting& s, int slot)
{
    cvar_t* const var = settingVar(s);
    if (!var)
    {
        return;
    }
    ImGui::PushID(s.cvar);
    float v = var->value;
    if (s.knob == Knob::Toggle)
    {
        bool on = v != 0.f;
        if (ImGui::Checkbox(s.label, &on))
        {
            Cvar_SetValueQuick(var, on ? 1.f : 0.f);
        }
    }
    else
    {
        if (s.knob == Knob::Chance || s.knob == Knob::Threshold)
        {
            bool   on  = v > 0.f;
            float& mem = st.remembered[static_cast<za::SizeT>(za::clamp(slot, 0, behaviourCount * 4 - 1))];
            if (ImGui::Checkbox("##on", &on))
            {
                if (!on)
                {
                    mem = v;
                    Cvar_SetValueQuick(var, 0.f);
                }
                else
                {
                    const float def = var->default_string ? static_cast<float>(Q_atof(var->default_string)) : 0.f;
                    Cvar_SetValueQuick(var, mem > 0.f ? mem : def > 0.f ? def : s.knob == Knob::Chance ? 1.f : 90.f);
                }
                v = var->value;
            }
            if (ImGui::IsItemHovered())
            {
                ImGui::SetTooltip(s.knob == Knob::Chance ? "On or off (off: its chance 0)" : "On or off (off: 0, never)");
            }
            ImGui::SameLine();
        }
        ImGui::SetNextItemWidth(170.f);
        if (ImGui::SliderFloat(s.label, &v, s.lo, s.hi, s.format ? s.format : "%.2f"))
        {
            Cvar_SetValueQuick(var, v);
        }
    }
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("%s (default %s)", s.cvar, var->default_string ? var->default_string : "?");
    }
    ImGui::PopID();
}

template <typename F>
void forEachSetting(F&& fn)
{
    for (const Setting& s : globals)
    {
        fn(s, "Global");
    }
    for (const Setting& s : channels)
    {
        fn(s, "Channel");
    }
    for (const Behaviour& b : behaviours)
    {
        for (const Setting& s : b.settings)
        {
            if (s.knob != Knob::None)
            {
                fn(s, b.name);
            }
        }
    }
}

void resetSettings()
{
    int n = 0;
    forEachSetting([&](const Setting& s, const char*)
    {
        cvar_t* const var = settingVar(s);
        if (var && var->default_string && ZA_STRCMP(var->string, var->default_string) != 0)
        {
            Cvar_SetQuick(var, var->default_string);
            n++;
        }
    });
    Con_Printf("deathstudio: %d setting%s back to their defaults\n", n, n == 1 ? "" : "s");
}

// The changed settings written for review (quakevr/proposed_defaults/deathstudio_<time>.cfg; `name`: that file's
// name instead): the settings changed, -1 not written.
int saveForReview(const char* name)
{
    za::String out =
        "// The Death Studio's settings changed from their defaults, for review (vr_deathstudio.cpp): each\n"
        "// line `name \"value\" // default \"old\", its row`. Nothing here is a shipped default until he says so.\n";
    int n = 0;
    forEachSetting([&](const Setting& s, const char* row)
    {
        cvar_t* const var = settingVar(s);
        if (var && var->default_string && ZA_STRCMP(var->string, var->default_string) != 0)
        {
            out += va("%s \"%s\" // default \"%s\", Death Studio > %s > %s\n",
                      var->name,
                      var->string,
                      var->default_string,
                      row,
                      s.label);
            n++;
        }
    });
    const za::String dir = za::String{com_gamedir} + "/proposed_defaults";
    files::createDirectories(dir.cStr());
    const za::String path = name ? dir + "/" + name : dir + "/deathstudio_" + files::timestamp(time(nullptr)) + ".cfg";
    if (!files::writeText(path.cStr(), out.toStringView()))
    {
        Con_Printf("deathstudio: %s COULD NOT BE WRITTEN\n", path.cStr());
        return -1;
    }
    Con_Printf("deathstudio: saved %d setting%s for review: %s\n", n, n == 1 ? "" : "s", path.cStr());
    return n;
}

// ---- The window ----

void setSpeed(float s)
{
    st.speed = za::clamp(s, 0.1f, 1.f);
}

// The dial: where the blow comes from, round him (0 his front, seen from above: his front up).
void dial()
{
    const float  r = 34.f;
    const ImVec2 o = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("dial", ImVec2(2.f * r + 8.f, 2.f * r + 8.f));
    const ImVec2 c{o.x + r + 4.f, o.y + r + 4.f};
    if (ImGui::IsItemActive())
    {
        const ImVec2 m = ImGui::GetIO().MousePos;
        // (Up the screen his front; the angle counter-clockwise from it, as fromYaw turns his facing.)
        st.fromYaw = glm::degrees(za::atan2(-(m.x - c.x), -(m.y - c.y)));
    }
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddCircleFilled(c, r, IM_COL32(40, 40, 48, 255));
    dl->AddCircle(c, r, IM_COL32(150, 150, 160, 255));
    dl->AddTriangleFilled(ImVec2(c.x, c.y - 9.f),
                          ImVec2(c.x - 6.f, c.y + 5.f),
                          ImVec2(c.x + 6.f, c.y + 5.f),
                          IM_COL32(200, 200, 200, 255)); // (him, facing up)
    const float  a = glm::radians(st.fromYaw);
    const ImVec2 src{c.x - za::sin(a) * r, c.y - za::cos(a) * r};
    dl->AddLine(src, c, IM_COL32(255, 120, 60, 255), 2.f);
    dl->AddCircleFilled(src, 4.f, IM_COL32(255, 120, 60, 255));
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("Where the blow comes from (drag): his front up. Or left-click on him in the view.");
    }
}

// An armed subject's weapon (the codes its kind holds) and its last shots.
void weaponRows()
{
    const int kind = armedOf(st.model);
    if (kind < 0)
    {
        return;
    }
    if (st.weaponFor != st.model)
    {
        st.weapon    = defaultWeapon(kind);
        st.weaponFor = st.model;
    }
    ImGui::SetNextItemWidth(220.f);
    if (ImGui::BeginCombo("Weapon", toolgun::armed::codeName(st.weapon)))
    {
        for (const int code : {0, -1})
        {
            if (ImGui::Selectable(toolgun::armed::codeName(code), st.weapon == code))
            {
                st.weapon = code;
            }
        }
        for (int i = 0; i < toolgun::armed::weaponCount(); i++)
        {
            const int code = toolgun::armed::weaponCode(i);
            if (toolgun::armed::fits(kind, code) == 0)
            {
                continue;
            }
            ImGui::PushID(code);
            if (ImGui::Selectable(toolgun::armed::codeName(code), st.weapon == code))
            {
                st.weapon = code;
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    const char* shotNames[] = {"By chance", "Always", "Never"};
    ImGui::SetNextItemWidth(220.f);
    ImGui::Combo("Last shots", &st.lastShots, shotNames, 3);
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip(
            "Dying with a loaded gun he may squeeze off last shots as he falls: by "
            "vr_agrunt_deathgun_shots_chance (%.2f), every time or never (the studio's alone). Sudden "
            "deaths (rocket, grenade, headshot, a cut gun arm, gibs) drop the gun at once.",
            vr_agrunt_deathgun_shots_chance.value);
    }
}

void choiceRows()
{
    listModels();
    const char* names[mostModels];
    for (int i = 0; i < st.modelCount; i++)
    {
        names[i] = modelName(i);
    }
    ImGui::SetNextItemWidth(220.f);
    ImGui::Combo("Humanoid", &st.model, names, st.modelCount);
    weaponRows();
    const char* placeNames[PlaceCount];
    for (int i = 0; i < PlaceCount; i++)
    {
        placeNames[i] = places[i].label;
    }
    ImGui::SetNextItemWidth(220.f);
    ImGui::Combo("Place", &st.place, placeNames, PlaceCount);
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("%s", places[za::clamp(st.place, 0, PlaceCount - 1)].help);
    }
    const char* causeNames[causeCount];
    for (int i = 0; i < causeCount; i++)
    {
        causeNames[i] = causes[i].label;
    }
    ImGui::SetNextItemWidth(220.f);
    ImGui::Combo("Cause", &st.cause, causeNames, causeCount);
    const Cause& c = causeOf(st.cause);
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("%s", c.help);
    }
    if (c.how == How::Cut)
    {
        ImGui::SetNextItemWidth(220.f);
        ImGui::Combo("Cut", &st.cut, cutNames, cutCount);
    }
    if (c.place >= 0)
    {
        ImGui::TextDisabled("(its own place: %s)", places[c.place].label);
    }
    ImGui::SetNextItemWidth(220.f);
    ImGui::Combo("Motion", &st.motion, motionNames, 2);
    dial();
    ImGui::SameLine();
    ImGui::BeginGroup();
    ImGui::SetNextItemWidth(150.f);
    ImGui::SliderFloat("From", &st.fromYaw, -180.f, 180.f, "%.0f deg");
    ImGui::SetNextItemWidth(150.f);
    ImGui::SliderFloat("Height", &st.height, 0.f, 1.f, "%.2f");
    ImGui::SetNextItemWidth(150.f);
    ImGui::SliderFloat("Across", &st.side, -1.f, 1.f, "%.2f");
    ImGui::Checkbox("Gibs", &st.gibs);
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("Off: a hard blow's damage held under a gib's (its throw kept as the real blow's)");
    }
    ImGui::EndGroup();
}

void transportRows()
{
    if (ImGui::Button("Play"))
    {
        st.seed = static_cast<za::U32>(rand()) % 99991u + 1u;
        play(st.cause);
    }
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("A fresh subject, then the blow, with a new seed");
    }
    ImGui::SameLine();
    if (ImGui::Button("Replay"))
    {
        play(st.cause);
    }
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("The same death again: the same seed (and the settings as they are now)");
    }
    ImGui::SameLine();
    int seed = static_cast<int>(st.seed);
    ImGui::SetNextItemWidth(90.f);
    if (ImGui::InputInt("Seed", &seed, 0, 0))
    {
        st.seed = static_cast<za::U32>(za::max(seed, 1));
    }
    ImGui::SameLine();
    if (ImGui::Button("Random"))
    {
        st.seed = static_cast<za::U32>(rand()) % 99991u + 1u;
    }
    ImGui::SetNextItemWidth(160.f);
    float speed = st.speed;
    if (ImGui::SliderFloat("Speed", &speed, 0.1f, 1.f, "%.2fx"))
    {
        setSpeed(speed);
    }
    ImGui::SameLine();
    if (ImGui::Button(st.paused ? "Run" : "Pause"))
    {
        st.paused = !st.paused;
        st.steps  = 0;
    }
    ImGui::SameLine();
    if (ImGui::Button("Step"))
    {
        st.paused = true;
        st.steps++;
    }
    const char* phase = st.phase == Phase::Cleaning   ? "clearing the hall"
                        : st.phase == Phase::Settling ? "standing"
                        : st.phase == Phase::Ticking  ? "poisoned"
                        : st.phase == Phase::Watching
                            ? (st.gibbed      ? "gibbed"
                               : st.ragdolled ? "dying"
                                              : "struck")
                            : "idle";
    ImGui::TextDisabled("%s | %s | seed %u%s",
                        modelName(st.model),
                        phase,
                        static_cast<unsigned>(st.seed),
                        st.paused ? " | PAUSED" : "");
}

void cameraRows()
{
    ImGui::Checkbox("Overlay", &st.showOverlay);
    ImGui::SameLine();
    ImGui::Checkbox("Targets", &st.showTargets);
    ImGui::SameLine();
    ImGui::Checkbox("Bones", &st.showBones);
    ImGui::SameLine();
    bool log = vr_debug_ragdoll.value != 0.f;
    if (ImGui::Checkbox("Log", &log))
    {
        Cvar_SetValueQuick(&vr_debug_ragdoll, log ? 1.f : 0.f);
    }
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("vr_debug_ragdoll: each death's line on the console (its behaviours, its rolls)");
    }
    if (ImGui::Button("Reset Camera"))
    {
        st.camPitch = 12.f;
        st.camDist  = 150.f;
        st.pan      = glm::vec2{st.camDist * 0.3f, 0.f};
        st.camYaw   = places[st.placeUsed].yaw + 150.f;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("Right drag orbits, middle drag pans, the wheel zooms.");
}

void tweakRows()
{
    ImGui::TextDisabled("Every dying muscle, the timeline, the forces (1: as shipped)");
    for (const Setting& s : globals)
    {
        settingRow(s, 0);
    }
    ImGui::SeparatorText("Channels");
    for (const Setting& s : channels)
    {
        settingRow(s, 0);
    }
    ImGui::SeparatorText("Behaviours");
    for (int b = 0; b < behaviourCount; b++)
    {
        const Behaviour& row = behaviours[b];
        bool             any = false;
        for (const Setting& s : row.settings)
        {
            any = any || settingVar(s) != nullptr;
        }
        if (!any)
        {
            continue; // (its settings not in this build: a release's tunables, a setting not shipped yet)
        }
        ImGui::PushID(b);
        if (st.expandAll)
        {
            ImGui::SetNextItemOpen(true);
        }
        if (ImGui::TreeNode(row.name))
        {
            ImGui::TextWrapped("%s", row.help);
            for (int k = 0; k < 4; k++)
            {
                const Setting& s = row.settings[static_cast<za::SizeT>(k)];
                if (s.knob != Knob::None)
                {
                    settingRow(s, b * 4 + k);
                }
            }
            ImGui::TreePop();
        }
        ImGui::PopID();
    }
    ImGui::Separator();
    if (ImGui::Button("Reset to Defaults"))
    {
        resetSettings();
    }
    ImGui::SameLine();
    if (ImGui::Button("Save as Defaults for Review"))
    {
        (void)saveForReview(nullptr);
    }
    if (ImGui::IsItemHovered())
    {
        ImGui::SetTooltip("The changed settings written to quakevr/proposed_defaults/deathstudio_<time>.cfg for review");
    }
}

void drawWindow()
{
    const ImVec2 size = ImGui::GetIO().DisplaySize;
    ImGui::SetNextWindowSize(ImVec2(470.f, za::max(size.y - 40.f, 300.f)), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(size.x - 490.f, 20.f), ImGuiCond_FirstUseEver);
    bool       keep  = true;
    const bool shown = ImGui::Begin("Death Studio", &keep, ImGuiWindowFlags_NoSavedSettings);
    if (!keep)
    {
        st.askClose = true;
    }
    if (shown)
    {
        const auto section = [](const char* name, void (*rows)())
        {
            ImGui::SeparatorText(name);
            ImGui::PushID(name);
            rows();
            ImGui::PopID();
        };
        section("Death", choiceRows);
        section("Play", transportRows);
        section("View", cameraRows);
        if (st.scrollTweaks) // (vr_deathstudio expand 1: the tweaks scrolled to the top, for the shots)
        {
            ImGui::SetScrollHereY(0.f);
            st.scrollTweaks = false;
        }
        section("Tweaks", tweakRows);
    }
    ImGui::End();
}

// The overlay: the behaviours that ran and the channels' strengths over the death's time.
void drawOverlay()
{
    if (!st.showOverlay)
    {
        return;
    }
    ImGui::SetNextWindowPos(ImVec2(12.f, ImGui::GetIO().DisplaySize.y - 12.f), ImGuiCond_Always, ImVec2(0.f, 1.f));
    ImGui::SetNextWindowBgAlpha(0.7f);
    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize |
                                       ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                                       ImGuiWindowFlags_NoNav;
    if (ImGui::Begin("Death Studio Overlay", nullptr, flags))
    {
        const Cause& c = causeOf(st.causeUsed);
        const float  t = st.struckAt >= 0.0 ? static_cast<float>(sv.qcvm.time - st.struckAt) : 0.f;
        ImGui::Text("%s: %s at %s  %.2f s  x%.2f%s",
                    modelName(st.model),
                    c.label,
                    places[st.placeUsed].label,
                    t,
                    st.speed,
                    st.paused ? "  PAUSED" : "");
        if (st.gunHeld)
        {
            ImGui::TextColored(ImVec4(1.f, 0.85f, 0.4f, 1.f),
                               "gun kept dying %.1f s, last shots %d of %d",
                               st.gunHold,
                               st.gunFired,
                               st.gunShots);
        }
        else if (st.gunAtOnce)
        {
            ImGui::TextColored(ImVec4(1.f, 0.6f, 0.4f, 1.f), "gun dropped at once (a sudden death)");
        }
        // The behaviours: lit once they ran (and when, after the blow).
        int shownChips = 0;
        for (int i = 0; i < chipCount; i++)
        {
            const float at = st.seenAt[static_cast<za::SizeT>(i)];
            if (shownChips % 5 != 0)
            {
                ImGui::SameLine();
            }
            if (at >= 0.f)
            {
                ImGui::TextColored(ImVec4(0.45f, 1.f, 0.5f, 1.f), "[%s %.1f]", chips[i].name, at);
            }
            else
            {
                ImGui::TextDisabled("%s", chips[i].name);
            }
            shownChips++;
        }
        if (st.gibbed)
        {
            ImGui::TextColored(ImVec4(1.f, 0.4f, 0.3f, 1.f), "gibbed: no ragdoll (Gibs on, or a blow past it)");
        }
        // The chart: each channel's strength (0..1.5) over the death's time.
        const ImVec2 o = ImGui::GetCursorScreenPos();
        const ImVec2 sz{380.f, 90.f};
        ImGui::Dummy(sz);
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(o, ImVec2(o.x + sz.x, o.y + sz.y), IM_COL32(20, 20, 26, 220));
        dl->AddLine(ImVec2(o.x, o.y + sz.y * (1.f - 1.f / 1.5f)),
                    ImVec2(o.x + sz.x, o.y + sz.y * (1.f - 1.f / 1.5f)),
                    IM_COL32(80, 80, 90, 255));
        const float span = st.historyN > 0 ? za::max(st.history[static_cast<za::SizeT>(st.historyN - 1)].t, 3.f) : 3.f;
        const auto  px   = [&](float tt, float v)
        {
            return ImVec2(o.x + sz.x * za::clamp(tt / span, 0.f, 1.f), o.y + sz.y * (1.f - za::clamp(v / 1.5f, 0.f, 1.f)));
        };
        for (int i = 1; i < st.historyN; i++)
        {
            const Sample& a = st.history[static_cast<za::SizeT>(i - 1)];
            const Sample& b = st.history[static_cast<za::SizeT>(i)];
            for (int ch = 0; ch < ragactive::channelCount; ch++)
            {
                const auto k = static_cast<za::SizeT>(ch);
                dl->AddLine(px(a.t, a.ch[k]), px(b.t, b.ch[k]), channelColours[ch], 1.5f);
            }
            dl->AddLine(px(a.t, a.pin), px(b.t, b.pin), IM_COL32(220, 220, 220, 140), 1.f);
            dl->AddLine(px(a.t, a.mean), px(b.t, b.mean), IM_COL32(220, 90, 230, 255), 1.f);
        }
        for (int ch = 0; ch < ragactive::channelCount; ch++)
        {
            const float now = st.historyN > 0
                                  ? st.history[static_cast<za::SizeT>(st.historyN - 1)].ch[static_cast<za::SizeT>(ch)]
                                  : 0.f;
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(channelColours[ch]), "%s %.2f", channelNames[ch], now);
            ImGui::SameLine();
        }
        ImGui::TextColored(ImVec4(0.86f, 0.35f, 0.9f, 1.f), "mean");
        ImGui::SameLine();
        ImGui::TextDisabled("pin (grey)  %.1f s shown", span);
    }
    ImGui::End();
}

// ---- The camera and the mouse over the scene ----

constexpr float camOrbitSpeed = 0.3f;
constexpr float camPanSpeed   = 0.0025f;
constexpr float camZoomStep   = 0.1f;

// A left click on the standing subject sets where the blow strikes: from the camera's side, the point on his box.
void clickAim()
{
    edict_t* const t = subjectEnt();
    if (!t || t->v.health <= 0.f || !st.camSet)
    {
        return;
    }
    const ImGuiIO&  io = ImGui::GetIO();
    const float     w = za::max(io.DisplaySize.x, 1.f), h = za::max(io.DisplaySize.y, 1.f);
    const float     nx = 2.f * io.MousePos.x / w - 1.f, ny = 1.f - 2.f * io.MousePos.y / h;
    const float     tx = za::sin(glm::radians(r_refdef.fov_x * 0.5f)) / za::cos(glm::radians(r_refdef.fov_x * 0.5f));
    const float     ty = za::sin(glm::radians(r_refdef.fov_y * 0.5f)) / za::cos(glm::radians(r_refdef.fov_y * 0.5f));
    const glm::vec3 d  = glm::normalize(st.camFwd + st.camRight * (nx * tx) + st.camUp * (ny * ty));
    // The ray against his box (slabs).
    const glm::vec3 lo = vec(t->v.absmin), hi = vec(t->v.absmax);
    float           t0 = 0.f, t1 = 1e9f;
    for (int i = 0; i < 3; i++)
    {
        if (za::abs(d[i]) < 1e-6f)
        {
            if (st.camOrg[i] < lo[i] || st.camOrg[i] > hi[i])
            {
                return;
            }
            continue;
        }
        float a = (lo[i] - st.camOrg[i]) / d[i], b = (hi[i] - st.camOrg[i]) / d[i];
        if (a > b)
        {
            const float s = a;
            a             = b;
            b             = s;
        }
        t0 = za::max(t0, a);
        t1 = za::min(t1, b);
    }
    if (t0 > t1)
    {
        return;
    }
    const glm::vec3 p = st.camOrg + d * t0;
    // From the camera's side: the way back along the ray, in his own frame.
    const float facing = t->v.angles[1];
    float       from   = glm::degrees(za::atan2(-d.y, -d.x)) - facing;
    from               = from > 180.f ? from - 360.f : from < -180.f ? from + 360.f : from;
    st.fromYaw         = from;
    st.height          = za::clamp((p.z - lo.z) / za::max(hi.z - lo.z, 1.f), 0.f, 1.f);
    const glm::vec3 s  = sourceSide(t);
    const glm::vec3 across{s.y, -s.x, 0.f};
    const float     half = za::max(0.5f * (t->v.maxs[0] - t->v.mins[0]), 1.f);
    st.side = za::clamp(glm::dot(p - glm::vec3{t->v.origin[0], t->v.origin[1], p.z}, across) / (half * 0.8f), -1.f, 1.f);
}

void sceneInput()
{
    ImGuiIO& io = ImGui::GetIO();
    if (io.WantCaptureMouse)
    {
        return;
    }
    const glm::vec2 d{io.MouseDelta.x, io.MouseDelta.y};
    if (ImGui::IsMouseDown(ImGuiMouseButton_Right) && (d.x != 0.f || d.y != 0.f))
    {
        st.camYaw -= d.x * camOrbitSpeed;
        st.camPitch = za::clamp(st.camPitch + d.y * camOrbitSpeed, -85.f, 85.f);
    }
    if (ImGui::IsMouseDown(ImGuiMouseButton_Middle) && (d.x != 0.f || d.y != 0.f))
    {
        st.pan += glm::vec2{-d.x, d.y} * (st.camDist * camPanSpeed);
    }
    if (io.MouseWheel != 0.f)
    {
        st.camDist = za::clamp(st.camDist * (1.f - io.MouseWheel * camZoomStep), 24.f, 900.f);
    }
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        const progs::ServerVm vm;
        clickAim();
    }
}

// ---- Open, close ----

void openWindow()
{
    if (seat::devToolRefused("deathstudio") || st.open)
    {
        return;
    }
    if (VR_IsActive())
    {
        Con_Printf("deathstudio: the Death Studio is flat-screen only (start the game with -flatscreenmode)\n");
        return;
    }
    if (rigstudio::active() || waveeditor::shown() || waveeditor::holds() || weaponstudio::active() ||
        armourstudio::windowOpen() || reloadstudio::open() || ragtool::active())
    {
        Con_Printf("deathstudio: close the other tool first (the Rig, Weapon, Armour or Reload Studio, the ragdoll tool)\n");
        return;
    }
    if (!imgui::ensure())
    {
        Con_Printf("deathstudio: ImGui could not be started\n");
        return;
    }
    st.open     = true;
    st.askClose = false;
    st.flagsSet = false;
    st.listed   = false;
    Key_ClearStates();
    key_dest = key_game;
    m_state  = m_none;
    if (!inGame() || ZA_STRCMP(sv.name, hallMap) != 0)
    {
        st.wantMap = true;
        st.phase   = Phase::Idle;
        st.subject = 0;
        Cbuf_InsertText(va("map %s\n", hallMap)); // (next: ahead of what a script still has waiting)
    }
    Con_Printf("deathstudio: window open (the test hall) -- vr_deathstudio toggles it, its X closes it\n");
}

void closeWindow()
{
    if (!st.open)
    {
        return;
    }
    st.open     = false;
    st.askClose = false;
    st.paused   = false;
    st.steps    = 0;
    st.phase    = Phase::Idle;
    st.shot     = 0;
    if (st.timescaleSet)
    {
        Cvar_Set("host_timescale", "0");
        st.timescaleSet = false;
    }
    if (st.flagsSet && inGame())
    {
        const progs::ServerVm vm;
        edict_t* const        p = player();
        p->v.flags              = static_cast<float>(static_cast<int>(p->v.flags) & ~(FL_GODMODE | FL_NOTARGET));
    }
    st.flagsSet = false;
    imgui::want(false);
    IN_Activate();
    Con_Printf("deathstudio: window closed\n");
}

// ---- The test (vr_deathstudio test): the window opens in the hall, each cause plays on the first humanoid (the grunt)
// and its death is watched (struck, dead, a driven ragdoll or a gib, the overlay's samples); the pause holds the
// server, a step runs one frame; the multipliers at 1 leave a death's channels as they were, Intensity 0.5 halves them;
// slow motion is the time scale; Reset and Save for Review; the window closed. Ends on "deathstudio: N passed, M failed".

void testEnd()
{
    Cvar_SetValueQuick(&vr_ragdoll_active_death_intensity, 1.f);
    setSpeed(1.f);
    st.test = 0;
    closeWindow();
    st.tally.verdict(testName);
}

[[nodiscard]] int causeNamed(const char* name)
{
    for (int i = 0; i < causeCount; i++)
    {
        if (!ZA_STRCMP(causes[i].name, name))
        {
            return i;
        }
    }
    return -1;
}

void testStartCause()
{
    st.testFrames = 0;
    st.seed       = 1000u + static_cast<za::U32>(st.testCause) * 7u;
    st.cut        = 0;
    st.gibs       = false;
    play(st.testCause);
}

void testFrame()
{
    if (st.test == 0 || !inGame() || st.wantMap)
    {
        return;
    }
    testkit::Tally& t        = st.tally;
    const bool      newFrame = sv.qcvm.time != st.lastTime; // (runFrame sets lastTime after this)
    switch (st.test)
    {
        case 1: // in the hall, the window open: the grunt picked, the first cause
        {
            listModels();
            t.check(st.open && imgui::wanted(), testName, "the window open, ImGui wanted");
            t.check(st.modelCount > 0, testName, "no humanoid listed");
            st.model = 0;
            for (int i = 0; i < st.modelCount; i++)
            {
                if (armedOf(i) < 0 &&
                    !ZA_STRCMP(toolgun::spawnableClass(st.models[static_cast<za::SizeT>(i)]), "monster_army"))
                {
                    st.model = i;
                }
            }
            st.testCause = 0;
            st.test      = 2;
            testStartCause();
            return;
        }
        case 2: // each cause: struck, dead, a ragdoll driven (or a gib), watched testWatch frames
        {
            if (!newFrame)
            {
                return;
            }
            st.testFrames++;
            const Cause& c       = causeOf(st.testCause);
            const bool   watched = st.ragdolled && st.ragFrames >= testWatch;
            if (st.testFrames > testGiveUp || watched || st.gibbed)
            {
                char what[160];
                q_snprintf(what,
                           sizeof(what),
                           "%s: died %d, ragdoll %d, samples %d, gibbed %d (timed out %d)",
                           c.name,
                           st.died ? 1 : 0,
                           st.ragdolled ? 1 : 0,
                           st.historyN,
                           st.gibbed ? 1 : 0,
                           st.testFrames > testGiveUp ? 1 : 0);
                const bool ok = st.died && st.ragdolled && st.historyN > 0;
                t.check(ok, testName, what);
                if (c.how == How::Poison) // (rvrag M6: its ticks' inflictor the subject's poison: a poison's death)
                {
                    const progs::ServerVm vm;
                    edict_t* const        s    = subjectEnt();
                    const float           kind = s ? progs::fieldFloatOr(s, progs::fields().vr_death_kind, -1.f) : -1.f;
                    char                  blow[96];
                    q_snprintf(blow,
                               sizeof(blow),
                               "poison: the killing blow a poison's (kind %.0f, want 12)",
                               static_cast<double>(kind));
                    t.check(kind == 12.f, testName, blow);
                }
                int ran = 0;
                for (const float s : st.seenAt)
                {
                    ran += s >= 0.f ? 1 : 0;
                }
                Con_Printf("deathstudio: %s %s, %d behaviours ran:", c.name, ok ? "ok" : "FAILED", ran);
                for (int i = 0; i < chipCount; i++)
                {
                    if (st.seenAt[static_cast<za::SizeT>(i)] >= 0.f)
                    {
                        Con_Printf(" %s", chips[i].name);
                    }
                }
                Con_Printf("\n");
                if (st.testCause == 1 && st.historyN > 0) // (the shotgun's: the multipliers at 1, the legs at full)
                {
                    char at1[96];
                    q_snprintf(at1, sizeof(at1), "multipliers at 1: legs at the start %.2f (want > 0.6)", st.history[0].ch[0]);
                    t.check(st.history[0].ch[0] > 0.6f, testName, at1);
                }
                st.testCause++;
                if (st.testCause >= causeCount)
                {
                    st.test       = 3;
                    st.testFrames = 0;
                    Cvar_SetValueQuick(&vr_ragdoll_active_death_intensity, 0.5f);
                    st.testCause = 1;
                    testStartCause();
                    return;
                }
                testStartCause();
            }
            return;
        }
        case 3: // Intensity 0.5: the shotgun's death again, its channels halved; then the pause and the step
        {
            if (!newFrame)
            {
                return;
            }
            st.testFrames++;
            if (st.ragdolled && st.historyN >= 4)
            {
                const float legs = st.history[0].ch[0];
                char        what[96];
                q_snprintf(what, sizeof(what), "intensity 0.5: legs at the start %.2f (want 0.3 .. 0.55)", legs);
                t.check(legs > 0.3f && legs < 0.55f, testName, what);
                Cvar_SetValueQuick(&vr_ragdoll_active_death_intensity, 1.f);
                st.paused     = true;
                st.steps      = 0;
                st.testFrames = 0;
                st.phaseAt    = sv.qcvm.time; // (the time held)
                st.test       = 4;
            }
            else if (st.testFrames > testGiveUp)
            {
                t.check(false, testName, "intensity 0.5: timed out");
                testEnd();
            }
            return;
        }
        case 4: // paused: the server's time held (counted in client frames)
            if (++st.testFrames >= 5)
            {
                t.check(sv.qcvm.time == st.phaseAt, testName, "the pause held the server's time");
                st.steps      = 1;
                st.testFrames = 0;
                st.test       = 5;
            }
            return;
        case 5: // a step: one server frame, then held again
            if (++st.testFrames >= 5)
            {
                const double dt = sv.qcvm.time - st.phaseAt;
                char         what[96];
                q_snprintf(what, sizeof(what), "a step ran one frame (%.4f s)", dt);
                t.check(dt > 0.0 && dt < 0.05, testName, what);
                st.paused = false;
                setSpeed(0.25f);
                st.testFrames = 0;
                st.test       = 6;
            }
            return;
        case 6: // slow motion: the time scale
            if (++st.testFrames >= 3)
            {
                t.check(Cvar_VariableValue("host_timescale") == 0.25f, testName, "slow motion 0.25: host_timescale 0.25");
                setSpeed(1.f);
                // Reset and Save for Review: a changed setting written, then put back.
                Cvar_SetValueQuick(&vr_ragdoll_active_death_force, 1.5f);
                t.check(saveForReview("deathstudio_test.cfg") >= 1, testName, "Save for Review wrote the changed setting");
                resetSettings();
                t.check(vr_ragdoll_active_death_force.value == 1.f, testName, "Reset put Force back to 1");
                st.test = 7;
            }
            return;
        case 7:
        {
            t.check(Cvar_VariableValue("host_timescale") == 0.f, testName, "speed 1: host_timescale back to 0");
            // The armed grunt with a shotgun, its last shots made sure: a nail's death keeps the gun and fires it.
            listModels();
            int row = -1;
            for (int i = 0; i < st.modelCount; i++)
            {
                const int k = armedOf(i);
                row = row < 0 && k >= 0 && !ZA_STRCMP(toolgun::armed::kindSpawn(k), "monster_vr_grunt") ? i : row;
            }
            t.check(row >= 0, testName, "the armed grunt listed");
            if (row < 0)
            {
                testEnd();
                return;
            }
            st.model     = row;
            st.weapon    = 4;
            st.weaponFor = row;
            st.lastShots = 1;
            st.testCause = causeNamed("nail");
            st.test      = 8;
            testStartCause();
            return;
        }
        case 8: // the nail: the gun kept, its last shots fired; then a rocket: dropped at once
        case 9:
        {
            if (!newFrame)
            {
                return;
            }
            st.testFrames++;
            const bool nail = st.test == 8;
            const bool done = nail ? st.gunHeld && st.gunShots > 0 && st.gunFired >= 1 : st.gunAtOnce;
            if (!done && st.testFrames <= testGiveUp)
            {
                return;
            }
            char what[160];
            q_snprintf(what,
                       sizeof(what),
                       "armed grunt, %s: armed %d, died %d, ragdoll %d, gun kept %d (%.1f s), shots %d/%d, at once %d%s",
                       nail ? "nail, last shots always" : "rocket",
                       st.gunArmed ? 1 : 0,
                       st.died ? 1 : 0,
                       st.ragdolled ? 1 : 0,
                       st.gunHeld ? 1 : 0,
                       st.gunHold,
                       st.gunFired,
                       st.gunShots,
                       st.gunAtOnce ? 1 : 0,
                       done ? "" : " (timed out)");
            t.check(done && st.ragdolled, testName, what);
            if (nail)
            {
                st.test      = 9;
                st.testCause = causeNamed("rocket");
                testStartCause();
                return;
            }
            st.lastShots = 0;
            testEnd();
            return;
        }
        default:
            return;
    }
}

// ---- The shot (vr_deathstudio shot <cause> <seconds> [speed]): plays the cause, pauses at that time after the blow,
// takes a screenshot (the window, the overlay, the scene), prints "deathstudio_shot: taken". ----

void shotFrame()
{
    if (st.shot == 0 || st.wantMap)
    {
        return;
    }
    if (st.shot == 1)
    {
        if (st.struckAt >= 0.0 && sv.qcvm.time - st.struckAt >= st.shotTime)
        {
            st.paused = true;
            st.steps  = 0;
            st.shot   = 2;
        }
        return;
    }
    if (++st.shot == 6)
    {
        Cbuf_AddText("screenshot\n");
    }
    else if (st.shot == 9)
    {
        Con_Printf("deathstudio_shot: taken\n");
        st.shot = 0;
    }
}

void studio_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if (!ZA_STRCMP(sub, "open"))
    {
        openWindow();
    }
    else if (!ZA_STRCMP(sub, "close"))
    {
        closeWindow();
    }
    else if (!ZA_STRCMP(sub, "toggle"))
    {
        if (st.open)
        {
            closeWindow();
        }
        else
        {
            openWindow();
        }
    }
    else if (!ZA_STRCMP(sub, "test"))
    {
        st.tally.reset();
        openWindow();
        st.test = st.open ? 1 : 0;
        if (!st.open)
        {
            st.tally.check(false, testName, "the window would not open (flat screen? another tool?)");
            st.tally.verdict(testName);
        }
    }
    else if (!ZA_STRCMP(sub, "play") || !ZA_STRCMP(sub, "shot"))
    {
        const int c = Cmd_Argc() > 2 ? causeNamed(Cmd_Argv(2)) : st.cause;
        if (c < 0)
        {
            Con_Printf("deathstudio: no cause %s (", Cmd_Argv(2));
            for (const Cause& k : causes)
            {
                Con_Printf(" %s", k.name);
            }
            Con_Printf(" )\n");
            return;
        }
        if (!ZA_STRCMP(sub, "shot"))
        {
            st.shotTime = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : 0.5f;
            setSpeed(Cmd_Argc() > 4 ? static_cast<float>(Q_atof(Cmd_Argv(4))) : 1.f);
            st.shot = 1;
        }
        play(c);
    }
    else if (!ZA_STRCMP(sub, "replay"))
    {
        play(st.cause);
    }
    else if (!ZA_STRCMP(sub, "place") && Cmd_Argc() > 2)
    {
        st.place = za::clamp(Q_atoi(Cmd_Argv(2)), 0, PlaceCount - 1);
    }
    else if (!ZA_STRCMP(sub, "expand"))
    {
        st.expandAll    = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) != 0 : !st.expandAll;
        st.scrollTweaks = st.expandAll;
    }
    else if (!ZA_STRCMP(sub, "set") && Cmd_Argc() > 3) // (the shots: a setting of the window's)
    {
        const float v = static_cast<float>(Q_atof(Cmd_Argv(3)));
        if (!ZA_STRCMP(Cmd_Argv(2), "from"))
        {
            st.fromYaw = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "height"))
        {
            st.height = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "dist"))
        {
            st.camDist = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "camyaw"))
        {
            st.camYaw = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "pitch"))
        {
            st.camPitch = v;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "weapon"))
        {
            st.weapon    = static_cast<int>(v);
            st.weaponFor = st.model;
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "lastshots"))
        {
            st.lastShots = za::clamp(static_cast<int>(v), 0, 2);
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "cut")) // the Limb cut's cut (cutNames: 7 the head; deaths2's strips)
        {
            st.cut = za::clamp(static_cast<int>(v), 0, cutCount - 1);
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "armed")) // the armed kind `v`'s row (0 the grunt)
        {
            listModels();
            for (int i = 0; i < st.modelCount; i++)
            {
                if (armedOf(i) == static_cast<int>(v))
                {
                    st.model     = i;
                    st.weaponFor = -1;
                }
            }
        }
        else if (!ZA_STRCMP(Cmd_Argv(2), "bones"))
        {
            st.showBones = v != 0.f;
        }
    }
    else if (!ZA_STRCMP(sub, "save"))
    {
        (void)saveForReview(nullptr);
    }
    else if (!ZA_STRCMP(sub, "reset"))
    {
        resetSettings();
    }
    else
    {
        Con_Printf(
            "vr_deathstudio [open|close|toggle|test|play [cause]|replay|shot <cause> <s> [speed]|place <n>|expand [0|1]|set <from|height|dist|camyaw|pitch|bones|weapon|lastshots|armed|cut> <v>|save|reset]: "
            "the Death Studio's flat-screen ImGui window\n");
    }
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_deathstudio", studio_f);
}

void frame()
{
    if (!st.open)
    {
        return;
    }
    if (VR_IsActive() || rigstudio::active() || waveeditor::shown() || weaponstudio::active() ||
        armourstudio::windowOpen() || reloadstudio::open() || ragtool::active())
    {
        closeWindow();
        return;
    }
    // Slow motion: the time scale while the studio runs.
    const float timescale = st.speed >= 1.f ? 0.f : st.speed;
    if (Cvar_VariableValue("host_timescale") != timescale)
    {
        Cvar_SetValue("host_timescale", timescale);
    }
    st.timescaleSet = timescale != 0.f;
    testFrame();
    if (!st.open)
    {
        return;
    }
    runFrame();
    shotFrame();
    imgui::setPanel(0, 0, 0, 1.f);
    imgui::want(true);
    if (!imgui::beginFrame())
    {
        return;
    }
    if (SDL_GetRelativeMouseMode())
    {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
    if (SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE)
    {
        SDL_ShowCursor(SDL_ENABLE);
    }
    drawWindow();
    drawOverlay();
    sceneInput();
    if (st.askClose)
    {
        closeWindow();
    }
}

void shutdown()
{
    closeWindow();
}

bool open()
{
    return st.open;
}

bool holds()
{
    if (!st.open || !st.paused)
    {
        return false;
    }
    if (st.steps > 0)
    {
        st.steps--;
        return false;
    }
    return true;
}

bool linesOn()
{
    return st.open;
}

void draw()
{
    if (!st.open || !inGame() || st.subject <= 0)
    {
        return;
    }
    ragtool::physics::Show show;
    show.bones    = st.showBones;
    show.limits   = false;
    show.targets  = st.showTargets;
    show.contacts = false;
    show.balance  = false;
    show.scale    = za::clamp(st.camDist / 40.f, 1.f, 12.f);
    {
        const progs::ServerVm vm;
        ragtool::physics::draw(st.subject, show);
    }
    if (st.struckAt >= 0.0 && sv.qcvm.time - st.struckAt < 1.5)
    {
        const glm::vec4 orange{1.f, 0.5f, 0.15f, 1.f};
        lines::line(st.shotFrom, st.shotAt, 0.4f, orange, orange);
        lines::point(st.shotAt, 2.5f, orange);
    }
}

bool cameraView(float* vieworg, float* viewangles)
{
    if (!st.open || !inGame() || st.wantMap)
    {
        return false;
    }
    {
        const progs::ServerVm vm;
        glm::vec3             f{0.f};
        if (st.subject > 0 && ragtool::physics::focus(st.subject, f))
        {
            st.focus     = f;
            st.haveFocus = true;
        }
        else if (!st.haveFocus)
        {
            const PlaceSpot& p = places[st.place];
            st.focus           = p.feet + glm::vec3{0.f, 0.f, 32.f};
        }
    }
    const float     yaw = glm::radians(st.camYaw), pitch = glm::radians(st.camPitch);
    const glm::vec3 fwd{za::cos(pitch) * za::cos(yaw), za::cos(pitch) * za::sin(yaw), -za::sin(pitch)};
    const glm::vec3 right = glm::normalize(glm::cross(fwd, glm::vec3{0.f, 0.f, 1.f}));
    const glm::vec3 up    = glm::cross(right, fwd);
    const glm::vec3 focus = st.focus + right * st.pan.x + up * st.pan.y;
    const glm::vec3 org   = focus - fwd * st.camDist;
    for (int i = 0; i < 3; i++)
    {
        vieworg[i] = org[i];
    }
    viewangles[0] = st.camPitch;
    viewangles[1] = st.camYaw;
    viewangles[2] = 0.f;
    st.camOrg     = org;
    st.camFwd     = fwd;
    st.camRight   = right;
    st.camUp      = up;
    st.camSet     = true;
    flycam::borrowView();
    return true;
}

} // namespace qvr::deathstudio

// V_CalcRefdef, last (vr_api_runtime.h): the Death Studio's orbit camera round its subject.
extern "C" void VR_DeathStudioView(float* vieworg, float* viewangles)
{
    if (qvr::deathstudio::cameraView(vieworg, viewangles))
    {
        qvr::avatar::noteToolCamera(); // (his body seen from outside: with its head)
    }
}
