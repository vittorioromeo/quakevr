// vr_flatplay.cpp -- flatscreen play (-flatscreenmode): the VR gameplay on the desktop screen, with the hands posed by
// the game instead of a headset (docs/vr-port/FLATPLAY.md).
//
// What the mode does, all of it behind the flag:
//   - the flat player's hands are marked as tracked (vr_client.cpp), which is what lets the game code run its VR
//     gameplay for him at all;
//   - the hands are posed from the view angles, the weapon in each hand and the player's own movement: they hold a gun
//     the way a first-person viewmodel does, aim at the crosshair, trail a turn, bob on a walk and breathe at rest
//     (poseHands, called from vr_hands.cpp in place of the straight-out-in-front pose);
//   - mouse 4 (vr_flat_key_grab) force-grabs what the view is pointed at, V punches with the right hand, and either
//   hand's fire button punches
//     with a weapon a swing strikes with: all of it goes through the game's own force grab and melee, a punch being a
//     real motion of the hand, so the melee rules decide whether it lands (vr_flat_punch drives either hand's punch
//     from the console);
//   - 1 and 2 cycle the weapons collected, into the left and the right hand (QC weapons.qc, on the flag);
//   - R reloads (vr_flat_key_reload), and an empty clip does by itself with vr_flat_autoreload on (off by default):
//     the gun's hand goes down to the nearest hip holster and back (vr_flatreload.cpp; QC vr_flatreload.qc), the
//     flashlight is worn on the head (F switches it off and on), and the body presses the buttons it walks into.
//
// The keys are read from the keyboard state, not from bindings (vr_flat_key_*, two keys each at most:
// flatplay::keyHeld). A flat key's bind does not run while the mode runs (VR_FlatKeyOwned, Quake/keys.c), so Left Ctrl,
// the engine's fire key by default (Quake/default_cfg.h binds CTRL +attack) and one of the crouch's keys
// (vr_flat_key_crouch: C, Left Ctrl), fires nothing (vr_flat_crouch_fire 1 lets the crouch keys' binds run too); the
// binds themselves are never touched, so the config on disk is the player's. The keys Quake already uses (1 and 2, its
// own weapon select) are answered by the game code only while the flag is on.
//
// -flatscreenmode implies no VR backend (vr_main.cpp's startBackend): the mode runs only while no headset session is
// up, so the flag is what asks for no backend at all, and noteBackendImplied says so once.

#include "vr_flatplay.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <stdlib.h>
#include "vr_bindpanel.hpp"
#include "vr_flatholster.hpp"
#include "vr_tracy.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "console.h"
#include "vr_trace.hpp"
#include "vid.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "SDL_stdinc.h"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Tan.hpp"
#include "vr_posing.hpp"
#include "vr_seat.hpp"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_api_client.h"
#include "mathlib.h"
#include "vr_avatar.hpp"
#include "vr_axestick.hpp"
#include "vr_bullettime.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_prone.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_meleehud.hpp"
#include "tunables/vr_tunables_misc_p.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_client.hpp"
#include "vr_deathview.hpp"
#include "vr_flathud.hpp"
#include "vr_flathit.hpp"
#include "vr_flatxhair.hpp"
#include "vr_flatleanpose.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_flathand.hpp"
#include "vr_lighter.hpp"
#include "vr_lighter_pose.hpp"
#include "vr_flatpress.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_held.hpp"
#include "vr_flatattach.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_reloadstudio.hpp"
#include "vr_deathstudio.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatswap.hpp"
#include "vr_flatkick.hpp"
#include "vr_flatlegsweep.hpp"
#include "vr_walljump.hpp"
#include "vr_flatswim.hpp"
#include "vr_climb.hpp"
#include "vr_climbrope.hpp"
#include "vr_flycam.hpp"
#include "vr_flatsight.hpp"
#include "vr_flataimsens.hpp"
#include "vr_flatspeedfov.hpp"
#include "vr_flatsweep.hpp"
#include "vr_flattp.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_handpose.hpp"
#include "vr_handsource.hpp"
#include "vr_hull.hpp"
#include "vr_main.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_stereo.hpp"
#include "vr_toolgun.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_attach.hpp"
#include "vr_ragtool.hpp"
#include "vr_slide.hpp"
#include "vr_slidesound.hpp"
#include "vr_selfcollide.hpp"
#include "vr_modelcollide.hpp"
#include "vr_units.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"
#include "vr_worldui.hpp"
#include "vr_weaponwheel.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_geom_closest.hpp"
#include "vr_api_render.h"
#include "vr_testkit.hpp"

extern "C" int Key_StringToKeynum(const char* str); // keys.c: a key's number from its bind name (vr_flat_key_swap, ...)
extern "C" cvar_t scr_fov, scr_fov_adapt;           // gl_screen.c (viewSizeReport)

namespace qvr::flatplay
{

void viewSizeReport(); // (below, beside status_f)

namespace
{

// The mode's state for the session (no function-local statics: a named file-scope struct, CODE_STYLE.md).
// The process's own: the command line's flag and the console lines printed once.
struct FlatSession
{
    bool flag{false};         // -flatscreenmode on the command line
    bool announced{false};    // its console line was printed
    bool viewReported{false}; // viewSizeReport ran at the first map (after the configs, so it has his settings)
    bool backendNoted{false}; // the "-flatscreenmode implies no VR backend" line was printed
    bool wasOn{false};        // last frame: to say so when a headset takes the game back
};

FlatSession session; // seat-shared: the process's (the command line, its console lines once)

// A player's flatscreen play: his hands' pose, punches, shove, guard, two-handed stance (a seat's: SeatFlat).
struct FlatState
{
    float dualT{0.f}; // a gun in each hand, eased as the hands are (handEase): the drawn turn of dualProneTurn

    bool keyGrab{false};           // E, last frame (press edges)
    bool keyV{false};              // V, last frame
    bool keyFire[2]{false, false}; // each hand's fire button, last frame: LMB / +attack the main hand,
                                   // RMB / +offhandattack the off hand (vr_client.cpp's attacking)
    int    punchFrame[2]{-1, -1};  // the frame each hand's punch started (two hands punching at once)
    double punchAt[2]{-1e9, -1e9}; // per hand: the time its punch started (vr_gametime)
    bool punchOverhead[2]{false, false}; // per hand: that punch is a weapon's overhead swing (vr_flat_swing), not the fist's throw
    bool punchThrust[2]{false, false}; // per hand: that punch is a pole weapon's spear thrust (vr_flat_thrust), not the swing
    bool punchOverhand[2]{false, false}; // per hand: that overhead swing is V's empty-handed overhand blow (vr_flat_overhand)
    bool punchTwoFist[2]{false, false}; // per hand: that overhand blow is both fists' at once (vr_flat_overhand_both)
    bool punchRevGrip[2]{false, false}; // per hand: that swing or thrust began held in a flipped grip (vr_flat_revgrip_*)
    bool punchLoose[2]{false, false}; // per hand: that thrust began with no weapon slot: a loose blade in the fist (thrustPathSet)
    glm::vec3 thrustWay[2]{};             // per hand: its thrust's line this frame (thrustPose; the probe's tip angle)
    float     punchStrikeIn[2]{0.f, 0.f}; // per hand: seconds from that punch's start to its strike's (lastStrike)
    float punchMass[2]{0.f, 0.f}; // per hand: its weapon's weight then (kg; 0 a fist or a prop, -1 none in its data)
    // Per hand: the way its melee blow would take its weapon's tip now (noteStrikePath; flatxhair's crosshair).
    struct StrikePath
    {
        bool      valid{false};
        int       count{0};
        glm::vec3 pts[strikePathMost]{}; // its tip through the strike, start to end
    } strikePath[2];
    int thrusts{0};       // spear thrusts begun this session (vr_flatplay_status)
    int grabs{0};         // vr_flatplay_status's counts
    int punches[2]{0, 0}; // and the punch's, per hand
    // The shove (vr_flat_key_shove, vr_flat_shove_now): the hand pushing, when its push started, whether the game has
    // been told yet (QC VR_FlatShove, as the hand reaches out), and when the key shoves again (vr_flat_shove_cooldown).
    int  shoveHand{HAND_OFF};
    bool shoveBoth{
        false}; // both hands push (QC's two-handed shove: both free, a weapon in each, or vr_flat_shove_both_always)
    // The shove's smoothing (smoothShove): each hand's smoothed place in the body's level frame off the head, as the last pose
    // made it and as the last frame left it (the frame's several poses each step from there), and whether it still runs.
    glm::vec3 smoothOut[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 smoothFrom[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 smoothVel[2]{glm::vec3{0.f}, glm::vec3{0.f}};     // its speed (units/s), as the last pose made it
    glm::vec3 smoothVelFrom[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // ... and as the last frame left it
    bool      smoothOn[2]{false, false};
    double    smoothAt{-1e9};
    float     smoothDt{0.f};
    double    shoveAt{-1e9};
    float     shoveSpeed{1.f}; // its animation's speed, set as it starts (kickhit: tiredSpeed)
    bool      shoveSent{true};
    double    shoveReady{-1e9};
    int       shoves{0};
    bool      keyShove{false}; // the shove key, last frame
    bool      keyKick{false};  // the kick key (vr_flat_key_kick), last frame
    // The guard's bash (vr_flat_bash_*: the fire button in the parry's guard, startBash) runs on the shove's clock: the shove
    // running is that bash, its hand fs().shoveHand, and it is told to the game as QC VR_FlatBash (impulse 58 / 59).
    bool shoveBash{false};
    int  bashes{0}; // bashes started this session (vr_flatplay_status)

    // The game's pose (poseHands): each hand's place off its shoulder in the view's own frame (forward, right, up), eased
    // from one pose to the next (a weapon taken, a punch). In the view's frame, so the hands stay locked to the view.
    glm::vec3 local[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     hang[2]{0.f, 0.f}; // how far an empty hand has gone to hanging at rest (poseHands)
    // (ropes3) A weapon's swing hanging on a rope, at that rope (ropeSwingAim): a side chop through it, its windup's
    // top and its strike's end (world), set each frame of the swing.
    bool      ropeChop[2]{false, false};
    glm::vec3 ropeTop[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 ropeEnd[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float guard[2]{0.f, 0.f}; // that rest's share of the guard (vr_flat_empty_hand_pose: 1 the guard, 0 relaxed), eased
    float crawlHeld[2]{0.f, 0.f}; // crawlarm: how far a hand holding a weapon in one hand joins the crawl (crawlHeldPose), eased
    // The melee parry's guard (vr_flat_parry_*): each hand's linear share of the way into it (0..1; parryShare eases it),
    // whether the right mouse button asks for it, and the times it was last asked for and last reached (the status).
    float  parry[2]{0.f, 0.f};
    bool   parryWant[2]{false, false};
    double parryAskedAt[2]{-1e9, -1e9};
    double parryReachedAt[2]{-1e9, -1e9};
    int    parries{0}; // guards raised this session (vr_flatplay_status)
    // Both hands empty (flatfists, his words 2026-11-27): the left button's jabs, each hand in turn (vr_flat_jab_alternate),
    // and the right button's crossed-arms guard (vr_flat_fist_guard_*): the hand the next jab is thrown with, a press not
    // yet thrown (the guard still easing out), when the last one started; the guard's linear share (both hands at once),
    // whether it is asked for, when it was last asked for, and the counts (vr_flatplay_status).
    int    jabNext{HAND_MAIN};
    bool   jabPending{false};
    double jabAt{-1e9};
    int    jabs{0};
    float  fistGuard{0.f};
    bool   fistGuardWant{false};
    double fistGuardAskedAt{-1e9};
    int    fistGuards{0};
    // The guard's blade grip (vr_flat_parry_blade: a sword's free hand on its blade near the tip in the guard): per
    // holding hand, the free hand's linear share of its way there (0..1; bladeShare eases it), whether it is asked for,
    // and the blade's point it was last carried to (bladePin; the status measures the hand from it).
    float     blade[2]{0.f, 0.f};
    bool      bladeWant[2]{false, false};
    glm::vec3 bladePoint[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      bladePointKnown[2]{false, false};
    float bladeFrom[2]{0.f, 0.f}; // the point's distance from the holding hand (units; held within vr_flat_parry_blade_reach)
    float bladeHotspot[2]{0.f, 0.f}; // and the Blade hotspot's own (before that)
    float bladeTip[2]{0.f, 0.f};     // the weapon's tip's (its whole line from the hand: flatparry2's near-tip measure)
    int   bladeTakes{0};             // the free hand reached a blade this session (vr_flatplay_status)
    // The two-handed melee stance (vr_flat_melee_2h_*): each hand's linear share of the way into it (0..1; melee2HShare
    // eases it), whether it is asked for, the times it was last asked for and last reached, how often it was taken (the
    // status), and its probe (vr_flat_melee_2h_report): the drawn hands' largest moves a frame since the last report.
    float  twoH[2]{0.f, 0.f};
    bool   twoHWant[2]{false, false};
    double twoHAskedAt[2]{-1e9, -1e9};
    double twoHReachedAt[2]{-1e9, -1e9};
    int    twoHTaken{0};
    struct TwoHProbe
    {
        bool      known{false};
        glm::vec3 rel[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each drawn hand off the head, last frame
        glm::vec3 rot[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // and its angles
        float     step[2]{0.f, 0.f};                      // the most either moved a frame (units)
        float     turn[2]{0.f, 0.f};                      // and turned a frame (degrees)
        int       frames{0};
    } twoHProbe;
    float wallBack[2]{0.f, 0.f}; // how far an empty hand is back towards its shoulder off a wall (units; handOffWall)
    float wallDepth[2]{0.f, 0.f}; // and how deep in it the pose had it this frame (units, its margin in; the status prints it)
    glm::vec3 shoulders[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the arms' joints this pose stands on (avatar::restShoulders)
    bool shouldersKnown{false};
    // The same as a level look would have them (the chest's share of the look's pitch out of them): made only while the
    // hand swap runs, for its guard (levelShoulderOf, vr_flatswap.cpp).
    glm::vec3 levelShoulders[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      levelShouldersKnown{false};
    bool      localSeen[2]{false, false};
    float     localRatio[2]{0.f, 0.f}; // (hipcrouch) the crouch's share fs().local last stepped at (poseHands)
    double    lastTime{-1e9};

    // The tests' probe (probeArm): where each drawn hand's wrist sits on its own arm, learned in the hand's own frame
    // while the arm is long enough to hold it there (so it is the same measure vr_body_wrist_info prints).
    glm::vec3 armMount[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      mountSeen[2]{false, false};
    glm::vec3 lastDrawn[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // (its place last probe: the hand's speed, a punch's strength)
    double probeTime[2]{-1e9, -1e9};
};


// The bot being posed (poseBot, MP bots phase 1), for that call only: what its hands hold, its swing's clock and its
// guard stand in for the local player's (heldIn, heldWid, bodyPose, propInFist, armSpan, overheadSwing, parryPose).
// Null otherwise: the local player's pose as ever.
const BotPoseIn* bot = nullptr; // seat-shared: the server's bot being posed, for that call only

// The looks the drawn hands are given on top of the game's pose (drawnOffset; stepFeel once a frame). Not the game's:
// the shots go from the steady hands, along the crosshair.
struct Feel
{
    double    lastTime{-1e9};
    bool      seen{false};
    glm::vec2 view{0.f};         // the view's pitch and yaw, last frame
    double    noKickUntil{-1.0}; // a gate's turn of his velocity is no change of it, until this time (cl.time)
    glm::vec2 lag{0.f};          // the turn's lag (degrees, before vr_flat_turnlag) and its rate: a critically damped
    glm::vec2 lagRate{0.f};      // spring pulling the hands back onto the view
    glm::vec3 vel{0.f};          // the player's velocity last frame (world)
    glm::vec3 sway{0.f};         // the step's sway (the view's frame: forward, right, up; units) and its rate: a spring
    glm::vec3 swayRate{0.f}; // kicked by each change of the player's velocity (starting, stopping, a jump, a landing)
    float     phase{0.f};    // the walk's cycle
    float     amp{0.f};      // how much of a walk's bob (eased with the speed, none in the air)
    float     breath{0.f};
    float     dt{0.f}; // the frame's step, for what steps per hand (below)
    glm::quat gunTurn[2]{glm::quat{1.f, 0.f, 0.f, 0.f}, glm::quat{1.f, 0.f, 0.f, 0.f}}; // each drawn hand's turn in the view's
    bool   gunTurnSeen[2]{false, false};                                                // frame, eased (gunTurnEase)
    double gunTurnAt[2]{-1e9, -1e9};
    glm::mat3 wallTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}}; // each drawn hand's tilt at a wall, as last drawn (drawnWallTurn),
    glm::vec3 wallShift[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // and the hand's move by it (round a point behind the hand)
    glm::vec3 drawnAt[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each drawn hand, as last drawn (before a wall's tilt): drawnHand
    float  vmSlopeZ{0.f};     // (terrainik2) smoothed view Z for drawn viewmodel slope/stair smoothing
    float  vmSlopePrevZ{0.f}; // last raw view Z (teleport/jump guard)
    bool   vmSlopeValid{false};
    double vmSlopeAt{-1e9};
};


// The drawn sway's and turn lag's peaks since the last vr_flat_sway_probe (view frame, units and degrees; the aim's
// travel at the last frame drawn): flatads_test.sh section g, the aim's reduction (vr_flat_ads_sway_side / _up).
struct SwayProbe
{
    float side{0.f};
    float up{0.f};
    float lagYaw{0.f};
    float lagPitch{0.f};
    float aim{0.f};
};

SwayProbe swayProbe; // seat-shared: a test's probe (flatsway), filled and printed by one test

// The keys beyond E and V, and the crouch one of them holds. Its own struct, apart from FlatState's pose fields: the
// mode's keys and its pose are worked on apart (FLATPLAY.md).
struct FlatKeys
{
    bool   keyCtrl{false}; // a crouch key (vr_flat_key_crouch: C, Left Ctrl; Right Ctrl is Left's key code), last frame
    bool   keyLighter{};
    bool   keyFlash{false};  // F, last frame
    bool   keyGear{false};   // 9 (vr_flat_key_gearlights), last frame
    bool   keyAttach{false}; // J (vr_flat_key_attach), last frame
    bool   keySwap{false};   // Q (vr_flat_key_swap), last frame
    bool   keyTime{false};   // Z (vr_flat_key_bullettime), last frame
    bool   keyHands[6]{};    // 1, 2, 4, 5, 6, 7 (handKeys: the holsters' number keys), last frame
    double wheelSince[2]{};  // 1, 2 with vr_flat_wheel: pressed at (realtime)
    bool   wheelTaken[2]{};  // that hold opened the weapon wheel (its letting go is the wheel's pick)
    bool   wheelSkip[2]{};   // pressed while the wheel was open (the other key's): neither a tap nor a wheel
    bool   cmdHeld{false};   // +flatcrouch held: the console's way of the same hold
    bool   keyProne{false};  // X (vr_flat_key_prone), last frame
    bool jumpSwallow{false}; // the jump press that stood him up (vr_flat_prone_jump_stands): no jump until the key is let go
    bool crouchWas{false}; // the crouch held (Left Ctrl or +flatcrouch), last frame: a press while lying down gets up to it
    bool  prone{false};      // lying down asked for (vr_flat_key_prone, vr_prone_toggle): a toggle
    bool  riseWanted{false}; // asked to get up (the prone key, the crouch) where no crouched box fits: up once one does
    float proneRatio{0.f};   // lying down's share now: 0 up .. 1 down, eased over vr_prone_body_time (crouchShape)
    float proneLin{0.f};     // its ease's even progress

    float  ratio{0.f};     // the crouch's share now: 0 standing .. 1 crouched, eased at vr_flat_crouch_time each way
    float  lin{0.f};       // the ease's even progress, which `ratio` is through crouchShape
    double lastTime{-1e9}; // the frame the ease was last stepped at (the ease steps once a frame)
    float  lastDt{0.f};    // that step's seconds (vr_flat_crouch_trace's allowance)

    int crouches{0}; // vr_flatplay_status's counts: a crouch hold started
    int toggles{0};  // F: the flashlight switched
    int drops{0};    // H: impulse 47 sent (QC drops what the hand holds)
    int swaps{0};    // Q: impulse 48 sent (QC swaps what the hands hold)
    int times{0};    // Z: bullet time asked to start or stop
};


// The crouch's ease (vr_flat_crouch_smooth): the share at even progress x, and back. 1: smoothstep, its steepest 1.5
// times the even speed, at the middle; 0: even.
[[nodiscard]] bool crouchSmooth()
{
    return vr_flat_crouch_smooth.value != 0.f;
}

[[nodiscard]] float crouchShape(float x)
{
    x = za::clamp(x, 0.f, 1.f);
    return crouchSmooth() ? x * x * (3.f - 2.f * x) : x;
}

[[nodiscard]] float crouchUnshape(float y)
{
    y = za::clamp(y, 0.f, 1.f);
    return crouchSmooth() ? 0.5f - za::sin(za::asin(1.f - 2.f * y) / 3.f) : y;
}

// vr_flat_crouch_trace's run: one line a frame of the drawn eye's and the main hand's height, then the biggest step
// either took against the most the ease lets the eye move in a frame (the tests' probe: FLATPLAY.md, "Crouching").
struct CrouchTrace
{
    int   left{0}; // frames still to print (0: not running)
    int   frames{0};
    int   lastFrame{-1}; // the host frame sampled last (one sample a frame)
    bool  have{false};   // a frame before this one to step from
    float eye{0.f};      // last frame's heights, world z
    float hand{0.f};
    float eyeStep{0.f}; // the biggest step each took
    float handStep{0.f};
    float allowed{0.f}; // the most the ease allows the eye a frame, at the frames' own times
    // (adscrouch) The main hand's gun as drawn, in the drawn view's frame: its biggest frame-to-frame step there, in
    // units and in degrees (a steady sight stays put on the screen however the eye drops).
    bool      gunHave{false};
    bool      gunSighted{false}; // every gun sample on its sights (flatsight::drawnShare 1): the only kind judged
    int       gunFrame{-1};
    glm::vec3 gunAt{0.f};
    glm::vec3 gunFwd{1.f, 0.f, 0.f};
    float     gunStep{0.f};
    float     gunTurn{0.f};
    int       gunStepAt{0}; // the trace's frame the biggest step was on
    // (hipcrouch) Hipfire (no gun sample on its sights): how far the drawn gun went in the view while the crouch's share
    // stood still at an end (standing or fully crouched: the eye at rest, so the gun should be too), and that share.
    bool  gunAnySighted{false};
    float gunRatio{-1.f};
    float gunStill{0.f};
};

CrouchTrace crouchTrace; // seat-shared: a probe's own (vr_flat_crouch_trace: one at a time)
float       traceHandZ{
    0.f}; // seat-shared: the tests' probes (traceHandZ..traceArmHolds: one at a time); poseHands' main hand this frame, world z
glm::vec3 traceHand{0.f}; // seat-shared: a test's probe; poseHands' main hand this frame, world (vr_flatslide_ramp_test)
glm::vec3 traceHead{0.f}; // seat-shared: a test's probe; poseHands' head this frame, world (vr_flatslide_ramp_test)
glm::vec3 traceViewOrg{
    0.f}; // seat-shared: a test's probe; VR_FlatViewDrop's view origin this frame, world (vr_flatslide_ramp_test)
bool traceBodyOn{
    false}; // seat-shared: a test's probe; the drawn body's points below wanted (vr_flatslide_ramp_test: the Follower's torso solve)
glm::vec3 traceShoulder{
    0.f}; // seat-shared: a test's probe; poseHands' main shoulder this frame, world (the body's chest, solveTorso's)
glm::vec3 tracePelvis{0.f}; // seat-shared: a test's probe; the body's pelvis this frame, world (only while traceBodyOn)
int       traceArmHolds{
    0}; // seat-shared: a test's probe; drawn hands the arm's hold pulled in so far (drawnOffset; the slide jitter measure)

// The toolgun in flatscreen play (vr_toolgun.cpp has the headset's buttons): F7 (vr_flat_key_toolgun) puts it in the
// main hand and back (impulse 49, QC weapons.qc VR_FlatToolgun_Toggle); with it held, the main hand's fire button (the
// left mouse button) is its trigger, mouse 3 (vr_flat_key_toolgun_menu) its B/Y: the panel, a screen overlay with the
// mouse's cursor while open (vr_toolgun_panel.cpp drawFlat, flatMouse), the left button clicking on it; and B
// (vr_flat_key_toolgun_adjust) held its X/A: the mouse the tool's (toolgun::flatNudge) instead of the view's.
struct FlatToolgunKeys
{
    bool key{false};    // vr_flat_key_toolgun, last frame
    bool menu{false};   // vr_flat_key_toolgun_menu, last frame
    bool fire{false};   // the main hand's fire, last frame, while the toolgun was held
    bool click{false};  // that press went to the panel (its release goes there too)
    bool adjust{false}; // vr_flat_key_toolgun_adjust held, last frame, while the toolgun was held
    bool freeze{false}; // (systool) the other hand's fire, last frame, while the physgun held something (its freeze)
    bool slide{false};  // (systool) vr_flat_key_toolgun_slide held, last frame, while the physgun held something
};

// A seat's flatscreen play (SPLITSCREEN.md, phase 4a): the seat owns it (seat::Part::FlatPlay), the file reads the
// current seat's through the accessors below.
struct SeatFlat
{
    FlatState fs;
    Feel      feel;
    FlatKeys  keyState;
    // The slide's turn of the body (poseHands; slide::LegsTurn, a headset's slide shares it): the chest's turn back to
    // the view is trunkTwist.
    slide::LegsTurn slideTurn;
    FlatToolgunKeys flatTg;
    // split21: a gamepad's right stick on the seat's holster menu's cursor (padflat; VR_FlatStickCursor): the window
    // pixels not yet sent (flatholster::mouse takes whole counts)
    float padCursor[2]{0.f, 0.f};
};

// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatPlay)
[[nodiscard]] SeatFlat& seatFlat()
{
    return seat::part<SeatFlat>(seat::current(), seat::Part::FlatPlay);
}
[[nodiscard]] FlatState& fs()
{
    return seatFlat().fs;
}
[[nodiscard]] Feel& feel()
{
    return seatFlat().feel;
}
[[nodiscard]] FlatKeys& keyState()
{
    return seatFlat().keyState;
}
[[nodiscard]] slide::LegsTurn& slideTurn()
{
    return seatFlat().slideTurn;
}
[[nodiscard]] FlatToolgunKeys& flatTg()
{
    return seatFlat().flatTg;
}

// The pose, measured from the shoulders (hands::bodyAnchor with vr_shoulder_offset, the same anchor the body's own
// holsters are placed at): the arms stay on the body whatever the height calibration. Forward, side and down in the
// view's own frame, Quake units: vr_flat_empty_*, vr_flat_gun_*, vr_flat_support_*, each read through poseNum.

// The turn's lag (vr_flat_turnlag, vr_flat_turnlag_speed): the drawn hands keep their direction as the view turns and a
// critically damped spring (this stiff, rad/s) brings them back; this much of what it leaves shown, never more than
// vr_flat_turnlag_cap (10, softly). A turn of 180 degrees a second leaves them ~2 degrees behind, back within a quarter second.
constexpr float  lagStiffness     = 18.f;
constexpr float  lagShown         = 0.12f;
constexpr float  lagAmountMax     = 10.f; // vr_flat_turnlag's range, either way
constexpr float  lagCapMax        = 30.f; // vr_flat_turnlag_cap's (degrees)
constexpr double portalNoKickTime = 0.05; // s: a tick and a little: the velocity the client lerps across a gate
constexpr float wallDropFull = 45.f; // drawnOffset: a sighted gun tilted this far at a wall is all of vr_flat_wall_tilt_drop down (degrees)
constexpr float bodyJumpedOver = 64.f; // the body as drawn this far from the pose's: a jump of the player, not a pose (units)
constexpr float lagSnapDeg = 45.f; // a view turned more than this in a frame was set (a teleporter, a respawn): no lag

// The drawn gun's turn onto what the crosshair is on (flatsight: a gun points from its muzzle at that point). The
// game's hand has it at once and the shot goes there, but the crosshair crossing a near edge moves that point by metres
// in a frame: drawn, the gun swings to it at this rate (1/s) instead of snapping. A look, like the sway.
constexpr float gunTurnEase = 18.f;

// The step's sway (vr_flat_sway): each change of the player's velocity kicks the hands the other way (units/s for each
// unit/s of change; more up and down: a jump's and a landing's dip), a spring this stiff and damped settles them.
constexpr float swayKick      = 0.12f;
constexpr float swayKickUp    = 0.17f;
constexpr float swayStiffness = 11.f;
constexpr float swayDamping   = 0.55f; // (of critical: a little overshoot, the settle)
constexpr float maxSway       = 5.f;   // units, softly

// The walk's bob (vr_flat_bob): a figure of eight at a run (320 units/s), its rate and size with the speed; breathing
// at rest. Units and degrees in the view's frame.
constexpr float runSpeed   = 320.f;
constexpr float bobRate    = 1.15f; // cycles a second at a run (two steps each)
constexpr float bobSide    = 0.7f;
constexpr float bobUp      = 0.6f;
constexpr float bobFwd     = 0.6f; // vr_flat_bob_fwd's at 1: units each way at a run (fwdBob)
constexpr float bobFwdMax  = 3.f;  // and its range
constexpr float bobRoll    = 0.8f;
constexpr float bobYaw     = 0.3f;
constexpr float bobEase    = 6.f;
constexpr float breathRate = 1.6f; // rad/s
constexpr float breathUp   = 0.2f;
constexpr float breathSide = 0.1f;

// Sliding: the walk's bob (the drawn view's, the hands', the body's ride) times this, vr_flat_slide_bob of it at a full
// slide pose (no walk: the feet stayed on the floor while the body bobbed through it).
[[nodiscard]] float slideBobScale()
{
    return 1.f - (1.f - za::clamp(vr_flat_slide_bob.value, 0.f, 1.f)) * flatmove::slideShare();
}

// flatfeel (his note 2026-12-07: "While moving forward and looking straight down ... the camera seems to bob a bit too
// much (it bobs towards the feet and back)"): Quake's view bob is straight up and down in the world; looking down, that
// is along the view, the eye coming at the feet and back (the floor's picture growing and shrinking). Its share along
// the view is the pitch's sine, and the floor's picture changes with the eye's move over its distance (the eye's height
// over the sine): the zoom goes as sin^2 of the pitch. So looking down the bob is cut by that much, to
// vr_flat_bob_look_down of it straight down; level, all of it (Quake's); looking up, as before.
[[nodiscard]] float lookDownBobScale()
{
    const float pitch = za::clamp(cl.viewangles[PITCH], 0.f, 90.f);
    const float s     = za::sin(glm::radians(pitch));
    return 1.f - (1.f - za::clamp(vr_flat_bob_look_down.value, 0.f, 1.f)) * s * s;
}
constexpr float breathPitch = 0.15f;

// The camera the hands are kept on: the drawn view, unless it is somewhere else (the chase camera, the ragdoll tool's
// orbit, a view standing further from his own head than keepNear): then the pose's own head. vr_flat_gun_near, eased to
// vr_flat_ads_near over the ironsight's travel -- and the mode's own nudges of the eye (vr_flat_cam_*) are put back
// before that distance is measured, so moving the eye does not read as "the view is somewhere else" and leave the hands
// and the crosshair measuring from the head while the screen is drawn from the nudged eye.
constexpr float nearMin    = 8.f; // vr_flat_gun_near / vr_flat_ads_near's range
constexpr float nearMax    = 60.f;
constexpr float camOffMax  = 20.f; // vr_flat_cam_fwd / vr_flat_cam_up / vr_flat_cam_side: how far the eye may be nudged
constexpr float eyeLeanMax = 30.f; // vr_flat_eye_lean's most: the chest's share of a look at 0.5 and this much of a
                                   // lever carries the eye 13 at 85 (his box's side is 16)
constexpr float eyeOffMax = 8.f; // vr_flat_eye_fwd / vr_flat_eye_up: the eye off the neck. At 8 and 8 a look up takes it 15.3 back; his box's side is 16

// The flatscreen eye's own nudge, in the view's frame: (forward, the view's right, up). 0 0 0 outside the mode, and 0 0
// 0 at the defaults -- which is why the defaults leave every number the mode measures exactly as they were.
[[nodiscard]] glm::vec3 camShift()
{
    if (!active())
    {
        return glm::vec3{0.f, 0.f, 0.f};
    }
    return {za::clamp(vr_flat_cam_fwd.value, -camOffMax, camOffMax),
            za::clamp(vr_flat_cam_side.value, -camOffMax, camOffMax),
            za::clamp(vr_flat_cam_up.value, -camOffMax, camOffMax)};
}

// The share of a look up (`pitch` < 0) the chest's lean and the neck's turn of the eye still take while his trunk is pitched
// forward (the body's pitch, avatar::ownPitchAngle: swimming under water, lying down): none from vr_flat_eye_pitched_body
// degrees on. His note 2026-11-23: looking up under water, the eye -- carried back by the neck's turn and the chest's
// lean, both made for an upright trunk -- stood among his own shoulders, swung up behind it by the swimming tilt, and saw
// them from below. A look down keeps both (they carry the eye forward, clear of the chest).
[[nodiscard]] float lookUpShare(float pitch)
{
    const float full = za::clamp(vr_flat_eye_pitched_body.value, 0.f, 90.f);
    if (pitch >= 0.f || full <= 0.f)
    {
        return 1.f;
    }
    return 1.f - za::clamp(avatar::ownPitchAngle() / full, 0.f, 1.f);
}

// How far the chest's share of the look carries the neck, and the head on it, off where a level look has them: a turn about the
// spine (vr_flat_eye_lean: how far under the neck it stands; flatplay::chestPitch, the chest's own turn, in solveTorso).
[[nodiscard]] glm::vec3 chestCarry(const glm::vec3& viewAngles)
{
    const float lean = glm::radians(chestPitch(viewAngles.x));
    glm::vec3   levelFwd{}, right{}, levelUp{};
    hands::angleVectors({0.f, viewAngles.y, 0.f}, levelFwd, right, levelUp);
    const float lever = za::clamp(vr_flat_eye_lean.value, 0.f, eyeLeanMax);
    return (levelFwd * za::sin(lean) + levelUp * (za::cos(lean) - 1.f)) * lever;
}

// The neck pivot (vr_flat_eye_pivot): the eye stands off a point in his neck (vr_flat_eye_fwd forward, vr_flat_eye_up
// up) and the look's pitch turns it about that point, so a look down carries it forward and clear of his chest, and a
// look up back and down. Against the level look's eye, the place everything else is measured from: nothing at a level
// look, whatever the yaw (no roll in it: a strafe's tilt of the view doesn't move the eye).
[[nodiscard]] glm::vec3 neckPivotShift(const glm::vec3& viewAngles)
{
    if (!active() || vr_flat_eye_pivot.value == 0.f)
    {
        return glm::vec3{0.f, 0.f, 0.f};
    }
    return neckTurn(viewAngles) * lookUpShare(viewAngles.x) + chestCarry(viewAngles);
}

// The eye's whole move in the world: the neck's turn, and the nudge along the axes of the view it is drawn with (the
// drawn view's angles: its own forward, right and up, punch and idle bob included -- "in the view's own frame of
// reference" is what the eye follows).
[[nodiscard]] glm::vec3 camShiftWorld(const glm::vec3& viewAngles)
{
    const glm::vec3 pivot = neckPivotShift(viewAngles);
    const glm::vec3 off   = camShift();
    if (off == glm::vec3{0.f, 0.f, 0.f}) // nothing to nudge (the defaults, and outside the mode)
    {
        return pivot;
    }
    glm::vec3 fwd{}, right{}, up{};
    hands::angleVectors(viewAngles, fwd, right, up);
    return pivot + fwd * off.x + right * off.y + up * off.z;
}

// The nudge alone, in the world: what a pose standing on the body carries (the neck's turn moves the eye off the body, not the hands).
[[nodiscard]] glm::vec3 camNudgeWorld(const glm::vec3& viewAngles)
{
    const glm::vec3 off = camShift();
    glm::vec3       fwd{}, right{}, up{};
    hands::angleVectors(viewAngles, fwd, right, up);
    return fwd * off.x + right * off.y + up * off.z;
}

// The distance the drawn hands and the crosshair's ray stop counting the drawn view as his own eyes at:
// vr_flat_gun_near with the hipfire pose, eased to vr_flat_ads_near over the ironsight's travel.
[[nodiscard]] float keepNear()
{
    const float hip = za::clamp(vr_flat_gun_near.value, nearMin, nearMax);
    const float ads = za::clamp(vr_flat_ads_near.value, nearMin, nearMax);
    return hip + (ads - hip) * flatsight::poseShare();
}

// The share of the drawn view's own move off the pose's eye (the walk's bob, a step's easing) the drawn body and hands
// ride together: vr_flat_body_bob, all of it in the ironsight (the sights stand on the view).
[[nodiscard]] float rideShare()
{
    const float share = za::clamp(vr_flat_body_bob.value, 0.f, 1.f);
    return share + (1.f - share) * flatsight::poseShare();
}

// (terrainik4) Unified flatscreen 1P camera drop: matches the avatar's frame-locked terrain torso drop so the 1P
// camera, crosshair, viewmodel, and avatar head/eyes always stay locked together on slopes, stairs, and landings.
[[nodiscard]] float terrainCameraDrop()
{
    return avatar::terrainDropZ();
}

// Whether the drawn view is his own eyes: not a chase view, and not standing further from his own head than keepNear --
// with the mode's own nudges put back first (see the block above). drawnOffset and crosshairRay both ask this, so the
// drawn weapon and the shot's crosshair can never be measuring from different cameras.
[[nodiscard]] bool viewIsHisOwn(const hands::State& s)
{
    if (chase_active.value || flattp::away()) // (the third-person camera out: vr_flattp.cpp)
    {
        return false;
    }
    // (His own eye: with the fly camera up, the view V_CalcRefdef made for him, not the camera's. vr_flycam.cpp)
    const glm::vec3 cam      = flycam::eyeOrg();
    const glm::vec3 eyeShift = camShiftWorld(flycam::eyeAngles()) + glm::vec3{0.f, 0.f, terrainCameraDrop()};
    return glm::length(cam - eyeShift - s.head) < keepNear();
}

// V's punch, seconds from the press: folded, thrown, held, drawn back.
constexpr float punchWind = 0.19f; // the fold takes about as long as the throw, on purpose: the game reads the hand's
                                   // motion, not its plan. A pose whose grip moves backward along the punch's own line
                                   // at more than 0.6 of the speed the fist hits with reads as a blow that wiggled out
                                   // and back (VR_MELEE_WIGGLE_BACK, VR_MELEE_WIGGLE_TIME 0.25 s) and is refused, and a
                                   // far point moving backward along its arm reads as pulled back (VR_MELEE_PULLBACK).
                                   // 11 units of fold in 0.19 s peaks at some 2.7 m/s, under the 3.6 that is 0.6 of the
                                   // 6 m/s the fist arrives at; the same fold in the old 0.13 s peaked past 4.5 (2026-11-03).
constexpr float punchStrike = 0.12f; // the throw is quick on purpose: what the game's melee rules read is the hand's
                                     // speed (vr_melee_speed 3.2 m/s, a weapon's swing 1.25 times that), not how far
                                     // the fist goes, and its reach is capped by the arm (armSpan, punchSwing). Its
                                     // length is also the window the wrist rule measures over (VR_MELEE_WRIST_TIME
                                     // 0.12 s), so a swing thrown this long is judged on this same distance.
constexpr float punchDwell = 0.07f;  // the extension is held a moment at its end before the arm draws back: what it
                                     // reached stays reached, and the draw-back is its own move rather than the tail of
                                     // the throw (measured: without the hold the fist was already on its way back
                                     // through what it punched while the game read the blow, so the only contacts the
                                     // monster's box gave were on the way out)
constexpr float punchBack  = 0.22f;
constexpr float punchReach = 24.f; // units the fist goes forward in the strike
constexpr float punchFold  = 6.f;  // where the chambered hand sits: this far out from its shoulder along the arm's own
                                 // line, and punchWindBack below it — the arm folds and the hand drops, so the chamber
                                 // is a bend rather than a walk back through the world (it used to bring the hand to
                                 // 2 units out, 14 units back: the game read that as a punch that pulled back, and its
                                 // speed as a blow that wiggled out and back — both refusals, measured 2026-11-03).
                                 // The fold is as deep as it is because the strike can only throw as far as the arm
                                 // reaches (armSpan, about 22 units here) and the hand already rests 16 of them out: an
                                 // extension from where it rests moves the fist 6 units, which read as the hand's speed
                                 // is well under what a landed blow needs (QC VR_Melee_LandNeed: 4.32 m/s a fist, 4.00
                                 // an axe), so the fold gathers the rest of the arm's length. At punchFold 6 the
                                 // chambered hand sits 5.8 out and 8.5 below its shoulder; measured the same day, the
                                 // throw then travels 17.6 units (16.1 of them forward) in its 0.12 s — a fist about
                                 // 6.7 m/s against the 4.0 an axe's blow asks for, a grip net of 0.49 m against the
                                 // 0.33 a swing at that speed is charged (VR_MELEE_RUN 0.2 with VR_MELEE_SLOW_RUN 0.4),
                                 // and a wrist 0.35 m over the wrist rule's own 0.12 s window against the 2.53 m/s a
                                 // swing's wrist is charged (vr_melee_wrist_speed 1.1 times VR_MELEE_WRIST_SWING 2.3).
constexpr float punchWindBack = 7.f; // and how much lower it sits there
constexpr float punchLevel = 0.25f; // the thrown fist's height, times where its hand rests at (0: level with its shoulder, 1: as it rests)

// Easing from one pose to the next (a weapon taken, a punch, a reach), in the view's frame.
constexpr float handEase  = 15.f;
constexpr float hangPitch = 60.f; // an empty hand at rest: its fingers this far below level (degrees)
constexpr float guardFwd = 12.f; // the guard a free hand beside a gun punches from (punchSwing): forward of its shoulder,
constexpr float guardDown = 11.f; // and below it, before the reach

// An empty hand off walls and props (handOffWall): kept vr_flat_wall_margin and this much more off them at rest (the
// fist round its point, as flatsight's freeRoom), found in this many halvings of the way to its shoulder, and eased
// back out at this rate (1/s, as flatsight's backOut: no jump as the wall clears; it goes back at once).
constexpr float handRoom        = 2.f;
constexpr int   handOffHalvings = 8;
constexpr float handBackOut     = 12.f;
constexpr float handMarginMax   = 24.f;

// V's punch and E's reach last this long after the press (vr_flatplay_status).
constexpr float punchTotal = punchWind + punchStrike + punchDwell + punchBack;

// A weapon's overhead swing (vr_flat_swing; his notes 2026-11-10): seconds of its windup (the hand up over the head,
// the weapon turned up), its hold at the top, the strike down to the crosshair, the hold at its end, and the way back.
struct SwingTimes
{
    float wind, top, strike, dwell, back;
};

// The overhead swing's numbers: a held weapon's or a prop's (vr_flat_swing_*), or V's overhand blow with an empty hand
// (vr_flat_overhand_*; flatmelee4, his words 2026-11-25): the same path (overheadSwing), each its own tunables.
struct SwingSet
{
    const Tunable &wind, &top, &strike, &dwell, &back;
    const Tunable &raiseUp, &raiseFwd, &raiseOut, &raisePitch, &raiseYaw, &raiseRoll;
    const Tunable &endPitch, &endDown, &endFwd, &endOut, &endYaw, &endRoll;
};
const SwingSet weaponSwing{vr_flat_swing_wind,
                           vr_flat_swing_top,
                           vr_flat_swing_strike,
                           vr_flat_swing_dwell,
                           vr_flat_swing_back,
                           vr_flat_swing_raise_up,
                           vr_flat_swing_raise_fwd,
                           vr_flat_swing_raise_out,
                           vr_flat_swing_raise_pitch,
                           vr_flat_swing_raise_yaw,
                           vr_flat_swing_raise_roll,
                           vr_flat_swing_end_pitch,
                           vr_flat_swing_end_down,
                           vr_flat_swing_end_fwd,
                           vr_flat_swing_end_out,
                           vr_flat_swing_end_yaw,
                           vr_flat_swing_end_roll};
const SwingSet fistSwing{vr_flat_overhand_wind,
                         vr_flat_overhand_top,
                         vr_flat_overhand_strike,
                         vr_flat_overhand_dwell,
                         vr_flat_overhand_back,
                         vr_flat_overhand_raise_up,
                         vr_flat_overhand_raise_fwd,
                         vr_flat_overhand_raise_out,
                         vr_flat_overhand_raise_pitch,
                         vr_flat_overhand_raise_yaw,
                         vr_flat_overhand_raise_roll,
                         vr_flat_overhand_end_pitch,
                         vr_flat_overhand_end_down,
                         vr_flat_overhand_end_fwd,
                         vr_flat_overhand_end_out,
                         vr_flat_overhand_end_yaw,
                         vr_flat_overhand_end_roll};
const SwingSet revSwing{vr_flat_revgrip_swing_wind,
                        vr_flat_revgrip_swing_top,
                        vr_flat_revgrip_swing_strike,
                        vr_flat_revgrip_swing_dwell,
                        vr_flat_revgrip_swing_back,
                        vr_flat_revgrip_swing_raise_up,
                        vr_flat_revgrip_swing_raise_fwd,
                        vr_flat_revgrip_swing_raise_out,
                        vr_flat_revgrip_swing_raise_pitch,
                        vr_flat_revgrip_swing_raise_yaw,
                        vr_flat_revgrip_swing_raise_roll,
                        vr_flat_revgrip_swing_end_pitch,
                        vr_flat_revgrip_swing_end_down,
                        vr_flat_revgrip_swing_end_fwd,
                        vr_flat_revgrip_swing_end_out,
                        vr_flat_revgrip_swing_end_yaw,
                        vr_flat_revgrip_swing_end_roll};

// Hand `h`'s swing's numbers (a bot's always the weapon's).
[[nodiscard]] const SwingSet& swingSet(int h)
{
    if (bot == nullptr && h >= 0 && h < HAND_COUNT)
    {
        if (fs().punchOverhand[h])
        {
            return fistSwing;
        }
        if (fs().punchRevGrip[h])
        {
            return revSwing;
        }
    }
    return weaponSwing;
}

// (A bot's held at its top longer, by its BotPoseIn::windup: its blow telegraphed, his voice note 2026-11-21.)
[[nodiscard]] SwingTimes swingTimes(const SwingSet& set = weaponSwing, float extraTop = 0.f)
{
    return {za::clamp(set.wind.value, 0.05f, 1.f),
            za::clamp(set.top.value, 0.f, 0.5f) + extraTop,
            za::clamp(set.strike.value, 0.05f, 0.5f),
            za::clamp(set.dwell.value, 0.f, 0.5f),
            za::clamp(set.back.value, 0.05f, 1.f)};
}

// A pole weapon's spear thrust (vr_flat_thrust; his notes 2026-11-23): seconds of its windup (drawn back along the
// pole), its hold there, the thrust forward, its hold at the end, and the way back to the spear pose.
struct ThrustTimes
{
    float               wind, hold, strike, dwell, back;
    [[nodiscard]] float total() const
    {
        return wind + hold + strike + dwell + back;
    }
};

// (A one-handed blade's thrust its own times, vr_flat_thrust_1h_*_time: flatmelee4.)
[[nodiscard]] ThrustTimes thrustTimes(bool pole)
{
    if (!pole)
    {
        return {za::clamp(vr_flat_thrust_1h_wind_time.value, 0.02f, 1.f),
                za::clamp(vr_flat_thrust_1h_hold_time.value, 0.f, 0.5f),
                za::clamp(vr_flat_thrust_1h_strike_time.value, 0.03f, 0.5f),
                za::clamp(vr_flat_thrust_1h_dwell_time.value, 0.f, 0.5f),
                za::clamp(vr_flat_thrust_1h_back_time.value, 0.05f, 1.f)};
    }
    return {za::clamp(vr_flat_thrust_wind_time.value, 0.02f, 1.f),
            za::clamp(vr_flat_thrust_hold_time.value, 0.f, 0.5f),
            za::clamp(vr_flat_thrust_strike_time.value, 0.03f, 0.5f),
            za::clamp(vr_flat_thrust_dwell_time.value, 0.f, 0.5f),
            za::clamp(vr_flat_thrust_back_time.value, 0.05f, 1.f)};
}

// Hand `h`'s thrust's times: by what it holds.
[[nodiscard]] ThrustTimes thrustTimesOf(int h)
{
    return thrustTimes(twohand::poleWeapon(heldIn(h)));
}

// How long `h`'s punch lasts: the fist's throw, a weapon's overhead swing, or a pole weapon's thrust.
[[nodiscard]] float punchLen(int h)
{
    if (fs().punchThrust[h])
    {
        return thrustTimesOf(h).total();
    }
    if (!fs().punchOverhead[h])
    {
        return punchTotal;
    }
    const SwingTimes w = swingTimes(swingSet(h));
    return w.wind + w.top + w.strike + w.dwell + w.back;
}

// And how long its last part, the arm drawn back, takes.
[[nodiscard]] float punchBackLen(int h)
{
    return fs().punchThrust[h]     ? thrustTimesOf(h).back
           : fs().punchOverhead[h] ? swingTimes(swingSet(h)).back
                                   : punchBack;
}

[[nodiscard]] float ease(float k, float dt)
{
    return dt > 0.f ? 1.f - za::exp(-k * dt) : 1.f;
}

// `x`, never past `cap` either way: unchanged while small, bending smoothly towards it.
[[nodiscard]] float softCap(float x, float cap)
{
    return cap > 0.f ? x / za::sqrt(1.f + (x / cap) * (x / cap)) : 0.f;
}

// 0 before `start` + `len` seconds has begun, 1 at its end, eased at both ends (so its speed is continuous).
[[nodiscard]] float slide(double t, double start, float len)
{
    if (t <= start)
    {
        return 0.f;
    }
    const float u = za::clamp(static_cast<float>((t - start) / len), 0.f, 1.f);
    return u * u * (3.f - 2.f * u);
}

[[nodiscard]] bool bodyPose()
{
    return bot == nullptr && vr_flat_body_pose.value != 0.f; // (a bot's hands: off the old anchor, poseBot)
}

// The old pose's anchor against the body's real shoulder at a level look, standing: vr_flat_gun_*, _empty_*, _support_*
// are measured from the real one, in the view's frame (forward, out at the hand's side, up), so with vr_flat_body_pose
// 0 they come back off the anchor by this. And a punch keeps the old anchor's numbers: where it winds up and how far it
// throws (punchSwing) were tuned on them.
constexpr glm::vec3 anchorFromShoulder{2.5f, -3.f, 12.f};

// Where a shoulder is: the joint the arm hangs from, before the hand lifts it (avatar::restShoulders: his crouch, the stance's
// turn and the chest's share in it), kept by poseHands; with vr_flat_body_pose 0 the old anchor (hands::bodyAnchor).
[[nodiscard]] glm::vec3 shoulder(const hands::State& s, int h)
{
    if (bodyPose() && fs().shouldersKnown)
    {
        return fs().shoulders[h];
    }
    const glm::vec3 off{vr_shoulder_offset_x.value, vr_shoulder_offset_y.value, vr_shoulder_offset_z.value};
    return h == HAND_OFF ? hands::bodyAnchor(s, {off.x, -off.y, off.z})
                         : hands::bodyAnchor(s, off); // mirrored across the body's centre line: only the side changes
                                                      // (as vr_body.cpp's and vr_twohand.cpp's shoulders)
}

// The weapon id `h` holds (STAT_QVR_WEAPON / STAT_QVR_WEAPON2: the ids the game code and the engine share,
// vr_weapon_ids.h); WID_FIST for an empty hand.
[[nodiscard]] int heldWid(int h)
{
    if (bot != nullptr)
    {
        return bot->wid[h];
    }
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2];
}

// The hands a fire button punches with: the weapon's own trigger does the striking, so only a hand that strikes with a
// swing punches — an empty hand (the fist: it is in the flatscreen cycle, QC weapons.qc), the axe, HIPNOTIC's mjolnir,
// a knight's sword, the crowbar, the super axe. Not the chainsaw (its trigger runs the chain: vr_chainsaw.qc), not the
// toolgun or the grapple, not a gun (its trigger fires it).
[[nodiscard]] bool punchesWith(int h)
{
    if (!bot && (lighter::busy(h) || flatgrenade::fuseIn(h)))
        return false;
    switch (heldWid(h))
    {
        case WID_FIST:
        case WID_AXE:
        case WID_MJOLNIR:
        case WID_SWORD:
        case WID_CROWBAR:
        case WID_SUPERAXE:
            return true;
        default:
            return false;
    }
}

// What the drawn arm can hold a hand at, world units from its shoulder: the body's arm (vr_body_arm_length times the
// model's bones), stretched up to vr_body_arm_stretch, then the shoulder reaching out by vr_body_shoulder_reach — the
// same order and the same numbers vr_avatar.cpp solves the arm with ("only past all of it does the hand leave the
// arm"). Body Calibration's own measured arms differ from the model's; the tests run without it.
[[nodiscard]] float armMetre()
{
    // (a bot's arms at its own height: poseBot)
    return units::metresToUnits() * (bot != nullptr ? bot->eyeHeight / units::modelEyeHeight : units::bodyScale());
}

// The arm as it is, unstretched: shoulder to wrist, straight (the bones alone). tpbody (his words 2026-12-01: "the
// other arm is very stretched in an unnatural pose"): the relaxed hand's place is a share of this, not of armSpan,
// whose stretch put it 1.4 times the arm's length below the shoulder.
[[nodiscard]] float armNatural()
{
    float upper, fore;
    avatar::armBones(upper, fore);
    return (upper + fore) * armMetre() * za::clamp(vr_body_arm_length.value, 0.5f, 2.f);
}

[[nodiscard]] float armSpan()
{
    return armNatural() * za::max(1.f, vr_body_arm_stretch.value) + za::max(0.f, vr_body_shoulder_reach.value) * armMetre();
}

// The body pose's limits, the part of them that is shape and not taste.
constexpr float poseTweakMax = 10.f; // the body pose's tweaks in units (vr_flat_arm_out_down, vr_flat_crouch_shoulder_*)
constexpr float clearMost      = 15.f;  // vr_flat_clear_chest, vr_flat_clear_eye
constexpr float clearEase      = 3.f;   // the chest's limit eases in over this much above it, units
constexpr float clearFadeAbove = 6.f;   // a hand this far over its shoulder has no chest to clear
constexpr float eyeEase        = 1.5f;  // the eye's limit, the same
constexpr float neckLength     = 0.09f; // the neck under the top of it, metres of the body (vr_flatsweep's shape)
constexpr float screenEase     = 2.f;   // the screen's limit, the same
constexpr float keepEase       = 0.1f;  // the arm limits, the same, as a share of the arm
constexpr float acrossKeep = 0.8f; // the stance's hotspot keeps across the view within this much of what the free arm keeps it at
constexpr float lookMost = 85.f; // a look straight down, for the arm's move out

constexpr float stanceFadeFrom = 10.f; // the look's degrees off level the stance starts fading at, and has gone by
constexpr float stanceFadeTo   = 55.f;

// Lying down's share of the held weapon's pose (vr_flat_gun_*_prone): how far down he is, with the body pose on (a
// bot's: its own, poseBot).
[[nodiscard]] float proneShare()
{
    if (bot != nullptr)
    {
        return za::clamp(bot->lying, 0.f, 1.f);
    }
    return bodyPose() ? keyState().proneRatio : 0.f;
}

// tpbody (his words 2026-12-01: "The arm that doesn't hold anything should also realistically swing a bit as the player
// is moving"): a relaxed hand's arm swung forward about its shoulder (radians; back is negative) opposite its own side's
// leg, on the legs' own gait (avatar::ownGait: the body as drawn), Arm Swing at a walk to Arm Swing Run at a full run,
// none sideways, sliding, swimming or lying down; `share` of it (the relaxed pose's: none in the guard). The legs put the
// left foot ahead at the gait's 0 (vr_avatar_legs.cpp gaitOffset), so the right arm is ahead there.
// The swing behind the shoulder is this share of the one in front (a walker's arm swings further forward than back; the
// back of a full run's swing also stretched the arm 5%, the hand's own turn carrying its wrist off).
constexpr float armSwingBack = 0.6f;

[[nodiscard]] float armSwingDeg(const Tunable& t)
{
    return za::clamp(t.value, -45.f, 45.f);
}

[[nodiscard]] float armSwingMost()
{
    return glm::radians(za::max(za::fabs(armSwingDeg(vr_flat_arm_swing)), za::fabs(armSwingDeg(vr_flat_arm_swing_run))));
}

[[nodiscard]] float armSwing(int h, float share)
{
    const avatar::GaitNow g     = avatar::ownGait();
    const float           walk  = armSwingDeg(vr_flat_arm_swing);
    const float           amp   = glm::radians(walk + (armSwingDeg(vr_flat_arm_swing_run) - walk) * g.run);
    const float           phase = g.phase + glm::radians(za::clamp(vr_flat_arm_swing_phase.value, -180.f, 180.f)) +
                                  (h == HAND_OFF ? glm::pi<float>() : 0.f);
    return amp * za::cos(phase) * g.forward * g.walk * share * (1.f - proneShare());
}

// tpbody (his words 2026-12-01: "While lying down, legs and arms should crawl while the player is moving"): lying down,
// a relaxed hand rests on the floor ahead of its shoulder (Crawl Out, Crawl Down of the unstretched arm, `natural`); moving,
// the two crawl in turn on the legs' crawl (avatar::ownGait: the leg on the other side drawn up as a hand reaches): each
// reaches out to Crawl Reach, lifted (Crawl Lift), and pulls back along the floor to Crawl Pull. A hand in the guard
// (`guard`: both hands empty) crawls only while moving; still, it keeps its guard. Shares of the arm off the shoulder,
// in the hang's level frame (`at`), and the hand's pitch and roll, eased in by how far down he is.
[[nodiscard]] float crawlReach()
{
    return za::clamp(vr_flat_crawl_reach.value, -0.5f, 1.f);
}
[[nodiscard]] float crawlPull()
{
    return za::clamp(vr_flat_crawl_pull.value, -0.5f, 1.f);
}

// Hand `h`'s crawling stroke now, off the middle of its reach and pull, at the full crawl (shares of the arm, the
// hang's level frame): x ahead (Crawl Reach to Crawl Pull and back), z the lift (Crawl Lift on the way forward: the
// reach growing, the second half of its cycle). The two hands in turn.
[[nodiscard]] glm::vec2 crawlStroke(int h, const avatar::GaitNow& g)
{
    const float psi = g.crawlPhase + (h == HAND_OFF ? glm::pi<float>() : 0.f);
    return {0.5f * (crawlReach() - crawlPull()) * za::cos(psi),
            za::clamp(vr_flat_crawl_lift.value, 0.f, 0.5f) * za::max(0.f, -za::sin(psi))};
}

void crawlPose(int h, float guard, float natural, float sideOf, glm::vec3& at, float& pitchTo, float& rollTo)
{
    const float lying = proneShare();
    if (lying <= 0.f)
    {
        return;
    }
    const avatar::GaitNow g = avatar::ownGait();
    const float           w = lying * ((1.f - guard) + guard * g.crawl);
    if (w <= 0.f)
    {
        return;
    }
    const glm::vec2 stroke  = crawlStroke(h, g) * g.crawl;
    const float     ahead   = 0.5f * (crawlReach() + crawlPull()) + stroke.x;
    const float     lift    = stroke.y;
    const glm::vec3 crawlAt = glm::vec3{ahead,
                                        sideOf * za::clamp(vr_flat_crawl_out.value, -0.5f, 1.f),
                                        -za::clamp(vr_flat_crawl_down.value, -0.5f, 1.f) + lift} *
                              natural;
    at += (crawlAt - at) * w;
    pitchTo += (za::clamp(vr_flat_crawl_pitch.value, -90.f, 90.f) - pitchTo) * w;
    rollTo += (sideOf * za::clamp(vr_flat_crawl_roll.value, -180.f, 180.f) - rollTo) * w;
}

// crawlarm (his words 2026-12-01: "An hand holding a weapon 1H should also participate to the laying down crawling
// animation, but with less intensity"): lying down and crawling, a hand holding a weapon in one hand moves with its own
// side's stroke (crawlStroke: the free hand's reach, pull and lift) by Crawl: Held Weapon Motion (vr_flat_crawl_gun_share),
// its aim kept, as the swim stroke's held weapon (vr_flat_swim_gun_share). Not a weapon held in two hands (the free hand
// on its grip, the melee two-handed stance, a pole), nor while the hand does anything else (a shot, a blow, the parry,
// the sights, a reload's trip, a grab, the grenade, the hands' swap): eased out of it and back at handEase. Flat-screen
// only (a headset's hands are its controllers'), the player's own hands (a bot's body is posed from its own gait).
void crawlHeldPose(hands::State& s, int h, float yaw, float dt)
{
    const int   slot = heldIn(h);
    const bool  own = slot >= 0 && !twohand::poleWeapon(slot) && !client::attacking(h) && !punching(h) && !shoving(h) &&
                      parryShare(h) <= 0.f && !flatreload::busy(h) && !flatfgrab::busy(h) && !flatgrenade::busy(h) &&
                      !flatswap::busy() && flatsight::poseShare() <= 0.01f;
    const float want  = own ? (1.f - flatsight::pinShare(1 - h)) * (1.f - melee2HShare(h)) : 0.f;
    float&      in    = fs().crawlHeld[h];
    in                = slot < 0 ? 0.f : dt > 0.f ? in + (want - in) * ease(handEase, dt) : in;
    const float lying = proneShare();
    if (in <= 0.f || lying <= 0.f)
    {
        return;
    }
    const avatar::GaitNow g = avatar::ownGait();
    const float           w = in * lying * g.crawl * za::clamp(vr_flat_crawl_gun_share.value, 0.f, 1.f) * armNatural();
    if (w <= 0.f)
    {
        return;
    }
    glm::vec3 levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, yaw, 0.f}, levelFwd, levelRight, levelUp);
    const glm::vec2 stroke = crawlStroke(h, g);
    s.pos[h] += (levelFwd * stroke.x + levelUp * stroke.y) * w;
}

// A lying-down gun pose number at the look `pitch` (Quake's: positive down): `level` at a level look, going to `down`
// looking straight down and `up` straight up along the same smooth curve as Gun Out's (gunOutAt).
[[nodiscard]] float proneAt(const Tunable& level, const Tunable& down, const Tunable& up, float pitch)
{
    const float l = poseNum(level);
    const float w = geom::smooth01(za::clamp(glm::abs(pitch) / lookMost, 0.f, 1.f));
    return l + (poseNum(pitch >= 0.f ? down : up) - l) * w;
}

// Dual wielding lying down, hand `h`'s gun's own nudge (vr_flat_dual_prone_main_* / _off_*): forward, out at its side, up.
[[nodiscard]] glm::vec3 dualProneMove(int h)
{
    return h == HAND_OFF
               ? glm::vec3{poseNum(vr_flat_dual_prone_off_fwd),
                           poseNum(vr_flat_dual_prone_off_out),
                           poseNum(vr_flat_dual_prone_off_up)}
               : glm::vec3{poseNum(vr_flat_dual_prone_main_fwd),
                           poseNum(vr_flat_dual_prone_main_out),
                           poseNum(vr_flat_dual_prone_main_up)};
}

// And its drawn turn (degrees: the muzzle up, out at its side, the top canted out), as Quake's angles of the hand's own
// frame (pitch down, yaw left, roll the right side down).
constexpr float         dualProneTurnMost = 45.f;
[[nodiscard]] glm::vec3 dualProneTurn(int h)
{
    const float side = h == HAND_OFF ? -1.f : 1.f;
    const auto  deg  = [](const Tunable& c) { return za::clamp(c.value, -dualProneTurnMost, dualProneTurnMost); };
    const bool  off  = h == HAND_OFF;
    return {-deg(off ? vr_flat_dual_prone_off_pitch : vr_flat_dual_prone_main_pitch),
            -side * deg(off ? vr_flat_dual_prone_off_yaw : vr_flat_dual_prone_main_yaw),
            side * deg(off ? vr_flat_dual_prone_off_roll : vr_flat_dual_prone_main_roll)};
}

// The toolgun held in the main hand (F7), flatscreen: its own drawn nudge, forward / right / up in the view's frame
// (units), and turn (degrees, Quake's angles of the hand's frame: pitch muzzle up, yaw muzzle right, roll the top
// right). Drawn only: the tool's ray, its panel and its aim keep the crosshair. 0 = as the hand held it before.
[[nodiscard]] glm::vec3 toolgunMove()
{
    const auto n = [](const Tunable& c) { return za::clamp(c.value, -30.f, 30.f); };
    return {n(vr_flat_toolgun_fwd), n(vr_flat_toolgun_right), n(vr_flat_toolgun_up)};
}
[[nodiscard]] glm::vec3 toolgunTurn()
{
    const auto d = [](const Tunable& c) { return za::clamp(c.value, -90.f, 90.f); };
    return {-d(vr_flat_toolgun_pitch), -d(vr_flat_toolgun_yaw), d(vr_flat_toolgun_roll)};
}

// The held weapon's Gun Out at the look `pitch` (Quake's: positive down): vr_flat_gun_out at a level look (crouched,
// vr_flat_gun_out_crouch, by how deep), going to vr_flat_gun_out_down looking straight down and vr_flat_gun_out_up
// straight up along a smooth curve (no corner at level or at the ends): the gun comes in towards the middle looking up
// or down, as his tuning has it (1 level, -4 at either end, -2 crouched).
[[nodiscard]] float gunOutAt(float pitch)
{
    const float crouched = bodyPose() ? keyState().ratio : 0.f;
    const float level = poseNum(vr_flat_gun_out) + (poseNum(vr_flat_gun_out_crouch) - poseNum(vr_flat_gun_out)) * crouched;
    const float end     = poseNum(pitch >= 0.f ? vr_flat_gun_out_down : vr_flat_gun_out_up);
    const float w       = geom::smooth01(za::clamp(glm::abs(pitch) / lookMost, 0.f, 1.f));
    const float upright = level + (end - level) * w;
    // (Lying down, its own: vr_flat_gun_out_prone, going to _prone_down / _prone_up the same way, by how far down he is.)
    return upright +
           (proneAt(vr_flat_gun_out_prone, vr_flat_gun_out_prone_down, vr_flat_gun_out_prone_up, pitch) - upright) *
               proneShare();
}

// Where a hand sits relative to its shoulder, in the view's frame: the held weapon's pose (vr_flat_gun_ahead / _down /
// _out), the free hand's next to the other hand's gun (vr_flat_support_*), an empty hand's (vr_flat_empty_*). Positive
// is forward, out at that hand's own side, and down (the z term reads the negative of the cvar, which is why the cvars
// read "how far below": a bigger number is a lower hand, as it was when these were the constants). vr_flat_reach
// multiplies the whole thing, as it did before.
[[nodiscard]] glm::vec3 targetOffset(int h, float reach, bool otherHolds, float pitch, float stanceAsked = -1.f)
{
    const float side = h == HAND_OFF ? -1.f : 1.f;
    if (heldIn(h) >= 0)
    {
        // (The stance's own, on a long gun: flatsight::stanceAndLook. A level look's: a look up or down takes it off,
        // and so does some of it a crouch, whose trunk leans into the gun.)
        const float away = bodyPose()
                               ? za::clamp((glm::abs(pitch) - stanceFadeFrom) / (stanceFadeTo - stanceFadeFrom), 0.f, 1.f)
                               : 0.f;
        const float crouched = bodyPose() ? keyState().ratio * za::clamp(vr_flat_stance_fade_crouch.value, 0.f, 1.f) : 0.f;
        const float fade   = (1.f - crouched) *
                             (1.f - za::clamp(vr_flat_stance_fade.value, 0.f, 1.f) * away * away * (3.f - 2.f * away));
        const float stance = (stanceAsked >= 0.f ? stanceAsked : flatsight::stanceShare(h)) * fade;
        // (A gun whose grip the free hand takes for real gets the stance's height, not its way back or in: the same
        // height on the screen as the others. Pulled back, the free hand's punch missed: FLATPLAY.md, "The stance".)
        const float lift = (stanceAsked >= 0.f ? stanceAsked : flatsight::stanceLift(h)) * fade;
        // (Crouched, the gun goes out at its side, its stock off the chest the crouch leans forward.)
        const float crouchOut = bodyPose()
                                    ? keyState().ratio * za::clamp(vr_flat_crouch_gun_out.value, -poseTweakMax, poseTweakMax)
                                    : 0.f;
        // (And its own nudge forward and up, as deep as the crouch: vr_flat_crouch_gun_fwd, vr_flat_crouch_gun_up.)
        const glm::vec3 crouchBy = bodyPose()
                                       ? keyState().ratio *
                                             glm::vec3{za::clamp(vr_flat_crouch_gun_fwd.value, -poseTweakMax, poseTweakMax),
                                                       0.f,
                                                       za::clamp(vr_flat_crouch_gun_up.value, -poseTweakMax, poseTweakMax)}
                                       : glm::vec3{0.f};
        // (A pistol's stance: both hands in front of him, its own numbers. A long gun's: towards the shoulder pocket.)
        const bool  pistol = flatsight::stancePistol();
        const float back   = poseNum(pistol ? vr_flat_pistol_back : vr_flat_stance_back);
        const float in     = poseNum(pistol ? vr_flat_pistol_in : vr_flat_stance_in);
        const float upBy   = poseNum(pistol ? vr_flat_pistol_up : vr_flat_stance_up);
        // (Gun Forward and Gun Down crouched take over from the standing ones by how deep the crouch is, as Gun Out
        // Crouched does in gunOutAt: vr_flat_gun_ahead_crouch, vr_flat_gun_down_crouch.)
        const float deep    = bodyPose() ? keyState().ratio : 0.f;
        const float aheadUp = poseNum(vr_flat_gun_ahead) +
                              (poseNum(vr_flat_gun_ahead_crouch) - poseNum(vr_flat_gun_ahead)) * deep;
        const float belowUp = poseNum(vr_flat_gun_down) +
                              (poseNum(vr_flat_gun_down_crouch) - poseNum(vr_flat_gun_down)) * deep;
        // (Lying down, Gun Forward / Down Prone take over by how far down he is, each going to its own looking straight
        // down or up: vr_flat_gun_ahead_prone(_down, _up), vr_flat_gun_down_prone(_down, _up).)
        const float prone = proneShare();
        const float ahead = aheadUp +
                            (proneAt(vr_flat_gun_ahead_prone, vr_flat_gun_ahead_prone_down, vr_flat_gun_ahead_prone_up, pitch) -
                             aheadUp) *
                                prone;
        const float below = belowUp +
                            (proneAt(vr_flat_gun_down_prone, vr_flat_gun_down_prone_down, vr_flat_gun_down_prone_up, pitch) -
                             belowUp) *
                                prone;
        // (In a slide, its own nudges by the slide's share: vr_flat_gun_ahead_slide, _down_slide, _out_slide.)
        const float     slid = bodyPose() ? flatmove::slideShare() : 0.f;
        const glm::vec3 slideBy{poseNum(vr_flat_gun_ahead_slide),
                                poseNum(vr_flat_gun_out_slide),
                                poseNum(vr_flat_gun_down_slide)};
        // (Dual wielding lying down, each hand's own nudge by how far down he is: no stance lifts two guns, and at Gun
        // Down Prone they hung a hand's width over the floor, their grips in it: vr_flat_dual_prone_main_* / _off_*.)
        const glm::vec3 dual = otherHolds ? dualProneMove(h) * prone : glm::vec3{0.f};
        return {(ahead - stance * back + crouchBy.x + slid * slideBy.x + dual.x) * reach,
                side * (gunOutAt(pitch) - stance * in + crouchOut + slid * slideBy.y + dual.y) * reach,
                -(below - lift * upBy - crouchBy.z + slid * slideBy.z - dual.z) * reach};
    }
    const glm::vec3 empty{poseNum(vr_flat_empty_fwd) * reach,
                          side * poseNum(vr_flat_empty_out) * reach,
                          -poseNum(vr_flat_empty_down) * reach};
    if (otherHolds)
    {
        // (At a wall the free hand lets go of the other's gun, to an empty hand's place: flatsight::wallLetGo.)
        const glm::vec3 support{poseNum(vr_flat_support_fwd) * reach,
                                side * poseNum(vr_flat_support_out) * reach,
                                -poseNum(vr_flat_support_down) * reach};
        return support + (empty - support) * (bot != nullptr ? 0.f : flatsight::wallLetGo(1 - h));
    }
    return empty;
}

// (hipcrouch) The rest (targetOffset) at another crouch share than this frame's (the player's own pose: the keys are
// the seat's).
[[nodiscard]] glm::vec3 restAtRatio(int h, float reach, bool otherHolds, float pitch, float ratio)
{
    FlatKeys&   k         = keyState();
    const float now       = k.ratio;
    k.ratio               = ratio;
    const glm::vec3 there = targetOffset(h, reach, otherHolds, pitch);
    k.ratio               = now;
    return there;
}

// A point on the punch's line: u of the way from `from` to `to` (both where a hand sits off its shoulder, in the view's
// frame). The line lies in the view's forward and up, the plane the old straight punch moved in: a punch stays a punch
// along the aim, and the hand's side off the centre line is held all the way along.
[[nodiscard]] glm::vec3 punchPoint(const glm::vec3& from, const glm::vec3& to, float u)
{
    return from + (to - from) * u;
}

// A hand's punch: the arm folded, the fist thrown along the arm's own line, the extension held, the arm drawn back, from
// where the hand rests. The fist is chambered to punchFold out from its shoulder along the arm's own line and
// punchWindBack lower — the arm folds and the hand drops. A punch thrown from where a hand hangs has to gather its speed
// somewhere, and gathering it by dragging the hand back through the world is what the game charges it for: it used to
// chamber 16 units back along the line, some 12 units of travel arriving as over 4 m/s of backward grip speed, and the
// game's own rules read that as a punch that pulled back and a blow that wiggled out and back, and refused it both ways
// (measured 2026-11-03). The throw is then an extension: from the fold out to what the arm can hold it at, along the same
// line the arm already lies on, so the arm straightens and the wrist travels with it — the arm solver puts the wrist on
// the shoulder-to-hand line, which is what the game's wrist rule measures, while a hand shoved along the aim over a bent
// arm moves the wrist nothing.
// (punchReach is the punch asking for its whole length; what the arm has is what it gets. The punch used to be a
// straight shove off the shoulder, past the arm's reach by as much as 14 units and its hand left hanging off the wrist:
// flatarm's `past its arm` said so, and drawnOffset holds a look, a knock or a shake to the same arm). The thrown fist
// keeps near the height its hand rests at (punchLevel): a hanging hand's fist goes forward rather than down, and a fist
// already out in front goes further forward rather than up into an upper-cut. Forward is what a blow needs - a part of
// what the hand holds must sweep through the thing in front of it, at vr_melee_speed (3.2 m/s, a weapon's swing 1.25
// times that, a stab 0.75: QC vr_melee.qc), and a fist thrown over what it was aimed at sweeps nothing: the punch used
// to rise into an upper-cut and dealt no damage at all to a knight standing in front of the player.
// `target`: what the crosshair is on (the point vr_flat_punch_aim_dist along its ray), off the same shoulder in the same
// frame as `rest`: the fist is thrown at it by vr_flat_punch_aim (his notes 2026-11-08: it hit low, beside the target).
[[nodiscard]] bool      fistsJab();
[[nodiscard]] glm::vec3 punchSwing(int h, const glm::vec3& rest, const glm::vec3& target)
{
    const double t = vr_gametime - fs().punchAt[h]; // the press's own clock: seconds since the punch was started. Each
                                                    // phase's start is on that same clock, so a phase eased from its
                                                    // start actually moves: given the press's absolute time instead, the
                                                    // easing never got past its first step and the whole punch arrived as
                                                    // three snaps between its poses (measured: 7, 16 and 22 units in a
                                                    // frame - longer than the 3 units a blow has to find in its sweep).
    if (t < 0.0 || t > punchTotal || fs().punchOverhead[h] || fs().punchThrust[h])
    {
        return rest; // (a weapon's overhead swing is overheadSwing's, a pole weapon's thrust thrustPose's)
    }
    const float span = za::max(4.f, armSpan());
    // A free hand beside a gun hangs low: its punch is measured from where a guard stands, not thrown at the floor.
    const float guardReach = za::clamp(vr_flat_reach.value, 0.25f, 3.f);
    const bool guards = heldIn(h) < 0 && heldIn(1 - h) >= 0 && !propInFist(h); // (a prop's fist is in its guard already)
    const glm::vec2 plane = guards ? glm::vec2{guardFwd * guardReach, -guardDown * guardReach}
                                   : glm::vec2{rest.x, rest.z}; // the punch's plane: the view's forward, its up and down
    const float     r0          = za::max(0.5f, glm::length(plane));
    const float     wound_share = za::min(r0, punchFold) / r0; // folded along its own line, to punchFold out
    const glm::vec3 wound{plane.x * wound_share, rest.y, plane.y * wound_share - punchWindBack};
    const glm::vec2 throwDir{plane.x, plane.y * punchLevel}; // thrown along the aim, kept near its own height
    const float     hit_share = za::min(span, r0 + punchReach) / za::max(0.05f, glm::length(throwDir));
    glm::vec3       thrown{plane.x * hit_share, rest.y, plane.y * punchLevel * hit_share};
    // Both fists' jabs (fistsJab; flatpunch, his words 2026-11-28: "The new alternating punches do not seem to target what
    // the crosshair is pointing at, please make them do so"): all the way to the target, each hand's, as the swing and the
    // thrust go to it. `target` is already on the crosshair's ray, at what it hits or as far as the arm reaches along it
    // (meleeAimPoint); the old share (0.7) and the old throw's length (punchReach past where it rests) left the fist up to
    // 7 units off that point, below and short of it: well off the crosshair at arm's length on the screen.
    const bool jab = fistsJab();
    if (const float aimShare = jab ? 1.f : za::clamp(vr_flat_punch_aim.value, 0.f, 1.f);
        aimShare > 0.f && glm::length(target) > 1.f)
    {
        // At the target, out to what the arm reaches (as far as the old throw went), never past the target itself.
        const float reachTo = jab ? glm::length(target) : za::min(glm::length(target), za::min(span, r0 + punchReach));
        thrown += (glm::normalize(target) * reachTo - thrown) * aimShare;
    }
    if (t < punchWind)
    {
        return punchPoint(rest, wound, slide(t, 0.0, punchWind));
    }
    if (t < punchWind + punchStrike)
    {
        return punchPoint(wound, thrown, slide(t, punchWind, punchStrike));
    }
    if (t < punchWind + punchStrike + punchDwell)
    {
        return thrown; // the extension held where it reached: what the punch got to stays got to, and the draw-back is
                       // its own move after it rather than the tail of the throw. Measured without the hold, the fist
                       // was already on its way back through what it punched while the game read the blow, and the only
                       // contacts the monster's box gave came on the way out (2026-11-03).
    }
    return punchPoint(thrown, rest, slide(t, punchWind + punchStrike + punchDwell, punchBack));
}

// What the punch, the swing and the shove go for, from shoulder `root` (his notes 2026-11-10: the swing a bit off
// centre): what the crosshair's ray hits, as the guns aim (flatsight::crosshairHit; vr_flat_melee_aim_hit), no further
// along the ray than the arm reaches from `root` (`armReach`: a punch or a swing, so the blow ends on the ray rather
// than beside it) or than vr_flat_punch_aim_dist (the shove's push, whose hands travel vr_flat_shove_anim_reach
// whatever the arm). 0: vr_flat_punch_aim_dist along the ray, as before. `jabFrom` (a jab, both fists: flatpunch):
// where its hand rests; the point then goes jabThrough past what the ray hits (the fist strikes into it: ended on its
// face, it only touched it and dealt no blow), and never nearer along the ray than punchReach past the hand (the old
// throw's reach: a grunt right in front, its face behind the fist's rest, is still struck), the arm's reach as ever its
// end. `lunge` (bayonet4, a weapon's or a prop's swing: swingLunge): what the crosshair hits beyond the arm's reach,
// but no further than `lunge` past it, is gone for all the same, vr_flat_melee_bite into it (the blow leans into it: an
// enemy right beside him stood past the fist's reach, his box's width, and the blade's end swung short of his body).
constexpr float jabThrough = 8.f;

// bayonet6 (his flat test 2026-12-04: the training dummy "goes through unregistered"): the crosshair's ray can pass a
// body close by without touching its model (level over the dummy's shoulders from behind, beside a head), so a blade
// blow's lean (meleeAimPoint's `lunge`) found nothing to lean to and the swing ended short of it, at the arm's reach.
// How far along the ray (`org`, `dir`) the middle of the monster whose box the ray meets within `most` units lies (at
// least where the ray enters it; at most `most`); -1 for none (no monster's box, or not hosting: no entities to meet).
[[nodiscard]] float bodyAlong(const glm::vec3& org, const glm::vec3& dir, float most)
{
    const za::Optional<trace_t> tr = worldtrace::move(org, glm::vec3{0.f}, glm::vec3{0.f}, org + dir * most, MOVE_NORMAL);
    const edict_t* e = tr ? tr->ent : nullptr;
    if (!tr || tr->fraction >= 1.f || e == nullptr || e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) ||
        e->v.takedamage == 0.f)
    {
        return -1.f;
    }
    const glm::vec3 mid{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f,
                        (e->v.absmin[1] + e->v.absmax[1]) * 0.5f,
                        (e->v.absmin[2] + e->v.absmax[2]) * 0.5f};
    return za::min(most, za::max(tr->fraction * most, glm::dot(mid - org, dir)));
}

[[nodiscard]] glm::vec3 meleeAimPoint(
    const hands::State& s,
    const glm::vec3&    aim,
    const glm::vec3&    root,
    bool                armReach,
    const glm::vec3*    jabFrom = nullptr,
    float               lunge   = 0.f,
    float               tipLen  = 0.f,
    float               bite    = -1.f)
{
    glm::vec3 org, dir;
    crosshairRay(s, aim, org, dir);
    const float fixed = za::clamp(vr_flat_punch_aim_dist.value, 8.f, 96.f);
    float       hit   = glm::dot(flatsight::crosshairHit(s, aim) - org, dir);
    if (jabFrom)
    {
        hit = za::max(hit + jabThrough, glm::dot(*jabFrom - org, dir) + punchReach);
    }
    // (The furthest point along the ray the arm reaches: |org + dir d - root| = its span.)
    const glm::vec3 w       = org - root;
    const auto      reachOf = [&](float span)
    {
        const float b    = glm::dot(w, dir);
        const float disc = b * b - (glm::dot(w, w) - span * span);
        return armReach && disc > 0.f ? -b + za::sqrt(disc) : fixed;
    };
    const float span  = za::max(4.f, armSpan());
    const float reach = reachOf(span);
    if (armReach && lunge > 0.f && hit > reach)
    {
        // (what the blade's end reaches from there: `tipLen`, the weapon's or the loose blade's beyond the fist)
        const float leaned = reachOf(span + lunge);
        const float most   = leaned + za::max(0.f, tipLen);
        // (bayonet6: the ray past a body's model, through its box: its middle, bodyAlong)
        const float on = hit <= most ? hit : bodyAlong(org, dir, most);
        if (on >= 0.f && on <= most)
        {
            // (`bite` -1: vr_flat_melee_bite; a loose blade's swing its own, swingBite)
            const float into = za::clamp(bite >= 0.f ? bite : vr_flat_melee_bite.value, 0.f, 16.f);
            return org + dir * za::clamp(za::min(on + into, leaned), 8.f, 96.f);
        }
    }
    return org + dir * za::clamp(za::min(hit, reach), 8.f, 96.f);
}

// bayonet4: how far past the arm's reach hand `h`'s blow may lean to what the crosshair is on (vr_flat_melee_lunge): a
// weapon's or a prop's overhead swing, a one-handed blade's or a loose blade's thrust (thrustLunge); not a fist's, not
// a bot's, not a pole weapon's (its pole reaches). (bayonet5: only a melee weapon or a stabbing blade (weapons.txt's
// melee, embed 1), of the props only a loose blade (bladePropLocal): a gun's swing, the Crystal Lance's included (a
// pole gun: poleParries), leaned on too and struck nothing, flatthrust_test's Lance case.)
[[nodiscard]] bool  bladePropLocal(int h, glm::vec3& local, glm::vec3* tip = nullptr);
[[nodiscard]] float swingLunge(int h)
{
    if (bot != nullptr || h < 0 || h >= HAND_COUNT || !punching(h) || !fs().punchOverhead[h] || fs().punchOverhand[h])
    {
        return 0.f;
    }
    const int  slot = heldIn(h);
    glm::vec3  blade{0.f};
    const bool blades = slot >= 0 ? (meleeIn(h) || static_cast<int>(weapons::value(slot, weapons::Key::Embed)) == 1) &&
                                        !twohand::poleWeapon(slot) && !poleParries(h)
                                  : bladePropLocal(h, blade);
    // (bayonet5: a loose blade's own, vr_flat_melee_prop_lunge: held by its handle, its point up off the fist, it comes
    // down on him later in the swing, and 16 units past his box struck nothing at the weapons' lean)
    return !blades ? 0.f : za::clamp(slot >= 0 ? vr_flat_melee_lunge.value : vr_flat_melee_prop_lunge.value, 0.f, 32.f);
}

// bayonet5: how far hand `h`'s leaned swing goes into what the crosshair is on (meleeAimPoint's `bite`): a loose
// blade's vr_flat_melee_prop_bite; -1 for anything else (vr_flat_melee_bite).
[[nodiscard]] float swingBite(int h)
{
    glm::vec3 blade{0.f};
    return bot == nullptr && heldIn(h) < 0 && bladePropLocal(h, blade) ? vr_flat_melee_prop_bite.value : -1.f;
}

// bayonet4: how far hand `h`'s weapon or loose blade reaches past the fist (its point, as last placed: flatsight's
// muzzle, bladePropLocal's tip); 0 for anything else (a carried box, a brick).
[[nodiscard]] float swingTip(int h)
{
    glm::vec3 tip{0.f}, blade{0.f};
    if (heldIn(h) >= 0 ? flatsight::muzzleInHand(h, tip) : bladePropLocal(h, blade, &tip))
    {
        return glm::length(tip);
    }
    return 0.f;
}

// (ropes3, his flat note 2026-12-03: "completely unable to cut a rope while I'm climbing it ... I would like to also be
// able to cut it while I'm climbing it") Hanging on a rope by the other hand, a weapon's overhead swing goes for the
// rope he hangs on (it passes his face, beside the crosshair's ray, which the swing never met): its point nearest the
// crosshair's ray, at least ropeCutClear from his hand on it (looking down: under the hand, he goes on hanging from the
// part above; looking up: over it, he falls holding the part below: vr_climbrope_cut.inc cutRope), at most ropeCutUp
// over it (the arm reaches no higher across) or ropeCutDown under it.
// The rope runs down in front of his face and chest, so an overhead chop would come down along it, never across: the
// swing is a side chop instead (overheadSwing, fs().ropeChop), from ropeChopWide out on the hand's own side to as far
// across, ropeChopBack nearer than the rope (the blade's head, ahead of the hand, meets it). False: not hanging on a
// rope by the other hand (the crosshair's point as ever).
constexpr float ropeCutClear = 10.f; // units along the rope from the other hand's hold, at least
constexpr float ropeCutUp    = 14.f; // ... at most over it
constexpr float ropeCutDown  = 30.f; // ... at most under it
constexpr float ropeChopWide = 16.f; // units the side chop starts out to the hand's side of the rope, and ends across
constexpr float ropeChopRise = 4.f;  // ... its start over the cut
constexpr float ropeChopBack = 8.f;  // ... the hand's way nearer than the rope
[[nodiscard]] bool ropeSwingAim(int h, const hands::State& s, const glm::vec3& aim, glm::vec3& out)
{
    const int o = 1 - h;
    glm::vec3 hold, holdOut, ropeAt, ropeUp;
    float     thick = 0.f;
    if (heldIn(h) < 0 || !climb::heldAt(o, hold, holdOut) || !climb::ropeHold(hold) ||
        !climbrope::clientRopeNearest(hold, 16.f, ropeAt, ropeUp, thick))
    {
        return false;
    }
    glm::vec3 org, dir;
    crosshairRay(s, aim, org, dir);
    // The rope's line (ropeAt + ropeUp x) nearest the ray (org + dir t).
    const glm::vec3 w  = ropeAt - org;
    const float     uu = glm::dot(ropeUp, ropeUp), ud = glm::dot(ropeUp, dir), dd = glm::dot(dir, dir);
    const float     den = uu * dd - ud * ud;
    float           x   = den > 1e-4f ? (ud * glm::dot(w, dir) - dd * glm::dot(w, ropeUp)) / den : 0.f;
    if (za::fabs(x) < ropeCutClear)
    {
        x = dir.z > 0.f ? ropeCutClear : -ropeCutClear; // (on the hand: over it looking up, else under it)
    }
    x   = za::clamp(x, -ropeCutDown, ropeCutUp);
    out = ropeAt + ropeUp * x;
    return true;
}

// A weapon's overhead swing (vr_flat_swing; his notes 2026-11-10, replacing the fist's straight throw for anything
// held): the hand goes up over the head (vr_flat_swing_raise_fwd / _up / _out: off the eye) with the weapon turned up
// (vr_flat_swing_raise_pitch, and _raise_yaw / _raise_roll), waits a moment there, and comes down round the shoulder to
// what the crosshair is on (`at`, under it by vr_flat_swing_end_down, ahead by _end_fwd, out by _end_out, at what the
// arm reaches), the wrist turning all the way through until the weapon points down (vr_flat_swing_end_pitch, and
// _end_yaw / _end_roll); held, then back to `rest`, where the hand is posed without it. World places; `root` the
// shoulder, `fwd`, `right`, `up` the frame the hands are placed in. `turn`: how far the weapon is turned off its pose
// (degrees: up, out to its side, rolled; turnedHand). The blow is the game's to find, as the fist's: the hand's motion
// is a real one (an action, vr_handsource.hpp), and what the weapon's far end sweeps through on the way down is what it
// hits; asked for by a press, the melee rules take it as a deliberate blow whatever the windup (QC
// VR_HandMotionAction). The windup eases into its top and waits there.
[[nodiscard]] glm::vec3 overheadSwing(
    int              h,
    const glm::vec3& root,
    const glm::vec3& rest,
    const glm::vec3& eye,
    const glm::vec3& at,
    const glm::vec3& fwd,
    const glm::vec3& right,
    const glm::vec3& up,
    glm::vec3&       turn)
{
    turn = glm::vec3{0.f};
    // (A bot's: its main hand's swing on the server's clock, poseBot. The same swing.)
    const bool   botSwing = bot != nullptr && h == HAND_MAIN;
    const double t        = botSwing ? bot->now - bot->swingAt : vr_gametime - fs().punchAt[h];
    // (V's empty-handed overhand blow: the same path by its own numbers, vr_flat_overhand_*.)
    const SwingSet&  set = swingSet(h);
    const SwingTimes w   = swingTimes(set, botSwing ? bot->windup : 0.f);
    const float      len = botSwing ? w.wind + w.top + w.strike + w.dwell + w.back : punchLen(h);
    if ((!botSwing && (bot != nullptr || !fs().punchOverhead[h])) || t < 0.0 || t > len)
    {
        return rest;
    }
    const float span    = za::max(4.f, armSpan());
    const float side    = h == HAND_OFF ? -1.f : 1.f;
    const auto  inReach = [&root](const glm::vec3& p, float most)
    {
        const glm::vec3 d   = p - root;
        const float     len = glm::length(d);
        return len > most && len > 0.001f ? root + d * (most / len) : p;
    };
    const auto offset = [](const Tunable& t) { return za::clamp(t.value, -24.f, 24.f); };
    const auto angle  = [](const Tunable& t, float most) { return za::clamp(t.value, -most, most); };
    // (Both fists at once, vr_flat_overhand_both: each its own side's mirror, moved by vr_flat_overhand_2h_raise_out
    // and _end_out so they rise together and land side by side, not in one another.)
    const bool  twoFist  = !botSwing && fs().punchTwoFist[h];
    const float raiseOut = offset(set.raiseOut) +
                           (twoFist ? za::clamp(vr_flat_overhand_2h_raise_out.value, -12.f, 12.f) : 0.f);
    const float endOut = offset(set.endOut) + (twoFist ? za::clamp(vr_flat_overhand_2h_end_out.value, -12.f, 12.f) : 0.f);
    // (ropes3) Hanging on a rope, at that rope: a side chop across it (ropeSwingAim), its own top and end.
    const bool chop = !botSwing && fs().ropeChop[h];
    // (bayonet4: leaning on past the arm's reach to what the crosshair is on, only as far as the aim point itself went
    // past it: meleeAimPoint's lean, swingLunge; a nearer blow ends within the arm as before. bayonet5: the whole swing
    // goes with the lean, its top and its arc round a shoulder moved that far towards it, eased in over the wind-up,
    // so the blade comes down onto him as a swing within reach does; only its end stretched out, the blade came down
    // short of his body 16 units past his box, and struck nothing.)
    const float lean   = chop ? 0.f : za::clamp(glm::length(at - root) - span, 0.f, swingLunge(h));
    glm::vec3   toward = at - root;
    toward -= up * glm::dot(toward, up);
    const glm::vec3 shift = glm::length(toward) > 0.001f ? toward * (lean / glm::length(toward)) : glm::vec3{0.f};
    const glm::vec3 pivot = root + shift;
    const glm::vec3 top   = shift + inReach(chop ? fs().ropeTop[h]
                                                 : eye + up * offset(set.raiseUp) + fwd * offset(set.raiseFwd) +
                                                       right * (side * raiseOut),
                                            span * 0.98f);
    const glm::vec3 toAim = chop ? fs().ropeEnd[h] - root
                                 : at - up * offset(set.endDown) + fwd * offset(set.endFwd) + right * (side * endOut) - pivot;
    const float     aimLen = glm::length(toAim);
    const glm::vec3 end    = pivot + (aimLen > 0.001f ? toAim / aimLen : fwd) * za::min(span, aimLen);
    const glm::vec3 upTurn{za::clamp(set.raisePitch.value, 0.f, 150.f), angle(set.raiseYaw, 90.f), angle(set.raiseRoll, 90.f)};
    // The strike turns the wrist to vr_flat_swing_end_pitch, whatever the hand holds: that is the blow. A melee
    // weapon's haft stands up the hand, not along the aim as a gun's barrel does, so at that angle its head is still
    // over the hand (seen 2026-11-10); it follows through to vr_flat_swing_end_pitch_melee over the hold after the
    // strike, turned on by _end_yaw_melee and rolled by _end_roll_melee. (Turned that far within the strike itself, the
    // axe missed a knight 24 ahead at every angle past 50: the blow is the strike's, the follow-through only a look.)
    const float     downPitch = za::clamp(set.endPitch.value, -30.f, 90.f);
    const glm::vec3 downTurn{-downPitch, angle(set.endYaw, 90.f), angle(set.endRoll, 90.f)};
    const glm::vec3 followTurn = meleeIn(h) && !fs().punchRevGrip[h]
                                     ? glm::vec3{-za::max(downPitch,
                                                          za::clamp(vr_flat_swing_end_pitch_melee.value, -30.f, 150.f)),
                                                 downTurn.y + angle(vr_flat_swing_end_yaw_melee, 90.f),
                                                 downTurn.z + angle(vr_flat_swing_end_roll_melee, 90.f)}
                                     : downTurn;
    double          k          = t;
    if (k < w.wind)
    {
        const float u = slide(k, 0.0, w.wind);
        turn          = upTurn * u;
        return rest + (top - rest) * u;
    }
    k -= w.wind;
    if (k < w.top)
    {
        turn = upTurn;
        return top;
    }
    k -= w.top;
    if (k < w.strike)
    {
        const float u = slide(k, 0.0, w.strike);
        turn          = upTurn + (downTurn - upTurn) * u;
        // Round the shoulder: the way out of it turned from the top's to the end's, its length eased between.
        // (bayonet5: round the shoulder as moved with the lean, `pivot`)
        const glm::vec3 a = top - pivot, b = end - pivot;
        const float     la = glm::length(a), lb = glm::length(b);
        const float ang = la > 0.001f && lb > 0.001f ? za::acos(za::clamp(glm::dot(a / la, b / lb), -1.f, 1.f)) : 0.f;
        if (ang < 1e-3f || ang > 3.f)
        {
            return top + (end - top) * u;
        }
        const glm::vec3 dir = (a / la * za::sin((1.f - u) * ang) + b / lb * za::sin(u * ang)) / za::sin(ang);
        return pivot + dir * (la + (lb - la) * u);
    }
    k -= w.strike;
    if (k < w.dwell)
    {
        turn = downTurn + (followTurn - downTurn) * slide(k, 0.0, w.dwell);
        return end;
    }
    k -= w.dwell;
    const float u = slide(k, 0.0, w.back);
    turn          = followTurn * (1.f - u);
    return end + (rest - end) * u;
}

// Hand angles `rot` turned by `turn` (degrees): up by its x about the hand's own right (negative: down), then out to
// the hand's own side by its y about its up (`side`: 1 the main hand, -1 the off hand: mirrored), then rolled by its z
// about its forward, the top out to its own side.
[[nodiscard]] glm::vec3 turnedHand(const glm::vec3& rot, const glm::vec3& turn, float side)
{
    if (turn == glm::vec3{0.f})
    {
        return rot;
    }
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    const float     p = glm::radians(turn.x), y = glm::radians(turn.y * side), z = glm::radians(turn.z * side);
    const glm::vec3 f1 = f * za::cos(p) + u * za::sin(p), u1 = u * za::cos(p) - f * za::sin(p);
    const glm::vec3 f2 = f1 * za::cos(y) + r * za::sin(y), r2 = r * za::cos(y) - f1 * za::sin(y);
    return hands::anglesFromVectors(f2, u1 * za::cos(z) + r2 * za::sin(z));
}

// Hand angles `a` turned towards `b` by `k` (0..1), the shortest way.
[[nodiscard]] glm::vec3 mixedAngles(const glm::vec3& a, const glm::vec3& b, float k)
{
    const auto quatOf = [](const glm::vec3& rot)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(rot, f, r, u);
        return glm::quat_cast(glm::mat3{f, glm::cross(u, f), u});
    };
    const glm::mat3 m = glm::mat3_cast(glm::slerp(quatOf(a), quatOf(b), za::clamp(k, 0.f, 1.f)));
    return hands::anglesFromVectors(m[0], m[2]);
}

// How far V's empty-handed overhand blow has its fist turned from the hand's rest to the aim's (0..1): in over the
// windup, held through the top, the strike and its hold, out over the way back.
[[nodiscard]] float overhandShare(int h)
{
    if (!fs().punchOverhand[h] || !punching(h))
    {
        return 0.f;
    }
    const SwingTimes w   = swingTimes(fistSwing);
    const double     t   = vr_gametime - fs().punchAt[h];
    const double     out = static_cast<double>(w.wind + w.top + w.strike + w.dwell);
    return t < w.wind ? slide(t, 0.0, w.wind) : t < out ? 1.f : 1.f - slide(t, out, w.back);
}

// The melee parry's guard (vr_flat_parry; his notes 2026-11-10): the right mouse button held with one melee weapon
// (where a gun's ironsight is) raises it almost level across the view in front of the chest and face, its edge forward,
// and releasing it brings it back to the hold. Asked for this frame by hand `h`: the button, held in the game, routed
// to the ironsight (one weapon held, nothing else on the button: flatplay::routeFire), the hand holding a melee weapon
// and not swinging it (a press of the fire button swings out of the guard, or bashes from it: vr_flat_bash, which keeps
// it), nor on a trip of its own (a reload, the hands' swap).
[[nodiscard]] bool parryAsked(int h)
{
    return (meleeIn(h) || poleParries(h)) && loneWeaponHand() == h && key_dest == key_game && client::offhandButton() &&
           routeFire(false, false).rmbAims && !punching(h) && (!shoving(h) || fs().shoveBash) && !flatreload::busy(h) &&
           !flatswap::busy();
}

[[nodiscard]] float revGuardShare(int h);

// One frame's step of the guard's share (fs().parry, linear): in over vr_flat_parry_in_time, out over _out_time (0: at once).
void stepParry(int h, float dt)
{
    const bool want = parryAsked(h);
    if (want && !fs().parryWant[h])
    {
        fs().parryAskedAt[h] = vr_gametime;
        fs().parries++;
    }
    fs().parryWant[h] = want;
    // (flatparry3: the reverse-grip guard's own times, a bigger turn from the raised flipped hold: his note 2026-11-26,
    // "too abrupt".)
    const bool     rev  = revGuardShare(h) >= 0.5f;
    const Tunable& in   = rev ? vr_flat_parry_rev_in_time : vr_flat_parry_in_time;
    const Tunable& out  = rev ? vr_flat_parry_rev_out_time : vr_flat_parry_out_time;
    const float    time = za::clamp((want ? in : out).value, 0.f, 2.f);
    const float    step = time > 0.f ? dt / time : 1.f;
    const float    was  = fs().parry[h];
    fs().parry[h]       = za::clamp(fs().parry[h] + (want ? step : -step), 0.f, 1.f);
    if (want && was < 1.f && fs().parry[h] >= 1.f)
    {
        fs().parryReachedAt[h] = vr_gametime;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatparry: %s hand in the guard, %.3f s after the button\n",
                       h == HAND_MAIN ? "main" : "off",
                       vr_gametime - fs().parryAskedAt[h]);
        }
    }
}

// The guard's blade grip (vr_flat_parry_blade; his notes 2026-11-23): asked for the weapon hand `h` in the guard (asked
// for: fs().parryWant) while it holds a weapon held as a sword with a Blade hotspot (twohand::swordBlade: the knights'
// swords, the crowbar...), the other hand holding nothing and not busy with a trip of its own (a punch, the shove, E's
// force grab, the quick grenade, the hands' swap: what lets go of a grip, twohand flatLetsGo). Not a bot's.
[[nodiscard]] bool bladeWanted(int h)
{
    const int other = 1 - h;
    float     at    = 0.f;
    // (flatgrip3: not a one-handed-only weapon's, oneHandOnly: the free hand stays free.)
    // (flatparry3: in the reverse-grip guard, a free hand already on the flipped weapon's handle keeps it, both hands
    // on the handle: letting go of the blade after it, nothing took the handle again in the flipped grip.)
    const bool keepsHandle = revGuardShare(h) >= 0.5f && twohand::helping(other) && !twohand::bladeGrip(h);
    return vr_flat_parry_blade.value != 0.f && bot == nullptr && fs().parryWant[h] && meleeIn(h) && !oneHandOnly(h) &&
           !keepsHandle && twohand::swordBlade(heldIn(h), at) && heldIn(other) < 0 && !holdsThing(other) &&
           !twohand::carrying(other) && !punching(other) && !shoving(other) && !flatfgrab::busy(other) &&
           !flatgrenade::busy(other) && !flatswap::busy();
}

// One frame's step of the blade grip's share (fs().blade, linear): in over vr_flat_parry_blade_in_time, out over _out_time.
void stepBlade(int h, float dt)
{
    const bool want   = bladeWanted(h);
    fs().bladeWant[h] = want;
    float at          = 0.f;
    if (!twohand::swordBlade(heldIn(h), at))
    {
        fs().blade[h] = 0.f;
        return;
    }
    const float time = za::clamp((want ? vr_flat_parry_blade_in_time : vr_flat_parry_blade_out_time).value, 0.f, 1.f);
    const float step = time > 0.f ? dt / time : 1.f;
    const float was  = fs().blade[h];
    fs().blade[h]    = za::clamp(was + (want ? step : -step), 0.f, 1.f);
    if (want && was < 1.f && fs().blade[h] >= 1.f)
    {
        fs().bladeTakes++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatblade: the %s hand on the blade, %.3f s after the guard was asked for\n",
                       h == HAND_MAIN ? "off" : "main",
                       vr_gametime - fs().parryAskedAt[h]);
        }
    }
}

[[nodiscard]] glm::vec3 blendAngles(const glm::vec3& a, const glm::vec3& b, float k);

// The guard over the hold just posed: the hand vr_flat_parry_fwd ahead of the eye, _up above it and _out at its own
// side (in the frame the hands are placed in; within the arm's reach of `root`, its shoulder), and the weapon's own
// line (its hand to its tip, as the view placed it: flatsight::muzzleInHand) laid level across the view towards the
// other side, its tip _yaw forward of straight across and _pitch up off level, the weapon rolled about that line by
// _roll -- whatever way the weapon stands in the hand (a sword's blade and an axe's haft stand up the hand; the super
// axe's leans forward): the hand first rolled a quarter turn inwards from the hold (the least turn that lays a haft
// standing up the hand across; a weapon not yet placed keeps that), then turned the least way that lays the line where
// it is asked. By the share, eased both ways. The parry itself is the game's, as a headset's guard held there (QC
// VR_Parry_Blocks, vr_dirparry.qc): the pose is all it reads, so a blow it meets is parried, stamina and all. The
// pose's motion is the view's (vr_handsource.hpp): it strikes nothing. The guard's numbers: the upright grip's
// (vr_flat_parry_*) and the flipped grip's (vr_flat_parry_rev_*, flatparry3), and the hand's first roll from the hold:
// a quarter turn in for the upright grip (its blade, up the hand, laid across towards the other side), out for the
// flipped one (its blade, out of the little finger's side, laid the same way: a hammer-fist guard).
struct GuardSet
{
    const Tunable &fwd, &up, &out, &pitch, &yaw, &roll;
    float          firstRoll;
};
const GuardSet guardUpright{vr_flat_parry_fwd,
                            vr_flat_parry_up,
                            vr_flat_parry_out,
                            vr_flat_parry_pitch,
                            vr_flat_parry_yaw,
                            vr_flat_parry_roll,
                            -90.f};
const GuardSet guardFlipped{vr_flat_parry_rev_fwd,
                            vr_flat_parry_rev_up,
                            vr_flat_parry_rev_out,
                            vr_flat_parry_rev_pitch,
                            vr_flat_parry_rev_yaw,
                            vr_flat_parry_rev_roll,
                            90.f};

[[nodiscard]] float revGripShare(int h);

// The flipped grip's share of the guard's pose (flatparry3): the drawn flip, with vr_flat_parry_rev on (off, the guard
// draws the grip upright: parryUnflips).
[[nodiscard]] float revGuardShare(int h)
{
    return vr_flat_parry_rev.value != 0.f ? revGripShare(h) : 0.f;
}

// One set's guard for hand `h`: the hand's place and its angles (from the hold `hold`).
void guardOf(const GuardSet&  g,
             int              h,
             const glm::vec3& hold,
             const glm::vec3& root,
             const glm::vec3& eye,
             const glm::vec3& fwd,
             const glm::vec3& right,
             const glm::vec3& up,
             float            yaw,
             glm::vec3&       at,
             glm::vec3&       guard)
{
    const float side     = h == HAND_OFF ? -1.f : 1.f;
    const auto  offset   = [](const Tunable& t) { return za::clamp(t.value, -40.f, 40.f); };
    at                   = eye + fwd * offset(g.fwd) + up * offset(g.up) + right * (side * offset(g.out));
    const glm::vec3 d    = at - root;
    const float     most = za::max(4.f, armSpan()) * 0.98f, len = glm::length(d);
    if (len > most)
    {
        at = root + d * (most / len);
    }

    // The line asked for: across, level (the view's yaw alone: a look up or down keeps it level), towards the other side.
    glm::vec3 levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, yaw, 0.f}, levelFwd, levelRight, levelUp);
    const float     y       = glm::radians(za::clamp(g.yaw.value, -89.f, 89.f));
    const float     p       = glm::radians(za::clamp(g.pitch.value, -89.f, 89.f));
    const glm::vec3 flatWay = -side * levelRight * za::cos(y) + levelFwd * za::sin(y);
    const glm::vec3 way     = flatWay * za::cos(p) + levelUp * za::sin(p);
    guard                   = turnedHand(hold, {0.f, 0.f, g.firstRoll}, side);
    // (A bot's weapon is not drawn here: a melee weapon's head stands up the hand, as a sword's blade and an axe's haft do.)
    glm::vec3 tip{0.f, 0.f, 1.f};
    if (bot != nullptr || flatsight::muzzleInHand(h, tip))
    {
        glm::vec3 f, r, u;
        hands::angleVectors(guard, f, r, u);
        const glm::vec3 now  = glm::normalize(f * tip.x + r * tip.y + u * tip.z);
        const float     c    = za::clamp(glm::dot(now, way), -1.f, 1.f);
        const glm::vec3 axis = glm::cross(now, way);
        const glm::quat lay  = glm::length(axis) > 1e-5f ? glm::angleAxis(za::acos(c), glm::normalize(axis))
                                                         : glm::quat{1.f, 0.f, 0.f, 0.f};
        const glm::quat roll = glm::angleAxis(glm::radians(za::clamp(g.roll.value, -180.f, 180.f)) * side, way);
        guard                = hands::anglesFromVectors(roll * (lay * f), roll * (lay * u));
    }
}

void parryPose(hands::State&    s,
               int              h,
               const glm::vec3& root,
               const glm::vec3& eye,
               const glm::vec3& fwd,
               const glm::vec3& right,
               const glm::vec3& up,
               float            yaw)
{
    // (a bot's guard, poseBot: its AI's share, its main hand's)
    const float share = geom::smooth01(bot != nullptr ? (h == HAND_MAIN ? bot->parry : 0.f) : fs().parry[h]);
    if (share <= 0.f)
    {
        return;
    }
    // (flatparry3: a flipped grip's guard by the drawn flip's share, the upright one's by the rest: a flip turning over
    // in the guard goes from one to the other as it turns.)
    const float rev = revGuardShare(h);
    glm::vec3   at{0.f}, guard{0.f};
    if (rev < 1.f)
    {
        guardOf(guardUpright, h, s.rot[h], root, eye, fwd, right, up, yaw, at, guard);
    }
    if (rev > 0.f)
    {
        glm::vec3 revAt, revGuard;
        guardOf(guardFlipped, h, s.rot[h], root, eye, fwd, right, up, yaw, revAt, revGuard);
        at    = rev >= 1.f ? revAt : glm::mix(at, revAt, rev);
        guard = rev >= 1.f ? revGuard : blendAngles(guard, revGuard, rev);
    }
    s.pos[h] += (at - s.pos[h]) * share;
    s.rot[h] = blendAngles(s.rot[h], guard, share);
}

// Both hands empty (flatfists, his words 2026-11-27: "When both hands are empty, LMB should alternate between left and right
// jabs, RMB should parry (use the crossed arms pose, provide cvars/tunables to tweak it)"): no weapon in either hand and
// nothing held in either (a prop, an item, a carried body, a stuck blade): the fists. A bot's hands are its AI's.
[[nodiscard]] bool fistsOnly()
{
    return bot == nullptr && heldIn(HAND_MAIN) < 0 && heldIn(HAND_OFF) < 0 && !holdsThing(HAND_MAIN) &&
           !holdsThing(HAND_OFF);
}

// The left button's jabs, thrown by each hand in turn (vr_flat_jab_alternate; 0: the left button the right hand's punch).
[[nodiscard]] bool fistsJab()
{
    return vr_flat_jab_alternate.value != 0.f && fistsOnly();
}

// The right button's crossed-arms guard (vr_flat_fist_guard; 0: the right button the left hand's punch, as before).
[[nodiscard]] bool fistsGuard()
{
    return vr_flat_fist_guard.value != 0.f && fistsOnly();
}

// The crossed-arms guard asked for this frame: the right button held in the game with both hands empty, neither hand on
// a trip of its own (a punch: a jab drops the guard and it comes back up after; the shove, E's grab, the quick grenade,
// the swap).
[[nodiscard]] bool fistGuardAsked()
{
    if (!fistsGuard() || key_dest != key_game || !client::offhandButton() || flatswap::busy())
    {
        return false;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (punching(h) || shoving(h) || flatfgrab::busy(h) || flatgrenade::busy(h))
        {
            return false;
        }
    }
    return true;
}

// One frame's step of the crossed-arms guard's share (fs.fistGuard, linear, both hands at once): in over
// vr_flat_fist_guard_in_time, out over _out_time (0: at once).
void stepFistGuard(float dt)
{
    const bool want = fistGuardAsked();
    if (want && !fs().fistGuardWant)
    {
        fs().fistGuardAskedAt = vr_gametime;
        fs().fistGuards++;
    }
    fs().fistGuardWant = want;
    const float time   = za::clamp((want ? vr_flat_fist_guard_in_time : vr_flat_fist_guard_out_time).value, 0.f, 1.f);
    const float step   = time > 0.f ? dt / time : 1.f;
    const float was    = fs().fistGuard;
    fs().fistGuard     = za::clamp(fs().fistGuard + (want ? step : -step), 0.f, 1.f);
    if (want && was < 1.f && fs().fistGuard >= 1.f && vr_flatplay_debug.value)
    {
        Con_Printf("flatfists: crossed-arms guard up, %.3f s after the button\n", vr_gametime - fs().fistGuardAskedAt);
    }
    if (!want && was > 0.f && fs().fistGuard <= 0.f && vr_flatplay_debug.value)
    {
        Con_Printf("flatfists: crossed-arms guard down\n");
    }
}

// The crossed-arms guard over the rest just posed, by its share (eased both ways): each fist vr_flat_fist_guard_fwd ahead of
// the eye, _up above it, _cross past the middle onto the other side (the forearms crossed in an X, the main fist
// vr_flat_fist_guard_stagger further ahead so they lie on one another, not in one another), level with the view's yaw (a look
// up or down keeps them before the chest and face), turned off the level look by _pitch (up), _yaw (in, across) and _roll.
// The parry is the game's: the move's guard bits for both hands (handsource::guarding) are QC's crossed arms in flat play
// (VR_Parry_FlatFists: what comes from the front, vr_flat_fist_guard_cone, its blow cut by _reduction, the push on you
// by _push); the pose is also the headset's crossed arms (VR_Parry_ArmsCrossed: the wrists together, ahead, crossed).
void fistGuardPose(hands::State& s, int h, const glm::vec3& root, const glm::vec3& eye, float yaw)
{
    const float share = geom::smooth01(fs().fistGuard);
    if (share <= 0.f)
    {
        return;
    }
    const float side    = h == HAND_OFF ? -1.f : 1.f;
    const auto  units   = [](const Tunable& t) { return za::clamp(t.value, -30.f, 30.f); };
    const auto  degrees = [](const Tunable& t) { return za::clamp(t.value, -90.f, 90.f); };
    glm::vec3   levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, yaw, 0.f}, levelFwd, levelRight, levelUp);
    const float     ahead = units(vr_flat_fist_guard_fwd) + (h == HAND_MAIN ? units(vr_flat_fist_guard_stagger) : 0.f);
    glm::vec3       at    = eye + levelFwd * ahead + levelUp * units(vr_flat_fist_guard_up) -
                            levelRight * (side * units(vr_flat_fist_guard_cross));
    const glm::vec3 d     = at - root;
    const float     most = za::max(4.f, armSpan()) * 0.98f, len = glm::length(d);
    if (len > most)
    {
        at = root + d * (most / len);
    }
    // (turnedHand: up by the pitch, out to its own side by the yaw (negative: in, across the body), rolled its top out.)
    const glm::vec3 guard = turnedHand({0.f, yaw, 0.f},
                                       {degrees(vr_flat_fist_guard_pitch),
                                        -degrees(vr_flat_fist_guard_yaw),
                                        degrees(vr_flat_fist_guard_roll)},
                                       side);
    s.pos[h] += (at - s.pos[h]) * share;
    s.rot[h] = blendAngles(s.rot[h], guard, share);
}

// The two-handed melee stance (vr_flat_melee_2h; his notes 2026-11-12: "tweak the position/rotation of melee weapons that
// support 2H usage with cvars so that they're always held 2H and the pose looks good"): asked for hand `h` while it holds
// the one weapon held, a melee weapon swung by a handle (swungMelee: not the chainsaw, whose front handle
// vr_flat_melee_two_hand takes) with a two-handed grip its Two-Handed mode allows, and the other hand holds nothing: no
// weapon (dual wielding), no prop, item or carried thing. The other hand's own trips (E's force grab, the shove, the quick
// grenade, a punch) keep the stance: the free hand lets go of the grip and takes it again as off a gun's
// (vr_flatsight.cpp gripWanted, vr_twohand.cpp flatLetsGo), the weapon kept where the stance holds it.
constexpr int swordKindMask = 3840; // QC QVR_WPNFLAG_SWORD_KIND: bits 8-11, on WID_SWORD only (vr_notectx.cpp swordKindNames)
constexpr int swordKindDagger = 12;

[[nodiscard]] bool isDagger(int h)
{
    const int flags = cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPONFLAGS : protocol::STAT_QVR_WEAPONFLAGS2];
    return heldWid(h) == WID_SWORD && (flags & swordKindMask) / 256 == swordKindDagger;
}

// Hand `h`'s flip as drawn (0..1: view::heldWeaponAxes's, turning over as the flip does); 0 for a bot's or none.
[[nodiscard]] float revGripShare(int h)
{
    glm::vec3 f, u;
    float     flip = 0.f;
    return bot == nullptr && heldIn(h) >= 0 && view::heldWeaponAxes(h, f, u, flip) ? za::clamp(flip, 0.f, 1.f) : 0.f;
}

[[nodiscard]] bool twoHandAsked(const hands::State& s, int h)
{
    const int other = 1 - h;
    // Pole weapons (spear, Crystal Lance) have their own spear pose and pole grip (vr_flatsight.cpp poleGrip);
    // one-handed-only weapons (oneHandOnly: the dagger, the axes) and overhead flipped-grip blades stay 1H.
    return vr_flat_melee_2h.value != 0.f && swungMelee(h) && !oneHandOnly(h) && !twohand::poleWeapon(heldIn(h)) &&
           revGripShare(h) < 0.5f && loneWeaponHand() == h && s.grip2HValid[h] && !s.grip2HPalm[h] &&
           !twohand::forbidden(h) && !holdsThing(other) && !twohand::carrying(other) &&
           !flatswim::freesHand(); // (swimming, the free hand swims: vr_flatswim.cpp)
}

// One frame's step of the stance's share (fs().twoH, linear): in and out over vr_flat_melee_2h_time (0: at once).
// Another weapon in the hand starts from the one-handed hold (its own take is its motion).
void stepTwoHand(const hands::State& s, int h, float dt)
{
    const bool want = twoHandAsked(s, h);
    if (want && !fs().twoHWant[h])
    {
        fs().twoHAskedAt[h] = vr_gametime;
    }
    fs().twoHWant[h] = want;
    if (!swungMelee(h))
    {
        fs().twoH[h] = 0.f;
        return;
    }
    const float time = za::clamp(vr_flat_melee_2h_time.value, 0.f, 2.f);
    const float step = time > 0.f ? dt / time : 1.f;
    const float was  = fs().twoH[h];
    fs().twoH[h]     = za::clamp(was + (want ? step : -step), 0.f, 1.f);
    if (want && was < 1.f && fs().twoH[h] >= 1.f)
    {
        fs().twoHReachedAt[h] = vr_gametime;
        fs().twoHTaken++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flat2h: %s hand in the two-handed stance, %.3f s after it was asked for\n",
                       h == HAND_MAIN ? "main" : "off",
                       vr_gametime - fs().twoHAskedAt[h]);
        }
    }
}

// Offsets (`fwdT` ahead, `upT` up, `outT` out at the hand's own side; units, in the frame the hands are placed in) and turns
// (`pitchT`, `yawT`, `rollT`: turnedHand's, mirrored for the off hand) over hand `h`'s pose, `share` of the way.
void offsetHand(hands::State&    s,
                int              h,
                const glm::vec3& fwd,
                const glm::vec3& right,
                const glm::vec3& up,
                float            share,
                const Tunable&   fwdT,
                const Tunable&   upT,
                const Tunable&   outT,
                const Tunable&   pitchT,
                const Tunable&   yawT,
                const Tunable&   rollT)
{
    if (share <= 0.f)
    {
        return;
    }
    const float side    = h == HAND_OFF ? -1.f : 1.f;
    const auto  units   = [](const Tunable& t) { return za::clamp(t.value, -20.f, 20.f); };
    const auto  degrees = [](const Tunable& t) { return za::clamp(t.value, -90.f, 90.f); };
    s.pos[h] += (fwd * units(fwdT) + right * (side * units(outT)) + up * units(upT)) * share;
    s.rot[h] = blendAngles(s.rot[h], turnedHand(s.rot[h], {degrees(pitchT), degrees(yawT), degrees(rollT)}, side), share);
}

// The stance over the one-handed hold just posed (vr_flat_melee_2h_fwd .. _roll), by its share: the swing and the guard
// go from it. The free hand is put on the weapon's grip by vr_flatsight.cpp (pinToGrip), wherever the stance takes it.
void twoHandPose(hands::State& s, int h, const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up)
{
    offsetHand(s,
               h,
               fwd,
               right,
               up,
               melee2HShare(h),
               vr_flat_melee_2h_fwd,
               vr_flat_melee_2h_up,
               vr_flat_melee_2h_out,
               vr_flat_melee_2h_pitch,
               vr_flat_melee_2h_yaw,
               vr_flat_melee_2h_roll);
}

// The spear pose (lancespear; his notes 2026-11-21: "it should be held like a spear"): a pole weapon in hand `h` (its
// own Other Hand Anywhere 3, the Crystal Lance), already aimed along the crosshair's way (its Shot Pitch is its pole's,
// so the pole points there), moved by vr_flat_pole_fwd/_up/_out (`fwd`, `right`, `up`: the frame the hands are placed
// in) and rolled about the pole by _roll (no other turn: the beam goes along the pole to the crosshair). The other hand
// goes on the pole (vr_view_weapon.cpp chooseGrip, vr_flat_pole_off_along; vr_view_hands.cpp, before drawHand:
// _off_pitch / _yaw / _roll). (polepose, his flat notes 2026-11-25: the spear pointed beside the crosshair, towards its
// hand, where the Lance pointed at it: the Lance has a sight line, so flatsight's aimAtPoint turned it onto the
// crosshair's point; the spear, a melee weapon, kept the hold's turn, along the crosshair's way from the hand's side.)
// Every pole weapon now: its tip's line (the shot's way from the tip, as the view placed it: flatsight::muzzleInHand)
// turned about the fist through what the crosshair is on, never nearer than vr_flat_pole_aim_near along the ray
// (vr_flat_pole_aim_point; a few passes, as aimAtPoint's: the turn moves the tip). The thrust goes along that line
// (thrustPose), so it stays on the point too.
[[nodiscard]] glm::vec3 turnedBy(const glm::mat3& turn, const glm::vec3& rot);

void poleAim(hands::State& s, int h, int slot, const glm::vec3& aim)
{
    glm::vec3 tip;
    if (bot != nullptr || vr_flat_pole_aim_point.value == 0.f || !flatsight::muzzleInHand(h, tip))
    {
        return;
    }
    glm::vec3 org, dir;
    crosshairRay(s, aim, org, dir);
    const float     nearest = za::clamp(vr_flat_pole_aim_near.value, 16.f, 512.f);
    const float     dist    = za::clamp(glm::dot(flatsight::crosshairHit(s, aim) - org, dir), nearest, 8192.f);
    const glm::vec3 point   = org + dir * dist;
    for (int i = 0; i < 4; i++)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(s.rot[h], f, r, u);
        const glm::vec3 at   = s.pos[h] + f * tip.x + r * tip.y + u * tip.z;
        const glm::vec3 shot = hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF));
        const glm::vec3 want = glm::normalize(point - at);
        const glm::vec3 axis = glm::cross(shot, want);
        if (glm::length(axis) < 1e-6f)
        {
            return;
        }
        const float c = za::clamp(glm::dot(shot, want), -1.f, 1.f);
        s.rot[h]      = turnedBy(glm::mat3_cast(glm::angleAxis(za::acos(c), glm::normalize(axis))), s.rot[h]);
    }
}

void polePose(hands::State& s, int h, const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up, const glm::vec3& aim)
{
    const int slot = heldIn(h);
    if (!twohand::poleWeapon(slot))
    {
        return;
    }
    const float side  = h == HAND_OFF ? -1.f : 1.f;
    const auto  units = [](const Tunable& t) { return za::clamp(t.value, -20.f, 20.f); };
    s.pos[h] += fwd * units(vr_flat_pole_fwd) + right * (side * units(vr_flat_pole_out)) + up * units(vr_flat_pole_up);
    const glm::vec3 pole = hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF));
    const glm::quat turn = glm::angleAxis(glm::radians(za::clamp(vr_flat_pole_roll.value, -90.f, 90.f)) * side, pole);
    glm::vec3       f, r, u;
    hands::angleVectors(s.rot[h], f, r, u);
    s.rot[h] = hands::anglesFromVectors(glm::normalize(turn * f), glm::normalize(turn * u));
    // (In a thrust, so it travels along the aimed line; held, flatsight's aim at the point is the last word, after the two
    // hands' grip moves the holding hand: aimed here too, the other hand rode up to 0.2 further off the pole walking and turning.)
    if (poleThrusts(h))
    {
        poleAim(s, h, slot, aim);
    }
}

// A turn of a pole weapon about the fist holding it (world): its tip up by `pitch` (degrees; about the level line across
// the pole `pole`), then in towards the middle by `yaw` (about the world's up; `side` -1 for the off hand: mirrored).
// The spear pose's drawn turn (vr_flat_pole_pitch / _yaw) and the thrust's (vr_flat_thrust_*_pitch / _yaw) both.
[[nodiscard]] glm::mat3 poleTurn(const glm::vec3& pole, float pitch, float yaw, float side)
{
    const glm::vec3 worldUp{0.f, 0.f, 1.f};
    const glm::vec3 across = glm::cross(pole, worldUp);
    if ((pitch == 0.f && yaw == 0.f) || glm::length(across) < 1e-3f)
    {
        return glm::mat3{1.f};
    }
    // (About cross(pole, up) a positive turn lifts the tip; about up a positive one turns it left: the main hand's in.)
    const glm::quat q = glm::angleAxis(glm::radians(yaw * side), worldUp) *
                        glm::angleAxis(glm::radians(pitch), glm::normalize(across));
    return glm::mat3_cast(q);
}

// `rot` turned by the world turn `turn`.
[[nodiscard]] glm::vec3 turnedBy(const glm::mat3& turn, const glm::vec3& rot)
{
    glm::vec3 f, r, u;
    hands::angleVectors(rot, f, r, u);
    return hands::anglesFromVectors(glm::normalize(turn * f), glm::normalize(turn * u));
}

// Whether V thrusts the weapon in slot `slot` (flatthrust, his decision 2026-11-24: "flatscreen V thrusts with any stabbing
// blade"): a pole weapon (the Crystal Lance, the spear: its fire button too), or a blade stuck in by its point (weapons.txt
// embed 1: the swords, the daggers), the same thrust with a one-handed variant of its pose (vr_flat_thrust_1h_*).
// A gun with a bayonet on it (vr_attach.hpp; the hand `h`'s, -1 none asked) thrusts as such a blade.
[[nodiscard]] bool thrustsWith(int slot, int h = -1)
{
    // (bayonet4, his flat note vrtesthall_2026-12-03_23-40-45: a loose blade carried in the fist, the bayonet taken off,
    // thrusts as the dagger does: bladePropLocal. It swung over a grunt beside him: "the melee hits just go through".)
    if (slot < 0)
    {
        glm::vec3 blade;
        return h >= 0 && vr_flat_thrust.value != 0.f && vr_flat_thrust_blades.value != 0.f && bladePropLocal(h, blade);
    }
    return vr_flat_thrust.value != 0.f &&
           (twohand::poleWeapon(slot) ||
            (vr_flat_thrust_blades.value != 0.f && (static_cast<int>(weapons::value(slot, weapons::Key::Embed)) == 1 ||
                                                    (h >= 0 && attach::strikes(view::ownGunLook(h).attach)))));
}

// Where a spear thrust (vr_flat_thrust) is at its clock: drawn back along the pole (a one-handed blade: along the blade)
// and turned (windup), held, thrust out along it (the strike: the blow), held, and back to the pose it started from.
struct ThrustPart
{
    float along, up, pitch, yaw; // units along the pole (negative back), units up, degrees (poleTurn's)
    float out{0.f}, roll{0.f};   // a one-handed blade's: units out to its own side, degrees rolled about the blade
};

[[nodiscard]] ThrustPart thrustAt(double t, bool pole, bool rev = false)
{
    const auto       units   = [](const Tunable& c) { return za::clamp(c.value, -30.f, 40.f); };
    const auto       degrees = [](const Tunable& c) { return za::clamp(c.value, -60.f, 60.f); };
    const ThrustPart rest{0.f, 0.f, 0.f, 0.f};
    // (A one-handed blade's own reach, draw back, turn and times: its fist goes out, not a pole sliding through the
    // other hand; flatmelee4: all its own, vr_flat_thrust_1h_*. Flipped-grip thrusts use vr_flat_revgrip_thrust_* to
    // drive forward and down out of the raised overhead pose.)
    const ThrustPart wound = rev    ? ThrustPart{-units(vr_flat_revgrip_thrust_wind_back),
                                                 units(vr_flat_revgrip_thrust_wind_up),
                                                 degrees(vr_flat_revgrip_thrust_wind_pitch),
                                                 0.f}
                             : pole ? ThrustPart{-units(vr_flat_thrust_wind_back),
                                                 units(vr_flat_thrust_wind_up),
                                                 degrees(vr_flat_thrust_wind_pitch),
                                                 degrees(vr_flat_thrust_wind_yaw)}
                                    : ThrustPart{-units(vr_flat_thrust_1h_wind_back),
                                                 units(vr_flat_thrust_1h_wind_up),
                                                 degrees(vr_flat_thrust_1h_wind_pitch),
                                                 degrees(vr_flat_thrust_1h_wind_yaw),
                                                 units(vr_flat_thrust_1h_wind_out),
                                                 za::clamp(vr_flat_thrust_1h_wind_roll.value, -90.f, 90.f)};
    const ThrustPart out   = rev    ? ThrustPart{units(vr_flat_revgrip_thrust_reach),
                                                 units(vr_flat_revgrip_thrust_up),
                                                 degrees(vr_flat_revgrip_thrust_pitch),
                                                 0.f}
                             : pole ? ThrustPart{units(vr_flat_thrust_reach),
                                                 units(vr_flat_thrust_up),
                                                 degrees(vr_flat_thrust_pitch),
                                                 degrees(vr_flat_thrust_yaw)}
                                    : ThrustPart{units(vr_flat_thrust_1h_reach),
                                                 units(vr_flat_thrust_1h_up),
                                                 degrees(vr_flat_thrust_1h_pitch),
                                                 degrees(vr_flat_thrust_1h_yaw)};
    const auto       mix   = [](const ThrustPart& a, const ThrustPart& b, float u)
    {
        return ThrustPart{a.along + (b.along - a.along) * u,
                          a.up + (b.up - a.up) * u,
                          a.pitch + (b.pitch - a.pitch) * u,
                          a.yaw + (b.yaw - a.yaw) * u,
                          a.out + (b.out - a.out) * u,
                          a.roll + (b.roll - a.roll) * u};
    };
    const ThrustTimes w = thrustTimes(pole);
    double            k = t;
    if (k < w.wind)
    {
        return mix(rest, wound, slide(k, 0.0, w.wind));
    }
    k -= w.wind;
    if (k < w.hold)
    {
        return wound;
    }
    k -= w.hold;
    if (k < w.strike)
    {
        return mix(wound, out, slide(k, 0.0, w.strike));
    }
    k -= w.strike;
    if (k < w.dwell)
    {
        return out;
    }
    k -= w.dwell;
    return mix(out, rest, slide(k, 0.0, w.back));
}

// Whether `h`'s thrust is in its strike or the hold after it: the blow (the windup and the way back strike nothing).
[[nodiscard]] bool thrustStrikes(int h)
{
    const ThrustTimes w = thrustTimesOf(h);
    const double      t = vr_gametime - fs().punchAt[h];
    return fs().punchThrust[h] && t >= w.wind + w.hold && t <= w.wind + w.hold + w.strike + w.dwell;
}

// How far a one-handed blade's thrust has turned it onto the crosshair (0..1): in over the windup, held through the
// strike and its hold, out over the way back. 0 for a pole weapon (its spear pose already points it there) or no
// thrust. (thrustShare: the same for any thrust, a pole weapon's too: a flipped one's stab down, flatmelee4.)
[[nodiscard]] float thrustShare(int h)
{
    if (!fs().punchThrust[h] || !punching(h))
    {
        return 0.f;
    }
    const ThrustTimes w   = thrustTimesOf(h);
    const double      t   = vr_gametime - fs().punchAt[h];
    const double      out = static_cast<double>(w.wind + w.hold + w.strike + w.dwell);
    return t < w.wind ? slide(t, 0.0, w.wind) : t < out ? 1.f : 1.f - slide(t, out, w.back);
}

[[nodiscard]] float thrustAimShare(int h)
{
    return twohand::poleWeapon(heldIn(h)) ? 0.f : thrustShare(h);
}

// thrustpose (his flat note 2026-12-04, "the current path that the hand takes is a bit too centered"): how far a
// one-handed thrust's path offsets (vr_flat_thrust_1h_path_*) are in at its clock `t` (0..1): the way from the rest to
// the strike's end runs 0 .. 1/2 over the windup, 1/2 held, 1/2 .. 1 over the strike, 1 held, back to 0 over the way
// back; the bow is sin(pi * that): 0 at the rest and at the strike's end (the target stays), most at the windup's hold.
[[nodiscard]] float thrustPathBow(int h, double t)
{
    const ThrustTimes w = thrustTimesOf(h);
    double            k = t;
    float             q = 1.f;
    if (k < w.wind)
    {
        q = 0.5f * slide(k, 0.0, w.wind);
    }
    else if ((k -= w.wind) < w.hold)
    {
        q = 0.5f;
    }
    else if ((k -= w.hold) < w.strike)
    {
        q = 0.5f + 0.5f * slide(k, 0.0, w.strike);
    }
    else if ((k -= w.strike) >= w.dwell)
    {
        q = 1.f - slide(k - w.dwell, 0.0, w.back);
    }
    return za::sin(glm::pi<float>() * za::clamp(q, 0.f, 1.f));
}

// thrustpose2 (his words 2026-12-04: "Add another set of cvars specifically for the loose bayonet"): the path and elbow
// tunables for hand `h`'s one-handed thrust: the loose bayonet carried in the fist alone (no weapon slot: thrustsWith's
// bladePropLocal) has its own vr_flat_thrust_loose_* set; every other one-handed thrust uses vr_flat_thrust_1h_*. By
// what the thrust began with (fs().punchLoose), not the hand now: a dagger or bayonet gun whose stab sticks is held as
// a carried blade, with no slot, for a few frames, and keeps its own set.
struct ThrustPathSet
{
    const Tunable& out;
    const Tunable& up;
    const Tunable& pitch;
    const Tunable& yaw;
    const Tunable& elbow;
};

[[nodiscard]] ThrustPathSet thrustPathSet(int h)
{
    if (fs().punchLoose[h])
    {
        return {vr_flat_thrust_loose_path_out,
                vr_flat_thrust_loose_path_up,
                vr_flat_thrust_loose_path_pitch,
                vr_flat_thrust_loose_path_yaw,
                vr_flat_thrust_loose_elbow_out};
    }
    return {vr_flat_thrust_1h_path_out,
            vr_flat_thrust_1h_path_up,
            vr_flat_thrust_1h_path_pitch,
            vr_flat_thrust_1h_path_yaw,
            vr_flat_thrust_1h_elbow_out};
}

// A weapon held with its grip flipped (QVR_WPNFLAG_REVGRIP), by its family (flatmelee4, his words 2026-11-25): its hand's
// place (the view's ahead / up / out), its turn about the fist (on the game hand for blades so swings/thrusts/throws match,
// drawn only for pole weapons so the Lance's beam keeps to the crosshair) and its thrust's stab down, per family.
struct RevGripSet
{
    const Tunable &fwd, &up, &out, &pitch, &yaw, &roll, &down;
};
const RevGripSet revGripSword{vr_flat_revgrip_sword_fwd,
                              vr_flat_revgrip_sword_up,
                              vr_flat_revgrip_sword_out,
                              vr_flat_revgrip_sword_pitch,
                              vr_flat_revgrip_sword_yaw,
                              vr_flat_revgrip_sword_roll,
                              vr_flat_revgrip_sword_down};
const RevGripSet revGripDagger{vr_flat_revgrip_dagger_fwd,
                               vr_flat_revgrip_dagger_up,
                               vr_flat_revgrip_dagger_out,
                               vr_flat_revgrip_dagger_pitch,
                               vr_flat_revgrip_dagger_yaw,
                               vr_flat_revgrip_dagger_roll,
                               vr_flat_revgrip_dagger_down};
const RevGripSet revGripPole{vr_flat_revgrip_pole_fwd,
                             vr_flat_revgrip_pole_up,
                             vr_flat_revgrip_pole_out,
                             vr_flat_revgrip_pole_pitch,
                             vr_flat_revgrip_pole_yaw,
                             vr_flat_revgrip_pole_roll,
                             vr_flat_revgrip_pole_down};

// Hand `h`'s family's numbers: a pole weapon, the dagger (a WID_SWORD of kind 12), or any other blade (the swords).
[[nodiscard]] const RevGripSet& revGripSet(int h)
{
    if (twohand::poleWeapon(heldIn(h)))
    {
        return revGripPole;
    }
    return isDagger(h) ? revGripDagger : revGripSword;
}

// The flipped-grip turn matrix about the fist (pitch, yaw, roll) scaled by `k` (0..1) for hand `h` with axes (`f`, `u`).
[[nodiscard]] glm::mat3 revGripTurnMatrix(int h, const glm::vec3& f, const glm::vec3& u, float k)
{
    if (k <= 0.f)
    {
        return glm::mat3{1.f};
    }
    const RevGripSet& g      = revGripSet(h);
    const glm::vec3   across = glm::cross(f, u);
    if (glm::length(across) < 1e-3f)
    {
        return glm::mat3{1.f};
    }
    const float     side = h == HAND_OFF ? -1.f : 1.f;
    const auto      deg  = [k](const Tunable& c) { return glm::radians(za::clamp(c.value, -180.f, 180.f) * k); };
    const glm::quat q    = glm::angleAxis(deg(g.roll) * side, glm::normalize(f)) *
                           glm::angleAxis(deg(g.yaw) * side, glm::normalize(u)) *
                           glm::angleAxis(deg(g.pitch), glm::normalize(across));
    return glm::mat3_cast(q);
}

// A flipped grip's hand place (vr_flat_revgrip_<family>_fwd / _up / _out; the view's `fwd`, `right`, `up`) by the
// flip's share: held overhead. For melee weapons (dagger, sword, spear), its turn about the fist is applied to
// `s.rot[h]` here so swings, thrusts, melee hit lines (s.muzzle) and throws all match the posed orientation; pole guns
// (Crystal Lance: !meleeIn) keep the turn drawn-only at rest so its beam stays aimed at the crosshair. Applied before
// overheadSwing and thrustPose so both start from the raised flipped pose.
void revGripPose(hands::State& s, int h, const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up)
{
    // (flatparry3: the reverse-grip guard, posed before this, by the guard's share instead: parryPose's guardFlipped.)
    const float k = revGripShare(h) * (1.f - (revGuardShare(h) > 0.f ? parryShare(h) : 0.f));
    if (k <= 0.f)
    {
        return;
    }
    const RevGripSet& g     = revGripSet(h);
    const auto        units = [](const Tunable& c) { return za::clamp(c.value, -30.f, 30.f); };
    s.pos[h] += (fwd * units(g.fwd) + right * ((h == HAND_OFF ? -1.f : 1.f) * units(g.out)) + up * units(g.up)) * k;
    if (meleeIn(h) || !twohand::poleWeapon(heldIn(h)))
    {
        glm::vec3 f, r, u;
        hands::angleVectors(s.rot[h], f, r, u);
        s.rot[h] = turnedBy(revGripTurnMatrix(h, f, u, k), s.rot[h]);
    }
}

// The blade in hand `h` as drawn last, in the hand's frame (forward, left, up): the way from its model's origin (its
// grip) to its tip (the muzzle point: the stab's line, axestick's pointBlade). False: nothing drawn lately.
[[nodiscard]] bool bladeInHand(int h, glm::vec3& local)
{
    const view::DrawnWeapon& d = view::drawnWeapon(h);
    glm::vec3                muzzle{0.f}, butt{0.f}, second{0.f};
    int                      secondType = 0;
    if (!d.model || d.when < 0.0 || vr_gametime - d.when > 0.5 ||
        !view::weaponLocalGeometry(const_cast<qmodel_t*>(d.model), muzzle, butt, second, secondType))
    {
        return false;
    }
    muzzle.y            = d.mirrored ? -muzzle.y : muzzle.y;
    const glm::vec3 way = glm::vec3{d.inHand * glm::vec4{muzzle, 1.f}} - glm::vec3{d.inHand[3]};
    if (glm::length(way) < 1.f)
    {
        return false;
    }
    local = glm::normalize(way);
    return true;
}

// bayonet4: a loose blade (an attachment kind with its own point: the bayonet taken off, attach::KindInfo::throwPoint)
// carried in hand `h` alone, in its fist (propInFist): its blade's way, base to tip, in the hand's frame as last drawn
// (held::placeInHand), and its tip's place there (`tip`). False: no such blade in it.
bool bladePropLocal(int h, glm::vec3& local, glm::vec3* tip)
{
    glm::vec3 origin{0.f}, other{0.f};
    glm::mat3 axes{1.f};
    bool      both = false;
    const int ent  = h >= 0 && h < HAND_COUNT && propInFist(h) ? held::placeInHand(h, origin, axes, both, other) : 0;
    if (!ent || both || ent >= cl.num_entities || !cl_entities[ent].model)
    {
        return false;
    }
    const attach::KindInfo* k = attach::info(attach::kindOfModel(cl_entities[ent].model));
    if (!k || k->throwPoint <= 0.f || glm::length(k->tip - k->base) < 0.5f)
    {
        return false;
    }
    local = glm::normalize(axes * (k->tip - k->base));
    if (tip)
    {
        *tip = origin + axes * k->tip;
    }
    return true;
}

// The way the blade-to-target thrust solver (thrustPose: a one-handed blade, a flipped melee pole) turns hand `h`'s
// blade onto: from the hand at the crosshair's point (`aim`: the view's angles; never nearer than
// vr_flat_thrust_1h_near along its ray), a flipped grip's tilted vr_flat_revgrip_<family>_down under it.
[[nodiscard]] glm::vec3 thrustWant(const hands::State& s, int h, const glm::vec3& aim, bool rev)
{
    glm::vec3 org, dir;
    crosshairRay(s, aim, org, dir);
    const float     closest = za::clamp(vr_flat_thrust_1h_near.value, 8.f, 256.f);
    const float     dist    = za::clamp(glm::dot(flatsight::crosshairHit(s, aim) - org, dir), closest, 4096.f);
    const glm::vec3 want    = glm::normalize(org + dir * dist - s.pos[h]);
    return rev ? poleTurn(want, -za::clamp(revGripSet(h).down.value, 0.f, 80.f), 0.f, h == HAND_OFF ? -1.f : 1.f) * want
               : want;
}

// The shortest turn taking `blade` onto `want`, by the share `k` (straight back: over the top, about `up`'s side);
// false with none to make.
[[nodiscard]] bool bladeOnto(const glm::vec3& blade, const glm::vec3& want, const glm::vec3& up, float k, glm::quat& turn)
{
    glm::vec3   axis = glm::cross(blade, want);
    const float c    = za::clamp(glm::dot(blade, want), -1.f, 1.f);
    if (glm::length(axis) < 1e-4f)
    {
        axis = c > 0.f ? up : glm::cross(blade, up);
    }
    if (glm::length(axis) <= 1e-4f)
    {
        return false;
    }
    turn = glm::angleAxis(za::acos(c) * k, glm::normalize(axis));
    return true;
}

// The thrust's place of hand `h` at its part `p` along `way` from `from` (thrustPose's), within what the arm reaches
// from `root`.
[[nodiscard]] glm::vec3 thrustHandAt(
    const glm::vec3&  from,
    const glm::vec3&  way,
    const ThrustPart& p,
    int               h,
    const glm::vec3&  root,
    const glm::vec3&  right,
    const glm::vec3&  up,
    float             lunge = 0.f)
{
    glm::vec3   at   = from + way * (p.along + lunge) + up * p.up + right * ((h == HAND_OFF ? -1.f : 1.f) * p.out);
    const float most = za::max(4.f, armSpan()) * 0.98f + lunge;
    if (const glm::vec3 d = at - root; glm::length(d) > most && glm::length(from - root) < most)
    {
        at = root + d * (most / glm::length(d));
    }
    return at;
}

// bayonet4: how far a one-handed blade's or a loose blade's thrust (not a pole's, not a flipped grip's) of hand `h`
// leans on past its end `out` along `way` (its arm's reach) so its point goes vr_flat_melee_bite into what the crosshair
// is on: at most vr_flat_melee_lunge, and 0 for anything further than that (a thrust at nothing stays the arm's).
[[nodiscard]] float thrustLunge(
    const hands::State& s,
    int                 h,
    const glm::vec3&    way,
    const ThrustPart&   out,
    const glm::vec3&    root,
    const glm::vec3&    right,
    const glm::vec3&    up,
    const glm::vec3&    aim)
{
    const float most = za::clamp(vr_flat_melee_lunge.value, 0.f, 32.f);
    glm::vec3   tip{0.f}; // (the point off the hand, world)
    if (most <= 0.f || bot != nullptr)
    {
        return 0.f;
    }
    if (heldIn(h) >= 0)
    {
        glm::vec3 local{0.f}, f, r, u;
        if (!flatsight::muzzleInHand(h, local))
        {
            return 0.f;
        }
        hands::angleVectors(s.rot[h], f, r, u);
        tip = f * local.x + r * local.y + u * local.z;
    }
    else
    {
        glm::vec3 blade{0.f}, local{0.f};
        if (!bladePropLocal(h, blade, &local))
        {
            return 0.f;
        }
        tip = held::axesFromAngles(&s.rot[h][0], true) * local;
    }
    const glm::vec3 end      = thrustHandAt(s.pos[h], way, out, h, root, right, up);
    const float     tipAlong = za::max(0.f, glm::dot(tip, way));
    float           gap      = glm::dot(flatsight::crosshairHit(s, aim) - end, way) - tipAlong;
    if (gap > most)
    {
        // (bayonet6: the ray past a body's model, through its box: bodyAlong; the dummy's back 8 units off)
        glm::vec3 org, dir;
        crosshairRay(s, aim, org, dir);
        const float body = bodyAlong(org, dir, glm::dot(end - org, dir) + tipAlong + most);
        if (body >= 0.f)
        {
            gap = glm::dot(org + dir * body - end, way) - tipAlong;
        }
    }
    if (gap <= 0.f || gap > most)
    {
        return 0.f;
    }
    return za::min(gap + za::clamp(vr_flat_melee_bite.value, 0.f, 16.f), most);
}

// The spear thrust (vr_flat_thrust; his notes 2026-11-23: "a spear-like thrust with a windup"): V with a pole weapon
// (the Crystal Lance, the spear) in hand `h`, over the spear pose, along the pole (the crosshair's way); the other hand
// on the pole goes with it (its grip is on the pole, vr_view_weapon.cpp). The hand's motion is the game's to judge, as
// the swing's: the strike forward along the pole is a stab (QC VR_PoleMelee: the head's thrust). Held within what the
// arm reaches from `root` (the shoulder), as the swing is. A one-handed stabbing blade (flatthrust: a sword, a dagger;
// thrustsWith) does the same thrust from its own pose: over the windup its blade turns onto the crosshair's point
// (`aim`: the view's angles; not nearer than vr_flat_thrust_1h_near) and the fist comes vr_flat_thrust_1h_in in towards
// the middle, then out along the blade (vr_flat_thrust_1h_reach), the QC's stab by its point (VR_Embed_StabWhy) as a
// headset's. A flipped grip (the blade out of the fist's bottom) stabs down: the blade pointed
// vr_flat_revgrip_<sword|dagger>_down under the crosshair's line (the fist held raised by revGripPose); a flipped pole
// weapon's thrust turned vr_flat_revgrip_pole_down down by the thrust's share (flatmelee4).
void thrustPose(hands::State& s, int h, const glm::vec3& root, const glm::vec3& right, const glm::vec3& up, const glm::vec3& aim)
{
    const int    slot = heldIn(h);
    const double t    = vr_gametime - fs().punchAt[h];
    if (bot != nullptr || !fs().punchThrust[h] || !punching(h) || !thrustsWith(slot, h) || t < 0.0)
    {
        return;
    }
    const bool       pole = twohand::poleWeapon(slot);
    const bool       rev  = fs().punchRevGrip[h] || revGripShare(h) >= 0.5f;
    const ThrustPart p    = thrustAt(t, pole, rev);
    const float      side = h == HAND_OFF ? -1.f : 1.f;
    glm::vec3        way  = slot >= 0 ? hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF))
                                      : hands::forward(s.rot[h]); // (a loose blade in the fist: bladePropLocal below)
    // All 1H blades AND flipped melee pole weapons (the spear, whose flipped turn is on s.rot[h]) share one blade-to-target
    // thrust solver: align the actual drawn blade line (bladeInHand) onto the crosshair target, tilted by revGripSet::down.
    if (!pole || (rev && meleeIn(h)))
    {
        const float k = !pole ? thrustAimShare(h) : thrustShare(h);
        glm::vec3   local{1.f, 0.f, 0.f};
        if (slot >= 0)
        {
            (void)bladeInHand(h, local); // (none drawn yet: the hand's forward)
        }
        else
        {
            (void)bladePropLocal(h, local); // (a loose blade carried in the fist: bayonet4)
        }
        const glm::vec3 blade = held::axesFromAngles(&s.rot[h][0], true) * local;
        const glm::vec3 want  = thrustWant(s, h, aim, rev);
        if (!pole)
        {
            s.pos[h] -= right * (side * za::clamp(vr_flat_thrust_1h_in.value, -20.f, 20.f) * k);
        }
        glm::quat turn{1.f, 0.f, 0.f, 0.f};
        if (bladeOnto(blade, want, up, k, turn))
        {
            s.rot[h] = turnedBy(glm::mat3_cast(turn), s.rot[h]);
            way      = glm::normalize(turn * blade);
        }
        else
        {
            way = blade;
        }
    }
    else if (rev)
    {
        // (A flipped pole gun, e.g. Crystal Lance: apply its flipped turn during thrust while fading revGripDrawnTurn out.)
        glm::vec3 org, dir;
        crosshairRay(s, aim, org, dir);
        const float     closest  = za::clamp(vr_flat_thrust_1h_near.value, 8.f, 256.f);
        const float     dist     = za::clamp(glm::dot(flatsight::crosshairHit(s, aim) - org, dir), closest, 4096.f);
        const glm::vec3 toTarget = glm::normalize(org + dir * dist - s.pos[h]);
        const float     k        = thrustShare(h);
        const glm::vec3 aimed    = glm::normalize(glm::mix(way, toTarget, k));
        const glm::mat3 down     = poleTurn(aimed, -za::clamp(revGripSet(h).down.value, 0.f, 80.f) * k, 0.f, side);
        const glm::vec3 wantWay  = glm::normalize(down * aimed);
        const glm::vec3 axis     = glm::cross(way, wantWay);
        if (glm::length(axis) > 1e-4f)
        {
            const float c = za::clamp(glm::dot(way, wantWay), -1.f, 1.f);
            s.rot[h]      = turnedBy(glm::mat3_cast(glm::angleAxis(za::acos(c), glm::normalize(axis))), s.rot[h]);
        }
        way = wantWay;
    }
    // (bayonet4: a blade's thrust at what stands past its reach leans on into it, by the strike's share: thrustLunge)
    float      lunge = 0.f;
    ThrustPart at    = p; // (with a one-handed thrust's path offsets: thrustPathBow)
    if (!pole && !rev)
    {
        const ThrustTimes tw    = thrustTimesOf(h);
        const ThrustPart  wound = thrustAt(tw.wind, pole, rev);
        const ThrustPart  end   = thrustAt(tw.wind + tw.hold + tw.strike, pole, rev);
        const float       span  = end.along - wound.along;
        const float       share = span > 0.001f ? za::clamp((p.along - wound.along) / span, 0.f, 1.f) : 0.f;
        lunge                   = share > 0.f ? share * thrustLunge(s, h, way, end, root, right, up, aim) : 0.f;
        // (thrustpose: the path bowed out / up and the blade turned on the way, 0 at the strike's end: the target stays)
        if (const float bow = thrustPathBow(h, t); bow > 0.f)
        {
            const ThrustPathSet set = thrustPathSet(h); // (the loose bayonet's own, else the 1h set: thrustpose2)
            at.out += bow * za::clamp(set.out.value, -20.f, 20.f);
            at.up += bow * za::clamp(set.up.value, -20.f, 20.f);
            at.pitch += bow * za::clamp(set.pitch.value, -45.f, 45.f);
            at.yaw += bow * za::clamp(set.yaw.value, -45.f, 45.f);
        }
    }
    s.pos[h]             = thrustHandAt(s.pos[h], way, at, h, root, right, up, lunge);
    const glm::mat3 turn = poleTurn(way, at.pitch, at.yaw, side);
    s.rot[h]             = turnedBy(turn, s.rot[h]);
    fs().thrustWay[h]    = glm::normalize(turn * way);
    if (p.roll != 0.f)
    {
        // (A one-handed blade's windup roll, vr_flat_thrust_1h_wind_roll: about the blade, its top out to its own side.)
        s.rot[h] = turnedBy(glm::mat3_cast(glm::angleAxis(glm::radians(p.roll * side), glm::normalize(turn * way))),
                            s.rot[h]);
    }
}

// The spear pose's own drawn turn (vr_flat_pole_pitch / _yaw) of hand `h`'s drawn axes `handAxes` (drawnOffset): about
// the fist, drawn only, so the beam keeps to the crosshair (flatsight aims the game's hand at its point).
[[nodiscard]] glm::mat3 poleDrawnTurn(const hands::State& s, int h, const glm::mat3& handAxes)
{
    const int   slot    = heldIn(h);
    const float upright = 1.f - revGripShare(h);
    const float pitch   = za::clamp(vr_flat_pole_pitch.value, -60.f, 60.f) * upright;
    const float yaw     = za::clamp(vr_flat_pole_yaw.value, -60.f, 60.f) * upright;
    if (bot != nullptr || (pitch == 0.f && yaw == 0.f) || !twohand::poleWeapon(slot))
    {
        return glm::mat3{1.f};
    }
    glm::vec3 f, r, u;
    hands::angleVectors(s.rot[h], f, r, u);
    const glm::vec3 pole = hands::forward(weapons::shotAngles(s.rot[h], slot, h == HAND_OFF));
    const glm::vec3 local{glm::dot(pole, f), glm::dot(pole, r), glm::dot(pole, u)}; // (the pole in the hand's own frame)
    return poleTurn(handAxes * local, pitch, yaw, h == HAND_OFF ? -1.f : 1.f);
}

// A flipped grip's own drawn turn of hand `h`'s drawn axes `handAxes` (flipgrip, his words 2026-11-24): the weapon held
// reversed (QVR_WPNFLAG_REVGRIP: B, the wheel's or the holster menu's FLIP GRIP) points back and down out of a flat
// hand, off the screen; the fist turned about its own side by vr_flat_revgrip_sword_pitch / _dagger_pitch (a blade: its
// point forward and down, held for a stab) or vr_flat_revgrip_pole_pitch (a pole weapon: the Crystal Lance's head
// forward and down), by the flip's drawn share (view::heldWeaponAxes: it turns over as the flip does). Drawn only: the
// beam keeps to the crosshair.
[[nodiscard]] glm::mat3 revGripDrawnTurn(int h, const glm::mat3& handAxes)
{
    // Melee weapons (dagger, sword, spear) apply their flipped turn directly to s.rot[h] in revGripPose so melee hit
    // lines and throws match the drawn weapon; pole guns (Crystal Lance: !meleeIn) keep it drawn-only here so the beam
    // stays on the crosshair.
    const float k = revGripShare(h);
    if (bot != nullptr || k <= 0.f || meleeIn(h) || !twohand::poleWeapon(heldIn(h)))
    {
        return glm::mat3{1.f};
    }
    const float ts = thrustShare(h);
    if (ts <= 0.f)
    {
        return revGripTurnMatrix(h, handAxes[0], handAxes[2], k);
    }
    const RevGripSet& g      = revGripSet(h);
    const glm::vec3   across = glm::cross(handAxes[0], handAxes[2]);
    if (glm::length(across) < 1e-3f)
    {
        return glm::mat3{1.f};
    }
    const float     side      = h == HAND_OFF ? -1.f : 1.f;
    const float     restPitch = za::clamp(g.pitch.value, -180.f, 180.f);
    const float     pitch     = (restPitch + (180.f - restPitch) * ts) * k;
    const float     yaw       = za::clamp(g.yaw.value, -180.f, 180.f) * (1.f - ts) * k;
    const float     roll      = za::clamp(g.roll.value, -180.f, 180.f) * (1.f - ts) * k;
    const glm::quat q         = glm::angleAxis(glm::radians(roll) * side, glm::normalize(handAxes[0])) *
                                glm::angleAxis(glm::radians(yaw) * side, glm::normalize(handAxes[2])) *
                                glm::angleAxis(glm::radians(pitch), glm::normalize(across));
    return glm::mat3_cast(q);
}

// The parry's guard held in two hands (vr_flat_melee_2h_parry_*): over the guard's pose, by both shares (only in the stance).
void twoHandParryPose(hands::State& s, int h, const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up)
{
    offsetHand(s,
               h,
               fwd,
               right,
               up,
               melee2HShare(h) * parryShare(h),
               vr_flat_melee_2h_parry_fwd,
               vr_flat_melee_2h_parry_up,
               vr_flat_melee_2h_parry_out,
               vr_flat_melee_2h_parry_pitch,
               vr_flat_melee_2h_parry_yaw,
               vr_flat_melee_2h_parry_roll);
}

// The probe (vr_flat_melee_2h_report): each drawn hand's move and turn a frame, off the head, the largest since the
// last report. A jump in a transition (into or out of the stance, a let-go and a take of the grip) shows here.
void probeTwoHand()
{
    auto&               p  = fs().twoHProbe;
    const hands::State& hs = hands::current();
    glm::vec3           pos[2], rot[2];
    if (!view::drawnHandPose(HAND_MAIN, pos[HAND_MAIN], rot[HAND_MAIN]) ||
        !view::drawnHandPose(HAND_OFF, pos[HAND_OFF], rot[HAND_OFF]))
    {
        p.known = false;
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const glm::vec3 rel = pos[h] - hs.head;
        if (p.known)
        {
            glm::vec3 f0, r0, u0, f1, r1, u1;
            hands::angleVectors(p.rot[h], f0, r0, u0);
            hands::angleVectors(rot[h], f1, r1, u1);
            const auto apart = [](const glm::vec3& a, const glm::vec3& b)
            { return glm::degrees(za::acos(za::clamp(glm::dot(a, b), -1.f, 1.f))); };
            const float turn = za::max(apart(f0, f1), apart(u0, u1));
            p.step[h]        = za::max(p.step[h], glm::distance(rel, p.rel[h]));
            p.turn[h]        = za::max(p.turn[h], turn);
        }
        p.rel[h] = rel;
        p.rot[h] = rot[h];
    }
    p.known = true;
    p.frames++;
}

// The pole track (vr_flat_pole_track; lanceoffhand, flatlance_test.sh): a pole weapon held as a spear, its other hand
// against its pole, both as last drawn, each frame: how far the hand is off the pole's line (the weapon's hold to its
// tip) and how far along it from the fist; their least and most since the track began (`every`: a line a frame too).
struct PoleTrack
{
    bool  on{false};
    bool  every{false};
    int   frames{0};
    float offLo{1e9f}, offHi{-1e9f}, alongLo{1e9f}, alongHi{-1e9f};
    float placeLo{1e9f},
        placeHi{-1e9f};       // the along with the thrust's slide put back (thrustOffSlide): its place on the pole
    float gapHi{0.f};         // cm the other hand's wrist was past its arm's stretch (avatar::embedArmGapCm), at most
    float stretchHi{1.f};     // the other arm's stretch taken (avatar::armStretched), at most
    float slide[2]{0.f, 0.f}; // each hand's thrustOffSlide as this frame draws it (measured next frame)
    // (polepose, his flat notes 2026-11-25) the other hand's fingers closed round the pole (view::drawnGripCurl, 0..1),
    // least and most; and the pole's aim: the game's line (the hand along its shot way) and the drawn tip line (the hold to
    // the tip) off the point 200 units down the crosshair's ray, at most (units); the drawn line's nearest to the ray.
    float curlLo{1e9f}, curlHi{-1e9f};
    float aimHi{0.f}, tipHi{0.f}, rayHi{0.f};
    float pointAt{0.f}; // how far down the ray the crosshair point last was
};

// How far the line through `from` along unit `way` passes from the point `p`.
[[nodiscard]] float lineMiss(const glm::vec3& from, const glm::vec3& way, const glm::vec3& p)
{
    const glm::vec3 d = p - from;
    return glm::length(d - way * glm::dot(d, way));
}

// How near the line through `a` along unit `u` comes to the line through `b` along unit `v`.
[[nodiscard]] float linesApart(const glm::vec3& a, const glm::vec3& u, const glm::vec3& b, const glm::vec3& v)
{
    const glm::vec3 n = glm::cross(u, v);
    return glm::length(n) > 1e-5f ? za::fabs(glm::dot(b - a, glm::normalize(n))) : lineMiss(a, u, b);
}
PoleTrack poleTrack; // seat-shared: a test's probe (vr_flat_pole_track, flatlance_test.sh)

void probePole()
{
    PoleTrack& p = poleTrack;
    if (!p.on)
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        view::WeaponMount m;
        glm::vec3         fist, fistRot, other, otherRot;
        if (!twohand::poleWeapon(heldIn(h)) || !view::weaponMount(h, m) || !view::drawnHandPose(h, fist, fistRot) ||
            !view::drawnHandPose(1 - h, other, otherRot) || glm::distance(m.muzzle, m.pos) < 1.f)
        {
            continue;
        }
        const glm::vec3 way     = glm::normalize(m.muzzle - m.pos);
        const float     otherAt = glm::dot(other - m.pos, way);
        const float     off     = glm::length(other - m.pos - way * otherAt);
        const float     along   = otherAt - glm::dot(fist - m.pos, way);
        // (Its place: the along with the thrust's slide put back, the slide it was drawn with, last frame's.)
        const float place = along + p.slide[h];
        p.frames++;
        p.offLo         = za::min(p.offLo, off);
        p.offHi         = za::max(p.offHi, off);
        p.alongLo       = za::min(p.alongLo, along);
        p.alongHi       = za::max(p.alongHi, along);
        p.placeLo       = za::min(p.placeLo, place);
        p.placeHi       = za::max(p.placeHi, place);
        const float gap = avatar::embedArmGapCm(1 - h); // (the other hand's wrist past its arm's stretch, last solved)
        p.gapHi         = za::max(p.gapHi, gap);
        const float stretch = avatar::armStretched(1 - h);
        p.stretchHi         = za::max(p.stretchHi, stretch);
        if (const float curl = view::drawnGripCurl(1 - h); curl >= 0.f)
        {
            p.curlLo = za::min(p.curlLo, curl);
            p.curlHi = za::max(p.curlHi, curl);
        }
        {
            const hands::State& hs = hands::current();
            glm::vec3           org, dir;
            crosshairRay(hs, geom::vec(cl.viewangles), org, dir);
            const glm::vec3 point = flatsight::crosshairHit(hs, geom::vec(cl.viewangles));
            p.pointAt             = glm::dot(point - org, dir);
            const glm::vec3 at200 = org + dir * 200.f;
            const glm::vec3 shot  = hands::forward(weapons::shotAngles(hs.rot[h], heldIn(h), h == HAND_OFF));
            // (the game's tip line: from the tip as placed in the hand, along the shot's way: poleAim's line, at the point)
            glm::vec3 tip{0.f}, f, r, u;
            hands::angleVectors(hs.rot[h], f, r, u);
            const glm::vec3 from = flatsight::muzzleInHand(h, tip) ? hs.pos[h] + f * tip.x + r * tip.y + u * tip.z
                                                                   : hs.pos[h];
            p.aimHi              = za::max(p.aimHi, lineMiss(from, shot, point));
            p.tipHi              = za::max(p.tipHi, lineMiss(m.muzzle, way, at200));
            p.rayHi              = za::max(p.rayHi, linesApart(m.muzzle, way, org, dir));
        }
        if (p.every)
        {
            Con_Printf("poletrack: %s f %d off %.2f along %.2f place %.2f slide %.1f pin %.2f arm x%.3f gap %.1f\n",
                       h == HAND_MAIN ? "main" : "off",
                       p.frames,
                       off,
                       along,
                       place,
                       p.slide[h],
                       flatsight::pinShare(1 - h),
                       stretch,
                       gap);
        }
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        p.slide[h] = thrustOffSlide(h); // (this frame's, drawn with it)
    }
}

// vr_flat_pole_track [1|2|0|report]: the pole track on (2: a line a frame too), off, or its range so far (and begun anew).
void poleTrack_f()
{
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "1";
    PoleTrack&  p = poleTrack;
    if (!q_strcasecmp(a, "report"))
    {
        const bool any = p.frames > 0;
        Con_Printf("poletrack: report %d frames, off %.2f .. %.2f, along %.2f .. %.2f, place %.2f .. %.2f, arm x%.3f, arm gap %.1f cm\n",
                   p.frames,
                   any ? p.offLo : 0.f,
                   any ? p.offHi : 0.f,
                   any ? p.alongLo : 0.f,
                   any ? p.alongHi : 0.f,
                   any ? p.placeLo : 0.f,
                   any ? p.placeHi : 0.f,
                   p.stretchHi,
                   p.gapHi);
        Con_Printf("poletrack: grip curl %.2f .. %.2f, aim miss at the point %.2f (%.0f away)\n",
                   p.curlHi >= 0.f ? p.curlLo : -1.f,
                   p.curlHi,
                   p.aimHi,
                   p.pointAt);
        Con_Printf("poletrack: drawn tip line miss at 200 %.2f, off the ray %.2f\n", p.tipHi, p.rayHi);
        const PoleTrack was = p;
        p                   = PoleTrack{};
        p.on                = was.on;
        p.every             = was.every;
        p.slide[0]          = was.slide[0];
        p.slide[1]          = was.slide[1];
        return;
    }
    p       = PoleTrack{};
    p.on    = Q_atoi(a) != 0;
    p.every = Q_atoi(a) >= 2;
    Con_Printf("poletrack: %s\n", p.on ? "on" : "off");
}

// vr_flat_crouchgun_test (-flatscreenmode, a weapon in the right hand): the held weapon's place crouched moves by
// vr_flat_crouch_gun_fwd (forward) and vr_flat_crouch_gun_up (up), as deep as the crouch: none at 0 or standing.
// Verdict "flatcrouchgun: N passed, M failed".
void crouchGunTest_f()
{
    testkit::Tally t;
    if (heldIn(HAND_MAIN) < 0 || !bodyPose())
    {
        t.check(false, "flatcrouchgun", heldIn(HAND_MAIN) < 0 ? "no weapon in the right hand" : "the body pose is off");
        t.verdict("flatcrouchgun");
        return;
    }
    const float was   = keyState().ratio;
    const float fwd0  = vr_flat_crouch_gun_fwd.value;
    const float up0   = vr_flat_crouch_gun_up.value;
    const auto  place = [](float ratio, float fwd, float up)
    {
        keyState().ratio = ratio;
        tunableSet(tunableIndex("vr_flat_crouch_gun_fwd"), va("%g", static_cast<double>(fwd)));
        tunableSet(tunableIndex("vr_flat_crouch_gun_up"), va("%g", static_cast<double>(up)));
        return targetOffset(HAND_MAIN, 1.f, false, 0.f);
    };
    const auto      near   = [](float a, float b) { return glm::abs(a - b) < 0.01f; };
    const glm::vec3 base   = place(1.f, 0.f, 0.f);
    const glm::vec3 deep   = place(1.f, 4.f, 3.f);
    const glm::vec3 half   = place(0.5f, 4.f, 3.f);
    const glm::vec3 half0  = place(0.5f, 0.f, 0.f);
    const glm::vec3 stand  = place(0.f, 4.f, 3.f);
    const glm::vec3 stand0 = place(0.f, 0.f, 0.f);
    t.check(near(deep.x - base.x, 4.f), "flatcrouchgun", "crouched forward by 4");
    t.check(near(deep.z - base.z, 3.f), "flatcrouchgun", "crouched up by 3");
    t.check(near(deep.y, base.y), "flatcrouchgun", "crouched out unchanged");
    t.check(near(half.x - half0.x, 2.f) && near(half.z - half0.z, 1.5f), "flatcrouchgun", "half a crouch: half the move");
    t.check(near(stand.x, stand0.x) && near(stand.z, stand0.z), "flatcrouchgun", "standing: no move");
    keyState().ratio = was;
    tunableSet(tunableIndex("vr_flat_crouch_gun_fwd"), va("%g", static_cast<double>(fwd0)));
    tunableSet(tunableIndex("vr_flat_crouch_gun_up"), va("%g", static_cast<double>(up0)));
    t.verdict("flatcrouchgun");
}

void twoHandReport_f()
{
    auto&     p = fs().twoHProbe;
    const int h = loneWeaponHand();
    Con_Printf(
        "flat2h: drawn hands, most a frame since the last report (%d frames): main %.2f units %.1f deg, off %.2f units "
        "%.1f deg; the main hand now %.2f %.2f %.2f off the head (x y z); stance share main %.2f off %.2f, asked %d %d; "
        "the free hand %s\n",
        p.frames,
        p.step[HAND_MAIN],
        p.turn[HAND_MAIN],
        p.step[HAND_OFF],
        p.turn[HAND_OFF],
        p.rel[HAND_MAIN].x,
        p.rel[HAND_MAIN].y,
        p.rel[HAND_MAIN].z,
        melee2HShare(HAND_MAIN),
        melee2HShare(HAND_OFF),
        fs().twoHWant[HAND_MAIN] ? 1 : 0,
        fs().twoHWant[HAND_OFF] ? 1 : 0,
        h >= 0 && twohand::helping(1 - h) ? "holds the grip" : "does not hold the grip");
    p.step[0] = p.step[1] = p.turn[0] = p.turn[1] = 0.f;
    p.frames                                      = 0;
}

// A shoving hand's angles: the palm to `toTarget`, the fingers up (vr_flat_shove_palm_up above level; vr_flat_shove_palm_turn
// about them, mirrored for the off hand: the hand at roll 0 has its palm in towards the middle, as on a grip).
[[nodiscard]] glm::vec3 palmAt(int h, const glm::vec3& toTarget, const glm::vec3& viewUp)
{
    const float     len     = glm::length(toTarget);
    const glm::vec3 f0      = len > 0.001f ? toTarget / len : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3       u0      = viewUp - f0 * glm::dot(viewUp, f0);
    u0                      = glm::length(u0) > 0.001f ? glm::normalize(u0) : glm::vec3{0.f, 0.f, 1.f};
    const float     a       = glm::radians(za::clamp(vr_flat_shove_palm_up.value, 0.f, 90.f));
    const glm::vec3 fingers = f0 * za::cos(a) + u0 * za::sin(a);
    const glm::vec3 back    = u0 * za::cos(a) - f0 * za::sin(a);
    const float     side    = h == HAND_OFF ? -1.f : 1.f;
    const float     turn    = -side * glm::radians(za::clamp(vr_flat_shove_palm_turn.value, -180.f, 180.f));
    return hands::anglesFromVectors(fingers, back * za::cos(turn) + glm::cross(fingers, back) * za::sin(turn));
}

[[nodiscard]] glm::quat quatOfAngles(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::quat_cast(glm::mat3{f, -r, u});
}

// Hand angles `a` turned `k` (0 .. 1) of the way to `b`, the short way round.
[[nodiscard]] glm::vec3 blendAngles(const glm::vec3& a, const glm::vec3& b, float k)
{
    if (k <= 0.f)
    {
        return a;
    }
    if (k >= 1.f)
    {
        return b;
    }
    const glm::mat3 m = glm::mat3_cast(glm::slerp(quatOfAngles(a), quatOfAngles(b), k));
    return hands::anglesFromVectors(m[0], m[2]);
}

// Whether `h`'s punch has reached its draw-back (or is not running).
[[nodiscard]] bool drawingBack(int h)
{
    return !punching(h) || vr_gametime - fs().punchAt[h] >= punchLen(h) - punchBackLen(h);
}

// What hand `h`'s punch is, started now (startPunch's; `vKey`: V's press, else its fire button or vr_flat_punch).
struct PunchKind
{
    bool overhead{false}; // a weapon's or a prop's overhead swing (vr_flat_swing), not the fist's straight throw
    bool overhand{false}; // V's empty-handed overhand blow (vr_flat_overhand; an overhead swing too)
    bool revGrip{false};  // begun held in a flipped grip (vr_flat_revgrip_*)
    bool thrust{false};   // a stabbing blade's or a pole weapon's thrust (vr_flat_thrust), not the swing
};

[[nodiscard]] PunchKind punchKindOf(int h, bool vKey)
{
    PunchKind k;
    // (A prop in the fist: the overhead swing as a weapon's, vr_flat_prop_melee; 0 the fist's punch.)
    k.overhead = heldIn(h) >= 0 || (propInFist(h) && vr_flat_prop_melee.value != 0.f);
    // (V with an empty hand: the overhand blow, the fist over the shoulder and down onto the crosshair, by the swing's path
    // with its own numbers, vr_flat_overhand_*; the fire button's straight punch unchanged. flatmelee4, his words 2026-11-25.)
    k.overhand = vKey && heldIn(h) < 0 && !propInFist(h) && vr_flat_overhand.value != 0.f;
    k.revGrip  = heldIn(h) >= 0 && revGripShare(h) >= 0.5f;
    // (A pole weapon, the Crystal Lance or the spear: the spear's thrust instead, vr_flat_thrust; V with a blade stuck in by
    // its point, a sword or a dagger, the same thrust: flatthrust, his decision 2026-11-24. Its fire button keeps the swing.)
    k.thrust   = thrustsWith(heldIn(h), h) && (vKey || twohand::poleWeapon(heldIn(h)));
    k.overhead = (k.overhead || k.overhand) && !k.thrust;
    return k;
}

// A weapon's overhead swing posed on hand `h` (overheadSwing, from where the hand is posed; poseHands' and the
// rehearsed blow's, noteStrikePath): its place round the shoulder `root` and its turn; V's empty-handed overhand turns
// the fist off `aimRot` (the aim's), eased in from the hanging hand's and back to it.
void swingPose(hands::State&    s,
               int              h,
               const glm::vec3& root,
               const glm::vec3& eye,
               const glm::vec3& at,
               const glm::vec3& fwd,
               const glm::vec3& right,
               const glm::vec3& up,
               const glm::vec3& aimRot)
{
    const float side = h == HAND_OFF ? -1.f : 1.f;
    glm::vec3   turn{0.f};
    s.pos[h] = overheadSwing(h, root, s.pos[h], eye, at, fwd, right, up, turn);
    // (ropes3: the side chop at the rope he hangs on, from the hand turned level whatever the look: ropeSwingAim)
    glm::vec3 from = s.rot[h];
    if (fs().ropeChop[h])
    {
        from.x = 0.f;
    }
    s.rot[h] = fs().punchOverhand[h] ? mixedAngles(s.rot[h], turnedHand(aimRot, turn, side), overhandShare(h))
                                     : turnedHand(from, turn, side);
}

// Hand `h`'s punch rehearsed as `kind` (noteStrikePath): its state set as that punch's, `at` puts its clock `t` seconds
// in; all of it back as it was when the rehearsal ends.
class PunchRehearsal
{
public:
    PunchRehearsal(int h, const PunchKind& kind) :
        h_{h},
        at_{fs().punchAt[h]},
        overhead_{fs().punchOverhead[h]},
        overhand_{fs().punchOverhand[h]},
        revGrip_{fs().punchRevGrip[h]},
        loose_{fs().punchLoose[h]},
        thrust_{fs().punchThrust[h]},
        twoFist_{fs().punchTwoFist[h]},
        thrustWay_{fs().thrustWay[h]}
    {
        fs().punchOverhead[h] = kind.overhead;
        fs().punchOverhand[h] = kind.overhand;
        fs().punchRevGrip[h]  = kind.revGrip;
        fs().punchLoose[h]    = heldIn(h) < 0;
        fs().punchThrust[h]   = kind.thrust;
        fs().punchTwoFist[h]  = kind.overhand && twoFist_; // (a weapon's swing is never the two fists')
    }
    ~PunchRehearsal()
    {
        fs().punchAt[h_]       = at_;
        fs().punchOverhead[h_] = overhead_;
        fs().punchOverhand[h_] = overhand_;
        fs().punchRevGrip[h_]  = revGrip_;
        fs().punchLoose[h_]    = loose_;
        fs().punchThrust[h_]   = thrust_;
        fs().punchTwoFist[h_]  = twoFist_;
        fs().thrustWay[h_]     = thrustWay_;
    }
    PunchRehearsal(const PunchRehearsal&)            = delete;
    PunchRehearsal& operator=(const PunchRehearsal&) = delete;
    void            at(double t) const
    {
        fs().punchAt[h_] = vr_gametime - t;
    }

private:
    int       h_;
    double    at_;
    bool      overhead_, overhand_, revGrip_, loose_, thrust_, twoFist_;
    glm::vec3 thrustWay_;
};

// Items 9 and 6 of his flat notes 2026-11-26 ("Dynamic crosshair seems to correctly point at the hit location for spears
// and lances only, but not for the sword, dagger, axe, etc. It should always point at the target hit location correctly
// for both grip types"): where hand `h`'s melee blow takes its weapon's tip, for flatxhair (what it meets on the way is
// where the blow lands). The running blow's (a V thrust too), else the one its attack button would start (punchKindOf:
// a melee weapon's swing, upright or flipped; a melee pole's thrust). Not worked out apart: the blow is rehearsed by the
// pose's own swing (swingPose) and thrust (thrustPose), on a copy of the hand as posed now (`s`, before them), at its
// strike's times, its clock and its kind set for it (PunchRehearsal); the tip as last placed in the hand (flatsight::
// muzzleInHand) rides on each. Before 2026-11-26 (flatxhair2) only the flipped spear's thrust had a path of its own (noteThrustPath's sums).
void noteStrikePath(const hands::State& s,
                    int                 h,
                    const glm::vec3&    root,
                    const glm::vec3&    eye,
                    const glm::vec3&    fwd,
                    const glm::vec3&    right,
                    const glm::vec3&    up,
                    const glm::vec3&    aim,
                    const glm::vec3&    aimRot)
{
    FlatState::StrikePath& sp = fs().strikePath[h];
    sp.valid                  = false;
    glm::vec3 tip{0.f}; // (the muzzle, the server's blade line's far end, off the hand as last placed: flatsight)
    if (bot != nullptr || heldIn(h) < 0 || !flatsight::muzzleInHand(h, tip))
    {
        return;
    }
    PunchKind kind{fs().punchOverhead[h], fs().punchOverhand[h], fs().punchRevGrip[h], fs().punchThrust[h]};
    if (!punching(h))
    {
        if (!swungMelee(h))
        {
            return; // (a gun's attack button shoots, a chainsaw's saws)
        }
        kind = punchKindOf(h, false);
    }
    if (!kind.overhead && !kind.thrust)
    {
        return; // (the fist's straight throw for a weapon, vr_flat_swing 0)
    }
    const PunchRehearsal rehearsal{h, kind};
    double               from = 0.0, len = 0.0;
    if (kind.thrust)
    {
        const ThrustTimes w = thrustTimesOf(h);
        from                = static_cast<double>(w.wind + w.hold);
        len                 = static_cast<double>(w.strike);
    }
    else
    {
        const SwingTimes w = swingTimes(swingSet(h));
        from               = static_cast<double>(w.wind + w.top);
        len                = static_cast<double>(w.strike);
    }
    const glm::vec3 at   = meleeAimPoint(s, aim, root, true, nullptr, swingLunge(h), swingTip(h), swingBite(h));
    hands::State    c    = s;
    const int       last = strikePathMost - 1;
    for (int i = 0; i <= last; i++)
    {
        rehearsal.at(from + len * static_cast<double>(i) / static_cast<double>(last));
        c.pos[h] = s.pos[h];
        c.rot[h] = s.rot[h];
        if (kind.thrust)
        {
            thrustPose(c, h, root, right, up, aim);
        }
        else
        {
            swingPose(c, h, root, eye, at, fwd, right, up, aimRot);
        }
        // (The free hand pinned on the weapon's grip pulls this hand in as far as the grip goes past its arm's reach,
        // flatsight's pinToGrip: a flipped spear thrust out to the end came 8 units short of where it was rehearsed.)
        c.pos[h] += flatsight::gripPull(c, h, thrustOffSlide(h));
        glm::vec3 f{0.f}, r{0.f}, u{0.f};
        hands::angleVectors(c.rot[h], f, r, u);
        sp.pts[i] = c.pos[h] + f * tip.x + r * tip.y + u * tip.z;
    }
    sp.count = last + 1;
    sp.valid = glm::distance(sp.pts[0], sp.pts[last]) > 0.5f;
}

// A hand's punch, from V, from its fire button, or from vr_flat_punch. Each hand has its own clock. One hand at a time
// (his notes 2026-11-10: no punching with both at once): the other punches only once this one draws back
// (vr_flat_punch_both 1: as before, a hand that started one this very frame keeps it, and the other joins in only when
// both hold a weapon a swing strikes with). With a weapon in the hand it is the overhead swing (vr_flat_swing); `vKey`
// (V's press): a stabbing blade's thrust (thrustsWith; a pole weapon thrusts from its fire button too).
void startPunch(int h, const char* from, bool vKey = false)
{
    if (punching(h))
    {
        return; // a press while it runs is not a new punch: restarted, the hand snaps back to the rest pose
    }
    if (axestick::handOnBlade(h))
    {
        // (A hand on a blade stuck in a body: its fire button pulls it, the game's (QC VR_Embed_FlatPull); no punch.)
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s punch (%s): on a stuck blade, pulls it\n", h == HAND_MAIN ? "main" : "off", from);
        }
        return;
    }
    if (vr_flat_punch_both.value != 0.f)
    {
        if (fs().punchFrame[1 - h] == host_framecount && !(punchesWith(HAND_OFF) && punchesWith(HAND_MAIN)))
        {
            return;
        }
    }
    else if (!drawingBack(1 - h))
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s punch (%s): the other hand's punch is still out\n", h == HAND_MAIN ? "main" : "off", from);
        }
        return;
    }
    fs().punchAt[h]       = vr_gametime;
    fs().punchFrame[h]    = host_framecount;
    const PunchKind kind  = punchKindOf(h, vKey);
    fs().punchOverhead[h] = kind.overhead;
    fs().punchOverhand[h] = kind.overhand;
    fs().punchRevGrip[h]  = kind.revGrip;
    fs().punchLoose[h]    = heldIn(h) < 0; // (thrustPathSet: the loose bayonet's own set)
    // (Both hands empty, vr_flat_overhand_both: both fists' two-handed overhead blow, the other hand's overhand started
    // on the same clock; one hit, the main fist's for both: the off fist's motion strikes nothing, handsource
    // twoFisted. flatmelee6, his words 2026-11-26.)
    const int  o         = 1 - h;
    const bool twoFist   = fs().punchOverhand[h] && vr_flat_overhand_both.value != 0.f && heldIn(o) < 0 &&
                           !propInFist(o) && !punching(o) && !shoving(o) && !flatgrenade::busy(o) &&
                           !flatfgrab::busy(o) && !axestick::handOnBlade(o);
    fs().punchTwoFist[h] = twoFist;
    if (twoFist)
    {
        fs().punchAt[o]       = fs().punchAt[h];
        fs().punchFrame[o]    = host_framecount;
        fs().punchOverhead[o] = fs().punchOverhand[o] = fs().punchTwoFist[o] = true;
        fs().punchRevGrip[o] = fs().punchThrust[o] = fs().punchLoose[o] = false;
        fs().punches[o]++;
    }
    else if (!punching(o))
    {
        fs().punchTwoFist[o] = false;
    }
    fs().punchThrust[h] = kind.thrust;
    if (fs().punchThrust[h])
    {
        fs().thrusts++;
    }
    // (When its strike begins and how heavy it is: the crosshair's bloom, flatxhair via lastStrike.)
    if (fs().punchThrust[h])
    {
        const ThrustTimes w   = thrustTimesOf(h);
        fs().punchStrikeIn[h] = w.wind + w.hold;
    }
    else if (fs().punchOverhead[h])
    {
        const SwingTimes w    = swingTimes(swingSet(h));
        fs().punchStrikeIn[h] = w.wind + w.top;
    }
    else
    {
        fs().punchStrikeIn[h] = punchWind;
    }
    // (-1: a weapon whose data gives no weight.)
    fs().punchMass[h] = heldIn(h) < 0 ? 0.f
                        : weapons::value(heldIn(h), weapons::Key::Mass) > 0.f
                            ? weapons::value(heldIn(h), weapons::Key::Mass)
                            : -1.f;
    fs().punches[h]++;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: %s punch (%s): %s%s\n",
                   h == HAND_MAIN ? "main" : "off",
                   from,
                   punchesWith(h) ? "melee" : "not a swinging weapon",
                   fs().punchThrust[h]     ? ", spear thrust"
                   : fs().punchTwoFist[h]  ? ", overhand blow, both fists"
                   : fs().punchOverhand[h] ? ", overhand blow"
                   : fs().punchOverhead[h] ? ", overhead swing"
                                           : "");
    }
}

// Whether `h` pushes in the shove (the one hand, or both).
[[nodiscard]] bool inShove(int h)
{
    return h == fs().shoveHand || fs().shoveBoth;
}

// The shove's parts (his notes 2026-11-10: a windup like the fist's, then a fast push; each part its own time): seconds
// of its windup (the hands drawn back, the palms turning to the target), its push out (it lands at its end), its hold
// out, and the hands' way back to where they were (vr_flat_shove_<wind|push|hold|recover>_time; until 2026-11-10 shares
// of vr_flat_shove_time 0.4, the same look), all played vr_flat_shove_anim_speed times faster.
struct ShoveTimes
{
    float wind, push, hold, back;
};

[[nodiscard]] ShoveTimes shoveTimes()
{
    if (fs().shoveBash)
    {
        // (The guard's bash: its own parts, vr_flat_bash_<wind|push|hold|recover>_time, times vr_flat_bash_anim_speed.)
        const float b = 1.f / za::clamp(vr_flat_bash_anim_speed.value, 0.25f, 4.f);
        return {za::clamp(vr_flat_bash_wind_time.value, 0.f, 1.f) * b,
                za::clamp(vr_flat_bash_push_time.value, 0.02f, 0.5f) * b,
                za::clamp(vr_flat_bash_hold_time.value, 0.f, 0.5f) * b,
                za::clamp(vr_flat_bash_recover_time.value, 0.05f, 1.f) * b};
    }
    const float k = 1.f / (za::clamp(vr_flat_shove_anim_speed.value, 0.25f, 4.f) * za::clamp(fs().shoveSpeed, 0.1f, 1.f));
    return {za::clamp(vr_flat_shove_wind_time.value, 0.f, 1.f) * k,
            za::clamp(vr_flat_shove_push_time.value, 0.02f, 0.5f) * k,
            za::clamp(vr_flat_shove_hold_time.value, 0.f, 0.5f) * k,
            za::clamp(vr_flat_shove_recover_time.value, 0.05f, 1.f) * k};
}

// The whole shove (seconds).
[[nodiscard]] float shoveTotal()
{
    const ShoveTimes w = shoveTimes();
    return w.wind + w.push + w.hold + w.back;
}

// Where `h` is in the shove: its windup (0 .. 1 .. 0), its push out (0 .. 1 .. 0), and its palm's turn (0 .. 1 .. 0).
struct ShovePhase
{
    float wind{0.f};
    float out{0.f};
    float palm{0.f};
};

[[nodiscard]] ShovePhase shovePhase(int h)
{
    const double t     = vr_gametime - fs().shoveAt;
    const float  total = shoveTotal();
    if (!inShove(h) || t < 0.0 || t > total)
    {
        return {};
    }
    const ShoveTimes w = shoveTimes();
    if (t < w.wind)
    {
        const float u = slide(t, 0.0, w.wind);
        return {u, 0.f, u};
    }
    if (t < w.wind + w.push)
    {
        const float u = slide(t, w.wind, w.push);
        return {1.f - u, u, 1.f};
    }
    if (t < w.wind + w.push + w.hold)
    {
        return {0.f, 1.f, 1.f};
    }
    const float u = 1.f - slide(t, w.wind + w.push + w.hold, w.back);
    return {0.f, u, u};
}

// Whether `h`'s physics body lets ragdolls and corpses through (vr_flat_shove_pass_bodies): while its hands go back
// after the shove, and shovePassGrace after (the body it pushed may still lie in the hand at rest). Coming back, the
// hands met the body they had just shoved and dragged it back with them (his notes 2026-11-10). Not before: out at full
// push they still push it on (measured: passing from the landing on, a grunt shoved from 16 units ended 5 units nearer).
constexpr float    shovePassGrace = 0.15f;
[[nodiscard]] bool shovePassesBodies(int h)
{
    const ShoveTimes w = shoveTimes();
    const double     t = vr_gametime - fs().shoveAt;
    return inShove(h) && fs().shoveSent && t >= w.wind + w.push + w.hold && t <= shoveTotal() + shovePassGrace;
}

[[nodiscard]] bool shovingNow(int h)
{
    const ShovePhase p = shovePhase(h);
    return p.wind > 0.f || p.out > 0.f || (inShove(h) && !fs().shoveSent);
}

// The shove's hand offset in the view's frame (forward, right, up): pushed out ahead and in towards the middle.
// `toTarget`: from where the hand rests to what the crosshair is on, in the same frame: the push goes there by
// vr_flat_shove_aim (his notes 2026-11-08). Both hands pushing: each at its own side of it, vr_flat_shove_both_apart
// apart. Then the hand's own nudge at full push (vr_flat_shove_<main|off>_fwd / _out / _up: forward, out at its own
// side, up; units), by how far out it is.
// The windup before it: drawn back and up (vr_flat_shove_wind_back, _up). The target is vr_flat_shove_aim_up over the
// crosshair's point (his notes 2026-11-10: a bit higher, like the fist's).
[[nodiscard]] glm::vec3 shoveOffset(int h, const glm::vec3& toTargetAsked)
{
    if (fs().shoveBash)
    {
        return glm::vec3{0.f}; // (the guard's bash pushes the guard itself: bashPose, over it)
    }
    const ShovePhase phase    = shovePhase(h);
    const glm::vec3  wound    = phase.wind * glm::vec3{-za::clamp(vr_flat_shove_wind_back.value, 0.f, 24.f),
                                                       0.f,
                                                       za::clamp(vr_flat_shove_wind_up.value, -12.f, 12.f)};
    const glm::vec3  toTarget = toTargetAsked + glm::vec3{0.f, 0.f, za::clamp(vr_flat_shove_aim_up.value, -24.f, 24.f)};
    const float      share    = phase.out;
    const float      out      = share * za::clamp(vr_flat_shove_anim_reach.value, 0.f, 96.f);
    const float      side     = h == HAND_OFF ? -1.f : 1.f;
    const glm::vec3  plain{out, -side * 0.35f * out, 0.15f * out};
    const bool       main     = h == HAND_MAIN;
    const glm::vec3  nudge    = share * glm::vec3{poseNum(main ? vr_flat_shove_main_fwd : vr_flat_shove_off_fwd),
                                                  side * poseNum(main ? vr_flat_shove_main_out : vr_flat_shove_off_out),
                                                  poseNum(main ? vr_flat_shove_main_up : vr_flat_shove_off_up)};
    const float      aimShare = za::clamp(vr_flat_shove_aim.value, 0.f, 1.f);
    const glm::vec3 aimAt = toTarget +
                            glm::vec3{0.f,
                                      fs().shoveBoth ? side * 0.5f * za::clamp(vr_flat_shove_both_apart.value, 0.f, 24.f) : 0.f,
                                      0.f};
    if (out <= 0.f || aimShare <= 0.f || glm::length(aimAt) < 1.f)
    {
        return plain + nudge + wound;
    }
    const glm::vec3 aimed = glm::normalize(aimAt) * za::min(glm::length(plain), glm::length(aimAt));
    return plain + (aimed - plain) * aimShare + nudge + wound;
}

// A shove (the shove key, vr_flat_shove_now): an open hand pushed out in front of him. The game's one-hand shove lands
// as the hand reaches out (QC VR_FlatShove, impulse 53 the off hand, 54 the main); the push itself is only drawn, and
// is synthesized motion (vr_handsource.hpp): the melee rules do not read it as a slap or a shove of their own. With an
// empty hand, the off hand's first; with none, the off hand (what it holds pushes with it); with both empty, both (56).
// A weapon in each hand: both, the weapons kept in them (vr_flat_shove_both_armed; his notes 2026-11-10: as the armed
// humanoids shove), and every shove both with vr_flat_shove_both_always. A free hand on a grip lets go of it for the
// shove (flatplay::shoving, as for a punch: vr_flatsight.cpp, vr_twohand.cpp).
void startShove(const char* from)
{
    if (vr_flat_shove.value == 0.f)
    {
        return;
    }
    if (const char* why = blowBlocked(false))
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: shove (%s): not while %s\n", from, why);
        }
        return;
    }
    if (vr_gametime < fs().shoveReady)
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: shove (%s): cooling down, %.2f s left\n", from, fs().shoveReady - vr_gametime);
        }
        return;
    }
    const int h    = heldIn(HAND_OFF) < 0 || heldIn(HAND_MAIN) >= 0 ? HAND_OFF : HAND_MAIN;
    fs().shoveBash = false;
    fs().shoveHand = h;
    // Both hands free: both push (his notes 2026-11-08), the headset's two-handed shove (vr_flat_shove_both 0: the one).
    const bool bothFree  = heldIn(HAND_OFF) < 0 && heldIn(HAND_MAIN) < 0;
    const bool bothArmed = heldIn(HAND_OFF) >= 0 && heldIn(HAND_MAIN) >= 0;
    fs().shoveBoth       = vr_flat_shove_both_always.value != 0.f || bothFree ||
                           (bothArmed && vr_flat_shove_both_armed.value != 0.f);
    fs().shoveSpeed      = tiredSpeed(); // (kickhit: slower on low stamina, the blow landing as the slowed push does)
    fs().shoveAt         = vr_gametime;
    fs().shoveSent       = false;
    fs().shoveReady      = vr_gametime + za::fmax(vr_flat_shove_cooldown.value, shoveTotal());
    fs().shoves++;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: shove (%s): %s (holding: off %d, main %d)\n",
                   from,
                   fs().shoveBoth   ? "both hands"
                   : h == HAND_MAIN ? "main hand"
                                    : "off hand",
                   heldWid(HAND_OFF),
                   heldWid(HAND_MAIN));
    }
}

// The guard's bash (vr_flat_bash; his notes 2026-11-23): the fire button pressed in the parry's guard with a melee weapon
// pushes the guard straight out (bashPose) instead of swinging out of it, and the game bashes with it as the headset's bash
// lands (QC VR_FlatBash, impulse 58 the off hand, 59 the main, sent once it is out: shoveFrame). The shove's clock and
// cooldown (one or the other at a time), its own parts (vr_flat_bash_*_time); the guard stays up through it (parryAsked).
void startBash(int h, const char* from)
{
    if (vr_gametime < fs().shoveReady)
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: bash (%s): cooling down, %.2f s left\n", from, fs().shoveReady - vr_gametime);
        }
        return;
    }
    fs().shoveBash  = true;
    fs().shoveHand  = h;
    fs().shoveBoth  = false;
    fs().shoveSpeed = 1.f;
    fs().shoveAt    = vr_gametime;
    fs().shoveSent  = false;
    fs().shoveReady = vr_gametime + za::fmax(vr_flat_bash_cooldown.value, shoveTotal());
    fs().bashes++;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: bash (%s): %s hand, weapon %d\n", from, h == HAND_MAIN ? "main" : "off", heldWid(h));
    }
}

// Whether the fire button of hand `h` bashes now: in the guard (asked for) with a melee weapon. (vr_flat_bash retired
// 2026-12-08: the guard's bash is always on.)
[[nodiscard]] bool bashAsked(int h)
{
    return fs().parryWant[h] && meleeIn(h);
}

// The bash's push of the guard, over it (vr_flat_bash_reach out at the push's end, drawn vr_flat_bash_wind_back back in
// the windup; `fwd` the frame's forward), within the arm's reach of `root`, its shoulder.
void bashPose(hands::State& s, int h, const glm::vec3& root, const glm::vec3& fwd)
{
    if (!fs().shoveBash || bot != nullptr || !inShove(h))
    {
        return;
    }
    const ShovePhase p = shovePhase(h);
    const float      d = p.out * za::clamp(vr_flat_bash_reach.value, 0.f, 40.f) -
                         p.wind * za::clamp(vr_flat_bash_wind_back.value, 0.f, 24.f);
    if (d == 0.f)
    {
        return;
    }
    glm::vec3       at   = s.pos[h] + fwd * d;
    const glm::vec3 off  = at - root;
    const float     most = za::max(4.f, armSpan()) * 0.98f, len = glm::length(off);
    if (d > 0.f && len > most)
    {
        at = root + off * (most / len);
    }
    s.pos[h] = at;
}

// Each frame: the shove told to the game as its hand reaches out, at the push's end (QC: impulse 53 the off hand, 54
// the main, 56 both; the guard's bash 58 the off hand, 59 the main).
void shoveFrame()
{
    // (The bash at its hold's end: its weapon's line is the game's, and the smoothed hand, vr_flat_shove_smooth, trails
    // the push's end by some 6 units at the defaults; out at the hold's end it is all the way out.)
    const ShoveTimes w = shoveTimes();
    if (fs().shoveSent || vr_gametime - fs().shoveAt < w.wind + w.push + (fs().shoveBash ? w.hold : 0.f))
    {
        return;
    }
    fs().shoveSent = true;
    if (fs().shoveBash)
    {
        Cbuf_InsertText(fs().shoveHand == HAND_MAIN ? "impulse 59\n" : "impulse 58\n");
        return;
    }
    Cbuf_InsertText(fs().shoveBoth ? "impulse 56\n" : fs().shoveHand == HAND_MAIN ? "impulse 54\n" : "impulse 53\n");
}

// How a hand must be turned for the weapon it holds to shoot along `aim`, whatever its Shot Pitch and Yaw (the drawn
// gun and its muzzle follow the hand): the hand is aimed the other way by the same amount.
[[nodiscard]] glm::vec3 aimRotAtCrosshair(const glm::vec3& aim, int h)
{
    const int slot = heldIn(h);
    if (slot < 0)
    {
        return aim;
    }
    const glm::vec3 want = hands::forward(aim);
    glm::vec3       rot  = aim;
    for (int i = 0; i < 3; i++)
    {
        glm::vec3 f, r, u;
        hands::angleVectors(weapons::shotAngles(rot, slot, h == HAND_OFF), f, r, u);
        const glm::vec3 axis = glm::cross(f, want);
        const float     ang  = glm::length(axis);
        if (ang < 1e-4f)
        {
            break;
        }
        // The hand turned by what its shot is off. Its own frame: the shot's is the hand's with Shot Pitch and Yaw on
        // it, and turning that one instead left every shot off by them.
        const glm::quat turn = glm::angleAxis(za::asin(za::min(ang, 1.f)), glm::normalize(axis));
        hands::angleVectors(rot, f, r, u);
        rot = hands::anglesFromVectors(glm::normalize(turn * f), glm::normalize(turn * u));
    }
    return rot;
}

// The hand V punches with: the main hand, as it has always been; a prop in a fist is what V strikes with (the main
// hand's first: vr_flat_prop_v), so a prop in the off hand beside a gun can be swung with V as with the right button.
// One weapon held, in the off hand, the main hand empty (no weapon, no prop in its fist): V is that weapon's quick
// melee by the off hand (flatfists, his item 9 2026-11-27: "When holding a single weapon in either hand V should always
// prioritize a quick melee attack with that weapon"; before, the empty main hand's overhand blow). Both hands empty:
// the main hand's (vr_flat_overhand_both: the two-fisted blow); a weapon in each: the main hand's.
[[nodiscard]] int vKeyHand()
{
    if (vr_flat_prop_v.value != 0.f && !propInFist(HAND_MAIN) && propInFist(HAND_OFF))
    {
        return HAND_OFF;
    }
    return heldIn(HAND_OFF) >= 0 && heldIn(HAND_MAIN) < 0 && !propInFist(HAND_MAIN) ? HAND_OFF : HAND_MAIN;
}

// The left button's jab with both hands empty (vr_flat_jab_alternate): a press throws the next hand's (each hand in
// turn, the right first), and held, one after another, vr_flat_jab_repeat apart (and never before the last one draws
// back: one hand at a time). A press while the crossed-arms guard is still easing out waits for it (fs.jabPending): a
// jab from the guard's pose would read slower than it is.
void pollJab(bool lmb, bool fresh)
{
    if (fresh)
    {
        fs().jabPending = true;
    }
    if (!lmb && !fs().jabPending)
    {
        return;
    }
    const int  h         = fs().jabNext;
    const bool repeatDue = vr_gametime - fs().jabAt >= static_cast<double>(za::max(0.f, vr_flat_jab_repeat.value));
    if (fs().fistGuard > 0.f || flatgrenade::busy(h) || (!fs().jabPending && !repeatDue))
    {
        return;
    }
    const int before = fs().punches[h];
    startPunch(h, fresh ? "the left button's jab" : "the left button's jab, held");
    if (fs().punches[h] != before)
    {
        fs().jabPending = false;
        fs().jabAt      = vr_gametime;
        fs().jabs++;
        fs().jabNext = 1 - h;
    }
    // (Not thrown: the other hand's still out, or the guard easing out; a press stays asked for till it can be.)
}

// The keys, read from the keyboard state (Ctrl's bind is the one exception, named at the top of the file), and E and V
// only while the game has the keyboard (the console takes it). The hands' fire buttons come from the same source the
// game's fire uses (vr_client.cpp's attacking: its +attack / +offhandattack state, which is what the mouse buttons
// drive), so a bound key, the mouse and a `+attack` said on the console are the same press.
void pollKeys()
{
    const bool inGame = key_dest == key_game;
    // The force grab's key (vr_flat_key_grab, mouse 4: the side button the shove leaves; R reloads, vr_flatreload.cpp).
    const auto down = [inGame](const cvar_t& c) { return inGame && keyHeld(c); };
    const bool grab = down(vr_flat_key_grab);
    // (flatmenu4: MMB punches too; with the toolgun in hand MMB is its panel's key, vr_flat_key_toolgun_menu: no punch
    // then.) (flatkick: MMB kicks, vr_flat_key_kick; a key the punch's list has too, as a config from before it keeps,
    // kicks: the punch reads only its other keys. With the toolgun in hand MMB is its panel's key: no kick then.)
    const bool toolgunMenu = toolgun::heldHand() >= 0 && keyHeld(vr_flat_key_toolgun_menu);
    const bool kickOn      = vr_flat_kick.value != 0.f;
    const bool v = inGame && (kickOn ? keyHeldExcept(vr_flat_key_punch, vr_flat_key_kick) : keyHeld(vr_flat_key_punch)) &&
                   !toolgunMenu;
    const bool kick = kickOn && down(vr_flat_key_kick) && !toolgunMenu;
    if (kick && !fs().keyKick)
    {
        flatkick::press(vr_flat_key_kick.string);
    }
    fs().keyKick = kick;
    bool fire[2];
    fire[HAND_OFF]  = client::attacking(HAND_OFF);
    fire[HAND_MAIN] = client::attacking(HAND_MAIN);

    if (grab && !fs().keyGrab)
    {
        fs().grabs++;
        // The hand turns its palm out first, then the grab is asked for with it (vr_flatfgrab.cpp: QC
        // vr_wpnforcegrab.qc, the force grab on what the view is pointed at).
        flatfgrab::press();
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: force grab\n", vr_flat_key_grab.string);
        }
    }
    const int vHand = vKeyHand();
    if (v && !fs().keyV && !flatgrenade::busy(vHand))
    {
        startPunch(vHand, "V", true);
    }
    // Both hands empty: the left button's jabs, each hand in turn (vr_flat_jab_alternate); the hands' own buttons below not.
    const bool jabs = fistsJab();
    if (jabs)
    {
        pollJab(fire[HAND_MAIN], fire[HAND_MAIN] && !fs().keyFire[HAND_MAIN]);
    }
    else
    {
        fs().jabPending = false;
        fs().jabNext    = HAND_MAIN; // (the next series begins with the right)
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (jabs && h == HAND_MAIN)
        {
            continue; // (the left button's: pollJab; the right button still the left hand's with vr_flat_fist_guard 0)
        }
        // The fire button punches only with a weapon a swing strikes with; a gun's trigger fires the gun as it does now.
        // (Not a hand busy with the quick grenade: its fire button arms and throws it, vr_flatgrenade.cpp.)
        // (In the parry's guard, a melee weapon's fire button bashes from it: startBash, vr_flat_bash.)
        if (fire[h] && !fs().keyFire[h] && punchesWith(h) && !flatgrenade::busy(h))
        {
            const char* from = h == HAND_MAIN ? "the main hand's fire button" : "the off hand's fire button";
            if (bashAsked(h))
            {
                startBash(h, from);
            }
            else
            {
                startPunch(h, from);
            }
        }
    }
    fs().keyGrab            = grab;
    fs().keyV               = v;
    fs().keyFire[HAND_OFF]  = fire[HAND_OFF];
    fs().keyFire[HAND_MAIN] = fire[HAND_MAIN];
}

// Left Ctrl crouches while it is held and stands up when it is let go, F switches the flashlight, H drops what a hand
// holds. Read from the keyboard state like E and V, and only while the game has the keys. (+flatcrouch / -flatcrouch hold
// the crouch the same way, for the console and the mode's own Ctrl bind: CtrlBind above.)
// Lying down's drop of the eyes (vr_prone): from Quake's standing eyes (cl.viewheight over the origin, 24 over the feet)
// to vr_flat_prone_eye over the feet (at the defaults 46 to 9.5: 36.5), under vr_prone_eye, where the server takes him
// for lying down (vr_hull.cpp updateCrouch) as it does a headset player whose eyes are that low.
[[nodiscard]] float proneDrop()
{
    // (vr_flat_prone_eye, under the server's vr_prone_eye by 2 at least; until 2026-11-08 vr_prone_eye less 4, 14. And
    // Quake's near plane, 4, under the lying box's top (vr_prone_height, 12 at least: vr_hull.cpp proneHeight), so the
    // view never reaches into the ceiling of a vent the box just passes: 12 at the default 16.)
    const float boxTop = za::max(12.f, vr_prone_height.value);
    const float eye = za::clamp(vr_flat_prone_eye.value, 6.f, za::max(6.f, za::min(vr_prone_eye.value - 2.f, boxTop - 4.f)));
    return za::clamp(cl.viewheight + 24.f + eyeLift() - eye, 0.f, 68.f); // (deskcam: from the lifted standing eyes)
}

// Underwater (waterlevel >= 2: swimming depth or submerged): crouch keys swim down without crouching when
// vr_flat_crouch_swim is on, and lying down is exited / ignored so the regular swimming pose is kept.
[[nodiscard]] bool inWater()
{
    if (cl.inwater)
    {
        return true;
    }
    const edict_t* local = progs::localPlayer();
    return local && local->v.waterlevel >= 2.f;
}

[[nodiscard]] bool crouchSwimOnly()
{
    return inWater() && vr_flat_crouch_swim.value != 0.f;
}

// Getting up from lying down (the prone key, the crouch pressed): only where the lowest crouched box fits (the server's
// own test for the rise, hull::localRiseFits). Under a lower ceiling (a 20-high vent) he stays lying, view, body and
// box, and gets up by himself once he has crawled out to where it fits (pollKeysFlat). Until 2026-11-09 the client let
// go of lying down at once and the server kept the lying box: the crouch held lifted his eyes 28 over his feet into the
// vent's ceiling (no cap while the crouch key holds him down), where the teleporter over the vent is.
void getUp(const char* why)
{
    if (!qvr::hull::localRiseFits())
    {
        keyState().riseWanted = true;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: no room to get up: still lying, up once it fits\n", why);
        }
        return;
    }
    keyState().prone      = false;
    keyState().riseWanted = false;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: %s: get up\n", why);
    }
}

// vr_prone_toggle and the prone key: lie down, or get up again (getUp: only where a crouched box fits). Pressed again
// while a get-up waits for room, it takes the wish back: he stays lying.
void toggleProne(const char* why)
{
    if (vr_prone.value == 0.f)
    {
        keyState().prone      = false;
        keyState().riseWanted = false;
        Con_Printf("flatplay: lying down is off (vr_prone)\n");
        return;
    }
    if (keyState().prone && keyState().riseWanted)
    {
        keyState().riseWanted = false;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: stay lying\n", why);
        }
        return;
    }
    if (keyState().prone)
    {
        getUp(why);
        return;
    }
    // Not mid-slide (his bug of 2026-11-10: "it is currently possible to go prone during a slide"): the key does
    // nothing until the slide is over (the server won't lay a sliding body down either: vr_hull.cpp).
    if (flatmove::slidePose())
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: no lying down mid-slide\n", why);
        }
        return;
    }
    // Not under water (flatwaterclimb): keep the regular swimming pose.
    if (inWater())
    {
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: no lying down under water\n", why);
        }
        return;
    }
    keyState().prone      = true;
    keyState().riseWanted = false;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: %s: lie down\n", why);
    }
}

void proneToggle_f()
{
    if (!active())
    {
        Con_Printf(
            "vr_prone_toggle: flat-screen play only; in a headset, lie down for real (your eyes under vr_prone_eye)\n");
        return;
    }
    toggleProne("vr_prone_toggle");
}


void toolgunKeys()
{
    const bool inGame = key_dest == key_game;
    const auto down   = [inGame](const cvar_t& c) { return inGame && keyHeld(c); };
    const bool key    = down(vr_flat_key_toolgun);
    if (key && !flatTg().key)
    {
        if (lighter::busy(HAND_MAIN))
            lighter::flatStowThen(49);
        else
            Cbuf_InsertText("impulse 49\n");
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: the toolgun\n", vr_flat_key_toolgun.string);
        }
    }
    flatTg().key = key;
    // (systool, sysaudit Toolgun 9) The toolgun in either hand: its hand's fire its trigger (before: the main hand's
    // only, an off-hand toolgun did nothing); the other hand's fire its freeze; the slide key the other stick.
    const int  gun  = toolgun::heldHand();
    const bool held = gun >= 0;
    const int  hand = held ? gun : HAND_MAIN;
    const bool menu = down(vr_flat_key_toolgun_menu);
    if (menu && !flatTg().menu && held)
    {
        (void)toolgun::button(hand, posing::Button::Secondary, true);
        (void)toolgun::button(hand, posing::Button::Secondary, false);
    }
    flatTg().menu     = menu;
    const bool freeze = held && inGame &&
                        routeFire((seat::current().input.attack.state & 1) != 0, client::offhandButton()).freeze;
    if (freeze != flatTg().freeze)
    {
        (void)toolgun::button(1 - hand, posing::Button::Trigger, freeze);
    }
    flatTg().freeze = freeze;
    flatTg().slide  = held && toolgun::physgunHeld() != 0 && down(vr_flat_key_toolgun_slide);
    const bool fire = held && client::attacking(hand);
    if (fire != flatTg().fire)
    {
        if (fire)
        {
            // With the panel open a press is a click on it (where the cursor is), else the toolgun's trigger.
            flatTg().click = toolgun::panel::flatShown() && toolgun::panel::flatClick(true);
            if (!flatTg().click)
            {
                (void)toolgun::button(hand, posing::Button::Trigger, true);
            }
        }
        else
        {
            (void)(za::exchange(flatTg().click, false) ? toolgun::panel::flatClick(false)
                                                       : toolgun::button(hand, posing::Button::Trigger, false));
        }
    }
    flatTg().fire     = fire;
    const bool adjust = held && down(vr_flat_key_toolgun_adjust);
    if (adjust != flatTg().adjust)
    {
        (void)toolgun::button(hand, posing::Button::Primary, adjust);
    }
    flatTg().adjust = adjust;
}

} // namespace

glm::vec3 blendHandAngles(const glm::vec3& a, const glm::vec3& b, float k)
{
    return blendAngles(a, b, k);
}

// (At roll 0 a hand's palm faces in towards the body's middle (palmAt): its right is the palm's opposite for the right
// hand, the palm's way for the left.)
glm::vec3 handFacing(int h, const glm::vec3& fingers, const glm::vec3& palm)
{
    const float     side = h == HAND_OFF ? -1.f : 1.f;
    const glm::vec3 f    = glm::length(fingers) > 1e-4f ? glm::normalize(fingers) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 pp   = palm - f * glm::dot(palm, f);
    const glm::vec3 p    = glm::length(pp) > 1e-4f ? glm::normalize(pp) : glm::vec3{0.f, 0.f, -1.f};
    return hands::anglesFromVectors(f, glm::cross(-side * p, f));
}

glm::vec3 palmOf(int h, const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return h == HAND_OFF ? r : -r;
}

void swapHands(const char* what)
{
    keyState().swaps++;
    // The same InsertText as F and H: the swap travels as the impulse the game code reads (QC weapons.qc, 48 ->
    // vr_wpnholster.qc VR_FlatSwapHands), so `impulse 48` on the console swaps the same.
    // With vr_flat_swap_anim the hands meet first and the swap is sent as they do (vr_flatswap.cpp).
    if (!flatswap::press())
    {
        Cbuf_InsertText("impulse 48\n");
    }
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: %s: swap hands\n", what);
    }
}

// IN_JoyMove: a gamepad's right stick (eased, past its dead zone) while the weapon wheel (pointed at a slot) or the
// holster menu (its cursor moved, vr_pad_holster_cursor_speed) is open: theirs, the view stays.
extern "C" int VR_FlatStickCursor(float x, float y, float dt)
{
    if (!flatplay::active())
    {
        return 0;
    }
    if (weaponwheel::flatStick(x, y))
    {
        return 1;
    }
    float (&pc)[2] = seatFlat().padCursor; // (split21: the pad's seat's: IN_JoyMove runs with it current)
    if (!flatholster::open())
    {
        pc[0] = pc[1] = 0.f;
        return 0;
    }
    const float k = za::max(vr_pad_holster_cursor_speed.value, 0.f) * static_cast<float>(vid.height) *
                    za::clamp(dt, 0.f, 0.1f);
    pc[0] += x * k;
    pc[1] += y * k;
    const int dx = static_cast<int>(pc[0]), dy = static_cast<int>(pc[1]);
    pc[0] -= static_cast<float>(dx);
    pc[1] -= static_cast<float>(dy);
    (void)flatholster::mouse(dx, dy);
    return 1;
}

// IN_MouseMotion: the toolgun panel's cursor while it is open on the screen, or the tool's adjust while B is held
// (flatTg().adjust): the mouse is theirs, the view stays.
extern "C" int VR_FlatToolgunMouse(int dx, int dy)
{
    if (!flatplay::active())
    {
        return 0;
    }
    // (The holster menu's cursor: vr_flatholster.cpp; the weapon wheel's, 1 / 2 held: vr_weaponwheel.cpp.)
    if (toolgun::panel::flatMouse(dx, dy) || flatholster::mouse(dx, dy) || weaponwheel::flatMouse(dx, dy))
    {
        return 1;
    }
    // (systool) The slide key held while the physgun holds something: the mouse slides and lifts the held prop.
    if (flatTg().slide)
    {
        return toolgun::flatSlide(static_cast<float>(dx) * vr_flat_toolgun_push_scale.value,
                                  -static_cast<float>(dy) * vr_flat_toolgun_push_scale.value)
                   ? 1
                   : 0;
    }
    if (flatTg().adjust)
    {
        return toolgun::flatNudge(-static_cast<float>(dy) * vr_flat_toolgun_push_scale.value,
                                  -static_cast<float>(dx) * vr_flat_toolgun_turn_scale.value)
                   ? 1
                   : 0;
    }
    return 0;
}

// Key_Event's Esc in the game: closes the toolgun panel open on the screen instead of opening the menu.
extern "C" int VR_FlatToolgunEscape(void)
{
    if (flatholster::escape() ||
        weaponwheel::escape()) // (the holster menu: closed until its key is pressed again; the wheel)
    {
        return 1;
    }
    if (!toolgun::panel::flatShown())
    {
        return 0;
    }
    toolgun::panel::close();
    return 1;
}

namespace
{

// The holsters' number keys (his words 2026-11-22), each the impulse the game code reads (QC vr_flatholster.qc), so the
// console's `impulse N` and a multiplayer client's do the same: cycle the left / right hand through the holsters (86,
// 87), holster its weapon (88, 89), drop what it holds (78, 79: the holster menu's own DROPs). With the holsters on only.
struct HandKey
{
    cvar_t*     key;
    int         impulse;
    const char* what;
};
const HandKey handKeys[] = {{&vr_flat_key_cycle_left, 86, "cycle the left hand"},
                            {&vr_flat_key_cycle_right, 87, "cycle the right hand"},
                            {&vr_flat_key_holster_left, 88, "holster the left hand's weapon"},
                            {&vr_flat_key_holster_right, 89, "holster the right hand's weapon"},
                            {&vr_flat_key_drop_left, 78, "drop the left hand's"},
                            {&vr_flat_key_drop_right, 79, "drop the right hand's"}};
static_assert(za::getArraySize(handKeys) == 6, "a last-frame state for every hand key (FlatKeys::keyHands)");

void sendHandKey(const HandKey& k)
{
    // Each adjacent pair addresses the off hand, then the main hand.
    if (lighter::busy(k.impulse & 1))
    {
        if (k.impulse == 86 || k.impulse == 87)
            lighter::flatStowThen(k.impulse);
        else
            lighter::flatStow();
        return;
    }
    char cmd[32];
    q_snprintf(cmd, sizeof(cmd), "impulse %d\n", k.impulse);
    Cbuf_InsertText(cmd); // (InsertText: asked for now, as the F's and H's)
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatplay: %s: %s\n", k.key->string, k.what);
    }
}

// 1 / 2 with vr_flat_wheel (his words 2026-11-23): a tap cycles the hand when let go; held vr_flat_wheel_hold, the
// weapon wheel opens for that hand (vr_weaponwheel.cpp: where the hand is on the screen, the mouse its cursor), and
// letting go is its pick (or nothing off the wheel). A press while the wheel is open (the other key) does nothing.
void wheelKey(za::SizeT i, bool down, bool inGame)
{
    const int  hand = i == 0 ? HAND_OFF : HAND_MAIN;
    const bool was  = keyState().keyHands[i];
    if (down && !was)
    {
        keyState().wheelSince[i] = realtime;
        keyState().wheelTaken[i] = false;
        keyState().wheelSkip[i]  = weaponwheel::isOpen();
    }
    else if (down && !keyState().wheelTaken[i] && !keyState().wheelSkip[i] &&
             realtime - keyState().wheelSince[i] >= weaponwheel::flatHoldSeconds() && weaponwheel::canOpen(hand))
    {
        keyState().wheelTaken[i] = true;
        weaponwheel::open(hand);
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s held: the weapon wheel\n", handKeys[i].key->string);
        }
    }
    else if (!down && was)
    {
        if (keyState().wheelTaken[i])
        {
            weaponwheel::release(hand);
        }
        else if (!keyState().wheelSkip[i] && inGame)
        {
            sendHandKey(handKeys[i]); // (a tap: the cycle, as before but when let go)
        }
        keyState().wheelTaken[i] = keyState().wheelSkip[i] = false;
    }
}

void pollHandKeys(bool inGame)
{
    for (za::SizeT i = 0; i < za::getArraySize(handKeys); i++)
    {
        const HandKey& k    = handKeys[i];
        const bool     down = inGame && keyActive(*k.key) && keyHeld(*k.key);
        if (i < 2 && (vr_flat_wheel.value != 0.f || keyState().wheelTaken[i]))
        {
            wheelKey(i, down, inGame); // (1 / 2: a tap cycles, a hold opens the weapon wheel)
        }
        else if (down && !keyState().keyHands[i])
        {
            sendHandKey(k);
        }
        keyState().keyHands[i] = down;
    }
}

void pollKeysFlat()
{
    const bool inGame = key_dest == key_game;
    const bool ctrl   = inGame && keyHeld(vr_flat_key_crouch);
    const bool flash  = inGame && keyHeld(vr_flat_key_flashlight);
    const bool gear   = inGame && keyHeld(vr_flat_key_gearlights);

    if (ctrl && !keyState().keyCtrl)
    {
        keyState().crouches++;
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: crouch key: crouch\n");
        }
    }
    const bool lightKey = inGame && keyHeld(vr_flat_key_lighter);
    if (lightKey && !keyState().keyLighter)
        lighter::flatKey();
    keyState().keyLighter = lightKey;
    if (flash && !keyState().keyFlash)
    {
        keyState().toggles++;
        // InsertText, not AddText: the switch runs next. AddText would put it after the commands already queued, which
        // in a test run means after the script's waits (vr_mapinstall.cpp says the same). The console's own switch is
        // vr_flashlight_toggle (vr_flashlight.cpp), so a bind or the console does the very same thing.
        Cbuf_InsertText("vr_flashlight_toggle\n");
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: the flashlight\n", vr_flat_key_flashlight.string);
        }
    }
    // 9 (vr_flat_key_gearlights): the wrist gadget's side button in VR, the gear lights dimmed or lit (the visor, the
    // guns' ammo screens). The same switch as the console's (vr_gearlights.cpp toggle), queued the F's way.
    if (gear && !keyState().keyGear)
    {
        Cbuf_InsertText("vr_gear_lights_toggle\n");
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: gear lights\n", vr_flat_key_gearlights.string);
        }
    }
    keyState().keyGear = gear;
    // J (vr_flat_key_attach): weapon attachments (QC vr_attach.qc VR_Attach_Key, impulse 52): the bayonet the other
    // hand holds put on the gun in one hand, or the gun's taken off into the empty other hand. The free hand goes to
    // the gun first and the impulse goes as it gets there (flatattachanim: vr_flatattach.cpp).
    const bool attachKey = inGame && keyHeld(vr_flat_key_attach);
    if (attachKey && !keyState().keyAttach)
    {
        flatattach::press(vr_flat_key_attach.string);
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: attach\n", vr_flat_key_attach.string);
        }
    }
    keyState().keyAttach = attachKey;
    // 3 and Z, the keys their cvars name, read like F.
    const bool swap = inGame && keyHeld(vr_flat_key_swap);
    const bool slow = inGame && keyHeld(vr_flat_key_bullettime);
    if (swap && !keyState().keySwap)
    {
        swapHands(vr_flat_key_swap.string);
    }
    pollHandKeys(inGame);
    if (slow && !keyState().keyTime)
    {
        keyState().times++;
        // Bullet time's own press (vr_bullettime.cpp keyPress): the rules of the gadget's tap and of the stick press --
        // the meter, the cooldown, the bounce guard -- with nothing of the flatscreen's own.
        bullettime::keyPress("flatscreen key");
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatplay: %s: bullet time\n", vr_flat_key_bullettime.string);
        }
    }
    keyState().keyCtrl  = ctrl;
    keyState().keyFlash = flash;
    keyState().keySwap  = swap;
    keyState().keyTime  = slow;
    // X (vr_flat_key_prone): lie down, get up (vr_prone_toggle's toggle).
    const bool proneDown = inGame && keyHeld(vr_flat_key_prone);
    if (proneDown && !keyState().keyProne)
    {
        toggleProne("flatscreen key");
    }
    keyState().keyProne = proneDown;
    // The crouch pressed while lying down (a crouch key, +flatcrouch): up out of it into the crouch, the one easing out
    // as the other eases in (the eyes take the deeper of the two: crouchDrop), the gun's pose from the prone one to the
    // crouch one (targetOffset). It used to keep him lying down with the crouch's gun pose on top.
    const bool crouchNow = ctrl || keyState().cmdHeld;
    if (crouchNow && !keyState().crouchWas && keyState().prone)
    {
        getUp("crouch while lying down"); // (up to a crouch, where it fits)
    }
    keyState().crouchWas = crouchNow;
    // A get-up that waited for room: up as soon as the lowest crouched box fits (crawled out of the vent).
    if (keyState().prone && keyState().riseWanted && qvr::hull::localRiseFits())
    {
        getUp("room to get up");
    }
    // Mouse 5 (vr_flat_key_shove): a shove.
    const bool shove = inGame && keyHeld(vr_flat_key_shove);
    if (shove && !fs().keyShove)
    {
        startShove(vr_flat_key_shove.string);
    }
    fs().keyShove = shove;
    shoveFrame();
    toolgunKeys();
    flatholster::frame(true); // the wheel's button: the holster menu (vr_flatholster.cpp)

    // Down while held, back up when let go, each way in vr_flat_crouch_time seconds. Stepped once a frame, like the
    // pose. `lin` goes at an even speed; the share everything reads (`ratio`: the view, his head and box, the body, the
    // arms, the weapon) is it through crouchShape, which starts and ends gently (vr_flat_crouch_smooth 1).
    double dt           = keyState().lastTime > -1e8 ? vr_gametime - keyState().lastTime : 0.0;
    keyState().lastTime = vr_gametime;
    dt                  = za::clamp(dt, 0.0, 0.1);
    keyState().lastDt   = static_cast<float>(dt);
    // Underwater with vr_flat_crouch_swim on: crouch keys swim down only, keeping the regular swimming pose (no crouch
    // drop/posture).
    const bool  water = inWater();
    const float want  = (ctrl || keyState().cmdHeld) && !crouchSwimOnly() ? 1.f : 0.f;
    if (dt > 0.0)
    {
        const float step = static_cast<float>(dt) / za::clamp(vr_flat_crouch_time.value, 0.05f, 2.f);
        keyState().lin += za::clamp(want - keyState().lin, -step, step);
    }
    keyState().ratio = crouchShape(keyState().lin);
    // Lying down (vr_flat_key_prone): down while asked, up when not, each way in vr_prone_body_time; off
    // (vr_prone 0) it never goes down.
    // (Dead, between maps, or under water: exit prone cleanly into the regular standing/swimming pose.)
    if (vr_prone.value == 0.f || cls.signon != SIGNONS || cl.stats[STAT_HEALTH] <= 0)
    {
        keyState().prone      = false;
        keyState().riseWanted = false;
    }
    else if (water && keyState().prone)
    {
        getUp("under water");
        if (qvr::hull::localProne() == 0)
        {
            keyState().prone      = false;
            keyState().riseWanted = false;
        }
    }
    if (dt > 0.0)
    {
        const float step = static_cast<float>(dt) / za::clamp(vr_prone_body_time.value, 0.1f, 3.f);
        keyState().proneLin += za::clamp((keyState().prone ? 1.f : 0.f) - keyState().proneLin, -step, step);
    }
    keyState().proneRatio = crouchShape(keyState().proneLin);
    // Let go under a low ceiling, he rises only as far as his box lets him: the server keeps his box crouched where the
    // standing one does not fit (the headset's checks: vr_hull.cpp updateCrouch), and his eyes stop flatEyeHeadroom
    // under its top (hull::localEyeCap) -- in a 40-high tunnel he stays down, in a 48-high gap he comes up to 36 over
    // his feet. His eyes standing are Quake's: cl.viewheight over his origin, 24 over his feet (Quake's player box:
    // mins z -24). Only a box the world keeps him in caps him: while the key holds him down the box is the lowest one
    // over his own lowered eyes, its cap always under them, and capping by it dragged the view down in steps of a box
    // (8 units a frame: the crouch looked instant). localEyeCap says nothing then (-1).
    const float cap  = qvr::hull::localEyeCap();
    const float down = za::max(0.f, za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f) + eyeLift()); // (crouchDrop's span)
    if (cap >= 0.f && down > 0.f)
    {
        const float standEye = cl.viewheight + 24.f + eyeLift(); // (deskcam: the body's own standing eyes)
        const float least    = za::clamp((standEye - cap) / down, 0.f, 1.f);
        if (keyState().ratio < least)
        {
            keyState().ratio = least;
            keyState().lin = crouchUnshape(least); // (held there: it rises from here, not from where the ease had got to)
        }
        // Kept lying down (the server keeps his box low under a ceiling the crouched one does not fit): the lying drop
        // holds his eyes under that box's top the same way.
        const float proneDown = proneDrop();
        const float need      = standEye - cap;
        if (need > down && proneDown > 0.f && keyState().proneRatio * proneDown < need)
        {
            keyState().proneRatio = za::clamp(need / proneDown, 0.f, 1.f);
            keyState().proneLin   = crouchUnshape(keyState().proneRatio);
        }
    }
}

// +flatcrouch / -flatcrouch: the crouch held and let go from the console (the same hold the crouch keys give).
void crouchHold_f()
{
    keyState().cmdHeld = true;
}

void crouchRelease_f()
{
    keyState().cmdHeld = false;
}

// Quake angles' axes as columns: forward, right, up.
[[nodiscard]] glm::mat3 axes(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::mat3{f, r, u};
}

// The drawn hands' looks, stepped once a frame (the game's clock: the same with vr_fixed_frames).
void stepFeel()
{
    const double t = vr_gametime;
    if (feel().seen && t == feel().lastTime)
    {
        return;
    }
    const glm::vec2 view{cl.viewangles[0], cl.viewangles[1]};
    const glm::vec3 vel{cl.velocity[0], cl.velocity[1], cl.velocity[2]};
    if (!feel().seen || t < feel().lastTime)
    {
        feel()          = Feel{};
        feel().seen     = true;
        feel().lastTime = t;
        feel().view     = view;
        feel().vel      = vel;
        return;
    }
    const float dt  = static_cast<float>(za::min(t - feel().lastTime, 0.1));
    feel().lastTime = t;
    feel().dt       = dt;

    // The turn's lag: the hands keep their direction as the view turns, the spring brings them back.
    glm::vec2 turned{za::remainder(view.x - feel().view.x, 360.f), za::remainder(view.y - feel().view.y, 360.f)};
    feel().view = view;
    if (za::fabs(turned.x) > lagSnapDeg || za::fabs(turned.y) > lagSnapDeg)
    {
        turned     = glm::vec2{0.f}; // set, not turned
        feel().lag = feel().lagRate = glm::vec2{0.f};
    }
    if (vr_flat_turnlag.value != 0.f) // (negative: drawnOffset shows it the other way, the hands leading the turn)
    {
        feel().lag -= turned;
        // Critically damped, stepped exactly: x(t) = (x0 + (v0 + w x0) t) e^-wt.
        const float     w  = lagStiffness * za::clamp(vr_flat_turnlag_speed.value, 0.1f, 5.f);
        const float     e  = za::exp(-w * dt);
        const glm::vec2 x0 = feel().lag, v0 = feel().lagRate;
        const glm::vec2 c = v0 + x0 * w;
        feel().lag        = (x0 + c * dt) * e;
        feel().lagRate    = (v0 - c * (w * dt)) * e;
    }
    else
    {
        feel().lag = feel().lagRate = glm::vec2{0.f};
    }

    // The step's sway: the change of velocity, in the view's frame (level), kicks the hands the other way.
    const glm::vec3 dv = t < feel().noKickUntil ? glm::vec3{0.f} : vel - feel().vel; // (a gate turned it: VR_FlatPortalAngle)
    feel().vel       = vel;
    const float sway = za::clamp(vr_flat_sway.value, 0.f, 3.f);
    if (sway > 0.f)
    {
        const glm::mat3 level = axes(glm::vec3{0.f, view.y, 0.f});
        const glm::vec3 dvLocal{glm::dot(dv, level[0]), glm::dot(dv, level[1]), dv.z};
        feel().swayRate -= glm::vec3{dvLocal.x * swayKick, dvLocal.y * swayKick, dvLocal.z * swayKickUp} * sway;
        // The spring, in small steps (semi-implicit: stable at any frame rate).
        const int   steps = za::max(1, static_cast<int>(dt * 240.f + 0.5f));
        const float h     = dt / static_cast<float>(steps);
        for (int i = 0; i < steps; i++)
        {
            const glm::vec3 acc = -feel().sway * (swayStiffness * swayStiffness) -
                                  feel().swayRate * (2.f * swayDamping * swayStiffness);
            feel().swayRate += acc * h;
            feel().sway += feel().swayRate * h;
        }
        const float cap = maxSway * sway;
        if (const float len = glm::length(feel().sway); len > 1e-4f)
        {
            feel().sway *= softCap(len, cap) / len;
        }
    }
    else
    {
        feel().sway = feel().swayRate = glm::vec3{0.f};
    }

    // (terrainik5) Sync flatscreen weapon walk bob to the avatar IK gait cycle when vr_flat_bob_ik_sync is enabled
    // so weapon sway/dip moves in lockstep with actual footsteps (still scaled by vr_flat_bob / vr_flat_bob_fwd).
    const float speed     = glm::length(glm::vec2{vel.x, vel.y});
    float       gaitPhase = 0.f, gaitAmt = 0.f;
    if (vr_flat_bob_ik_sync.value != 0.f && !noclip_anglehack && avatar::gaitBob(gaitPhase, gaitAmt))
    {
        const float ampTarget = za::clamp(speed / runSpeed, 0.f, 1.3f) * gaitAmt * slideBobScale();
        feel().amp += (ampTarget - feel().amp) * ease(bobEase, dt);
        feel().phase = gaitPhase;
    }
    else
    {
        // (Sliding: no walk, no bob, vr_flat_slide_bob of it: slideBobScale.)
        const float ampTarget = cl.onground && !noclip_anglehack
                                    ? za::clamp(speed / runSpeed, 0.f, 1.3f) * slideBobScale()
                                    : 0.f;
        feel().amp += (ampTarget - feel().amp) * ease(bobEase, dt);
        if (feel().amp > 1e-3f)
        {
            feel().phase = za::remainder(feel().phase + dt * 2.f * glm::pi<float>() * bobRate *
                                                            za::clamp(speed / runSpeed, 0.35f, 1.3f),
                                         4.f * glm::pi<float>());
        }
    }
    feel().breath = za::remainder(feel().breath + dt * breathRate, 4.f * glm::pi<float>());
}

// The walk's forward and back bob (vr_flat_bob_fwd, his words 2026-11-06): along the view's own forward (`camAngles`, its
// pitch included), in step with the walk, forward at each step's dip (the up and down bob's lowest); sighted,
// vr_flat_ads_bob_fwd of it. Separate from vr_flat_bob. The body, the arms and the gun ride it together (bodyRide,
// drawnOffset). World units.
[[nodiscard]] glm::vec3 fwdBob(const glm::vec3& camAngles)
{
    const float amount = za::clamp(vr_flat_bob_fwd.value, 0.f, bobFwdMax);
    if (amount <= 0.f)
    {
        return glm::vec3{0.f};
    }
    const float ads   = flatsight::poseShare(); // (a zoom-only gun stays in its pose: its walk bob too)
    const float share = 1.f + (za::clamp(vr_flat_ads_bob_fwd.value, 0.f, 1.f) - 1.f) * ads;
    return axes(camAngles)[0] * (amount * bobFwd * share * feel().amp * -za::cos(2.f * feel().phase));
}

} // namespace

int heldIn(int h)
{
    if (bot != nullptr)
    {
        return bot->slot[h];
    }
    const int slot = weapons::heldSlot(h);
    return slot >= 0 && slot != weapons::fistSlot() ? slot : -1;
}

namespace
{

// The entity `h` carries (the server's: STAT_QVR_CARRYMAIN / _CARRYOFF), 0 none.
[[nodiscard]] int carriedBy(int h)
{
    return cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
}

} // namespace

bool holdsThing(int h)
{
    return h >= 0 && h < HAND_COUNT &&
           ((!bot && lighter::busy(h)) || carriedBy(h) != 0 || held::heldEntity(h) != 0 || axestick::handOnBlade(h));
}

bool propInFist(int h)
{
    // (reloadstudio6: not the procedural reload's round: that hand's own pose stays the empty hand's for the whole trip, as the
    // Reload Studio's lock has it. In its guard, the hand's own pose rose 5-12 units over the take and the carry, and the keys'
    // starts, offsets from it, rose with it: the drawn hand 3 units over the keys' path midway, 2.3 / 5.2 off the lock.)
    if (bot != nullptr || h < 0 || h >= HAND_COUNT || za::round(poseNum(vr_flat_carry_pose)) != 2.f || heldIn(h) >= 0 ||
        flatprocreload::busy(h))
    {
        return false;
    }
    const int ent = carriedBy(h) != 0 ? carriedBy(h) : held::heldEntity(h);
    return ent != 0 && carriedBy(1 - h) != ent && held::heldEntity(1 - h) != ent; // (not one held in both hands)
}

int loneWeaponHand()
{
    const bool off  = heldIn(HAND_OFF) >= 0;
    const bool main = heldIn(HAND_MAIN) >= 0;
    return off == main ? -1 : main ? HAND_MAIN : HAND_OFF;
}

namespace
{

// The mouse's buttons by what the hands hold (routeFire, before a wall stops a raised gun).
[[nodiscard]] FireRoute routeButtons(bool lmb, bool rmb)
{
    FireRoute r;
    // A hand holding the quick grenade (vr_flatgrenade.cpp): each button its own hand's, LMB the main and RMB the off
    // hand, so the grenade has its button whatever the other hand holds (and RMB no ironsight while it is held).
    if (flatgrenade::heldHand() >= 0)
    {
        r.fire[HAND_MAIN] = lmb;
        r.fire[HAND_OFF]  = rmb;
        return r;
    }
    // One weapon held and the other hand empty: LMB fires it, whichever hand holds it, and RMB is its ironsight. The other
    // hand holding anything (a prop, a rock, a torch, a body part, a carried monster: holdsThing) and the buttons are the
    // hands' own as with a weapon in each (his notes 2026-11-11: "props in my offhand to behave in terms of controls ...
    // as if I were dual wielding"): LMB the right hand's, RMB the left's, each doing what it does with what it holds (a gun
    // fires, a melee weapon, a prop or the fist strikes: pollKeys' punch), and no ironsight on RMB.
    // (flatfix, his words 2026-12-01 item 19: the round a procedural reload's free hand carries is no prop: the right button
    // stays the ironsight's, which cancels the reload (vr_flatprocreload.cpp), and the hand never strikes with the round.)
    const int lone = loneWeaponHand();
    if (lone >= 0 && (!holdsThing(1 - lone) || flatprocreload::busy(1 - lone)))
    {
        r.fire[lone] = lmb;
        r.rmbAims    = true;
        return r;
    }
    // Both hands empty (flatfists, his words 2026-11-27): the left button's jab is each hand's in turn (pollKeys,
    // vr_flat_jab_alternate) and the right button is the crossed-arms guard (vr_flat_fist_guard), which fires nothing.
    r.fire[HAND_MAIN] = lmb;
    r.fire[HAND_OFF]  = rmb && !fistsGuard();
    return r;
}

} // namespace

// The jump bit of the move (CL_SendMove, VR_MoveJump): the jump key's state in (bit 1 held, bit 2 a fresh press, as
// cl_input.c keeps it), the bit sent out. Lying down (or still rising from it), a fresh press is the prone key's get-up
// (getUp: where it fits; under a low ceiling he stays lying, the wish kept) and no jump; the press is swallowed until the
// key is let go, so a held jump does not jump on once he stands: only a fresh press does (vr_flat_prone_jump_stands).
int jumpBit(int state)
{
    const bool held  = (state & 1) != 0;
    const bool fresh = (state & 2) != 0;
    if (!active() || vr_flat_prone_jump_stands.value == 0.f)
    {
        keyState().jumpSwallow = false;
        return (state & 3) != 0 ? 1 : 0;
    }
    if (fresh)
    {
        keyState().jumpSwallow = false; // a new press
        if (keyState().prone || keyState().proneRatio > 0.f)
        {
            if (keyState().prone)
            {
                getUp("jump while lying down");
            }
            keyState().jumpSwallow = true;
        }
    }
    if (keyState().jumpSwallow)
    {
        keyState().jumpSwallow = held;
        return 0;
    }
    return (state & 3) != 0 ? 1 : 0;
}

bool daggerIn(int h)
{
    return isDagger(h);
}

FireRoute routeFire(bool lmb, bool rmb)
{
    // A gun turned up out of a wall does not fire (flatsight::wallBlocksFire): the button does nothing till it comes down.
    // A melee weapon swings as ever (a blow is never stopped at a wall).
    // The holster menu open: the left button is its click (vr_flatholster.cpp), nothing fires and nothing aims.
    if (flatholster::open() || weaponwheel::isOpen()) // (the weapon wheel's too: 1 / 2 held, the mouse its cursor)
    {
        return FireRoute{};
    }
    // (A button that cancelled the throw key's throw does nothing till it is let go: vr_flatgrenade.cpp swallowedButtons.)
    const int swallowed = flatgrenade::swallowedButtons();
    FireRoute r         = routeButtons(lmb && !(swallowed & 1), rmb && !(swallowed & 2));
    for (int h = 0; h < HAND_COUNT; h++)
    {
        // (Nor a gun on its way to the hip and back to reload: vr_flatreload.cpp; the game stops it too.)
        // (Nor what the throw key winds up to throw, or holds ready to while the key is down: vr_flatgrenade.cpp
        // throwsWith, aimsWith; the game refuses it too.)
        if (r.fire[h] && (lighter::busy(h) || flatgrenade::throwsWith(h) || flatgrenade::aimsWith(h) ||
                          (!punchesWith(h) && (flatsight::wallBlocksFire(h) || flatreload::busy(h)))))
        {
            r.fire[h] = false;
        }
        // (Nor while the hands swap what they hold: vr_flatswap.cpp.)
        if (flatswap::busy())
        {
            r.fire[h] = false;
        }
    }
    // (systool, sysaudit Toolgun 9) The toolgun's physgun holding something: the other hand's fire is its freeze (the
    // headset's other trigger: toolgunKeys), not that hand's shot or punch.
    const int gun = toolgun::heldHand();
    if (gun >= 0 && toolgun::physgunHeld() != 0)
    {
        r.freeze        = r.fire[1 - gun] || (gun == HAND_MAIN && rmb); // (the right button, whatever it drives)
        r.rmbAims       = r.rmbAims && !r.freeze;
        r.fire[1 - gun] = false;
    }
    return r;
}

namespace
{

// The punch counts (fs().punches) at vr_flat_route_probe's last `start`: what punched since.
int routeProbePunches[HAND_COUNT]{0, 0}; // seat-shared: a probe's own (vr_flat_route_probe)

// vr_flat_route_probe [start]: the mouse's routing by what the hands hold now, into vr_flat_route_seen for a test to read
// (QC vr_flatitems_test 10) and printed: bits 1 LMB fires the main hand, 2 LMB the off hand, 4 RMB the main hand, 8 RMB
// the off hand, 16 RMB is the ironsight's, 32 the ironsight is up (flatsight::adsShare), 64 the main hand punched (struck
// with what it holds) since the last `start`, 128 the off hand did. Only the hands' contents decide the routing
// (routeButtons: not a wall, a reload or a swap). `start` only notes the punch counts. And the hands' holds (vr_embed_test 52):
// 256 a hand on the other hand's gun (its two-handed grip, going to it, or the stance's look), 512 the main hand drawn on the
// blade it holds stuck in a body (within probeOnBlade of the blade's origin), 1024 the off hand.
constexpr float probeOnBlade = 16.f; // units

// How far `h` is drawn from the blade stuck in a body it holds (units); -1: none, or not drawn.
[[nodiscard]] float drawnFromBlade(int h)
{
    const int ent = axestick::heldEnt(h);
    glm::vec3 pos, rot;
    if (ent <= 0 || ent >= cl.num_entities || !view::drawnHandPose(h, pos, rot))
    {
        return -1.f;
    }
    const entity_t& e = cl_entities[ent];
    return glm::distance(pos, glm::vec3{e.origin[0], e.origin[1], e.origin[2]});
}

// The drawn sway's and turn lag's peaks since the last call, then reset (flatads_test.sh section g).
void swayProbe_f()
{
    Con_Printf("flatsway side %.3f up %.3f lagyaw %.3f lagpitch %.3f aim %.2f\n",
               swayProbe.side,
               swayProbe.up,
               swayProbe.lagYaw,
               swayProbe.lagPitch,
               swayProbe.aim);
    swayProbe = SwayProbe{};
}

void routeProbe_f()
{
    if (Cmd_Argc() > 1 && q_strcasecmp(Cmd_Argv(1), "start") == 0)
    {
        routeProbePunches[HAND_MAIN] = fs().punches[HAND_MAIN];
        routeProbePunches[HAND_OFF]  = fs().punches[HAND_OFF];
        return;
    }
    const FireRoute l    = routeButtons(true, false);
    const FireRoute r    = routeButtons(false, true);
    int             bits = (l.fire[HAND_MAIN] ? 1 : 0) | (l.fire[HAND_OFF] ? 2 : 0) | (r.fire[HAND_MAIN] ? 4 : 0) |
                           (r.fire[HAND_OFF] ? 8 : 0) | (r.rmbAims ? 16 : 0) | (flatsight::adsShare() > 0.f ? 32 : 0);
    bits |= (fs().punches[HAND_MAIN] != routeProbePunches[HAND_MAIN] ? 64 : 0) |
            (fs().punches[HAND_OFF] != routeProbePunches[HAND_OFF] ? 128 : 0);
    const auto onGun = [](int h)
    { return twohand::helping(h) || flatsight::adsHelper(h) || flatsight::lookShare(h) > 0.f; };
    const float bladeMain = drawnFromBlade(HAND_MAIN);
    const float bladeOff  = drawnFromBlade(HAND_OFF);
    bits |= (onGun(HAND_MAIN) || onGun(HAND_OFF) ? 256 : 0) | (bladeMain >= 0.f && bladeMain < probeOnBlade ? 512 : 0) |
            (bladeOff >= 0.f && bladeOff < probeOnBlade ? 1024 : 0);
    Cvar_SetValueQuick(&vr_flat_route_seen, static_cast<float>(bits));
    Con_Printf(
        "flatroute: %d (main weapon %d thing %d, off weapon %d thing %d; LMB main %d off %d, RMB main %d off %d, "
        "aims %d, ads %.2f, punched main %d off %d; on the gun %d, drawn from its blade main %.1f off %.1f)\n",
        bits,
        heldIn(HAND_MAIN),
        holdsThing(HAND_MAIN) ? 1 : 0,
        heldIn(HAND_OFF),
        holdsThing(HAND_OFF) ? 1 : 0,
        bits & 1,
        (bits >> 1) & 1,
        (bits >> 2) & 1,
        (bits >> 3) & 1,
        (bits >> 4) & 1,
        static_cast<double>(flatsight::adsShare()),
        (bits >> 6) & 1,
        (bits >> 7) & 1,
        (bits >> 8) & 1,
        static_cast<double>(bladeMain),
        static_cast<double>(bladeOff));
}

} // namespace

float poseNum(const Tunable& c)
{
    return za::clamp(c.value, -30.f, 30.f);
}

// (polepose, his flat note 2026-11-25: "Right mouse button on the crystal lance should go in a parry state instead of
// ADS, with the same pose as the spear") A pole gun (the Crystal Lance: a pole weapon that is no melee weapon) in hand
// h parries on the right mouse button as the spear does, its ironsight off (vr_flat_pole_rmb_parry).
bool poleThrusts(int h)
{
    return bot == nullptr && h >= 0 && h < HAND_COUNT && fs().punchThrust[h] && punching(h) &&
           twohand::poleWeapon(heldIn(h)) && vr_gametime >= fs().punchAt[h];
}

glm::vec3 poleThrustTurn(int h, const glm::vec3& rot)
{
    if (!poleThrusts(h))
    {
        return rot;
    }
    const ThrustPart p   = thrustAt(vr_gametime - fs().punchAt[h], true, fs().punchRevGrip[h]);
    const glm::vec3  way = hands::forward(weapons::shotAngles(rot, heldIn(h), h == HAND_OFF));
    return turnedBy(poleTurn(way, p.pitch, p.yaw, h == HAND_OFF ? -1.f : 1.f), rot);
}

bool poleParries(int h)
{
    return vr_flat_pole_rmb_parry.value != 0.f && h >= 0 && h < HAND_COUNT && !meleeIn(h) &&
           twohand::poleWeapon(heldIn(h));
}

bool meleeIn(int h)
{
    // (syshands: weapons.txt's melee key, the headset's and the grunts' answer too; before 2026-12-04 a WID switch:
    // the axes, the hammers, the swords, the chainsaw, the crowbar.)
    return h >= 0 && h < HAND_COUNT && weapons::hands(heldIn(h)).melee;
}

bool swungMelee(int h)
{
    return h >= 0 && h < HAND_COUNT && meleeIn(h) && heldWid(h) != WID_CHAINSAW;
}

bool oneHandOnly(int h)
{
    // (flatgrip3, his flat item 7: the daggers and the axes, each by its option, on by default.)
    if (h < 0 || h >= HAND_COUNT)
    {
        return false;
    }
    // (syshands: a weapon the headset never lets the other hand join, weapons.txt's hands key, is one-handed here too;
    // the flat options only add to it.)
    if (weapons::hands(heldIn(h)).hands == weapons::Hands::OneOnly)
    {
        return true;
    }
    const int wid = heldWid(h);
    return (vr_flat_1h_dagger.value != 0.f && isDagger(h)) ||
           (vr_flat_1h_axe.value != 0.f && (wid == WID_AXE || wid == WID_SUPERAXE));
}

bool freeHandBusy(int holding, int helping)
{
    return (!bot && lighter::busy(helping)) || punching(helping) || shoving(helping) || flatreload::busy(holding) ||
           flatgrenade::letsGo(holding, helping) || flatswap::gripBlocked() || flatfgrab::busy(helping) ||
           flatattach::busy(helping) || (flatprocreload::busy(helping) && !flatprocreload::freesForGrip(helping)) ||
           flatswim::freesHand() || // (swimming: the free hand swims, vr_flatswim.cpp)
           flatreload::dualPlan() || // (rsdual: a dual reload's plan, its first trip to its last draw: each gun one-handed)
           flathand::busy(helping); // (flathandpress: the free hand pointing at a panel or pressing a button, vr_flathand.cpp)
}

bool flippedGrip(int h)
{
    return h >= 0 && h < HAND_COUNT && revGripShare(h) >= 0.5f;
}

bool strikePath(int h, glm::vec3 (&pts)[strikePathMost], int& count)
{
    if (h < 0 || h >= HAND_COUNT || !fs().strikePath[h].valid || !active())
    {
        return false;
    }
    count = fs().strikePath[h].count;
    for (int i = 0; i < count; i++)
    {
        pts[i] = fs().strikePath[h].pts[i];
    }
    return true;
}

bool lastStrike(int h, float& since, int& count, float& mass)
{
    if (h < 0 || h >= HAND_COUNT || fs().punches[h] <= 0 || !active())
    {
        return false;
    }
    since = static_cast<float>(vr_gametime - (fs().punchAt[h] + static_cast<double>(fs().punchStrikeIn[h])));
    count = fs().punches[h];
    mass  = fs().punchMass[h];
    return true;
}

float flipShare(int h)
{
    return h >= 0 && h < HAND_COUNT ? revGripShare(h) : 0.f;
}

glm::vec3 turnedHandAngles(const glm::vec3& rot, const glm::vec3& turn, float side)
{
    return turnedHand(rot, turn, side);
}

int attackButtons(int h)
{
    if (h < 0 || h >= HAND_COUNT || flatholster::open() || weaponwheel::isOpen())
    {
        return 0;
    }
    return (routeButtons(true, false).fire[h] ? 1 : 0) | (routeButtons(false, true).fire[h] ? 2 : 0);
}

float parryShare(int h)
{
    return h >= 0 && h < HAND_COUNT ? geom::smooth01(fs().parry[h]) : 0.f;
}

bool parryUnflips(int h)
{
    // (flatparry3: not with the reverse-grip guard, vr_flat_parry_rev: the grip stays flipped.)
    return active() && h >= 0 && h < HAND_COUNT && vr_flat_parry_rev.value == 0.f &&
           vr_flat_parry_unflip_time.value >= 0.f && (fs().parryWant[h] || fs().parry[h] > 0.f);
}

bool bladeAsked(int holding)
{
    return active() && holding >= 0 && holding < HAND_COUNT && fs().bladeWant[holding];
}

float bladeShare(int holding)
{
    return active() && holding >= 0 && holding < HAND_COUNT ? geom::smooth01(fs().blade[holding]) : 0.f;
}

float thrustAlong(int h)
{
    if (!active() || h < 0 || h >= HAND_COUNT || !fs().punchThrust[h] || !punching(h))
    {
        return 0.f;
    }
    return thrustAt(vr_gametime - fs().punchAt[h], twohand::poleWeapon(heldIn(h)), fs().punchRevGrip[h]).along;
}

float thrustOutShare(int h)
{
    const Tunable& reach = fs().punchRevGrip[h]
                               ? vr_flat_revgrip_thrust_reach
                               : (twohand::poleWeapon(heldIn(h)) ? vr_flat_thrust_reach : vr_flat_thrust_1h_reach);
    return za::clamp(thrustAlong(h) / za::max(za::clamp(reach.value, -30.f, 40.f), 1.f), 0.f, 1.f);
}

float thrustElbowOut(int h)
{
    if (!active() || bot != nullptr || h < 0 || h >= HAND_COUNT)
    {
        return 0.f;
    }
    const Tunable& elbow = thrustPathSet(h).elbow; // (the loose bayonet's own, else the 1h set: thrustpose2)
    if (elbow.value == 0.f)
    {
        return 0.f;
    }
    const int slot = heldIn(h);
    if (twohand::poleWeapon(slot) || fs().punchRevGrip[h] || revGripShare(h) >= 0.5f || !thrustsWith(slot, h))
    {
        return 0.f;
    }
    return thrustShare(h) * za::clamp(elbow.value, -60.f, 60.f);
}

float bayonetDrive2H(int h)
{
    if (!active() || bot != nullptr || h < 0 || h >= HAND_COUNT || twohand::poleWeapon(heldIn(h)) ||
        !attach::strikes(view::ownGunLook(h).attach))
    {
        return 0.f;
    }
    return thrustShare(h) * za::clamp(vr_flat_thrust_2h_drive.value, 0.f, 1.f);
}

float thrustOffSlide(int h)
{
    // (Drawn back, the other hand stays put, the pole sliding back through it; thrust out, it rides with the pole,
    // sliding back along it by vr_flat_thrust_off_slide at the full reach: lanceoffhand, his flat note 2026-11-24.)
    const float along = thrustAlong(h);
    return along < 0.f ? along : thrustOutShare(h) * za::clamp(vr_flat_thrust_off_slide.value, 0.f, 30.f);
}

float bladeReach(int holding)
{
    float      at    = 0.f;
    bool       shaft = false;
    const bool own   = twohand::swordBlade(heldIn(holding), at, &shaft);
    return za::clamp((own && shaft ? vr_flat_parry_shaft_reach : vr_flat_parry_blade_reach).value, 0.f, 60.f);
}

void bladePin(hands::State& s)
{
    for (int h = 0; h < HAND_COUNT; h++)
    {
        fs().bladePointKnown[h] = false;
        const float share       = bladeShare(h);
        float       at          = 0.f;
        glm::vec3   tip{0.f};
        if (share <= 0.f || bot != nullptr || !twohand::swordBlade(heldIn(h), at) || !flatsight::muzzleInHand(h, tip))
        {
            continue;
        }
        // The hotspot's point: its share of the way from the hand to the tip, along the weapon's line as the view placed it
        // in the hand (flatsight::muzzleInHand), with the hand as this pose holds it (the guard, a bash's push).
        glm::vec3 f, r, u;
        hands::angleVectors(s.rot[h], f, r, u);
        // (His note 2026-11-23: on a long blade, the phantom swordsman's, the hotspot lay so far up it that the free hand left
        // its wrist. Held within vr_flat_parry_blade_reach of the holding hand, about shoulder width: the crowbar's.)
        glm::vec3   toPoint = (f * tip.x + r * tip.y + u * tip.z) * at;
        const float spot    = glm::length(toPoint);
        const float reach   = bladeReach(h);
        if (reach > 0.f && spot > reach)
        {
            toPoint *= reach / spot;
        }
        const glm::vec3 point = s.pos[h] + toPoint;
        fs().bladeHotspot[h]  = spot;
        fs().bladeFrom[h]     = glm::length(toPoint);
        fs().bladeTip[h]      = glm::length(tip);
        const int other       = 1 - h;
        s.pos[other] += (point - s.pos[other]) * share;
        fs().bladePoint[h]      = point;
        fs().bladePointKnown[h] = true;
    }
}

float melee2HShare(int h)
{
    return active() && h >= 0 && h < HAND_COUNT ? geom::smooth01(fs().twoH[h]) : 0.f;
}

bool punching(int h)
{
    const double t = vr_gametime - fs().punchAt[h];
    return t >= 0.0 && t <= punchLen(h);
}

double punchClock(int h)
{
    return h >= 0 && h < HAND_COUNT && punching(h) ? vr_gametime - fs().punchAt[h] : -1.0;
}

bool shoving(int h)
{
    return h >= 0 && h < HAND_COUNT && shovingNow(h);
}

const char* blowBlocked(bool kick)
{
    if (proneHeld() || proneRatio() > 0.05f)
    {
        return "lying down";
    }
    for (int h : {HAND_OFF, HAND_MAIN})
    {
        glm::vec3 at, out;
        if (climb::heldAt(h, at, out) && climb::ropeHold(at))
        {
            return "on a rope";
        }
    }
    if (!kick)
    {
        return flatgrenade::pullHolds() ? "holding what H grabbed" : nullptr;
    }
    if (crouchHeld() || crouchRatio() > 0.5f)
    {
        return "crouching";
    }
    if (flatmove::sliding())
    {
        return "sliding";
    }
    if (flatswim::swimming())
    {
        return "swimming";
    }
    return climb::mantling() ? "mantling" : nullptr;
}

float fistShare(int h)
{
    if (h < 0 || h >= HAND_COUNT || heldIn(h) >= 0)
    {
        return 0.f;
    }
    // (Opened by E's grab as its palm turns out, by a prop held up in it, and during H's reach-out.)
    // (flathandpress: and by the button press's open palm, vr_flatpress.cpp.)
    const float open = za::max(za::max(za::max(flatfgrab::openShare(h), flatfgrab::carryShare(h)),
                                       flatgrenade::grabOpenShare(h)),
                               flatpress::openShare(h));
    return (punching(h) ? 1.f : za::clamp(fs().guard[h] * fs().hang[h], 0.f, 1.f)) * (1.f - open);
}

glm::vec3 aimRotAt(const glm::vec3& angles, int h)
{
    return aimRotAtCrosshair(angles, h);
}

float tiredSpeed()
{
    const meleehud::State m  = meleehud::state();
    const float           at = za::clamp(vr_flat_blow_tired_at.value, 0.f, 1.f);
    if (!m.stamina || at <= 0.f || m.left >= at)
    {
        return 1.f;
    }
    const float fast = za::clamp(vr_flat_blow_tired_fast.value, 0.1f, 1.f);
    const float slow = za::clamp(vr_flat_blow_tired_slow.value, 0.1f, 1.f);
    return slow + (fast - slow) * za::clamp(m.left / at, 0.f, 1.f);
}

bool active()
{
    // The flag, and no headset session: asked where it is needed rather than remembered, so that a system asked before
    // the first frame (a fresh start's flashlight) gives the same answer as one asked later.
    // mixedseats: the desk seat beside a headset plays flat too (vrActive() is false while it is current).
    return (session.flag || seat::currentIsDesk()) && !vrActive();
}

bool flagGiven()
{
    return session.flag;
}

bool windowFlat()
{
    return session.flag || seat::deskSeat() > 0;
}

void noteBackendImplied()
{
    // One line, named by the flag that implied it (the same shape as the engine's COM_CheckParmImplied).
    if (session.backendNoted)
    {
        return;
    }
    session.backendNoted = true;
    Con_Printf(
        "Command line: -flatscreenmode implies no VR backend: none is started (flatscreen play runs only while "
        "no headset session is up; start the game without the flag to play in a headset)\n");
}

// How far the crouch this player holds (Left Ctrl, +flatcrouch) puts his head down, in units: 0 standing, and 0 outside
// the mode (in a headset nothing here runs and the player crouches with his own tracked head). The flat branch of
// vr_hands.cpp lowers his head and the body's crouch with it; the crouched boxes (vr_hull.cpp) and the QC's .vr_stand
// (vr_server.cpp) follow that lowered head.
float crouchDrop()
{
    // Lying down (vr_flat_key_prone) goes lower than the crouch: the deeper of the two.
    // A slide (vr_flatmove.cpp) takes him vr_flat_slide_drop lower than the crouch.
    // (deskcam: from the lifted standing eyes, eyeLift: the crouch's own drop and the lift, so a full crouch's eyes are
    // where Quake's put them, inside the same crouched box; lying down measures to its eye height itself: proneDrop.)
    return active()
               ? za::max(keyState().ratio * za::max(0.f, za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f) + eyeLift()),
                         keyState().proneRatio * proneDrop()) +
                     flatmove::slideDrop()
               : 0.f;
}

float bodyEyeLift(float eyeMetres, float m2u)
{
    constexpr float quakeEye = DEFAULT_VIEWHEIGHT + 24.f; // Quake's standing eyes over the box's feet (mins z -24)
    constexpr float most     = 24.f;                      // (avatar.cpp's flatLiftMost: the body height range's ends)
    return eyeMetres > 0.f ? za::clamp(eyeMetres * m2u - quakeEye, -most, most) : 0.f;
}

float eyeLift()
{
    return active() ? bodyEyeLift(units::eyeHeight(), units::metresToUnits()) : 0.f;
}

float eyeOverOrigin()
{
    return cl.viewheight + eyeLift() - crouchDrop();
}

float proneRatio()
{
    return active() ? keyState().proneRatio : 0.f;
}

glm::vec3 lastViewOrigin()
{
    return traceViewOrg;
}

glm::vec3 lastPoseHead()
{
    return traceHead;
}

glm::vec3 lastMainHand()
{
    return traceHand;
}

void traceBody(bool on)
{
    traceBodyOn = on;
}

glm::vec3 lastMainShoulder()
{
    return traceShoulder;
}

glm::vec3 lastPelvis()
{
    return tracePelvis;
}

glm::vec3 lastDrawnMainHand()
{
    return feel().drawnAt[HAND_MAIN];
}

int armHolds()
{
    return traceArmHolds;
}

// Its eased share: 0 standing .. 1 fully crouched (vr_flatplay_status, the tests).
float crouchRatio()
{
    return active() ? keyState().ratio : 0.f;
}

bool crouchHeld()
{
    // Strictly the crouch key (not prone, so lying down at speed never starts a slide; not while crouch only swims down
    // under water).
    return active() && (keyState().keyCtrl || keyState().cmdHeld) && !crouchSwimOnly();
}

bool crouchCommand()
{
    return keyState().cmdHeld;
}

bool proneHeld()
{
    return active() && keyState().prone && !inWater();
}

float crouchSwim()
{
    // (in water, as C's +movedown did before C crouched; not lying down: the prone key is no crouch key)
    return active() && crouchSwimOnly() && (keyState().keyCtrl || keyState().cmdHeld) ? 1.f : 0.f;
}

// The flatscreen look's window, in the plain game's pitch -- Quake's pitch is positive looking down, so looking up is
// negative: the view sits between -vr_flat_pitch_up and +vr_flat_pitch_down. It is asked at the one place where the
// frame's looking has all landed in cl.viewangles (Quake/cl_main.c CL_AccumulateCmd: the look keys, the arrow keys and
// the mouse wheel in CL_AdjustAngles just above it, the mouse, the stick and the gyro in IN_Move just above it too), so
// one clamp covers every way of looking, and it lands before the frame's move is sent and before the view is built.
// Outside the mode the angle comes back as it was: plain play and a headset keep cl_maxpitch / cl_minpitch, which is
// their own setting. The window only narrows what those already let through this frame -- they each clamped first -- so
// a player who set cl_maxpitch to 40 still looks only 40 degrees down in flatscreen play.
[[nodiscard]] float pitchClamp(float pitch)
{
    if (!active())
    {
        return pitch;
    }
    const float up   = za::clamp(vr_flat_pitch_up.value, 0.f, 90.f);
    const float down = za::clamp(vr_flat_pitch_down.value, 0.f, 90.f);
    return za::clamp(pitch, -up, down);
}

void init()
{
    session.flag = COM_CheckParm("-flatscreenmode") != 0 || ragtool::flagGiven(); // (-ragtool: the ragdoll tool, flat)
    Cmd_AddCommand("vr_flatplay_status", status_f);
    Cmd_AddCommand("vr_flat_crouchgun_test", crouchGunTest_f);
    Cmd_AddCommand("vr_flat_melee_2h_report", twoHandReport_f); // the two-handed stance's probe (tests)
    Cmd_AddCommand("vr_flat_pole_track", poleTrack_f); // the spear's other hand against its pole (flatlance_test.sh)
    flatmove::init();                                  // the slide and the lean (vr_flatmove.cpp)
    slide::init();                                     // the shared slide's headset test (vr_slide.cpp)
    Cmd_AddCommand("+flatcrouch", crouchHold_f); // Left Ctrl's hold, the console's way (a bind or a script can hold it)
    Cmd_AddCommand("-flatcrouch", crouchRelease_f);
    Cmd_AddCommand("vr_prone_toggle", proneToggle_f); // the prone key's toggle (vr_flat_key_prone), the console's way
    Cmd_AddCommand("vr_flat_punch", punch_f);
    Cmd_AddCommand("vr_flat_shove_now", shoveNow_f);     // the shove key's shove, the console's way (tests)
    Cmd_AddCommand("vr_flat_melee_probe", meleeProbe_f); // each punch's, swing's and shove's numbers (flatmelee_test.sh)
    Cmd_AddCommand("vr_flat_flick_test", flickTest_f);   // the tests' mouse, flicked hard (no gesture may come of it)
    Cmd_AddCommand("vr_flat_orbit", orbit_f);
    Cmd_AddCommand("vr_flat_sway_probe", swayProbe_f); // the drawn sway's peaks since the last call (flatads_test.sh g)
    Cmd_AddCommand("vr_flat_route_probe", routeProbe_f); // the mouse's routing by what the hands hold (vr_flatitems_test 10)
    flycam::init();                                      // vr_flat_flycam_toggle, vr_flat_flycam_test (vr_flycam.cpp)
    flatsweep::init();                                   // vr_flat_sweep (vr_flatsweep.cpp)
    flathud::init();                                     // vr_flathud_report (vr_flathud.cpp)
    flatreload::init();                                  // vr_flatreload_report (vr_flatreload.cpp)
    flatattach::init();                                  // vr_flatattach_report (vr_flatattach.cpp)
    flatprocreload::init(); // vr_flatprocreload_report (vr_flatprocreload.cpp); the reloads' keyframes (vr_reloadsys.cpp)
    reloadstudio::init();   // vr_reloadstudio (vr_reloadstudio.cpp)
    deathstudio::init();    // vr_deathstudio (vr_deathstudio.cpp)
    flatholster::init();    // +flatholsters, vr_flat_holster_menu_dump, vr_flatholster_test (vr_flatholster.cpp)
    bindpanel::init();      // vr_bindpanel_report, vr_bindpanel_setup (vr_bindpanel.cpp: wheelui)
    flatfgrab::init();      // vr_flat_fg_report, vr_flat_fg_press (vr_flatfgrab.cpp)
    flatpress::init();      // vr_flatpress_report, vr_flatpress_test (vr_flatpress.cpp)
    flathand::init();       // vr_flathand_report, vr_flathand_test (vr_flathand_test.cpp)
    flatgrenade::init();    // vr_flatgrenade_report (vr_flatgrenade.cpp)
    flatswap::init();       // vr_flatswap_report (vr_flatswap.cpp)
    flatkick::init();       // vr_flat_kick_now, _report, _test (vr_flatkick.cpp)
    flatlegsweep::init();   // vr_flat_legsweep_now, _report, _test (vr_flatlegsweep.cpp)
    walljump::init();       // vr_walljump_test (vr_walljump.cpp)
    flatswim::init();       // vr_flatswim_report, vr_flatswim_probe (vr_flatswim.cpp)
    flathit::init();        // vr_flat_hit_probe, vr_flat_hit_test (vr_flathit.cpp)
    flatxhair::init();      // vr_flat_xhair_probe (vr_flatxhair.cpp)
    flatspeedfov::init();   // vr_flat_speed_fov_test, _status (vr_flatspeedfov.cpp)
    flattp::init();         // vr_flat_tp_toggle, _status, _test (vr_flattp.cpp)
    flataimsens::init();    // vr_flat_aim_sens_test, _status (vr_flataimsens.cpp)
    flatleanpose::init();   // vr_flatleanpose_test (vr_flatleanpose.cpp)
    flatsight::init(); // vr_flat_aim, the ironsight (vr_flatsight.cpp): registered either way, so a headset run can be
                       // told it is flatscreen play only
}

void frame()
{
    const bool on = active();
    Cvar_SetValue("vr_flatplay", on ? 1.f : 0.f);
    // reloadcrash (2026-12-05, his words: "Got this crash when I was leaving the tutorial via the final portal, I was
    // reloading as well"): between a map's end and the next map's signon (Host_ClearMemory: cl_entities gone, cls.signon
    // 0; a changelevel, a portal's map, a loaded game, a connect) nothing of the mode steps: its parts read the player
    // and the hands' entities. They are held as they were (a toggled crouch, the lean, the ironsight go on in the next
    // map); what belongs to the old world resets itself with the client's state (mem::ResetEvent::ClientState: the
    // procedural reload's trip, vr_flatprocreload.cpp). As seatFrame does for the other seats.
    if (on && (cls.signon != SIGNONS || cl_entities == nullptr))
    {
        return;
    }
    flycam::frame(on); // the fly camera (vr_flat_flycam; vr_flycam.cpp): its key, the flight. While it flies nothing of
                       // his is read or stepped below -- no keys, no ironsight, no hit's punch into the aim, no lean:
                       // he stands exactly as he was
    const bool frozen = on && flycam::on();
    flatsweep::frame();    // vr_flat_sweep's next step, when one runs: before the pose reads the look
    flickTestFrame();      // vr_flat_flick_test's next flick, when one runs: likewise
    flataimsens::frame();  // vr_flat_aim_sens_test's next step, when one runs
    walljump::testFrame(); // vr_walljump_test's next step, when one runs (flat or headset: vr_walljump.cpp)
    flattp::frame(on); // the third-person camera's field of view, its test (vr_flat_tp; vr_flattp.cpp): while the fly
                       // camera flies too, its view's field of view back to 1 (flattp::on is false then)
    if (!frozen)
    {
        flatsight::frame();      // the ironsight's key edge, and the eases; it resets itself when the mode is off
        flatspeedfov::frame(on); // the speed FOV's ease (vr_flat_speed_fov); gone at once when the mode is off
        flathit::frame(); // a hit's punch of the view: this frame's part of it into the aim, before the pose reads the look
    }
    if (on && !frozen)
    {
        probeTwoHand();    // the two-handed stance's probe: the hands as last drawn (vr_flat_melee_2h_report)
        probePole();       // the spear's other hand against its pole, as last drawn (vr_flat_pole_track)
        flatswap::probe(); // the swap's watch: the hands and the weapon as last drawn (vr_flatswap_vis_report)
    }

    if (on && !session.announced)
    {
        session.announced = true;
        Con_Printf(
            "Quake VR: flatscreen play (-flatscreenmode): the VR gameplay on the desktop screen. E grabs what you "
            "look at, 1 and 2 cycle the weapons collected (and the empty hand) into the left and right hand, V punches, either "
            "hand's fire button punches with a weapon a swing strikes with (with a gun it fires the gun, as in VR), C and Left Ctrl "
            "crouch while you hold them and no longer fire (vr_flat_crouch_fire 1 gives them their binds back), F "
            "switches the flashlight, H drops what a hand holds, G takes a grenade, 3 swaps the hands, Z starts bullet time, R reloads. With one weapon "
            "held the left mouse button fires it and the right one aims down its sights. vr_flatplay_status says what "
            "the mode is doing.\n");
    }
    if (on && !session.viewReported && cl.worldmodel != nullptr)
    {
        session.viewReported = true;
        viewSizeReport(); // in every run's console.log: what a "the world looks tiny" report needs (tinyworld)
    }
    if (!on && session.wasOn)
    {
        Con_Warning("Quake VR: a headset took the game back: flatscreen play is off.\n");
    }
    session.wasOn = on;

    if (!on)
    {
        fs().localSeen[0] = fs().localSeen[1] = false;
        fs().mountSeen[0] = fs().mountSeen[1] = false;
        fs().twoH[0] = fs().twoH[1] = 0.f;
        fs().twoHWant[0] = fs().twoHWant[1] = false;
        fs().twoHProbe.known                = false;
        fs().probeTime[0] = fs().probeTime[1] = -1e9;
        fs().lastTime                         = -1e9;
        feel()                                = Feel{};
        keyState() = FlatKeys{}; // no crouch held, no key edges: a headset player crouches with his own head
        flatmove::frame(false);
        slidesound::frame(vr_slide.value != 0.f); // (a headset's slide, vr_slide: its scrape too)
        flatreload::frame(false);
        flatattach::frame(false);
        flatprocreload::frame(false);
        flatholster::frame(false);
        flatfgrab::frame(false);
        flatgrenade::frame(false);
        flatswap::frame(false);
        flatkick::frame(vrActive() && cls.signon == SIGNONS); // (vrkick: the headset's kick runs on its clock too)
        flatlegsweep::frame(false);
        flatpress::frame();    // (vr_flatpress_test in a headset: that nothing reaches)
        flathand::testFrame(); // (vr_flathand_test in a headset: nothing picked)
        return;
    }

    if (frozen)
    {
        keyState().lastTime = vr_gametime; // (the crouch's ease held where it was, not stepped a long frame on landing)
        return;
    }
    pollKeys();
    pollKeysFlat();
    lighter::flatFrame();
    flatreload::frame(true); // R, and each hand's trip to the hip as the server says (vr_flatreload.cpp)
    flatattach::frame(true); // J's trip: the free hand to the gun's mount, the impulse on arrival (vr_flatattach.cpp)
    flatprocreload::frame(
        true); // the procedural reload: the free hand between the pouch and the gun's port (vr_flatprocreload.cpp)
    flatfgrab::frame(true); // E's grab: each hand's palm turned out, the grab sent, held while it flies (vr_flatfgrab.cpp)
    flatgrenade::frame(true);  // G, and the grenade's hand as the server says (vr_flatgrenade.cpp)
    flatswap::frame(true);     // the hands' swap, sent as they meet (vr_flatswap.cpp)
    flatkick::frame(true);     // the front kick, sent as the leg reaches out (vr_flatkick.cpp)
    flatlegsweep::frame(true); // the crouched leg sweep, sent as the foot reaches its arc (vr_flatlegsweep.cpp)
    flatmove::frame(true);     // the lean (Q / E) and the slide's pose (vr_flatmove.cpp)
    flatleanpose::frame();     // vr_flatleanpose_test's next step, when one runs
    slidesound::frame(true);   // its scrape (vr_slidesound.cpp)
    flatxhair::frame();        // vr_flat_xhair_turntest's mouse (vr_flatxhair.cpp)
    flatpress::frame();        // vr_flatpress_test's next step, when one runs
    flathand::testFrame();     // the vr_flathand_test next step, when one runs
}

void seatFrame()
{
    // Splitscreen (split11): a controller seat's own part of frame(), in its Scope (VR_BeginFrame): its keys and
    // buttons' commands stepped as seat 1's are (the holster menu, crouch, reload, the force grab, the grenade, the
    // swap, the lean, the ironsight), from its own parts. The mode's settings, the fly camera, the tests, the Ctrl bind
    // and the slide's scrape (one listener's) stay seat 1's frame().
    if (!active() || cls.signon != SIGNONS)
    {
        return;
    }
    flatsight::frame();
    flatspeedfov::frame(true);
    flathit::frame();
    probeTwoHand();
    flatswap::probe();
    pollKeys();
    pollKeysFlat();
    lighter::flatFrame();
    flatreload::frame(true);
    flatattach::frame(true);     // split21: the seat's J trip (its own seat::Part::FlatAttach; seat 2's never ran)
    flatprocreload::frame(true); // split21: the seat's procedural reload (seat::Part::FlatProcReload)
    flatfgrab::frame(true);
    flatgrenade::frame(true);
    flatswap::frame(true);
    flatkick::frame(true);
    flatlegsweep::frame(true);
    flatmove::frame(true);
}

namespace
{

// The body's and the view's share in a blow (his notes 2026-11-10): a punch (an empty hand's, or with a prop) tips the
// view down into it and rolls it toward its side, turns the chest its shoulder forward and leans it in, all of it at the
// reach and gone as the arm draws back (vr_flat_punch_cam_*, _torso_*); a weapon's overhead swing tips the view and the
// chest back with the windup and forward with the strike (vr_flat_swing_cam_*, _torso_*). Degrees: `pitch` the view down,
// `roll` the view's roll, `twist` the chest turned left (the main hand's shoulder forward), `chest` the chest forward.
// The view's only: the aim, the shots and the hands' pose stay where they were (VR_FlatViewLean adds it to the drawn view).
struct MeleeLean
{
    float pitch{0.f};
    float roll{0.f};
    float twist{0.f};
    float chest{0.f};
};

[[nodiscard]] MeleeLean meleeLean()
{
    MeleeLean m;
    if (!active())
    {
        return m;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (!punching(h))
        {
            continue;
        }
        const double t    = vr_gametime - fs().punchAt[h];
        const float  side = h == HAND_OFF ? -1.f : 1.f;
        if (fs().punchThrust[h])
        {
            continue; // (a spear thrust tips neither the view nor the chest: it goes straight along the aim)
        }
        if (fs().punchOverhead[h])
        {
            // -1 at the windup's top, held, through 0 to 1 at the strike's end, held, back to 0.
            const SwingTimes w = swingTimes(swingSet(h));
            const double     a = w.wind, b = a + w.top, c = b + w.strike, d = c + w.dwell;
            const float      u = t < a   ? -slide(t, 0.0, w.wind)
                                 : t < b ? -1.f
                                 : t < c ? -1.f + 2.f * slide(t, b, w.strike)
                                 : t < d ? 1.f
                                         : 1.f - slide(t, d, w.back);
            m.pitch += u * za::clamp(u < 0.f ? vr_flat_swing_cam_up.value : vr_flat_swing_cam_down.value, -6.f, 6.f);
            m.chest += u * za::clamp(u < 0.f ? vr_flat_swing_torso_up.value : vr_flat_swing_torso_down.value, -15.f, 15.f);
            continue;
        }
        const double reach = punchWind + punchStrike;
        const float  e     = t < reach                ? slide(t, 0.0, static_cast<float>(reach))
                             : t < reach + punchDwell ? 1.f
                                                      : 1.f - slide(t, reach + punchDwell, punchBack);
        m.pitch += e * za::clamp(vr_flat_punch_cam_pitch.value, -6.f, 6.f);
        m.roll += e * side * za::clamp(vr_flat_punch_cam_roll.value, -6.f, 6.f);
        m.twist += e * side * za::clamp(vr_flat_punch_torso_twist.value, -30.f, 30.f);
        m.chest += e * za::clamp(vr_flat_punch_torso_lean.value, -15.f, 15.f);
    }
    return m;
}

} // namespace

glm::vec3 meleeViewTilt()
{
    const MeleeLean m = meleeLean();
    return {m.pitch, 0.f, m.roll};
}

float trunkTwist()
{
    return active() && bodyPose() ? slideTurn().twist + meleeLean().twist : 0.f;
}

float proneNeckDrop()
{
    return active() && bodyPose() ? za::clamp(vr_flat_prone_neck_drop.value, 0.f, 10.f) : 0.f;
}

float chestPitch(float pitch)
{
    if (!bodyPose())
    {
        return 0.f;
    }
    // (A look up's share fades with the trunk pitched forward: lookUpShare.)
    return pitch * za::clamp(pitch > 0.f ? vr_flat_chest_down.value : vr_flat_chest_up.value, 0.f, 1.f) *
               lookUpShare(pitch) +
           meleeLean().chest;
}

glm::vec3 crouchNeck(const glm::vec3& levelFwd, float pitch)
{
    if (!active() || !bodyPose())
    {
        return glm::vec3{0.f};
    }
    // (Forward fades with a look down: under that look the neck would come into the view. A look up: lookUpCarry.)
    const float down = za::clamp(pitch / lookMost, 0.f, 1.f);
    return levelFwd * (za::clamp(vr_flat_crouch_shoulder_fwd.value, -poseTweakMax, poseTweakMax) * (1.f - down)) -
           glm::vec3{0.f, 0.f, za::clamp(vr_flat_crouch_shoulder_down.value, -poseTweakMax, poseTweakMax)};
}

// crouchview (his note 2026-12-12: "Crouching and looking straight up sometimes results in the player's torso blocking
// the camera view completely, seems related to the torso bobbing up and down"): a look up carries his eye back and down
// off the level look's (neckPivotShift: the neck's turn and the chest's lean, 8.4 units back and 3.2 down at 85
// degrees), a move made for an upright trunk. The crouched trunk is tipped 67 degrees forward over the hips, so that
// eye stood in its upper back, 1.4 units under the skin, and the walk's bob (the view's alone: bodyRide) took it in and
// out of the body's bounds, where a view entity's inside was drawn (VR_AliasNearEye). So a trunk tipped forward goes
// with the eye, all the way from vr_flat_eye_pitched_body degrees of tip (the same number that keeps the eye off a
// swimming or lying trunk, lookUpShare: there the eye stays; here it is the trunk that goes, so the gun and the hands
// keep their place in the view through the crouch's ease): the eye over the shoulders as at a level look.
// (avatarikfix moved the crouched shoulders 2.5 back and 2 down for it: 3.9 and 1.2 short.) vr_flat_bodyview_test.
glm::vec3 lookUpCarry(const glm::vec3& lookAngles, float trunkTip)
{
    const float full = za::clamp(vr_flat_eye_pitched_body.value, 0.f, 90.f);
    if (!active() || !bodyPose() || lookAngles.x >= 0.f || trunkTip <= 0.f)
    {
        return glm::vec3{0.f};
    }
    return neckPivotShift(lookAngles) * (full > 0.f ? za::min(trunkTip / full, 1.f) : 1.f);
}

bool onBody()
{
    return active() && bodyPose();
}

float gunOut(float pitch)
{
    return gunOutAt(pitch);
}

glm::vec3 bodyRide(const hands::State& s)
{
    if (!active() || !bodyPose() || !s.valid || !viewIsHisOwn(s))
    {
        return glm::vec3{0.f};
    }
    const glm::vec3 aim{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
    // (his own eye, not the fly camera's; mantle4: less a flat mantle's lean the view went in with, the body leaning by
    // itself in avatar::pose -- ridden too, it leant in twice)
    const glm::vec3 cam = flycam::eyeOrg() - climb::mantleViewShifted();
    // flatbob (bodylean's open item: the hips went up and down Quake's 6.4-unit view bob a step at a run, out of step
    // with the gait, and at its top the standing leg went straight and the foot left the floor): the body is posed off
    // the eye without the view's walk bob (V_CalcRefdef's, seatview_t bob) nor the walk's forward bob (fwdBob): the
    // camera and the drawn hands keep both, the arms take the difference. A step's and a lift's easing are still ridden
    // (the eye lags up to 12 units under the box's climbing a stair: posed off the box, the camera stood in the chest).
    // The roll, a hit's kick, the punch and the idle sway turn the view only: the body never had them (it is turned by
    // the aim, cl.viewangles). vr_flat_body_quake_bob 1: the old ride, the whole bob and the forward bob.
    const float quake = za::clamp(vr_flat_body_quake_bob.value, 0.f, 1.f);
    const float bob   = V_SeatView()->bob * (1.f - quake);
    // (drillfeel: nor the terrain's drop, terrainCameraDrop: the body's own pose already lowers its trunk by it
    // (solveTorso). Ridden too, the body stood twice as low as the eye and the hands over uneven ground -- 12 units in
    // a hole just drilled -- and the arms stretched up to the guns, past their reach: the hand off the wrist.)
    const glm::vec3 posedEye = s.head + camShiftWorld(aim) + glm::vec3{0.f, 0.f, terrainCameraDrop()};
    return (cam - glm::vec3{0.f, 0.f, bob} - posedEye) * rideShare() + fwdBob(flycam::eyeAngles()) * quake;
}

bool viewMove(const hands::State& s, glm::vec3& move, glm::vec3& turn)
{
    move = turn = glm::vec3{0.f};
    if (!active() || !s.valid || !viewIsHisOwn(s))
    {
        return false;
    }
    const glm::vec3 aim{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
    const glm::vec3 camAngles = flycam::eyeAngles();
    move = flycam::eyeOrg() - climb::mantleViewShifted() - (s.head + camShiftWorld(camAngles)); // (mantle4: bodyRide's)
    turn = camAngles - aim;
    for (int i = 0; i < 3; i++)
    {
        turn[i] = za::remainder(turn[i], 360.f); // (-180..180: a yaw over the wrap is a small turn)
    }
    return true;
}

bool drawnSkeleton(const hands::State& s, avatar::Skeleton& out)
{
    return avatar::skeletonUnder(s.head + bodyRide(s), out);
}

glm::vec3 levelHang(const hands::State& s, int h)
{
    if (!active() || !bodyPose() || fs().hang[h] <= 0.f || !fs().shouldersKnown)
    {
        return glm::vec3{0.f};
    }
    const int       held = 1 - h;
    const glm::vec3 aim{0.f, s.headAngles.y, 0.f};
    const glm::mat3 level    = axes(aim);
    const float     reach    = za::clamp(vr_flat_reach.value, 0.25f, 3.f);
    const glm::vec3 restFree = targetOffset(h, reach, true, 0.f);
    // (Without the stance: the stance follows from the choice, so it can't move what chooses. It did: a shotgun's cup
    // chosen, the stance brought the gun back, the grip ahead was nearer, a real grip took the stance off, the gun went
    // out, the cup was nearer.)
    const glm::vec3 restHeld = targetOffset(held, reach, false, 0.f, 0.f);
    const glm::vec3 apart    = fs().shoulders[h] - fs().shoulders[held] + level * (restFree - restHeld);
    const glm::mat3 toGun    = axes(s.rot[held]) * glm::transpose(level);
    return s.pos[held] + toGun * apart - s.pos[h];
}

namespace
{

// x, kept above `low` without a corner: x itself from low + width up, nearing low below it.
[[nodiscard]] float softAbove(float x, float low, float width)
{
    return x >= low + width ? x : low + width * za::exp((x - low - width) / width);
}

[[nodiscard]] float softBelow(float x, float high, float width)
{
    return -softAbove(-x, -high, width);
}

constexpr float stockMost     = 6.f;  // vr_flat_clear_stock's limit
constexpr float stockEase     = 1.5f; // ... eased in over this much above it
constexpr float stockPushMost = 12.f; // the farthest forward it takes the gun, units

struct TorsoCaps
{
    glm::vec3 a[4], b[4];
    float     r[4];
};

// The torso's four capsules, as vr_selfcollide's sceneFor and vr_flatsweep's bodyShapes make them (the chest's two, the pelvis's two).
[[nodiscard]] TorsoCaps torsoCaps(const hands::State& s)
{
    const avatar::BuildShape& build = avatar::buildShape(avatar::bodyBuild());
    const avatar::Torso       t     = avatar::torso(s);
    const float               k     = units::metresToUnits() * units::bodyScale();
    TorsoCaps                 out{};
    int                       n = 0;
    for (const float side : {-1.f, 1.f})
    {
        const glm::vec3 cs = t.chest.rot[1] * (side * 0.058f * build.torso * build.capSide * k) -
                             t.chest.rot[2] * (0.01f * k);
        out.a[n]           = t.chest.pos + t.chest.rot[0] * (-0.06f * k) + cs;
        out.b[n]           = t.chest.pos + t.chest.rot[0] * (0.09f * k) + cs;
        out.r[n++]         = 0.125f * build.torso * k;
        const glm::vec3 ps = t.pelvis.rot[1] * (side * 0.055f * k) - t.pelvis.rot[2] * (0.01f * k);
        out.a[n]           = t.pelvis.pos + ps;
        out.b[n]           = t.pelvis.pos + t.pelvis.rot[0] * (0.12f * k) + ps;
        out.r[n++]         = 0.11f * k;
    }
    return out;
}

// How far the segment from `rear` to `grip` stays outside the torso's capsules (negative: inside), sampled along it.
[[nodiscard]] float torsoClearance(const TorsoCaps& t, const glm::vec3& rear, const glm::vec3& grip)
{
    float         least   = 1e9f;
    constexpr int samples = 9;
    for (int i = 0; i < samples; i++)
    {
        const glm::vec3 p = glm::mix(rear, grip, static_cast<float>(i) / (samples - 1));
        for (int c = 0; c < 4; c++)
        {
            least = za::min(least, geom::segmentDistance(p, t.a[c], t.b[c]) - t.r[c]);
        }
    }
    return least;
}

// The hand on the body (vr_flat_body_pose): where it stands for this look, from its shoulder. `local` is its pose at a
// level look, off its shoulder (forward, right, up: targetOffset). The arm turns about the shoulder by its share of the
// look, then the limits, each eased in so no look shows a corner: its hotspot within the free arm (the stance's), clear
// of the chest, clear of the eye, on the screen, within its own arm. The lean's turn of the upper body
// (vr_flat_lean_arms, vr_flat_lean_arms_pivot; his words 2026-11-09: "as we apply the torso rotation, we rotate and
// move the arms at the same time as the torso so that everything gets rotated/tilted with the torso as a pivot. Then we
// ensure that the weapons are still aiming at the right spot"). The arms and the guns are posed as he stands upright,
// then moved with the eye as one rigid body: the move that takes the upright eye to the leant one (vr_flatmove.cpp
// leanShift), turning about the level forward by the upper body's tilt -- at vr_flat_lean_arms_pivot 0 the view's own
// lean roll (the guns keep their place on the screen while the room tilts), else the eye's sideways move's angle that
// far under it (at vr_flat_lean_pivot's 30, the eye's own arc: 32 degrees at a full lean, the guns 17 degrees round on
// the screen) -- vr_flat_lean_arms of it. The guns then aim again from where their hands are (the crosshair's point:
// aimRotAtCrosshair, flatsight's aimAtPoint) and roll vr_flat_lean_gun_roll of the view's lean roll. Before it
// (agent/lean_pose), the shoulders came off the body leant from its hips, the hands off them unturned, and the drawn
// hands were turned round the eye by the view's roll on top: on the screen the lower gun went 2 down and 4 in, the
// upper 4 up.
constexpr float armsPivotMost = 120.f; // vr_flat_lean_arms_pivot's most

struct LeanRig
{
    bool      on{false};
    glm::vec3 shift{0.f}; // the eye's move (flatmove::leanShift)
    glm::vec3 eye{0.f};   // the leant head (the pose's s.head)
    glm::mat3 turn{1.f};

    // Where a point of the upright pose goes leant.
    [[nodiscard]] glm::vec3 operator()(const glm::vec3& p) const
    {
        return on ? eye + turn * (p - (eye - shift)) : p;
    }
};

[[nodiscard]] LeanRig leanRig(const hands::State& s, float yaw)
{
    LeanRig r;
    r.shift = flatmove::leanShift();
    if (r.shift == glm::vec3{0.f} && flatmove::leanRoll() == 0.f)
    {
        return r;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors({0.f, yaw, 0.f}, fwd, right, up);
    const float pivot = za::clamp(vr_flat_lean_arms_pivot.value, 0.f, armsPivotMost);
    const float tilt  = pivot >= 1.f ? za::asin(za::clamp(glm::dot(r.shift, right) / pivot, -1.f, 1.f))
                                     : glm::radians(flatmove::leanRoll());
    const float angle = tilt * za::clamp(vr_flat_lean_arms.value, 0.f, 1.f);
    // (Round the level forward, + to the right: the top goes the way he leans.)
    r.turn = glm::mat3_cast(glm::angleAxis(angle, fwd));
    r.eye  = s.head;
    r.on   = true;
    return r;
}

// (hipcrouch) Through the crouch key's ease the body the hands are posed against follows the eye's ease: the standing
// body and the fully crouched one, each off its own eye, blended by the crouch's share. The body's own crouch is not
// linear in the eye's drop: near its end the pelvis comes down on the squat's floor (avatar's solveTorso, squatZ) and
// the rest of the drop folds the trunk forward, which carried the shoulders 2.7 units forward and 1.6 up off the eye in
// the crouch's last five frames, and a hipfire or zoom-only gun with them (on the sights the sights' solve places the
// gun); the folding chest then pushed the super shotgun's stock (handOnBody's stock clearance) a unit forward in three
// frames. Standing, fully crouched, lying down, sliding and a bot's pose: the body as it is (false).
struct CrouchEnds
{
    float        r{0.f}; // the crouch's share
    hands::State stand;  // `s` stood up, and fully crouched
    hands::State low;
};

[[nodiscard]] bool crouchEnds(const hands::State& s, CrouchEnds& out)
{
    const float r = keyState().ratio;
    if (bot != nullptr || r <= 0.f || r >= 1.f || keyState().proneRatio > 0.f || flatmove::slideDrop() != 0.f ||
        avatar::slideIn())
    {
        return false;
    }
    const float span = za::max(0.f, za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f) + eyeLift()); // (crouchDrop's span)
    const float m2u  = units::metresToUnits();
    out.r            = r;
    out.stand        = s;
    out.low          = s;
    out.stand.head.z += span * r;
    out.stand.headHeight += span * r / m2u;
    out.low.head.z -= span * (1.f - r);
    out.low.headHeight -= span * (1.f - r) / m2u;
    return true;
}

// The torso's capsules (torsoCaps) as the crouch's share has them off the eye (crouchEnds).
[[nodiscard]] TorsoCaps torsoCapsEased(const hands::State& s)
{
    CrouchEnds e;
    if (!crouchEnds(s, e))
    {
        return torsoCaps(s);
    }
    const TorsoCaps up   = torsoCaps(e.stand);
    const TorsoCaps down = torsoCaps(e.low);
    TorsoCaps       out  = up;
    for (int c = 0; c < 4; c++)
    {
        out.a[c] = s.head + glm::mix(up.a[c] - e.stand.head, down.a[c] - e.low.head, e.r);
        out.b[c] = s.head + glm::mix(up.b[c] - e.stand.head, down.b[c] - e.low.head, e.r);
    }
    return out;
}

// The shoulders (avatar::restShoulders) as the crouch's share has them off the eye (crouchEnds).
void crouchEaseShoulders(const hands::State& s, glm::vec3 (&roots)[2])
{
    CrouchEnds e;
    if (!crouchEnds(s, e))
    {
        return;
    }
    const float         r     = e.r;
    const hands::State& stand = e.stand;
    const hands::State& low   = e.low;
    glm::vec3           up[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3           down[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    avatar::restShoulders(stand, up);
    avatar::restShoulders(low, down);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        roots[h] = s.head + glm::mix(up[h] - stand.head, down[h] - low.head, r);
    }
}

// `roots`: the shoulders, as `s` (the upright pose while leaning: leanRig turns the result) has them.
[[nodiscard]] glm::vec3 handOnBody(
    const hands::State& s,
    const glm::vec3 (&roots)[2],
    int              h,
    const glm::vec3& aim,
    const glm::vec3& local,
    const glm::vec3& eye,
    const glm::vec3& carry)
{
    glm::vec3 levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, aim.y, 0.f}, levelFwd, levelRight, levelUp);
    const float     side = h == HAND_OFF ? -1.f : 1.f;
    const glm::vec3 root = roots[h];
    const float     span = armSpan();

    const float turn = glm::radians(
        -aim.x * za::clamp(aim.x > 0.f ? vr_flat_arm_down.value : vr_flat_arm_up.value, 0.f, 1.5f));
    const float c = za::cos(turn), sn = za::sin(turn);
    const float lookOut = za::clamp(glm::abs(aim.x) / lookMost, 0.f, 1.f);
    const float armOut  = za::clamp(aim.x > 0.f ? vr_flat_arm_out_down.value : vr_flat_arm_out_up.value,
                                    -poseTweakMax,
                                    poseTweakMax);
    glm::vec3   off{local.x * c - local.z * sn,
                    local.y + side * armOut * lookOut * lookOut * (3.f - 2.f * lookOut),
                    local.x * sn + local.z * c};
    glm::vec3   p = root + levelFwd * off.x + levelRight * off.y + levelUp * off.z;

    // The stance: the hotspot the free hand is drawn on stays in that arm's reach, the gun drawn back along the view,
    // so it keeps its side of the screen and doesn't come across his face.
    glm::vec3   spot;
    const float stance   = flatsight::stanceSpot(h, spot);
    const auto  keepSpot = [&](bool backAlong)
    {
        if (stance <= 0.f)
        {
            return;
        }
        glm::vec3 vf, vr, vu;
        hands::angleVectors(aim, vf, vr, vu);
        // (From its rest shoulder, as the free hand's own need is measured: flatsight's armShare.)
        const glm::vec3 otherRoot = roots[1 - h];
        const float     keep      = span * za::clamp(vr_flat_keep_grip.value, 0.3f, 1.5f);
        // Across the view first, as far as keeps the most of the way back along it (the gun out at its side by the crouch, say)...
        glm::vec3       to        = p + axes(aim) * spot - otherRoot;
        const glm::vec3 acrossWay = to - vf * glm::dot(to, vf);
        const float     across    = glm::length(acrossWay);
        if (across > 1e-3f)
        {
            p -= acrossWay / across * (across - softBelow(across, keep * acrossKeep, keepEase * span)) * stance;
        }
        // ... then back along it (the first time only: again, after the chest's and the eye's limits, it brought the
        // stock into the chest on a look up).
        if (!backAlong)
        {
            return;
        }
        to                  = p + axes(aim) * spot - otherRoot;
        const float along   = glm::dot(to, vf);
        const float across2 = glm::dot(to, to) - along * along;
        const float most    = keep * keep > across2 ? za::sqrt(keep * keep - across2) : 0.f;
        p -= vf * (along - softBelow(along, most, keepEase * span)) * stance;
    };
    keepSpot(true);

    // Clear of the chest: ahead of the shoulder, while the hand is below it (a hand over the shoulder has no chest before it).
    const auto clearChest = [&]()
    {
        const glm::vec3 rel   = p - root;
        const float     ahead = glm::dot(rel, levelFwd);
        const float     below = za::clamp(1.f - glm::dot(rel, levelUp) / clearFadeAbove, 0.f, 1.f);
        const float     keep  = za::clamp(vr_flat_clear_chest.value, 0.f, clearMost);
        if (below > 0.f)
        {
            p += levelFwd * (softAbove(ahead, keep * below, clearEase) - ahead);
        }
    };
    clearChest();

    // Clear of the eye, and of the neck under his head (a look up takes the eye back over it).
    {
        const float     keep = za::clamp(vr_flat_clear_eye.value, 0.f, clearMost);
        const glm::vec3 v    = p - eye;
        const float     d    = glm::length(v);
        if (d > 1e-3f)
        {
            p = eye + v / d * softAbove(d, keep, eyeEase);
        }
        const float     m2w      = units::metresToUnits() * units::bodyScale();
        const glm::vec3 neckTop  = s.head + headLean(aim) - levelUp * (vr_body_eye_up.value * m2w);
        const float     z        = za::clamp(glm::dot(neckTop - p, levelUp), 0.f, neckLength * m2w);
        const glm::vec3 fromNeck = p - (neckTop - levelUp * z);
        const float     dn       = glm::length(fromNeck);
        if (dn > 1e-3f)
        {
            p += fromNeck / dn * (softAbove(dn, keep, eyeEase) - dn);
        }
    }

    // On the screen: forward enough along the view for how far it stands off the view's middle.
    {
        glm::vec3 vf, vr, vu;
        hands::angleVectors(aim, vf, vr, vu);
        const glm::vec3 v      = p - eye;
        const float     f      = glm::dot(v, vf);
        const float     across = glm::length(v - vf * f);
        const float     flat   = za::clamp(vr_flat_screen_angle.value, 20.f, 85.f);
        const float     cheek  = za::clamp(vr_flat_screen_angle_stance.value, 20.f, 85.f);
        const float     angle  = glm::radians(
            flat + (cheek - flat) * (flatsight::stancePistol() ? 0.f : flatsight::stanceShare(h)));
        const float low = across / glm::tan(angle);
        p += vf * (softAbove(f, low, screenEase) - f);
    }

    // The hotspot again: the chest, the eye and the screen push the gun forward and out, and crouched or looking straight down that
    // took the hotspot out of the free arm's reach (the hand let go). And the chest again after it (it brings the gun back).
    if (stance > 0.f)
    {
        keepSpot(false);
        clearChest();
    }

    // Within its own arm.
    {
        const glm::vec3 v = p - root;
        const float     d = glm::length(v);
        if (d > 1e-3f)
        {
            p = root + v / d * softBelow(d, span * za::clamp(vr_flat_keep_arm.value, 0.3f, 1.f), keepEase * span);
        }
    }

    // The stock out of the torso: Gun Out by look brings a long gun in across the chest (his -4 looking up and down, -2
    // crouched), and its rear went into the torso. The gun goes forward along the view as far as keeps its rear
    // vr_flat_clear_stock out, so it keeps its place across the screen (his look) and only comes a little forward: the
    // stock rests against the chest.
    glm::vec3   stock;
    const float stockKeep = za::clamp(vr_flat_clear_stock.value, 0.f, stockMost);
    if (stockKeep > 0.f && heldIn(h) >= 0 && flatsight::stockOff(h, stock))
    {
        const glm::mat3 view   = axes(aim);
        const glm::vec3 back   = view * stock;
        const TorsoCaps caps   = torsoCapsEased(s); // (hipcrouch: the chest as the crouch's share has it off the eye)
        const float     before = torsoClearance(caps, p + carry + back, p + carry);
        const float     want   = softAbove(before, stockKeep, stockEase);
        if (want > before + 1e-4f)
        {
            float lo = 0.f, hi = stockPushMost;
            for (int i = 0; i < 12; i++)
            {
                const float     mid                                   = 0.5f * (lo + hi);
                const glm::vec3 q                                     = p + carry + view[0] * mid;
                (torsoClearance(caps, q + back, q) >= want ? hi : lo) = mid;
            }
            p += view[0] * hi;
        }
    }
    return p;
}

} // namespace

float torsoGap(const hands::State& s, const glm::vec3& rear, const glm::vec3& hand)
{
    return active() && bodyPose() ? torsoClearance(torsoCaps(s), rear, hand) : 1e9f;
}

// An empty hand off walls and props (his notes 2026-11-08: the guard's fists went into them; a punch went through): back
// along its way to its shoulder (`root`) until its point, seen from the eye, is vr_flat_wall_margin and handRoom off them,
// as a held weapon goes back (flatsight's push back: handpose's traces, monsters not counted). A punch or a shove stops at
// the surface: only vr_flat_punch_wall_margin off it, at once, so the blow still meets the wall. Not a free hand beside
// the other's gun at rest (flatsight's freeOffWall and its grip). vr_flat_hand_collide 0, or Gun Against Walls off: none.
namespace
{
void handOffWall(hands::State& s, int h, const glm::vec3& root, float dt)
{
    const bool      acting = punching(h) || shoving(h);
    const glm::vec3 way    = root - s.pos[h];
    const float     len    = glm::length(way);
    const bool mine = vr_flat_gun_collide.value != 0.f && heldIn(h) < 0 && (acting || heldIn(1 - h) < 0) && len > 0.01f;
    fs().wallDepth[h] = 0.f;
    if (!mine)
    {
        fs().wallBack[h] = 0.f;
        return;
    }
    // (A punch's margin may be negative: that far into the surface, its bite: stopped on it, the fist's blow line never
    // reached the wall and QC's wall rule had no blow to land.)
    const float punchMargin = za::clamp(vr_flat_punch_wall_margin.value, -handMarginMax, handMarginMax);
    const float margin      = acting ? za::max(0.f, punchMargin)
                                     : za::clamp(vr_flat_wall_margin.value, 0.f, handMarginMax) + handRoom;
    const float bite        = acting ? za::max(0.f, -punchMargin) : 0.f;
    // (A punch or a shove stops on the floor and a ceiling as on a wall: crouched and aiming down, a jab went through
    // the floor, his words 2026-11-28; a hand at rest only walls, as before.)
    const auto depthOf = [acting](const glm::vec3& eye, const glm::vec3& p, float m)
    { return acting ? handpose::pointSurfaceDepth(eye, p, m) : handpose::pointWallDepth(eye, p, m); };
    const auto depthAt = [&](float t) { return depthOf(s.head, s.pos[h] + way * t, margin); };
    float      need    = 0.f;
    fs().wallDepth[h]  = depthAt(0.f);
    if (fs().wallDepth[h] > 0.f)
    {
        float lo = 0.f, hi = 1.f;
        if (depthAt(1.f) <= 0.f)
        {
            for (int i = 0; i < handOffHalvings; i++)
            {
                const float mid                = 0.5f * (lo + hi);
                (depthAt(mid) > 0.f ? lo : hi) = mid;
            }
        }
        need = za::max(0.f, hi * len - bite);
    }
    // (Back at once; out eased, from the pose's first making each frame: the move's and the view's remakes keep it.)
    if (need >= fs().wallBack[h] || acting)
    {
        fs().wallBack[h] = need;
    }
    else if (dt > 0.f)
    {
        fs().wallBack[h] += (need - fs().wallBack[h]) * ease(handBackOut, dt);
    }
    const glm::vec3 from = s.pos[h];
    s.pos[h] += way * (za::min(fs().wallBack[h], len) / len);
    // (wallpull) Round its shoulder, out and down, not onto it: flatsight::shoulderBend (vrtutorial's ladder top: both
    // hands went to 3.2 units off their shoulders, the elbows 5 units in a frame).
    const float keep = flatsight::shoulderKeep();
    if (keep > 0.f && fs().wallBack[h] > 0.f)
    {
        const glm::vec3 wayN = way / len;
        const glm::vec3 out  = flatsight::bendWay(wayN, s.head, root);
        s.pos[h] += out * flatsight::shoulderBend(from, s.pos[h], root, wayN, out, keep);
    }
    // The tests' probe (vr_flatplay_debug 2): how deep the pose had the hand (its margin in), how far back it went, and
    // how deep its point is now (0: clear of the surface; its margin not counted), each frame it met a wall.
    if (vr_flatplay_debug.value >= 2 && dt > 0.f && (fs().wallDepth[h] > 0.f || fs().wallBack[h] > 0.f))
    {
        Con_Printf("flatwall: %s hand t %.3f %s in %.2f back %.2f now %.2f\n",
                   h == HAND_MAIN ? "main" : "off",
                   vr_gametime,
                   punching(h)  ? "punch"
                   : shoving(h) ? "shove"
                                : "rest",
                   fs().wallDepth[h],
                   fs().wallBack[h],
                   depthOf(s.head, s.pos[h], 0.f));
    }
}
} // namespace

float stockBackMost(const hands::State& s, int h, const glm::vec3& way, float most, float keepAsked)
{
    glm::vec3   stock;
    const float clear = za::clamp(vr_flat_clear_stock.value, 0.f, stockMost);
    if (most <= 0.f || clear <= 0.f || !active() || !bodyPose() || heldIn(h) < 0 || !flatsight::stockOff(h, stock))
    {
        return most;
    }
    const float     keep = keepAsked < 0.f ? clear : za::min(keepAsked, clear);
    const glm::vec3 back = axes(geom::vec(cl.viewangles)) * stock;
    const TorsoCaps caps = torsoCaps(s);
    const float     want = za::min(keep, torsoClearance(caps, s.pos[h] + back, s.pos[h]));
    const glm::vec3 far  = s.pos[h] + way * most;
    if (torsoClearance(caps, far + back, far) >= want)
    {
        return most;
    }
    float lo = 0.f, hi = most;
    for (int i = 0; i < 12; i++)
    {
        const float     mid                                   = 0.5f * (lo + hi);
        const glm::vec3 q                                     = s.pos[h] + way * mid;
        (torsoClearance(caps, q + back, q) >= want ? lo : hi) = mid;
    }
    return lo;
}

namespace
{

// vr_flat_melee_probe (the tests, flatmelee_test.sh): each hand's punch, overhead swing and shove measured on the final
// pose (after the ironsight's grip and the reload: what the game gets), one "flatmelee:" line as it ends. The hand's most
// over the eye; the weapon's (the hand's forward) most up and down off the view's level (degrees); at full push, the palm
// facing the target (its normal: the hand's right turned in, as on a grip; cosine) and the fingers up (cosine); the view's
// tilt (meleeViewTilt) at its most each way; whether the other hand was in a punch at the same time.
struct MeleeProbe
{
    bool  on{false};
    bool  running[2]{false, false};
    bool  shove[2]{false, false};
    int   frames[2]{0, 0};
    float overEye[2]{-1e9f, -1e9f};
    float up[2]{-90.f, -90.f};
    float down[2]{90.f, 90.f};
    float palm[2]{-1.f, -1.f};
    float fingers[2]{-1.f, -1.f};
    float pitchLo[2]{0.f, 0.f};
    float pitchHi[2]{0.f, 0.f};
    float roll[2]{0.f, 0.f};
    float off[2]{-1.f, -1.f}; // a punch's or swing's hand at its end (its held reach): how far beside the crosshair's ray (units)
    float     at[2]{-1.f, -1.f}; // and how far from the ray, up and down too: off the crosshair on the screen (units)
    glm::vec3 start[2]{};        // the hand off the eye as it began
    glm::vec3 wound[2]{}; // at the windup's held top, off where it began: the view's back, up, out to its own side (units)
    float tip[2]{0.f, 0.f}; // a thrust's line at the strike's held end: degrees over the view's level (negative: down)
    bool  overlap[2]{false, false};
    int   lines{0};
};
MeleeProbe meleeProbe; // seat-shared: a probe's own (vr_flat_melee_probe: one at a time)

void probeMelee(const hands::State& s, const glm::vec3& aim, const glm::vec3& eye, const glm::vec3& viewUp)
{
    MeleeProbe& p = meleeProbe;
    if (!p.on)
    {
        return;
    }
    glm::vec3 org, dir;
    crosshairRay(s, aim, org, dir);
    const glm::vec3 tilt = meleeViewTilt();
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const glm::vec3 aimPoint = meleeAimPoint(s, aim, shoulder(s, h), !shoving(h)) +
                                   viewUp * za::clamp(vr_flat_shove_aim_up.value, -24.f, 24.f);
        const bool      acting   = punching(h) || shoving(h);
        if (acting && !p.running[h])
        {
            p.running[h] = true;
            p.shove[h]   = shoving(h);
            p.frames[h]  = 0;
            p.overEye[h] = -1e9f;
            p.up[h]      = -90.f;
            p.down[h]    = 90.f;
            p.palm[h] = p.fingers[h] = -1.f;
            p.pitchLo[h] = p.pitchHi[h] = p.roll[h] = 0.f;
            p.overlap[h]                            = false;
            p.off[h]                                = -1.f;
            p.at[h]                                 = -1.f;
            p.start[h]                              = s.pos[h] - eye;
            p.wound[h]                              = glm::vec3{0.f};
            p.tip[h]                                = 0.f;
        }
        if (p.running[h] && acting)
        {
            // (The windup's top, held: where the hand is off where it began, the view's back / up / out: flatmelee4's
            // check that the windup goes as far as its tunables say.)
            if (!p.shove[h] && punching(h) && (fs().punchThrust[h] || fs().punchOverhead[h]))
            {
                const double      t  = vr_gametime - fs().punchAt[h];
                const SwingTimes  w  = swingTimes(swingSet(h));
                const ThrustTimes tw = thrustTimesOf(h);
                const double a = fs().punchThrust[h] ? tw.wind : w.wind, b = a + (fs().punchThrust[h] ? tw.hold : w.top);
                if (t >= a && t <= b)
                {
                    const glm::vec3 d    = s.pos[h] - eye - p.start[h];
                    const glm::vec3 side = glm::normalize(glm::cross(dir, viewUp)) * (h == HAND_OFF ? -1.f : 1.f);
                    p.wound[h]           = {-glm::dot(d, dir), glm::dot(d, viewUp), glm::dot(d, side)};
                }
            }
            glm::vec3 f, r, u;
            hands::angleVectors(s.rot[h], f, r, u);
            const float elev = glm::degrees(za::asin(za::clamp(glm::dot(f, viewUp), -1.f, 1.f)));
            p.frames[h]++;
            p.overEye[h] = za::max(p.overEye[h], glm::dot(s.pos[h] - eye, viewUp));
            p.up[h]      = za::max(p.up[h], elev);
            p.down[h]    = za::min(p.down[h], elev);
            if (p.shove[h] && shovePhase(h).out >= 0.999f)
            {
                const glm::vec3 palmNormal = h == HAND_MAIN ? -r : r;
                const glm::vec3 to         = aimPoint - s.pos[h];
                p.palm[h] = za::max(p.palm[h], glm::length(to) > 0.001f ? glm::dot(palmNormal, glm::normalize(to)) : 0.f);
                p.fingers[h] = za::max(p.fingers[h], glm::dot(f, viewUp));
            }
            // (At the blow's end, held: beside the ray, its up and down left out. The swing's end is under the ray by
            // vr_flat_swing_end_down, and the fist's keeps near its own height.)
            if (!p.shove[h] && punching(h))
            {
                const double      t    = vr_gametime - fs().punchAt[h];
                const SwingTimes  w    = swingTimes(swingSet(h));
                const ThrustTimes tw   = thrustTimesOf(h);
                const double      from = fs().punchThrust[h]     ? tw.wind + tw.hold + tw.strike
                                         : fs().punchOverhead[h] ? w.wind + w.top + w.strike
                                                                 : punchWind + punchStrike;
                const double      to   = from + (fs().punchThrust[h]     ? tw.dwell
                                                 : fs().punchOverhead[h] ? w.dwell
                                                                         : punchDwell);
                if (t >= from && t <= to)
                {
                    glm::vec3 d = s.pos[h] - org;
                    d -= dir * glm::dot(d, dir);
                    d -= viewUp * glm::dot(d, viewUp);
                    p.off[h]                = za::max(p.off[h], glm::length(d));
                    const glm::vec3 fromRay = s.pos[h] - org - dir * glm::dot(s.pos[h] - org, dir);
                    p.at[h]                 = za::max(p.at[h], glm::length(fromRay));
                    if (fs().punchThrust[h])
                    {
                        p.tip[h] = glm::degrees(za::asin(za::clamp(glm::dot(fs().thrustWay[h], viewUp), -1.f, 1.f)));
                    }
                }
            }
            p.pitchLo[h] = za::min(p.pitchLo[h], tilt.x);
            p.pitchHi[h] = za::max(p.pitchHi[h], tilt.x);
            p.roll[h]    = za::fabs(tilt.z) > za::fabs(p.roll[h]) ? tilt.z : p.roll[h];
            p.overlap[h] = p.overlap[h] || (!p.shove[h] && punching(1 - h) && !drawingBack(1 - h) && !drawingBack(h));
        }
        else if (p.running[h])
        {
            p.running[h] = false;
            p.lines++;
            // (Short: a console line wraps past its width, and the tests read it whole.)
            Con_Printf("flatmelee: %s %s: n %d eye %.1f up %.0f dn %.0f palm %.2f fing %.2f vp %.2f %.2f roll %.2f both %d off %.1f ray %.1f\n",
                       h == HAND_MAIN ? "main" : "off",
                       p.shove[h]              ? (fs().shoveBoth ? "shove both" : "shove")
                       : fs().punchThrust[h]   ? "thrust"
                       : fs().punchTwoFist[h]  ? "overhand both"
                       : fs().punchOverhand[h] ? "overhand"
                       : fs().punchOverhead[h] ? "swing"
                                               : "punch",
                       p.frames[h],
                       static_cast<double>(p.overEye[h]),
                       static_cast<double>(p.up[h]),
                       static_cast<double>(p.down[h]),
                       static_cast<double>(p.palm[h]),
                       static_cast<double>(p.fingers[h]),
                       static_cast<double>(p.pitchLo[h]),
                       static_cast<double>(p.pitchHi[h]),
                       static_cast<double>(p.roll[h]),
                       p.overlap[h] ? 1 : 0,
                       static_cast<double>(p.off[h]),
                       static_cast<double>(p.at[h]));
            if (fs().punchThrust[h] || fs().punchOverhead[h])
            {
                Con_Printf("flatwindup: %s %s: back %.1f up %.1f out %.1f tip %.1f\n",
                           h == HAND_MAIN ? "main" : "off",
                           fs().punchThrust[h]     ? "thrust"
                           : fs().punchOverhand[h] ? "overhand"
                                                   : "swing",
                           static_cast<double>(p.wound[h].x),
                           static_cast<double>(p.wound[h].y),
                           static_cast<double>(p.wound[h].z),
                           static_cast<double>(p.tip[h]));
            }
        }
    }
}

} // namespace

// vr_flat_melee_probe [0|1|done]: the probe on (1, or no argument) or off; `done` prints how many lines it gave, the
// tests' end.
void meleeProbe_f()
{
    const char* a = Cmd_Argc() > 1 ? Cmd_Argv(1) : "1";
    if (!q_strcasecmp(a, "done"))
    {
        Con_Printf("flatmelee: done, %d lines\n", meleeProbe.lines);
        return;
    }
    meleeProbe    = MeleeProbe{};
    meleeProbe.on = Q_atoi(a) != 0;
    Con_Printf("flatmelee: probe %s\n", meleeProbe.on ? "on" : "off");
}

// The shove's fast smoothing (vr_flat_shove_smooth; his note 2026-11-10, "Yes, please add some fast smoothing"): the
// push moved the hand up to 25 units in a frame (measured at 72 fps, a gun's free hand off its grip and a melee
// weapon's alike). Each shoving hand's place, in the body's level frame off the head (so a mouse turn isn't smoothed),
// follows the pose made 95% of the way in vr_flat_shove_smooth (an exponential follow on the game clock, the same at
// any frame rate), from the frame the shove starts until the hand has caught up after it ends (critically damped: its
// speed eased too). The shove's clock, its landing (QC's, sent on its own time) and its parts' times are unchanged: the
// hand trails them by about a third of the smoothing. Last over the pose (the grips', the swap's and the grenade's
// places included), before the melee probe: the game gets the smoothed hand.
void smoothShove(hands::State& s, const glm::vec3& aim)
{
    const float T = za::clamp(vr_flat_shove_smooth.value, 0.f, 0.3f);
    glm::vec3   f, r, u;
    hands::angleVectors({0.f, aim.y, 0.f}, f, r, u);
    const auto toLocal = [&](const glm::vec3& p)
    {
        const glm::vec3 d = p - s.head;
        return glm::vec3{glm::dot(d, f), glm::dot(d, r), glm::dot(d, u)};
    };
    const bool newFrame = fs().smoothAt != vr_gametime;
    if (newFrame)
    {
        fs().smoothDt         = za::clamp(static_cast<float>(vr_gametime - fs().smoothAt), 0.f, 0.1f);
        fs().smoothAt         = vr_gametime;
        fs().smoothFrom[0]    = fs().smoothOut[0];
        fs().smoothFrom[1]    = fs().smoothOut[1];
        fs().smoothVelFrom[0] = fs().smoothVel[0];
        fs().smoothVelFrom[1] = fs().smoothVel[1];
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const glm::vec3 target = toLocal(s.pos[h]);
        if (T <= 0.f || !(shoving(h) || fs().smoothOn[h]))
        {
            fs().smoothOut[h] = target;
            fs().smoothVel[h] = glm::vec3{0.f};
            fs().smoothOn[h]  = false;
            continue;
        }
        // A critically damped follow (the hand's speed eased as well as its place: a plain exponential one still took
        // the push's whole speed at once), stable at any frame time: 95% of a step in T, its own time 2.37 times less.
        const float     omega  = 2.f / (T / 2.37f);
        const float     x      = omega * fs().smoothDt;
        const float     decay  = 1.f / (1.f + x + 0.48f * x * x + 0.235f * x * x * x);
        const glm::vec3 change = fs().smoothFrom[h] - target;
        const glm::vec3 temp   = (fs().smoothVelFrom[h] + omega * change) * fs().smoothDt;
        fs().smoothVel[h]      = (fs().smoothVelFrom[h] - omega * temp) * decay;
        const glm::vec3 out    = target + (change + temp) * decay;
        fs().smoothOut[h]      = out;
        if (newFrame)
        {
            fs().smoothOn[h] = shoving(h) || glm::distance(out, target) > 0.05f || glm::length(fs().smoothVel[h]) > 1.f;
        }
        s.pos[h] = s.head + f * out.x + r * out.y + u * out.z;
    }
}

void poseHands(hands::State& s, const glm::vec3& aim)
{
    // Made at the frame's start, again for the move and again for the view (hands::relatch): the same frame's poses
    // differ only by the view's turn and the player's move since. The easing steps once a frame.
    double dt     = fs().lastTime > -1e8 ? vr_gametime - fs().lastTime : 0.0;
    fs().lastTime = vr_gametime;
    dt            = za::clamp(dt, 0.0, 0.1);

    // The flat branch turns the body to the view the same way; a long gun's stance turns it off the view (the view
    // stays). Sliding (vr_flatmove.cpp; his words 2026-11-08): no stance turn (the leant-back trunk turned off the view
    // bent the legs), eased out over vr_flat_slide_turn_time; and with vr_flat_slide_legs the hips and legs face the
    // slide's way, the chest turned back to the view (trunkTwist), at most vr_flat_slide_legs_twist off it.
    s.bodyYaw = slide::legsTurnStep(slideTurn(),
                                    flatmove::slidePose(),
                                    vr_flat_slide_legs.value != 0.f,
                                    aim.y,
                                    flatsight::stanceYaw(),
                                    glm::vec2{cl.velocity[0], cl.velocity[1]},
                                    dt);

    const float reach = za::clamp(vr_flat_reach.value, 0.25f, 3.f);

    // Leaning: the hands are posed as he stands upright (`upright`: the head back where the lean took it from, the body
    // unleant) and turned with the upper body (leanRig).
    QVR_TRACY_SCOPE(zoneFlatPoseRig, "flat pose: rig");
    LeanRig    rig     = leanRig(s, aim.y);
    const bool leaning = rig.on;
    const bool onBody  = bodyPose();
    // Sliding: the same (vr_flat_slide_arms), the arms posed as he crouches -- at the crouch's eye, the slide's lean
    // back and its neck back taken out of the body they stand on (avatar::SlideOff), the stance's turn the slide eases
    // out of the trunk given back -- then moved down with the eye by the slide's drop (vr_flat_slide_drop), no turn;
    // the guns aim from there as ever. Before it (2026-11-10) the shoulders came off the leant-back trunk: two guns 6
    // units nearer the eye and 2 higher, the shotgun 2 higher, Gun Down / Out Slide's 6 and 2 putting them back down:
    // the guns jammed at the face, low. (Posed at the slide's lower eye instead, the crouched trunk tilts further
    // forward: the guns 3 higher and 4 further out.) (Whenever the body has any of the slide in it: easing out after
    // the slide too.)
    const bool  unslide = onBody && avatar::slideIn();
    const float slid    = unslide ? geom::smooth01(slideTurn().lin) : 0.f;
    if (unslide && !rig.on)
    {
        rig.on  = true;
        rig.eye = s.head;
    }
    if (unslide)
    {
        rig.shift.z -= flatmove::slideDrop();
    }
    hands::State unleant;
    if (rig.on)
    {
        unleant = s;
        unleant.head -= rig.shift;
        unleant.headHeight -= rig.shift.z / units::metresToUnits();
    }
    if (leaning)
    {
        unleant.lean     = glm::vec3{0.f};
        unleant.leanHold = 0.f;
    }
    if (unslide)
    {
        unleant.bodyYaw += flatsight::stanceYaw() * slid;
    }
    const hands::State& upright = rig.on || unslide ? unleant : s;
    avatar::SlideOff    slideOff(unslide); // (to the hands' loop's end: slideOff.end())

    // The arms' joints as the body stands this frame: the chest's share and the crouch in them, the stance's turn just made.
    fs().shouldersKnown = onBody;
    glm::vec3 roots[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // upright
    if (onBody)
    {
        QVR_TRACY_CALL("flat pose: rest shoulders", avatar::restShoulders(upright, roots));
        crouchEaseShoulders(upright, roots);
        // (Lying down, the body hangs vr_flat_prone_neck_drop lower than the view, its shoulders with it: the poses are
        // made off where they were, up by as much, so the gun stays where the eye's poses put it, clear of the floor;
        // the drawn arms reach up to it from the lower shoulders.)
        const float lift = proneNeckDrop() * proneShare();
        for (int h = 0; h < HAND_COUNT; h++)
        {
            roots[h].z += lift;
            fs().shoulders[h] = rig(roots[h]);
        }
    }
    fs().levelShouldersKnown = onBody && flatswap::busy();
    if (fs().levelShouldersKnown)
    {
        // (The hand swap's guard plays the same against the view at any pitch: off the shoulders of a level look.)
        hands::State levelLook = upright;
        levelLook.headAngles.x = 0.f;
        glm::vec3 levelRoots[2]{glm::vec3{0.f}, glm::vec3{0.f}};
        avatar::restShoulders(levelLook, levelRoots);
        const float lift = proneNeckDrop() * proneShare();
        for (int h = 0; h < HAND_COUNT; h++)
        {
            levelRoots[h].z += lift;
            fs().levelShoulders[h] = rig(levelRoots[h]);
        }
    }

    // The frame the hands are placed in: the view's way and roll, its up and down held to vr_flat_pose_pitch degrees.
    // The anchor the flat hands are built on does not tip with the head (hands::bodyAnchor, vr_hands.cpp) while the
    // body the arms hang from does (avatar::solveTorso, vr_avatar.cpp): a look straight up or down carries the hands
    // past where the anchor is, so the arms are asked for what they do not have. Held to a pitch, they stay in the arc
    // the arms sweep; the hands still turn with the view (90 places them as before).
    const float     posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    const glm::vec3 placeAngles{za::clamp(aim.x, -posePitch, posePitch), aim.y, aim.z};

    glm::vec3 fwd, right, up;
    hands::angleVectors(placeAngles, fwd, right, up);

    const bool mainHolds = heldIn(HAND_MAIN) >= 0;
    const bool offHolds  = heldIn(HAND_OFF) >= 0;
    fs().dualT += ((mainHolds && offHolds ? 1.f : 0.f) - fs().dualT) *
                  (dt > 0.0 ? ease(handEase, static_cast<float>(dt)) : 0.f);

    // The eye's nudge (vr_flat_cam_*) carries the hands: the drawn hands stay where they are on the screen, and these are
    // the drawn hands, so the muzzle the shots go from is the one he sees, and it stands where the crosshair's ray is read.
    // (On the body: the nudge alone. The neck's turn moves the eye off a body that stays, and the hands are on the body.)
    const bool      ownView = viewIsHisOwn(s);
    const glm::vec3 nudge   = ownView ? (onBody ? camNudgeWorld(aim) : camShiftWorld(aim)) : glm::vec3{0.f};
    const glm::vec3 eye     = ownView ? s.head + camShiftWorld(aim) + glm::vec3{0.f, 0.f, terrainCameraDrop()} : s.head;
    glm::vec3       viewFwd, viewRight, viewUp;
    hands::angleVectors(aim, viewFwd, viewRight, viewUp);

    // Swimming (vr_flatswim.cpp): the stroke's cycle, once a frame; the player's own hands only (not a bot's: poseBot).
    const bool swims = bot == nullptr;
    if (swims && dt > 0.0)
    {
        flatswim::step(static_cast<float>(dt), aim);
    }
    // The crossed-arms guard's share (both hands empty, the right button: vr_flat_fist_guard_*), once a frame.
    if (bot == nullptr && dt > 0.0)
    {
        stepFistGuard(static_cast<float>(dt));
    }

    QVR_TRACY_SCOPE(zoneFlatPoseHands, "flat pose: hands");
    for (int h = 0; h < HAND_COUNT; h++)
    {
        // Where the hand sits off its shoulder, in the view's frame: locked to the view. The looks (the sway, the bob,
        // a turn's lag) are the drawn hands' only (drawnOffset): the game's hands, and the shots, stay on the
        // crosshair. (E's grab poses its hand over all of this: flatfgrab::apply below.)
        const glm::vec3 rest = targetOffset(h, reach, h == HAND_OFF ? mainHolds : offHolds, aim.x);
        // (reloadstudio6: a gun the procedural reload poses takes its place at once, as its turn does (drawnOffset): the
        // stance it lets go on an Eject key eases with the key, flatprocreload::stanceLeave, as the Reload Studio shows it.)
        if (!fs().localSeen[h] || (bot == nullptr && flatprocreload::posesGun(h)))
        {
            fs().local[h]     = rest;
            fs().localSeen[h] = true;
        }
        else
        {
            // (hipcrouch) What the crouch's share changed of the rest since the pose before is carried at once (the
            // share moves between a frame's poses, after its eased step): the share is eased already, and eased again
            // here the crouched pose's offsets lagged the eye (the gun still rising 0.4 units 20 frames after a
            // crouch's end, a unit behind it standing up).
            if (bot == nullptr && fs().localRatio[h] != keyState().ratio)
            {
                fs().local[h] += rest -
                                 restAtRatio(h, reach, h == HAND_OFF ? mainHolds : offHolds, aim.x, fs().localRatio[h]);
            }
            if (dt > 0.0)
            {
                fs().local[h] += (rest - fs().local[h]) * ease(handEase, static_cast<float>(dt));
            }
        }
        if (bot == nullptr)
        {
            fs().localRatio[h] = keyState().ratio;
        }
        // The punch is not eased. Its own phases (chambered, thrown, drawn back) are its motion, and the game's melee
        // rules ask the striking hand for vr_melee_speed (3.2 m/s, a weapon's swing 1.25 times that, twice that for a
        // full blow): eased toward the punch's own target at handEase the hand never gets there, and the punch lands as
        // a shove with no blow in it. Where a hand sits and what E reaches for are eased, as they were.
        const float     sideOf = h == HAND_OFF ? -1.f : 1.f;
        const glm::vec3 fromAnchor{anchorFromShoulder.x, anchorFromShoulder.y * sideOf, anchorFromShoulder.z};
        const glm::vec3 restOld = rest - fromAnchor; // the numbers off the old anchor: the punch's, and vr_flat_body_pose 0's
        // A punch is the melee rules' to judge, a real blow (vr_handsource.hpp: an action); the rest of the pose is made
        // up, the shove's push too (its blow is the game's own: VR_FlatShove), and no gesture reads it.
        // (A weapon's overhead swing: not its windup, unless vr_flat_swing_wind_strikes. The raise went up through a knight
        // 20 to 26 units ahead and landed a weak blow there, x0.5 to x0.8, which knocked it out of the strike's way: the
        // raised-behind-the-head swing then did 11 to 24 damage, not 70, 2026-11-11.)
        // (V's two-fisted blow, vr_flat_overhand_both: one hit, the main fist's for both; the off fist's motion strikes
        // nothing, and the move says the main hand's blow is both fists', QC VR_HandTwoFisted.)
        if (punching(h) && fs().punchTwoFist[h] && h == HAND_OFF)
        {
            handsource::mark(h, handsource::Source::Synthesized, "two-fisted blow's other fist");
        }
        else if (punching(h) && fs().punchOverhead[h] && vr_flat_swing_wind_strikes.value == 0.f &&
                 vr_gametime - fs().punchAt[h] < static_cast<double>(swingTimes(swingSet(h)).wind))
        {
            handsource::mark(h, handsource::Source::Synthesized, "swing windup");
        }
        else if (punching(h) && fs().punchThrust[h] && !thrustStrikes(h))
        {
            // (A spear thrust: only its strike and the hold after it are the blow; drawn back along the pole, the butt
            // went back through what stood behind and the way back read as a second, backward stab.)
            handsource::mark(h, handsource::Source::Synthesized, "thrust windup / way back");
        }
        else if (punching(h))
        {
            handsource::mark(h, handsource::Source::Action, fs().punchTwoFist[h] ? "two-fisted blow" : "punch");
            if (fs().punchTwoFist[h])
            {
                handsource::twoFisted();
            }
        }
        if (shovePassesBodies(h))
        {
            handsource::passBodies(h); // (the shove's hands on their way back: vr_flat_shove_pass_bodies)
        }
        // What the crosshair is on, off this shoulder in the frame the hands are placed in: the punch and the shove go there.
        glm::vec3 target{0.f};
        glm::vec3 aimPoint{0.f}; // (and that point itself)
        if (punching(h) || shoving(h))
        {
            aimPoint = meleeAimPoint(s, aim, shoulder(s, h) + nudge, punching(h), nullptr, swingLunge(h), swingTip(h), swingBite(h));
            // (ropes3: a weapon's swing hanging on a rope goes for that rope, a side chop: ropeSwingAim)
            glm::vec3 ropeCut;
            fs().ropeChop[h] = punching(h) && fs().punchOverhead[h] && ropeSwingAim(h, s, aim, ropeCut);
            if (fs().ropeChop[h])
            {
                // (level, whatever the look: the rope hangs down)
                glm::vec3 levelFwd, levelRight, levelUp;
                hands::angleVectors({0.f, aim.y, 0.f}, levelFwd, levelRight, levelUp);
                aimPoint        = ropeCut;
                fs().ropeTop[h] = ropeCut + levelRight * (sideOf * ropeChopWide) + levelUp * ropeChopRise -
                                  levelFwd * ropeChopBack;
                fs().ropeEnd[h] = ropeCut - levelRight * (sideOf * ropeChopWide) - levelFwd * ropeChopBack;
            }
            const glm::vec3 at = aimPoint - (shoulder(s, h) + nudge);
            target             = {glm::dot(at, fwd), glm::dot(at, right), glm::dot(at, up)};
        }
        // (A prop in the fist punches from the guard it is held in, off the shoulder as the target is: the guard's pose
        // below puts the hand there, the punch's way on top of it.)
        const glm::vec3 punchRest = propInFist(h) ? glm::vec3{poseNum(vr_flat_guard_fwd),
                                                              sideOf * poseNum(vr_flat_guard_out),
                                                              -poseNum(vr_flat_guard_down)} *
                                                        armSpan()
                                                  : restOld;
        // Where the hand rests (world), the swing on top of it: the punch's or the shove's.
        glm::vec3 base;
        if (onBody)
        {
            const glm::vec3 gunView = heldIn(h) < 0
                                          ? glm::vec3{0.f}
                                          : viewFwd * za::clamp(vr_flat_gun_view_fwd.value, -poseTweakMax, poseTweakMax) +
                                                viewRight *
                                                    za::clamp(vr_flat_gun_view_right.value, -poseTweakMax, poseTweakMax) +
                                                viewUp * za::clamp(vr_flat_gun_view_up.value, -poseTweakMax, poseTweakMax);
            // (The nudge and the gun's own view offsets carry the hand after the body's limits: the stock's is measured with them.
            // Leaning, posed upright and turned with the body; a punch's or a shove's swing after it, on the crosshair's point.)
            base = rig(handOnBody(upright, roots, h, aim, fs().local[h], eye - rig.shift, nudge + gunView) + nudge + gunView);
        }
        else
        {
            const glm::vec3 still = fs().local[h] - fromAnchor;
            base                  = rig(shoulder(upright, h) + nudge + fwd * still.x + right * still.y + up * still.z);
        }
        // A jab (both fists: flatpunch) ends on the crosshair's ray, into what it hits (meleeAimPoint's jabFrom): its target
        // measured from where the hand really rests, not from the shoulder by the rest pose's numbers (the body pose's hand
        // sits elsewhere: off the shoulder's target, the fist rose 12 units over the eye, 13 from the point).
        glm::vec3 punchTarget = target;
        if (punching(h) && fistsJab())
        {
            const glm::vec3 d = meleeAimPoint(s, aim, shoulder(s, h) + nudge, true, &base) - base;
            punchTarget       = punchRest + glm::vec3{glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)};
        }
        const glm::vec3 swing = punchSwing(h, punchRest, punchTarget) - punchRest + shoveOffset(h, target - restOld);
        const glm::vec3 off   = onBody ? fs().local[h] + swing : fs().local[h] - fromAnchor + swing;
        s.pos[h]              = base + fwd * swing.x + right * swing.y + up * swing.z;
        // (Leaning, the hand's turn rolled vr_flat_lean_gun_roll of the view's lean roll: aimed again from where the turn took it.)
        s.rot[h] = aimRotAtCrosshair(aim + glm::vec3{0.f, 0.f, gunRoll(h)}, h);
        s.rot[h].z += vr_fakevr_handroll.value;
        const glm::vec3 aimRot = s.rot[h]; // (V's overhand fist turns from this, not from the hanging hand's rest)
        // A melee weapon is always held turned out (vr_flat_melee_hold_yaw) and rolled (_hold_roll; his notes
        // 2026-11-10); its swing turns from there.
        if (meleeIn(h))
        {
            s.rot[h] = turnedHand(s.rot[h],
                                  {0.f,
                                   za::clamp(vr_flat_melee_hold_yaw.value, -90.f, 90.f),
                                   za::clamp(vr_flat_melee_hold_roll.value, -90.f, 90.f)},
                                  sideOf);
        }

        // The two-handed melee stance (vr_flat_melee_2h_*: the other hand empty), over the hold; the guard and a swing go from it.
        if (dt > 0.0)
        {
            stepTwoHand(s, h, static_cast<float>(dt));
        }
        twoHandPose(s, h, fwd, right, up);
        polePose(s, h, fwd, right, up, aim);

        // The melee parry's guard (vr_flat_parry_*: the right mouse button held), over the hold; a swing goes from it.
        // (Held in two hands: vr_flat_melee_2h_parry_* over it.)
        if (dt > 0.0)
        {
            stepParry(h, static_cast<float>(dt));
        }
        parryPose(s, h, shoulder(s, h) + nudge, eye, fwd, right, up, aim.y);
        twoHandParryPose(s, h, fwd, right, up);
        // The guard's bash (vr_flat_bash_*: the fire button in it), the guard pushed out over it; the guard's blade
        // grip's share (vr_flat_parry_blade: the free hand carried onto the blade by bladePin, from vr_flatsight.cpp).
        bashPose(s, h, shoulder(s, h) + nudge, fwd);
        if (dt > 0.0)
        {
            stepBlade(h, static_cast<float>(dt));
        }
        // Up (half way in and still asked for): the server parries any melee blow from in front with it, whatever its way
        // (QC VR_Parry_FlatGuard, vr_flat_parry_cone; his notes 2026-11-10: the directional parry is the headset's).
        if (fs().parryWant[h] && (meleeIn(h) || poleParries(h)) && parryShare(h) >= 0.5f)
        {
            handsource::guarding(h);
        }

        // A flipped grip's hand held overhead (vr_flat_revgrip_<family>_*), before the swing and thrust so both start
        // from it rather than shifting the strike's endpoint back/up behind the target.
        revGripPose(s, h, fwd, right, up);

        // A weapon's overhead swing (vr_flat_swing): its own way round the shoulder from where the hand is posed, the
        // weapon turned up over the head and down through the strike (overheadSwing). (A prop's in the fist: below,
        // from the guard it is held in, which stays its rest all through.)
        const bool overhead      = fs().punchOverhead[h] && punching(h);
        const bool propSwing     = overhead && heldIn(h) < 0;
        const auto swingOverhead = [&]
        { swingPose(s, h, shoulder(s, h) + nudge, eye, aimPoint, fwd, right, up, aimRot); };
        // (Where its blow would go from here, rehearsed by the swing and the thrust below: flatxhair's crosshair.)
        noteStrikePath(s, h, shoulder(s, h) + nudge, eye, fwd, right, up, aim, aimRot);
        if (overhead && !propSwing)
        {
            swingOverhead();
        }
        // A spear thrust (vr_flat_thrust): a pole weapon's along its pole from the spear pose, a stabbing blade's from
        // its own. (A loose blade's in the fist: below, from the guard it is held in, as the prop's swing.)
        // (bayonet5: only a loose blade in the fist, bladePropLocal; any other prop keeps its place here.)
        glm::vec3  propBlade{0.f};
        const bool propThrust = fs().punchThrust[h] && punching(h) && heldIn(h) < 0 && bladePropLocal(h, propBlade);
        if (!propThrust)
        {
            thrustPose(s, h, shoulder(s, h) + nudge, right, up, aim);
        }

        // An empty hand at rest hangs from its shoulder whatever the look: level with the body, its fingers down, not
        // out in front of him pointing where he looks. Not while it does anything: a punch, E's reach, a grip it is
        // going to. (A prop in the fist stays in its guard through its blows: they are measured from it.)
        const bool hangs = heldIn(h) < 0 && (!punching(h) || propSwing || propInFist(h)) && !shoving(h) &&
                           !flatfgrab::busy(h) && !(flatsight::adsHelper(h));
        // The rest's pose (vr_flat_empty_hand_pose): relaxed, the arm down the body, or fists up in a guard (2: the guard
        // with both hands empty), eased from one to the other as the other hand takes or lets go of a weapon.
        // (A prop in the fist is always in the guard, whatever the rest's pose: propInFist, vr_flat_carry_pose 2.)
        const int   restPose    = static_cast<int>(za::round(poseNum(vr_flat_empty_hand_pose)));
        const bool  propFist    = propInFist(h);
        const bool  guardWanted = propFist || restPose == 1 || (restPose == 2 && !mainHolds && !offHolds);
        const float takeTime    = poseNum(vr_flat_empty_take_time);
        if (heldIn(h) >= 0 && (restPose < 0 || takeTime <= 0.f))
        {
            fs().hang[h] = 0.f; // (a weapon's shots go along the crosshair from the frame it is taken)
        }
        else if (dt > 0.0)
        {
            // (A weapon taken comes up out of the rest over vr_flat_empty_take_time: 95% of the way in that time.)
            const float k = heldIn(h) >= 0 ? 3.f / takeTime : handEase;
            fs().hang[h] += ((hangs ? 1.f : 0.f) - fs().hang[h]) * ease(k, static_cast<float>(dt));
            if (heldIn(h) < 0 || fs().hang[h] < 0.01f)
            {
                fs().guard[h] += ((guardWanted ? 1.f : 0.f) - fs().guard[h]) * ease(handEase, static_cast<float>(dt));
            }
            if (flatswap::easesIntoPoses())
            {
                // (The hands' swap draws the way from where they met to their poses (vr_flatswap.cpp): a hand that took
                // a prop or a weapon is in its new pose at once, which the swap eases it into. Eased here as well, the
                // pose went down through the relaxed rest and back up on the way, a brick out of sight under the view:
                // vr_flatswap_test 15; and the two-handed kind's attach, the axe out of sight: vr_flatswap_test 3.)
                fs().hang[h] = heldIn(h) >= 0 ? 0.f : hangs ? 1.f : 0.f;
                if (heldIn(h) < 0)
                {
                    fs().guard[h] = guardWanted ? 1.f : 0.f;
                }
            }
            if (fs().hang[h] < 0.01f && heldIn(h) >= 0)
            {
                fs().hang[h] = 0.f;
            }
        }
        if (fs().hang[h] > 0.f)
        {
            glm::vec3 levelFwd, levelRight, levelUp;
            hands::angleVectors({0.f, aim.y, 0.f}, levelFwd, levelRight, levelUp);
            glm::vec3 at      = off;
            float     pitchTo = hangPitch, rollTo = 0.f;
            if (restPose >= 0 || propFist)
            {
                // (Shares of the arm's reach off the shoulder, level with the body; the punch's or shove's swing on top.)
                // (tpbody: the relaxed hand's shares of the unstretched arm, armNatural -- of armSpan, the stretched arm and
                // the shoulder's reach, it hung 1.4 arms below the shoulder: his attachment 1, 2026-12-01; the guard's as before.)
                const float span = armSpan(), natural = armNatural(), g = fs().guard[h];
                const auto  mixed = [g](const Tunable& relaxed, const Tunable& guard)
                { return poseNum(relaxed) + (poseNum(guard) - poseNum(relaxed)) * g; };
                const glm::vec3 relaxedAt = glm::vec3{poseNum(vr_flat_relaxed_fwd),
                                                      sideOf * poseNum(vr_flat_relaxed_out),
                                                      -poseNum(vr_flat_relaxed_down)} *
                                            natural;
                const glm::vec3 guardAt   = glm::vec3{poseNum(vr_flat_guard_fwd),
                                                      sideOf * poseNum(vr_flat_guard_out),
                                                      -poseNum(vr_flat_guard_down)} *
                                            span;
                at                        = relaxedAt + (guardAt - relaxedAt) * g + swing;
                pitchTo                   = mixed(vr_flat_relaxed_pitch, vr_flat_guard_pitch);
                rollTo                    = sideOf * mixed(vr_flat_relaxed_roll, vr_flat_guard_roll);
                // tpbody: the relaxed arm swings with the walk, opposite its leg (armSwing); lying down, the hands crawl
                // (crawlPose). Not a bot's (its body is posed from the server's own gait), not under a punch or a shove.
                if (bot == nullptr && !punching(h) && !shoving(h))
                {
                    // (the back of the swing shorter than its front, as a walker's: armSwingBack)
                    const float swung = armSwing(h, 1.f - g);
                    const float turn  = swung < 0.f ? swung * armSwingBack : swung;
                    // (about the shoulder's level axis across the body: forward and up, the hand's fingers with the arm)
                    at = glm::vec3{at.x * za::cos(turn) - at.z * za::sin(turn),
                                   at.y,
                                   at.x * za::sin(turn) + at.z * za::cos(turn)};
                    // (the elbow bends at the front of the swing, half as much at the back: the hand's own turn carries
                    // its wrist further off there, which stretched the arm 7% at a run)
                    const float through = za::sin(turn) / za::max(1e-3f, za::sin(armSwingMost()));
                    at *= 1.f - za::clamp(poseNum(vr_flat_arm_swing_bend), 0.f, 0.3f) *
                                    (through > 0.f ? through : -0.5f * through);
                    pitchTo -= glm::degrees(turn);
                    crawlPose(h, g, natural, sideOf, at, pitchTo, rollTo);
                }
            }
            const glm::vec3 level = shoulder(s, h) + nudge + levelFwd * at.x + levelRight * at.y + levelUp * at.z;
            s.pos[h] += (level - s.pos[h]) * fs().hang[h];
            s.rot[h].x += (pitchTo - s.rot[h].x) * fs().hang[h];
            s.rot[h].z += (rollTo - s.rot[h].z) * fs().hang[h];
        }
        // crawlarm: a weapon held in one hand crawls with its side, a little (crawlHeldPose). The player's own hands.
        if (bot == nullptr)
        {
            crawlHeldPose(s, h, aim.y, static_cast<float>(dt));
        }
        if (propSwing)
        {
            swingOverhead(); // (a prop in the fist: from the guard, back to it)
        }
        if (propThrust)
        {
            // (bayonet4: a loose blade in the fist, V's thrust from the guard it is held in, as its swing above; before
            // the guard's pose it was undone by it: the hand stayed in the guard and nothing was struck.)
            thrustPose(s, h, shoulder(s, h) + nudge, right, up, aim);
        }
        // Both hands empty: the right button's crossed-arms guard (vr_flat_fist_guard_*), over the rest (a jab drops it).
        // Up (half way in and still asked for): both hands' guard bits, QC's crossed arms in flat play (VR_Parry_FlatFists).
        if (bot == nullptr)
        {
            fistGuardPose(s, h, shoulder(s, h) + nudge, eye, aim.y);
            if (fs().fistGuardWant && fs().fistGuard >= 0.5f)
            {
                handsource::guarding(h);
            }
        }
        // The swimming stroke (vr_flatswim.cpp), over the rest and the melee poses; the wall, the sight, the reload,
        // the grabs and the swap come after it and take over.
        if (swims)
        {
            flatswim::poseHand(s, h, aim, shoulder(s, h) + nudge, armSpan(), dt > 0.0);
        }
        if (!bot && lighter::busy(h))
        {
            if (lighter::held(h))
            {
                // A level case and a relaxed wrist, pointing along the forearm.
                s.pos[h] = eye + fwd * 16.f + right * (sideOf * 6.f) - up * 5.f;
                s.rot[h] = glm::vec3{-6.f, aim.y - sideOf * 9.f, 0.f};
            }
            if (const float reach = lighter::flatReach(h); reach > 0.f)
            {
                const glm::vec3 grip = lighterpose::atClip(s, h);
                s.pos[h] += (grip - s.pos[h]) * reach;
                s.rot[h] = blendAngles(s.rot[h], glm::vec3{12.f, aim.y - sideOf * 38.f, 0.f}, reach);
            }
        }
        QVR_TRACY_CALL("flat pose: off wall", handOffWall(s, h, shoulder(s, h) + nudge, static_cast<float>(dt)));
    }
    slideOff.end(); // (the sights, the reload, the grabs and the traces below: the body as it is drawn)

    // The ironsight and the free hand on a grip (vr_flatsight.cpp): over the pose just made, with E's reach for the
    // empty hand so a force grab still reaches out with it.
    // (E's reach is no longer an offset here: the grabbing hand's pose is flatfgrab's, below, and a hand on a grip lets
    // go of it for its grab: flatfgrab::busy in vr_flatsight.cpp and vr_twohand.cpp.)
    QVR_TRACY_CALL("flat pose: sight", flatsight::apply(s, aim, glm::vec3{0.f}));
    // A reload's trip (vr_flatreload.cpp): the gun's hand to the hip holster and back, over all of the above.
    QVR_TRACY_CALL("flat pose: reload", flatreload::apply(s));
    // J's trip (vr_flatattach.cpp): the free hand to the gun's attachment mount and back, over all of the above.
    QVR_TRACY_CALL("flat pose: attach", flatattach::apply(s));
    // E's grab (its hand's palm turned to what it pulls) and a prop held up in a hand (vr_flatfgrab.cpp), over all of it.
    QVR_TRACY_CALL("flat pose: force grab", flatfgrab::apply(s, aim));
    // The procedural reload (vr_flatprocreload.cpp): the gun tilted, the free hand between the pouch and the port, over
    // the carry pose of the round it holds (the force grab's).
    QVR_TRACY_CALL("flat pose: procedural reload", flatprocreload::apply(s));
    // The quick grenade's hand (vr_flatgrenade.cpp) and the hands' swap (vr_flatswap.cpp), over all of it.
    QVR_TRACY_CALL("flat pose: grenade", flatgrenade::apply(s));
    QVR_TRACY_CALL("flat pose: swap", flatswap::apply(s));
    // At a world menu panel with both hands empty: the main hand points at its cursor, the other rests (vr_worldui.cpp).
    QVR_TRACY_CALL("flat pose: world panel pointing", worldui::flatPose(s, aim));
    // A wall button looked at nearby: a free hand reaches for it, its palm open to it (vr_flatpress.cpp).
    QVR_TRACY_CALL("flat pose: button press", flatpress::apply(s, aim));
    // The front kick (vr_flatkick.cpp): both hands down and back with the lean.
    flatkick::apply(s);
    flatlegsweep::apply(s); // (sweepkick: the crouched sweep's: down, forward, counter-swung)
    // A shove turns the hand to its palm at the target, the fingers up (vr_flat_shove_palm; his notes 2026-11-10), a
    // weapon in it turned with it (the two-handed shove of a weapon in each hand keeps them held). Last, over the
    // rest's hang (it eases out as the shove starts) and the gun's own aim at the crosshair's point (flatsight's: a
    // gun's turn there undid the palms, measured 2026-11-10); the probe measures the pose the game gets.
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (const float palm = fs().shoveBash ? 0.f : shovePhase(h).palm * za::clamp(vr_flat_shove_palm.value, 0.f, 1.f);
            palm > 0.f)
        {
            const glm::vec3 at = meleeAimPoint(s, aim, shoulder(s, h) + nudge, false) +
                                 up * za::clamp(vr_flat_shove_aim_up.value, -24.f, 24.f);
            s.rot[h]           = blendAngles(s.rot[h], palmAt(h, at - (shoulder(s, h) + nudge), viewUp), palm);
        }
    }
    QVR_TRACY_CALL("flat pose: shove smoothing", smoothShove(s, aim));
    probeMelee(s, aim, eye, viewUp);
    traceHandZ    = s.pos[HAND_MAIN].z;
    traceHand     = s.pos[HAND_MAIN];
    traceHead     = s.head;
    traceShoulder = shoulder(s, HAND_MAIN);
    if (traceBodyOn)
    {
        // (A point the standing pelvis carries, under the standing head: where the pelvis has taken it.)
        QVR_TRACY_SCOPE(zoneTraceBody, "flat pose: trace body");
        const avatar::Follower body(s);
        const float            below = 0.8f * units::metresToUnits() * units::bodyScale();
        tracePelvis = body(avatar::Part::Pelvis, avatar::standing(s).head - glm::vec3{0.f, 0.f, below});
    }

    if (vr_flatplay_debug.value && host_framecount % 30 == 0 && dt > 0.0)
    {
        const glm::vec3 a     = s.pos[HAND_OFF] - s.head;
        const glm::vec3 b     = s.pos[HAND_MAIN] - s.head;
        const float     speed = glm::length(glm::vec2{cl.velocity[0], cl.velocity[1]});
        Con_Printf(
            "flatplay: aim %.1f %.1f speed %.0f punch off %s main %s grab %d hands: off (%.1f, %.1f, %.1f) "
            "main (%.1f, %.1f, %.1f) from the head\n",
            aim.x,
            aim.y,
            speed,
            punching(HAND_OFF) ? "running" : "no",
            punching(HAND_MAIN) ? "running" : "no",
            fs().grabs,
            a.x,
            a.y,
            a.z,
            b.x,
            b.y,
            b.z);
    }
}

// The tests' probe (vr_flatplay_debug 2, flatscreen only): each drawn hand against the arm the body poses for it.
// `off-wrist` is how far the drawn hand's wrist sits off the body's wrist, the same measure vr_body_wrist_info prints
// (world units, and the millimetres of the body: what the hand is off the arm by) — the arm's own wrist, mapped through
// the mount learned while the arm was long enough to reach the hand, so that it reads 0 where the arm holds the hand.
// `arm` is what the arm can hold a hand at from its shoulder (vr_body_arm_length, vr_body_arm_stretch,
// vr_body_shoulder_reach), `past its arm` how far the drawn hand is beyond that, `shoulder to hand` where the drawn
// hand is, `bend` the wrist's bend against the forearm the body poses. One line a hand a frame while that hand punches,
// else one every half second.
void probeArm(const hands::State& s, int h, const glm::vec3& drawn, const glm::vec3& drawnRot)
{
    if (vr_flatplay_debug.value < 2 || (!punching(h) && host_framecount % 45 != 0))
    {
        return;
    }
    const float          m2w  = units::metresToUnits() * units::bodyScale();
    const float          span = armSpan();
    avatar::ForearmFrame f;
    avatar::Skeleton     k;
    if (!avatar::forearmFrame(h, 1.f, f) || !avatar::skeleton(k))
    {
        Con_Printf("flatarm: hand %s t %.4f punch %d no body posed this frame\n",
                   h == HAND_MAIN ? "main" : "off",
                   vr_gametime,
                   punching(h) ? 1 : 0);
        return;
    }
    const glm::vec3 joint    = k.shoulder[h];
    const glm::mat3 handAxes = axes(drawnRot);
    // The mount is learned whenever the arm is really holding this hand — a unit or more inside its reach — punch running
    // or not. Learned only at rest, it went stale across a look: the wrist's bend changes, and an old mount maps the
    // arm's wrist through the wrong bend, which read as an 857 mm gap on one frame after a scripted straight-up look when
    // the arm itself was 0.00 units short of the hand (measured 2026-11-03). A fresh mount reads 0 where it should.
    if (glm::distance(joint, drawn) + 1.f < span)
    {
        fs().armMount[h]  = glm::transpose(handAxes) * (f.point - drawn); // the arm's wrist, in the hand's own frame
        fs().mountSeen[h] = true;
    }
    const float  d    = glm::distance(joint, drawn);
    const float  gap  = fs().mountSeen[h] ? glm::distance(f.point, drawn + handAxes * fs().armMount[h]) : -1.f;
    const float  bend = glm::degrees(za::acos(za::clamp(glm::dot(f.axes[0], hands::forward(drawnRot)), -1.f, 1.f)));
    const double dt   = vr_gametime - fs().probeTime[h];
    fs().probeTime[h] = vr_gametime;
    const float speed = dt > 0.0 ? glm::distance(drawn, fs().lastDrawn[h]) / static_cast<float>(dt) : 0.f;
    fs().lastDrawn[h] = drawn;
    Con_Printf(
        "flatarm: hand %s t %.4f punch %d off-wrist %.2f u (%.0f mm) past its arm %.2f u arm %.2f shoulder to "
        "hand %.2f ik %.2f speed %.0f bend %.0f pitch %.1f\n",
        h == HAND_MAIN ? "main" : "off",
        vr_gametime,
        punching(h) ? 1 : 0,
        gap,
        gap * 1000.f / m2w,
        za::max(0.f, d - span),
        span,
        d,
        d / span,
        speed,
        bend,
        drawnRot.x);
}

glm::mat3 drawnWallTurn(int h, glm::vec3& shift)
{
    const bool on = active() && h >= 0 && h < 2;
    shift         = on ? feel().wallShift[h] : glm::vec3{0.f};
    return on ? feel().wallTurn[h] : glm::mat3{1.f};
}

void drawnOffset(const hands::State& s, int h, glm::vec3& pos, glm::vec3& angles)
{
    pos = angles        = glm::vec3{0.f};
    feel().wallTurn[h]  = glm::mat3{1.f};
    feel().wallShift[h] = glm::vec3{0.f};
    if (!active() || !s.valid)
    {
        return;
    }
    stepFeel();

    // The pose's frame (its head, the view's angles it was made with) and the drawn view's (its bob, roll and kick, its
    // own easing up a step, and where vr_flat_cam_fwd / _up / _side put the eye -- V_CalcRefdef has already moved this
    // origin by them, VR_FlatViewDrop below): the hands moved from one onto the other, so they are locked to what is
    // drawn, the nudged eye included. Whether the drawn view still counts as his own eyes is viewIsHisOwn's, the same
    // answer crosshairRay gives the shot's crosshair.
    const glm::vec3 aim{cl.viewangles[0], cl.viewangles[1], cl.viewangles[2]};
    const glm::vec3 cam   = flycam::eyeOrg(); // (his own eye, not the fly camera's: vr_flycam.cpp)
    const bool      onCam = viewIsHisOwn(s);
    const glm::vec3 from  = onCam ? s.head + camShiftWorld(aim) + glm::vec3{0.f, 0.f, terrainCameraDrop()}
                                  : s.head; // (the pose's hands carry the nudge: poseHands)
    const glm::vec3 view  = onCam ? cam : s.head;
    // (The view's own move off the pose's eye -- the walk's bob, a step's easing -- by vr_flat_body_bob's share, as the
    // body rides it: bodyRide. The sights below stand on the view itself.)
    const glm::vec3 camAngles = onCam ? flycam::eyeAngles() : aim;
    // (And the walk's forward and back bob, scaled by vr_flat_bob_gun_fwd so 0 cleanly disables fore/aft weapon pump in
    // 1P and vr_flat_bob_tp_scale scales weapon walk bob visibly in 3P.)
    const float     viewScale  = onCam ? 1.f : za::clamp(vr_flat_bob_tp_scale.value, 0.f, 5.f);
    const float     fwdScale   = za::clamp(vr_flat_bob_gun_fwd.value, 0.f, 3.f);
    const glm::vec3 forwardBob = fwdBob(camAngles) * (fwdScale * viewScale);
    const glm::vec3 to         = from + (view - from) * rideShare() + forwardBob;

    // The turn's lag, shown (softly capped at vr_flat_turnlag_cap times the amount). Negative, the same turned the other way:
    // the hands lead the turn, swinging into it ahead of the view (his words: "Goldeneye-like 'turn with the camera'").
    const float lagAmount = za::clamp(vr_flat_turnlag.value, -lagAmountMax, lagAmountMax);
    const float lagCap    = za::clamp(vr_flat_turnlag_cap.value, 0.f, lagCapMax) * za::fabs(lagAmount);

    // On the ironsight the hand is the solve's, from this camera (the block below): the looks are spent out over its travel.
    glm::vec3   sightHand{0.f};
    glm::mat3   sightTurn{1.f};
    const float onSight = flatsight::drawnSight(h, sightHand, sightTurn);
    const float looks   = 1.f - onSight;

    // Aiming -- an ironsight or a zoom gun alike, eased with the aim's travel (adsShare) -- the step's sway and the turn's lag
    // keep vr_flat_ads_sway_side of their sideways (and fore-aft) part and the lag's yaw, vr_flat_ads_sway_up of the up and
    // down part and the lag's pitch (his words 2026-11-25). On an ironsight on top of vr_flat_ads_sway (adsLocal).
    const float     aimT     = flatsight::adsShare();
    const float     keepSide = 1.f + (za::clamp(vr_flat_ads_sway_side.value, 0.f, 1.f) - 1.f) * aimT;
    const float     keepUp   = 1.f + (za::clamp(vr_flat_ads_sway_up.value, 0.f, 1.f) - 1.f) * aimT;
    const glm::vec3 swayKept{feel().sway.x * keepSide, feel().sway.y * keepSide, feel().sway.z * keepUp};

    const glm::vec2 lag{softCap(feel().lag.x * lagShown * lagAmount, lagCap) * looks * keepUp,
                        softCap(feel().lag.y * lagShown * lagAmount, lagCap) * looks * keepSide};

    // (Leaning, the pose is already turned with the body and its guns rolled (poseHands' leanRig): the view's lean roll
    // is the pose's own, not a turn of the drawn hands round the eye on top of it.)
    const glm::mat3 poseAxes  = axes(aim + glm::vec3{0.f, 0.f, onCam ? flatmove::leanRoll() : 0.f});
    const glm::mat3 drawnAxes = axes(camAngles + glm::vec3{lag.x, lag.y, 0.f});
    const glm::mat3 camAxes   = axes(camAngles);
    const glm::mat3 turn      = drawnAxes * glm::transpose(poseAxes);

    // The step's sway and the walk's bob, in the view's frame.
    // (flatbobfix) Per-axis weapon bob tunables (vr_flat_bob_side / _up / _gun_fwd / _roll) plus two-handed bracing
    // reduction (vr_flat_bob_2h_side) so weapons move forward/back in sync with footsteps instead of swinging side-to-side.
    const float     bob         = za::clamp(vr_flat_bob.value, 0.f, 3.f);
    const float     rest        = 1.f - za::clamp(feel().amp, 0.f, 1.f);
    const bool      twoHandHold = twohand::helping(h) || twohand::helping(1 - h) || flatsight::pinShare(h) > 0.5f ||
                                  flatsight::pinShare(1 - h) > 0.5f;
    const float     twoHScale   = twoHandHold ? za::clamp(vr_flat_bob_2h_side.value, 0.f, 1.f) : 1.f;
    const float     sideScale   = za::clamp(vr_flat_bob_side.value, 0.f, 3.f) * twoHScale * viewScale;
    const float     upScale     = za::clamp(vr_flat_bob_up.value, 0.f, 3.f) * viewScale;
    const float     rollScale   = za::clamp(vr_flat_bob_roll.value, 0.f, 3.f) * twoHScale * viewScale;
    const glm::vec3 walkBob{0.f,
                            bob * bobSide * sideScale * feel().amp * za::sin(feel().phase),
                            bob * bobUp * upScale * feel().amp * (za::cos(2.f * feel().phase) - 1.f) * 0.5f};
    const glm::vec3 breath{0.f,
                           bob * breathSide * rest * za::sin(feel().breath * 0.5f),
                           bob * breathUp * rest * za::sin(feel().breath)};
    const glm::vec3 local = (swayKept + walkBob + breath) * looks;
    // In the ironsight the sway and the walk's bob are kept at vr_flat_ads_sway / vr_flat_ads_bob of themselves (no
    // breathing: at rest the sights stay exact).
    const glm::vec3 adsLocal = swayKept * za::clamp(vr_flat_ads_sway.value, 0.f, 1.f) +
                               walkBob * za::clamp(vr_flat_ads_bob.value, 0.f, 1.f);
    if (!flatsight::handEmpty(h)) // (the holding hand's: a helping hand is pinned to the gun after this)
    {
        const glm::vec3 shown = swayKept * (looks + onSight * za::clamp(vr_flat_ads_sway.value, 0.f, 1.f));
        swayProbe.side        = za::max(swayProbe.side, za::fabs(shown.y));
        swayProbe.up          = za::max(swayProbe.up, za::fabs(shown.z));
        swayProbe.lagYaw      = za::max(swayProbe.lagYaw, za::fabs(lag.y));
        swayProbe.lagPitch    = za::max(swayProbe.lagPitch, za::fabs(lag.x));
        swayProbe.aim         = aimT;
    }

    glm::vec3 drawn = to + turn * (s.pos[h] - from) + camAxes * local;

    // The arm holds the hand it can reach. A punch throws the fist, a look turns the whole frame, a knock or a shake
    // moves the hand: any of them can ask the arm for more than it has, and then the drawn hand hangs off the wrist the
    // arm ends at. The drawn hand is put back where the arm can hold it: a straight line out of the shoulder the body
    // poses that arm on, at most vr_flat_arm_hold times what the arm reaches (armSpan: the bones, their stretch and the
    // shoulder's own reach; 0: no limit, the hands as they were placed). The hand keeps its angles: the look, the shot
    // and the crosshair are the rotation's, and this is only ever the drawn hand (the mode's own, vr_flatplay.cpp).
    const float hold = za::clamp(vr_flat_arm_hold.value, 0.f, 2.f);
    if (hold > 0.f)
    {
        // (The body as last drawn, a frame old, carried with the head's move since (drawnSkeleton): taken where it was
        // drawn, the shoulder lagged by the frame's move, a slide's 400 u/s times a frame time that varies: the gun and
        // the arm jittered sliding, 3 cm rms at the real clock (his report 2026-11-10; archive/ROUND24.md "Slide
        // jitter"). Still, a pose far off the drawn one -- a respawn -- takes the pose's own shoulder, that frame.)
        avatar::Skeleton k;
        const glm::vec3  poseRoot = shoulder(s, h);
        const glm::vec3  root     = drawnSkeleton(s, k) && glm::distance(k.shoulder[h], poseRoot) < bodyJumpedOver
                                        ? k.shoulder[h]
                                        : poseRoot;
        const float      span     = armSpan() * hold;
        const glm::vec3  reachOut = drawn - root;
        const float      d        = glm::length(reachOut);
        if (span > 0.f && d > span)
        {
            drawn = root + reachOut * (span / d);
            traceArmHolds++;
        }
    }

    // The last word on the ironsight: the sights on the ray of the camera this frame is drawn with, the solve's hand in its
    // frame (it stays within the arm: vr_flatsight.cpp's reliefFor), whatever the frame's bob, kick and nudges did to it.
    drawn += (view + forwardBob + camAxes * (sightHand + adsLocal) - drawn) * onSight;

    // The toolgun held in the main hand: its own drawn nudge (vr_flat_toolgun_fwd / _right / _up), drawn only.
    if (toolgun::heldHand() == h)
    {
        drawn += camAxes * toolgunMove();
    }
    // (terrainik2) Tunable vertical viewmodel smoothing on slopes and stairs (vr_flat_viewmodel_z_smooth, seconds to
    // 95% settle; 0 off). Smooths drawn Z only (gameplay shots remain locked to the crosshair).
    if (const float smoothT = za::clamp(vr_flat_viewmodel_z_smooth.value, 0.f, 0.3f);
        smoothT > 0.f && onCam && !flycam::on())
    {
        if (!feel().vmSlopeValid || za::fabs(view.z - feel().vmSlopePrevZ) > 32.f || feel().dt <= 0.f)
        {
            feel().vmSlopeZ     = view.z;
            feel().vmSlopePrevZ = view.z;
            feel().vmSlopeValid = true;
            feel().vmSlopeAt    = feel().lastTime;
        }
        else if (feel().vmSlopeAt != feel().lastTime)
        {
            // (terrainik5) Smooth only sudden single-frame vertical bumps (faster than 108 u/s: 1.5 u a frame at 72
            // fps, as a rate so the same at any frame rate: gemrev5); continuous smooth slopes pass through with zero
            // lag and zero noisy cl.velocity[2] injection.
            const float dz = view.z - feel().vmSlopePrevZ;
            if (za::fabs(dz) <= 108.f * feel().dt)
            {
                feel().vmSlopeZ += dz;
            }
            const float tau = smoothT / 2.37f;
            const float k   = 1.f - za::exp(-feel().dt / za::max(1e-4f, tau));
            feel().vmSlopeZ += (view.z - feel().vmSlopeZ) * k;
            feel().vmSlopePrevZ = view.z;
            feel().vmSlopeAt    = feel().lastTime;
        }
        const float zDelta = za::clamp(feel().vmSlopeZ - view.z, -4.f, 4.f) * looks;
        drawn.z += zDelta;
    }
    else
    {
        feel().vmSlopeValid = false;
    }
    pos               = drawn - s.pos[h];
    feel().drawnAt[h] = drawn;

    // The hand's turn in the view's frame (the pose's: onto what the crosshair is on), eased as gunTurnEase says.
    const glm::quat gunTurn = glm::quat_cast(glm::transpose(poseAxes) * axes(s.rot[h]));
    // reloadstudio4 (his note 2026-11-29, item 3: "the wrist/hand bends at more extreme angles than what I set"): a
    // hand the procedural reload poses (its free hand, its gun hand; a real reload's or the Reload Studio's lock) takes
    // its keys' turn at once. Eased, the drawn turn trailed the keys' by up to 17 degrees mid-key and 9 at a key's end
    // (the reach to the pouch, 0.2 s), the hand's place on time: bent at the wrist against the arm. The lock, still,
    // had caught up: the studio never showed it. After the reload the ease goes on from there (nothing jumps).
    if (flatprocreload::busy(h) || flatprocreload::posesGun(h))
    {
        feel().gunTurn[h]     = gunTurn;
        feel().gunTurnSeen[h] = true;
    }
    else if (!feel().gunTurnSeen[h])
    {
        feel().gunTurn[h]     = gunTurn;
        feel().gunTurnSeen[h] = true;
    }
    else if (feel().gunTurnAt[h] != feel().lastTime)
    {
        feel().gunTurn[h] = glm::slerp(feel().gunTurn[h], gunTurn, ease(gunTurnEase, feel().dt));
    }
    feel().gunTurnAt[h]       = feel().lastTime;
    const glm::quat drawnTurn = onSight > 0.f ? glm::slerp(feel().gunTurn[h], glm::quat_cast(sightTurn), onSight)
                                              : feel().gunTurn[h];
    // At a wall the way back couldn't clear, the muzzle tilted up round the hand (flatsight::wallTilt): drawn only.
    glm::vec3       tiltPivot{0.f};
    const float     tilt     = flatsight::wallTilt(h, &tiltPivot);
    const glm::mat3 wallTurn = flatsight::wallTurn(h, drawnAxes);
    feel().wallTurn[h]       = wallTurn;
    if (tilt != 0.f)
    {
        const glm::vec3 pivot = drawnAxes * tiltPivot;
        // (Sighted, the tilted gun comes down off the eye too, by vr_flat_wall_tilt_drop, all of it by wallDropFull's
        // tilt: tilted on the sight line, its underside filled the screen.)
        const float drop    = za::clamp(vr_flat_wall_tilt_drop.value, 0.f, 20.f) * onSight *
                              geom::smooth01(za::clamp(tilt / wallDropFull, 0.f, 1.f));
        feel().wallShift[h] = pivot - wallTurn * pivot - drawnAxes[2] * drop;
        pos += feel().wallShift[h];
    }
    // Dual wielding lying down, the drawn gun's own turn in its hand (vr_flat_dual_prone_*_pitch / _yaw / _roll): drawn only.
    const float     dualShare = heldIn(h) >= 0 ? proneShare() * fs().dualT : 0.f;
    const glm::mat3 dualTurn  = dualShare > 0.f ? axes(dualProneTurn(h) * dualShare) : glm::mat3{1.f};
    glm::mat3       handAxes  = wallTurn * drawnAxes * glm::mat3_cast(drawnTurn) * dualTurn;
    // The toolgun's own drawn turn (vr_flat_toolgun_pitch / _yaw / _roll), in the hand's frame: drawn only.
    if (toolgun::heldHand() == h)
    {
        handAxes = handAxes * axes(toolgunTurn());
    }
    // The spear pose's own turn about the fist (vr_flat_pole_pitch / _yaw): drawn only.
    handAxes = poleDrawnTurn(s, h, handAxes) * handAxes;
    // A flipped grip's turn about the fist (vr_flat_revgrip_<family>_pitch / _yaw / _roll): drawn only.
    handAxes                 = revGripDrawnTurn(h, handAxes) * handAxes;
    const glm::vec3 drawnRot = hands::anglesFromVectors(handAxes[0], handAxes[2]);
    for (int i = 0; i < 3; i++)
    {
        angles[i] = za::remainder(drawnRot[i] - s.rot[h][i], 360.f);
    }
    angles.x += looks * bob * breathPitch * rest * za::sin(feel().breath);
    const float bobTurn = (looks + onSight * za::clamp(vr_flat_ads_bob.value, 0.f, 1.f)) * rollScale;
    angles.y += bobTurn * bob * bobYaw * feel().amp * za::sin(feel().phase);
    angles.z += bobTurn * bob * bobRoll * feel().amp * za::sin(feel().phase);

    probeArm(s, h, drawn, drawnRot);
}

// The crosshair's ray: where the middle of the screen points, as this pose has it: the pose's head (its crouch's drop
// in it) with the eye's nudges (vr_flat_cam_fwd / _up / _side; not in a chase view, the ragdoll tool's orbit, a view
// standing further off than keepNear), along the aim. Not r_refdef's: the move's pose is made before the frame's view,
// and that one is a frame behind the mouse and the player's move. This one ray is what the ironsight measures and
// centres the held weapon onto and what a gun aims at the point of (vr_flatsight.cpp), and the head and the nudge are
// what drawnOffset carries the drawn hands from: the gun and the crosshair cannot be measuring from different places.
void crosshairRay(const hands::State& s, const glm::vec3& aim, glm::vec3& org, glm::vec3& dir)
{
    org = viewIsHisOwn(s) ? s.head + camShiftWorld(aim) + glm::vec3{0.f, 0.f, terrainCameraDrop()} : s.head;
    dir = flatsight::rayDir(aim); // (forward, unless the ironsight's picture is moved on the screen, the crosshair with it)
}

glm::vec3 drawnHand(int h)
{
    return feel().drawnAt[h];
}

float gunRoll(int h)
{
    if (!active())
    {
        return 0.f;
    }
    // (The slide's: + rolls the top to the right, the main hand's side.)
    const float slide = flatmove::slideShare() * za::clamp(vr_flat_slide_gun_roll.value, -45.f, 45.f) *
                        (h == HAND_OFF ? -1.f : 1.f);
    return flatmove::leanRoll() * za::clamp(vr_flat_lean_gun_roll.value, 0.f, 1.f) + slide;
}

glm::vec3 shoulderOf(const hands::State& s, int h)
{
    return shoulder(s, h);
}

glm::vec3 levelShoulderOf(const hands::State& s, int h)
{
    return bodyPose() && fs().shouldersKnown && fs().levelShouldersKnown ? fs().levelShoulders[h] : shoulder(s, h);
}

float armReach()
{
    return armSpan();
}

float armLength()
{
    return armNatural();
}

glm::vec3 headLean(const glm::vec3& aim)
{
    return active() && vr_flat_eye_pivot.value != 0.f ? chestCarry(aim) : glm::vec3{0.f};
}

glm::vec3 neckTurn(const glm::vec3& aim)
{
    if (vr_flat_eye_pivot.value == 0.f)
    {
        return glm::vec3{0.f};
    }
    const float forward = za::clamp(vr_flat_eye_fwd.value, 0.f, eyeOffMax);
    const float upward  = za::clamp(vr_flat_eye_up.value, 0.f, eyeOffMax);
    glm::vec3   pitchedFwd{}, levelFwd{}, right{}, pitchedUp{}, levelUp{};
    hands::angleVectors({aim.x, aim.y, 0.f}, pitchedFwd, right, pitchedUp);
    hands::angleVectors({0.f, aim.y, 0.f}, levelFwd, right, levelUp);
    return (pitchedFwd - levelFwd) * forward + (pitchedUp - levelUp) * upward;
}

glm::vec3 seenEyeShift(const glm::vec3& aim)
{
    if (vr_flat_eye_pivot.value == 0.f)
    {
        return glm::vec3{0.f};
    }
    // (the chest's share of the look as chestPitch has it, less the melee's lean, which another player's copy doesn't know)
    const float lean = glm::radians(
        aim.x * za::clamp(aim.x > 0.f ? vr_flat_chest_down.value : vr_flat_chest_up.value, 0.f, 1.f));
    glm::vec3 levelFwd{}, right{}, levelUp{};
    hands::angleVectors({0.f, aim.y, 0.f}, levelFwd, right, levelUp);
    const float lever = za::clamp(vr_flat_eye_lean.value, 0.f, eyeLeanMax);
    return neckTurn(aim) + (levelFwd * za::sin(lean) + levelUp * (za::cos(lean) - 1.f)) * lever;
}

glm::vec3 eyeNudge(const glm::vec3& aim)
{
    return camShiftWorld(aim);
}

Orbit orbit; // seat-shared: a tool's camera (vr_flat_orbit: one at a time)

// vr_flat_orbit [yaw] [distance] [down] [pitch]: the drawn view off him, looking back at his pose. No arguments: back in his eyes.
void orbit_f()
{
    orbit.yaw   = Cmd_Argc() > 1 ? Q_atof(Cmd_Argv(1)) : 0.f;
    orbit.dist  = Cmd_Argc() > 1 ? za::max(30.f, Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 44.f) : 0.f;
    orbit.down  = Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 8.f;
    orbit.pitch = Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.f;
}

void printMove(const hands::State& s)
{
    // The main hand's shot as the move sends it (its weapon's Shot Pitch and Yaw on the hand's angles) against the view
    // the move carries: the crosshair's.
    const int       slot = heldIn(HAND_MAIN);
    const glm::vec3 shot = slot >= 0 ? weapons::shotAngles(s.rot[HAND_MAIN], slot, false) : s.rot[HAND_MAIN];
    const glm::vec3 f    = hands::forward(shot);
    const glm::vec3 v    = hands::forward(geom::vec(cl.viewangles));
    Con_Printf("flatmove: t %.4f weapon %d shot off the view %.4f deg (view %.2f %.2f)\n",
               vr_gametime,
               slot,
               glm::degrees(za::acos(za::clamp(glm::dot(f, v), -1.f, 1.f))),
               cl.viewangles[0],
               cl.viewangles[1]);
    flatsight::print(s); // and what the ironsight and the free hand did to this frame's pose (vr_flatsight.cpp)
}

void printDrawn(const float* origin, const float* angles)
{
    // The drawn weapon in the camera's frame (forward, right, up), its angles less the camera's, and what the view does.
    glm::vec3       f, r, u;
    const glm::vec3 cam{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 camAngles{r_refdef.viewangles[0], r_refdef.viewangles[1], r_refdef.viewangles[2]};
    hands::angleVectors(camAngles, f, r, u);
    const glm::vec3 d = geom::vec(origin) - cam;
    // The weapon's turn in the camera's own frame (forward, left, up), not its angles less the camera's: those differ
    // whenever the camera rolls -- strafing does, cl_rollangle's 2 degrees -- and a gun pitched 7 degrees off the view
    // read a quarter of a degree of yaw off it while it stood rigidly in the rolled view (2026-11-09; the entity's
    // pitch is the model's, negated: held::axesFromAngles).
    glm::vec3 gf, gr, gu;
    hands::angleVectors(glm::vec3{-angles[0], angles[1], angles[2]}, gf, gr, gu);
    const auto inCam = [&](const glm::vec3& v) { return glm::vec3{glm::dot(v, f), -glm::dot(v, r), glm::dot(v, u)}; };
    const glm::vec3 rel = hands::anglesFromVectors(inCam(gf), inCam(gu));
    Con_Printf(
        "flatview: t %.4f local %.3f %.3f %.3f yaw %.3f pitch %.3f roll %.3f view %.2f %.2f speed %.0f bob %.2f "
        "ground %d lag %.2f\n",
        vr_gametime,
        glm::dot(d, f),
        glm::dot(d, r),
        glm::dot(d, u),
        za::remainder(rel.y, 360.f),
        -rel.x,
        za::remainder(rel.z, 360.f),
        camAngles.x,
        camAngles.y,
        glm::length(glm::vec2{cl.velocity[0], cl.velocity[1]}),
        feel().amp,
        cl.onground ? 1 : 0,
        feel().lag.y);
    // The camera this frame is drawn from, and the player it is drawn for: the eye's place and the eye's own nudges
    // (vr_flat_cam_fwd forward, vr_flat_cam_side the view's right, vr_flat_cam_up), against the origin he really stands
    // at -- which these do not touch (his box and his server-side position are measured from there: vr_hull.cpp,
    // vr_server.cpp). His eye's height above that origin is what the mode moves: the crouch's drop and these, nothing else.
    const glm::vec3 off   = camShift();
    const glm::vec3 his   = geom::vec(cl_entities[cl.viewentity].origin);
    const glm::vec3 pivot = neckPivotShift(camAngles);
    Con_Printf("flatcam: t %.4f origin %.1f %.1f %.1f eye %.1f above him %.1f nudge %.2f %.2f %.2f keep %.1f neck turn %.2f %.2f %.2f\n",
               vr_gametime,
               his.x,
               his.y,
               his.z,
               r_refdef.vieworg[2],
               r_refdef.vieworg[2] - his.z,
               off.x,
               off.y,
               off.z,
               keepNear(),
               pivot.x,
               pivot.y,
               pivot.z);
}

struct ModelFovBatches
{
    long long drawn{0};
    long long inEye{0};
} modelFovBatches; // seat-shared: the render's counters (phase 7's)

// The model FOV's numbers, and each part's distance from the eye as posed: what vr_flat_model_fov_near and _far are set from.
void modelFovStatus()
{
    const ModelFov f = modelFov();
    Con_Printf("  model fov: %g, scale %.3f, in full to %.1f, none past %.1f; %lld batches drawn, %lld in a headset's eye\n",
               vr_flat_model_fov.value,
               f.numbers.x,
               f.numbers.y,
               f.numbers.z,
               modelFovBatches.drawn,
               modelFovBatches.inEye);
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    const hands::State& s = hands::current();
    avatar::Skeleton    b;
    if (!avatar::skeleton(b))
    {
        Con_Printf("  model fov: the body is not posed\n");
        return;
    }
    const auto far2 = [&eye](const glm::vec3(&p)[2])
    { return za::max(glm::distance(eye, p[0]), glm::distance(eye, p[1])); };
    const auto near2 = [&eye](const glm::vec3(&p)[2])
    { return za::min(glm::distance(eye, p[0]), glm::distance(eye, p[1])); };
    Con_Printf("  from the eye: muzzle %.1f %.1f; shoulder %.1f..%.1f; elbow %.1f..%.1f; wrist %.1f..%.1f\n",
               s.muzzleValid[0] ? glm::distance(eye, s.muzzle[0]) : 0.f,
               s.muzzleValid[1] ? glm::distance(eye, s.muzzle[1]) : 0.f,
               near2(b.shoulder),
               far2(b.shoulder),
               near2(b.elbow),
               far2(b.elbow),
               near2(b.wrist),
               far2(b.wrist));
    if (b.legs)
    {
        Con_Printf("  from the eye: hip %.1f..%.1f; knee %.1f..%.1f; ankle %.1f..%.1f; toe %.1f..%.1f\n",
                   near2(b.hip),
                   far2(b.hip),
                   near2(b.knee),
                   far2(b.knee),
                   near2(b.ankle),
                   far2(b.ankle),
                   near2(b.toe),
                   far2(b.toe));
    }
}

// A setting as the player has it against its shipped default (viewSizeReport).
[[nodiscard]] static bool atDefault(const cvar_t& c)
{
    return c.default_string == nullptr || za::fabs(c.value - static_cast<float>(atof(c.default_string))) < 0.001f;
}

// How big the world looks on the desktop screen, and every setting that changes it (tinyworld, 2026-11-26: a new
// player's "the monsters and the player are tiiiiny"). Printed once as the mode starts, so it is in every run's
// console.log (quakevr/logs/), and by vr_flatplay_status. The world's size on the screen is the field of view alone:
// fov (Quake's 4:3 horizontal degrees, widened to the window's shape by fov_adapt, as gl_screen.c SCR_CalcRefdef does)
// shrinks the monsters and the walls alike; the eye is Quake's own (the box's view_ofs, 22 over its middle), not
// scaled. vr_flat_body_height, vr_world_scale and vr_gunmodelscale size only his own body, hands and held weapons.
void viewSizeReport()
{
    constexpr float halfDegree = static_cast<float>(za::piDouble) / 360.f;
    const float     w = static_cast<float>(za::max(vid.width, 1)), h = static_cast<float>(za::max(vid.height, 1));
    const float     fov = za::clamp(scr_fov.value, 10.f, 170.f);
    const float halfX = scr_fov_adapt.value != 0.f ? za::atan(w / h * 0.75f * ZA_MATH_TANF(fov * halfDegree)) : fov * halfDegree;
    const float fovX = glm::degrees(2.f * halfX);
    const float fovY = glm::degrees(2.f * za::atan(h / w * ZA_MATH_TANF(halfX)));
    Con_Printf(
        "flatscreen view: fov %g%s (fov_adapt %g): %.0f x %.0f degrees in the %dx%d window, vr_flat_render_scale %g; your body "
        "%g m (vr_flat_body_height), vr_world_scale %g, vr_gunmodelscale %g\n",
        scr_fov.value,
        atDefault(scr_fov) ? ", the default" : "",
        scr_fov_adapt.value,
        fovX,
        fovY,
        vid.width,
        vid.height,
        vr_flat_render_scale.value,
        vr_flat_body_height.value,
        vr_world_scale.value,
        vr_gunmodelscale.value);
    char changed[256] = "";
    for (const cvar_t* c : {&scr_fov, &scr_fov_adapt, &vr_flat_body_height, &vr_world_scale, &vr_gunmodelscale})
    {
        if (!atDefault(*c))
        {
            q_strlcat(changed, va(" %s %s (default %s)", c->name, c->string, c->default_string), sizeof(changed));
        }
    }
    if (changed[0] != 0)
    {
        Con_Printf("  changed from the defaults:%s%s\n",
                   changed,
                   scr_fov.value > 110.f ? "; a fov over 110 makes the monsters and the rooms look small" : "");
    }
}

void status_f()
{
    Con_Printf("flatscreen play: -flatscreenmode %s, a headset session %s, the mode %s\n",
               session.flag ? "given" : "not given",
               vrActive() ? "up" : "none",
               active() ? "on" : "off");
    viewSizeReport();
    if (!session.flag)
    {
        Con_Printf("  start the game with -flatscreenmode to play it on the desktop screen.\n");
        return;
    }
    Con_Printf(
        "  vr_flatplay %g (the game code's gate), vr_flat_reach %g, vr_flat_sway %g, vr_flat_bob %g, vr_flat_turnlag %g "
        "(recovery %g), vr_flat_arm_hold %g, vr_flat_pose_pitch %g\n",
        vr_flatplay.value,
        vr_flat_reach.value,
        vr_flat_sway.value,
        vr_flat_bob.value,
        vr_flat_turnlag.value,
        vr_flat_turnlag_speed.value,
        vr_flat_arm_hold.value,
        vr_flat_pose_pitch.value);
    const float lookUp   = za::clamp(vr_flat_pitch_up.value, 0.f, 90.f);
    const float lookDown = za::clamp(vr_flat_pitch_down.value, 0.f, 90.f);
    Con_Printf(
        "  the look: vr_flat_pitch_up %g, vr_flat_pitch_down %g: his view stays between %g and %g (Quake's pitch, "
        "positive looking down). Plain play and a headset are bounded by cl_maxpitch / cl_minpitch instead, which "
        "stay the player's own setting.\n",
        vr_flat_pitch_up.value,
        vr_flat_pitch_down.value,
        -lookUp,
        lookDown);
    // Short lines: the console wraps a long one, and these numbers are meant to be read off it and typed back in.
    Con_Printf(
        "  where the weapon and the hands sit, in the view's frame (forward, out at the hand's own side, down):\n"
        "    held weapon %g %g %g (vr_flat_gun_*), crouched %g %g %g (vr_flat_gun_*_crouch)\n"
        "    an empty hand %g %g %g, a supporting hand %g %g %g (vr_flat_empty_*, vr_flat_support_*)\n"
        "    vr_flat_reach %g times their size; a bigger _down is the lower hand\n"
        "    the drawn view counts as his own eyes while it stands within %g of his head (vr_flat_gun_near),\n"
        "    eased to %g while the ironsight is on (vr_flat_ads_near).\n",
        poseNum(vr_flat_gun_ahead),
        poseNum(vr_flat_gun_down),
        poseNum(vr_flat_gun_out),
        poseNum(vr_flat_gun_ahead_crouch),
        poseNum(vr_flat_gun_down_crouch),
        poseNum(vr_flat_gun_out_crouch),
        poseNum(vr_flat_empty_fwd),
        poseNum(vr_flat_empty_down),
        poseNum(vr_flat_empty_out),
        poseNum(vr_flat_support_fwd),
        poseNum(vr_flat_support_down),
        poseNum(vr_flat_support_out),
        za::clamp(vr_flat_reach.value, 0.25f, 3.f),
        keepNear(),
        za::clamp(vr_flat_ads_near.value, nearMin, nearMax));
    const glm::vec3 eye = camShift();
    Con_Printf(
        "  his eye on the screen: %g forward, %g up, %g to the view's right (vr_flat_cam_fwd / _up / _side: + is "
        "towards what he looks at, + is higher, + is the view's own right), in the view's own frame and on top of "
        "the crouch's own drop. Only the drawn view moves, and with it the crosshair's ray every aiming measurement "
        "uses (vr_flat_gun_near %g measures it with these put back): his origin, his collision box and his body are "
        "measured from where he stands.\n",
        eye.x,
        eye.y,
        eye.z,
        za::clamp(vr_flat_gun_near.value, nearMin, nearMax));
    Con_Printf(
        "  the neck: %s, the eye %g forward and %g up of it (vr_flat_eye_pivot, vr_flat_eye_fwd, vr_flat_eye_up): the look's pitch "
        "turns the eye about it, at a level look it stands where it always did.\n",
        vr_flat_eye_pivot.value != 0.f ? "on" : "off",
        za::clamp(vr_flat_eye_fwd.value, 0.f, eyeOffMax),
        za::clamp(vr_flat_eye_up.value, 0.f, eyeOffMax));
    if (const float flatNear = VR_FlatNearPlane(); flatNear > 0.f)
    {
        Con_Printf("  near plane: %g units (vr_nearclip), float depth\n", flatNear);
    }
    else
    {
        Con_Printf("  near plane: the desktop's, 24-bit depth (held items drawn at it: vr_nearclip_held)\n");
    }
    Con_Printf(
        "  E pressed %d times (force grab); punches: the main hand %d, the off hand %d. E and V are read from the "
        "keyboard, not from bindings; each hand's punch starts from V, from its fire button with a weapon a swing "
        "strikes with (LMB / +attack the main hand, RMB / +offhandattack the off hand), or from vr_flat_punch.\n",
        fs().grabs,
        fs().punches[HAND_MAIN],
        fs().punches[HAND_OFF]);
    Con_Printf("  spear thrusts (V with a pole weapon or a stabbing blade, vr_flat_thrust %g, blades %g): %d\n",
               vr_flat_thrust.value,
               vr_flat_thrust_blades.value,
               fs().thrusts);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        // The spear pose (vr_flat_pole_*), as drawn: the fist's distance to the tip and the pole's turn off the aim
        // (the line from the fist to the tip), the other hand along that line from the fist and off it.
        if (view::WeaponMount m; twohand::poleWeapon(heldIn(h)) && view::weaponMount(h, m))
        {
            glm::vec3 fist = m.pos, fistRot;
            (void)view::drawnHandPose(h, fist, fistRot); // (the hand itself: the weapon drawn moved along its pole, vr_flat_pole_along)
            const glm::vec3 toTip   = m.muzzle - fist;
            const float     tipFrom = glm::length(toTip);
            const glm::vec3 way     = tipFrom > 1e-3f ? toTip / tipFrom : glm::vec3{1.f, 0.f, 0.f};
            const float     up      = glm::degrees(za::asin(za::clamp(way.z, -1.f, 1.f)));
            const float     left    = za::remainder(glm::degrees(za::atan2(way.y, way.x)) - cl.viewangles[1], 360.f);
            float           along = 0.f, off = -1.f, otherUp = 0.f;
            glm::vec3       otherRot{0.f};
            if (glm::vec3 other; view::drawnHandPose(1 - h, other, otherRot))
            {
                along   = glm::dot(other - fist, way);
                off     = glm::length(other - fist - way * along);
                otherUp = glm::degrees(za::asin(za::clamp(hands::forward(otherRot).z, -1.f, 1.f)));
            }
            Con_Printf("  spear: %s, tip %.1f u from fist, pole up %.1f left %.1f (view up %.1f), other hand along %.1f off %.1f fwd %.1f\n",
                       h == HAND_MAIN ? "main" : "off",
                       tipFrom,
                       up,
                       left,
                       -cl.viewangles[0],
                       along,
                       off,
                       otherUp);
            // (Each hand's drawn turn, its forward and up: vr_flat_pole_hand_* and _off_* turn them.)
            glm::vec3 f[2], r[2], u[2];
            hands::angleVectors(fistRot, f[0], r[0], u[0]);
            hands::angleVectors(otherRot, f[1], r[1], u[1]);
            Con_Printf("  spear hands: fist fwd %.3f %.3f %.3f up %.3f %.3f %.3f, other fwd %.3f %.3f %.3f up %.3f %.3f %.3f\n",
                       f[0].x,
                       f[0].y,
                       f[0].z,
                       u[0].x,
                       u[0].y,
                       u[0].z,
                       f[1].x,
                       f[1].y,
                       f[1].z,
                       u[1].x,
                       u[1].y,
                       u[1].z);
            // (Where the fist and the tip are drawn: vr_flat_pole_hand_fwd / _up / _out move the fist alone.)
            Con_Printf("  spear places: fist at %.2f %.2f %.2f, tip at %.2f %.2f %.2f\n",
                       fist.x,
                       fist.y,
                       fist.z,
                       m.muzzle.x,
                       m.muzzle.y,
                       m.muzzle.z);
        }
        // Both hands empty (flatfists): the left button's jabs and the right button's crossed-arms guard; the drawn
        // hands' places (the main fist off the off fist along the level view's right: negative, crossed; their gap).
        glm::vec3 fistAt[2];
        glm::vec3 fistRot;
        if (h == HAND_MAIN && (fistsOnly() || fs().fistGuard > 0.f) &&
            view::drawnHandPose(HAND_MAIN, fistAt[0], fistRot) && view::drawnHandPose(HAND_OFF, fistAt[1], fistRot))
        {
            glm::vec3 lf, lr, lu;
            hands::angleVectors({0.f, cl.viewangles[YAW], 0.f}, lf, lr, lu);
            const glm::vec3 d = fistAt[0] - fistAt[1];
            Con_Printf("  fists: jabs %d (alternate %g, next %s), guard %s, share %.2f (on %g, raised %d)\n",
                       fs().jabs,
                       vr_flat_jab_alternate.value,
                       fs().jabNext == HAND_MAIN ? "main" : "off",
                       fs().fistGuardWant ? "asked for" : "not asked for",
                       static_cast<double>(geom::smooth01(fs().fistGuard)),
                       vr_flat_fist_guard.value,
                       fs().fistGuards);
            Con_Printf("  fist guard: main fist off the off fist: right %.1f ahead %.1f up %.1f, gap %.1f\n",
                       static_cast<double>(glm::dot(d, lr)),
                       static_cast<double>(glm::dot(d, lf)),
                       static_cast<double>(glm::dot(d, lu)),
                       static_cast<double>(glm::length(d)));
        }
        // The melee parry's guard (vr_flat_parry_*): RMB held with one melee weapon.
        if (meleeIn(h) || fs().parry[h] > 0.f)
        {
            Con_Printf("  parry guard: %s hand %s, share %.2f (in %g s, out %g s; raised %d times)%s\n",
                       h == HAND_MAIN ? "main" : "off",
                       fs().parryWant[h] ? "asked for" : "not asked for",
                       parryShare(h),
                       vr_flat_parry_in_time.value,
                       vr_flat_parry_out_time.value,
                       fs().parries,
                       fs().parryReachedAt[h] >= fs().parryAskedAt[h] && fs().parryAskedAt[h] > -1e8 ? "" : ", not reached yet");
            // The guard's bash (vr_flat_bash_*) and its blade grip (vr_flat_parry_blade): the free hand off the blade's
            // hotspot as posed and as drawn (units), and whether vr_twohand holds the weapon by its blade.
            Con_Printf("  guard bash: %d bashes%s\n", fs().bashes, fs().shoveBash && shoving(h) ? ", one running" : "");
            float      at    = 0.f;
            bool       shaft = false;
            const bool sword = twohand::swordBlade(heldIn(h), at, &shaft);
            const int  other = 1 - h;
            // (flatparry2: the drawn flip and whether the guard draws a flipped grip upright now.)
            glm::vec3 flipF, flipU;
            float     drawnFlip = 0.f;
            (void)view::heldWeaponAxes(h, flipF, flipU, drawnFlip);
            Con_Printf("  parry flip: %s hand drawn flip %.2f, %s (vr_flat_parry_unflip_time %g)\n",
                       h == HAND_MAIN ? "main" : "off",
                       drawnFlip,
                       parryUnflips(h) ? "the guard draws it upright" : "the guard leaves it",
                       vr_flat_parry_unflip_time.value);
            Con_Printf("  parry flip: %s hand's reverse-grip guard share %.2f (vr_flat_parry_rev %g, in %g s, out %g s)\n",
                       h == HAND_MAIN ? "main" : "off",
                       revGuardShare(h),
                       vr_flat_parry_rev.value,
                       vr_flat_parry_rev_in_time.value,
                       vr_flat_parry_rev_out_time.value);
            float     posed = -1.f, drawn = -1.f, palmZ = 0.f, fingersOut = 0.f;
            glm::vec3 dPos, dRot;
            if (fs().bladePointKnown[h])
            {
                posed = glm::distance(hands::current().pos[other], fs().bladePoint[h]);
                if (view::drawnHandPose(other, dPos, dRot))
                {
                    drawn = glm::distance(dPos, fs().bladePoint[h]);
                    palmZ = palmOf(other, dRot).z;
                    // (The fingers' way level, against the level way from the eye to the hand: 1 straight away from him.)
                    glm::vec3 f, r, u, away = dPos - hands::current().head;
                    hands::angleVectors(dRot, f, r, u);
                    f.z = away.z = 0.f;
                    if (glm::length(f) > 1e-3f && glm::length(away) > 1e-3f)
                    {
                        fingersOut = glm::dot(glm::normalize(f), glm::normalize(away));
                    }
                }
            }
            Con_Printf("  blade grip: %s hand, %s, %s, share %.2f, %s\n",
                       h == HAND_MAIN ? "main" : "off",
                       !sword  ? "no blade hotspot"
                       : shaft ? "a shaft share"
                               : "a blade hotspot",
                       fs().bladeWant[h] ? "asked for" : "not asked for",
                       bladeShare(h),
                       twohand::bladeGrip(h) ? "held by its blade" : "not held by its blade");
            Con_Printf(
                "  blade grip: the %s hand %.1f u off the hotspot, drawn %.1f u, palm z %.2f, fingers out %.2f (-1 down, "
                "1 away from him; vr_flat_parry_blade %g; taken %d)\n",
                other == HAND_MAIN ? "main" : "off",
                posed,
                drawn,
                palmZ,
                fingersOut,
                vr_flat_parry_blade.value,
                fs().bladeTakes);
            // (The point's distance from the holding hand, and the hotspot's own: vr_flat_parry_blade_reach holds the first.)
            float drawnApart = -1.f;
            if (glm::vec3 hPos, hRot; fs().bladePointKnown[h] && drawn >= 0.f && view::drawnHandPose(h, hPos, hRot))
            {
                drawnApart = glm::distance(hPos, dPos);
            }
            Con_Printf("  blade grip: point %.1f u from the hand (hotspot %.1f, reach %g), drawn hands %.1f u apart\n",
                       fs().bladeFrom[h],
                       fs().bladeHotspot[h],
                       vr_flat_parry_blade_reach.value,
                       drawnApart);
            Con_Printf("  blade grip: tip %.1f u from the hand, share %.2f\n", fs().bladeTip[h], at);
            // (flatfb1124, his note 2026-11-24: the free hand's turn on the blade, in the holding hand's drawn frame --
            // the same whatever the view's pitch -- and the holding hand's own fingers and up.)
            if (glm::vec3 hPos, hRot; drawn >= 0.f && view::drawnHandPose(h, hPos, hRot))
            {
                glm::vec3 hf, hr, hu, of, orr, ou;
                hands::angleVectors(hRot, hf, hr, hu);
                hands::angleVectors(dRot, of, orr, ou);
                const auto in = [&](const glm::vec3& v)
                { return glm::vec3{glm::dot(v, hf), glm::dot(v, hr), glm::dot(v, hu)}; };
                const glm::vec3 a = in(of), b = in(ou);
                Con_Printf("  blade grip: the free hand in the holding hand's frame: fwd %.3f %.3f %.3f up %.3f %.3f %.3f\n",
                           a.x,
                           a.y,
                           a.z,
                           b.x,
                           b.y,
                           b.z);
                Con_Printf("  blade grip: the holding hand: fwd %.3f %.3f %.3f up %.3f %.3f %.3f\n",
                           hf.x,
                           hf.y,
                           hf.z,
                           hu.x,
                           hu.y,
                           hu.z);
            }
        }
        // The two-handed melee stance (vr_flat_melee_2h_*): the other hand empty.
        if (swungMelee(h) || fs().twoH[h] > 0.f)
        {
            Con_Printf("  two-handed stance: %s hand %s, share %.2f (vr_flat_melee_2h %g, %g s; taken %d times)%s\n",
                       h == HAND_MAIN ? "main" : "off",
                       fs().twoHWant[h] ? "asked for" : "not asked for",
                       melee2HShare(h),
                       vr_flat_melee_2h.value,
                       vr_flat_melee_2h_time.value,
                       fs().twoHTaken,
                       fs().twoHReachedAt[h] >= fs().twoHAskedAt[h] && fs().twoHAskedAt[h] > -1e8 ? "" : ", not reached yet");
        }
        // (flatparry3: the drawn free hand along the weapon's line from the drawn holding hand, + towards the tip, and
        // off it; the tip's own distance: a free hand well up the line is on the blade, not the handle. A pole's too,
        // and the free hand's drawn angles: vr_flat_revgrip_pole_off_*.)
        if (swungMelee(h) || fs().twoH[h] > 0.f || twohand::poleWeapon(heldIn(h)))
        {
            const hands::State& cur = hands::current();
            if (glm::vec3 hPos, hRot, oPos, oRot;
                cur.muzzleValid[h] && view::drawnHandPose(h, hPos, hRot) && view::drawnHandPose(1 - h, oPos, oRot))
            {
                const glm::vec3 line  = cur.muzzle[h] - cur.pos[h];
                const float     len   = glm::length(line);
                const glm::vec3 dir   = len > 1e-3f ? line / len : glm::vec3{0.f};
                const glm::vec3 d     = oPos - hPos;
                const float     along = glm::dot(d, dir);
                Con_Printf(
                    "  two-handed stance: the %s hand %.1f u along the weapon from the holding hand (+ towards the tip), "
                    "%.1f u off its line; tip %.1f u; %s\n",
                    h == HAND_MAIN ? "off" : "main",
                    along,
                    glm::length(d - dir * along),
                    len,
                    twohand::bladeGrip(h)     ? "held by its blade"
                    : twohand::helping(1 - h) ? "holds its grip"
                                              : "not holding it");
                Con_Printf("  two-handed stance: the %s hand drawn %.2f %.2f %.2f off the holding hand (x y z), angles %.1f %.1f %.1f\n",
                           h == HAND_MAIN ? "off" : "main",
                           d.x,
                           d.y,
                           d.z,
                           oRot.x,
                           oRot.y,
                           oRot.z);
            }
        }
    }
    const int lone = routeButtons(false, false).rmbAims ? loneWeaponHand() : -1;
    Con_Printf(
        "  The mouse: %s (one weapon held, either hand, the other empty: LMB fires it, RMB the ironsight, "
        "vr_flat_aim_mode %g %s; else LMB the right hand, RMB the left, whatever each holds). %s pressed %d times "
        "(vr_flat_key_swap: the hands swapped), %s %d (vr_flat_key_bullettime: bullet time).\n",
        lone < 0            ? "LMB the right hand, RMB the left"
        : lone == HAND_MAIN ? "LMB the right hand's weapon, RMB aims"
                            : "LMB the left hand's weapon, RMB aims",
        vr_flat_aim_mode.value,
        vr_flat_aim_mode.value != 0.f ? "toggle" : "hold",
        vr_flat_key_swap.string,
        keyState().swaps,
        vr_flat_key_bullettime.string,
        keyState().times);
    Con_Printf(
        "  The crouch keys (vr_flat_key_crouch \"%s\") pressed %d times, F %d (the flashlight), G %d (what the hand holds "
        "dropped), read the same way. Crouched %g (held %d): his head %.1f units down of %g standing, eased in %g s "
        "each way. Ctrl is bound to `%s`, its bind %s now (vr_flat_crouch_fire %g: 0 the crouch keys' binds do not "
        "run in flat play; 1 they run too, Ctrl fires as it crouches).\n",
        vr_flat_key_crouch.string,
        keyState().crouches,
        keyState().toggles,
        keyState().drops,
        keyState().ratio,
        (keyState().cmdHeld || keyState().keyCtrl) ? 1 : 0,
        crouchDrop(),
        za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f),
        za::clamp(vr_flat_crouch_time.value, 0.05f, 2.f),
        Key_Seat()->bindings[K_CTRL] ? Key_Seat()->bindings[K_CTRL] : "nothing",
        VR_FlatKeyOwned(K_CTRL) ? "does not run" : "runs",
        vr_flat_crouch_fire.value);
    Con_Printf(
        "  the game code: reloading %s (R; auto %s), body interactions on, 1, 2 and the wheel cycle (empty hand "
        "included) the weapons collected into the left and right hand, an ammo or health box grabbed with E taken at once.\n",
        vr_flat_reload.value != 0.f ? "at the hip holsters" : "off",
        vr_flat_autoreload.value != 0.f ? "on" : "off");
    Con_Printf(
        "  the flashlight: worn on the head, out at the start; F lights it and puts it out, and it stays as F left "
        "it (a level change, a saved game).\n");
    flatsight::statusLine(); // the ironsight, and where the free hand is (vr_flatsight.cpp)
    modelFovStatus();
}

// vr_flat_flick_test [frames] [degrees]: the tests' mouse, flicked hard: for `frames` frames (144 if none) the view turns
// by `degrees` a frame (25 if none; 1800 degrees a second at 72 frames) in yaw and half that in pitch, the other way every
// three frames, as a mouse moved fast left and right does; then FlickTest::settle still frames for the game to read the last
// of it, and "flatflick: done". No gesture may come of it (vr_handsource.hpp): Misc/quakevr/flatinput_test.sh.
struct FlickTest
{
    int   left{0};   // frames of flicking left
    int   frame{0};  // frames flicked
    int   settle{0}; // still frames left before the verdict line
    float deg{25.f}; // the turn a frame
};
FlickTest flickTest;            // seat-shared: a test's own (one at a time)
constexpr int flickSettle = 36; // half a second: the server's frames and the gestures' own windows (the revolver's 0.25 s)

void flickTestFrame()
{
    if (flickTest.left > 0)
    {
        const float way = (flickTest.frame / 3) % 2 == 0 ? 1.f : -1.f;
        cl.viewangles[YAW] += way * flickTest.deg;
        cl.viewangles[PITCH] = za::clamp(cl.viewangles[PITCH] + way * flickTest.deg * 0.5f, -60.f, 60.f);
        flickTest.frame++;
        if (--flickTest.left == 0)
        {
            flickTest.settle = flickSettle;
        }
        return;
    }
    if (flickTest.settle > 0 && --flickTest.settle == 0)
    {
        Con_Printf("flatflick: done, %d frames of %.0f-degree flicks; hands now %s, %s\n",
                   flickTest.frame,
                   static_cast<double>(flickTest.deg),
                   handsource::name(handsource::source(HAND_OFF)),
                   handsource::name(handsource::source(HAND_MAIN)));
    }
}

void flickTest_f()
{
    flickTest      = FlickTest{};
    flickTest.left = Cmd_Argc() > 1 ? za::max(1, Q_atoi(Cmd_Argv(1))) : 144;
    flickTest.deg  = Cmd_Argc() > 2 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 1.f, 44.f) : 25.f;
    Con_Printf("flatflick: %d frames of %.0f-degree flicks\n", flickTest.left, static_cast<double>(flickTest.deg));
}

// vr_flat_shove_now: the shove key's shove (its cooldown and all), from the console: the tests' button.
void shoveNow_f()
{
    startShove("vr_flat_shove_now");
}

// vr_flat_punch [main|off]: a hand's punch, driven from the console (the tests' button: V and the mouse buttons cannot
// be driven from a script). The same gate as the fire button: only a weapon a swing strikes with punches with.
void punch_f()
{
    if (!active())
    {
        Con_Printf(
            "vr_flat_punch: flatscreen play is not running (no -flatscreenmode, or a headset has the game): "
            "nothing to punch with.\n");
        return;
    }
    const char* arg = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "main";
    if (!q_strcasecmp(arg, "v"))
    {
        // (`vr_flat_punch v`: the V key's press, its hand as V picks it: vKeyHand.)
        if (!flatgrenade::busy(vKeyHand()))
        {
            startPunch(vKeyHand(), "V (vr_flat_punch v)", true);
        }
        return;
    }
    const bool mainHand = !q_strcasecmp(arg, "main") || !q_strcasecmp(arg, "right");
    const bool offHand  = !q_strcasecmp(arg, "off") || !q_strcasecmp(arg, "offhand") || !q_strcasecmp(arg, "left");
    if (!mainHand && !offHand)
    {
        Con_Printf("vr_flat_punch: say `vr_flat_punch main` or `vr_flat_punch off` (not `%s`).\n", arg);
        return;
    }
    const int h = offHand ? HAND_OFF : HAND_MAIN;
    // (`vr_flat_punch main v`: V's punch, whatever the hand holds: a gun swung overhead, vr_flat_swing.)
    const bool asV = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "v");
    if (!asV && !punchesWith(h))
    {
        Con_Printf("vr_flat_punch: the %s hand holds weapon %d, which its trigger does not strike with: no punch.\n",
                   h == HAND_MAIN ? "main" : "off",
                   heldWid(h));
        return;
    }
    startPunch(h, asV ? "vr_flat_punch (V)" : "vr_flat_punch", asV);
}

void noteModelFovBatch()
{
    modelFovBatches.drawn++;
    modelFovBatches.inEye += stereo::isRenderingEye() ? 1 : 0;
}

ModelFov modelFov()
{
    ModelFov f;
    if (vr_flat_model_fov.value <= 0.f || !active())
    {
        return f;
    }
    constexpr float halfDegree = static_cast<float>(za::piDouble) / 360.f;
    const float     nearest    = za::max(0.f, vr_flat_model_fov_near.value);
    f.numbers.x                = ZA_MATH_TANF(r_refdef.basefov * halfDegree) /
                                 ZA_MATH_TANF(za::clamp(vr_flat_model_fov.value, 10.f, 170.f) * halfDegree);
    f.numbers.y                = nearest;
    f.numbers.z                = za::max(nearest + 1.f, vr_flat_model_fov_far.value);
    glm::vec3 right, up;
    gfx::sceneCamera(f.eye, right, up);
    const glm::mat4 viewProjection = gfx::sceneViewProjection();
    f.axis = {viewProjection[0][3], viewProjection[1][3], viewProjection[2][3]}; // (the row that makes w: the view's depth)
    return f;
}

// (adscrouch) The most the drawn gun may move a frame in the drawn view's frame through a crouch before the trace calls
// it a jolt: units and degrees.
constexpr float crouchGunStepMax = 0.15f;
constexpr float crouchGunTurnMax = 1.f;
// (hipcrouch) Hipfire (and the zoom-only guns, nailgun and rocket launcher, aimed in their pose) the crouched pose's
// own offsets move the gun with the eye's ease (1.6 units forward, 1 up all told, at most ~0.17 a frame): a step at
// most crouchHipStepMax a frame, and at most crouchHipStillMax all told while the crouch's share stands still. Before
// the fix the shoulders the hands hang off jumped 2.7 units forward near the crouch's end (1.15 a frame) and the
// crouched offsets, eased twice, drifted on 0.4 units after it.
constexpr float crouchHipStepMax  = 0.25f;
constexpr float crouchHipStillMax = 0.1f;

void traceCrouch(float eyeZ)
{
    CrouchTrace& t = crouchTrace;
    if (vr_flat_crouch_trace.value <= 0.f)
    {
        t = CrouchTrace{};
        return;
    }
    if (t.lastFrame == host_framecount)
    {
        return; // one sample a frame
    }
    if (t.left <= 0)
    {
        t      = CrouchTrace{};
        t.left = static_cast<int>(vr_flat_crouch_trace.value);
    }
    t.lastFrame      = host_framecount;
    const float down = za::max(0.f, za::clamp(vr_flat_crouch_drop.value, 0.f, 40.f) + eyeLift()); // (crouchDrop's span)
    // The most the eye may move a frame: the drop over the crouch's time at the ease's steepest (1.5: smoothstep's).
    const float steepest = crouchSmooth() ? 1.5f : 1.f;
    const float allow    = down * steepest * keyState().lastDt / za::clamp(vr_flat_crouch_time.value, 0.05f, 2.f);
    const float eyeStep  = t.have ? eyeZ - t.eye : 0.f;
    const float handStep = t.have ? traceHandZ - t.hand : 0.f;
    if (t.have)
    {
        t.eyeStep  = za::max(t.eyeStep, glm::abs(eyeStep));
        t.handStep = za::max(t.handStep, glm::abs(handStep));
        t.allowed  = za::max(t.allowed, allow);
    }
    t.have = true;
    t.eye  = eyeZ;
    t.hand = traceHandZ;
    ++t.frames;
    Con_Printf("flatcrouch: frame %d held %d ratio %.3f eye %.2f (%+.2f) hand %.2f (%+.2f) cap %.1f\n",
               t.frames,
               crouchHeld() ? 1 : 0,
               keyState().ratio,
               eyeZ,
               eyeStep,
               traceHandZ,
               handStep,
               qvr::hull::localEyeCap());
    if (--t.left > 0)
    {
        return;
    }
    // (adscrouch) The sighted gun's verdict, first (the line below ends a test's run): on its sights the whole trace,
    // the drawn gun never moved in the drawn view's frame more than crouchGunStepMax units or crouchGunTurnMax degrees
    // a frame (the sights stay put on the screen however the eye drops). Hipfire it isn't judged: the crouched pose's
    // offsets, eased, carry it a unit a frame at the ease's steepest.
    if (t.gunHave && !t.gunAnySighted)
    {
        const bool hipPass = t.gunStep <= crouchHipStepMax && t.gunTurn <= crouchGunTurnMax &&
                             t.gunStill <= crouchHipStillMax;
        Con_Printf(
            "flatcrouchsight: hipfire, gun step at most %.2f units %.2f deg (frame %d), %.2f while the crouch is "
            "still: %s\n",
            t.gunStep,
            t.gunTurn,
            t.gunStepAt,
            t.gunStill,
            hipPass ? "PASS" : "FAIL");
    }
    else if (t.gunHave)
    {
        const bool gunPass = t.gunStep <= crouchGunStepMax && t.gunTurn <= crouchGunTurnMax;
        Con_Printf("flatcrouchsight: %s, gun step at most %.2f units %.2f deg (frame %d): %s\n",
                   t.gunSighted ? "sighted throughout" : "not sighted throughout",
                   t.gunStep,
                   t.gunTurn,
                   t.gunStepAt,
                   !t.gunSighted ? "not judged"
                   : gunPass     ? "PASS"
                                 : "FAIL");
    }
    // The verdict: the eye never stepped more than the ease allows (a hundredth over, for rounding), the hand never
    // more than twice it (the hand also takes the shoulders' and the weapon's crouch offsets, eased with the same
    // share).
    const bool pass = t.eyeStep <= t.allowed + 0.01f && t.handStep <= 2.f * t.allowed + 0.01f;
    Con_Printf(
        "flatcrouch: trace done: %d frames, eye step at most %.2f, hand step at most %.2f, the ease allows %.2f a "
        "frame: %s\n",
        t.frames,
        t.eyeStep,
        t.handStep,
        t.allowed,
        pass ? "PASS" : "FAIL");
    Cvar_SetValueQuick(&vr_flat_crouch_trace, 0.f);
    t = CrouchTrace{};
}

void traceCrouchGun(const glm::vec3& at, const glm::vec3& forward)
{
    CrouchTrace& t = crouchTrace;
    if (vr_flat_crouch_trace.value <= 0.f || t.left <= 0 || t.gunFrame == host_framecount)
    {
        return;
    }
    t.gunFrame       = host_framecount;
    const float step = t.gunHave ? glm::distance(at, t.gunAt) : 0.f;
    const float turn = t.gunHave
                           ? glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(forward), t.gunFwd), -1.f, 1.f)))
                           : 0.f;
    if (t.gunHave && (step > t.gunStep || turn > t.gunTurn))
    {
        t.gunStepAt = t.frames;
    }
    t.gunStep         = za::max(t.gunStep, step);
    t.gunTurn         = za::max(t.gunTurn, turn);
    const float ratio = keyState().ratio;
    if (t.gunHave && ratio == t.gunRatio && (ratio <= 0.f || ratio >= 1.f))
    {
        t.gunStill += step;
    }
    t.gunRatio = ratio;
    t.gunAnySighted |= flatsight::drawnShare(HAND_MAIN) > 0.f;
    t.gunSighted = (t.gunHave ? t.gunSighted : true) && flatsight::drawnShare(HAND_MAIN) >= 0.999f;
    t.gunHave    = true;
    t.gunAt      = at;
    t.gunFwd     = glm::normalize(forward);
    // (Short: the console wraps a longer line.) The gun's place and way in the view, its step and turn, and how far the
    // body's own collision (vr_body_collide) and the world's models' (vr_model_collide) drew it off the posed hand.
    const glm::vec3 self  = selfcollide::drawnOffset(HAND_MAIN);
    const glm::vec3 model = modelcollide::drawnOffset(HAND_MAIN);
    // (Then the arm's hold's count so far, how often it pulled the drawn hand in to the arm's reach, and the stance's share.)
    Con_Printf("flatcrouchdrawn: %d %.3f at %.2f %.2f %.2f step %.2f turn %.2f self %.2f model %.2f holds %d stance %.2f\n",
               t.frames,
               keyState().ratio,
               at.x,
               at.y,
               at.z,
               step,
               turn,
               glm::length(self),
               glm::length(model),
               traceArmHolds,
               flatsight::stanceShare(HAND_MAIN));
}

// (botliearms) Where a lying body's shoulders are drawn, from the drawn eyes (units at the default player's size, in
// the body's level frame: ahead, out at the arm's own side, up; the right one mirrored): measured on the drawn lying
// bot (vr_hitpose_test's lying case prints them), the trunk laid back from the head along the floor.
constexpr glm::vec3 lyingShoulderFromEye{-4.8f, 5.7f, -2.3f};

void poseBot(const BotPoseIn& in, BotPoseOut& out)
{
    bot = &in;
    hands::State s;
    s.playerOrigin = in.origin;
    s.head         = in.eye;
    s.headAngles   = in.aim;
    s.bodyYaw      = in.aim.y;
    s.headHeight = s.standingHeight = in.eyeHeight;
    // As poseHands places a flat player's hands with vr_flat_body_pose 0: off the old anchor, in the view's frame held
    // to vr_flat_pose_pitch.
    const float reach     = za::clamp(vr_flat_reach.value, 0.25f, 3.f);
    const float posePitch = za::clamp(vr_flat_pose_pitch.value, 0.f, 90.f);
    glm::vec3   fwd, right, up;
    hands::angleVectors({za::clamp(in.aim.x, -posePitch, posePitch), in.aim.y, 0.f}, fwd, right, up);
    const bool      mainHolds = heldIn(HAND_MAIN) >= 0;
    const bool      offHolds  = heldIn(HAND_OFF) >= 0;
    const glm::vec3 at = in.hasTarget
                             ? in.target
                             : in.eye + hands::forward(in.aim) * za::clamp(vr_flat_punch_aim_dist.value, 8.f, 96.f);
    // (botliearms) Lying down: the hands off its lying body's shoulders, at the lying gun pose (targetOffset's prone
    // numbers, proneShare: the bot's share), as a flat-screen player's lying hands are -- not off the standing anchor,
    // whose arms reached up from the lying body to a standing one's hands. Blended by its share as it lies down.
    const float lie = za::clamp(in.lying, 0.f, 1.f);
    glm::vec3   levelFwd, levelRight, levelUp;
    hands::angleVectors({0.f, in.aim.y, 0.f}, levelFwd, levelRight, levelUp);
    const float size = in.eyeHeight / units::modelEyeHeight;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const float     sideOf = h == HAND_OFF ? -1.f : 1.f;
        const glm::vec3 rest   = targetOffset(h, reach, h == HAND_OFF ? mainHolds : offHolds, in.aim.x, 0.f);
        const glm::vec3 fromAnchor{anchorFromShoulder.x, anchorFromShoulder.y * sideOf, anchorFromShoulder.z};
        const glm::vec3 still = rest - fromAnchor;
        glm::vec3       root  = shoulder(s, h);
        s.pos[h]              = root + fwd * still.x + right * still.y + up * still.z;
        if (lie > 0.f)
        {
            const glm::vec3 lyingRoot = in.drawnEye + (levelFwd * lyingShoulderFromEye.x +
                                                       levelRight * (lyingShoulderFromEye.y * sideOf) +
                                                       levelUp * lyingShoulderFromEye.z) *
                                                          size;
            const glm::vec3 lyingPos  = lyingRoot + fwd * rest.x + right * rest.y + up * rest.z;
            s.pos[h] += (lyingPos - s.pos[h]) * lie;
            root += (lyingRoot - root) * lie;
        }
        // Each weapon turned so its shot goes at what the bot aims at, from its own hand (a flat player's go along the
        // crosshair's ray, which meets what it is on): two guns converge on it.
        glm::vec3 aim = in.aim;
        if (const glm::vec3 d = at - s.pos[h]; glm::length(d) > 1.f)
        {
            const glm::vec3 f = glm::normalize(d);
            const glm::vec3 r = glm::cross(f, glm::vec3{0.f, 0.f, 1.f});
            if (glm::length(r) > 1e-3f)
            {
                aim = hands::anglesFromVectors(f, glm::cross(glm::normalize(r), f));
            }
        }
        s.rot[h] = aimRotAtCrosshair(aim, h);
        if (meleeIn(h))
        {
            s.rot[h] = turnedHand(s.rot[h],
                                  {0.f,
                                   za::clamp(vr_flat_melee_hold_yaw.value, -90.f, 90.f),
                                   za::clamp(vr_flat_melee_hold_roll.value, -90.f, 90.f)},
                                  sideOf);
        }
        parryPose(s, h, root, in.eye, fwd, right, up, in.aim.y);
        if (h == HAND_MAIN)
        {
            glm::vec3 turn{0.f};
            s.pos[h] = overheadSwing(h, root, s.pos[h], in.eye, at, fwd, right, up, turn);
            s.rot[h] = turnedHand(s.rot[h], turn, sideOf);
        }
        out.pos[h] = s.pos[h];
        out.rot[h] = s.rot[h];
    }
    const SwingTimes w = swingTimes(weaponSwing, in.windup);
    const double     t = in.now - in.swingAt;
    out.swingPhase     = t < 0.0 || t > w.wind + w.top + w.strike + w.dwell + w.back ? 0 : t < w.wind ? 1 : 2;
    bot                = nullptr;
}

} // namespace qvr::flatplay

// view.c's V_CalcRefdef: a flatscreen player holding his crouch (Left Ctrl, +flatcrouch) sees from lower, the same
// vr_flat_crouch_drop the game poses his body with; and he sees from wherever vr_flat_cam_fwd / vr_flat_cam_up /
// vr_flat_cam_side put his eye -- forward, up and the view's own right, in the frame of the view this frame draws (its
// punch and idle bob included: the nudge is the view's, not the body's). This is the one place the mode moves the eye, so
// it is the one camera every aiming measurement reads: flatplay::crosshairRay takes the crosshair's ray from the origin
// set here and drawnOffset keeps the drawn hands on it, so the crosshair moves with the eye and the gun stays on the
// crosshair. His own origin, his collision box and the crouch's box are not touched (vr_hull.cpp, vr_server.cpp measure
// them from where he stands). Outside the mode, and in a chase view, the view is left exactly as it was.
// V_CalcRefdef: Quake's view bob (cl_bob) times this: sliding, vr_flat_slide_bob of it (slideBobScale); looking down in
// his own eyes, less (lookDownBobScale; a chase view as before); 1 outside the mode.
extern "C" float VR_FlatBobScale()
{
    if (!qvr::flatplay::active())
    {
        return 1.f;
    }
    return qvr::flatplay::slideBobScale() * (chase_active.value ? 1.f : qvr::flatplay::lookDownBobScale());
}

extern "C" void VR_FlatViewDrop(float* vieworg, const float* viewangles)
{
    if (!qvr::flatplay::active() || chase_active.value)
    {
        return;
    }
    const glm::vec3 nudge = qvr::flatplay::camShiftWorld(qvr::geom::vec(viewangles));
    vieworg[0] += nudge.x;
    vieworg[1] += nudge.y;
    // (deskcam: the body's own standing eyes, eyeLift, before the crouch's drop from them; terrainik3: unified 1P
    // camera follows the avatar's terrain drop when vr_body_ik_fp_special is 0)
    vieworg[2] += nudge.z + qvr::flatplay::eyeLift() - qvr::flatplay::crouchDrop() + qvr::flatplay::terrainCameraDrop();
    qvr::flatplay::traceCrouch(vieworg[2]);
    qvr::flatplay::traceViewOrg = {vieworg[0], vieworg[1], vieworg[2]};
}

// V_CalcRefdef, after VR_FlatViewDrop: dead, the view in the ragdoll's head as the headset's is (vr_death_view 2 or
// Vomit Mode; vr_deathview.cpp). Not in a chase view.
extern "C" void VR_FlatDeathView(float* vieworg, float* viewangles)
{
    if (!qvr::flatplay::active() || chase_active.value)
    {
        return;
    }
    if (qvr::flattp::followingBody())
    {
        // The third-person camera follows the ragdoll instead (vr_flat_tp_death; his request 2026-12-01): no death
        // view, the body's head drawn.
        qvr::deathview::clear();
        return;
    }
    glm::vec3 origin = qvr::geom::vec(vieworg), angles = qvr::geom::vec(viewangles);
    qvr::deathview::flatView(origin, angles);
    for (int i = 0; i < 3; i++)
    {
        vieworg[i]    = origin[i];
        viewangles[i] = angles[i];
    }
}

// svc_setangle (cl_parse.c, before VR_OnSetAngle takes the same message): the angle of a walk through a seamless teleporter
// (hands::portalCrossing). A headset's view is its own and only the play space turns; a flat-screen player's view IS this
// angle, and the server's has the pitch level and the yaw of a move a tick old: the look jumped at every gate. His view goes
// on from what it was, turned by the gate alone. The turn is not his, so the turn's lag does not take it either: the drawn
// gun stays where it was in the view. A plain teleporter, a level's start and a respawn have no crossing: set as sent.
extern "C" void VR_FlatPortalAngle(const float* before, float* angles)
{
    float turn = 0.f;
    if (!qvr::flatplay::active() || !qvr::hands::portalAnglePending(turn))
    {
        return;
    }
    angles[PITCH] = before[PITCH];
    angles[YAW]   = za::remainder(before[YAW] + turn, 360.f);
    angles[ROLL]  = before[ROLL];
    // (His velocity is turned with him, over a tick as the client lerps it: no kick of the sway from that either.)
    qvr::flatplay::feel().view.y      = za::remainder(qvr::flatplay::feel().view.y + turn, 360.f);
    qvr::flatplay::feel().noKickUntil = vr_gametime + qvr::flatplay::portalNoKickTime;
}

// V_CalcRefdef, after it: vr_flat_orbit's camera, off him: looking at his own pose from `yaw` degrees round the view,
// `dist` units off (Debug > Reports). A drawn view that far from his head is not his own eyes (viewIsHisOwn): the
// hands, the gun and the crosshair's ray stay as his head has them, so what is drawn is the pose he plays with.
extern "C" void VR_FlatOrbitView(float* vieworg, float* viewangles)
{
    if (!qvr::flatplay::active() || chase_active.value || qvr::flatplay::orbit.dist <= 0.f)
    {
        return;
    }
    const float     yaw = viewangles[1] + qvr::flatplay::orbit.yaw;
    const glm::vec3 fwd = qvr::hands::forward({0.f, yaw, 0.f});
    for (int i = 0; i < 3; i++)
    {
        vieworg[i] += fwd[i] * qvr::flatplay::orbit.dist;
    }
    vieworg[2] -= qvr::flatplay::orbit.down;
    viewangles[0] = qvr::flatplay::orbit.pitch;
    viewangles[1] = yaw + 180.f;
    viewangles[2] = 0.f;
}

// Quake/cl_main.c's CL_AccumulateCmd, once the frame's looking has all landed in cl.viewangles: the flatscreen look's
// window (vr_flat_pitch_up above, vr_flat_pitch_down below; Quake's pitch is positive looking down). Outside the mode the
// angle comes back as it was -- plain play and a headset keep cl_maxpitch / cl_minpitch, their own setting.
// Quake/cl_input.c's CL_BaseMove: the crouch keys held in water swim down (vr_flat_crouch_swim), 1; else 0.
extern "C" float VR_FlatCrouchSwim(void)
{
    return qvr::flatplay::crouchSwim();
}

extern "C" float VR_FlatPitchClamp(float pitch)
{
    return qvr::flatplay::pitchClamp(pitch);
}

// vr_units.hpp: the mode's fixed body height (vr_flat_body_height), whatever the headset's Height says; 0 outside it.
float qvr::units::flatEyeHeight()
{
    return qvr::flatplay::active() ? flatBodyEyeHeight() : 0.f;
}

float qvr::units::flatBodyEyeHeight()
{
    return za::clamp(vr_flat_body_height.value, 1.f, 2.2f);
}
