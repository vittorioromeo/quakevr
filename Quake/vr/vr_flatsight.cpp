// vr_flatsight.cpp -- the flatscreen player's ironsight, and his free hand on a grip. Read vr_flatsight.hpp for what
// the two parts do; here is how they are measured.
//
// The grip. The view already offers the held weapon's two-handed grip point every frame it draws a weapon:
// hands::State::grip2H[holding], the hotspot it chose for the helping hand, placed with the muzzles (vr_view.cpp's
// placeHotspots, vr_view_weapon.cpp's chooseGrip). A placed point is only good for the frame it was placed in, so it is
// carried to this frame's pose the way a muzzle is -- from hands::State::placedFrom, where the hand was when the view
// placed it (the same carry hands::handMuzzle uses for the shot). The empty hand is eased onto it, starting from where
// flatplay put it (its support pose), and vr_twohand.cpp's apply runs over the pose: standing on the hotspot it takes
// hold by its own tolerances (foregripTake 5.5 units to take, foregripKeep 20 times the hotspot's stickiness to keep),
// its helpKind is 1, the game code gets the two-handed aiming bits, and the weapon's weight, recoil and spread become
// the two-handed ones. E's reach is added on top of the pin, staying inside the keep. Only a weapon whose model has
// such a hotspot ahead of the holding hand is held this way (carryToGrip, in apply): any other keeps flatplay's pose,
// and a weapon whose Two-Handed setting is "Not Allowed" is refused by vr_twohand itself. Dual wielding never enters
// here: both hands hold, so there is no empty hand to put anywhere, and their pose is today's.
//
// A flatscreen hand is always gripping (vr_client.cpp's gripping), so there is no press for a hotspot to be taken on:
// the frame this pose brings the empty hand onto the grip is stood in for that press by twohand::armFlatGrip, armed
// once per arrival and let go the frame it leaves. Everything else -- goodDistance, goodDot, the stickiness, the
// weapon's own setting -- is vr_twohand's, unchanged.
//
// What vr_twohand turns of a hand's angles is put back afterwards -- in a headset the gun's own turn *is* the aim, but
// on the flat screen the crosshair is, and the shots must go along it (vr_flatplay.cpp's own rule). What is kept is the
// grip: the help, its transition, and everything the game code reads off them.
//
// The ironsight. Only for a gun with a sight line (sightalign::sightLine: a rear and a front point on its model, the
// same ones Align Sights to My Aim reads; the melee weapons have none) held in one hand alone. The hand is solved from
// them: the sight line, as the hand holds it (noteDrawn: measured off the weapon as drawn), turned onto the crosshair's
// ray and slid along it until the rear sight stands vr_flat_ads_relief from the eye. So both sights lie on the ray
// whatever the weapon, the field of view or the eye's nudges, with no number per weapon. flatplay::drawnOffset does the
// same solve last, from the camera the frame is drawn with (drawnSight): the looks are spent out over the travel, and
// nothing else moves the drawn gun off it. The game's hand stands at the same place, its muzzle on the drawn gun's
// (centreOnSight), turned to shoot at what the crosshair is on (the aim, below): the bore lies under the sights, so the
// two turns differ a little. vr_flat_ads_screen_x / _y move the whole sight picture on the screen: the ray itself turns
// (rayDir), so the sights stay on it and the crosshair and the shots go with them. The field of view narrows with the
// travel (vr_flat_aim_fov, through VR_FlatAdsFov in gl_screen.c); the engine's own IN_FovScale keeps the crosshair's
// speed on the screen, and the HUD does not scale with the FOV.
//
// The walls. A held weapon goes back along the way into the body until it is out of them (pushBack: handpose::gunBack,
// the headset's stop's points and traces): towards its shoulder, along the ray in the ironsight, whose sights stay on
// it. It is the game's pose that moves: the gun aims from where it is pushed to, and the shots leave from there. Models
// stop the drawn gun as they do in a headset (vr_modelcollide.cpp, run by the view whatever the mode).
//
// The aim. A gun (one with a sight line, in either hand, ironsight or not) points from its muzzle at what the ray
// through the middle of the screen hits (aimAtPoint): traced every pose, as the shot's line is (vr_trace_client.hpp,
// including the remote client's map), far along the ray if nothing is there. QC's shots leave along the shot's angles
// on the line through the muzzle (VR_ShotBackPoint, from behind it: what the muzzle stands in is hit too), so they go
// through the crosshair's point wherever the muzzle stands: offsets, the eye's nudges, near targets. A point nearer
// than aimMinAhead past the muzzle (a wall in his face, the gun inside a monster's box) is not pointed at: no gun
// turned back on itself. The muzzle is carried with the hand's turn, not only its move (muzzleNow, notePlaced): the
// turn moves it, and the shot must leave from where the aim was measured. flatplay::drawnOffset eases the drawn gun
// onto this turn.
//
// None of it runs outside flatscreen play: every entry point says so, and a headset run is untouched.

#include "vr_flatsight.hpp"
#include "vr_player_controls.hpp"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include "vr_climb.hpp"
#include "vr_drill.hpp"
#include "vr_rigstudio.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_flathand.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatattach.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatreload.hpp"
#include "vr_flatswap.hpp"
#include "vr_flatswim.hpp"
#include "vr_flatspeedfov.hpp"
#include "vr_flattp.hpp"

#include "vr_api_host.h"
#include "vr_api_runtime.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_2.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_drill.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_avatar.hpp"
#include "vr_client.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "vid.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_revspin.hpp"
#include "vr_flatplay.hpp"
#include "vr_flat_motion.hpp"
#include "vr_flycam.hpp"
#include "vr_geom.hpp"
#include "vr_handpose.hpp"
#include "vr_hands.hpp"
#include "vr_protocol.hpp"
#include "vr_sightalign.hpp"
#include "vr_trace_client.hpp"
#include "vr_tracy.h"
#include "vr_weapon_ids.h"
#include "vr_twohand.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/Tan.hpp"


namespace qvr::flatsight
{

namespace
{

using flatplay::ease;

// The state for the session (no function-local statics: CODE_STYLE.md).
struct SightTransient
{
    bool keyWas{false};    // that button, as the ironsight's, last frame: a press edge
    bool keyWaits = false; // ... pressed in a reload that blocks the ironsight, held since: on as it ends
    int  toggles{0};

    double lastTime{-1e9};    // the eases below step once a frame (the pose is made several times a frame)
    bool   gripWanted{false}; // what apply found last frame: a grip to hold, a weapon to centre
    bool carryToGrip{false}; // ... a grip a pose carries the free hand to (flatfix4: pinTakes), whatever holds it off now
    int       carryWhy{0};   // ... the grip's case behind it, as bits (statusLine's "grip case": carryBits)
    glm::vec3 pinPoint{0.f}; // the grip's point the pin takes the free hand to, this frame's pose (pinToGrip; pinPoint)
    bool      pinPointOk{false};
    bool      adsWanted{false};
    float     gripT{0.f};      // how far the empty hand has gone onto the grip (0: flatplay's own support pose)
    bool   heldOffPose{false}; // last frame: vr_twohand held the free hand on a grip no pose carries it to (keptGrip)
    bool   keptGrip{false};    // ... it did, or did until its let-go, and gripT is still easing the hand off that grip
    float  adsT{0.f};          // how far the held weapon has come onto the crosshair
    float  zoomT{0.f};     // how far a zoom-only gun has come towards the middle of the screen (vr_flat_zoom_centre)
    bool   zoomWas{false}; // last frame: the zoom-only aim was asked for (its engaging edge: the visor's shimmer)
    double zoomEngageAt{-1e9}; // when it was last engaged (vr_gametime)
    glm::vec3 zoomShift{0.f};  // how far zoomCentre moved the holding hand this pose (world, units)

