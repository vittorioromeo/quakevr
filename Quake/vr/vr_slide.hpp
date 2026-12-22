// vr_slide.hpp -- the slide, flatscreen and headset play's one (docs/vr-port/FLATPLAY.md, "Sliding"; archive/ROUND25.md,
// "Sliding in VR").
//
// One slide on the server for both ways of playing (VR_SlideMove, from SV_AirMove): a slide input held while running
// faster than vr_flat_slide_min along the floor starts it -- his speed boosted, then no walking and no ground friction but
// its own, a slope pulling him down it, a crouched box -- until he is slower than vr_flat_slide_end, lets go, jumps (a
// jump keeps the speed: Quake's air move), lies down or swims. Its stamina, its cooldown, its step up, its push of a prop
// and its charge into a monster are the same for both. Only the input differs:
//   - flatscreen play (-flatscreenmode): the crouch key (hull::flatCrouchHeld; vr_flat_slide gates it);
//   - a headset (vr_slide, experimental, default off): the turning stick pulled straight down (vr_input.cpp slideStick),
//     sent in the move's bit 14 (protocol::moveSlideBit; vr_server.cpp setHeadsetInput). Its box is the flat slide's
//     crouched one (vr_hull.cpp: his eyes taken as the flat slide's, slideEye); with vr_slide_camera his view eased down
//     to those eyes (viewDrop, on top of his tracked head), the body the flat slide's pose hung from it (vr_slide_body);
//     no FOV change.
// The client side of flatscreen play (the view's drop, its pose, the tests) is vr_flatmove.cpp's.

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "edict.h"


