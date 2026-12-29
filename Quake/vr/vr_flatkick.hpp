// vr_flatkick.hpp -- flatscreen play's front kick (flatkick; his words 2026-12-01: "a flatscreen-only front kick mechanic
// bound to MMB by default ... The animation needs to involve the entire body of the player ... The kick should always aim
// for a torso-height target, it should be snappy and violent"; docs/vr-port/FLATPLAY.md, "The front kick").
//
// The kick key (vr_flat_key_kick, the middle mouse button) starts it: the kicking leg chambers (the knee up), extends (the
// foot out at the torso of what is in front, the sole first), holds, retracts and comes back down; both hands go a little
// down and back, the trunk leans back, the view tips and shifts with it and jolts on the impact. The game's kick lands as
// the leg reaches out (impulse 19, the game's VR_FlatKick: the two-handed shove's blow with the kick's numbers: stamina,
// push, knockdown chance; vr_melee_bash.cpp). Every part's time, curve and place is a Front Kick tunable.
#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

struct edict_s;
namespace qvr
{
struct VrKick;
}

namespace qvr::hands
{
struct State;
}

namespace qvr::flatkick
{
[[nodiscard]] VrKick sampleKick(int seat);
struct TestView;

// vr_flat_kick_now, vr_flat_kick_test, vr_flat_kick_aim_test, vr_flat_kick_report (Debug).
void init();
// jumpkick: vr_flat_kick_jump_test (vr_flatkick_jump.cpp): its command; its step once a frame (from frame()).
void jumpTestInit();
void jumpTestFrame(const TestView& input);
// kickmelee: vr_flat_kick_disarm_test (vr_flatkick_disarm.cpp): its command; its step once a frame (from frame()).
void disarmTestInit();
void disarmTestFrame(const TestView& input);
// kickaim: vr_flat_kick_tilt_test (vr_flatkick_tilt.cpp): its command; its step once a frame (from frame()).
void tiltTestInit();
void tiltTestFrame(const TestView& input);

// The kick key's press (flatplay's keys) or vr_flat_kick_now: a kick starts unless one runs or it cools down.
void press(const char* from);

// vrkick (his words 2026-12-02, vrtesthall_2026-12-02_17-33-33: "Could you also make the kick available in VR as well?
// ... It should behave pretty much the same as it does in flat screen"): the headset's kick input (vr_vrkick.cpp),
// press()'s kick (front, jumping, a stomp by the head's pitch; the same leg, body and blow). vrkick2 (his answer
// 2026-12-03: "Right stick click"): vr_kick, bound to the right stick's click (RTHUMB) by default.
// vr_kick (any key's bind), vr_kick_test (Debug > Tests).
void vrInit();
// The turning stick pushed straight up from the middle (vr_stick_up): 1 a flick kicks, 0 nothing (an old 2, the main
// hand's reload, too: noreloadbtn); `allowed`: on foot, out of the water, in the game, the stick not aiming a
// teleport. True while it is held so (its +moveup not sent then).
[[nodiscard]] bool vrStickUp(float x, float y, bool allowed);
// vrkick2: a kick pressed within `seconds` whose blow is not sent yet stops (no blow, no cooldown): the menu's both
// sticks clicked, the right one's click first (vr_input.cpp menuGestureButton).
void cancelPress(double seconds);
// ... how many it stopped (vr_kick_test).
[[nodiscard]] int cancels();
// vr_kick_test's step, once a frame (from frame()).
void vrTestFrame();

// Once a frame from flatplay::frame (`on`: the mode runs): the kick stepped, the game told as the leg reaches out.
void frame(bool on);

// After the rest of flatplay's pose (poseHands): both hands down and back by the kick's share.
void apply(hands::State& s);

// Whether a kick runs now (from the chamber to the foot back down).
[[nodiscard]] bool busy();
[[nodiscard]] bool jumping();

// The drawn body's kicking leg (vr_avatar_legs.cpp solveLeg, the local player's own body only): `side` 0 the body's
// left, 1 its right; `hip` the thigh's top, `thigh`/`shin` the bones' lengths. The leg goes out along the view's level
// frame, not the body's (kick2h: a long gun's stance turns the hips off the view).
// Moves `target` (the ankle) and `kneeDir` by the kick's share (the chamber: the knee up to the chest; the extension:
// the foot out at the aim) and sets `stretch` (1 ..vr_flat_kick_stretch: both bones' lengths times it, to reach);
// false when this leg is not kicking.
[[nodiscard]] bool leg(int side, const glm::vec3& hip, float thigh, float shin, glm::vec3& target, glm::vec3& kneeDir, float& stretch);
// The kicking leg as solved (solveLeg, after leg()): the hip, the knee, the ankle and the bones' unstretched lengths,
// for vr_flat_kick_report and vr_flat_kick_test (the knee's height, its bend's side, the stretch, the foot on the view).
void legPosed(int side, const glm::vec3& hip, const glm::vec3& knee, const glm::vec3& foot, float thigh, float shin);
// The kicking foot's toes (the sole to the target, the toes up off the shin `shinDir`) and that turn's share; 0: none.
[[nodiscard]] float footToes(int side, const glm::vec3& shinDir, glm::vec3& toes);
// jumpkick: the kicking foot's turn (`rot`, the foot's basis from footToes) by a jumping kick's own Jumping Foot
// Yaw/Pitch/Roll (vr_flat_kick_jump_foot_*); nothing for a kick on the ground. jumpkick2: on the shin's frame (`shin`:
// the shin bone's basis, x down the shin, y its side): the foot first made level with the shin (no sideways bend at the
// ankle), Pitch about the shin's side, Roll a turn about the shin itself (the toes towards the other leg, the sole kept
// level with the shin), Yaw about the world's up. stomp2: a stomp's foot replaced: the standing foot's flat pose
// (`toe`: the bind's toe off the ankle, on the foot's level frame: forward, left, up) on the ground's normal, turned by
// Foot Pitch/Yaw/Roll at Top eased to at Contact.
void footTurn(int side, const glm::vec3& toe, const glm::mat3& shin, glm::mat3& rot);
// stomp2: the kicking foot as drawn (its final basis `rot`, the ankle `pos`; `toe` and `shin` as footTurn's), after the
// pose. jumpkick2: a jumping kick's ankle measured off the shin (Posed::ankleRoll / ankleTurn).
void footPosed(int side, const glm::vec3& toe, const glm::mat3& shin, const glm::mat3& rot, const glm::vec3& pos);

// The review pictures' moments (seconds from the press, the running kick's): halfway up, the chamber's peak (the
// hand-off), halfway out, full extension, halfway back, halfway down (Misc/quakevr/flat_kick_strip.py's labels).
inline constexpr int shotCount = 6;

// kicks (vr_flat_kick_jump_hold): a jumping kick's leg held out through the air, the running (or last) kick's.
struct JumpHold
{
    bool   holding{false};  // held at full extension now
    bool   done{false};     // the hold over (or never started: a ground kick)
    double from{0.0};       // when it began (vr_gametime)
    float  heldFor{0.f};    // seconds held
    int    frames{0};       // frames held
    int    end{0};          // why it ended: 1 the foot met something (the blow), 2 the ground near, 3 the cap, 4 off
    bool   endAir{false};   // the player still in the air as it ended
    int    endFrame{-1};    // host_framecount then
    int    met{0};          // what the foot met (an edict number; end 1)
    float  endHeight{-1.f}; // jumpkick2: units from his feet down to the ground as it ended (-1 none within 512)
    float  endFall{0.f};    // ... his fall's speed then (units/s, + down)
};
// jumpkick (vr_flat_kick_jump_test): the kicking leg as last posed, off its hip (the knee, the ankle), its kick's time
// (seconds from the press) and the leg's chamber share then; false before any frame of the running kick.
struct Posed
{
    glm::vec3 knee{0.f}, foot{0.f};
    float     since{0.f};
    float     c{0.f};
    float     e{0.f};      // kicks: the leg's extension share then (1 full)
    bool      air{false};  // the player in the air then (cl.onground off)
    float     hipUp{0.f};  // the hip over the drawn origin then
    glm::vec3 kneeAt{0.f}; // stomphold: the knee in the world (the knee and the foot above are off the hip)
    // jumpkick2 (a jumping kick's foot): degrees the foot is bent sideways at the ankle off the shin (its side axis out
    // of the plane square to the shin; + the sole turned in, towards the other leg), and turned about the shin (+ the
    // toes towards the other leg).
    bool  ankleSeen{false};
    float ankleRoll{0.f};
    float ankleTurn{0.f};
};
[[nodiscard]] bool posed(Posed& out);

// The trunk's lean back (degrees, about the body's left: negative leans back), vr_avatar.cpp's solveTorso.
[[nodiscard]] float torsoLean();

// The view's share of the kick (VR_FlatViewLean, vr_flatmove.cpp): `angles` += pitch, 0, roll; `shift` the eye's move
// in the world (back and down off the view's level frame at yaw `yaw`).
void view(float yaw, glm::vec3& angles, glm::vec3& shift);

// The torso-height aim (shared by the game's VR_FlatKick and the drawn leg): what is in front of `player` (a monster or
// a thing a shove moves: solid, damageable) within vr_flat_kick_aim_cone degrees of the level look at `yaw` and
// vr_flat_kick_aim_range units, the nearest; its torso's height (vr_flat_kick_aim_torso of its box up from its bottom).
// None in front: the player's own torso height. On the VM that runs now (the server's).
// kickaim (his words 2026-12-01, words_1201flat item 6: "Make the kicky and jump kick target slightly affected by the
// crosshair/camera aim, but not too much"): the camera's pitch `pitch` (degrees, down +) tilts the kick (aimTilt): the
// foot's line from the hip turned down or up by the tilt (z), lower things in reach when it looks down.
struct Aim
{
    bool  found{false};
    float z{0.f};         // the world height the kick goes for
    int   target{0};      // its edict number (0: none)
    float dist{0.f};      // how far it is (horizontally, from the player's origin)
    float tiltPitch{0.f}; // kickaim: the camera's tilt of it (degrees, down +; aimTilt)
    float tiltYaw{0.f};   // ... and to the side (degrees, + to his left; the cone's axis)
};
[[nodiscard]] Aim torsoAim(const edict_s* player, float yaw, float pitch);

// kickaim2 (his words 2026-12-01, words_1201flat3 item 6: "The target location feels a bit off on enemies"; kickspot's
// findings applied, his "Yes"): the units ahead of `player`'s origin (level, at `yaw`) the game's kick sweep reaches,
// its pad included (VR_FlatShove's kick, vr_flatkick_spot.cpp's numbers). vr_flat_kick_aim_range 0 aims only this far
// (plus vr_flat_kick_aim_margin).
[[nodiscard]] float sweepFar(const edict_s* player, float yaw);
// kickaim2: units the sweep's middle is moved to his right (toward the kicking leg: vr_flat_kick_sweep_side, its sign
// by vr_flat_kick_leg), so the blow lands where the drawn foot does.
[[nodiscard]] float sweepSide();

// kickaim: the camera's share of the kick's way: vr_flat_kick_tilt_share of the camera's pitch (off level; degrees, down +)
// and of its yaw off the kick's front `frontYaw`, each capped (vr_flat_kick_tilt_down, _up, _yaw). The flat kick's front is
// the view's own yaw (kick2h), so its yaw tilt is 0 there: the cap holds for a kick whose front is the body's.
struct Tilt
{
    float pitch{0.f};
    float yaw{0.f};
};
[[nodiscard]] Tilt aimTilt(float frontYaw, float camYaw, float camPitch);

// mpgame (his MP notes 2026-12-07: "the front kick's vertical target follows the camera aim (look up = kick higher),
// clamped to a maximum height"): the most the kick aims over his feet (vr_flat_kick_aim_max: a grunt's head).
[[nodiscard]] float aimMax();
// The height the kick goes for: its level aim `levelZ` (a target's torso, else his own) with the foot's line from his
// hip turned by the camera's tilt `tiltPitch` (aimTilt, down +; looking up the camera's own pitch at Camera Up Share 1),
// kept between the floor's reach and aimMax over `bottom` (his box's). The server's (torsoAim) and a client's (ownAim).
[[nodiscard]] float tiltedZ(float levelZ, float originZ, float bottom, float tiltPitch);
// The same from his own standing box at origin height `originZ` and the camera's `pitch` alone (nothing aimed at): a
// client of another server's drawn kick (no server VM here), the server's rule with nothing in front.
[[nodiscard]] float ownAim(float originZ, float pitch);


// The game's last kick (vr_melee_bash.cpp VR_FlatKick, and the two-handed shove's for comparison): what the tests read.
struct GameReport
{
    int   kicks{0};     // VR_FlatKick calls
    int   shoves{0};    // VR_FlatShove calls with both hands
    float aimZ{0.f};    // the height the kick's sweep went at
    float torsoZ{0.f};  // the target's torso height (aim found) or the player's own
    int   target{0};    // its edict number
    int   hits{0};      // what the sweep met
    float push{0.f};    // the push handed to the blow (the shove's times vr_flat_kick_push)
    float stamina{0.f}; // the stamina cost asked (VR_Bash_Pay)
    float chance{0.f};  // the last knockdown roll's chance (VR_Knockdown_Try)
    int   downs{0};     // VR_Knockdown_Try's rolls under the chance (down; a stagger's balance under half)
    // kickhit: what the blow met besides monsters, the props it pushed, the stamina a miss paid.
    int   struck{0};         // the kick's contact: 0 none, 1 a wall (the world, a brush), 2 a prop's mesh
    int   struckEnt{0};      // ... its edict number (0 the world)
    float struckDist{0.f};   // ... units from the foot's path's start (the hip) to the contact
    int   struckSound{0};    // ... the melee hits played there (VR_FlatKick_Strike: its sound, effects, a wall's dent)
    float struckDamage{0.f}; // ... the damage dealt to damageable ones, summed
    // kicksound: the last kick on the level or a loose thing that takes no damage (VR_FlatKick_Sound): the wall jump's
    // impacts started there and the material they are of ("" none: a crate's, a body's hit).
    int         wallSounds{0};
    const char* wallMaterial{""};
    int         props{0};          // loose props pushed (pushProps)
    int         propNum{0};        // ... the first one's edict number
    int         missed{0};         // blows that met nothing (no monster, prop or wall)
    float       missPaid{0.f};     // ... the last one's stamina asked
    float       staggerCarry{0.f}; // the last flat blow's stagger's planned carry (units: ragdollStagger)
    int         tiredStaggers{0};  // flat blows out of stamina that staggered a monster all the same (VR_Knockdown_Try)
    // stagger2: flat blows on a monster already staggering (VR_Knockdown_Restagger), those that toppled it, the last
    // one's topple chance.
    int   restaggers{0};
    int   restaggerTopples{0};
    float restaggerChance{0.f};
    float tiltPitch{0.f}; // kickaim: the last kick's camera tilt (Aim's)
    float tiltYaw{0.f};
    float viewPitch{0.f}; // ... the player's view pitch it was made from (the server's, degrees down +)
    bool  jump{false};    // jumpkick: the last kick was a jumping one (its Jumping multipliers)
    float damage{0.f};    // jumpkick: the last kick's damage handed to the blow (the shove's times the kick's)
    float launch{0.f};    // kickmomentum: the last flat blow's speed into a monster, units/s (its push's and the run's)
    float carried{0.f};   // ... the run's share of it (vr_shove_run_carry, vr_flat_blow_momentum)
    float run{0.f}; // ... the run's speed along the blow carried, units/s (times those two; before the enemy's mass)
    // kickmelee: the kicks' foot on armed enemies' weapons (VR_FlatKick_Weapons), counted over all kicks.
    int       weaponNear{0};    // the last kick's monsters near the foot's path (armed or not)
    int       weaponTries{0};   // armed enemies near the foot's path asked (VR_AG_BlowOnWeapon)
    int       disarms{0};       // ... disarmed by it
    int       parried{0};       // ... that parried it
    float     strikeSpeed{0.f}; // the last kick's foot speed on a weapon (m/s: gameStrikeSpeed)
    glm::vec3 footFrom{0.f};    // the last kick's foot path (footPath: the hip to full extension)
    glm::vec3 footTo{0.f};
    // kickmelee2: the foot's melee hits (VR_FlatKick_Melee: a body or a damageable thing struck as a punch strikes), all kicks.
    int   footMelee{0};
    int   footLanded{0};   // ... that T_Damage_VRMelee counted as a melee blow landed on it (vr_melee_blows)
    float footZone{-1.f};  // the last one's hit zone (hit_zone: -1 none read)
    float footDamage{0.f}; // ... the health it took
    float footAsked{0.f};  // ... the damage it was dealt (before its hit zone and armour)
    float footPlates{0.f}; // ... its armour plates' type then (vr_ar_type: 0 none)
    float footPlated{0.f}; // ... the damage its plates took (vr_ar_last_save: VR_AgArmor_Damage)
    int   footWounds{0};   // ... the wound events it sent (kicks: a kick's blunt hit none, a stomp's its bleeding)
    // kickdisarm2: the last weapon the exact test asked (FootBlow::exact): the foot's surface's nearest to the weapon's
    // own shape along its path (units), where along it (0 hip .. 1 full extension) it came within the margin (-1
    // never), and how far sideways from the enemy's middle the foot was there (-1 never met).
    float     footWeaponGap{999.f};
    float     footWeaponAt{-1.f};
    float     footWeaponAside{-1.f};
    float     footWeaponAhead{0.f}; // ... and how far in front of its middle (towards the kicker)
    glm::vec3 footWeaponA{0.f};     // ... that weapon's line then (its grip end and its far end: VR_AG_WeaponLine)
    glm::vec3 footWeaponB{0.f};
    // kickdisarm3: the last kick's spot (kickSpot: where its blow lands, vr_flat_kick_debug's marker) on an armed enemy:
    // its edict number (0 none), the spot's gap to its weapon's own shape less the foot's radius (999 none asked), and
    // the kicks whose weapon strike the spot made (the foot's path missed it or met it on the torso), all kicks.
    int   spotEnt{0};
    float spotWeaponGap{999.f};
    int   spotStrikes{0};
};
[[nodiscard]] GameReport& gameReport();

// kickhit: a blow's contact with the world or a loose prop (its mesh) on the line `from`..`to` (the server's): `stop`,
// how far along it the foot's centre stops, `radius` short of the surface (0..1 of the line; 1: nothing met); where it
// met the surface and its normal; the edict met (0: the world; a brush entity, a prop). On the server's VM.
struct Contact
{
    bool      hit{false};
    bool      prop{false}; // a Box3D shape or a melee target such as a mounted torch
    int       ent{0};
    float     stop{1.f};
    float     dist{0.f}; // units from `from` to the surface met
    glm::vec3 point{0.f};
    glm::vec3 normal{0.f};
};
[[nodiscard]] Contact contact(const edict_s* player, const glm::vec3& from, const glm::vec3& to, float radius, bool strike = false);
// The kicking foot's path for the game (the server's, at the blow): from the hip to full extension as this player's
// move reports it, else estimated from his box at `aimZ` (vr_flat_kick_aim_up over it).
void footPath(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to);
// The same estimated from his box alone (no valid kick pose, or kickspot's idle marker).
void footPathEstimate(const edict_s* player, float yaw, float aimZ, glm::vec3& from, glm::vec3& to);
// A blow's push on the loose props along `from`..`to` (and as far again `across` to either side): each one met pushed
// where met along the line at `speed` units/s, `mass` kg behind it (box3d::push). How many; the first's edict number
// into `first`. On the server's VM.
int pushProps(const glm::vec3& from, const glm::vec3& to, const glm::vec3& across, float speed, float mass, int& first);

// While the game's VR_FlatKick runs (a scope): the blow's helpers it shares with the shove scale by the kick's numbers.
[[nodiscard]] bool gameKicking();
struct Physical
{
    bool      active{};
    float     power{1.f};
    glm::vec3 from{}, to{}, dir{};
};
Physical          physical(const edict_s* player);
bool              pushFoot(const Contact& hit, const glm::vec3& dir, float speed);
[[nodiscard]] int trackedFlags(const edict_s* player);
// What the strike being run costs times a button's: vr_bodytrack_slime_stamina from the tracked legs, else 1.
[[nodiscard]] float trackedStaminaMul(const edict_s* player);
[[nodiscard]] float blowYaw(const edict_s* player, float viewYaw);
// `jump`: a jumping kick (jumpKick), its Jumping multipliers on top of the kick's.
void setGameKicking(bool on, bool jump = false);
// jumpkick: `player`'s kick is a jumping one: pressed in the air as his seat draws it, else (a client's) he is off the
// ground at the blow. On the server's VM.
[[nodiscard]] bool jumpKick(const edict_s* player);
// The kick's numbers while VR_FlatKick runs (vr_flat_kick_stamina, _push, _damage; a jumping kick's times its
// vr_flat_kick_jump_*); 1 for any other blow. The stamina's includes trackedStaminaMul.
[[nodiscard]] float gameStaminaMul(const edict_s* player);
[[nodiscard]] float gamePushMul();
[[nodiscard]] float gameDamageMul();
// What a flat-screen player's kick or shove is times the headset's (vr_flat_kick_scale_*, vr_flat_shove_scale_*).
struct FlatScale
{
    float stamina{1.f};
    float push{1.f};
    float damage{1.f};
    float knockdown{1.f};
};
[[nodiscard]] FlatScale flatScale(bool kick);
// While a flat blow (the kick, a flat shove: VR_FlatShove's VR_Bash_Land) lands (kickhit: a monster out of the
// stamina's stagger slides only as far as its stagger would have carried it, VR_Knockdown_Try).
[[nodiscard]] bool gameFlatBlow();
void               setGameFlatBlow(bool on);
// kickmomentum: vr_flat_kick_hit_test's running blows land as if he ran into the enemy this fast (units/s along the
// blow, the game's running carry; the shove's vr_test_shove_run alike); 0 while no such blow (his own velocity).
[[nodiscard]] float testRunSpeed(const edict_s* player);

// kickmelee (his words 2026-12-01: the kick and the jump-kick "should share the same code paths and interactions as
// other melee attacks such as punches"): while VR_FlatKick_Weapons asks an armed enemy whether the kick struck its
// weapon, the punch's own test (VR_AG_BlowOnWeapon, asked for hand -1) reads the foot's blow from here instead of a
// hand's: its path (the hip to full extension), its radius, its speed (m/s) and velocity (units/s). On the server's VM.
struct FootBlow
{
    bool      on{false};
    glm::vec3 from{0.f};
    glm::vec3 to{0.f};
    float     radius{0.f};
    float     speed{0.f};
    glm::vec3 vel{0.f};
    // kickdisarm2 (his words 2026-12-01: "only disarm if the kick ends up hitting the weapon almost exactly"): its foot
    // must come within `margin` of the weapon's own shape (no gun hand, no strike padding), off the enemy's torso
    // (under `torso` sideways from its middle and under `front` in front of it) (vr_flat_kick_disarm_exact, _margin,
    // _torso, _front); off, the punch's broader test.
    bool  exact{false};
    float margin{0.f};
    float torso{0.f};
    float front{0.f};
    // kickdisarm3 (his words 2026-12-01, words_1201flat5 item 6: "with the debug visualization clearly showing that the
    // kick target is the enemy's gun disarm volume, the kick fails to disarm the enemy"): the blow's spot (kickSpot),
    // the sweep's landing on the body it meets first: `spotOfs` that enemy (its progs offset; 0 none), seen from `eye`
    // (his head). With vr_flat_kick_disarm_spot the exact test also takes the line from `eye` to the spot within
    // `margin` of its weapon's shape as the foot on it (the marker on the gun as he sees it; the torso zone not asked):
    // the drawn path, aimed vr_flat_kick_aim_up over the torso height, passes over a gun held low or meets one held
    // across the body near its middle (the torso zone) while the blow lands on the gun.
    int       spotOfs{0};
    glm::vec3 spot{0.f};
    glm::vec3 eye{0.f};
};
[[nodiscard]] FootBlow& gameFoot();
// kickdisarm3: the kick's spot for `player` looking at `yaw`, `pitch` (spot(): the body the sweep meets first, where;
// vr_flat_kick_debug's marker): that body's progs offset (EDICT_TO_PROG) into `targetOfs`, its edict number into
// `targetNum`, the point into `at` and where it is seen from (the blow's head point) into `eye`; false when the sweep
// meets no body (or the camera asks a stomp). On the server's VM (vr_flatkick_disarm.cpp).
[[nodiscard]] bool kickSpot(const edict_s* player,
                            float          yaw,
                            float          pitch,
                            int&           targetOfs,
                            int&           targetNum,
                            glm::vec3&     at,
                            glm::vec3&     eye);
// kickdisarm3 (the test's placing): the path `a`..`b`'s gap to the grunt's (its progs offset) weapon in hand's own
// shape (VR_AGS_HullGap's part 1, no padding); 999 when it holds none. In the game (vr_armedgrunt_parry.cpp).
[[nodiscard]] float gameWeaponGap(int gruntOfs, const glm::vec3& a, const glm::vec3& b);
// kickdisarm2 (vr_flat_kick_disarm_test's placing): the grunt's (its progs offset: EDICT_TO_PROG) weapon in hand's line
// now (VR_AG_WeaponLine: its grip end `a`, its far end `b`); false when it holds none. In the game
// (vr_armedgrunt_parry.cpp); on the server's VM.
[[nodiscard]] bool gameWeaponLine(int gruntOfs, glm::vec3& a, glm::vec3& b);
// The kick's foot speed on what it strikes (vr_flat_kick_strike_speed; a jumping kick's times vr_flat_kick_jump_push).
[[nodiscard]] float gameStrikeSpeed();

// kickstomp (his words 2026-12-01, words_1201flat2 item 2: "make the kick action perform a stomp when looking almost
// straight down (add tolerance), so that I can stomp enemies on the ground? Should deal roughly the same damage as a punch
// and have a lower stamina cost than a front kick"; vr_flatkick_stomp.cpp). On the ground with the camera
// vr_flat_kick_stomp_pitch or more down, the kick key stomps: the same chamber (the knee up), then the foot down onto the
// spot vr_flat_kick_stomp_ahead ahead (impulse 114, the game's VR_FlatStomp, instead of the kick's 19: no torso aim, no
// camera tilt). Whether a kick pressed now with the camera at `pitch` (degrees, down +; 0..360 read as -180..180) stomps.
[[nodiscard]] bool stompWanted(float pitch);
// Whether the running kick is a stomp.
[[nodiscard]] bool stomping();
// What a stomp of `player` facing `yaw` comes down on: the nearest knocked-down enemy (vr_knockdown) or corpse (health
// 0 or under) that takes damage, lying on his floor within vr_flat_kick_stomp_radius of the spot
// vr_flat_kick_stomp_ahead ahead of him. A standing enemy is never stomped. On the server's VM.
struct Stomp
{
    Contact   contact{}; // the descending sole, including level geometry and mounted targets
    glm::vec3 from{};
    bool      found{false};
    int       target{0}; // its edict number (0: none)
    glm::vec3 spot{0.f}; // the spot on his floor (his box bottom) the foot comes down on
    glm::vec3 at{0.f};   // where it meets the target (the spot within its box, at its top), else the spot
};
// stomp3 (his words 2026-12-01, words_1201flat5 item 1: "The stomp target should also be influenced by the crosshair
// aim a little bit"): `pitch` (the camera's, degrees down +) moves the spot from vr_flat_kick_stomp_ahead towards where
// the crosshair meets his floor by vr_flat_kick_stomp_aim_share (stompAhead). Loose Box3D props lying on his floor are
// stomped too (pushed, their material's sound; a hit only if they take damage).
[[nodiscard]] Stomp stompAim(const edict_s* player, float yaw, float pitch);
// stomp3: units ahead of `player` (his origin, level) the stomp's spot lies with the camera `pitch` down (degrees, down
// +): Ahead moved Aim Share of the way to where the line from his eyes along the pitch meets his floor (his box bottom).
[[nodiscard]] float stompAhead(const edict_s* player, float pitch);
// stomp3: the torso's twist to the left through a stomp (degrees, + to the left; vr_flat_kick_stomp_twist), 0 else.
[[nodiscard]] float torsoTwist();
// stomp3: the shift the running kick or stomp gives hand `hand`'s place now (apply's; the tests' continuity check).
[[nodiscard]] glm::vec3 handsShift(int hand);
// stompside: which way a stomp's sideways Weapon rows (Right, Yaw Left, Roll) go for hand `hand`: +1 as set, -1 mirrored.
// A hand with its own weapon its own side (dual wielding: the left, off hand's mirrored); an empty hand the other hand's
// (one weapon in both hands: both the side of the hand that holds it, mirrored when that is the left); no weapon: +1.
[[nodiscard]] float stompSide(int hand);
// stomphold: the turn a running stomp gives hand `hand` now (degrees: muzzle up, to the left, clockwise roll seen from
// behind; Front Kick: Stomp: Weapon Pitch/Yaw/Roll, Raise's blended into Stamp's on the body's curves; the yaw and the
// roll times stompSide), 0 else; and Quake angles `angles` so turned (apply's).
[[nodiscard]] glm::vec3 handsTurn(int hand);
[[nodiscard]] glm::vec3 turnedAngles(const glm::vec3& angles, const glm::vec3& turn);
// stomphold: vr_flat_kick_stomp_gun_test (vr_flatkick_stompgun.cpp): its command; its step once a frame (from frame()).
void stompGunTestInit();
void stompGunTestFrame();
// stomp2 (his words 2026-12-01, words_1201flat4 item 2: "two-phase animation like the kick ... The knee should be
// raised up, and then it should hold there for a split second, and then it should stomp down forcefully. ... anything
// that allows me to calculate and tweak the foot angle and also the target position for the foot would be great"). The
// running stomp's part: 0 none (no stomp running), 1 the raise, 2 the hold at the top, 3 the stomp down, 4 the settle
// (the foot planted from the contact), 5 the recovery.
[[nodiscard]] int stompStage();
// ... its parts' times (seconds, its own speed; Front Kick: Stomp: Raise/Hold/Stomp/Settle/Recover Time).
struct StompTimes
{
    float raise{0.f}, hold{0.f}, stomp{0.f}, settle{0.f}, recover{0.f};
};
// The stomping foot: at the contact (the first frame of the settle, the game's stomp sent then) and as last drawn.
struct StompFoot
{
    bool      contact{false};        // the contact seen this stomp (the fields below to `roll`)
    int       contactFrame{-1};      // host_framecount then
    int       sentFrame{-1};         // the frame the game's stomp (impulse 114) was sent
    glm::vec3 target{0.f};           // the drawn foot's target (Ahead, Foot Target Forward/Side, Foot Height)
    glm::vec3 foot{0.f};             // the ankle then
    glm::vec3 ground{0.f, 0.f, 1.f}; // the ground's normal under the stomp's spot
    glm::vec3 sole{0.f, 0.f, 1.f};   // the sole's normal (the foot's up, the standing foot's world up turned with it)
    float     tilt{0.f};             // degrees between the sole's normal and the ground's
    float     pitch{0.f}, yaw{0.f}, roll{0.f};  // the foot's turn off flat (toes down +, toes out +, outer edge up +)
    float     ahead{0.f}, side{0.f}, over{0.f}; // the target off him: ahead, out to the leg's side, over his floor
    bool      drawn{false};                     // the foot drawn this stomp (the debug's axes):
    glm::vec3 at{0.f};                          // ... the ankle now
    glm::vec3 axToes{1.f, 0.f, 0.f}, axSide{0.f, 1.f, 0.f}, axSole{0.f, 0.f, 1.f}; // ... its toes, left, sole normal
    // stomp3: the swooshes (the knee up at the press, the stomp down at its start): the frame each played, its volume.
    int   swooshUpFrame{-1}, swooshDownFrame{-1};
    float swooshUpVolume{0.f}, swooshDownVolume{0.f};
    float ahead0{0.f}; // the spot's Ahead at the press (stompAhead: the crosshair's share in)
    bool  body{false}; // a body (or prop) stomped: the foot follows it down Push Depth, held to the recovery
};
[[nodiscard]] const StompFoot& stompFoot();
// The game's stomps (VR_FlatStomp; the tests read it).
struct StompReport
{
    int   stomps{0};    // VR_FlatStomp calls
    int   hits{0};      // ... that met a body
    int   target{0};    // the last one's target (0: none)
    float asked{0.f};   // ... the damage it dealt (before the hit zone and armour)
    float damage{0.f};  // ... the health the target lost
    float stamina{0.f}; // ... the stamina asked (a miss: the miss share)
    float punch{0.f};   // ... a punch's damage then (Fist Damage times the melee multiplier and quad's)
    float quad{1.f};    // ... quadkick: the kick key's quad extra then (vr_flat_kick_quad_damage with the quad, else 1)
    // stomp3: the impact's sound (the material's name: "flesh", a prop's, the floor's "wood"/"metal"/"stone"; "" none)
    // and the sounds sent; the push on a ragdoll or prop (the speed asked, the struck point's velocity right after);
    // a corpse's limb (its piece, -1 none) and the damage's multiplier for it (1: none).
    const char* material{""};
    int         sounds{0};
    bool        pushed{false};
    glm::vec3   pushWant{0.f};
    glm::vec3   pointVel{0.f};
    int         limbPiece{-1};
    float       limbMul{1.f};
    bool        prop{false}; // the target a loose prop (not a body)
    float       ahead{0.f};  // the spot's Ahead (stompAhead at the player's view pitch)
};
[[nodiscard]] StompReport& stompReport();
// vr_flat_kick_stomp_test (vr_flatkick_stomp.cpp): its command; its step once a frame (from frame()).
void stompTestInit();
void stompTestFrame(const TestView& input);

// kickspot (his words 2026-12-01, words_1201flat3 item 6: "add a debug option to see where the front kick would hit (like a
// 3D spot)? The target location feels a bit off on enemies, I would like to see it and be able to tweak it";
// vr_flatkick_spot.cpp, FLATPLAY.md "Kick tuning"). Where the kick key pressed now by `player` looking at `yaw`, `pitch`
// (degrees, down +) would land, as the game's blow decides it (vr_melee_bash.cpp VR_FlatShove's kick, VR_Bash_FindNow): the
// torso aim's height (torsoAim); the sweep: a segment across his front at that height, starting VR_FLATSHOVE_OUT ahead of
// his head, swept forward in 4 steps over the reach, each body's box (a monster's model: hitmodel) grown by the pad; no body
// met: the foot's path's contact (a wall, a brush, a prop's mesh); looking down past the stomp's pitch on the ground: the
// stomp's spot (stompAim). On the server's VM.
struct Spot
{
    bool stomp{false};
    int  kind{0};        // 0 nothing met (the foot's full extension), 1 a body the sweep meets, 2 a wall or a brush,
                         // 3 a prop's mesh, 4 a stomp's body
    int       target{0}; // what it meets (edict number; 0 the world or nothing)
    int       bodies{0}; // how many bodies the sweep meets (the game's blow lands on each)
    int       step{-1};  // the sweep's step (0..3) that meets the body
    bool      precise{false}; // ... its model tested (hitmodel), not its box
    glm::vec3 point{0.f};     // the marker: where it meets it
    Aim       aim;
    glm::vec3 head{0.f}; // the blow's start (VRGetHeadPos: headpos, else his eyes)
    glm::vec3 grip{0.f}; // the sweep segment's middle at its first step (at the aim's height)
    glm::vec3 fwd{1.f, 0.f, 0.f};
    glm::vec3 across{0.f};                // the segment's half (to his right)
    float     reach{0.f};                 // how far forward it sweeps
    float     pad{0.f};                   // the bodies' boxes (models) grown by this
    float     tol{0.f};                   // ... a model's by the melee tolerance too
    glm::vec3 pathFrom{0.f}, pathTo{0.f}; // the foot's path (the hip to full extension; a stomp's: to its spot)
};
[[nodiscard]] Spot spot(const edict_s* player, float yaw, float pitch);
// vr_flat_kick_debug on in flatscreen play with a game here (the flat overlay draws the debug lines then).
[[nodiscard]] bool spotShown();
// The view's debug draws: the marker, the sweep's hull, the foot's path (vr_flat_kick_debug).
void spotDraw();
// vr_flat_restagger_test (vr_flatkick_restagger.cpp; stagger2): its command; its step once a frame (from frame()).
void restaggerTestInit();
void restaggerTestFrame(const TestView& input);

} // namespace qvr::flatkick