    int  holding{-1};     // this frame: the hand that holds a weapon while the other is empty (-1: neither)
    int  helping{-1};     // ... and the empty hand that holds on to it
    bool pinned{false};   // it was put on the weapon's hotspot (the weapon has one)
    int  edgeFrame{-1};   // the frame the arrival at a grip was decided in (the pose is made several times a frame)
    bool armed{false};    // ... and the press it stands for, kept for both poses of that frame
    bool atGrip{false};   // last frame: the empty hand stood on a hotspot (its own take distance) -- the edge
    int  lastHolding{-1}; // last frame's pair: a weapon changing disarms the hand that was reaching
    int  lastHelping{-1};
    // The stance (vr_flat_stance; stanceAndLook): a long gun with a two-handed hotspot turns the torso, and the free
    // hand's drawn place and turn are the hotspot's (a look: its game hand stays where the pose has it).
    bool  stanceWanted{false}; // this frame's gun is such a gun
    bool  stanceGun{false};    // ... and its hand comes in for it: not on a real grip, whose pose stays the game's own
    float stanceT{0.f};        // how far the torso has turned
    float stanceSign{-1.f};    // which way (the free hand's shoulder forward); kept for the way back
    bool  stancePistol{false}; // a pistol's stance, not a long gun's (vr_flat_stance_pistol); kept for the way back
    int   stanceHand{-1};      // the hand holding the gun it is for, the same
    bool  lookWanted{false};   // the free hand is going to the hotspot
    bool  lookFast{false};     // ... or was taken off it by a punch or E (or the hands' swap): off as fast as a grip's
    bool  lookSwap{false};     // the hands' swap is under way: on and off at a grip's pace (vr_flat_swap_look)
    bool  lookFar{false};      // ... its arm can't reach it, in this pose
    float lookT{0.f};          // how far it has gone
    float lookTarget{1.f};     // how far it goes, its arm's need allowing (hands on the body)
    float lookSlide{0.f}; // how far down the fore-end from the hotspot it holds, where the arm can't take the hotspot (units)
    int lookHand{-1};        // the hand that is, or was last, on it
    glm::mat3 lookView{1.f}; // the view's frame (forward, right, up) and pitch as the stance was last decided: elbowPole's
    float lookPitch{0.f};
    int spot[2]{-1, -1}; // each hand's weapon's two-handed hotspot (view::twoHandSpot), as the hand held it when last drawn
    glm::vec3       spotLocal[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // ... in that hand's frame
    const qmodel_t* spotModel[2]{nullptr, nullptr}; // ... measured on this model (kept while a wall turns it)
    float           armHip{0.f}; // the share of its arm the free hand uses on it: the gun where the hipfire pose has it
    float           armSight{0.f}; // ... and on the sight's place
    glm::vec3 drawnLocal{0.f}; // the free hand as drawn last frame, in the held hand's frame (forward, right, up), and how it
    glm::vec3 drawnTurn{0.f}; // is turned there: what the status prints against the hotspot
    bool      drawnKnown{false};
    glm::vec3 spotHandOff{
        0.f}; // the free hand fully on the hotspot, against the hotspot (its own offsets: noteDrawn), and for which
    const qmodel_t* spotHandModel{nullptr}; // gun
    glm::vec3       shift{0.f};             // how far the holding hand moved onto the sight's place (world, units)
    float           offBefore{0.f};         // its muzzle off the crosshair's ray before the move, and after it (units)
    float           offAfter{0.f};
    float offAsked{0.f}; // ... which the sight's place asks to be this (the bore under the sights, the travel's share)
    glm::vec3 muzzleLocal[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each muzzle in its hand's frame (forward, right, up), as
    bool      muzzleKnown[2]{false, false};                   // the view last placed it (notePlaced)
    glm::vec3 drillAxis[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // (drillflat) a held drill's bit's way in its hand's frame
    bool      drillAxisKnown[2]{false, false};              // (forward, right, up), as last drawn (noteDrawn)
    float     drillBlend[2]{};                              // idle wall pose to running bit, advanced once per frame
    glm::vec3 drillIdleRot[2]{};          // pre-drillHold rotation so drillAimLast doesn't double-blend
    float     drillPushNeed[2]{0.f, 0.f}; // ... pushed out along its line onto the crosshair's point (drillHold): the
    float     drillPush[2]{0.f, 0.f};     // way this pose asks, and eased (frame)
    float     drillDepthNeed[2]{-1.f, -1.f}; // ... how far along the crosshair's ray its point is (-1: no drill
    float     drillDepth[2]{-1.f, -1.f};     // aimed), and eased (frame): the point its line is put on
    float     drillTurnNeed{0.f}; // (drillfeel) the torso's turn for a drill in two hands, the other shoulder forward
    float     drillTurn{0.f};     // (degrees, stanceYaw's sign), and eased (frame)
    glm::vec3 gripLocal[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each weapon's two-handed grip in its hand's frame, as the
    bool      gripKnown[2]{false, false};                   // view last placed it, and the thrust's other-hand slide
    float     gripSlide[2]{0.f, 0.f};                       // then (notePlaced; gripPull)
    glm::vec3 drawnMuzzle[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the muzzle as last drawn, and the drawn gun's angles
    glm::vec3 drawnRot[2]{glm::vec3{0.f}, glm::vec3{0.f}};    // (noteDrawn; drawnGun: vr_flat_xhair_probe's gun line)
    bool  aimBlocked[2]{false, false}; // something lies between the muzzle and what the crosshair is on (aimAtPoint)
    float sightAngle{0.f};             // the same offset as an angle, at the muzzle's own distance (degrees)

    // The sight line as each hand held it when last drawn, in that hand's frame (noteDrawn): what the ironsight is
    // solved from. For this model only: another weapon has no sight known until it is drawn.
    glm::vec3       sightRear[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3       sightFront[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    const qmodel_t* sightModel[2]{nullptr, nullptr};
    glm::vec3 stock[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the weapon's rear off its hand, in the view's frame (stockOff)
    const qmodel_t* stockModel[2]{nullptr, nullptr};
    float           relief{0.f}; // this pose's eye relief: vr_flat_ads_relief, as far as the arm allows (reliefFor)

    float backNeed[2]{0.f, 0.f};  // how far each hand's weapon must go back to be out of the walls, this pose's measure
    float swingStop[2]{0.f, 0.f}; // how far a melee weapon's swing was stopped short of the walls this pose (pushBack)
    // Each hand's pose as its swing's stop left it (pushBack): this frame's (at swingPoseTime)
    // and the frame's before, the one its path goes on from; valid while it swung with the stop on.
    glm::vec3 swingPos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 swingRot[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      swingValid[2]{false, false};
    glm::vec3 swingPrevPos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 swingPrevRot[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    bool      swingPrevValid[2]{false, false};
    double    swingPoseTime[2]{-1e9, -1e9};
    float     back[2]{0.f, 0.f};                          // and how far it is back, eased once a frame (pushBack)
    glm::vec3 backWay[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the way it goes, in the view's frame
    float tiltNeed[2]{0.f, 0.f}; // how far each drawn weapon's muzzle must tilt up to be out of what the way back can't clear
    float tilt[2]{0.f, 0.f}; // (degrees, this pose's measure) and how far it is tilted up, as drawn (wallTilt)
    bool  tiltWanted[2]{false, false}; // the wall needs the tilted pose this frame (tiltNeedFor)
    float tiltOn[2]{0.f, 0.f}; // how far into the tilted pose, 0..1 over vr_flat_wall_tilt_time (eased: smooth01)
    bool  wallWanted[2]{false, false}; // a hipfire weapon pushed back or tilted at a wall this frame (pushBack)
    float pinShare{0.f};       // how far the free hand is on the grip this frame: gripT less the wall state's let-go
    float wallOn[2]{0.f, 0.f}; // how far into the wall state, 0..1 over vr_flat_wall_tilt_time (eased: smooth01): more
                               // room back for the gun, and the free hand off its grip (wallLetGo)
    float freeNeed[2]{0.f, 0.f}; // a let-go free (empty) hand's share of the way to its side that keeps it off the walls (freeOffWall)
    float freeBack[2]{0.f, 0.f}; // and that share eased: in at backIn, out at backOut
    float roomNeed[2]{0.f, 0.f}; // the further way back the turned weapon (as drawn) needs past `most` (units; pushBack)
    bool eyeCapped[2]{false, false}; // and that room was cut short by wallEyeLeastCm this frame (the status prints it)
    float raiseNeed[2]{0.f, 0.f}; // in the wall state, how far up (straight up) the weapon goes into the view (raiseFor)
    float raise[2]{0.f, 0.f};     // and how far up it is, eased once a frame as the way back
    int   probes{0}; // the weapon's probes (gunDepth, gunNearest) this frame, and last frame's (the status)
    int   probesLast{0};
    float tiltPitch[2]{0.f, 0.f}; // the tilted pose's pitch, following tiltNeed (held as it eases out)
    float tiltShare[2]{0.f, 0.f}; // the share of the yaw and roll (the sighted share: tiltNeedFor's sightFade)
    float tiltAngle[2]{0.f, 0.f}; // the whole drawn turn (degrees: wallTilt, wallBlocksFire)
    float tiltDepth[2]{0.f, 0.f}; // how deep in the walls it stood before the tilt, and after it (units; the status prints them)
    float tiltLeft[2]{0.f, 0.f};
    bool floorMet[2]{false, false}; // lying down, the gun in the floor this frame: its tilt is the floor's (vr_flat_prone_floor)
    float floorDepth[2]{0.f, 0.f}; // and how deep its deepest point was, before the tilt (units; floorHit)
    glm::vec3 floorAt[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // that point off the hand, in the gun's frame (forward, right, up)
    glm::vec3 tiltPivot[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // what it turns round, off the hand in the view's frame
    // Along a wall (vr_flat_wall_slide): met at a slant the weapon lies flat along it, turned level out of it, and goes out
    // along the wall's normal; met head-on it goes back and tilts up as above. One share between the two (slideFor).
    float slideWanted[2]{0.f, 0.f}; // this pose's share from the angle it meets the wall at (1: along it, 0: head-on)
    float slide[2]{0.f, 0.f};       // and that share eased once a frame (pushBack reads it)
    // slideFor set it at once this pose (nothing drawn of the wall yet): the pose's searches read none of it before
    // (WallMemo: a later pose of the frame with another slide is searched the same)
    bool  slideAtOnce[2]{false, false};
    float bend[2]{0.f, 0.f}; // (wallpull) how far out and down the way back bent round the shoulder this frame (units)
    float wallElbow[2]{0.f, 0.f}; // (btnhand6) elbowPole's wall share, eased once a frame (wallElbowTime)
    float upElbow[2]{0.f, 0.f};   // (ladderelbow) elbowPole's look-up share, its fall eased once a frame (upElbowWant)
    bool  slideMet[2]{false, false}; // the weapon met a wall this pose (slideWanted is measured, not held from before)
    glm::vec3 slideNormal[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // the wall's level normal, out of it, last met (world)
    float flatYawNeed[2]{0.f, 0.f}; // the level turn out of the wall it needs (degrees, signed: + to the left), this pose
    float flatYaw[2]{0.f, 0.f};     // and as drawn, eased once a frame (drawnTurn)
    float upAngle[2]{0.f, 0.f}; // the drawn turn less that level one: the tilt up (degrees: wallBlocksFire, the ironsight's block)
    float slideInto[2]{0.f, 0.f}; // the status's: the angle into the wall last met (degrees), how deep, and the push's most
    float slideDepth[2]{0.f, 0.f};
    float slideMost[2]{0.f, 0.f};

    float gripOff{0.f}; // the grip's own measures, printed by the status: the free hand off the hotspot, less
    float gripDot{0.f}; // its bias, and the hands' line against the held hand's forward (vr_2h_angle_threshold)
    float handGap{0.f}; // the hands' distance, and the muzzle's off the held hand (twohand's beforeMuzzle)
    float muzzleGap{0.f};
    float gripReach{0.f}; // where the weapon's grip is from the hand holding it, in that hand's own frame
    float gripFwd{0.f};   // (read before this file moves the free hand onto it: the flat pose's own reach)
    float gripRight{0.f};
    float gripUp{0.f};

    float     fovNarrow{0.f};   // the field of view the ironsight is narrowing by this frame (gl_screen.c reads it)
    float     baseFov{90.f};    // the view's own field of view before the ironsight's narrowing (fov's last call)
    glm::vec3 sightMuzzle{0.f}; // where the sight's place has the muzzle, this pose (world; the travel's share of it)
};
using Sight = player::State<AimState, SightTransient>;

// The crosshair's stop within one pose (apply): its line traced once, asked for again (aimAtPoint, the shot's point,
// the stance) with the same line and nothing in the world moved since: the same point. Each pose begins it afresh.
struct CrossMemo
{
    int       frame{-1};
    double    mtime{-1.0};
    bool      armed{false}; // (apply under way)
    bool      valid{false};
    glm::vec3 org{0.f}, end{0.f}, point{0.f};
};
// The frame's wall searches (flatsight1; pushBack, wallSearch). The pose is made three times a frame in flatscreen play
// (flatplay::poseHands: at the frame's start, for the move, for the view), and against a wall a hand's searches trace
// some 1,300 lines (0.6 ms): each hand's are kept with what they read (WallKey), and a pose of the same frame made from
// the same reads takes what they found (WallFound). Standing at a wall the three poses are the same; turning, the
// move's and the view's (the frame's start comes before the turn); walking, none.
struct WallKey
{
    int             frame{-1}; // host_framecount: the world, the eases and the settings stay put within a frame
    int             slot{-1};  // the weapon in the hand, and its model (its points: handpose::gunDepth)
    const qmodel_t* model{nullptr};
    int             holding{-1};
    bool            punching{false};
    bool            muzzleValid{false};
    bool            muzzleKnown{false};
    bool            sightPosed{false};
    bool            floor{false};    // floorCounts
    glm::vec3       aim{0.f};        // the view
    glm::vec3       org{0.f};        // the crosshair ray's start
    glm::vec3       viewAngles{0.f}; // cl.viewangles (flatplay::stockBackMost)
    glm::vec3       velocity{0.f};   // cl.velocity (the walk ahead)
    glm::vec3       head{0.f};       // the pose: the eye, the body (the torso's capsules: stockBackMost)
    glm::vec3       headAngles{0.f};
    glm::vec3       playerOrigin{0.f};
    glm::vec3       lean{0.f};
    float           bodyYaw{0.f};
    float           crouchRatio{0.f};
    float           headHeight{0.f};
    glm::vec3       pos{0.f}; // the hand, its weapon's muzzle, its shoulder
    glm::vec3       rot{0.f};
    glm::vec3       muzzle{0.f};
    glm::vec3       shoulder{0.f};
    glm::vec3       stock{0.f}; // st().stock (stockOff)
    float           fovY{0.f};  // the sight's ray and the raise (r_refdef.fov_y)
    float           adsT{0.f};  // the frame's eases (st())
    float           relief{0.f};
    float           wallOn{0.f};
    float           slide{0.f};
    glm::vec3       slideNormal{0.f};
    bool            backDrawn{false}; // st().back: only drawn or not (slideFor)
    float           flatYaw{0.f};
    float           tilt{0.f};
    float           tiltOn{0.f};
    float           tiltShare{0.f};

    [[nodiscard]] bool operator==(const WallKey&) const = default;
};

// What a hand's searches found: the Sight measures wallSearch sets (eachFound), the way back and its most.
struct WallFound
{
    glm::vec3 way{0.f};
    float     roomMost{0.f};
    float     backNeed{0.f};
    float     raiseNeed{0.f};
    float     roomNeed{0.f};
    float     tiltNeed{0.f};
    float     tiltDepth{0.f};
    float     tiltLeft{0.f};
    float     tiltShare{0.f};
    float     slideWanted{0.f};
    float     slide{0.f};
    float     slideInto{0.f};
    float     slideDepth{0.f};
    float     slideMost{0.f};
    float     flatYawNeed{0.f};
    float     floorDepth{0.f};
    bool      tiltWanted{false};
    bool      wallWanted{false};
    bool      slideMet{false};
    bool      eyeCapped{false};
    bool      floorMet{false};
    bool      slideAtOnce{false};
    glm::vec3 slideNormal{0.f};
    glm::vec3 floorAt{0.f};
    glm::vec3 tiltPivot{0.f};
};

struct WallMemo
{
    bool      valid[2]{false, false};
    WallKey   key[2]{};
    WallFound found[2]{};
    double    lastTime[2]{0.0, 0.0};
};

// A seat's ironsight, its crosshair memo and its wall searches' (SPLITSCREEN.md, phase 4a): the seat owns it
// (seat::Part::FlatSight).
struct SeatSight
{
    Sight     st;
    CrossMemo crossMemo;
    WallMemo  wallMemo;
};

// splitscreen (SPLITSCREEN.md, phase 4a): the current seat's (seat::Part::FlatSight)
[[nodiscard]] SeatSight& seatSight()
{
    return seat::part<SeatSight>(seat::current(), seat::Part::FlatSight);
}
[[nodiscard]] Sight& st()
{
    return seatSight().st;
}
[[nodiscard]] CrossMemo& crossMemo()
{
    return seatSight().crossMemo;
}
[[nodiscard]] WallMemo& wallMemo()
{
    return seatSight().wallMemo;
}

constexpr float gripEase = 9.f; // how fast an empty hand travels onto a grip, and back off it (1/s)
constexpr float lookEase = 2.5f; // how fast the free hand travels onto a long gun's hotspot and back off it (1/s): about 0.4 s
constexpr float stanceEase    = 2.5f; // and how fast the torso turns, the same
constexpr float longGunMuzzle = 9.5f; // a gun's muzzle this far from the hand holding it (units) makes it a long gun.
                                      // Measured: revolver 8.4, nail pistol 3.9; nail gun 10.8, super shotgun 11.4, shotgun 14.0
constexpr float lookBack = 0.03f; // the free hand goes back on the hotspot under lookKeep less this share of the arm
constexpr float visorShimmerSeconds = 0.4f; // the zoom visor's shimmer and scan as it engages (zoomVisor)
constexpr float aimTimeMin = 0.05f;  // vr_flat_aim_time's shortest travel, and what a smaller nonzero setting reads as
constexpr float aimTimeMax = 1.f;    // and its longest
constexpr float aimFar     = 4096.f; // nothing on the crosshair's ray: the gun points this far along it
constexpr float aimMinAhead = 12.f; // what the crosshair is on nearer than this past the muzzle, along the ray: not pointed at
constexpr float aimFullAhead = 24.f; // and from this far on the muzzle's own place is the shot's; between, its start eases onto the ray
constexpr float aimBlockedBy = 1.f; // the muzzle's line stopping this far short of what the crosshair is on: blocked
constexpr int aimSteps = 8; // the turn moves the muzzle the aim is measured from: each pass closes most of what is left
constexpr float minFov = 20.f;       // the ironsight never takes a view under this field of view (degrees)
constexpr float sightMoveMax = 10.f; // a gun's own ironsight placing (fsight_fwd / _right / _up) at most this far (units)
constexpr float sightPitchMax = 20.f; // and its turn (fsight_pitch) at most this many degrees
constexpr float reliefMin = 3.f; // vr_flat_ads_relief's range, and the nearest a wall pushes the rear sight to the eye
constexpr float reliefMax = 30.f;
constexpr float handNearEye = 7.f; // the hand on a gun whose sights stand far ahead of it (the laser cannon's) is no nearer the
                                   // eye than this along the line: the rear sight waits further out, the arm is not crushed
constexpr float lookKeep = 0.98f; // the free hand goes off the long gun's hotspot past this much of what its arm holds a hand at
constexpr float lookSoftFrom = 0.9f; // hands on the body: it starts going off here, all of it by lookKeep (the pose keeps the hotspot
                                     // within vr_flat_keep_grip, 0.87, so it holds on at any look: phase 3; it was 0.78)
constexpr float armKeep = 0.97f; // the sight's hand keeps inside this much of what the arm holds a hand at
constexpr float spotKeepAds = 0.95f; // sighted in a stance, the gun stands where the free arm reaches its hotspot within this much
constexpr float lookSoftFromAds = 0.96f; // and the free hand starts going off it past this much, all of it by its whole reach
constexpr float lookKeepAds = 1.f;
constexpr float spotKeepHip = 0.88f; // hipfire, the same: the pose keeps the hotspot within vr_flat_keep_grip (0.87), and past this it slides
constexpr float spotReliefMin = 9.5f; // sighted, the hotspot brings the rear sight no nearer the eye than this: the slide does the rest
constexpr float slideKeepAhead = 3.f; // the free hand slid down the fore-end stays this far ahead of the holding hand (units)
constexpr float gripKeep = 0.92f; // and the other hand's grip inside this much: the arm bent, not straight
constexpr float elbowUpFrom = 15.f; // elbowPole: the free arm's elbow starts going under the gun from this far up (degrees)
constexpr float elbowUpFull = 60.f; // and is all the way there by this far up (smooth between)
constexpr float wallElbowFull = 3.f; // elbowPole: the gun hand's elbow is all the way out with its gun this far back off a wall (units)
constexpr float wallElbowDown = 0.5f; // and goes this far down per its way out
// (btnhand6) and comes out over at least this long (s), and goes back as long: the gun meets a wall at once, nearly
// (backIn), and the elbow went 8.8 units out in a frame (vrtesthall's ladder, the launcher's hand)
constexpr float wallElbowTime = 0.15f;
constexpr float screenMax     = 25.f; // vr_flat_ads_screen_x / _y's range: percent of the screen's height
constexpr float backIn = 80.f; // how fast a weapon goes back from a wall it meets (1/s: at once, nearly, as vr_model_collide's)
constexpr float backOut       = 12.f; // and comes out again as the wall clears: no jump
constexpr float wallArmMax    = 20.f; // vr_flat_wall_arm_keep's range (units)
constexpr float wallMarginMax = 24.f; // vr_flat_wall_margin's range (units)
constexpr int swingStopPasses = 4; // a swing's stop at a wall (pushBack): passes at most, each from where the last left it
constexpr float swingStopSlack    = 0.25f; // and done once no deeper than its bite and this (units)
constexpr int   swingStopHalvings = 8;     // then by the weapon's own depth, found in this many halvings
constexpr int   swingPathHalvings = 10;    // or where its own path from the frame before met the wall
// At a wall a gun turns muzzle up only (vr_flat_wall_tilt's pose; his choice, 2026-11-07: the left, right and down
// poses of the third pass looked wrong); a melee weapon only goes back (flatplay::meleeIn). What the turn leaves in the
// wall, the weapon goes further back for (pushBack's room, roomFor): past the fold and the stock's place, the arm into
// the torso, the hand up to wallPastShoulder past its shoulder.
constexpr float wallEyeLeastCm = 15.f; // the status's `eyecap`: the weapon's nearest point nearer the eyes than this (cm)
constexpr float wallPastShoulder = 3.f;  // the hand this far past its shoulder at most, along its way back (units)
constexpr float shoulderKeepMax  = 0.8f; // vr_flat_wall_shoulder_keep's range (shares of the arm's reach)
constexpr float wallHandRoom = 1.f; // the hand's own point this far off a wall at least (units; vr_flat_wall_margin if less)
constexpr float     wallRaiseMost = 12.f; // vr_flat_wall_raise lifts the weapon this far at most (units), straight up
constexpr glm::vec3 worldUp{0.f, 0.f, 1.f};
constexpr float wallRaiseDownFrom = 0.342f; // and less looking down past 20 degrees (its sine), none by 50 (raiseFor)
constexpr float wallRaiseDownTo   = 0.766f;
constexpr int wallRaiseHalvings = 4; // and, where the full lift meets a ceiling, halves its way down to what clears this many times
constexpr float wallRoomStep     = 2.f; // the room's search: in steps this long (units), then halved this many times
constexpr int   wallRoomHalvings = 5;
constexpr float wallStockKeep = 0.f; // in the wall state the stock comes to the chest, not into it (units of vr_flat_clear_stock)
constexpr float     wallAheadMost = 48.f;
constexpr glm::vec3 aheadBoxMin{-16.f, -16.f, -8.f}; // his box's way ahead: its width, short (no floor or ceiling)
constexpr glm::vec3 aheadBoxMax{16.f, 16.f, 8.f}; // the walk ahead's push back is measured this far at most (units: only its start matters)
constexpr float wallInShare = 0.35f; // the wall state eases in over this share of vr_flat_wall_tilt_time (out over all of it)
constexpr float freeRoom = 2.f; // a let-go free hand's point stays vr_flat_wall_margin and this much more off a wall (units: the fist round it)
constexpr int   freeHalvings  = 8;    // the free hand's way off a wall: halved this many times
constexpr float freeOut       = 2.f;  // its place at its side: this far out past its shoulder (units, level)
constexpr float freeDown      = 0.8f; // and this share of the arm's reach below it
constexpr float wallStateFrom = 0.5f; // a push back of more than this (units), or a tilt, is the wall state
constexpr float wallTiltMax   = 85.f; // vr_flat_wall_tilt's range (degrees)
constexpr float tiltFrom = 0.25f; // the weapon this deep in a wall at the most the way back takes it (units): its muzzle tilts
constexpr float tiltStep = 10.f; // the tilt's search: tried in steps this big (degrees), then halved this many times
constexpr int   tiltHalvings = 3;
constexpr float tiltTimeMax  = 1.5f; // vr_flat_wall_tilt_time's range (seconds)
constexpr float tiltPitchEase = 4.f; // in the pose, its pitch follows the least that clears at this many over vr_flat_wall_tilt_time (1/s)
constexpr float tiltRateMost = 450.f; // the drawn tilt turns at most this fast (degrees a second: 6.25 a frame at 72 Hz)
constexpr float tiltYawMax  = 60.f;   // vr_flat_wall_tilt_yaw's range (degrees)
constexpr float tiltRollMax = 90.f;   // vr_flat_wall_tilt_roll's range (degrees)
constexpr float tiltBlocksFire = 5.f; // a gun turned more than this out of a wall does not fire (flatsight::wallBlocksFire; degrees)
constexpr float tiltShortOfUp = 5.f; // the tilt leaves the muzzle at least this far short of straight up (degrees)
constexpr float wallShotFull = 4.f; // vr_flat_wall_shot: a gun turned this far by a wall shoots wholly from its own muzzle (degrees)
constexpr float slideDrawnBack = 0.05f; // slideFor: the way back drawn under this (units) is nothing drawn of the wall yet
constexpr float slideYawStep = 5.f; // the level turn's search along a wall (slideFor): in steps this big (degrees), then halved
constexpr int   slideYawHalvings = 4;     // this many times
constexpr float easeSettled      = 1e-4f; // the slide's share and level turn (degrees) this near their ends are there
constexpr float slideTimeMax     = 1.f;   // vr_flat_wall_slide_time's range (seconds)
constexpr float slideOutMost = 10.f; // along a wall, the push out of it goes this far at most (units; the tilt does the rest)
constexpr float slideEaseTimes = 3.f; // its ease's rate: this many over vr_flat_wall_slide_time (1/s: 95% there in that time)
constexpr float sightTiltDownFrom = 0.5f; // sighted, the tilt fades out looking down from 30 degrees (the pitch's sine)...
constexpr float sightTiltDownTo = 0.766f; // ... to none by 50
constexpr float floorProneFrom = 0.5f; // lying down past this share, the floor counts for the gun (vr_flat_prone_floor)
constexpr float floorMarginMax = 6.f;  // vr_flat_prone_floor_margin's range (units)

// Lying down (vr_flat_prone_floor), the floor is a wall to the gun: looking down, the gun's end in it showed (standing,
// it is hidden there; lying down the eye is a hand's width over it). The tilt lays the gun flush on it, the room takes
// it back out of it, and the tilt's blocks hold (his ask, 2026-11-08).
[[nodiscard]] bool floorCounts()
{
    return vr_flat_prone_floor.value != 0.f && flatplay::proneRatio() > floorProneFrom;
}

[[nodiscard]] float floorMargin()
{
    return za::clamp(vr_flat_prone_floor_margin.value, 0.f, floorMarginMax);
}

// handpose::gunDepth, and lying down the floor's depth too (floorCounts). `stopPast`: gunDepth's (a search's step that
// only asks whether the weapon is deeper than it: the first point that is answers).
[[nodiscard]] float gunDepthFloor(
    int              h,
    const glm::vec3& from,
    const glm::vec3& pos,
    const glm::vec3& rot,
    const glm::vec3& muzzle,
    float            margin,
    float            handMargin,
    float            stopPast = handpose::gunDepthWhole)
{
    const float wall = handpose::gunDepth(h, from, pos, rot, muzzle, margin, handMargin, nullptr, stopPast);
    if (wall > stopPast || !floorCounts())
    {
        return wall;
    }
    return za::max(wall, handpose::gunFloorDepth(h, from, pos, rot, muzzle, floorMargin(), nullptr, stopPast));
}

// The view's frame as a matrix: forward, right, up (a point in that frame times this is that point in the world).
[[nodiscard]] glm::mat3 axesOf(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    hands::angleVectors(angles, f, r, u);
    return glm::mat3{f, r, u};
}

// Where the sight picture stands on the screen (vr_flat_ads_screen_x / _y, percent of the screen's height, x to the
// right, y up), the travel's share of it: 0 0 at the screen's centre.
[[nodiscard]] float     posedT();
[[nodiscard]] glm::vec2 screenShift()
{
    const float done = flatplay::active() ? posedT() : 0.f;
    return {za::clamp(vr_flat_ads_screen_x.value, -screenMax, screenMax) * done,
            za::clamp(vr_flat_ads_screen_y.value, -screenMax, screenMax) * done};
}

// That place as a direction in the view's frame: the ray through it, at the field of view being drawn. Forward at 0 0.
[[nodiscard]] glm::vec3 sightDir()
{
    const glm::vec2 shift = screenShift();
    if (shift == glm::vec2{0.f})
    {
        return {1.f, 0.f, 0.f};
    }
    const float t = za::tan(glm::radians(za::clamp(r_refdef.fov_y, 1.f, 170.f) * 0.5f));
    return glm::normalize(glm::vec3{1.f, shift.x * 0.02f * t, shift.y * 0.02f * t});
}

// Whether `h`'s weapon has a sight line known as the hand holds it.
[[nodiscard]] bool sightKnown(int h)
{
    const qmodel_t* m = weapons::heldModel(h);
    return m && st().sightModel[h] == m;
}

// Whether `h`'s weapon aims by zoom alone (weapons.txt fsight_mode 1): the ironsight's narrowing of the view, the gun
// left in its pose and the crosshair kept.
[[nodiscard]] bool zoomOnly(int h)
{
    if (vr_flat_aim_zoom.value >= 0.f) // (every gun's the same: vr_flat_aim_zoom 0 the ironsight, 1 zoom)
    {
        return vr_flat_aim_zoom.value != 0.f;
    }
    const int slot = h >= 0 ? weapons::heldSlot(h) : -1;
    return slot >= 0 && weapons::value(slot, weapons::Key::FlatAimMode) != 0.f;
}

// Whether `h`'s weapon is brought onto its sights: a sight line known as the hand holds it, and not a zoom-only gun.
[[nodiscard]] bool sightPosed(int h)
{
    return sightKnown(h) && !zoomOnly(h);
}

// How far the held weapon has come onto its sights: the travel (st().adsT), none for a zoom-only gun (whose travel is
// the view's narrowing alone: fovNarrowNow still reads st().adsT).
[[nodiscard]] float posedT()
{
    return st().holding >= 0 && !zoomOnly(st().holding) ? za::clamp(st().adsT, 0.f, 1.f) : 0.f;
}

// The hand's place and turn that put the sight line on the ray, the rear sight `relief` from the eye, in the view's frame.
struct Sighted
{
    glm::vec3 hand{0.f};
    glm::mat3 turn{1.f};
};
[[nodiscard]] Sighted sighted(int h, float relief)
{
    const glm::vec3 d    = sightDir();
    const glm::vec3 line = glm::normalize(st().sightFront[h] - st().sightRear[h]);
    const glm::vec3 axis = glm::cross(line, d);
    Sighted         out; // (the least turn taking the line onto the ray: the gun stays upright)
    out.turn = glm::mat3_cast(glm::normalize(glm::quat{1.f + glm::dot(line, d), axis.x, axis.y, axis.z}));
    // The gun's own placing (weapons.txt fsight_*, Weapon Offsets > Sights): its muzzle turned up about the rear sight, the
    // rear sight moved forward along the ray and right and up in the view's frame (all 0: the sights lined up on the ray).
    const int slot = weapons::heldSlot(h);
    if (slot >= 0)
    {
        using weapons::Key;
        const float pitch = za::clamp(weapons::value(slot, Key::FlatSightPitch), -sightPitchMax, sightPitchMax);
        if (pitch != 0.f)
        {
            // (About the view's right, +y here: a negative angle takes forward towards up.)
            out.turn = glm::mat3_cast(glm::angleAxis(glm::radians(-pitch), glm::vec3{0.f, 1.f, 0.f})) * out.turn;
        }
        const glm::vec3 place{za::clamp(weapons::value(slot, Key::FlatSightFwd), -sightMoveMax, sightMoveMax),
                              za::clamp(weapons::value(slot, Key::FlatSightRight), -sightMoveMax, sightMoveMax),
                              za::clamp(weapons::value(slot, Key::FlatSightUp), -sightMoveMax, sightMoveMax)};
        out.hand = d * (relief + place.x) + glm::vec3{0.f, place.y, place.z} - out.turn * st().sightRear[h];
        return out;
    }
    out.hand = d * relief - out.turn * st().sightRear[h];
    return out;
}

// The eye relief for this pose, the hand's shoulder being `shoulder` in the view's frame: vr_flat_ads_relief, further out
// where the sights stand far ahead of the hand, nearer where the arm cannot hold the hand that far out (a look straight up).
[[nodiscard]] float reliefScale();
[[nodiscard]] float reliefFor(int h, const glm::vec3& shoulder, const glm::vec3& helper, float span)
{
    const Sighted   at0 = sighted(h, 0.f);
    const glm::vec3 d   = sightDir();
    float relief = za::clamp(za::clamp(vr_flat_ads_relief.value, reliefMin, reliefMax) * reliefScale(), reliefMin, reliefMax);
    relief                  = za::max(relief,
                                      za::min(handNearEye, relief - reliefMin) -
                                          glm::dot(at0.hand, d)); // (a relief asked at its nearest is that near)
    const glm::vec3 c       = at0.hand - shoulder;
    const float     along   = -glm::dot(c, d);
    const float     across2 = glm::dot(c, c) - along * along;
    const float     keep    = span * armKeep;
    float           most    = along + (keep * keep > across2 ? za::sqrt(keep * keep - across2) : 0.f);
    // The other hand's grip stays in its arm's reach too: the one it holds, or the stance's hotspot it is drawn on
    // (what the torso's turn and lean leave, the gun comes nearer the eye for: the sights stay on the ray).
    const bool onGrip = st().pinned && h == st().holding;
    const bool onSpot = !onGrip && st().stanceGun && h == st().stanceHand && st().spot[h] >= 0 && flatplay::onBody();
    if (onGrip || onSpot)
    {
        const glm::vec3 local    = onGrip ? glm::vec3{st().gripFwd, st().gripRight, st().gripUp} : st().spotLocal[h];
        const glm::vec3 g        = at0.hand + at0.turn * local - helper;
        const float     gAlong   = -glm::dot(g, d);
        const float     gAcross2 = glm::dot(g, g) - gAlong * gAlong;
        const float     gKeep    = span * (onGrip ? gripKeep : spotKeepAds);
        const float     spotMost = gAlong + (gKeep * gKeep > gAcross2 ? za::sqrt(gKeep * gKeep - gAcross2) : 0.f);
        // (The hotspot brings the gun no nearer than a wall would: a look straight up with a long gun can't have both,
        // and the hand eases off there.)
        most = za::min(most, onGrip ? spotMost : za::max(spotMost, spotReliefMin));
    }
    relief = za::min(relief, most);
    return za::max(reliefMin, relief);
}

// vr_flat_aim_time: how long the ironsight's whole travel takes -- onto the crosshair, and back off it -- in seconds
// (0.05..1.00; 0: at once). How far that travel has gone is st().adsT, which is also what the field of view is narrowed
// by (fovNarrowNow), so the view closes and opens with the weapon rather than at the press.
[[nodiscard]] float aimSeconds()
{
    const float t = vr_flat_aim_time.value;
    return t <= 0.f ? 0.f : za::clamp(t, aimTimeMin, aimTimeMax);
}

// The muzzle the hand's shots go from this frame: the one the view placed last frame, carried with the hand since, its
// move and its turn. keepMuzzle hands it to the shot (hands::handMuzzle carries only the move, vr_client.cpp).
// (Its offset off a hand turned to `rot`.)
[[nodiscard]] glm::vec3 muzzleOff(const hands::State& s, int h, const glm::vec3& rot)
{
    if (!s.muzzleValid[h] || !st().muzzleKnown[h])
    {
        return hands::forward(rot) * 8.f;
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(rot, fwd, right, up);
    const glm::vec3& l = st().muzzleLocal[h];
    return fwd * l.x + right * l.y + up * l.z;
}

[[nodiscard]] glm::vec3 muzzleNow(const hands::State& s, int h)
{
    return s.pos[h] + muzzleOff(s, h, s.rot[h]);
}

// A line from `a` towards `b`, as a shot's goes (QC FireBulletsImpl: monsters' models, gibs and heads; him and what he
// owns left out; on through the teleporters it crosses): where it first stops, as seen from `a`. Through a gate that is
// past the gate's face, where the view through it shows what the line hit (worldtrace::shotLine's `seen`): a gun
// pointed at it sends its shot across the gate onto that thing, as the view's crosshair is on it (his note 2026-11-16:
// aimed at the gate's face, a hip shot turned by the gate went off what the crosshair was on). `b` when it stops
// nowhere, or with no world to trace (not hosting).
[[nodiscard]] glm::vec3 lineStop(const glm::vec3& a, const glm::vec3& b)
{
    QVR_TRACY_SCOPE(zoneLineStop, "flatsight: line stop");
    const auto stop = worldtrace::shotLine(a, b, MOVE_NORMAL | MOVE_HITGIBS | MOVE_HITMODEL);
    return stop ? stop->seen : b;
}

// What the crosshair is on: the ray through the middle of the screen, stopped.
[[nodiscard]] glm::vec3 crosshairPoint(const hands::State& s, const glm::vec3& aim)
{
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    // The third-person camera out (vr_flat_tp): what its own ray hits, from his eye's depth on -- the middle of the screen
    // is the camera's. The guns point at that point from their muzzles as ever, so the shots go where the crosshair is.
    if (flattp::on())
    {
        org = flattp::rayStart(s.head + flatplay::eyeNudge(aim), aim, dir);
    }
    const glm::vec3 end = org + dir * aimFar;
    CrossMemo&      m   = crossMemo();
    if (m.armed && m.valid && !ZA_MEMCMP(&m.org, &org, sizeof(org)) && !ZA_MEMCMP(&m.end, &end, sizeof(end)))
    {
        return m.point;
    }
    const glm::vec3 point = lineStop(org, end);
    if (m.armed)
    {
        m.valid = true;
        m.org   = org;
        m.end   = end;
        m.point = point;
    }
    return point;
}

// Where the shot from a muzzle at `m` starts. Its own place, with what the crosshair is on far enough past it. Nearer
// (a wall in his face, the floor at his feet, a monster the gun is inside, the muzzle past the surface), or with
// something in the way (a ledge the ray clears and the muzzle's line doesn't), it eases onto the ray, level with the
// muzzle, nearer than aimMinAhead all the way. Only the shot's start: nothing drawn moves. So the shot lands on the
// crosshair's point at any range, and the gun never has to turn hard to get there.
[[nodiscard]] glm::vec3 shotFrom(const glm::vec3& org, const glm::vec3& dir, const glm::vec3& point, const glm::vec3& m, bool blocked)
{
    const float along = glm::dot(m - org, dir);
    const float u = za::clamp((glm::dot(point - org, dir) - along - aimMinAhead) / (aimFullAhead - aimMinAhead), 0.f, 1.f);
    const float onRay = blocked ? 1.f : 1.f - u * u * (3.f - 2.f * u);
    return m + (org + dir * za::max(along, 0.f) - m) * onRay;
}

// The way the gun points, its shot starting at `from`: at the point, or along the ray where that start is on the ray.
[[nodiscard]] glm::vec3 aimWay(const glm::vec3& dir, const glm::vec3& point, const glm::vec3& from, bool blocked)
{
    return blocked || glm::dot(point - from, dir) < aimMinAhead ? dir : glm::normalize(point - from);
}

// A gun that aims at that point: a hand holding a weapon with a sight line, whose muzzle the view has placed.
[[nodiscard]] bool aimsAtPoint(const hands::State& s, int h)
{
    // (Not while it swings or shoves: the swing turns the weapon over the head and down, the shove palms out; aimed at
    // the point, a gun swung with V stayed level all the way, 2026-11-10.)
    // (polepose: nor in the parry guard, which lays the weapon across: the Crystal Lance's guard.)
    return flatplay::heldIn(h) >= 0 && s.muzzleValid[h] && st().muzzleKnown[h] && sightalign::alignable(h) &&
           !flatplay::punching(h) && !flatplay::shoving(h) && flatplay::parryShare(h) <= 0.f;
}

// (polepose, his flat note 2026-11-25) A pole weapon with no sight line (the spear) aimed as a sighted one is: its tip's line
// on what the crosshair is on (vr_flat_pole_aim_point), last, after the pose's other moves of the hand (the two hands' grip
// brings the holding hand in), as the Crystal Lance's is; through a thrust too (the thrust's own tip turn after it:
// flatplay::poleThrustTurn), the Lance's as the spear's. Its shot's start (shotMuzzle, keepMuzzle) is untouched: no shot.
[[nodiscard]] bool poleAimsAtPoint(const hands::State& s, int h)
{
    return vr_flat_pole_aim_point.value != 0.f && flatplay::heldIn(h) >= 0 && s.muzzleValid[h] && st().muzzleKnown[h] &&
           twohand::poleWeapon(flatplay::heldIn(h)) && (!flatplay::punching(h) || flatplay::poleThrusts(h)) &&
           !flatplay::shoving(h) && flatplay::parryShare(h) <= 0.f &&
           !(flatplay::flippedGrip(h) && (flatplay::meleeIn(h) || flatplay::poleThrusts(h)));
}

// The muzzle the shot is handed (shotFrom).
[[nodiscard]] glm::vec3 shotMuzzle(const hands::State& s, int h, const glm::vec3& aim, const glm::vec3& point)
{
    const glm::vec3 m = muzzleNow(s, h);
    if (vr_flat_aim_point.value == 0.f || !aimsAtPoint(s, h))
    {
        return m;
    }
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    return shotFrom(org, dir, point, m, st().aimBlocked[h]);
}

[[nodiscard]] float     wallShotShare(int h);
[[nodiscard]] glm::mat3 wallShotTurn(int h, glm::vec3& shift);

void keepMuzzle(hands::State& s, int h, const glm::vec3& aim, const glm::vec3& point)
{
    if (s.muzzleValid[h] && st().muzzleKnown[h])
    {
        glm::vec3 from = shotMuzzle(s, h, aim, point);
        // A gun a wall turned (vr_flat_wall_shot): from its muzzle as drawn. muzzleNow is the steady gun's (the view
        // puts the muzzle back off the drawn looks, the wall's turn among them: vr_view.cpp): turned as the drawn hand
        // is (round the pivot: the turn about the hand, and the hand's shift), it is the drawn one.
        const float w = wallShotShare(h);
        if (w > 0.f)
        {
            glm::vec3       shift;
            const glm::mat3 turn   = wallShotTurn(h, shift);
            const glm::vec3 turned = s.pos[h] + shift + turn * (muzzleNow(s, h) - s.pos[h]);
            from += (turned - from) * w;
        }
        s.muzzle[h] = from - (s.pos[h] - s.placedFrom[h]);
    }
}

// A hand with nothing in it: no weapon but the fist, no gun, prop or foe it carries.
[[nodiscard]] bool emptyHand(int h)
{
    return (!weapons::heldModel(h) || weapons::heldSlot(h) == weapons::fistSlot()) && !twohand::carrying(h) &&
           !flatplay::holdsThing(h); // (a prop, an item: the other hand's gun is held one-handed, his note 2026-11-10)
}

// (drillflat, his flat note 2026-12-12: "Using the drill in flatscreen is very difficult: the drill tip almost never
// matches the crosshair target, as the drill is pushed up due to IK resolution, and the player often loses grip on the
// 2H grip hotspot as a consequence.") Idle uses the ordinary wall pose. While running, turn the drawn bit
// onto the crosshair point and move the grip to cover what the turn cannot reach (drillHold).
constexpr int   drillAimSteps = 3; // the turn's rounds (the line stands a unit or two off the hand: it settles at once)
constexpr float drillAimNear  = 4.f;   // units: a point nearer the hand than this has no way to it (the ray's taken)
constexpr float drillPushEase = 8.f;   // the push out's ease, both ways (1/s)
constexpr float drillDepthEase = 12.f; // the aimed point's ease along the ray (1/s): a hole just bored takes the
                                       // crosshair's point a sphere deeper at once, and the drill swung to it
constexpr float drillTurnEase = 6.f;   // the torso's turn into the drill, both ways (1/s)
constexpr float drillLeanFrom = 25.f; // the look's degrees down its extra turn (vr_drill_flat_lean) starts fading at, and
constexpr float drillLeanTo = 60.f;   // has gone by: turned that far over the floor, the shoulder's gear came into view
constexpr int   drillReachSteps = 4; // the arms' reach: rounds of both arms' spheres, one after the other
constexpr float drillPushIn = 1.f; // units the pushed tip goes past the face (the server's line meets it: vr_drill_reach)

[[nodiscard]] bool drillAimed(const hands::State& s, int h)
{
    return st().drillBlend[h] > 0.f && flatplay::heldIn(h) >= 0 && s.muzzleValid[h] && st().muzzleKnown[h] &&
           st().drillAxisKnown[h] && drill::toolHeld(h) && !flatplay::punching(h) && !flatplay::shoving(h) &&
           flatplay::parryShare(h) <= 0.f;
}

struct DrillAim
{
    glm::vec3 rot{0.f};   // the hand's angles
    glm::vec3 way{0.f};   // the bit's way with them
    glm::vec3 shift{0.f}; // the hand's move across its line that puts the line on the point
};

// The drill in hand `h` turned from the pose's angles so its bit's line goes through `point`, at most `most` degrees
// off the crosshair's ray `dir`.
[[nodiscard]] DrillAim drillAim(const hands::State& s,
                                int                 h,
                                const glm::vec3&    point,
                                const glm::vec3&    dir,
                                float               most,
                                const glm::vec3&    offset = glm::vec3{0.f})
{
    DrillAim out;
    out.rot             = s.rot[h];
    const float cosMost = za::cos(glm::radians(most)), sinMost = za::sin(glm::radians(most));
    glm::vec3   foot = s.pos[h];
    for (int i = 0; i <= drillAimSteps; i++)
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(out.rot, fwd, right, up);
        const glm::vec3& l  = st().drillAxis[h];
        out.way             = glm::normalize(fwd * l.x + right * l.y + up * l.z);
        const glm::vec3 tip = muzzleOff(s, h, out.rot);
        foot = s.pos[h] + offset + tip - out.way * glm::dot(tip, out.way); // the line's point nearest the hand
        if (i == drillAimSteps)
        {
            break;
        }
        glm::vec3   want = point - foot;
        const float far  = glm::length(want);
        want             = far > drillAimNear ? want / far : dir;
        if (const float c = glm::dot(want, dir); c < cosMost)
        {
            const glm::vec3 across = want - dir * c;
            const float     n      = glm::length(across);
            want                   = n > 1e-4f ? dir * cosMost + across * (sinMost / n) : dir;
        }
        const glm::vec3 round = glm::cross(out.way, want);
        const float     sine  = glm::length(round);
        if (sine < 1e-6f)
        {
            continue;
        }
        const glm::quat q = glm::angleAxis(za::atan2(sine, glm::dot(out.way, want)), round / sine);
        out.rot           = hands::anglesFromVectors(q * fwd, q * up);
    }
    const glm::vec3 to = point - foot;
    out.shift          = offset + to - out.way * glm::dot(to, out.way);
    return out;
}

// (drillfeel, his flat note 2026-12-12: "it feels like the player can stretch their arms a little bit too much,
// sometimes even so much that the hand is detached from the wrist".) What both arms reach of a drill held in hand `h`:
// the holding hand's shoulder, and the other's as the holding hand sees it (its grip stands off it: the same move takes
// both), each within vr_drill_flat_arm of its arm's own length -- not the stretch the IK may take (flatplay::armReach).
// The other arm's by the share of its hand on the bar: eased on and off, the drill eases with it.
struct DrillArms
{
    glm::vec3 root[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     most[2]{0.f, 0.f};

    // The holding hand at `at` brought in to where both arms reach; nothing moves where they do.
    [[nodiscard]] glm::vec3 within(glm::vec3 at) const
    {
        for (int i = 0; i < drillReachSteps * 2; i++)
        {
            const glm::vec3 v = at - root[i % 2];
            const float     d = glm::length(v);
            if (d > most[i % 2])
            {
                at = root[i % 2] + v * (most[i % 2] / d);
            }
        }
        return at;
    }
};

[[nodiscard]] DrillArms drillArms(const hands::State& s, int h, const glm::vec3& rot)
{
    DrillArms   out;
    const float most = flatplay::armLength() * za::clamp(vr_drill_flat_arm.value, 0.5f, 2.f);
    out.root[0] = out.root[1] = flatplay::shoulderOf(s, h);
    out.most[0] = out.most[1] = most;
    if (st().pinned && h == st().holding && st().pinShare > 0.f)
    {
        const glm::vec3 grip = axesOf(rot) * glm::transpose(axesOf(s.rot[h])) * (s.grip2H[h] - s.pos[h]);
        out.root[1]          = flatplay::shoulderOf(s, st().helping) - grip;
        out.most[1]          = most + (1.f - st().pinShare) * flatplay::armReach();
    }
    return out;
}

// pushBack's for the drill: turned onto the point, moved across by what the turn left; its trigger running the bit,
// pushed out along its line till its tip is on the point (vr_drill_flat_push at most, and no farther than both arms
// reach: so it bores what the crosshair is on from where he stands, the floor at his feet too, and follows its hole
// in); anywhere an arm would stretch past its reach the drill comes in to it, and the last turn (drillAimLast) puts its
// line on the point again from there (drillArms); and back along its line as far
// as keeps what the walls hold of it off them (handpose::makeShape: all of it idle; its bit spinning, what
// drill::bitFree leaves, the hand's end) -- at most vr_drill_flat_back and no farther than its arm reaches behind
// the shoulder; eased as every way back (st().back). Its other hand and its grip go round and back with it.
[[nodiscard]] glm::vec3 drillPoint(const hands::State& s, int h, const glm::vec3& aim, const glm::vec3& org, const glm::vec3& dir)
{
    // (On the crosshair's ray, as far along it as what the crosshair is on, eased: drillDepthEase. The third-person
    // camera's point is off the eye's ray: as it is.)
    const glm::vec3 point = crosshairPoint(s, aim);
    return st().drillDepth[h] >= 0.f && !flattp::on() ? org + dir * st().drillDepth[h] : point;
}

void drillHold(hands::State&    s,
               int              h,
               const glm::vec3& aim,
               const glm::vec3& org,
               const glm::vec3& dir,
               const glm::vec3& idleMove = glm::vec3{0.f})
{
    const float weight     = geom::smooth01(st().drillBlend[h]);
    st().drillDepthNeed[h] = za::max(0.f, glm::dot(crosshairPoint(s, aim) - org, dir));
    const glm::vec3 point  = drillPoint(s, h, aim, org, dir);
    // Up close the axial retraction would put the housing through the eye.
    // Aim from a low tucked grip instead, blending back as the hole deepens.
    const float close = flattp::on() ? 0.f : geom::smooth01(za::clamp((40.f - glm::dot(point - org, dir)) / 24.f, 0.f, 1.f));
    const auto axes   = axesOf(aim);
    const auto tuck   = org + axes * glm::vec3{-2.f, h == HAND_MAIN ? 7.f : -7.f, -12.f};
    const auto offset = (tuck - s.pos[h]) * close;
    const auto a = drillAim(s, h, point, dir, glm::mix(za::clamp(vr_drill_flat_turn.value, 0.f, 90.f), 85.f, close), offset);
    const glm::vec3 muzzle = muzzleOff(s, h, a.rot);
    // Let a spinning chain reach the face. The collision shape still includes its blade until the
    // server confirms wood contact, so pressing it against stone cannot push it through the wall.
    const bool  boring = drill::bitFree(h, glm::length(muzzle)) > 0.f || (!drill::held(h) && drill::toolRunning(h));
    const float margin = boring ? 0.f : za::clamp(vr_flat_wall_margin.value, 0.f, wallMarginMax);
    // (Where the arms can't hold it there, as near as they reach: it slides across towards the farther arm's side too.)
    const glm::vec3 from = drillArms(s, h, a.rot).within(s.pos[h] + a.shift + a.way * st().drillPush[h]);
    // (The arm's reach back along the line, behind the shoulder.)
    const glm::vec3 arm   = from - flatplay::shoulderOf(s, h);
    const float     along = glm::dot(arm, a.way);
    const float     disc  = along * along - (glm::dot(arm, arm) - flatplay::armReach() * flatplay::armReach());
    const float     root  = disc > 0.f ? za::sqrt(disc) : 0.f;
    const float     tipTo = glm::dot(point - (s.pos[h] + a.shift + muzzle), a.way);
    st().drillPushNeed[h] = boring ? za::clamp(tipTo + drillPushIn, 0.f, za::max(0.f, vr_drill_flat_push.value)) : 0.f;
    if (st().pinned && h == st().holding)
    {
        // The torso turned into it as a long gun's stance turns it, the other shoulder forward: as far again as the bit
        // bores (vr_drill_flat_lean), so that arm reaches the bar with the drill pushed out.
        const float down = geom::smooth01(za::clamp((aim.x - drillLeanFrom) / (drillLeanTo - drillLeanFrom), 0.f, 1.f));
        const float turn = za::clamp(vr_flat_stance_turn.value, 0.f, 45.f) +
                           (boring ? za::clamp(vr_drill_flat_lean.value, 0.f, 45.f) * (1.f - down) : 0.f);
        st().drillTurnNeed = weight * (st().helping == HAND_OFF ? -1.f : 1.f) * turn * st().pinShare;
    }
    const float most = za::min(za::max(0.f, vr_drill_flat_back.value), disc > 0.f ? za::max(0.f, along + root) : 0.f);
    const float back = handpose::gunBack(h, s.head, from, a.rot, muzzle, -a.way, most, margin);
    st().backNeed[h] = glm::mix(st().backNeed[h], back, weight);
    const glm::vec3 moved = glm::mix(idleMove, from - s.pos[h] - a.way * za::min(st().back[h], most), weight);
    st().drillIdleRot[h]  = s.rot[h];
    const glm::vec3 rot   = flatplay::blendHandAngles(s.rot[h], a.rot, weight);
    if (st().pinned && h == st().holding)
    {
        const glm::mat3 turn   = axesOf(rot) * glm::transpose(axesOf(s.rot[h]));
        glm::vec3&      helper = s.pos[st().helping];
        helper += (s.pos[h] + turn * (helper - s.pos[h]) + moved - helper) * st().pinShare;
        s.grip2H[h] = s.pos[h] + turn * (s.grip2H[h] - s.pos[h]) + moved;
    }
    s.pos[h] += moved;
    s.rot[h] = rot;
    // The grip check compares the two hands against the muzzle distance before
    // aimAtPoint runs. Move the muzzle with the rest of the drill.
    s.muzzle[h] = s.pos[h] + muzzleOff(s, h, rot);
    if (vr_debug_chainsaw.value >= 2.f)
    {
        Con_Printf(
            "drillhold %d: at %.1f/%.1f turn %.1f across %.2f push %.2f/%.2f back %.2f/%.2f most %.1f tip %.2f, arms took "
            "%.2f, left %.2f short %s\n",
            h,
            st().drillDepth[h],
            st().drillDepthNeed[h],
            glm::degrees(za::acos(za::clamp(glm::dot(a.way, dir), -1.f, 1.f))),
            glm::length(a.shift),
            st().drillPush[h],
            st().drillPushNeed[h],
            st().back[h],
            st().backNeed[h],
            most,
            tipTo,
            glm::length(from - (s.pos[h] - moved + a.shift + a.way * st().drillPush[h])),
            glm::dot(point - (s.pos[h] + muzzle), a.way),
            boring ? "spinning" : "idle");
    }
}

// ... and last (aimAtPoint's place: the pose's other moves of the hand done): the turn again, from where they left it.
void drillAimLast(hands::State& s, const glm::vec3& aim)
{
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        if (drillAimed(s, h))
        {
            const auto rot = drillAim(s, h, drillPoint(s, h, aim, org, dir), dir, 180.f).rot;
            s.rot[h]       = flatplay::blendHandAngles(st().drillIdleRot[h], rot, geom::smooth01(st().drillBlend[h]));
        }
    }
}

// Each gun pointed from its muzzle at what the crosshair is on (the comment at the top). The sight's muzzle stays where
// centreOnCrosshair put it, by the same travel; a muzzle not on a sight goes where the hand's turn takes it.
void aimAtPoint(hands::State& s, const glm::vec3& aim)
{
    if (vr_flat_aim_point.value == 0.f)
    {
        return;
    }
    glm::vec3 org, dir, viewFwd, viewRight, viewUp;
    flatplay::crosshairRay(s, aim, org, dir);
    const glm::vec3 point = crosshairPoint(s, aim);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        const bool poleAim = poleAimsAtPoint(s, h);
        if (!aimsAtPoint(s, h) && !poleAim)
        {
            continue;
        }
        // (Leaning or sliding, the gun's up rolled as the pose rolls it: flatplay::gunRoll.)
        hands::angleVectors(aim + glm::vec3{0.f, 0.f, flatplay::gunRoll(h)}, viewFwd, viewRight, viewUp);
        // In the sight the muzzle stays on the drawn gun's (st().sightMuzzle, the same travel); else it goes where the
        // hand's turn takes it.
        const bool      onSight = h == st().holding && posedT() > 0.f;
        const glm::vec3 place   = onSight ? st().sightMuzzle : muzzleNow(s, h);
        st().aimBlocked[h]      = glm::distance(lineStop(place, point), point) > aimBlockedBy;
        for (int i = 0; i < aimSteps; i++)
        {
            const glm::vec3 m = muzzleNow(s, h);
            const glm::vec3 want = aimWay(dir, point, shotFrom(org, dir, point, m, st().aimBlocked[h]), st().aimBlocked[h]);
            const glm::vec3 side   = glm::cross(want, viewUp);
            const glm::vec3 wantUp = glm::length(side) > 1e-4f ? glm::normalize(glm::cross(side, want)) : viewUp;
            s.rot[h]               = flatplay::aimRotAt(hands::anglesFromVectors(want, wantUp), h);
            s.rot[h].z += vr_fakevr_handroll.value;
            if (onSight && i + 1 < aimSteps)
            {
                const glm::vec3 back = (place - muzzleNow(s, h)) * posedT();
                s.pos[h] += back;
                if (st().pinned)
                {
                    s.pos[st().helping] += back;
                }
            }
        }
        if (poleAim)
        {
            s.rot[h] = flatplay::poleThrustTurn(h, s.rot[h]); // (a thrust's own tip turn, over the aimed line)
        }
    }
}

// How far a point stands off a ray: across it, and as an angle at the point's own distance along it.
void offTheRay(const glm::vec3& org, const glm::vec3& dir, const glm::vec3& p, float& units, float& degrees)
{
    const glm::vec3 d   = p - org;
    const float     len = glm::length(d);
    units               = len > 1e-6f ? glm::length(d - dir * glm::dot(d, dir)) : 0.f;
    // (From the across and along parts: acos of a cosine near 1 reads only in float's steps, 0.0198 and 0.028 degrees the first.)
    degrees = len > 1.f ? glm::degrees(za::atan2(units, glm::dot(d, dir))) : 0.f;
}

// The angle between two unit ways, the same way (flataim's, the sweep's shot_deg).
[[nodiscard]] float degreesApart(const glm::vec3& a, const glm::vec3& b)
{
    return glm::degrees(za::atan2(glm::length(glm::cross(a, b)), glm::dot(a, b)));
}

// The grip's case: one hand holds a weapon and the other is empty; both -1 otherwise.
void oneHanded(int& holding, int& helping)
{
    const bool mainHolds = flatplay::heldIn(HAND_MAIN) >= 0;
    const bool offHolds  = flatplay::heldIn(HAND_OFF) >= 0;
    holding              = mainHolds == offHolds ? -1 : mainHolds ? HAND_MAIN : HAND_OFF;
    helping              = mainHolds == offHolds ? -1 : mainHolds ? HAND_OFF : HAND_MAIN;
}

// The grip's press. A flatscreen hand is always gripping (vr_client.cpp's gripping), so the pose putting the empty hand
// onto a grip has no press to be taken on; this is the frame that stands for it, measured the way vr_twohand measures
// the take: the hotspot's own point, less its bias, within its take distance, and the line from the held hand to the
// free one past the dot twohand asks for (vr_2h_angle_threshold) against the held hand's forward. A cup (grip2HCup)
// and a palm grip (grip2HPalm) are held by twohand's own rules rather than by an arrival here, so those keep
// flatplay's support pose as it is today.
// `cupTaken`: a melee weapon's cup the pose carries the hand to (vr_flat_melee_two_hand: the chainsaw's front handle) is
// pressed for on arrival too, with no line to measure (a cup has no two-handed aim): twohand's own rules take it.
// `anyLine`: the two-handed melee stance's grip (flatplay::melee2HShare): taken on arrival whatever the hands' line.
bool gripArrival(const hands::State& s, float& offGrip, float& dot, bool cupTaken, bool anyLine)
{
    offGrip = dot = 0.f;
    if (st().helping < 0 || st().holding < 0 || !s.grip2HValid[st().holding] ||
        (s.grip2HCup[st().holding] && !cupTaken) || s.grip2HPalm[st().holding])
    {
        return false;
    }
    if (s.grip2HCup[st().holding])
    {
        offGrip = glm::distance(s.pos[st().helping], s.grip2H[st().holding]) - s.grip2HBias[st().holding];
        return offGrip < twohand::gripTakeUnits;
    }
    offGrip = glm::distance(s.pos[st().helping], s.grip2H[st().holding]) - s.grip2HBias[st().holding];
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[st().holding], fwd, right, up);
    const glm::vec3 line = s.pos[st().helping] - s.pos[st().holding];
    // vr_2h_angle_threshold is twohand's dot, not an angle in degrees (vr_twohand.cpp's goodDot): compared as it is there.
    dot = glm::length(line) > 1e-4f ? glm::dot(glm::normalize(line), fwd) : 0.f;
    return offGrip < twohand::gripTakeUnits && (dot > vr_2h_angle_threshold.value || anyLine);
}

// The ironsight asked for, and holding what it applies to: a ranged weapon, in one hand alone. In flatscreen play
// only -- a headset run never has it, whatever the flatscreen player left behind when a headset took the game back.
bool adsApplies()
{
    // (vr_flat_wall_block_ads: not while the gun stands tilted up at a wall; the key's ask is kept, and the ironsight
    // comes on once the tilt is down. Sighted the tilt is vr_flat_wall_tilt_sighted's share: none by default, so a
    // sight taken before the wall is kept.)
    const bool tilted = vr_flat_wall_block_ads.value != 0.f && st().holding >= 0 &&
                        st().upAngle[st().holding] > tiltBlocksFire;
    // (Nor while the gun goes to the hip to reload, vr_flatreload.cpp: the key's ask is kept, and the sight comes back
    // after.) (Nor with the other hand busy, from the console too: a prop in it, or a blade it holds stuck in a body,
    // flatplay::holdsThing; his words 2026-11-21: "ADS also becomes possible in that state". The sight comes back once
    // it is free.) (A zoom-only gun (fsight_mode 1) needs no sight line: the view narrows and the gun stays in its
    // pose. flamezoom, his note 2026-12-05: the flamethrower's right button did nothing, its line not learnt;
    // sightalign::learnLine.)
    return flatplay::active() && st().ads && st().holding >= 0 &&
           (zoomOnly(st().holding) || sightalign::alignable(st().holding)) && !tilted &&
           !flatreload::busy(st().holding) && !flatgrenade::throwsWith(st().holding) && emptyHand(st().helping) &&
           !flatplay::poleParries(st().holding); // (polepose: the Lance's right button is its parry)
}

// The weapon's way back from a wall, a unit vector in the view's frame: towards the hand's shoulder in hipfire, along
// the ray in the sight, so the sights stay on it.
[[nodiscard]] glm::vec3 backWay(int h, const glm::vec3& handInView, const glm::vec3& shoulderInView)
{
    const glm::vec3 home   = shoulderInView - handInView;
    const float     len    = glm::length(home);
    const glm::vec3 hip    = len > 1e-3f ? home / len : glm::vec3{-1.f, 0.f, 0.f};
    const float     sight  = h == st().holding && sightPosed(h) ? za::clamp(st().adsT, 0.f, 1.f) : 0.f;
    const glm::vec3 way    = hip * (1.f - sight) - sightDir() * sight;
    const float     wayLen = glm::length(way);
    return wayLen > 1e-3f ? way / wayLen : -sightDir();
}

// The tilted pose's turn in the world about the view's axes (`axes`: forward, right, up): `pitch` up about its right, then
// vr_flat_wall_tilt_yaw (muzzle inwards) and vr_flat_wall_tilt_roll (top inwards) times `share`, mirrored for the left hand
// (the off hand). The roll is about the untilted gun's way (the view's forward), before the pitch and the yaw.
[[nodiscard]] glm::mat3 tiltTurn(int h, const glm::mat3& axes, float pitch, float share)
{
    const float side = h == HAND_OFF ? -1.f : 1.f; // (inwards: to the left for the right hand)
    const float yaw  = za::clamp(vr_flat_wall_tilt_yaw.value, -tiltYawMax, tiltYawMax) * share * side;
    const float roll = za::clamp(vr_flat_wall_tilt_roll.value, -tiltRollMax, tiltRollMax) * share * side;
    // (About the view's up, a positive angle turns the muzzle left; about its forward, the top to the right.)
    const glm::quat q = glm::angleAxis(glm::radians(yaw), axes[2]) * glm::angleAxis(glm::radians(pitch), axes[1]) *
                        glm::angleAxis(glm::radians(-roll), axes[0]);
    return glm::mat3_cast(q);
}

// Along a wall met at a slant (vr_flat_wall_slide): the level turn out of it, `deg` about the world's up (+: muzzle left).
[[nodiscard]] glm::mat3 flatTurn(float deg)
{
    return glm::mat3_cast(glm::angleAxis(glm::radians(deg), worldUp));
}

// The turn drawn this frame (frame's eases) about the view's axes `axes`: the level turn along a wall, after the tilt.
[[nodiscard]] glm::mat3 drawnTurn(int h, const glm::mat3& axes)
{
    return flatTurn(st().flatYaw[h]) * tiltTurn(h, axes, st().tilt[h], geom::smooth01(st().tiltOn[h]) * st().tiltShare[h]);
}

// vr_flat_wall_shot's share for hand `h` (flatsight::wallShot) and the turn its shot takes (the drawn one about a view
// looking along `aim`; identity with the cvar off or no turn).
float wallShotShare(int h)
{
    if (vr_flat_wall_shot.value == 0.f || !flatplay::active() || h < 0 || h >= HAND_COUNT)
    {
        return 0.f;
    }
    return geom::smooth01(za::clamp(st().tiltAngle[h] / wallShotFull, 0.f, 1.f));
}

glm::mat3 wallShotTurn(int h, glm::vec3& shift)
{
    shift = glm::vec3{0.f};
    if (vr_flat_wall_shot.value == 0.f || !flatplay::active() || h < 0 || h >= HAND_COUNT || st().tiltAngle[h] == 0.f)
    {
        return glm::mat3{1.f};
    }
    return flatplay::drawnWallTurn(h, shift); // (as the gun was last drawn: the turn, and the hand's move round its pivot)
}

// The weapon in `h` with its hand at `at`, turned by `r` round the point it turns on (vr_flat_wall_tilt_pivot): where
// its hand goes, its angles and its muzzle off the hand.
struct Turned
{
    glm::vec3 pos{0.f};
    glm::vec3 rot{0.f};
    glm::vec3 muzzle{0.f};
};
[[nodiscard]] Turned turnedAt(const hands::State& s, int h, const glm::vec3& at, const glm::mat3& r)
{
    const glm::vec3 pivot  = (flatplay::shoulderOf(s, h) - at) * za::clamp(vr_flat_wall_tilt_pivot.value, 0.f, 1.f);
    const glm::mat3 turned = r * axesOf(s.rot[h]);
    return Turned{at + pivot - r * pivot, hands::anglesFromVectors(turned[0], turned[2]), r * (muzzleNow(s, h) - s.pos[h])};
}

// Along a wall (vr_flat_wall_slide): the weapon in `h` as the pose holds it, from `head` with its hand at `at`, met a wall
// (st().slideMet): the angle between its level way and the wall's makes the share (st().slideWanted, 1 up to
// vr_flat_wall_slide_from, smooth down to 0 at vr_flat_wall_slide_to), and the level turn that lays it along the wall,
// the least that clears it of the wall up to that share of all the way (st().flatYawNeed; none for a melee weapon, which
// only goes back). Met nothing: both kept as they were (only the push's own measure, 0, matters there). The share is of
// the angle, not of how deep: the gun reaching the wall at a slant starts with no turn and no push, and they grow with
// how far it goes in, so the pose has no step anywhere along the angle.
void slideFor(const hands::State& s, int h, const glm::vec3& head, const glm::vec3& at, float margin, float sight)
{
    st().slideMet[h] = false;
    const float on   = za::clamp(vr_flat_wall_slide.value, 0.f, 1.f) * (1.f - sight);
    if (on <= 0.f)
    {
        st().slideWanted[h] = 0.f;
        st().flatYawNeed[h] = 0.f;
        return;
    }
    const glm::vec3 muzzle = muzzleNow(s, h) - s.pos[h];
    glm::vec3       n{0.f};
    st().probes++;
    const float depth   = handpose::gunDepth(h, head, at, s.rot[h], muzzle, margin, za::min(margin, wallHandRoom), &n);
    const glm::vec3 fwd = axesOf(s.rot[h])[0];
    const glm::vec2 f{fwd.x, fwd.y}, w{n.x, n.y};
    if (depth <= 0.f || glm::length(f) < 1e-3f || glm::length(w) < 1e-3f)
    {
        st().flatYawNeed[h] = 0.f;
        return;
    }
    st().slideMet[h]   = true;
    const glm::vec2 fl = glm::normalize(f), wl = glm::normalize(w);
    st().slideNormal[h] = glm::vec3{wl, 0.f};
    // (Into the wall, degrees: 0 along it; pointing out of it, met with the hand's side: 0, all along.)
    const float into    = glm::degrees(za::asin(za::clamp(-glm::dot(fl, wl), 0.f, 1.f)));
    st().slideInto[h]   = into;
    st().slideDepth[h]  = depth;
    const float from    = za::clamp(vr_flat_wall_slide_from.value, 0.f, 90.f);
    const float to      = za::max(from + 1.f, za::clamp(vr_flat_wall_slide_to.value, 0.f, 90.f));
    st().slideWanted[h] = on * (1.f - geom::smooth01(za::clamp((into - from) / (to - from), 0.f, 1.f)));
    // Nothing drawn of the wall yet: the share is this one at once (the pose has nothing to step from).
    if (st().back[h] < slideDrawnBack && za::abs(st().flatYaw[h]) < 0.05f && st().tiltOn[h] <= 0.f && st().wallOn[h] <= 0.f)
    {
        st().slide[h]       = st().slideWanted[h];
        st().slideAtOnce[h] = true;
    }
    // The level turn: the muzzle turned away from the wall (+: left, when the wall's normal is to the gun's left).
    const float side    = fl.x * wl.y - fl.y * wl.x > 0.f ? 1.f : -1.f;
    const float most    = into * st().slide[h];
    st().flatYawNeed[h] = 0.f;
    if (flatplay::meleeIn(h) || most <= 0.f || depth <= tiltFrom)
    {
        return;
    }
    const auto depthAt = [&](float deg)
    {
        const Turned t = turnedAt(s, h, at, flatTurn(deg * side));
        st().probes++;
        return handpose::gunDepth(h, head, t.pos, t.rot, t.muzzle, margin, za::min(margin, wallHandRoom), nullptr, tiltFrom);
    };
    float lo = 0.f, hi = most;
    bool  out = false;
    for (float a = slideYawStep;; a += slideYawStep)
    {
        const float t = za::min(a, most);
        if (depthAt(t) <= tiltFrom)
        {
            hi  = t;
            out = true;
            break;
        }
        lo = t;
        if (t >= most)
        {
            break;
        }
    }
    for (int i = 0; out && i < slideYawHalvings; i++)
    {
        const float mid                      = 0.5f * (lo + hi);
        (depthAt(mid) <= tiltFrom ? hi : lo) = mid;
    }
    st().flatYawNeed[h] = (out ? hi : most) * side;
}

// What the way back can't clear (it stops with the arm folded, the stock at the chest, the rear sight vr_flat_ads_wall_keep
// from the eye), the drawn muzzle tilts up out of (vr_flat_wall_tilt): the least tilt about the view's right, round the
// hand, that leaves the weapon out of the walls where the way back leaves it, or all of the setting. The drawn gun only
// (flatplay::drawnOffset): the game's hand keeps the crosshair's turn, so the shots still go through the crosshair.
// The weapon's points count as in the wall `margin` short of it (vr_flat_wall_margin); the hand's own as they are, as a
// tilt round the hand doesn't move it (the way back keeps it the margin off).
// `at`: where the way back leaves the hand. A melee weapon never turns (flatplay::meleeIn): it only goes back.
void tiltNeedFor(const hands::State& s, int h, const glm::mat3& view, const glm::vec3& at, float margin)
{
    st().tiltNeed[h] = st().tiltDepth[h] = st().tiltLeft[h] = 0.f;
    st().tiltWanted[h]                                      = false;
    st().floorMet[h]                                        = false;
    st().floorDepth[h]                                      = 0.f;
    if (flatplay::meleeIn(h))
    {
        return;
    }
    // (No further than the muzzle pointing straight up, less tiltShortOfUp: past it the gun would lean back over him.)
    const glm::mat3 hand  = axesOf(s.rot[h]);
    const float     offUp = glm::degrees(za::acos(za::clamp(hand[0].z, -1.f, 1.f))); // the muzzle's way off straight up
    // (Sighted and looking down past sightTiltDownFrom, none by sightTiltDownTo: tilted there the gun's rear and the
    // hands went into the chest, 3.6 deep at 55 down; the gun's end stays hidden in the wall as it was.)
    const float sight = h == st().holding && sightPosed(h) ? za::clamp(st().adsT, 0.f, 1.f) : 0.f;
    const float down  = -view[0].z; // the sine of the look's pitch down
    // (And sighted, vr_flat_wall_tilt_sighted of it at most: tilted, the sights leave the ray.)
    const float     downFade  = 1.f -
                                geom::smooth01(
                                    za::clamp((down - sightTiltDownFrom) / (sightTiltDownTo - sightTiltDownFrom), 0.f, 1.f));
    float           sightFade = 1.f - sight * (1.f - za::clamp(vr_flat_wall_tilt_sighted.value, 0.f, 1.f) * downFade);
    const glm::vec3 muzzle    = muzzleNow(s, h) - s.pos[h];
    // (As drawn so far along a wall: its level turn first, vr_flat_wall_slide.)
    const glm::mat3 flat  = flatTurn(st().flatYaw[h]);
    const Turned    level = turnedAt(s, h, at, flat);
    // Lying down with the gun in the floor (vr_flat_prone_floor): all of the turn, sighted too, and at most all of
    // wallTiltMax whatever vr_flat_wall_tilt says -- the gun lies flush on the floor, and the tilt's blocks (no shot,
    // the ironsight waiting) hold while it does.
    glm::vec3 floorAt{0.f};
    st().floorDepth[h] = floorCounts()
                             ? handpose::gunFloorDepth(h, s.head, level.pos, level.rot, level.muzzle, floorMargin(), &floorAt)
                             : 0.f;
    st().floorAt[h]  = glm::transpose(axesOf(level.rot)) * floorAt; // (the gun's own frame: forward, right, up)
    st().floorMet[h] = st().floorDepth[h] > tiltFrom;
    if (st().floorMet[h])
    {
        sightFade = 1.f;
    }
    const float tiltMost = st().floorMet[h] ? wallTiltMax : za::clamp(vr_flat_wall_tilt.value, 0.f, wallTiltMax);
    const float most     = za::min(tiltMost * sightFade, offUp - tiltShortOfUp);
    if (most <= 0.f)
    {
        return;
    }
    st().probes++;
    const float before = gunDepthFloor(h, s.head, level.pos, level.rot, level.muzzle, margin, 0.f);
    st().tiltDepth[h] = st().tiltLeft[h] = before;
    // It turns round a point between the hand and its shoulder (vr_flat_wall_tilt_pivot): at the shoulder the whole arm
    // swings the gun up and back, and the hand keeps its reach.
    const glm::vec3 pivot = (flatplay::shoulderOf(s, h) - at) * za::clamp(vr_flat_wall_tilt_pivot.value, 0.f, 1.f);
    st().tiltPivot[h]     = glm::transpose(view) * pivot;
    if (before <= tiltFrom)
    {
        return;
    }
    st().tiltWanted[h] = true;
    st().tiltShare[h]  = sightFade;
    // (`stopPast`: gunDepth's. A step still in the wall only says so; the depth left (tiltLeft) is a clear step's or
    // the last one's, the whole weapon's.)
    const auto depthAt = [&](float deg, float stopPast = handpose::gunDepthWhole)
    {
        const glm::mat3 r      = flat * tiltTurn(h, view, deg, sightFade);
        const glm::mat3 turned = r * hand;
        st().probes++;
        return gunDepthFloor(h,
                             s.head,
                             at + pivot - r * pivot,
                             hands::anglesFromVectors(turned[0], turned[2]),
                             r * muzzle,
                             margin,
                             0.f,
                             stopPast);
    };
    // Fixed (vr_flat_wall_tilt_fixed): all of it, however little would clear.
    if (vr_flat_wall_tilt_fixed.value != 0.f)
    {
        st().tiltNeed[h] = most;
        st().tiltLeft[h] = depthAt(most);
        return;
    }
    // The least: in steps up to the most, then halved between the last step in and the first out.
    float lo = 0.f, hi = most, left = before;
    bool  out = false;
    for (float a = tiltStep;; a += tiltStep)
    {
        const float t = za::min(a, most);
        const float d = depthAt(t, t >= most ? handpose::gunDepthWhole : tiltFrom);
        left          = d;
        if (d <= tiltFrom)
        {
            hi  = t;
            out = true;
            break;
        }
        lo = t;
        if (t >= most)
        {
            break;
        }
    }
    for (int i = 0; out && i < tiltHalvings; i++)
    {
        const float mid = 0.5f * (lo + hi);
        const float d   = depthAt(mid, tiltFrom);
        if (d <= tiltFrom)
        {
            hi   = mid;
            left = d;
        }
        else
        {
            lo = mid;
        }
    }
    st().tiltNeed[h] = out ? hi : most;
    st().tiltLeft[h] = left;
}

// In the wall state, what the weapon as drawn (turned by drawnTurn's ease so far, round the pivot it turns on from
// `at`) leaves in the walls: the least way along `way` that clears it, from `at`, at most `most`. The arm then folds
// past the stock's place and into the torso (unseen from the eyes) as far as it needs. `cleared`: that way clears it
// (not cut short by `most`).
[[nodiscard]] float roomFor(
    const hands::State& s,
    int                 h,
    const glm::mat3&    view,
    const glm::vec3&    at,
    const glm::vec3&    way,
    float               most,
    float               margin,
    bool&               cleared)
{
    st().eyeCapped[h] = false;
    cleared           = false;
    if (most <= 0.f)
    {
        return 0.f;
    }
    const glm::mat3 r      = drawnTurn(h, view);
    const glm::mat3 turned = r * axesOf(s.rot[h]);
    const glm::vec3 rot    = hands::anglesFromVectors(turned[0], turned[2]);
    const glm::vec3 pivot  = (flatplay::shoulderOf(s, h) - at) * za::clamp(vr_flat_wall_tilt_pivot.value, 0.f, 1.f);
    const glm::vec3 pos    = at + pivot - r * pivot;
    const glm::vec3 muzzle = r * (muzzleNow(s, h) - s.pos[h]);
    // (Clear as the turn's own search counts it: the weapon's points `margin` short of a wall, the hand's wallHandRoom (its
    // fist round it), less than tiltFrom deep. gunBack's whole margin round the hand took the rifle under the view.)
    const auto depthAt = [&](float d)
    {
        st().probes++;
        return gunDepthFloor(h, s.head, pos + way * d, rot, muzzle, margin, za::min(margin, wallHandRoom), tiltFrom);
    };
    float need = 0.f;
    if (depthAt(0.f) > tiltFrom)
    {
        float lo = 0.f, hi = most;
        bool  out = false;
        for (float d = wallRoomStep;; d += wallRoomStep)
        {
            const float t = za::min(d, most);
            if (depthAt(t) <= tiltFrom)
            {
                hi  = t;
                out = true;
                break;
            }
            lo = t;
            if (t >= most)
            {
                break;
            }
        }
        for (int i = 0; out && i < wallRoomHalvings; i++)
        {
            const float mid                      = 0.5f * (lo + hi);
            (depthAt(mid) <= tiltFrom ? hi : lo) = mid;
        }
        need    = hi;
        cleared = out;
    }
    else
    {
        cleared = true;
    }
    // The wall wins over the eyes: no place both clears the wall and keeps the gun wallEyeLeastCm off the eyes when he
    // stands at it (the eyes are that near the wall). Tried: capping the way back there left the rifle's hand 1.2 cm in
    // the wall (crouched, 45 degrees) at 8 cm; and going further back till the gun was 15 cm off them took it out of
    // the view, down at the shoulder. st().eyeCapped only says it is that near (the status).
    if (need > 0.f)
    {
        st().probes++;
        st().eyeCapped[h] = handpose::gunNearest(h, s.head, pos + way * need, rot, muzzle) <
                            wallEyeLeastCm * 0.01f * units::metresToUnits();
    }
    return need;
}

// In the wall state, how far straight up (the world's up) the weapon as drawn (drawnTurn's ease so far, round its
// pivot) goes from `at` for its muzzle to stand vr_flat_wall_raise of the view's height up from its bottom edge, as
// seen from `eye`: turned muzzle up and pulled back, a pistol stood below the view (his ask, 2026-11-07), a long gun
// reaches well past it and stays. At most wallRaiseMost. (Straight up, not the view's up: looking down, that went into
// the wall, the way back then took the gun further back and the turn came and went, frame after frame. The walls are
// the way back's after it, from the raised place, and a ceiling pushBack's.)
[[nodiscard]] float raiseFor(const hands::State& s, int h, const glm::mat3& view, const glm::vec3& eye, const glm::vec3& at)
{
    const float share = za::clamp(vr_flat_wall_raise.value, 0.f, 1.f);
    // (Looking down past wallRaiseDownFrom, less, none by wallRaiseDownTo: looking down the view finds the weapon
    // anyway, and there the wall state ends, the gun no longer reaching the wall: a full raise dropped 4.5 units at
    // once at 52 down, flatsweep's main hand 1.04 units a degree.)
    const float down     = -view[0].z; // the sine of the look's pitch down
    const float downFade = 1.f -
                           geom::smooth01(
                               za::clamp((down - wallRaiseDownFrom) / (wallRaiseDownTo - wallRaiseDownFrom), 0.f, 1.f));
    if (share <= 0.f || r_refdef.fov_y <= 0.f || downFade <= 0.f)
    {
        return 0.f;
    }
    const glm::mat3 r      = drawnTurn(h, view);
    const glm::vec3 pivot  = (flatplay::shoulderOf(s, h) - at) * za::clamp(vr_flat_wall_tilt_pivot.value, 0.f, 1.f);
    const glm::vec3 pos    = at + pivot - r * pivot;
    const glm::vec3 muzzle = r * (muzzleNow(s, h) - s.pos[h]);
    const glm::vec3 m      = glm::transpose(view) * (pos + muzzle - eye); // forward, right, up
    if (m.x <= 1.f)
    {
        return 0.f; // (at the eye or behind it: no view height to speak of)
    }
    // The muzzle's height over its distance is to be `k`: (m.z + u * up) = k * (m.x + u * fwd), the world's up being
    // `fwd` along the view's forward and `up` along its up.
    const float k   = (2.f * share - 1.f) * ZA_MATH_TANF(glm::radians(r_refdef.fov_y) * 0.5f);
    const float fwd = view[0].z, up = view[2].z;
    const float per = up - k * fwd;
    if (per <= 0.1f)
    {
        return 0.f; // (looking nearly straight up or down: rising barely moves it on the screen)
    }
    return za::clamp((k * m.x - m.z) / per, 0.f, wallRaiseMost) * downFade;
}

// (wallpull) The way back's bend round the shoulder (shoulderBend, at the end of the file).
constexpr float shoulderBell = 1.25f; // the bell's half-width, in keeps (1.25: it dips to 0.95 of the keep at most)
constexpr float shoulderOut  = 1.f;   // the bend's way: this much out to the arm's side for 1 down

// pushBack's searches against the walls for hand `h`, the pose's own expensive part (against a wall ~1,300 lines
// traced: the way back, the slide along it, the tilt, the room and the raise): what they find, into st() (backNeed,
// tiltNeed, roomNeed and the rest: WallFound's), and `way`, the way back (the view's frame), and `roomMost`, how far
// back the pose may take it. Reads the pose `s` and the frame's eases, writes nothing else (WallKey: its inputs).
void wallSearch(const hands::State& s,
                int                 h,
                const glm::mat3&    view,
                const glm::vec3&    org,
                const glm::vec3&    hand,
                const glm::vec3&    shoulder,
                float               sight,
                glm::vec3&          way,
                float&              roomMost)
{
    const handpose::LineMemo lines; // (the search's lines kept while it runs: its looks repeat them)
    way                 = backWay(h, hand, shoulder);
    st().slideAtOnce[h] = false;
    // (Kept vr_flat_wall_margin off the wall, the hand on it too, in hipfire: sighted, the rear sight's place is
    // vr_flat_ads_wall_keep's.)
    // (None for a drill whose bit is let in: its housing comes to the wall as its bit goes in, drill::bitFree.)
    const bool  boring = drill::bitFree(h, glm::distance(s.pos[h], s.muzzle[h])) > 0.f;
    const float margin = boring ? 0.f : za::clamp(vr_flat_wall_margin.value, 0.f, wallMarginMax) * (1.f - sight);
    // Walking into a wall the state comes on ahead of it, and the turn that the wall will need starts: where the
    // player's level speed takes him in one vr_flat_wall_tilt_time, the weapon pushed back as far as the wall state
    // lets it. (After it: the gun went up to 44 cm into the wall while the state and the tilt eased in.) Walking
    // along a wall, or stopped, no sooner.
    // (As far as his box goes before a wall stops it: past it the lines from the head start in the wall and meet
    // nothing.)
    glm::vec3 ahead = glm::vec3{cl.velocity[0], cl.velocity[1], 0.f} *
                      za::clamp(vr_flat_wall_tilt_time.value, 0.f, tiltTimeMax);
    if (sight < 0.5f && glm::length(ahead) > wallStateFrom)
    {
        const auto tr = worldtrace::move(s.playerOrigin, aheadBoxMin, aheadBoxMax, s.playerOrigin + ahead, MOVE_NOMONSTERS);
        ahead *= !tr || tr->startsolid || tr->allsolid ? 0.f : tr->fraction;
    }
    const bool goingAhead = sight < 0.5f && glm::length(ahead) > wallStateFrom;
    // Along a wall (vr_flat_wall_slide): the angle it is met at, here or else there ahead; the way out leans from the
    // way back to the wall's level normal by the eased share (slideFor): along a wall met at a slant, the way back
    // ran nearly along it and took the gun 10 units back for 1 in (and none at all past gunBack's least way out).
    if (!flatplay::punching(h))
    {
        slideFor(s, h, s.head, s.pos[h], margin, sight);
        if (!st().slideMet[h] && goingAhead)
        {
            slideFor(s, h, s.head + ahead, s.pos[h] + ahead, margin, sight);
            st().flatYawNeed[h] = 0.f; // (the turn is the wall's here, not ahead: it comes with the push)
        }
    }
    const float slide = st().slide[h] * (1.f - sight);
    if (slide > 0.f && st().slideNormal[h] != glm::vec3{0.f})
    {
        const glm::vec3 lean = (view * way) * (1.f - slide) + st().slideNormal[h] * slide;
        if (glm::length(lean) > 1e-3f)
        {
            way = glm::transpose(view) * glm::normalize(lean);
        }
    }
    st().backWay[h] = way;
    // In the wall state (hipfire, at a wall: wallOn), the arm folds further, to vr_flat_wall_fold: the gun comes back
    // towards the chest and the hand off the wall, the stock to the chest (wallStockKeep), not past it. At the wall the
    // player stands 8 units nearer than his box's half (y 632 against 640), and the arm's 9 of 11 units and the stock's
    // clearance left the push back little room: the muzzle-up turn, the room past it (roomFor) and the free hand's pull
    // do the rest. (The third pass's way across the chest, off a wall at the gun's side, went: the room does it, and
    // across brought the rifle 9.6 cm from the eyes at 45 degrees, 17.6 without it.)
    // (Along a wall, none of it: the slide's share is off the state's, the arm keeps its reach.)
    const float wall      = geom::smooth01(st().wallOn[h]) * (1.f - sight) * (1.f - slide);
    const float armKeep   = za::clamp(vr_flat_wall_arm_keep.value, 0.f, wallArmMax);
    const float fold      = za::min(armKeep, za::clamp(vr_flat_wall_fold.value, 0.f, wallArmMax));
    const float keep      = armKeep + (fold - armKeep) * wall;
    const float hipMost   = za::max(0.f, glm::distance(hand, shoulder) - keep);
    const float sightMost = za::max(0.f, st().relief - za::clamp(vr_flat_ads_wall_keep.value, reliefMin, reliefMax));
    // (Never so far its stock goes into the chest: crouched at a wall it did, 2.3 deep.)
    // (Along a wall the way is out of it, across, not back into the arm's fold nor the stock into the chest: as far as
    // the arm reaches, by the slide's share. Its stop at the chest cut it from 16 to 2.5 units in one degree, and the
    // tilt came at once.)
    // (At most slideOutMost: pressed on a wall while walking into it, 21 units took the rifle across the view.)
    const auto  slideReach = [&](float r) { return r + (za::max(r, slideOutMost) - r) * slide; };
    const float reach      = hipMost + (sightMost - hipMost) * sight;
    // (stockBackMost takes no more than vr_flat_clear_stock of the clearance asked for.)
    const float clear = za::max(vr_flat_clear_stock.value, 0.f);
    const float most  = slideReach(
        flatplay::stockBackMost(s, h, glm::normalize(view * way), reach, clear + (wallStockKeep - clear) * wall));
    // Past that, in the wall state, the room the muzzle-up turn still needs (roomFor): the arm into the torso, the
    // hand up to wallPastShoulder past its shoulder.
    roomMost           = za::max(most, (glm::distance(hand, shoulder) + wallPastShoulder) * wall);
    st().wallWanted[h] = false;
    if (!flatplay::punching(h))
    {
        // (The level gun: as drawn so far along a wall, turned level out of it, not tilted up.)
        const Turned level = turnedAt(s, h, s.pos[h], flatTurn(st().flatYaw[h]));
        st().backNeed[h]   = handpose::gunBack(h, s.head, level.pos, level.rot, level.muzzle, view * way, most, margin);
        st().slideMost[h]  = most;
        const glm::vec3 backAt    = s.pos[h] + view * way * st().backNeed[h];
        const glm::vec3 tiltAt    = backAt;
        float           backAhead = 0.f;
        if (goingAhead)
        {
            st().probes++;
            backAhead = handpose::gunBack(h, s.head + ahead, level.pos + ahead, level.rot, level.muzzle, view * way, wallAheadMost, margin);
        }
        hands::State next;
        float        mostWall = 0.f;
        if (backAhead > wallStateFrom)
        {
            mostWall = slideReach(flatplay::stockBackMost(s,
                                                          h,
                                                          glm::normalize(view * way),
                                                          za::max(0.f, glm::distance(hand, shoulder) - fold),
                                                          za::min(clear, wallStockKeep)));
            next     = s;
            next.head += ahead;
            next.pos[h] += ahead;
        }
        // The muzzle-up turn needed here, or there ahead if that is more.
        tiltNeedFor(s, h, view, tiltAt, margin);
        if (backAhead > wallStateFrom)
        {
            const float     need = st().tiltNeed[h], depth = st().tiltDepth[h], left = st().tiltLeft[h],
                            share  = st().tiltShare[h];
            const bool      wanted = st().tiltWanted[h];
            const glm::vec3 pivot  = st().tiltPivot[h];
            tiltNeedFor(next, h, view, next.pos[h] + view * way * za::min(backAhead, mostWall), margin);
            if (!st().tiltWanted[h] || (wanted && need >= st().tiltNeed[h]))
            {
                st().tiltNeed[h]   = need;
                st().tiltDepth[h]  = depth;
                st().tiltLeft[h]   = left;
                st().tiltShare[h]  = share;
                st().tiltWanted[h] = wanted;
                st().tiltPivot[h]  = pivot;
            }
        }
        // In the wall state (wallOn) the way back is the turned weapon's, as drawn so far (none: a melee weapon): the
        // least that clears it, from the pose's own place, in all the room (roomFor). Turned up, that is less than the
        // level gun needed (the turn's least was measured there): the gun comes forward again, in the view and off the
        // eyes. Turning in, more: the walk-in's frames with the turn still easing in were the gun's worst, up to 26 cm
        // in. (Pulled back as the level gun needs and then turned, the rifle stood 9 cm before the eyes and a pistol
        // went below the view.) st().roomNeed: how much more than the level gun's way back (negative: less).
        st().roomNeed[h]  = 0.f;
        st().eyeCapped[h] = false;
        if (wall > 0.f)
        {
            bool  cleared = false;
            float b       = roomFor(s, h, view, s.pos[h], view * way, roomMost, margin, cleared);
            // Then up into the view (vr_flat_wall_raise), and the way back from there. (Its own check against the
            // walls, before the way back, cut it short looking a little down, the view's up into the wall: the
            // crouched shotgun's raise fell 3.4 -> 1.0 units from level to 2 degrees down.) Only where the level
            // place clears; where the raised one doesn't (a ceiling), halved down to what does.
            float up = cleared ? raiseFor(s, h, view, org, s.pos[h] + view * way * b) : 0.f;
            if (up > 0.f)
            {
                bool upCleared = false;
                const float upBack = roomFor(s, h, view, s.pos[h] + worldUp * up, view * way, roomMost, margin, upCleared);
                if (upCleared)
                {
                    b = upBack;
                }
                else
                {
                    float lo = 0.f, hi = up, loBack = b;
                    for (int i = 0; i < wallRaiseHalvings; i++)
                    {
                        const float mid        = 0.5f * (lo + hi);
                        bool        midCleared = false;
                        const float midBack = roomFor(s, h, view, s.pos[h] + worldUp * mid, view * way, roomMost, margin, midCleared);
                        if (midCleared)
                        {
                            lo     = mid;
                            loBack = midBack;
                        }
                        else
                        {
                            hi = mid;
                        }
                    }
                    up = lo;
                    b  = loBack;
                }
            }
            st().raiseNeed[h] = up * wall;
            st().roomNeed[h]  = b - st().backNeed[h];
        }
        // (The state from the level gun's way back, not the room's: turned up, that can be less than wallStateFrom,
        // and the state then went off and on again, frame after frame: flatsweep's poses never settled.)
        st().wallWanted[h] = sight < 0.5f &&
                             (st().backNeed[h] > wallStateFrom || st().tiltWanted[h] || backAhead > wallStateFrom);
        st().backNeed[h] += st().roomNeed[h];
    }
}

// What wallSearch reads for hand `h` in this pose (WallMemo).
[[nodiscard]] WallKey wallKey(const hands::State& s, int h, const glm::vec3& aim, const glm::vec3& org)
{
    const Sight& t = st();
    WallKey      k;
    k.frame        = host_framecount;
    k.slot         = flatplay::heldIn(h);
    k.model        = weapons::heldModel(h);
    k.holding      = t.holding;
    k.punching     = flatplay::punching(h);
    k.muzzleValid  = s.muzzleValid[h];
    k.muzzleKnown  = t.muzzleKnown[h];
    k.sightPosed   = sightPosed(h);
    k.floor        = floorCounts();
    k.aim          = aim;
    k.org          = org;
    k.viewAngles   = geom::vec(cl.viewangles);
    k.velocity     = geom::vec(cl.velocity);
    k.head         = s.head;
    k.headAngles   = s.headAngles;
    k.playerOrigin = s.playerOrigin;
    k.lean         = s.lean;
    k.bodyYaw      = s.bodyYaw;
    k.crouchRatio  = s.crouchRatio;
    k.headHeight   = s.headHeight;
    k.pos          = s.pos[h];
    k.rot          = s.rot[h];
    k.muzzle       = muzzleNow(s, h);
    k.shoulder     = flatplay::shoulderOf(s, h);
    k.stock        = t.stock[h];
    k.fovY         = r_refdef.fov_y;
    k.adsT         = t.adsT;
    k.relief       = t.relief;
    k.wallOn       = t.wallOn[h];
    k.slide        = t.slide[h];
    k.slideNormal  = t.slideNormal[h];
    k.backDrawn    = t.back[h] >= slideDrawnBack;
    k.flatYaw      = t.flatYaw[h];
    k.tilt         = t.tilt[h];
    k.tiltOn       = t.tiltOn[h];
    k.tiltShare    = t.tiltShare[h];
    return k;
}

// Each of the Sight measures wallSearch sets for hand `h`, with WallFound's: `both(found's, st()'s)`.
template <typename F>
void eachFound(WallFound& f, int h, F&& both)
{
    Sight& t = st();
    both(f.backNeed, t.backNeed[h]);
    both(f.raiseNeed, t.raiseNeed[h]);
    both(f.roomNeed, t.roomNeed[h]);
    both(f.tiltNeed, t.tiltNeed[h]);
    both(f.tiltDepth, t.tiltDepth[h]);
    both(f.tiltLeft, t.tiltLeft[h]);
    both(f.tiltShare, t.tiltShare[h]);
    both(f.slideWanted, t.slideWanted[h]);
    both(f.slide, t.slide[h]);
    both(f.slideInto, t.slideInto[h]);
    both(f.slideDepth, t.slideDepth[h]);
    both(f.slideMost, t.slideMost[h]);
    both(f.flatYawNeed, t.flatYawNeed[h]);
    both(f.floorDepth, t.floorDepth[h]);
    both(f.tiltWanted, t.tiltWanted[h]);
    both(f.wallWanted, t.wallWanted[h]);
    both(f.slideMet, t.slideMet[h]);
    both(f.eyeCapped, t.eyeCapped[h]);
    both(f.floorMet, t.floorMet[h]);
    both(f.slideNormal, t.slideNormal[h]);
    both(f.floorAt, t.floorAt[h]);
    both(f.tiltPivot, t.tiltPivot[h]);
    both(f.way, t.backWay[h]);
    both(f.slideAtOnce, t.slideAtOnce[h]);
}

// Whether two wall-search keys share discrete state and are close enough to reuse the cached result (same-frame pose
// passes that differ slightly while walking, or high-FPS frames > 120 Hz with tiny motion). Never used when
// vr_fixed_frames is set so deterministic sweeps/tests remain bit-exact.
[[nodiscard]] bool wallKeyReusable(const WallKey& a, const WallKey& b, double lastTime)
{
    if (a == b)
    {
        return true;
    }
    if (vr_fixed_frames.value != 0.f)
    {
        return false;
    }
    if (a.slot != b.slot || a.model != b.model || a.holding != b.holding || a.punching != b.punching ||
        a.muzzleValid != b.muzzleValid || a.muzzleKnown != b.muzzleKnown || a.sightPosed != b.sightPosed ||
        a.floor != b.floor || a.backDrawn != b.backDrawn)
    {
        return false;
    }
    const auto near3 = [](const glm::vec3& u, const glm::vec3& v, float maxDist2)
    {
        const glm::vec3 d = u - v;
        return glm::dot(d, d) <= maxDist2;
    };
    const bool sameFrame = a.frame == b.frame;
    if (sameFrame)
    {
        // Within a single frame, flatplay::poseHands runs up to 3x (frame start, move, view); reuse when the weapon
        // pose only shifted slightly (e.g. walk bob / sub-frame move) instead of re-tracing ~1,300 lines.
        return near3(a.head, b.head, 1.0f) && near3(a.pos, b.pos, 1.0f) && near3(a.playerOrigin, b.playerOrigin, 1.0f) &&
               near3(a.aim, b.aim, 0.0625f) && za::abs(a.adsT - b.adsT) <= 0.02f;
    }
    // Across frames above 120 Hz, reuse when the player and weapon are nearly stationary.
    if (realtime < lastTime || realtime - lastTime >= (1.0 / 120.0))
    {
        return false;
    }
    return near3(a.head, b.head, 0.0625f) && near3(a.pos, b.pos, 0.0625f) &&
           near3(a.playerOrigin, b.playerOrigin, 0.0625f) && near3(a.muzzle, b.muzzle, 0.0625f) &&
           near3(a.viewAngles, b.viewAngles, 0.0625f) && near3(a.rot, b.rot, 0.0625f) && near3(a.aim, b.aim, 0.0625f) &&
           za::abs(a.adsT - b.adsT) <= 0.01f && za::abs(a.wallOn - b.wallOn) <= 0.01f &&
           za::abs(a.slide - b.slide) <= 0.01f && za::abs(a.tilt - b.tilt) <= 0.01f;
}

// What wallSearch found for this hand earlier in the frame from the same reads (WallMemo), else its search.
void wallSearchMemo(const hands::State& s,
                    int                 h,
                    const glm::vec3&    aim,
                    const glm::mat3&    view,
                    const glm::vec3&    org,
                    const glm::vec3&    hand,
                    const glm::vec3&    shoulder,
                    float               sight,
                    glm::vec3&          way,
                    float&              roomMost)
{
    WallMemo&     m   = wallMemo();
    const WallKey key = wallKey(s, h, aim, org); // (before the search: it moves some of what it reads, st().slide)
    // (The slide moves between the frame's poses (each sets it at once where nothing is drawn yet, and the frame's ease
    // runs between them): one the kept search set at once, reading none of it before, is not asked to be the same.)
    WallKey asked = key;
    if (m.valid[h] && m.found[h].slideAtOnce)
    {
        asked.slide = m.key[h].slide;
    }
    if (m.valid[h] && wallKeyReusable(m.key[h], asked, m.lastTime[h]))
    {
        eachFound(m.found[h], h, [](const auto& kept, auto& now) { now = kept; });
        way      = m.found[h].way;
        roomMost = m.found[h].roomMost;
        return;
    }
    wallSearch(s, h, view, org, hand, shoulder, sight, way, roomMost);
    eachFound(m.found[h], h, [](auto& kept, const auto& now) { kept = now; });
    m.found[h].roomMost = roomMost;
    m.key[h]            = key;
    m.lastTime[h]       = realtime;
    m.valid[h]          = true;
}

// The held weapons against the walls: how far each must go back (handpose::gunBack) at the place this pose made for it,
// and the hand moved back by what has been eased so far (frame). Not a hand throwing a punch: a blow is the game's, and
// a blade reaches what it reaches (vr_melee_world_pass_*, in a headset). The wall searches the frame's earlier
// poses made from the same reads are taken (wallSearchMemo).
void pushBack(hands::State& s, const glm::vec3& aim)
{
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    const glm::mat3 view = axesOf(aim);
    st().drillTurnNeed   = 0.f;
    for (int h = 0; h < HAND_COUNT; h++)
    {
        st().backNeed[h] = st().raiseNeed[h] = st().drillPushNeed[h] = 0.f;
        st().drillDepthNeed[h]                                       = -1.f;
        st().tiltNeed[h]                                             = 0.f;
        st().tiltWanted[h] = st().wallWanted[h] = false;
        st().slideMet[h]                        = false;
        st().flatYawNeed[h]                     = 0.f;
        if (flatplay::heldIn(h) < 0 || !s.muzzleValid[h] || !st().muzzleKnown[h] || vr_flat_gun_collide.value == 0.f)
        {
            continue;
        }
        const bool drilling = drillAimed(s, h);
        if (drilling && st().drillBlend[h] >= 1.f)
        {
            // (drillflat: the drill's own hold, along its bit's line: no wall state, no turn up, no raise, no slide.)
            st().slideWanted[h] = st().swingStop[h] = st().bend[h] = 0.f;
            st().swingValid[h]                                     = false;
            drillHold(s, h, aim, org, dir);
            continue;
        }
        const glm::vec3 hand     = glm::transpose(view) * (s.pos[h] - org);
        const glm::vec3 shoulder = glm::transpose(view) * (flatplay::shoulderOf(s, h) - org);

        // As far as the arm folds in hipfire, as far as the rear sight comes to the eye in the sight.
        const float sight = h == st().holding && sightPosed(h) ? za::clamp(st().adsT, 0.f, 1.f) : 0.f;
        glm::vec3   way{0.f};
        float       roomMost = 0.f;
        wallSearchMemo(s, h, aim, view, org, hand, shoulder, sight, way, roomMost);
        glm::vec3 moved = view * way * za::min(st().back[h], roomMost) + worldUp * st().raise[h];
        // (wallpull) Round the shoulder, out to the arm's side and down, not through it: shoulderBend. Hipfire only (in
        // the sight the way is the sight's ray, which the sights stay on); a free hand pinned on the gun keeps off its
        // own shoulder the same way (the gun moves whole, by the more of the two).
        const float bendKeep = shoulderKeep() * (1.f - sight);
        st().bend[h]         = 0.f;
        if (bendKeep > 0.f && st().back[h] > 0.f)
        {
            const glm::vec3 wayW     = view * way;
            const glm::vec3 shoulder = flatplay::shoulderOf(s, h);
            const glm::vec3 out      = bendWay(wayW, s.head, shoulder);
            if (out != glm::vec3{0.f})
            {
                float bend = shoulderBend(s.pos[h], s.pos[h] + moved, shoulder, wayW, out, bendKeep);
                if (st().pinned && h == st().holding && st().helping >= 0 && st().pinShare > 0.f)
                {
                    const glm::vec3 helper = s.pos[st().helping];
                    bend                   = za::max(bend,
                                                     shoulderBend(helper,
                                                                  helper + moved * st().pinShare,
                                                                  flatplay::shoulderOf(s, st().helping),
                                                                  wayW,
                                                                  out,
                                                                  bendKeep));
                }
                moved += out * bend;
                st().bend[h] = bend;
            }
        }
        if (drill::toolHeld(h) && !flatplay::punching(h) && !flatplay::shoving(h))
        {
            moved = drillArms(s, h, s.rot[h]).within(s.pos[h] + moved) - s.pos[h];
        }
        if (drilling)
        {
            drillHold(s, h, aim, org, dir, moved);
            continue;
        }
        s.pos[h] += moved;
        if (posedT() > 0.f && h == st().holding)
        {
            st().sightMuzzle += moved;
        }
        if (st().pinned && h == st().holding)
        {
            s.grip2H[h] += moved;
            s.pos[st().helping] += moved * st().pinShare;
        }
        // A weapon's swing (flatplay's punch: the overhead swing) stops at the surface (his notes
        // 2026-11-08: it went through walls and props): back along the way to its shoulder at once, no ease, as far as
        // keeps its points vr_flat_punch_wall_margin off them, so the blow still meets the wall (QC's wall blows) and
        // goes no further. Any weapon, a gun's too (his notes 2026-11-10: a melee strike with a weapon went into the
        // wall; a gun swung with V was not stopped at all). An empty hand's punch: flatplay's handOffWall.
        st().swingStop[h] = 0.f;
        if (st().swingPoseTime[h] != vr_gametime) // (the pose is made several times a frame: the frame before's, kept)
        {
            st().swingPrevPos[h]   = st().swingPos[h];
            st().swingPrevRot[h]   = st().swingRot[h];
            st().swingPrevValid[h] = st().swingValid[h];
            st().swingPoseTime[h]  = vr_gametime;
        }
        st().swingValid[h] = false;
        if (flatplay::punching(h))
        {
            // (A negative margin: that far into it, the swing's bite, as flatplay's handOffWall.)
            const float m = za::clamp(vr_flat_punch_wall_margin.value, -wallMarginMax, wallMarginMax);
            // Where its own path met the wall (2026-11-11): from the frame before's pose, clear
            // of it, towards this one, the hand moved and turned as far along as keeps the weapon no deeper than its
            // bite. Pulled back towards the shoulder instead, a short strike (vr_flat_swing_strike 0.075: the axe 7
            // units into the wall the frame it arrived) left the blade's lines that frame off the wall and sliding down
            // along it, and no wall blow landed from 2 of 10 places (QC VR_Melee_Sweep sweeps the frame before's pose to
            // this one: on the path, it meets the wall as it came in).
            // (Its bite exactly: the halvings find the furthest point no deeper, so no slack is needed past it.)
            const float pathBite  = za::max(0.f, -m);
            const auto  pathDepth = [&](const glm::vec3& p, const glm::vec3& r)
            { return handpose::gunDepth(h, s.head, p, r, muzzleOff(s, h, r), 0.f, 0.f); };
            const bool onPath = st().swingPrevValid[h] && pathDepth(s.pos[h], s.rot[h]) > pathBite &&
                                pathDepth(st().swingPrevPos[h], st().swingPrevRot[h]) <= pathBite;
            if (onPath)
            {
                float lo = 0.f, hi = 1.f;
                for (int i = 0; i < swingPathHalvings; i++)
                {
                    const float     mid = 0.5f * (lo + hi);
                    const glm::vec3 p   = st().swingPrevPos[h] + (s.pos[h] - st().swingPrevPos[h]) * mid;
                    (pathDepth(p, flatplay::blendHandAngles(st().swingPrevRot[h], s.rot[h], mid)) > pathBite ? hi : lo) = mid;
                }
                const glm::vec3 p = st().swingPrevPos[h] + (s.pos[h] - st().swingPrevPos[h]) * lo;
                const glm::vec3 r = flatplay::blendHandAngles(st().swingPrevRot[h], s.rot[h], lo);
                st().swingStop[h] = za::max(glm::distance(p, s.pos[h]), 0.001f);
                if (vr_flatplay_debug.value >= 2)
                {
                    Con_Printf("flatwall: %s hand t %.3f swing path at %.3f of the frame's way, back %.2f now %.2f\n",
                               h == HAND_MAIN ? "main" : "off",
                               vr_gametime,
                               static_cast<double>(lo),
                               static_cast<double>(st().swingStop[h]),
                               static_cast<double>(pathDepth(p, r)));
                }
                s.rot[h] = r;
                s.pos[h] = p;
            }
        }
        if (flatplay::punching(h) && st().swingStop[h] <= 0.f)
        {
            // (A negative margin: that far into it, the swing's bite, as flatplay's handOffWall.)
            const float m = za::clamp(vr_flat_punch_wall_margin.value, -wallMarginMax, wallMarginMax);
            // (Again from where that left it, while still deeper than the bite: met at a slant, one pass left the
            // overhead swing's weapon up to 3 units in, 2026-11-10.)
            for (int pass = 0; pass < swingStopPasses; pass++)
            {
                const Turned    at      = turnedAt(s, h, s.pos[h], glm::mat3{1.f});
                const glm::vec3 handNow = glm::transpose(view) * (s.pos[h] - org);
                const float     more    = za::max(0.f,
                                                  handpose::gunBack(h,
                                                                    s.head,
                                                                    at.pos,
                                                                    at.rot,
                                                                    at.muzzle,
                                                                    view * way,
                                                                    glm::distance(handNow, shoulder),
                                                                    za::max(0.f, m)) -
                                                      za::max(0.f, -m));
                s.pos[h] += view * way * more;
                st().swingStop[h] += more;
                if (more <= 0.f)
                {
                    break;
                }
                const Turned moved = turnedAt(s, h, s.pos[h], glm::mat3{1.f});
                if (handpose::gunDepth(h, s.head, moved.pos, moved.rot, moved.muzzle, 0.f, 0.f) <=
                    za::max(0.f, -m) + swingStopSlack)
                {
                    break;
                }
            }
            // Then by the weapon's own depth (gunDepth): the traces from the eye gunBack goes by found the overhead
            // swing's weapon clear while it still stood up to 3 units in (measured 2026-11-10, 65 of 263 stopped frames
            // past 1 unit). Halved down to the least further way back that leaves it no deeper than its bite.
            const float bite    = za::max(0.f, -m) + swingStopSlack;
            const auto  depthAt = [&](float b)
            {
                const Turned t = turnedAt(s, h, s.pos[h] + view * way * b, glm::mat3{1.f});
                return handpose::gunDepth(h, s.head, t.pos, t.rot, t.muzzle, 0.f, 0.f);
            };
            const glm::vec3 handLeft = glm::transpose(view) * (s.pos[h] - org);
            const float     room     = glm::distance(handLeft, shoulder);
            if (vr_flatplay_debug.value >= 2 && st().swingStop[h] > 0.f)
            {
                Con_Printf("flatwall: %s hand t %.3f depth %.2f, at the shoulder %.2f (room %.1f)\n",
                           h == HAND_MAIN ? "main" : "off",
                           vr_gametime,
                           depthAt(0.f),
                           depthAt(room),
                           room);
            }
            if (st().swingStop[h] > 0.f && room > 0.f && depthAt(0.f) > bite && depthAt(room) <= bite)
            {
                float lo = 0.f, hi = room;
                for (int i = 0; i < swingStopHalvings; i++)
                {
                    const float mid                 = 0.5f * (lo + hi);
                    (depthAt(mid) > bite ? lo : hi) = mid;
                }
                s.pos[h] += view * way * hi;
                st().swingStop[h] += hi;
            }
            if (vr_flatplay_debug.value >= 2 && st().swingStop[h] > 0.f)
            {
                const Turned now = turnedAt(s, h, s.pos[h], glm::mat3{1.f});
                Con_Printf("flatwall: %s hand t %.3f swing back %.2f now %.2f\n",
                           h == HAND_MAIN ? "main" : "off",
                           vr_gametime,
                           st().swingStop[h],
                           handpose::gunDepth(h, s.head, now.pos, now.rot, now.muzzle, 0.f, 0.f));
            }
        }
        if (flatplay::punching(h))
        {
            st().swingPos[h]   = s.pos[h];
            st().swingRot[h]   = s.rot[h];
            st().swingValid[h] = true;
        }
    }
}

// The free hand let go at a wall (wallLetGo) goes to an empty hand's place, and that place was in the wall (the rifle's
// free hand 1.5 to 25 cm in, walked into it): it goes as far as keeps it vr_flat_wall_margin (and freeRoom, the fist)
// off the walls, of the way to its side (its shoulder's place, the arm hanging), eased like the push back and only as
// far as it has let go. Away from walls, and with a weapon of its own, nothing.
void freeOffWall(hands::State& s)
{
    st().freeNeed[0] = st().freeNeed[1] = 0.f;
    const int f                         = st().helping;
    if (st().holding < 0 || f < 0 || f == st().holding || flatplay::heldIn(f) >= 0)
    {
        return;
    }
    const float     letGo    = wallLetGo(st().holding);
    const glm::vec3 shoulder = flatplay::shoulderOf(s, f);
    glm::vec3       out{shoulder.x - s.head.x, shoulder.y - s.head.y, 0.f};
    out                  = glm::length(out) > 0.001f ? glm::normalize(out) : glm::vec3{0.f};
    const glm::vec3 side = shoulder + out * freeOut - glm::vec3{0.f, 0.f, flatplay::armReach() * freeDown};
    const glm::vec3 from = s.pos[f];
    if (letGo > 0.f && vr_flat_gun_collide.value != 0.f)
    {
        const float margin = za::clamp(vr_flat_wall_margin.value, 0.f, wallMarginMax) + freeRoom;
        const auto depthAt = [&](float t) { return handpose::pointWallDepth(s.head, from + (side - from) * t, margin); };
        if (depthAt(0.f) > 0.f)
        {
            float lo = 0.f, hi = 1.f;
            if (depthAt(1.f) <= 0.f)
            {
                for (int i = 0; i < freeHalvings; i++)
                {
                    const float mid                = 0.5f * (lo + hi);
                    (depthAt(mid) > 0.f ? lo : hi) = mid;
                }
            }
            st().freeNeed[f] = hi;
        }
    }
    s.pos[f] += (side - from) * (st().freeBack[f] * letGo);
}

// How much of the field of view the ironsight is taking this frame: vr_flat_aim_fov's degrees times how far the weapon
// has travelled onto the crosshair (st().adsT, over vr_flat_aim_time) -- so the view closes over those same seconds and
// opens back off them, whatever the toggle says meanwhile, and nothing is taken outside flatscreen play or once the
// travel is back to nothing.
// vr_flat_aim_fov's degrees are counted at vr_flat_aim_fov_ref: the ironsight's field of view for a view of `base` is
// the same magnification of it (the tangents of the half-angles in the same ratio), so a change of fov keeps the zoom.
[[nodiscard]] float adsFovFor(float base)
{
    const float ref  = za::clamp(vr_flat_aim_fov_ref.value, 60.f, 130.f);
    const float at   = za::max(minFov, ref - za::clamp(vr_flat_aim_fov.value, 0.f, 75.f));
    const float zoom = za::tan(glm::radians(ref * 0.5f)) / za::tan(glm::radians(at * 0.5f));
    return za::max(minFov, 2.f * glm::degrees(za::atan(za::tan(glm::radians(za::clamp(base, 1.f, 170.f) * 0.5f)) / zoom)));
}

[[nodiscard]] float fovNarrowNow()
{
    const float done = za::clamp(st().adsT, 0.f, 1.f);
    if (!flatplay::active() || done <= 0.f)
    {
        return 0.f;
    }
    return za::max(0.f, st().baseFov - adsFovFor(st().baseFov)) * done;
}

// vr_flat_ads_relief is the relief at vr_flat_aim_fov_ref with no model fov: the sight picture's size on the screen
// goes as 1 / (relief * tan(half the field of view the gun is drawn at)), so the relief is scaled to keep that size for
// this view's sighted field of view, or vr_flat_model_fov's where that draws the player's own models.
[[nodiscard]] float reliefScale()
{
    const float ref      = za::clamp(vr_flat_aim_fov_ref.value, 60.f, 130.f);
    const float refDrawn = za::max(minFov, ref - za::clamp(vr_flat_aim_fov.value, 0.f, 75.f));
    const float drawn    = vr_flat_model_fov.value > 0.f ? za::clamp(vr_flat_model_fov.value, 10.f, 170.f)
                                                         : adsFovFor(st().baseFov);
    return za::tan(glm::radians(refDrawn * 0.5f)) / za::tan(glm::radians(drawn * 0.5f));
}

// vr_flat_block_ads_reload: no ironsight while either hand's gun reloads.
[[nodiscard]] bool reloadBlocksAds()
{
    return vr_flat_block_ads_reload.value != 0.f &&
           (flatreload::busy(0) || flatreload::busy(1) || flatprocreload::busy(0) || flatprocreload::busy(1));
}

void setAds(bool on, const char* by)
{
    if (on && reloadBlocksAds())
    {
        return;
    }
    if (on == st().ads)
    {
        return;
    }
    st().ads = on;
    st().toggles++;
    if (vr_flatplay_debug.value)
    {
        Con_Printf("flatsight: ironsight %s (%s)%s\n",
                   on ? "on" : "off",
                   by,
                   st().ads && st().holding >= 0 && !zoomOnly(st().holding) && !sightalign::alignable(st().holding)
                       ? " -- the weapon held has no sights to align"
                       : "");
    }
}

// The right mouse button (+offhandattack, client::offhandButton) with one weapon held, whichever hand holds it
// (flatplay::routeFire; his words 2026-11-05: "right click holds ADS ... No need for dedicated ADS button"): vr_flat_aim_mode
// 0 the ironsight while it is held, 1 a press turns it on and the next off. Edges only, so `vr_flat_aim` said on the
// console stays until the button is used. A weapon in each hand, or none, and the button fires the left hand: an
// ironsight the button was holding goes off (the ironsight is refused there anyway: "nothing held one-handed").
void pollKey()
{
    const bool aims = flatplay::routeFire(false, false).rmbAims;
    const bool down = aims && Key_SeatDest() == key_game && client::offhandButton();
    if (!aims)
    {
        if (st().keyWas && vr_flat_aim_mode.value == 0.f)
        {
            setAds(false, "right mouse button (no lone weapon)");
        }
    }
    else if (vr_flat_aim_mode.value != 0.f)
    {
        if (down && !st().keyWas)
        {
            st().keyWaits = !st().ads && reloadBlocksAds();
            setAds(!st().ads, "right mouse button (toggle)");
        }
    }
    else if (down != st().keyWas)
    {
        st().keyWaits = down && reloadBlocksAds();
        setAds(down, "right mouse button (held)");
    }
    // Pressed in a reload that blocks it and held on: the ironsight as the reload ends (the author's ask, 2026-12-21).
    st().keyWaits = st().keyWaits && down;
    if (st().keyWaits && !reloadBlocksAds())
    {
        st().keyWaits = false;
        setAds(true, "right mouse button (held through a reload)");
    }
    st().keyWas = down;
}

// vr_flat_aim [0|1|toggle]: the same from the console (and from a -Script), flatscreen only.
void aim_f()
{
    if (!flatplay::active())
    {
        Con_Printf("Flatscreen aim: flatscreen play only (start the game with -flatscreenmode).\n");
        return;
    }
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "toggle";
    if (q_strcasecmp(arg, "toggle") == 0)
    {
        setAds(!st().ads, "vr_flat_aim");
    }
    else if (q_strcasecmp(arg, "1") == 0 || q_strcasecmp(arg, "on") == 0)
    {
        setAds(true, "vr_flat_aim");
    }
    else if (q_strcasecmp(arg, "0") == 0 || q_strcasecmp(arg, "off") == 0)
    {
        setAds(false, "vr_flat_aim");
    }
    else
    {
        Con_Warning("Flatscreen aim: use vr_flat_aim 0, 1 or toggle.\n");
    }
}

// How far a weapon's holding hand comes in to where the free arm (hand `helping`'s) reaches its grip at `grip`, that
// `share` of the way on it (pinToGrip's; gripPull's rehearsal of it): towards that arm's shoulder, by how far the grip
// stands past gripKeep of its reach.
[[nodiscard]] glm::vec3 reachPull(const hands::State& s, int helping, const glm::vec3& grip, float share)
{
    const glm::vec3 far  = grip - flatplay::shoulderOf(s, helping);
    const float     past = glm::length(far) - flatplay::armReach() * gripKeep;
    return past > 0.f ? -far * (past / glm::length(far) * share) : glm::vec3{0.f};
}

// The empty hand onto the held weapon's two-handed grip hotspot, eased from where flatplay put it. Only for a grip the
// pose can actually bring a hand to (carryToGrip, in apply below).
void pinToGrip(hands::State& s, const glm::vec3& reach, bool carry)
{
    st().pinned = false;
    // (At a wall the free hand lets go, and takes the grip again as the gun comes off it: wallLetGo.)
    const float share = st().holding >= 0 ? st().gripT * (1.f - wallLetGo(st().holding)) : 0.f;
    st().pinShare     = share;
    st().pinPointOk   = carry && st().holding >= 0 && st().helping >= 0;
    if (st().pinPointOk && share <= 0.f)
    {
        st().pinPoint = s.grip2H[st().holding] +
                        (s.pos[st().holding] - s.placedFrom[st().holding]); // (pinPoint: as below, unpulled)
    }
    if (!carry || st().holding < 0 || share <= 0.f)
    {
        return;
    }
    // A gun held in two hands comes in to where the other arm reaches its grip: across the chest, and nearer. (Not as
    // far while V thrusts its bayonet: both hands drive it out, the arms' stretch taking the rest: bayofix.)
    s.pos[st().holding] += reachPull(s,
                                     st().helping,
                                     s.grip2H[st().holding] + (s.pos[st().holding] - s.placedFrom[st().holding]),
                                     share * (1.f - flatplay::bayonetDrive2H(st().holding)));
    // The hotspot as the view placed it last frame, carried to this frame's pose with the holding hand.
    const glm::vec3 grip = s.grip2H[st().holding] + (s.pos[st().holding] - s.placedFrom[st().holding]);
    const glm::vec3 out  = st().helping == HAND_OFF ? reach * share : glm::vec3{0.f}; // E still reaches out with it
    s.pos[st().helping] += (grip - s.pos[st().helping]) * share + out;
    // vr_twohand measures the take and the keep against the point this pose reaches (apply puts the view's own point
    // back after it); the view places it again with the weapon it draws, which is the same point moved the same way.
    s.grip2H[st().holding] = grip;
    st().pinned            = true;
    st().pinPoint          = grip;
}

// The held weapon brought to the sight's place, over the travel: the hand where the solve has it (sighted), in the
// frame of the crosshair's ray, and the muzzle the shots go from where that gun's muzzle is. The zoom-only aim (his ask
// 2026-11-24: "make the weapon move a bit closer to the center of the screen"): no sights to put on the ray, so the
// holding hand is brought vr_flat_zoom_centre of the way sideways to the middle of the screen from the eye `org`,
// raised by vr_flat_zoom_up and pushed out by vr_flat_zoom_fwd (the view's frame), over st().zoomT eased. A pinned free
// hand and its grip go with it, as centreOnSight's do. The hand's turn is aimAtPoint's afterwards, from the moved
// muzzle, so the shots still go through the crosshair; the drawn hand follows the pose (flatplay::drawnOffset).
void zoomCentre(hands::State& s, const glm::vec3& aim, const glm::vec3& org)
{
    st().zoomShift = glm::vec3{0.f};
    const float t  = geom::smooth01(za::clamp(st().zoomT, 0.f, 1.f));
    if (t <= 0.f || st().holding < 0 || !zoomOnly(st().holding))
    {
        return;
    }
    const glm::mat3 view  = axesOf(aim);
    const glm::vec3 local = glm::transpose(view) * (s.pos[st().holding] - org);
    const glm::vec3 move{za::clamp(vr_flat_zoom_fwd.value, -8.f, 8.f),
                         -local.y * za::clamp(vr_flat_zoom_centre.value, 0.f, 1.f),
                         za::clamp(vr_flat_zoom_up.value, -8.f, 8.f)};
    st().zoomShift = view * move * t;
    s.pos[st().holding] += st().zoomShift;
    if (st().pinned)
    {
        s.grip2H[st().holding] += st().zoomShift;
        s.pos[st().helping] += st().zoomShift;
    }
}

void centreOnSight(hands::State& s, const glm::vec3& aim)
{
    st().shift     = glm::vec3{0.f};
    st().zoomShift = glm::vec3{0.f};
    st().offBefore = st().offAfter = st().offAsked = st().sightAngle = 0.f;
    if (st().holding < 0)
    {
        return;
    }

    // Measured whatever the ironsight is doing: where the muzzle this frame's pose leaves the crosshair's ray stands,
    // printed as the pair before -> after.
    glm::vec3 org, dir;
    flatplay::crosshairRay(s, aim, org, dir);
    const glm::vec3 m = muzzleNow(s, st().holding);
    offTheRay(org, dir, m, st().offBefore, st().sightAngle);
    st().offAfter    = st().offBefore;
    st().sightMuzzle = m;
    if (!sightPosed(st().holding))
    {
        st().relief = 0.f;
        zoomCentre(s, aim, org);
        return;
    }
    const glm::mat3 view   = axesOf(aim);
    const glm::vec3 helper = st().helping >= 0 ? glm::transpose(view) * (flatplay::shoulderOf(s, st().helping) - org)
                                               : glm::vec3{0.f};
    st().relief            = reliefFor(st().holding,
                                       glm::transpose(view) * (flatplay::shoulderOf(s, st().holding) - org),
                                       helper,
                                       flatplay::armReach());
    if (st().adsT <= 0.f)
    {
        return;
    }

    const Sighted   at     = sighted(st().holding, st().relief);
    const glm::vec3 muzzle = org + view * (at.hand + at.turn * st().muzzleLocal[st().holding]);
    st().shift             = (org + view * at.hand - s.pos[st().holding]) * st().adsT;
    s.pos[st().holding] += st().shift;
    if (st().pinned)
    {
        // The grip the other hand is holding travels with the hand it holds on to: their distance apart is unchanged.
        s.grip2H[st().holding] += st().shift;
        s.pos[st().helping] += st().shift;
    }
    st().sightMuzzle = m + (muzzle - m) * st().adsT;
    float deg        = 0.f;
    offTheRay(org, dir, muzzle, st().offAsked, deg);
    st().offAsked *= st().adsT;
    offTheRay(org, dir, st().sightMuzzle, st().offAfter, st().sightAngle);
}

// The share of its arm the free hand `helper` uses on the world point `at`: from the shoulder the body poses that arm on.
[[nodiscard]] float armShare(const hands::State& s, int helper, const glm::vec3& at)
{
    // (Hands on the body: from the rest shoulder, which the free hand's own place doesn't move. The posed one swings to
    // its hand, so the need read lower with the hand on the hotspot than off it, and the hand snapped between the two.)
    avatar::Skeleton k;
    const glm::vec3  root = !flatplay::onBody() && flatplay::drawnSkeleton(s, k) ? k.shoulder[helper]
                                                                                 : flatplay::shoulderOf(s, helper);
    return glm::distance(root, at) / za::max(flatplay::armReach(), 1.f);
}

// The stance. A long gun whose hotspot the view found (view::twoHandSpot: the weapon's own, from Weapon Offsets) turns
// the torso, and with no real grip to take (carry) the free hand is drawn on that hotspot, with the pose a helping hand
// has there: the view does that with this share (lookShare), and nothing here decides a place or a turn for it. Its
// game hand stays in the hanging pose, so no hold, weight, recoil or punch knows of it, and nothing moves the gun for
// it: an arm that can't reach goes back to hanging, eased.
void stanceAndLook(const hands::State& s, const glm::vec3& aim, const glm::vec3& reach, bool carry, bool freshFrame)
{
    if (st().lookHand >= 0 && flatplay::heldIn(st().lookHand) >= 0)
    {
        st().lookT    = 0.f; // it took a weapon of its own: that pose is the shots'
        st().lookHand = -1;
    }
    // A gun held with the other hand free and a hotspot for it: a long gun's stance, or a pistol's (both hands in front
    // of him). Not dual wielding (the other hand holds), not a melee weapon (no sight line: aimsAtPoint), not a gun
    // with no hotspot: one hand. (A gun on its reload trip to the hip has no stance: the free hand hangs relaxed until
    // it is back; vr_flatreload.cpp.) (Nor while the free hand is away with the quick grenade, vr_flatgrenade.cpp: the
    // gun is held one-handed till it is back.) (The procedural reload's free hand counts as empty for the whole trip,
    // the round it carries too: the stance taken off as a pair came into the hand and put back as it went in pushed the
    // gun ~4 units forward and snapped it back each trip, his "jolt" after the tilt-in, prlfix 2026-11-28;
    // vr_flatprocreload.cpp.) (Nor through a dual reload's plan, its first trip to its last draw: each gun one-handed
    // till both are back in hand; the free hand took the gun left in the other on the hotspot in the pause before the
    // draw, rsdual; flatreload::dualPlan.)
    const bool twoHandGun = st().holding >= 0 && st().helping >= 0 && aimsAtPoint(s, st().holding) &&
                            (emptyHand(st().helping) || flatprocreload::busy(st().helping)) &&
                            st().spot[st().holding] >= 0 && !flatreload::busy(st().holding) &&
                            !flatgrenade::letsGo(st().holding, st().helping) &&
                            !flatswim::freesHand() && // (nor swimming: the free hand swims, vr_flatswim.cpp)
                            !flatreload::dualPlan();
    const bool pistol     = twoHandGun && glm::length(st().muzzleLocal[st().holding]) < longGunMuzzle;
    const bool longGun    = twoHandGun && (!pistol || vr_flat_stance_pistol.value != 0.f);
    st().armHip = st().armSight = 0.f;
    float slide                 = 0.f;
    float slideHip              = 0.f;
    // Where the arm can't take the hotspot at `at` (world; `along`: the gun's forward), how far down the fore-end it takes it within
    // `keep` of its reach: |v - f d| = keep, the nearer root; never nearer the holding hand than slideKeepAhead.
    const auto slideFor = [&](const glm::vec3& at, const glm::vec3& along, float keepShare)
    {
        const glm::vec3 v    = at - flatplay::shoulderOf(s, st().helping);
        const float     keep = keepShare * za::max(flatplay::armReach(), 1.f);
        const float     vf   = glm::dot(v, along);
        const float     disc = vf * vf - glm::dot(v, v) + keep * keep;
        return za::clamp(disc > 0.f ? vf - za::sqrt(disc) : vf,
                         0.f,
                         za::max(0.f, st().spotLocal[st().holding].x - slideKeepAhead));
    };
    if (longGun)
    {
        const glm::vec3& local = st().spotLocal[st().holding];
        const glm::mat3  held  = axesOf(s.rot[st().holding]);
        const glm::vec3  hipAt = s.pos[st().holding] - st().shift + held * local;
        st().armHip            = armShare(s, st().helping, hipAt);
        // (Hipfire too: crouched and looking up, the pose can't bring the hotspot itself into reach without the stock in his chest.)
        if (flatplay::onBody() && st().armHip > spotKeepHip)
        {
            slideHip    = slideFor(hipAt, held[0], spotKeepHip);
            st().armHip = armShare(s, st().helping, hipAt - held[0] * slideHip);
        }
        if (sightPosed(st().holding))
        {
            glm::vec3 org, dir;
            flatplay::crosshairRay(s, aim, org, dir);
            const Sighted   at     = sighted(st().holding, st().relief);
            const glm::mat3 view   = axesOf(aim);
            const glm::vec3 spotAt = org + view * (at.hand + at.turn * local);
            st().armSight          = armShare(s, st().helping, spotAt);
            // Sighted, where the relief can't come nearer (reliefFor's floor): the free hand down the fore-end, along
            // the gun, to where its arm takes it within spotKeepAds. |v - f d| = keep, the nearer root; never nearer
            // the holding hand than slideKeepAhead.
            if (flatplay::onBody() && st().armSight > spotKeepAds)
            {
                const glm::vec3 f = view * (at.turn * glm::vec3{1.f, 0.f, 0.f});
                slide             = slideFor(spotAt, f, spotKeepAds);
                st().armSight     = armShare(s, st().helping, spotAt - f * slide);
            }
        }
    }
    if (freshFrame)
    {
        const float sighted = posedT();
        st().lookSlide      = slideHip + (slide - slideHip) * sighted;
    }
    if (!freshFrame)
    {
        return;
    }
    st().lookView     = axesOf(aim);
    st().lookPitch    = aim.x;
    const bool on     = vr_flat_stance.value != 0.f;
    st().stanceWanted = on && longGun;
    st().stanceGun    = st().stanceWanted && !carry;
    if (st().stanceWanted)
    {
        st().stanceHand   = st().holding;
        st().stancePistol = pistol;
        st().stanceSign = st().helping == HAND_OFF
                              ? -1.f
                              : 1.f; // the yaw grows to his left: the left shoulder comes forward by a turn to the right
    }
    // What decides it is what the arm needs where the gun stands, or is going: the sight's place while it is asked for.
    const bool  sightWanted = st().adsWanted && sightPosed(st().holding); // (a zoom-only gun stays in its pose)
    const float need        = sightWanted ? st().armSight : st().armHip;
    st().lookFar            = need > lookKeep || (st().lookFar && need > lookKeep - lookBack);
    // Hands on the body: the hand goes off the hotspot as the need grows past lookSoftFrom, all of it by lookKeep, and comes back the
    // same way: a look that takes the hotspot out of reach takes the hand off it over some degrees, not in a frame.
    // (Sighted, the gun stands where the arm reaches it nearly straight, along the fore-end: reliefFor's spotKeepAds.)
    const float softFrom = sightWanted ? lookSoftFromAds : lookSoftFrom;
    const float softTo   = sightWanted ? lookKeepAds : lookKeep;
    const float soft     = za::clamp((need - softFrom) / (softTo - softFrom), 0.f, 1.f);
    st().lookTarget      = flatplay::onBody() ? 1.f - soft * soft * (3.f - 2.f * soft) : 1.f;
    if (flatplay::onBody())
    {
        st().lookFar = soft >= 1.f;
    }
    // E: a force grab takes the free hand off the gun to turn its palm out (vr_flatfgrab.cpp), and back on after.
    const bool reaching = (st().helping >= 0 &&
                           (flatfgrab::busy(st().helping) || flatattach::busy(st().helping) ||
                            flathand::busy(st().helping) || // (flathandpress: pointing, pressing a button)
                            (flatprocreload::busy(st().helping) && !flatprocreload::freesForGrip(st().helping)))) ||
                          (st().helping == HAND_OFF && glm::length(reach) > 0.f);
    // The hands' swap (vr_flatswap.cpp; his words 2026-11-12: "The rocket launcher is the only one where it looks good.
    // Please look at what the rocket launcher does, and use the same logic for other similar 2H weapons"): the rocket
    // launcher's free hand is on a real grip, which the swap blocks until the weapon has changed hands
    // (flatswap::gripBlocked), so it lets go at gripEase as the release takes it to the empty hand's guard, and the new
    // free hand takes the grip at gripEase during the attach. The look is drawn only: it stayed on the gun through the
    // release (the hand never seen to let go) and came to the new free hand at lookEase, after the attach was over. Now
    // it goes as the grip does (vr_flat_swap_look 1).
    st().lookSwap         = vr_flat_swap_look.value != 0.f && flatswap::busy();
    const bool swapLetsGo = st().lookSwap && flatswap::gripBlocked();
    // (revspinflat: the revolver spun round the trigger finger, vr_revolver_twirl_now: the free hand lets go of it at
    // once and takes it again as it comes home. On the hotspot it was carried round the spin with it, the arm swinging
    // through the view; a headset's free hand only holds it while he grips it.)
    const bool spinLetsGo = revspin::spinning(st().holding);
    st().lookFast   = longGun && (reaching || flatplay::punching(st().helping) || flatplay::shoving(st().helping) ||
                                  swapLetsGo || spinLetsGo);
    st().lookWanted = st().stanceWanted && !carry && !st().lookFar && !st().lookFast;
    if (st().lookWanted)
    {
        st().lookHand = st().helping;
    }
}

// vr_flat_recoil_probe: the most a shot's recoil moved the drawn weapons since the last print, before and after the
// ironsight's share (keepRecoil), and the share the last frame kept. The test fires hipfire, then sighted, and compares.
struct RecoilProbe
{
    float rawPos{0.f}, rawAngles{0.f}, drawnPos{0.f}, drawnAngles{0.f}, share{1.f};
};
RecoilProbe recoilProbe; // seat-shared: a probe's own (one at a time)

void recoilProbe_f()
{
    const RecoilProbe& p = recoilProbe;
    Con_Printf("flatrecoil: raw %.4f u %.4f deg drawn %.4f u %.4f deg share %.3f (vr_flat_ads_recoil %g, ads %.3f)\n",
               p.rawPos,
               p.rawAngles,
               p.drawnPos,
               p.drawnAngles,
               p.share,
               vr_flat_ads_recoil.value,
               za::clamp(st().adsT, 0.f, 1.f));
    recoilProbe = RecoilProbe{};
}

// elbowPole's share for the look hand `h` looking up (its elbow under the gun), as it stands this frame (0: another hand).
[[nodiscard]] float upElbowWant(int h)
{
    if (h != st().lookHand)
    {
        return 0.f;
    }
    // (Quake's pitch: negative is up.)
    const float up = geom::smooth01(za::clamp((-st().lookPitch - elbowUpFrom) / (elbowUpFull - elbowUpFrom), 0.f, 1.f));
    return za::clamp(vr_flat_up_elbow.value, 0.f, 1.f) * up * lookShare(h);
}

} // namespace

bool handEmpty(int h)
{
    return h >= 0 && h < 2 && emptyHand(h);
}

glm::vec3 crosshairHit(const hands::State& s, const glm::vec3& aim)
{
    return crosshairPoint(s, aim);
}

static void check_f();

void init()
{
    Cmd_AddCommand("vr_flat_recoil_probe", recoilProbe_f);
    Cmd_AddCommand("vr_flat_aim", aim_f);
    Cmd_AddCommand("vr_flat_sight_check", check_f);
}

// Everything back to nothing: the ironsight's toggle off, every travel and hold undone (outside flatscreen play, and a
// batched test case's start: vr_test_reset, testbatch3: a case's vr_flat_aim 1 otherwise left the next case's
// ironsight on).
void forget()
{
    wallMemo().valid[HAND_OFF] = wallMemo().valid[HAND_MAIN] = false;
    {
        st().ads = st().keyWas = false;
        st().gripWanted = st().adsWanted = false;
        st().gripT = st().adsT = st().zoomT = 0.f;
        st().zoomWas                        = false;
        st().zoomEngageAt                   = -1e9;
        st().zoomShift                      = glm::vec3{0.f};
        st().heldOffPose = st().keptGrip = false;
        st().lastTime                    = -1e9;
        st().holding = st().helping = st().lastHolding = st().lastHelping = -1;
        st().pinned = st().atGrip = st().armed = false;
        st().lookT = st().stanceT = 0.f;
        st().lookWanted = st().lookFar = st().lookFast = st().lookSwap = st().stanceWanted = st().stanceGun = st().drawnKnown = false;
        st().lookHand = st().stanceHand = -1;
        st().spot[0] = st().spot[1] = -1;
        st().edgeFrame              = -1;
        for (int h = 0; h < HAND_COUNT; h++)
        {
            st().drillBlend[h] = st().drillPush[h] = st().drillPushNeed[h] = 0.f;
            st().drillDepth[h] = st().drillDepthNeed[h] = -1.f;
            st().back[h] = st().backNeed[h] = 0.f;
            st().tilt[h] = st().tiltNeed[h] = st().tiltOn[h] = st().tiltPitch[h] = st().tiltShare[h] = st().tiltAngle[h] = 0.f;
            st().tiltWanted[h] = st().wallWanted[h] = false;
            st().wallOn[h] = st().freeNeed[h] = st().freeBack[h] = 0.f;
            st().roomNeed[h] = st().raiseNeed[h] = st().raise[h] = 0.f;
            st().eyeCapped[h]                                    = false;
            st().slideWanted[h] = st().slide[h] = st().flatYawNeed[h] = st().flatYaw[h] = st().upAngle[h] = 0.f;
            st().wallElbow[h]                                                                             = 0.f;
            st().upElbow[h]                                                                               = 0.f;
            st().slideMet[h]                                                                              = false;
            st().slideNormal[h] = glm::vec3{0.f};
            st().sightModel[h]  = nullptr;
        }
        if (st().fovNarrow != 0.f)
        {
            st().fovNarrow = 0.f; // a headset took the game back with the ironsight on: the view is the player's own again
            vid.recalc_refdef = 1;
        }
    }
}

void testReset()
{
    forget();
}

void frame()
{
    if (!flatplay::active())
    {
        forget();
        return;
    }

    // One frame's step (this runs once a frame, before the hands are posed; the eases are the state's, the pose reads
    // them).
    const double t  = vr_gametime;
    const float  dt = st().lastTime > -1e8 ? za::clamp(static_cast<float>(t - st().lastTime), 0.f, 0.1f) : 0.f;
    st().lastTime   = t;
    // (A grip vr_twohand holds with no pose carrying the hand there, a melee weapon's up its handle: all the way on
    // while held, so its let-go eases the hand off it from there, as a gun's pinned grip does: keptGrip in apply.)
    st().gripT = st().heldOffPose ? 1.f
                                  : za::clamp(st().gripT + (st().gripWanted ? 1.f : -1.f) * ease(gripEase, dt), 0.f, 1.f);
    // (flatfix4: a procedural reload's return to a grip the pin takes: the pin, and the gun's pull in with it, on in
    // step with the key, all on at its end as the hand reaches the grip's point; flatprocreload::returnShare.)
    if (const float back = st().helping >= 0 ? flatprocreload::returnShare(st().helping) : -1.f;
        back >= 0.f && pinTakes(st().helping) && !flatreload::dualPlan())
    {
        st().gripT = back; // (reloadfix7: exactly the key's, the lock's too (scrubbed either way): its own ease ran ahead of the key)
    }
    {
        const float to   = st().lookWanted ? st().lookTarget : 0.f;
        const float step = ease(st().lookFast || st().lookSwap ? gripEase : lookEase, dt);
        st().lookT       = za::clamp(st().lookT + za::clamp(to - st().lookT, -step, step), 0.f, 1.f);
        // (flatfix4: a procedural reload's return the look carries: on in step with the key, which holds the hand where
        // it set off, so the hand is drawn straight onto the hotspot; flatprocreload::returnShare.)
        if (const float back = st().helping >= 0 ? flatprocreload::returnShare(st().helping) : -1.f;
            back >= 0.f && lookTakes(st().helping))
        {
            st().lookHand = st().helping;
            st().lookT    = back; // (reloadfix7: exactly the key's, as the pin's)
        }
        // (reloadstudio6: the first key's let-go, lookLeave: never more after it than the key left, so nothing comes back.)
        if (const float leave = st().lookHand >= 0 ? flatprocreload::lookLeave(st().lookHand) : -1.f; leave >= 0.f)
        {
            st().lookT = za::min(st().lookT, leave);
        }
    }
    {
        const float was = st().stanceT;
        st().stanceT    = za::clamp(st().stanceT + (st().stanceWanted ? 1.f : -1.f) * ease(stanceEase, dt), 0.f, 1.f);
        // (reloadstudio6: let go on a procedural reload's Eject key, in step with it: flatprocreload::stanceLeave.)
        if (const float leave = flatprocreload::stanceLeave(); leave >= 0.f && !st().stanceWanted)
        {
            st().stanceT = flatprocreload::status().locked ? leave : za::min(was, leave); // (the lock: scrubbed either way)
        }
    }
    // The ironsight's travel is spent at a steady rate, so it is over in the cvar's own seconds; 0 asks for the whole
    // of it this frame. The weapon's shift onto the crosshair (apply) and the field of view go by the same fraction.
    const float aim = aimSeconds();
    st().adsT       = aim <= 0.f ? (st().adsWanted ? 1.f : 0.f)
                                 : za::clamp(st().adsT + (st().adsWanted ? 1.f : -1.f) * dt / aim, 0.f, 1.f);
    // The zoom-only aim's move of the gun to the middle (zoomCentre), over vr_flat_zoom_time (-1: the zoom's own
    // travel), and the moment it engages (the visor's shimmer, zoomVisor).
    {
        const bool  zoomOn = st().adsWanted && st().holding >= 0 && zoomOnly(st().holding);
        const float zs     = vr_flat_zoom_time.value < 0.f ? aim : za::clamp(vr_flat_zoom_time.value, 0.f, aimTimeMax);
        st().zoomT = zs <= 0.f ? (zoomOn ? 1.f : 0.f) : za::clamp(st().zoomT + (zoomOn ? 1.f : -1.f) * dt / zs, 0.f, 1.f);
        if (zoomOn && !st().zoomWas)
        {
            st().zoomEngageAt = t;
        }
        st().zoomWas = zoomOn;
    }
    st().probesLast = st().probes;
    st().probes     = 0;
    st().drillTurn += (st().drillTurnNeed - st().drillTurn) * ease(drillTurnEase, dt);
    // A wall met: back at once, nearly; cleared: out again over a moment, whichever way the view or the player moved.
    for (int h = 0; h < HAND_COUNT; h++)
    {
        constexpr float drillTransition = 0.125f; // seconds, reversible on a quick tap
        const float     step            = dt / drillTransition;
        st().drillBlend[h]              = drill::toolRunning(h) ? za::min(1.f, st().drillBlend[h] + step)
                                          : drill::toolHeld(h)  ? za::max(0.f, st().drillBlend[h] - step)
                                                                : 0.f;
        st().back[h] += (st().backNeed[h] - st().back[h]) * ease(st().backNeed[h] > st().back[h] ? backIn : backOut, dt);
        st().drillPush[h] += (st().drillPushNeed[h] - st().drillPush[h]) * ease(drillPushEase, dt);
        st().drillDepth[h] = st().drillDepthNeed[h] < 0.f || st().drillDepth[h] < 0.f
                                 ? st().drillDepthNeed[h]
                                 : st().drillDepth[h] +
                                       (st().drillDepthNeed[h] - st().drillDepth[h]) * ease(drillDepthEase, dt);
        st().raise[h] += (st().raiseNeed[h] - st().raise[h]) *
                         ease(st().raiseNeed[h] > st().raise[h] ? backIn : backOut, dt);
        // The tilted pose eases in, and back out off the wall, over vr_flat_wall_tilt_time (0: at once). In it, its
        // pitch follows the least that clears at tiltPitchEase over that time (it went straight after it before, 4.7
        // degrees of gun per degree of look going down into a wall); easing out, it keeps the pitch it had.
        const float tiltTime = za::clamp(vr_flat_wall_tilt_time.value, 0.f, tiltTimeMax);
        if (st().tiltWanted[h])
        {
            st().tiltPitch[h] = st().tiltOn[h] <= 0.f || tiltTime <= 0.f
                                    ? st().tiltNeed[h]
                                    : st().tiltPitch[h] +
                                          (st().tiltNeed[h] - st().tiltPitch[h]) * ease(tiltPitchEase / tiltTime, dt);
        }
        const float onStep = tiltTime > 0.f ? dt / tiltTime : 1.f;
        st().tiltOn[h]     = za::clamp(st().tiltOn[h] + (st().tiltWanted[h] ? onStep : -onStep), 0.f, 1.f);
        // (The wall state comes on faster than it goes: wallInShare of the time.)
        st().wallOn[h] = za::clamp(st().wallOn[h] + (st().wallWanted[h] ? onStep / wallInShare : -onStep), 0.f, 1.f);
        st().freeBack[h] += (st().freeNeed[h] - st().freeBack[h]) *
                            ease(st().freeNeed[h] > st().freeBack[h] ? backIn : backOut, dt);
        // (At most tiltRateMost a second either way: walked into a wall sighted, pressed on it, the gun 10 units in, the
        // least that clears is 82 degrees, and the ease's middle took it up 9.4 degrees a frame; realpush, ROUND26 "flatpush".)
        const float tiltTo   = geom::smooth01(st().tiltOn[h]) * st().tiltPitch[h];
        const float tiltRate = tiltTime > 0.f ? tiltRateMost * dt : wallTiltMax; // (0: at once)
        st().tilt[h] += za::clamp(tiltTo - st().tilt[h], -tiltRate, tiltRate);
        // Along a wall (vr_flat_wall_slide): the share follows the angle the wall is met at, and the level turn its need,
        // over about vr_flat_wall_slide_time, both ways (the push out, eased as the way back, keeps it out meanwhile).
        const float slideTime = za::clamp(vr_flat_wall_slide_time.value, 0.f, slideTimeMax);
        const float slideStep = slideTime > 0.f ? ease(slideEaseTimes / slideTime, dt) : 1.f;
        st().slide[h] += (st().slideWanted[h] - st().slide[h]) * slideStep;
        st().flatYaw[h] += (st().flatYawNeed[h] - st().flatYaw[h]) * slideStep;
        // (Settled: the share's tail ran down through the denormals for 4 s, and the frame's poses, its first made
        // before this step, could not share their wall searches meanwhile: WallMemo.)
        if (za::abs(st().slideWanted[h] - st().slide[h]) < easeSettled)
        {
            st().slide[h] = st().slideWanted[h];
        }
        if (za::abs(st().flatYawNeed[h] - st().flatYaw[h]) < easeSettled)
        {
            st().flatYaw[h] = st().flatYawNeed[h];
        }
        // The gun hand's elbow out of a wall (elbowPole): as the gun is pushed back, over wallElbowTime at least.
        const float wallWant = h == st().stanceHand && h != st().lookHand
                                   ? za::clamp(vr_flat_wall_elbow.value, 0.f, 1.f) *
                                         geom::smooth01(za::clamp(st().back[h] / wallElbowFull, 0.f, 1.f)) *
                                         (1.f - st().slide[h]) // (along a wall the push is out of it, not back: the elbow stays)
                                   : 0.f;
        const float wallStep = dt / wallElbowTime;
        st().wallElbow[h] += za::clamp(wallWant - st().wallElbow[h], -wallStep, wallStep);
        // (wallpull) The way back's bend round the shoulder, with the armstep lines (vr_debug_arm 5), while it pulls.
        if (vr_debug_arm.value == 5.f && (st().back[h] > 0.01f || st().bend[h] > 0.f))
        {
            Con_Printf("wallpull %d: back %.2f raise %.2f bend %.2f tilt %.1f wall %.2f\n",
                       h,
                       st().back[h],
                       st().raise[h],
                       st().bend[h],
                       st().tilt[h],
                       st().wallOn[h]);
        }
        // (ladderelbow) The look hand's elbow under the gun (elbowPole) goes as its share does, and as the look passes
        // to the other hand it lets go over wallElbowTime, not at once (vrtesthall's ladder: 0.91 -> 0 in a frame, the
        // off hand's elbow 5.2 units).
        const float upWant = upElbowWant(h);
        st().upElbow[h]    = upWant >= st().upElbow[h] ? upWant : za::max(upWant, st().upElbow[h] - wallStep);
        const auto angleOf = [](const glm::mat3& r)
        { return glm::degrees(za::acos(za::clamp(0.5f * (r[0][0] + r[1][1] + r[2][2] - 1.f), -1.f, 1.f))); };
        const glm::mat3 axes = axesOf(geom::vec(cl.viewangles));
        st().tiltAngle[h]    = angleOf(drawnTurn(h, axes));
        st().upAngle[h] = angleOf(tiltTurn(h, axes, st().tilt[h], geom::smooth01(st().tiltOn[h]) * st().tiltShare[h]));
    }

    pollKey();

    // The field of view is chosen when the engine recalculates its view (gl_screen.c's SCR_CalcRefdef through
    // VR_FlatAdsFov), and that happens on demand: ask for it the frame the ironsight's share of it changes, which
    // while it is travelling is every frame -- and a weapon with no sights taken up while it is on, or a
    // vr_flat_aim_fov or vr_flat_aim_time moved from the console or the menu.
    const float narrow = fovNarrowNow();
    if (narrow != st().fovNarrow)
    {
        st().fovNarrow    = narrow;
        vid.recalc_refdef = 1;
    }
}

void apply(hands::State& s, const glm::vec3& aim, const glm::vec3& reach)
{
    // Only flatplay::poseHands calls this, so only in the mode. s.valid is not asked for: the flat pose is made in
    // hands::placeFlat, which runs before hands::update raises that flag for the frame (vr_hands.cpp), and what is read
    // here is the pose flatplay just made and the hotspot and muzzle the view placed last frame -- the same thing
    // flatplay's own pose works on.
    CrossMemo& m     = crossMemo();
    double     mtime = -1.0;
    seat::withLocalSeat(CL_SeatIndex(), [&](const SeatCtx& ctx) { mtime = ctx.client().mtime[0]; });
    if (m.frame != host_framecount || m.mtime != mtime)
    {
        m       = CrossMemo{};
        m.frame = host_framecount;
        m.mtime = mtime;
    }
    m.armed = true;
    const worldtrace::StandStill still; // (the pose moves only the hands)
    oneHanded(st().holding, st().helping);
    st().adsWanted = adsApplies();
    // The pose is made several times a frame in flatscreen play (flatplay::poseHands: at the frame's start, for the
    // move, for the view), so the arrival at a grip, and the press it stands for, is decided once a frame and the same
    // for all of them.
    const bool freshFrame = st().edgeFrame != host_framecount;
    if (freshFrame)
    {
        st().edgeFrame = host_framecount;
        if (st().holding != st().lastHolding || st().helping != st().lastHelping)
        {
            // Another weapon, or a hand that stopped helping: the one that was reaching is off the grip, and the next
            // arrival arms afresh -- the way letting go of the grip button and pressing it again does.
            if (st().lastHelping >= 0)
            {
                twohand::armFlatGrip(st().lastHelping, false);
            }
            st().atGrip = false;
            st().armed  = false;
        }
    }

    // flatplay made these turns of the hands for the crosshair (aimRotAtCrosshair): kept against what the grip below
    // turns of them.
    const glm::vec3 crosshair[2]{s.rot[HAND_OFF], s.rot[HAND_MAIN]};

    // The hotspot as the view placed it last frame. This pose moves it with the weapon for vr_twohand's measures and puts
    // it back at the end: each of the frame's poses carries it from the view's own point, so the carries do not add up.
    const glm::vec3 placedGrip = st().holding >= 0 ? s.grip2H[st().holding] : glm::vec3{0.f};

    // Where the held weapon's grip stands from the hand that holds it, as the view placed the two together last frame
    // (this frame's pose is not on the crosshair yet: the ironsight's move is still to come), in the held hand's frame.
    st().gripReach = st().gripFwd = st().gripRight = st().gripUp = 0.f;
    if (st().holding >= 0 && s.grip2HValid[st().holding])
    {
        glm::vec3 fwd, right, up;
        hands::angleVectors(s.rot[st().holding], fwd, right, up);
        const glm::vec3 d = placedGrip - s.placedFrom[st().holding];
        st().gripReach    = glm::length(d);
        // (A pole weapon's spear grip is ahead along its pole, the way its shot goes: its hand's own forward lies some
        // 90 degrees off the Lance's pole, Shot Pitch 92.5, and the free hand was never carried onto it; flatmelee2.)
        const int heldSlot = flatplay::heldIn(st().holding);
        st().gripFwd = glm::dot(d,
                                twohand::poleWeapon(heldSlot)
                                    ? hands::forward(
                                          weapons::shotAngles(s.rot[st().holding], heldSlot, st().holding == HAND_OFF))
                                    : fwd);
        st().gripRight = glm::dot(d, right);
        st().gripUp    = glm::dot(d, up);
    }

    // The free hand is carried to a grip that stands where a second hand can reach it: ahead of the held hand, along the
    // line vr_twohand asks its dot about. A grip that stands on or behind the hand holding the weapon (the shotgun's, the
    // super shotgun's, the nail gun's: measured 5 units off it, 3 to 5 units to the rear) is not a place a second hand
    // can go, and a cup or a palm grip is held by vr_twohand's own rules. Both keep the support pose flatplay gives them
    // today, with the hands where that pose puts them.
    // A melee weapon's grip ahead but off to its side (the chainsaw's front handle: 9.6 ahead, 6.3 right, 3.5 up of the
    // trigger hand, held as a cup) is taken too (vr_flat_melee_two_hand; his notes 2026-11-08): no sight line, so no
    // stance puts the free hand on it, and it has no aim for the two hands to spoil.
    const bool meleeCup = st().holding >= 0 && flatplay::meleeIn(st().holding) && vr_flat_melee_two_hand.value != 0.f;
    // A melee weapon in the two-handed stance (vr_flat_melee_2h; his notes 2026-11-12): its grip wherever it stands (the
    // axe's up its handle, a sword's below the hand), the free hand put on it by the pose rather than found there by a
    // swing's end; the stance's pose is what makes the hands' line, so no line is asked of it (nor by vr_twohand.cpp).
    const bool meleeStance = st().holding >= 0 && flatplay::melee2HShare(st().holding) > 0.f;
    // A pole weapon held as a spear: its grip is on the pole wherever the pose and a thrust put it (vr_view_weapon.cpp
    // chooseGrip), so no line is asked of it either: thrust out, the grip came near the fist (off the pole by Other
    // Hand Up) and the hand let go for the strike (lanceoffhand, his flat note 2026-11-24).
    const bool fixedBar = barGrip(st().holding);
    // (reloadfix7: through a procedural reload, the answer as it started, flatprocreload::carryHeld: a key's tilt (a launcher's
    // reach) or the magazine out (the super nailgun's) changed it mid-reload and the stance went off or on in a frame, the gun
    // 4.4-5.7 units back or forward; on the return the free hand switched from the look's hold to the pin's grip half way.)
    const int  carryWas    = st().helping >= 0 ? flatprocreload::carryHeld(st().helping) : -1;
    const bool carryToGrip = carryWas >= 0
                                 ? carryWas != 0 && st().holding >= 0 && s.grip2HValid[st().holding]
                                 : st().holding >= 0 && st().helping >= 0 && s.grip2HValid[st().holding] &&
                                       !flatplay::oneHandOnly(st().holding) &&
                                       (!s.grip2HCup[st().holding] || meleeCup) && !s.grip2HPalm[st().holding] &&
                                       (st().gripFwd > vr_2h_angle_threshold.value * st().gripReach || meleeStance ||
                                        fixedBar);
    st().carryToGrip       = carryToGrip;
    st().carryWhy = st().holding < 0 ? 0
                                     : (s.grip2HValid[st().holding] ? 1 : 0) | (s.grip2HCup[st().holding] ? 2 : 0) |
                                           (s.grip2HPalm[st().holding] ? 4 : 0) |
                                           (flatplay::oneHandOnly(st().holding) ? 8 : 0) | (carryWas >= 0 ? 16 : 0);
    // A punch of the free hand takes it off the grip, as fast as it came (gripEase: done before the throw), and it goes back
    // when the punch is over; twohand lets go of the hold for as long (flatplay::punching there).
    // The gun's reload trip takes it off the grip the same way (vr_flatreload.cpp), and it goes back when the gun is back.
    // So do the shove (flatplay::shoving), the quick grenade (vr_flatgrenade.cpp), the hands' swap (vr_flatswap.cpp:
    // until it has happened) and E's force grab with it (vr_flatfgrab.cpp: off the grip smoothly, palm out, back after
    // the pull). The same list as twohand's canGrab. A free hand holding anything (a prop, an item, a torch: his note
    // 2026-11-10) never goes to the grip: the gun is held one-handed (emptyHand: no stance either), as dual wielding.
    // (syshands: the list is flatplay::freeHandBusy, twohand's too.)
    // (flatspear, his flat note 2026-12-04: "If I climb a rope while holding a spear/lance, the off-hand stays on the
    // spear instead of grabbing the rope": nor while it holds a rope, a pole or a rung, climb::holding; twohand lets go
    // of the grip too, helperFree. The pin held at full kept the spear's shaft grip on, the hand drawn off the rope.)
    st().gripWanted = carryToGrip && !flatplay::freeHandBusy(st().holding, st().helping) &&
                      !flatplay::holdsThing(st().helping) && !(st().helping >= 0 && climb::holding(st().helping)) &&
                      flatplay::bladeShare(st().holding) <= 0.f; // (the guard's blade grip takes it: flatplay::bladePin)
    // A grip no pose carries the free hand to (a melee weapon's hs1 up the handle: the axe's, Mjolnir's, the super axe's;
    // carryToGrip false) that vr_twohand holds anyway, taken at a swing's end: held, the pose is pinned on it as a gun's
    // free hand is (before 2026-11-10 it was left hanging, the hand not drawn on the handle). When it lets go -- E's force
    // grab, the shove, the quick grenade, the swap, a punch -- the hand eases off the grip the way a gun's free hand does
    // (his note 2026-11-10: "It should animate like when holding a gun with two hands"): gripT, all the way on while held
    // (frame), falls at gripEase from the let-go, and pinToGrip holds the pose that share of the way on the grip, so the
    // force grab's palm turn (vr_flat_fg_detach_time), the shove's, the grenade's and the swap's poses start from the grip.
    const bool heldOffPose = st().holding >= 0 && st().helping >= 0 && !carryToGrip && s.grip2HValid[st().holding] &&
                             !flatplay::oneHandOnly(st().holding) && flatplay::meleeIn(st().holding) &&
                             twohand::helping(st().helping) && emptyHand(st().helping) &&
                             !twohand::bladeGrip(st().holding) && flatplay::bladeShare(st().holding) <= 0.f;
    if (freshFrame)
    {
        const bool same  = st().holding == st().lastHolding && st().helping == st().lastHelping;
        st().keptGrip    = heldOffPose || (st().keptGrip && same && st().holding >= 0 && st().helping >= 0 &&
                                           st().gripT > 0.f && s.grip2HValid[st().holding] && emptyHand(st().helping));
        st().heldOffPose = heldOffPose;
    }
    QVR_TRACY_CALL("flatsight: pin to grip", pinToGrip(s, reach, carryToGrip || st().keptGrip));
    QVR_TRACY_CALL("flatsight: centre on sight", centreOnSight(s, aim));
    QVR_TRACY_CALL("flatsight: push back", pushBack(s, aim));
    QVR_TRACY_CALL("flatsight: free off wall", freeOffWall(s));
    // The guard's blade grip (vr_flat_parry_blade): the free hand onto a sword's blade near its tip, over the grip's
    // pin, before vr_twohand takes the half-sword hold there (it lets go as the guard ends).
    QVR_TRACY_CALL("flatsight: blade pin", flatplay::bladePin(s));

    // The grip's press, and only its press: true on the frame the empty hand arrives on the hotspot, false the frame it
    // leaves it or the weapon changes. applyHotspots' goodDistance, goodDot, the stickiness and the weapon's own
    // Two-Handed setting decide the hold from here on, exactly as they do for a controller's grip button.
    const bool inside = gripArrival(s, st().gripOff, st().gripDot, carryToGrip && meleeCup, carryToGrip && (meleeStance || fixedBar));
    st().handGap = st().muzzleGap = 0.f;
    if (st().holding >= 0 && st().helping >= 0)
    {
        st().handGap   = glm::distance(s.pos[st().helping], s.pos[st().holding]);
        st().muzzleGap = s.muzzleValid[st().holding] ? glm::distance(s.pos[st().holding], s.muzzle[st().holding]) : 0.f;
    }
    if (freshFrame)
    {
        // Once per arrival, and again on each frame the pose still holds the hand on a grip nothing has taken: a
        // flatscreen hand is not lifted off a grip it was placed on, so a press missed on the frame the weapon changed
        // would never come again. It stops the frame vr_twohand takes the hold.
        st().armed       = st().helping >= 0 && inside && (!st().atGrip || !twohand::helping(st().helping));
        st().atGrip      = inside;
        st().lastHolding = st().holding;
        st().lastHelping = st().helping;
    }
    if (st().helping >= 0)
    {
        twohand::armFlatGrip(st().helping, st().armed);
    }

    // The two-handed machinery over the pose -- the same vr_twohand.cpp apply a headset run runs, so the hold is real
    // for the game code (its helping flag, its transition, the aiming bits, the weight and recoil that follow them),
    // not a look.
    QVR_TRACY_CALL("flatsight: twohand apply", twohand::apply(s));

    if (st().holding >= 0)
    {
        s.grip2H[st().holding] = placedGrip;
    }

    // On the flat screen the crosshair is the aim, whatever the grip made of the held hand's turn (in a headset that
    // turn is the aim, and is kept): put the pose's angles back, and the shots keep going along the crosshair.
    for (int h = 0; h < HAND_COUNT; h++)
    {
        s.rot[h] = crosshair[h];
    }

    // The muzzle may have moved through the frame's other poses' turns: this is the pose's, handed on to the shot.
    QVR_TRACY_CALL("flatsight: aim at point", aimAtPoint(s, aim));
    drillAimLast(s, aim); // (drillflat: the drill's bit's line on the crosshair's point)
    QVR_TRACY_SCOPE(zoneKeep, "flatsight: shot point, keep muzzle");
    const glm::vec3 shotPoint = crosshairPoint(s, aim);
    for (int h = 0; h < HAND_COUNT; h++)
    {
        keepMuzzle(s, h, aim, shotPoint);
    }

    // Last, on the gun as this pose leaves it: the stance, and the free hand on the gun's hotspot, measure and move nothing above.
    QVR_TRACY_CALL("flatsight: stance and look", stanceAndLook(s, aim, reach, carryToGrip, freshFrame));
    crossMemo().armed = false;
}

void notePlaced(const hands::State& s)
{
    if (!flatplay::active())
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        // revspinflat: the revolver spinning round the trigger finger (vr_revspin.cpp) is drawn turned in the hand, its
        // muzzle and grip circling it: not where the hand holds the gun (the aim's muzzle, the stance's
        // pistol-or-long-gun length, the free hand's grip). Kept as last measured on the gun at rest (the same in the
        // hand's frame) until it is home.
        if (revspin::spinning(h))
        {
            continue;
        }
        st().muzzleKnown[h] = s.muzzleValid[h];
        if (s.muzzleValid[h])
        {
            glm::vec3 fwd, right, up;
            hands::angleVectors(s.visualRot[h], fwd, right, up);
            const glm::vec3 d   = s.muzzle[h] - s.pos[h];
            st().muzzleLocal[h] = {glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)};
        }
        st().gripKnown[h] = s.grip2HValid[h];
        if (s.grip2HValid[h])
        {
            glm::vec3 fwd, right, up;
            hands::angleVectors(s.visualRot[h], fwd, right, up);
            const glm::vec3 d = s.grip2H[h] - s.pos[h];
            st().gripLocal[h] = {glm::dot(d, fwd), glm::dot(d, right), glm::dot(d, up)};
            st().gripSlide[h] = flatplay::thrustOffSlide(h);
        }
    }
}

bool muzzleInHand(int h, glm::vec3& out)
{
    if (h < 0 || h >= HAND_COUNT || !st().muzzleKnown[h] || glm::length(st().muzzleLocal[h]) < 1.f)
    {
        return false;
    }
    out = st().muzzleLocal[h];
    return true;
}

glm::vec3 gripPull(const hands::State& s, int h, float slide)
{
    if (h < 0 || h >= HAND_COUNT || !st().pinned || st().holding != h || st().helping < 0 || !st().gripKnown[h])
    {
        return glm::vec3{0.f};
    }
    glm::vec3 local = st().gripLocal[h];
    // (A pole's grip slides along the pole with the thrust, vr_view_weapon.cpp chooseGrip: along the line to its tip.)
    if (glm::vec3 tip{0.f};
        twohand::poleWeapon(flatplay::heldIn(h)) && muzzleInHand(h, tip) && glm::distance(tip, local) > 1.f)
    {
        local += glm::normalize(tip - local) * (st().gripSlide[h] - slide);
    }
    glm::vec3 fwd, right, up;
    hands::angleVectors(s.rot[h], fwd, right, up);
    return reachPull(s,
                     st().helping,
                     s.pos[h] + fwd * local.x + right * local.y + up * local.z,
                     st().pinShare * (1.f - flatplay::bayonetDrive2H(h)));
}

void noteDrawn(const hands::State& s)
{
    if (!flatplay::active())
    {
        return;
    }
    for (int h = 0; h < HAND_COUNT; h++)
    {
        // (The revolver spinning: its sights, stock and hotspot kept as measured at rest, as notePlaced's.)
        if (revspin::spinning(h))
        {
            continue;
        }
        // (The muzzle and the angles as drawn, the looks and the wall's turn in them: the view takes them off after this.)
        st().drawnMuzzle[h] = s.muzzle[h];
        st().drawnRot[h]    = s.visualRot[h];
        glm::vec3 at{0.f};
        const int spot = view::twoHandSpot(s, h, at);
        // The hotspot in the gun's own frame, as last measured on the gun no wall turns (the stance's keep, flatplay's
        // keepSpot, holds it in the free arm's reach): measured on the drawn gun a wall turns, it stood 0.03 units
        // elsewhere for each few degrees of the tilt's ease, the keep moved the hand by that, the level gun went in and
        // out of the wall by it, and the tilt went on and off every three frames (flatsweep's long gun standing at the
        // wall looking 25 down swung 0.95 units a frame for good). Kept for the same hotspot of the same model.
        const bool      wallTurned = st().tiltOn[h] > 0.f || za::abs(st().flatYaw[h]) > 0.05f;
        const qmodel_t* model      = weapons::heldModel(h);
        if (!wallTurned || spot != st().spot[h] || model != st().spotModel[h])
        {
            st().spotLocal[h] = glm::transpose(axesOf(s.visualRot[h])) * (at - s.pos[h]);
            st().spotModel[h] = model;
        }
        st().spot[h] = spot;
        view::WeaponFrame wf;
        st().sightModel[h]     = nullptr;
        st().stockModel[h]     = nullptr;
        st().drillAxisKnown[h] = false;
        if (!view::weaponFrame(s, h, wf) || !wf.model)
        {
            continue;
        }
        // (drillflat) A drill's bit's way in its hand's frame (drillAim): the drawn model's own +x.
        if (drill::toolHeld(h))
        {
            glm::vec3 fwd, right, up;
            hands::angleVectors(s.visualRot[h], fwd, right, up);
            const glm::vec3 x      = glm::normalize(glm::vec3{wf.modelToWorld * glm::vec4{1.f, 0.f, 0.f, 0.f}});
            st().drillAxis[h]      = {glm::dot(x, fwd), glm::dot(x, right), glm::dot(x, up)};
            st().drillAxisKnown[h] = true;
        }
        {
            const float     cy = 0.5f * (wf.model->mins[1] + wf.model->maxs[1]),
                            cz = 0.5f * (wf.model->mins[2] + wf.model->maxs[2]);
            const glm::vec3 rear{wf.modelToWorld * glm::vec4{wf.model->mins[0], cy, cz, 1.f}};
            // (Without the drawn tilt at a wall: the pose's own gun, which the way back measures from.)
            const glm::mat3 viewAxes = axesOf(geom::vec(cl.viewangles));
            const glm::mat3 untilt   = glm::transpose(wallTurn(h, viewAxes));
            st().stock[h]            = glm::transpose(viewAxes) * (untilt * (rear - s.pos[h]));
            st().stockModel[h]       = wf.model;
        }
        // A gun no list knows the sights of (the AD Widowmaker's, the Plasma Gun's, the soldiers' rifles' models made
        // as they load): a line learnt along its top, from the holding hand to the muzzle (sightalign::learnLine), so
        // it aims at a point, takes the stance and the free hand on its hotspot, and has an ironsight.
        if (s.muzzleValid[h] && flatplay::heldIn(h) >= 0 && !flatplay::meleeIn(h) &&
            cl.stats[h == HAND_MAIN ? protocol::STAT_QVR_WEAPON : protocol::STAT_QVR_WEAPON2] != WID_TOOLGUN)
        {
            const glm::mat4 toModel = glm::inverse(wf.modelToWorld);
            const float     handX   = glm::vec3{toModel * glm::vec4{s.pos[h], 1.f}}.x;
            const float     muzzleX = glm::vec3{toModel * glm::vec4{s.muzzle[h], 1.f}}.x;
            (void)sightalign::learnLine(wf.model, handX, muzzleX);
        }
        const sightalign::SightLine line = sightalign::sightLine(wf.model);
        if (!line.valid)
        {
            continue;
        }
        const glm::mat3 toHand = glm::transpose(axesOf(s.visualRot[h]));
        st().sightRear[h]      = toHand * (glm::vec3{wf.modelToWorld * glm::vec4{line.rear, 1.f}} - s.pos[h]);
        st().sightFront[h]     = toHand * (glm::vec3{wf.modelToWorld * glm::vec4{line.front, 1.f}} - s.pos[h]);
        st().sightModel[h]     = wf.model;
    }
    // The free hand as it was last drawn, against the gun: the status's measure.
    glm::vec3 drawnPos, drawnRot;
    st().drawnKnown = st().holding >= 0 && st().helping >= 0 && view::drawnHandPose(st().helping, drawnPos, drawnRot);
    if (st().drawnKnown)
    {
        const glm::mat3 toHand = glm::transpose(axesOf(s.visualRot[st().holding]));
        const glm::mat3 turn   = toHand * axesOf(drawnRot);
        st().drawnLocal        = toHand * (drawnPos - s.pos[st().holding]);
        st().drawnTurn         = hands::anglesFromVectors(turn[0], turn[2]);
        // Where the whole look draws it against the hotspot: the hotspot's own hand offsets (Weapon Offsets' hsN_v*, its style; a
        // pistol's cup has the hand 4.9 off the point), learned while it is fully on. The sweep measures from there.
        const qmodel_t* m = weapons::heldModel(st().holding);
        if (st().spot[st().holding] >= 0 && lookShare(st().helping) >= 0.999f && lookSlide(st().helping) <= 0.f)
        {
            st().spotHandOff   = st().drawnLocal - st().spotLocal[st().holding];
            st().spotHandModel = m;
        }
    }
}

float drawnSight(int h, glm::vec3& hand, glm::mat3& turn)
{
    if (!flatplay::active() || h != st().holding || st().adsT <= 0.f || !sightPosed(h))
    {
        return 0.f;
    }
    const Sighted at = sighted(h, st().relief);
    turn             = at.turn;
    hand             = at.hand + st().backWay[h] * st().back[h];
    return za::clamp(st().adsT, 0.f, 1.f);
}

float crosshairFade()
{
    // (Sighted with the third-person camera kept out, vr_flat_tp_aim 1: no sight picture is seen from behind, so it stays.)
    return flatplay::active() && !(flattp::on() && vr_flat_tp_aim.value != 0.f) ? 1.f - geom::smooth01(posedT()) : 1.f;
}

void keepRecoil(glm::vec3& pos, glm::vec3& angles)
{
    if (!flatplay::active())
    {
        return;
    }
    const float  share = glm::mix(1.f, za::clamp(vr_flat_ads_recoil.value, 0.f, 1.f), geom::smooth01(posedT()));
    RecoilProbe& p     = recoilProbe;
    p.rawPos           = glm::max(p.rawPos, glm::length(pos));
    p.rawAngles        = glm::max(p.rawAngles, glm::length(angles));
    pos *= share;
    angles *= share;
    p.drawnPos    = glm::max(p.drawnPos, glm::length(pos));
    p.drawnAngles = glm::max(p.drawnAngles, glm::length(angles));
    p.share       = share;
}

glm::vec3 rayDir(const glm::vec3& aim)
{
    return axesOf(aim) * sightDir();
}

glm::vec2 screenPlace()
{
    return screenShift();
}

float wallTilt(int h, glm::vec3* pivot)
{
    const bool on = flatplay::active() && h >= 0 && h < HAND_COUNT;
    if (pivot)
    {
        *pivot = on ? st().tiltPivot[h] : glm::vec3{0.f};
    }
    return on ? st().tiltAngle[h] : 0.f;
}

glm::mat3 wallTurn(int h, const glm::mat3& axes)
{
    if (!flatplay::active() || h < 0 || h >= HAND_COUNT || st().tiltAngle[h] == 0.f)
    {
        return glm::mat3{1.f};
    }
    return drawnTurn(h, axes);
}

float wallShot(int h)
{
    return wallShotShare(h);
}

bool drawnGun(int h, glm::vec3& muzzle, glm::vec3& rot)
{
    if (!flatplay::active() || h < 0 || h >= HAND_COUNT || !st().muzzleKnown[h])
    {
        return false;
    }
    muzzle = st().drawnMuzzle[h];
    rot    = st().drawnRot[h];
    return true;
}

glm::vec3 wallShotAngles(int h, const glm::vec3& angles)
{
    if (wallShotShare(h) <= 0.f)
    {
        return angles;
    }
    glm::vec3       shift;
    const glm::mat3 r = wallShotTurn(h, shift) * axesOf(angles);
    return hands::anglesFromVectors(r[0], r[2]);
}

bool wallBlocksFire(int h)
{
    // (The tilt up only: laid along a wall, turned level, it fires.)
    return flatplay::active() && h >= 0 && h < HAND_COUNT && st().upAngle[h] > tiltBlocksFire && !drill::toolHeld(h);
}

bool floorFlush(int h, float* left)
{
    if (h < 0 || h >= HAND_COUNT || !flatplay::active())
    {
        return false;
    }
    if (left)
    {
        *left = st().tiltLeft[h];
    }
    return st().floorMet[h];
}

float wallDepth(int h, float* floorDepth, glm::vec3* floorAt)
{
    if (h < 0 || h >= HAND_COUNT || !flatplay::active())
    {
        return 0.f;
    }
    if (floorDepth)
    {
        *floorDepth = st().floorDepth[h];
    }
    if (floorAt)
    {
        *floorAt = st().floorAt[h];
    }
    return st().tiltDepth[h];
}

float drawnShare(int h)
{
    return flatplay::active() && h == st().holding && sightPosed(h) ? za::clamp(st().adsT, 0.f, 1.f) : 0.f;
}

float lookShare(int h)
{
    if (!flatplay::active())
    {
        return 0.f;
    }
    // (reloadstudio6: a procedural reload's first key takes the look off in step with it, the lock alike.)
    if (const float leave = h >= 0 ? flatprocreload::lookLeave(h) : -1.f; leave >= 0.f)
    {
        return geom::smooth01(leave);
    }
    return h == st().lookHand ? geom::smooth01(st().lookT) : 0.f;
}

bool lookTakes(int h)
{
    // (Not lookWanted itself: a frame late, still off from the trip's reach as the return starts.)
    return flatplay::active() && h >= 0 && h == st().helping && st().stanceGun && !st().lookFar && !st().carryToGrip;
}

float lookRaw(int h)
{
    return flatplay::active() && h >= 0 && h == st().lookHand ? za::clamp(st().lookT, 0.f, 1.f) : 0.f;
}

float stanceRaw()
{
    return flatplay::active() ? za::clamp(st().stanceT, 0.f, 1.f) : 0.f;
}

float lookWould(int h)
{
    return lookTakes(h) ? za::clamp(st().lookTarget, 0.f, 1.f) : 0.f;
}

bool pinTakes(int h)
{
    return flatplay::active() && h >= 0 && h == st().helping && st().carryToGrip;
}

bool pinPoint(int h, glm::vec3& out)
{
    if (!flatplay::active() || h < 0 || h != st().helping || !st().pinPointOk)
    {
        return false;
    }
    out = st().pinPoint;
    return true;
}

float pinShare(int h)
{
    return flatplay::active() && st().pinned && h == st().helping ? za::clamp(st().pinShare, 0.f, 1.f) : 0.f;
}

bool regrip(int h, bool& wanted, float& share, float& target)
{
    wanted = false;
    share  = 0.f;
    target = 1.f;
    if (!flatplay::active() || h < 0 || h != st().helping || !emptyHand(h) || flatplay::holdsThing(h) || climb::holding(h))
    {
        return false;
    }
    // A grip the pose carries the hand to (the pin: gripT), else the stance's look on the gun's hotspot (lookT, as far
    // as the stance wants it: lookTarget).
    if (st().carryToGrip)
    {
        wanted = st().gripWanted;
        share  = st().gripT;
        return true;
    }
    if (lookTakes(h))
    {
        wanted = st().lookWanted;
        share  = st().lookHand == h ? st().lookT : 0.f;
        target = za::clamp(st().lookTarget, 0.f, 1.f);
        return target > 0.f;
    }
    return false;
}

float lookSlide(int h)
{
    return flatplay::active() && h == st().lookHand ? st().lookSlide : 0.f;
}

float elbowPole(int h, glm::vec3& way)
{
    if (!flatplay::active() || !flatplay::onBody())
    {
        return 0.f;
    }
    // The gun's own hand, its gun pushed back by a wall into the turned chest: its elbow out at its side and a little
    // down, so the forearm comes across in front of the chest, not into it (vr_flat_wall_elbow).
    // (Eased once a frame: wallElbow; it eases out after the hand stops being the gun's, and after it becomes the look's
    // (ladderelbow: that cut it 0.91 -> 0 in a frame, vrtesthall's ladder: the off hand's elbow 5.2 units).)
    // The look hand looking up: its elbow down under the gun (the view's down: the gun is on the sight line) and out at the
    // arm's own side (the off hand: the left); as it stands, or as it lets go once the look is another hand's (upElbow).
    // Both at once (one easing out as the other comes): their ways weighed by their shares.
    if (h < 0 || h >= HAND_COUNT)
    {
        return 0.f;
    }
    const float wall = st().wallElbow[h];
    const float look = za::max(upElbowWant(h), st().upElbow[h]);
    if (wall <= 0.f && look <= 0.f)
    {
        return 0.f;
    }
    const glm::vec3 side    = st().lookView[1] * (h == HAND_OFF ? -1.f : 1.f);
    const float     out     = za::clamp(vr_flat_up_elbow_out.value, 0.f, 2.f);
    const glm::vec3 wallWay = glm::normalize(side - st().lookView[2] * wallElbowDown);
    const glm::vec3 lookWay = glm::normalize(-st().lookView[2] + side * out);
    way = look <= 0.f ? wallWay : wall <= 0.f ? lookWay : glm::normalize(wallWay * wall + lookWay * look);
    return za::max(wall, look);
}

float stanceYaw()
{
    const float turn = za::clamp(st().stancePistol ? vr_flat_pistol_turn.value : vr_flat_stance_turn.value, 0.f, 45.f);
    const float sighted = za::clamp(vr_flat_ads_turn.value, 0.f, 30.f) * geom::smooth01(posedT());
    return st().stanceSign * (turn + sighted) * geom::smooth01(st().stanceT) + st().drillTurn;
}

bool stancePistol()
{
    return st().stancePistol;
}

float stanceLean()
{
    if (!flatplay::active() || !st().stanceGun)
    {
        return 0.f;
    }
    return za::clamp(vr_flat_ads_lean.value, 0.f, 30.f) * geom::smooth01(posedT()) * geom::smooth01(st().stanceT);
}

float stanceSpot(int h, glm::vec3& local)
{
    if (h != st().stanceHand || !st().stanceGun || st().spot[h] < 0)
    {
        return 0.f;
    }
    local = st().spotLocal[h];
    return stanceShare(h);
}

bool stockOff(int h, glm::vec3& local)
{
    if (h < 0 || h >= HAND_COUNT || !st().stockModel[h] || st().stockModel[h] != weapons::heldModel(h))
    {
        return false;
    }
    local = st().stock[h];
    return true;
}

// reloadstudio6: the stance let go on a procedural reload's Eject key (its magazine's grip gone): eased out with the
// key (stanceT, flatprocreload::stanceLeave), not dropped at once for the hand's own ease to carry (the super nailgun's
// gun hand 2.5 units off the studio's midway through the key).
[[nodiscard]] bool stanceLeaving()
{
    return !st().stanceWanted && flatprocreload::stanceLeave() >= 0.f;
}

float stanceShare(int h)
{
    return h == st().stanceHand && (st().stanceGun || stanceLeaving()) ? geom::smooth01(st().stanceT) : 0.f;
}

float stanceLift(int h)
{
    return flatplay::active() && h == st().stanceHand && (st().stanceWanted || stanceLeaving())
               ? geom::smooth01(st().stanceT)
               : 0.f;
}

bool barGrip(int h)
{
    return flatplay::active() && h >= 0 && h < HAND_COUNT &&
           (twohand::poleWeapon(flatplay::heldIn(h)) || drill::toolHeld(h));
}

float wallLetGo(int h)
{
    // (Tried staying on, turned up with the gun, 2026-11-07: twohand's hold then took the gun and its hand back into the
    // wall, rifle head-on 4 and 5 cm, the free hand's gun 18: it lets go.)
    // (Along a wall it keeps hold: the wall state's share is off the slide's, vr_flat_wall_slide.)
    // (A pole weapon held as a spear keeps hold too (polewall, lanceoffhand's open end): its other hand is pinned on the
    // pole as drawn, the wall's tilt in it (vr_view.cpp moves it with the holding hand's drawn offsets, setupHand puts it on
    // this frame's grip), so it rides up with the pole; let go, it was left some 10 units off the tilted pole.)
    // The drill's helper stays on its bar through the idle-to-boring transition.
    if (barGrip(h))
    {
        return 0.f;
    }
    return flatplay::active() && h >= 0 && h < HAND_COUNT ? geom::smooth01(st().wallOn[h]) * (1.f - st().slide[h]) : 0.f;
}

bool adsHelper(int h)
{
    return h == st().helping && st().gripWanted;
}

bool adsWanted()
{
    return st().ads;
}

float adsShare()
{
    // How far this frame's travel has gone, whatever the toggle says about the next one: what the weapon's shift onto
    // the crosshair, the field of view's narrowing and flatplay's easing of vr_flat_gun_near into vr_flat_ads_near are
    // all spent over. 0 outside flatscreen play (frame() puts the travel back to nothing there).
    return za::clamp(st().adsT, 0.f, 1.f);
}

float poseShare()
{
    return flatplay::active() ? posedT() : 0.f;
}

bool zoomAim()
{
    return flatplay::active() && st().holding >= 0 && zoomOnly(st().holding);
}

float zoomVisor(float& shimmer)
{
    shimmer              = 0.f;
    const float strength = za::clamp(vr_flat_zoom_visor.value, 0.f, 1.f);
    if (strength <= 0.f || !zoomAim() || st().adsT <= 0.f)
    {
        return 0.f;
    }
    const float since = static_cast<float>(vr_gametime - st().zoomEngageAt);
    shimmer           = since >= 0.f && since < visorShimmerSeconds ? 1.f - since / visorShimmerSeconds : 0.f;
    return strength * geom::smooth01(za::clamp(st().adsT, 0.f, 1.f));
}

float fov(float basefov)
{
    // The eased share, not the toggle (fovNarrowNow): the view closes and opens with the weapon. A base field of view
    // is never taken under 20 degrees, where the engine's own view stops making sense.
    st().baseFov        = basefov;
    const float narrow  = fovNarrowNow();
    float       sighted = narrow > 0.f ? za::max(minFov, basefov - narrow) : basefov;
    sighted *= flattp::fovScale(); // (the third-person camera's own, vr_flat_tp_fov; 1 when it is not out)
    // Then the speed FOV's widening (vr_flat_speed_fov), which the ironsight wins over: it goes as the travel comes.
    return flatplay::active() ? flatspeedfov::widen(sighted, adsShare()) : sighted;
}

float adsFovAt(float base)
{
    return za::min(base, adsFovFor(base));
}

float hipFov()
{
    return st().baseFov;
}

void statusLine()
{
    Con_Printf(
        "  ironsight: %s (vr_flat_aim, or the right mouse button with one weapon held, vr_flat_aim_mode %g; vr_flat_aim_fov %g off the field of view, "
        "taken over %g s of travel (vr_flat_aim_time); %d toggles this session; solved from the weapon's sight line: "
        "the rear sight vr_flat_ads_relief %g from the eye, the picture at vr_flat_ads_screen_x %g _y %g percent)%s\n",
        st().ads ? "asked for" : "off",
        vr_flat_aim_mode.value,
        vr_flat_aim_fov.value,
        vr_flat_aim_time.value,
        st().toggles,
        vr_flat_ads_relief.value,
        vr_flat_ads_screen_x.value,
        vr_flat_ads_screen_y.value,
        st().ads && st().holding >= 0 && !sightalign::alignable(st().holding) ? ", no sights on the weapon held" : "");
    if (st().holding >= 0)
    {
        Con_Printf("  two hands: %s hand holds, the %s hand %s (%s holding: helpKind %d, transition %.2f)\n",
                   st().holding == HAND_MAIN ? "main" : "off",
                   st().helping == HAND_MAIN ? "main" : "off",
                   st().pinned ? "on its grip hotspot" : "where the mode's pose puts it (no grip there a second hand can take)",
                   twohand::helping(st().helping) ? "held" : "not held",
                   twohand::helpKind(st().helping),
                   twohand::transition(st().holding));
        // Why the free hand is carried onto the grip or not (carryToGrip in apply): its hotspot, read as a cup or a palm
        // grip (vr_view_weapon.cpp chooseGrip), a one-handed weapon, a reload's held answer, and where it stands ahead.
        Con_Printf("  grip case: carried %d, hotspot %d cup %d palm %d one-handed %d reload's %d, ahead %.2f of %.2f (needs dot %.2f)\n",
                   st().carryToGrip ? 1 : 0,
                   st().carryWhy & 1,
                   (st().carryWhy >> 1) & 1,
                   (st().carryWhy >> 2) & 1,
                   (st().carryWhy >> 3) & 1,
                   (st().carryWhy >> 4) & 1,
                   st().gripFwd,
                   st().gripReach,
                   vr_2h_angle_threshold.value);
        if (flatplay::meleeIn(st().holding))
        {
            // The melee weapon's two-handed grip: the hotspot the free hand takes (chooseGrip: the one lowest on the
            // handle), and whether it holds it there or on the blade (never, flatscreen).
            int       type = 0;
            const int spot = view::chosenGripSpot(st().holding, type);
            Con_Printf("  melee grip: hs%d (type %d), the free hand %s\n",
                       spot + 1,
                       type,
                       !twohand::helping(st().helping)    ? "not on it"
                       : twohand::bladeGrip(st().holding) ? "on the blade"
                                                          : "on that grip");
        }
        if (st().pinned)
        {
            // The measures vr_twohand takes the hold on, read at the frame's pose: the free hand off the hotspot (less
            // its bias, against the take distance an untaken grip asks for), the hands' line against the held hand's
            // forward (against its dot), and the two distances of its muzzle test.
            Con_Printf(
                "  grip: %.2f units off the hotspot (take %.2f), dot %.2f (needs %.2f), hands %.1f apart, "
                "muzzle %.1f off the held hand\n",
                st().gripOff,
                twohand::gripTakeUnits,
                st().gripDot,
                vr_2h_angle_threshold.value,
                st().handGap,
                st().muzzleGap);
        }
        if (st().spot[st().holding] >= 0)
        {
            // The stance, and the free hand on the weapon's own hotspot (stanceAndLook: no grip).
            const glm::vec3& l = st().spotLocal[st().holding];
            const glm::vec3  d = st().drawnKnown ? st().drawnLocal - l : glm::vec3{0.f};
            Con_Printf("  stance: %s, torso %.1f deg, free hand %s, share %.2f (gun %d far %d fast %d grip wanted %d, %.2f)\n",
                       st().stanceWanted ? "on" : "off",
                       stanceYaw(),
                       st().lookWanted                  ? "going on it"
                       : twohand::helping(st().helping) ? "holding its grip"
                                                        : "hanging",
                       lookShare(st().helping),
                       st().stanceGun ? 1 : 0,
                       st().lookFar ? 1 : 0,
                       st().lookFast ? 1 : 0,
                       st().gripWanted ? 1 : 0,
                       st().gripT);
            Con_Printf("  stance arm: hipfire %.2f sight %.2f of %.1f, keeps %.2f%s\n",
                       st().armHip,
                       st().armSight,
                       flatplay::armReach(),
                       gripKeep,
                       st().lookFar ? ", out of reach" : "");
            Con_Printf("  stance spot: hs%d fwd %.2f right %.2f up %.2f relief %.1f cup %d\n",
                       st().spot[st().holding] + 1,
                       l.x,
                       l.y,
                       l.z,
                       st().relief,
                       hands::current().grip2HCup[st().holding] ? 1 : 0);
            Con_Printf("  stance hand: off %.2f fwd %.2f right %.2f up %.2f turned %.1f %.1f %.1f\n",
                       glm::length(d),
                       st().drawnLocal.x,
                       st().drawnLocal.y,
                       st().drawnLocal.z,
                       st().drawnTurn.x,
                       st().drawnTurn.y,
                       st().drawnTurn.z);
        }
        else
        {
            Con_Printf("  stance: no two-handed hotspot on this gun\n");
        }
        if (st().gripReach > 0.f)
        {
            // Where the held weapon's grip stands from the hand holding it, printed whatever the mode makes of it: the
            // measure the choice above rests on (a grip to the rear of that hand is not a place a second hand can go).
            Con_Printf("  hotspot: %.1f units from the held hand (fwd %.1f, right %.1f, up %.1f of it)\n",
                       st().gripReach,
                       st().gripFwd,
                       st().gripRight,
                       st().gripUp);
        }
    }
    else
    {
        Con_Printf("  two hands: nothing held in one hand alone (both full, or both free)\n");
    }
}

bool shotOff(const hands::State& s, int h, float& degrees, float& apart)
{
    if (!aimsAtPoint(s, h))
    {
        return false;
    }
    // (As print's flataim line below: the shot's way against what the crosshair is on, and where its line stops.)
    glm::vec3       org, dir;
    const glm::vec3 viewAim = geom::vec(cl.viewangles);
    flatplay::crosshairRay(s, viewAim, org, dir);
    const glm::vec3 point = crosshairPoint(s, viewAim);
    const glm::vec3 m     = muzzleNow(s, h);
    const glm::vec3 shot  = hands::forward(weapons::shotAngles(s.rot[h], flatplay::heldIn(h), h == HAND_OFF));
    const glm::vec3 from  = shotFrom(org, dir, point, m, st().aimBlocked[h]);
    const glm::vec3 stop  = lineStop(from - shot * glm::distance(m, s.pos[h]), from + shot * aimFar);
    degrees               = degreesApart(shot, aimWay(dir, point, from, st().aimBlocked[h]));
    apart                 = glm::distance(stop, point);
    return true;
}

void print(const hands::State& s)
{
    // Measured afresh here, on the pose the move is about to send: where the muzzle the shots go from stands off the
    // crosshair's ray, and what that is as an angle. st().offBefore is the same measurement before the ironsight moved
    // the hand to it; flatplay::printMove's own line above says which way the shot is going.
    const int       h = st().holding >= 0 ? st().holding : HAND_MAIN;
    glm::vec3       org, dir;
    const glm::vec3 viewAim = geom::vec(cl.viewangles);
    flatplay::crosshairRay(s, viewAim, org, dir);
    float units   = 0.f;
    float degrees = 0.f;
    offTheRay(org, dir, muzzleNow(s, h), units, degrees);

    // Each gun's aim, the shot's way: what the crosshair is on, and what the line the shot leaves on stops at (from
    // behind the muzzle, as QC's VR_ShotBackPoint: what the muzzle stands in is hit too).
    const glm::vec3 point = crosshairPoint(s, viewAim);
    for (int g = 0; g < HAND_COUNT; g++)
    {
        if (!aimsAtPoint(s, g))
        {
            continue;
        }
        const glm::vec3 m       = muzzleNow(s, g);
        const glm::vec3 shot    = hands::forward(weapons::shotAngles(s.rot[g], flatplay::heldIn(g), g == HAND_OFF));
        const glm::vec3 from    = shotFrom(org, dir, point, m, st().aimBlocked[g]);
        const glm::vec3 stop    = lineStop(from - shot * glm::distance(m, s.pos[g]), from + shot * aimFar);
        const glm::vec3 toPoint = aimWay(dir, point, from, st().aimBlocked[g]);
        Con_Printf("flataim: %s off its point %.4f deg away %.1f apart %.2f at %.2f %.2f %.2f\n",
                   g == HAND_MAIN ? "main" : "off",
                   degreesApart(shot, toPoint),
                   glm::distance(org, point),
                   glm::distance(stop, point),
                   point.x,
                   point.y,
                   point.z);
    }

    if (st().holding < 0)
    {
        Con_Printf(
            "flatsight: t %.4f ads %s fov %.2f x %.2f hand main muzzle off the crosshair %.2f units (%.2f deg): "
            "nothing held one-handed\n",
            vr_gametime,
            st().ads ? "asked for" : "off",
            r_refdef.fov_x,
            r_refdef.fov_y,
            units,
            degrees);
        return;
    }
    // (The wall's turn as drawn, in the view's frame: the turned muzzle's way up and to the right, its top's lean right
    // about the muzzle's own way: towards the right that stays level with the view.)
    const glm::mat3 viewAxes   = axesOf(viewAim);
    const glm::mat3 turn       = wallTurn(st().holding, viewAxes);
    const glm::vec3 turnedFwd  = turn * viewAxes[0];
    const float     turnUp     = glm::dot(turnedFwd, viewAxes[2]);
    const float     turnSide   = glm::dot(turnedFwd, viewAxes[1]);
    const glm::vec3 levelRight = glm::cross(turnedFwd, viewAxes[2]);
    const float     levelLen   = glm::length(levelRight);
    const float     turnCant   = levelLen > 1e-3f ? glm::dot(turn * viewAxes[2], levelRight / levelLen) : 0.f;
    Con_Printf(
        "flatsight: t %.4f ads %s t %.2f fov %.2f x %.2f hand %s grip %s held %d helpKind %d transition %.2f "
        "muzzle off the crosshair %.2f -> %.2f units (%.2f deg) hand moved %.2f fov take %g relief %.2f back %.2f asked %.2f "
        "tilt %.1f need %.1f depth %.2f left %.2f\nflatwallturn: t %.4f on %.3f angle %.1f up %.3f side %.3f cant %.3f block %d "
        "room %.2f raise %.2f eyecap %d wall %.3f probes %d floor %d\n",
        vr_gametime,
        adsApplies() ? (zoomOnly(st().holding) ? "zoom" : "on")
        : !st().ads  ? "off"
        : st().holding >= 0 && sightalign::alignable(st().holding)
            ? "waits" // (asked, tilted up at a wall: vr_flat_wall_block_ads)
            : "no sights",
        st().adsT,
        r_refdef.fov_x,
        r_refdef.fov_y,
        st().holding == HAND_MAIN ? "main" : "off",
        st().pinned ? "hotspot" : "none",
        twohand::helping(st().helping) ? 1 : 0,
        twohand::helpKind(st().helping),
        twohand::transition(st().holding),
        st().offBefore,
        units,
        degrees,
        glm::length(st().shift),
        vr_flat_aim_fov.value,
        st().relief,
        st().back[st().holding],
        st().offAsked,
        st().tilt[st().holding],
        st().tiltNeed[st().holding],
        st().tiltDepth[st().holding],
        st().tiltLeft[st().holding],
        vr_gametime,
        geom::smooth01(st().tiltOn[st().holding]),
        st().tiltAngle[st().holding],
        turnUp,
        turnSide,
        turnCant,
        wallBlocksFire(st().holding) ? 1 : 0,
        st().roomNeed[st().holding],
        st().raise[st().holding],
        st().eyeCapped[st().holding] ? 1 : 0,
        geom::smooth01(st().wallOn[st().holding]),
        st().probesLast,
        st().floorMet[st().holding] ? 1 : 0);
    // The weapon as drawn last frame, in the view's frame: its model's origin (forward, right, up) and its forward's way
    // off the view's (yaw right and pitch up, degrees). What the pose's continuity at a wall is read from (flatwall e).
    view::WeaponFrame wf;
    if (view::weaponFrame(s, st().holding, wf))
    {
        const glm::vec3 o = glm::transpose(viewAxes) * (glm::vec3{wf.modelToWorld[3]} - org);
        const glm::vec3 f = glm::transpose(viewAxes) * glm::normalize(glm::vec3{wf.modelToWorld[0]});
        // (Short: the console wraps a longer line.) t, view yaw, at x y z, yaw, pitch, slide, flat, wall, back, let go, held, up.
        Con_Printf("flatwalldrawn: %.4f %.2f %.2f %.2f %.2f %.2f %.2f %.2f %.1f %.2f %.2f %.2f %d %.1f\n",
                   vr_gametime,
                   cl.viewangles[YAW],
                   o.x,
                   o.y,
                   o.z,
                   glm::degrees(za::atan2(f.y, f.x)),
                   glm::degrees(za::asin(za::clamp(f.z, -1.f, 1.f))),
                   st().slide[st().holding],
                   st().flatYaw[st().holding],
                   geom::smooth01(st().wallOn[st().holding]),
                   st().back[st().holding],
                   wallLetGo(st().holding),
                   st().helping >= 0 && twohand::helping(st().helping) ? 1 : 0,
                   st().upAngle[st().holding]);
        const int       hh = st().holding;
        const glm::vec3 w  = st().backWay[hh]; // (the view's frame: forward, right, up)
        Con_Printf("flatslide: %.4f into %.1f depth %.2f met %d n %.2f %.2f need %.2f most %.2f way %.2f %.2f %.2f yawneed %.1f\n",
                   vr_gametime,
                   st().slideInto[hh],
                   st().slideDepth[hh],
                   st().slideMet[hh] ? 1 : 0,
                   st().slideNormal[hh].x,
                   st().slideNormal[hh].y,
                   st().backNeed[hh],
                   st().slideMost[hh],
                   w.x,
                   w.y,
                   w.z,
                   st().flatYawNeed[hh]);
    }
}

// vr_flat_sight_check [main|off]: the sight line as the weapon was last drawn, against the view it was drawn with: how far
// each sight stands off the ray through where the crosshair is, far along it too. Measured off the entity, not the solve.
static void check_f()
{
    const int           h = Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "off") ? HAND_OFF : HAND_MAIN;
    const hands::State& s = hands::current();
    view::WeaponFrame   wf;
    if (!flatplay::active() || !view::weaponFrame(s, h, wf))
    {
        Con_Printf("flatsightcheck: no drawn weapon (flatscreen play only)\n");
        return;
    }
    const sightalign::SightLine line = sightalign::sightLine(wf.model);
    const bool                  zoom = h == st().holding && zoomOnly(h);
    if (zoom)
    {
        float       shimmer = 0.f;
        const float visor   = zoomVisor(shimmer);
        Con_Printf("flatsightcheck: %s zoom t %.2f fov %.2f hip %.2f shift %.3f xhair %.2f\n",
                   wf.model->name,
                   st().adsT,
                   r_refdef.fov_x,
                   st().baseFov,
                   glm::length(st().shift),
                   crosshairFade());
        Con_Printf("flatzoomcentre: t %.2f move %.2f visor %.2f shimmer %.2f\n",
                   st().zoomT,
                   glm::length(st().zoomShift),
                   visor,
                   shimmer);
    }
    {
        // Where the weapon is drawn in the camera's frame (forward, right, up; and its pitch on the screen, degrees, up
        // positive): the hand, the muzzle, the sights. What a gun drawn lower or higher than the others is read from.
        const glm::vec3 c      = geom::vec(r_refdef.vieworg);
        const glm::mat3 ax     = axesOf(geom::vec(r_refdef.viewangles));
        const auto      inView = [&](const glm::vec3& p) { return glm::transpose(ax) * (p - c); };
        const auto      upDeg  = [](const glm::vec3& v) { return glm::degrees(za::atan2(v.z, glm::max(v.x, 0.01f))); };
        const glm::vec3 hand   = inView(s.pos[h]);
        const glm::vec3 muz    = s.muzzleValid[h] ? inView(s.muzzle[h]) : hand;
        const glm::vec3 rear   = line.valid ? inView(glm::vec3{wf.modelToWorld * glm::vec4{line.rear, 1.f}}) : hand;
        const glm::vec3 front  = line.valid ? inView(glm::vec3{wf.modelToWorld * glm::vec4{line.front, 1.f}}) : muz;
        Con_Printf(
            "flatgunview: %s t %.2f hand %.2f %.2f %.2f (%.2f deg) muzzle %.2f %.2f %.2f (%.2f deg) rear %.2f %.2f %.2f "
            "(%.2f deg) front %.2f %.2f %.2f (%.2f deg)\n",
            wf.model->name,
            st().adsT,
            hand.x,
            hand.y,
            hand.z,
            upDeg(hand),
            muz.x,
            muz.y,
            muz.z,
            upDeg(muz),
            rear.x,
            rear.y,
            rear.z,
            upDeg(rear),
            front.x,
            front.y,
            front.z,
            upDeg(front));
        Con_Printf("flatcrosshair: %.3f\n", crosshairFade());
    }
    if (zoom)
    {
        return; // (a zoom-only gun: its drawn place above, no sights to line up; flatads' launchers since 0ab8a76f7)
    }
    if (!line.valid)
    {
        Con_Printf("flatsightcheck: %s no sight line\n", wf.model->name);
        return;
    }
    const glm::vec3 cam = geom::vec(r_refdef.vieworg);
    const glm::vec3 dir = axesOf(geom::vec(r_refdef.viewangles)) * sightDir();
    const glm::vec3 rear{wf.modelToWorld * glm::vec4{line.rear, 1.f}};
    const glm::vec3 front{wf.modelToWorld * glm::vec4{line.front, 1.f}};
    const glm::vec3 lineDir = glm::normalize(front - rear);
    float           offRear, offFront, deg;
    offTheRay(cam, dir, rear, offRear, deg);
    offTheRay(cam, dir, front, offFront, deg);
    // Far along: where the sight line stands 4096 past its rear sight, against the same ray, as an angle.
    float offFar, degFar;
    offTheRay(cam, dir, rear + lineDir * aimFar, offFar, degFar);
    const glm::vec3 toShoulder = flatplay::shoulderOf(s, h) - s.pos[h];
    Con_Printf("flatsightcheck: %s t %.2f rear off %.4f front off %.4f far off %.3f (%.4f deg)\n",
               wf.model->name,
               st().adsT,
               offRear,
               offFront,
               offFar,
               degFar);
    Con_Printf(
        "flatsightpose: relief %.2f length %.2f rear in hand %.2f %.2f %.2f hand to shoulder %.1f arm %.1f "
        "fov %.2f of %.2f relief scale %.4f\n",
        glm::dot(rear - cam, dir),
        glm::distance(rear, front),
        st().sightRear[h].x,
        st().sightRear[h].y,
        st().sightRear[h].z,
        glm::length(toShoulder),
        flatplay::armReach(),
        r_refdef.basefov,
        st().baseFov,
        reliefScale());
}

SweepNumbers sweepNumbers(const hands::State& s)
{
    SweepNumbers n;
    n.holding = st().holding;
    n.relief  = st().relief;
    n.adsT    = st().adsT;
    n.wallOn  = st().holding >= 0 ? geom::smooth01(st().wallOn[st().holding]) : 0.f;
    if (st().holding >= 0 && st().helping >= 0 && st().spot[st().holding] >= 0)
    {
        n.hasSpot   = true;
        n.lookShare = lookShare(st().helping);
        n.lookFar   = st().lookFar;
        n.armHip    = st().armHip;
        n.armSight  = st().armSight;
        const glm::vec3 own = st().spotHandModel == weapons::heldModel(st().holding) ? st().spotHandOff : glm::vec3{0.f};
        // (Off the place it holds: the hotspot, or down the fore-end from it by the slide.)
        const glm::vec3 slid{lookSlide(st().helping), 0.f, 0.f};
        n.spotOff = st().drawnKnown ? glm::distance(st().drawnLocal, st().spotLocal[st().holding] + own - slid) : -1.f;
        n.spotSlide = lookSlide(st().helping);
    }
    const int g = st().holding >= 0 ? st().holding : HAND_MAIN;
    if (aimsAtPoint(s, g))
    {
        const glm::vec3 viewAim = geom::vec(cl.viewangles);
        glm::vec3       org, dir;
        flatplay::crosshairRay(s, viewAim, org, dir);
        const glm::vec3 point   = crosshairPoint(s, viewAim);
        const glm::vec3 m       = muzzleNow(s, g);
        const glm::vec3 shot    = hands::forward(weapons::shotAngles(s.rot[g], flatplay::heldIn(g), g == HAND_OFF));
        const glm::vec3 from    = shotMuzzle(s, g, viewAim, point); // (what the shot is handed: keepMuzzle)
        const glm::vec3 stop    = lineStop(from - shot * glm::distance(m, s.pos[g]), from + shot * aimFar);
        const glm::vec3 toPoint = aimWay(dir, point, from, st().aimBlocked[g]);
        n.shotDeg               = degreesApart(shot, toPoint);
        n.shotApart             = glm::distance(stop, point);
        n.shotPoint             = point;
        n.shotStop              = stop;
    }
    view::WeaponFrame wf;
    if (view::weaponFrame(s, g, wf))
    {
        const sightalign::SightLine line = sightalign::sightLine(wf.model);
        if (line.valid)
        {
            const glm::vec3 cam = geom::vec(r_refdef.vieworg);
            const glm::vec3 dir = axesOf(geom::vec(r_refdef.viewangles)) * sightDir();
            float           deg = 0.f;
            offTheRay(cam, dir, glm::vec3{wf.modelToWorld * glm::vec4{line.rear, 1.f}}, n.rearOff, deg);
            offTheRay(cam, dir, glm::vec3{wf.modelToWorld * glm::vec4{line.front, 1.f}}, n.frontOff, deg);
        }
    }
    return n;
}

bool rearSight(const hands::State& s, int h, glm::vec3& rear, const char** model)
{
    view::WeaponFrame wf;
    if (!flatplay::active() || !view::weaponFrame(s, h, wf))
    {
        return false;
    }
    if (model)
    {
        *model = wf.model ? wf.model->name : "none";
    }
    const sightalign::SightLine line = sightalign::sightLine(wf.model);
    if (!line.valid)
    {
        return false;
    }
    rear = glm::vec3{wf.modelToWorld * glm::vec4{line.rear, 1.f}};
    return true;
}

float shoulderKeep()
{
    return za::clamp(vr_flat_wall_shoulder_keep.value, 0.f, shoulderKeepMax) * flatplay::armReach();
}

glm::vec3 bendWay(const glm::vec3& way, const glm::vec3& head, const glm::vec3& shoulder)
{
    // Out to the shoulder's own side of the head (level) and down, square to the way back.
    glm::vec3   side{shoulder.x - head.x, shoulder.y - head.y, 0.f};
    const float sideLen = glm::length(side);
    side                = sideLen > 1e-3f ? side / sideLen : glm::vec3{0.f};
    glm::vec3 out       = side * shoulderOut - worldUp;
    out -= way * glm::dot(out, way);
    const float len = glm::length(out);
    return len > 1e-3f ? out / len : glm::vec3{0.f};
}

float shoulderBend(const glm::vec3& from,
                   const glm::vec3& at,
                   const glm::vec3& shoulder,
                   const glm::vec3& way,
                   const glm::vec3& out,
                   float            keep)
{
    // The way back runs straight at the shoulder (a gun's in the wall state up to wallPastShoulder past it; an empty
    // hand's onto it): climbhands' gun hand passed 3.9 units from its shoulder at 4.35 a frame, and its elbow, on a
    // circle round the shoulder-to-wrist line, moved 7.9 units that frame whatever the arm's solve did (ladderpose,
    // ROUND26). So the path bends round the shoulder: the least distance out of the straight way is a cosine bell over
    // the way, the keep's at the shoulder and none shoulderBell keeps ahead of it, so the hand eases out from the
    // pull's start (about a unit out per unit back at most) instead of turning off at the keep's circle. A hand that
    // starts nearer than shoulderBell keeps takes a keep as much less: unpulled, it never moves. A way that passes the
    // shoulder on the other side of it (above it or inwards: along a wall, vr_flat_wall_slide, the way is the wall's
    // normal) bends less as it passes further off, none from a keep off (taken as below it, that went 0 -> 14.6 units
    // in a frame turning along a wall: flatwall's "no step").
    const float start = -glm::dot(from - shoulder, way); // (ahead of the shoulder along the way back: positive)
    const float k     = za::min(keep, start / shoulderBell);
    if (k <= 0.f)
    {
        return 0.f;
    }
    const glm::vec3 q     = at - shoulder;
    const float     ahead = -glm::dot(q, way);
    const float     width = shoulderBell * k;
    const float     b     = glm::dot(q, out);
    const float     e     = glm::length(q + way * ahead - out * b); // (the third way: off both)
    if (za::abs(ahead) >= width || e >= k)
    {
        return 0.f;
    }
    const float need = za::sqrt(k * k - e * e) * za::cos(0.5f * glm::pi<float>() * ahead / width);
    return b >= 0.f ? za::max(0.f, need - b) : need * geom::smooth01(1.f + b / k);
}

AimState AimState::capture()
{
    auto saved = st().persistent();
    saved.ads &= vr_flat_aim_mode.value != 0.f;
    return saved;
}

void AimState::apply() const
{
    forget();
    st().persistent() = *this;
    st().ads &= vr_flat_aim_mode.value != 0.f;
}

} // namespace qvr::flatsight

// gl_screen.c (VR_FlatAdsFov, vr_api.h): the flatscreen FOV, narrowed while the ironsight is on. Off, or outside the
// mode, it is the FOV asked for -- unchanged for a headset run and for plain flatscreen play.
extern "C" float VR_FlatAdsFov(float basefov)
{
    return qvr::flatsight::fov(qvr::rigstudio::fov(basefov)); // (the Rig Studio's ortho view: rigqol)
}

// gl_screen.c (SCR_DrawCrosshair, vr_api.h): where the crosshair stands off the screen's centre, as fractions of the screen's
// height, x to the right and y down: the ironsight's picture moved (vr_flat_ads_screen_x / _y). 0 0 outside the mode.
extern "C" float VR_FlatCrosshairAlpha(void)
{
    // (None while the fly camera flies: the middle of its view is not where he aims. vr_flycam.cpp)
    return qvr::flycam::on() ? 0.f : qvr::flatsight::crosshairFade();
}

extern "C" void VR_FlatCrosshairShift(float* x, float* y)
{
    const glm::vec2 shift = qvr::flatsight::screenPlace();
    // (And the third-person camera's view turned off the look, vr_flat_tp_pitch / _yaw / _roll: where the look's line is.)
    const glm::vec2 turned = qvr::flattp::aimShift();
    *x                     = shift.x * 0.01f + turned.x;
    *y                     = -shift.y * 0.01f + turned.y;
}