namespace qvr::slide
{

inline constexpr int   slots    = 17;   // the server's client numbers 1..16 (edicts 1..maxclients)
inline constexpr float jumpedUp = 60.f; // u/s up off the ground, the jump key held: a jump (it ends a slide)

// A client's slide (the server's, one per client number).
struct Slide
{
    bool        on{false};       // sliding (his ground move is the slide's)
    bool        held{false};     // his slide input (the crouch key, the stick's pull), last move
    bool        grounded{false}; // on the ground, last move
    bool        airborne{false}; // left the ground while sliding, not by a jump: the slide goes on when he lands
    double      cooldownUntil{0.0};
    double      endedAt{-1.0};  // the server's time the last slide ended (-1 none): headsetRising
    double      lastTime{-1.0}; // the server's time at the last move (a new map: the clock goes back)
    int         starts{0};
    int         groundSteps{0}; // this slide's moves on the ground and off it (the tests)
    int         airSteps{0};
    int         jumpEnds{0}; // slides a jump ended (the tests: a ramp or a step is no jump)
    const char* endWhy{""};  // why the last one ended (the tests, vr_flatmove_status)
    float       lastZ{0.f};  // his height at the last move (a step up's rise)
    float       startSpeed{0.f};
    // The slide's stamina (vr_flat_slide_stamina, in vr_flat_slide_stamina_parts parts vr_flat_slide_stamina_step s
    // apart: the first as it starts; one not yet due when it ends isn't charged).
    double startedAt{0.0};
    int    partsPaid{0};
    float  staminaPaid{0.f}; // this slide's stamina so far (the tests, vr_flatmove_status)
    int    tiredRefusals{0}; // slides not started for want of the first part (the tests)
};

// Client number `num`'s slide (1..16; anything else: a spare one nobody reads).
[[nodiscard]] Slide& state(int num);
// Every client's slide and headset slide input forgotten (resetServerWorld: every map and every loaded game, so a slide
// held through a load doesn't carry on from the loaded place; the slide's own clock check catches a new map's alone).
void resetServer();
// `ent`'s client number when it is a client on this server (1..16), else -1.
[[nodiscard]] int playerEdictNumber(const edict_t* ent);
// vr_flat_slide: flatscreen play's slide on.
[[nodiscard]] bool slideOn();
// The floor's normal under `ent`, no more than 4 units down (straight up when none is found; `found` says).
[[nodiscard]] glm::vec3 floorNormal(edict_t* ent, bool& found);
// The slide's stamina: its parts, a part's cost (0 when the slide is free), the parts now due paid.
[[nodiscard]] int   slideStaminaParts();
[[nodiscard]] float slideStaminaPart();
void                paySlideStamina(edict_t* ent, Slide& s, double now);
void                endSlide(Slide& s, double now);

// vr_server.cpp, every move of a headset client: its slide input held (the move's protocol::moveSlideBit: vr_slide's
// gesture held; a flatscreen client's crouch key is hull::flatCrouchHeld's).
void setHeadsetInput(const edict_t* ent, bool held);
// Player `ent`'s slide is on (off a ledge mid-slide too); false for anyone else (vr_hull.cpp: no lying down mid-slide,
// a headset's crouched box; vr_box3d_standing.cpp: a prop slid into).
[[nodiscard]] bool onServer(const edict_t* ent);
// Player `ent` a headset player (not flatscreen) sliding: his box the flat slide's crouched one (vr_hull.cpp).
[[nodiscard]] bool headsetOnServer(const edict_t* ent);
// The eyes over the feet the flat slide puts a flatscreen player's at (Quake's 46 less the crouch's and the slide's
// drops): the box a headset player's slide is given is the one these eyes get, the flat slide's.
[[nodiscard]] float slideEye();

// The local seat (hosted or predicted) sliding on the ground with a headset (vr_slide): the comfort
// vignette, the slide's sound; and the slide's pose wanted (off a ledge mid-slide too) with vr_slide_body.
[[nodiscard]] bool headsetSliding();
[[nodiscard]] bool headsetPose();

// The slide's turn of the body, flatscreen play's and a headset's one (his ask, 2026-11-21: a headset's legs the flat
// slide's way): its eased share (no stance turn, the hips and legs to the slide's way), the slide's way (degrees, kept
// from the last frame it was moving), the chest's turn back to the view (degrees about the trunk, + left), and the
// hips' yaw eased after where they are asked to face (vr_flat_slide_turn_smooth: the lag, its rate, a critically damped
// spring; `easing` while a slide's share holds it).
struct LegsTurn
{
    float lin{0.f};
    float yaw{0.f};
    float twist{0.f};
    float lag{0.f};
    float lagRate{0.f};
    float yaw0{0.f}; // the eased yaw last frame
    bool  easing{false};
};
// One step of it (flatplay poseHands; headsetLegs): `slide` the slide's pose wanted, `legs` the hips and legs to its way
// (vr_flat_slide_legs; a headset's vr_slide_legs), `view` the yaw the chest keeps facing (the flat view's; the tracked
// body's), `rest` the turn off it outside a slide (a flat long gun's stance; 0), `vel` the speed along the ground, `dt`
// seconds since the last step (0: the same frame again). The tunables are the flat slide's (vr_flat_slide_turn_time,
// _turn_smooth, _legs_twist, _back_start, _back_full). Returns the hips' yaw; t.twist the chest's turn back.
[[nodiscard]] float legsTurnStep(LegsTurn& t, bool slide, bool legs, float view, float rest, glm::vec2 vel, double dt);
// A headset's slide (vr_slide_legs): stepped once a frame from vr_hands.cpp with the tracked body's yaw; the drawn body's
// hips and legs turned off it by headsetLegsOff (degrees, + left) and its chest back by headsetLegsTwist (the avatar).
void                headsetLegs(float bodyYaw);
[[nodiscard]] float headsetLegsOff();
[[nodiscard]] float headsetLegsTwist();
// Player `ent` a headset player whose slide ended moments ago (vr_hull.cpp: his eyes, let down by the view drop, coming
// back up do not lay him down).
[[nodiscard]] bool headsetRising(const edict_t* ent);

// The headset's view drop (vr_slide_camera; vr_hands.cpp placeTracked, once the tracked head is placed): while this
// machine's player slides, units to let his whole tracked frame down (the head, the eyes, the hands, the body hung from
// them) so his eyes are the flat slide's (slideEye) -- from where his real eyes were as it started, his head's own
// moves still one to one on top -- eased in vr_slide_camera_time (critically damped) and back up after it.
// `eyeOverOrigin`: the tracked eyes' height (between them) over the client's player origin, undropped. 0 with
// vr_slide_camera 0 (the view at the real head, as before 2026-11-17).
[[nodiscard]] float viewDrop(float eyeOverOrigin);
// The drop easing (in or out): the comfort vignette counts it as a move.
[[nodiscard]] bool viewDropMoving();
// The drop as last stepped (the tests).
[[nodiscard]] float viewDropNow();
// The most the drop reached since the last reset (sysprefs: vr_mp_predict_report's view_drop_max, a headset on
// another's server), and its reset.
[[nodiscard]] float viewDropMax();
void                viewDropMaxReset();
// How far down the drop is, 0 (none) to 1 (all of the slide's way): the body's floor goes to the box's with it
// (vr_hands.cpp placeTracked).
[[nodiscard]] float viewDropShare();

// One step of the slide on the ground (the self-test drives it directly): the speed along the floor `vel`, the floor's
// normal, the move keys' way (unit, or zero), seconds. Out: the new speed along the floor; `ended` when it is slower
// than vr_flat_slide_end.
struct SlideStep
{
    glm::vec2 vel{0.f};
    bool      ended{false};
};
[[nodiscard]] SlideStep slideStep(const glm::vec2& vel, const glm::vec3& normal, const glm::vec2& wish, float dt);

// The slide's numbers: the server's cvars (tuning()); a remote headset client's replay runs on the server's, sent in
// his state (vr_predict.cpp, B14).
struct Tuning
{
    float least{0.f};       // vr_flat_slide_min: the speed it starts from, at least
    float top{0.f};         // vr_flat_slide_max
    float boost{0.f};       // vr_flat_slide_boost
    float end{0.f};         // vr_flat_slide_end
    float slope{0.f};       // vr_flat_slide_slope
    float steer{0.f};       // vr_flat_slide_steer (degrees a second)
    float friction{0.f};    // vr_flat_slide_friction
    float cooldown{0.f};    // vr_flat_slide_cooldown
    float staminaPart{0.f}; // slideStaminaPart() (0: free)
    float staminaStep{0.f}; // vr_flat_slide_stamina_step
    int   staminaParts{1};  // slideStaminaParts()
};
[[nodiscard]] Tuning tuning();
// ... the cvars alone, no stamina (a client that has not had the server's yet: no QuakeC asked).
[[nodiscard]] Tuning cvarTuning();
// slideStep on the given numbers (the one above: the server's).
[[nodiscard]] SlideStep slideStep(const glm::vec2& vel, const glm::vec3& normal, const glm::vec2& wish, float dt, const Tuning& t);
// endSlide with the given cooldown.
void endSlide(Slide& s, double now, float cooldown);

// One move of the slide, as SV_AirMove sees it (flatscreen play: VR_SlideMove) and as the moves do (a headset player's
// walk, vr_pmove.cpp: the server's and his replay's). One function for both: move().
struct MoveIn
{
    bool enabled{false}; // his way of playing slides (flatscreen: vr_flat_slide; a headset: always), not lying down
    bool held{false};    // his slide input this move
    int  waterLevel{0};
    bool walking{true};     // MOVETYPE_WALK
    bool onground{false};   // FL_ONGROUND
    bool jumpHeld{false};   // the jump key held, or not let go since his last jump (.button2; no FL_JUMPRELEASED)
    bool floorFound{false}; // the floor right under him, 4 units at most (looked for only when floorNeeded)
    glm::vec3 normal{0.f, 0.f, 1.f};
    float     originZ{0.f};
    float     dt{0.f};          // the move's seconds
    double    now{0.0};         // the slide's clock at the move (the server's time; a replay's own)
    float     staminaLeft{0.f}; // the stamina he has (a slide too tired for its first part does not start)
};
// Whether a move's slide needs the floor under him (MoveIn::floorFound, normal): his input held, or sliding.
[[nodiscard]] bool floorNeeded(const Slide& s, bool enabled, bool held);
// The move's slide: true when it moved him on the ground this move (no walk's friction nor acceleration then).
// `wishdir`, `wishspeed` the walk's wish; `velocity` his, changed.
[[nodiscard]] bool move(Slide& s, const MoveIn& in, const Tuning& t, const float* wishdir, float wishspeed, float* velocity);
// The slide's stamina parts now due, each paid by `pay` (a part's cost -> the share of it paid).
template <typename Pay>
void payParts(Slide& s, double now, const Tuning& t, Pay&& pay)
{
    while (s.on && t.staminaPart > 0.f && s.partsPaid < t.staminaParts &&
           now - s.startedAt + 1e-6 >= static_cast<double>(t.staminaStep) * static_cast<double>(s.partsPaid))
    {
        s.staminaPaid += t.staminaPart * pay(t.staminaPart);
        s.partsPaid++;
    }
}
// A slide on the ground climbs a step it meets on every move (SV_WalkMove's "no stairs up while jumping" waived: at a
// slide's speed FL_ONGROUND is off every other move, and the step's face stopped it).
[[nodiscard]] bool stepsUp(const Slide& s);

// The turning stick's slide gesture (vr_slide; vr_input.cpp): pulled within vr_slide_stick_angle degrees of straight
// down past vr_slide_stick_threshold, from the middle (a turn swept round to it never counts). `st` the stick,
// `allowed` whether it may start now (vr_slide on, on foot, out of water, in the game). Returns whether it is held (the
// stick's down then does nothing else: no +movedown, no turn).
[[nodiscard]] bool stickGesture(const glm::vec2& st, bool allowed);
[[nodiscard]] bool gestureHeld();

// The turning stick pulled straight down, as the slide's gesture reads it (the one rule: vr_slide_stick_angle and
// _threshold, armed back in the middle): its state, and a frame of it. Returns whether it is held; `started` set on
// the frame it begins. The slide's own and the crouch toggle's (vr_crouch_button 1, vr_seated.cpp).
struct StickGesture
{
    bool armed{true};
    bool held{false};
};
[[nodiscard]] bool stickDown(StickGesture& g, const glm::vec2& st, bool allowed, bool& started);

// VR_ClientInit: vr_slide_test.
void init();
// Every frame (vr_input.cpp): the running test.
void frame();
// Every frame of flatscreen play (vr_flatmove.cpp): vr_slide_pose_test.
void poseTestFrame();

} // namespace qvr::slide
