#pragma once

// vr_view_internal.hpp -- what vr_view.cpp (see vr_view.hpp) shares with its parts: vr_view_weapon.cpp (the
// weapon's set-up), vr_view_hands.cpp (the hands') and vr_view_diag.cpp (debug and test commands). Internal:
// included by those alone. What was the file's anonymous namespace and more than one part uses is namespace
// view_detail (not view::detail: view:: is written all over the file, and a second `view` would make each
// ambiguous): its types and variables here (each variable one object: inline), its functions declared here
// and defined in the file that owns them.

#include "cvar_type.h"
#include "vr_modelmetadata.hpp"
#include "vr_view.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "Zancle/Trait/DeclVal.hpp"
#include "vr_move.hpp"
#include "vr_backend.hpp"
#include "vr_chainsaw.hpp"
#include "vr_climb.hpp"
#include "vr_foegrab.hpp"
#include "vr_avatar.hpp"
#include "vr_bullettime.hpp"
#include "vr_gearlights.hpp"
#include "vr_weaponvalues.hpp"
#include "vr_hands.hpp"
#include "vr_pouchitems.hpp"
#include "vr_handrig.hpp"
#include "vr_grasp.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_protocol.hpp"
#include "vr_lowceil.hpp"
#include "vr_text3d.hpp"
#include "vr_twohand.hpp"
#include "vr_mem.hpp"
#include "vr_posing.hpp"
#include "vr_weaponfx.hpp"
#include "vr_weapons.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"


using namespace qvr;
using namespace qvr::protocol;
using weapons::Key;

namespace view_detail
{

enum Finger : int
{
    FingerBase,
    FingerThumb,
    FingerIndex,
    FingerMiddle,
    FingerRing,
    FingerPinky,
    FingerCount
};

// Finger curls, as finger model frames (0 open .. 5 curled), blended towards the controller's
// (vr_finger_blending_speed frames per second). From the old engine's finger tracking, driven
// by the trigger, the grip and the thumb's touch sensors instead of SteamVR's skeleton.
inline float (&fingerFrames())[2][FingerCount];
[[nodiscard]] float targetCurl(const HandInput& in, int finger, bool indexWithGrip);

// Round 21: the finger tweaks on a held weapon (its fgr_bias_* keys: a share of a full curl, negative more open), on
// top of what the fingers do (the controller's curl, the grasp's wrap). Blended like the curls, so a weapon's tweaks
// ease in as it is taken. 0 for an empty hand and a hand helping hold the other's weapon.
inline float (&fingerBias())[2][FingerCount];

enum Holster : int
{
    LeftHip,
    RightHip,
    LeftUpper,
    RightUpper,
    LeftShoulder, // on the back, reached over the shoulder (no holster model: holsterSlot not drawn)
    RightShoulder,
    HolsterCount
};

// Weapons lying in the world near the player that show their ammo screen and button (the nearest).
constexpr int maxWorldWeapons = 48; // (vr_weapon_world_attach_max of them; their range vr_weapon_world_attach_range)
constexpr int maxWorldRails = 32; // (bayomounts: the bayonet's mounts on guns in the world, within vr_attach_mount_dist)
constexpr int maxWorldSsgs      = 4; // super shotguns lying about broken open, drawn open (setupWorldSsgs)
constexpr int maxWorldRevolvers = 2; // heavy revolvers lying about or stuck swung out, drawn so (setupWorldRevolvers)

// The guns' loading ports (immersive reloading; docs/vr-port/RELOAD.md): where a round held in the other hand goes
// in, in the model's space (+x forward, +y left, +z up, frame 0; mirrored with the model in the off hand): the shotgun's
// under its receiver (polish_weapons.py loading_port: the opening's middle, a little below its frame). Sent to the server
// with each move (VrMove::loadPort -> .loadportpos, .offloadportpos), which loads a round held within the gun's radius
// of it (QC vr_reload.qc).
// Each moved by its gun's Load Point offsets and sized by its radius (Weapons > Reloading: vr_reload_port_<gun>_x/y/z,
// model units: +x forward, +y left, +z up; _radius, world units), tuned with vr_reload_show_ports.
struct LoadPort
{
    modelmeta::Id model;
    glm::vec3     point;
    cvar_t*       offset[3];
    cvar_t*       radius;
    bool          magazine; // a magazine's well (the pull's reach too); else a shell port
    bool  front = false;    // a launcher's muzzle (front loaded: a round goes in butt first, back along the barrel)
    float depth = 0.f;      // and how far in a round slides (model units: view::loadPath)
    bool side = false; // a shell port on the gun's inner side (+y; mirrored in the off hand): its opening faces out there
};
constexpr LoadPort loadPorts[] = {
    {modelmeta::Id::VShot,
     {13.6f, 0.f, 0.3f},
     {&vr_reload_port_shot_x, &vr_reload_port_shot_y, &vr_reload_port_shot_z},
     &vr_reload_port_shot_radius,
     false},
    // The super shotgun's breech face, between its chambers (make_ssg_open.py's barrels: ssgBreech), turned down with
    // the barrels as it is drawn open (setupWeapon): a held taped pair's middle there loads both.
    {modelmeta::Id::VShot2,
     {12.7f, 0.f, 7.f},
     {&vr_reload_port_sshot_x, &vr_reload_port_sshot_y, &vr_reload_port_sshot_z},
     &vr_reload_port_sshot_radius,
     false},
    // The magazine guns' wells: where the attached magazine's top sits when seated (make_mags.py's seats): a held
    // magazine's top (its reference point: magProps) brought there, within the two radii, seats it.
    {modelmeta::Id::VNail,
     {6.9f, 0.f, -1.45f},
     {&vr_reload_port_nail_x, &vr_reload_port_nail_y, &vr_reload_port_nail_z},
     &vr_reload_port_nail_radius,
     true},
    {modelmeta::Id::VLava,
     {6.9f, 0.f, -1.45f},
     {&vr_reload_port_nail_x, &vr_reload_port_nail_y, &vr_reload_port_nail_z},
     &vr_reload_port_nail_radius,
     true},
    // clang-format off
    {modelmeta::Id::VNail2, {7.2f, 5.17f, 1.76f},
        {&vr_reload_port_snail_x, &vr_reload_port_snail_y, &vr_reload_port_snail_z}, &vr_reload_port_snail_radius, true},
    {modelmeta::Id::VLava2, {7.2f, 5.17f, 1.76f},
        {&vr_reload_port_snail_x, &vr_reload_port_snail_y, &vr_reload_port_snail_z}, &vr_reload_port_snail_radius, true},
    {modelmeta::Id::VLight, {11.6f, 0.f, 3.f},
        {&vr_reload_port_light_x, &vr_reload_port_light_y, &vr_reload_port_light_z}, &vr_reload_port_light_radius, true},
    {modelmeta::Id::VPlasma, {11.6f, 0.f, 3.f},
        {&vr_reload_port_light_x, &vr_reload_port_light_y, &vr_reload_port_light_z}, &vr_reload_port_light_radius, true},
    // The nail pistol's: its grip's bottom, where its magazine's top goes in (make_nailpistol_mags.py: 5.25 down the grip
    // from the seated top), slapped up into the grip from there.
    // The heavy revolver's: its cylinder's back face's middle (on its axis; README: 3.764 0 5.608 home), on the crane swung
    // out (modelLoadPort): a held shell there goes into the empty chamber nearest it (QC vr_revolver.qc).
    {modelmeta::Id::VRevolver, {3.764f, 0.f, 5.608f},
        {&vr_reload_port_revolver_x, &vr_reload_port_revolver_y, &vr_reload_port_revolver_z}, &vr_reload_port_revolver_radius, false},
    {modelmeta::Id::VNailPistol, {-0.6237f, 0.f, -2.934f},
        {&vr_reload_port_npistol_x, &vr_reload_port_npistol_y, &vr_reload_port_npistol_z}, &vr_reload_port_npistol_radius, true},
    {modelmeta::Id::VNailPistolLava, {-0.6237f, 0.f, -2.934f}, // (its lava nails' look, nplava)
        {&vr_reload_port_npistol_x, &vr_reload_port_npistol_y, &vr_reload_port_npistol_z}, &vr_reload_port_npistol_radius, true},
    // clang-format on
    // AD support: AD's Plasma Gun: its cell's well on its inner side (vr_adweapons.cpp plasmaSeat; vr_view.cpp magMounts).
    {modelmeta::Id::AdVrPlasma,
     {11.6f, 2.1f, 4.5f},
     {&vr_reload_port_adplasma_x, &vr_reload_port_adplasma_y, &vr_reload_port_adplasma_z},
     &vr_reload_port_adplasma_radius,
     true},
    // AD support: the Widowmaker's shell port (his VR notes 2026-10-18), on its receiver's inner side by the rear handle
    // (vr_adweapons.cpp widowmakerParts: the opening's middle, on the side's face): a handful held there goes into its tube.
    {modelmeta::Id::AdVrWidowmaker,
     {6.5f, 3.6f, 5.6f},
     {&vr_reload_port_widow_x, &vr_reload_port_widow_y, &vr_reload_port_widow_z},
     &vr_reload_port_widow_radius,
     false,
     false,
     0.f,
     true},
    // Dwell support (dwellwpn3): the Rotary Shotgun as a gauntlet's shell port (vr_adweapons.cpp rotaryGauntletParts:
    // the opening's middle, on the block on its housing's inner side). The QC loads it as the Widowmaker (its tube, a
    // handful a touch, vr_reload_port_widow_radius), so the Widowmaker's Load Point offsets move it too.
    {modelmeta::Id::DwVrRotary,
     {5.f, 7.25f, 0.f},
     {&vr_reload_port_widow_x, &vr_reload_port_widow_y, &vr_reload_port_widow_z},
     &vr_reload_port_widow_radius,
     false,
     false,
     0.f,
     true},
    // The launchers' muzzles (front loaded; QC vr_reload.qc, "Front-loaded launchers"): the middle of the barrel's
    // mouth (measured on the models: the grenade launcher's hexagonal barrel ends at x 31.4, its middle 5.9 up; the
    // rocket launcher's tube at x 56.1, 4.55 up), the way in back along the barrel (-x), the opening facing forward.
    {modelmeta::Id::VRock,
     {31.4f, 0.f, 5.9f},
     {&vr_reload_port_gl_x, &vr_reload_port_gl_y, &vr_reload_port_gl_z},
     &vr_reload_port_gl_radius,
     false,
     true,
     9.f},
    {modelmeta::Id::VMulti,
     {31.45f, 0.f, 6.f},
     {&vr_reload_port_gl_x, &vr_reload_port_gl_y, &vr_reload_port_gl_z},
     &vr_reload_port_gl_radius,
     false,
     true,
     9.f},
    {modelmeta::Id::VProx,
     {31.4f, 0.f, 5.95f},
     {&vr_reload_port_prox_x, &vr_reload_port_prox_y, &vr_reload_port_prox_z},
     &vr_reload_port_prox_radius,
     false,
     true,
     8.f},
    {modelmeta::Id::VRock2,
     {56.1f, 0.f, 4.55f},
     {&vr_reload_port_rl_x, &vr_reload_port_rl_y, &vr_reload_port_rl_z},
     &vr_reload_port_rl_radius,
     false,
     true,
     16.f},
    {modelmeta::Id::VMulti2,
     {56.15f, 0.f, 4.55f},
     {&vr_reload_port_rl_x, &vr_reload_port_rl_y, &vr_reload_port_rl_z},
     &vr_reload_port_rl_radius,
     false,
     true,
     16.f},
};

// The magazines drawn in the magazine guns (immersive reloading's phase 2; QC vr_reload.qc): each gun's attached
// magazine model (make_mags.py: vr_mag_on_<gun>.mdl, made in the gun's model space; its Scale and offsets the gun's:
// vr_weapons.cpp makeModelTransform), drawn with the gun's place, turn and mirroring while the server's mode is
// Immersive and the gun has its magazine in (not QVR_WPNFLAG_NOMAG). `anchor`: a point of the gun's body by the
// magazine (vr_anchor.hpp) whose move from frame 0 (the firing animation's kick) moves it too. `well`: its
// receiver (make_mags.py vr_magwell_on_<gun>.mdl: a collar round the magazine's top, flush with the gun at `seat`),
// drawn in Immersive whether a magazine is in or not, moved and turned about its seat by vr_reload_well_<gun>_* (visual
// only). `centre`: the magazine's middle, where the gun's two-handed grip is in Immersive (the author: gripping the
// magazine is the two-handed aim; it comes out only pulled off hard, snapped, or the hands far apart: QC vr_reload.qc).
struct MagMount
{
    modelmeta::Id gun;
    const char*   model;
    const char*   anchor;
    const char*   well;
    glm::vec3     seat;
    glm::vec3     centre;
    cvar_t*       wellOffset[6]; // x, y, z (model units), pitch, yaw, roll (degrees)
    int kind; // its magazine (magHolds): 0 the nailgun's, 1 the super nailgun's, 2 the thunderbolt's cell, 3 the nail pistol's
};
#undef QVR_WELL_OFFSETS

// The other hand holding a gun's attached magazine, per magazine (MagMount::kind; Weapons > Reloading, each gun's page:
// vr_reload_hold_<kind>_*): its drawn pose's offset there (x y z units, pitch yaw roll degrees: visual only) and its
// fingers (fitted round the magazine, or each at its curl).
struct MagHold
{
    cvar_t* offset[6];
    cvar_t* fingers;
    cvar_t* curl[handrig::FingerCount];
};
#define QVR_MAG_HOLD(k)                                                                                            \
    {                                                                                                              \
        {&vr_reload_hold_##k##_x,                                                                                  \
         &vr_reload_hold_##k##_y,                                                                                  \
         &vr_reload_hold_##k##_z,                                                                                  \
         &vr_reload_hold_##k##_pitch,                                                                              \
         &vr_reload_hold_##k##_yaw,                                                                                \
         &vr_reload_hold_##k##_roll},                                                                              \
            &vr_reload_hold_##k##_fingers,                                                                         \
        {                                                                                                          \
            &vr_reload_hold_##k##_curl_thumb, &vr_reload_hold_##k##_curl_index, &vr_reload_hold_##k##_curl_middle, \
                &vr_reload_hold_##k##_curl_ring, &vr_reload_hold_##k##_curl_pinky                                  \
        }                                                                                                          \
    }
constexpr MagHold magHolds[] = {QVR_MAG_HOLD(nail), QVR_MAG_HOLD(snail), QVR_MAG_HOLD(light), QVR_MAG_HOLD(npistol)};
#undef QVR_MAG_HOLD

// An attached magazine's shape (magazineBox): the box round its model's vertices (frame 0) in the gun's model space,
// along its length (from its seat to its middle: MagMount) and across it. Kept per model (models' slots: a game change,
// a model reload).
struct MagShape
{
    const qmodel_t* model{nullptr};
    glm::vec3       centre{0.f};
    glm::vec3 axis[3]{glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}; // unit: along it (towards the seat), across, through
    float half[3]{0.f, 0.f, 0.f};
};
struct MagShapeCache
{
    za::Vector<MagShape> shapes;
    auto                 members()
    {
        return qvr::mem::list(shapes);
    }
};
inline mem::Cache<MagShapeCache> magShapeCache{"magazine shapes", mem::GameDirChange | mem::ModelReload};
[[nodiscard]] float              boxDistance(const glm::vec3 (&box)[4], const glm::vec3& p);
[[nodiscard]] const MagMount*    magMountFor(const qmodel_t* gun);
// Whether the guns' magazines are drawn on them (a gun without its magazine in: none, QVR_WPNFLAG_NOMAG): immersive
// reloading (the server's mode as it applies, STAT_QVR_RELOADMODE 3), or flat-screen play whatever its reload (his
// words 2026-11-10: "Gun magazines should always be shown in flatscreen mode"; vr_flatreload.qc ejects them, empty).
[[nodiscard]] bool magazinesShown();
// ammomags (QC vr_reload.qc VR_Reload_AmmoByMag): whether this client's settings make the gun `model` (the nailguns,
// the launchers, the thunderbolt, the nail pistol, either look) fire the kind of round loaded in it: immersive
// reloading for it in the headset (its vr_reload_mode_<gun>, else vr_reload_mode, 3; the launchers with
// vr_reload_front), or flat-screen play's procedural reload. Its ammo button is then not drawn (ammoButtonHidden:
// `look` another player's gun's, by his look's VrGunLook::ammoByMagBit; null, by this client's).
[[nodiscard]] bool      ammoFollowsRoundsHere(const qmodel_t* model);
[[nodiscard]] bool      ammoButtonHidden(const qmodel_t* model, const VrGunLook* look);
[[nodiscard]] glm::vec3 magShapeCentre(const MagMount& mount); // its box's middle (the round's origin as it comes out)
constexpr int           weaponFlagNoMag   = 16;                // QC's QVR_WPNFLAG_NOMAG (vr_defs.qc)
constexpr int           weaponFlagRevGrip = 8192; // QC's QVR_WPNFLAG_REVGRIP (vr_defs.qc): held reversed, blade down

// A magazine drawn sliding along its well's line in the gun in a hand (archive/ROUND24.md, "Magazines sliding home and out"): only the
// drawing, stepped by game time and worked out from the gun as drawn each frame (setMagazine), so it is right however the
// gun moves. Seating: the gun's magazine in, without its gun changing (WEAPONUID): from vr_nailpistol_mag_travel out (the
// nail pistol's) or vr_reload_mag_seat_travel out, home. Sliding out: while the server says (STAT_QVR_MAGOUT).
using view::MagSlide; // (vr_view.hpp: another player's guns are drawn by the same steps)
inline MagSlide (&magSlides())[2];
void magSlideStep(int hand, const qmodel_t* gun); // once a frame (the first call); its gun as drawn
// Any gun's (another player's too: view::drawGunParts), by its look and its id (`uid`; 0: its model tells a new one).
void                      magSlideStep(MagSlide& st, const qmodel_t* gun, const VrGunLook& look, int uid);
[[nodiscard]] glm::vec3   magOutAxis(const MagMount& mount); // the well's line outward, in the gun's model space
[[nodiscard]] float       magSlideTravel(int hand, const MagMount& mount); // how far out along it now (model units)
[[nodiscard]] float       magSlideTravel(const MagSlide& st, const MagMount& mount);
[[nodiscard]] inline bool magSlidingOut(int hand)
{
    return magSlides()[hand].mode == MagSlide::Mode::Out;
}

using view::SsgDrawn;
inline SsgDrawn (&ssgHands())[2];
// The heavy revolver in a hand (QC vr_revolver.qc; STAT_QVR_REVOLVER*, STAT_QVR_REVOLVERCYL*), drawn in its parts
// (setupRevolverParts): its crane swung out `swing` degrees (0 home .. 95 out, about the bore, to its +y), its cylinder
// turned `cyl` degrees (its model's +y towards +z), both stepped smoothly towards the server's (revolverStep).
using view::RevolverDrawn;
inline RevolverDrawn (&rvHands())[2];
float revolverStep(RevolverDrawn& st, const qmodel_t* gun, int hand);
// Any revolver's, by its state `bits` (QC .vr_rv_hud) and its cylinder's turn (.vr_rv_cyl).
float revolverStep(RevolverDrawn& st, const qmodel_t* gun, int bits, float turn);
// A point of v_revolver.mdl (its Body's frame) on its crane, the crane swung out `swing` degrees.
[[nodiscard]] glm::vec3 revolverCraneTurn(const glm::vec3& p, float swing);
// (Yours, in hand `hand`: its flags from the server; the Reload Studio's lock may draw it open, flatprocreload::lockOpens.)
float ssgHandStep(SsgDrawn& st, const qmodel_t* gun, int hand);
// Any super shotgun's, `breaks`: whether it breaks open (yours: ssgBreaks; another's: his look).
float                   ssgStep(SsgDrawn& st, const qmodel_t* gun, int flags, bool breaks);
[[nodiscard]] glm::vec3 ssgTurnWorld(const view::ViewEntity& gun, const glm::vec3& w, float deg);
[[nodiscard]] glm::mat3 ssgWorldTurn(const view::ViewEntity& gun, float deg);

inline constexpr int plateEntities = 5;
inline constexpr int plateBridge = plateEntities; // entities.plate's last: the joints' leather (agarmor::playerBridgeModel)

struct Entities
{
    view::ViewEntity weapon[2];
    view::ViewEntity weaponMorph[2]; // the model a gun is morphing out of (its other ammo's: vr_weapon_morph_time)
    view::ViewEntity hand[2];        // the jointed hands (setupRigHand)
    view::ViewEntity holster[HolsterCount];
    view::ViewEntity holsterSlot[HolsterCount];
    view::ViewEntity holsterButton[HolsterCount];      // the buttons of the holstered weapons,
    view::ViewEntity worldButton[maxWorldWeapons];     // and of the weapons lying round (vr_weapon_screen_idle)
    view::ViewEntity holsterFrontButton[HolsterCount]; // and the grappling guns' front buttons there
    view::ViewEntity worldFrontButton[maxWorldWeapons];
    view::ViewEntity body;
    view::ViewEntity plate[plateEntities + 1]; // the armour's plates on it (vr_player_plates): the settled ones, then
                                               // each morph (drawBody), then the joints' leather
    view::ViewEntity pauldron[2];              // per side of the body (0 left): the cap,
    view::ViewEntity pauldronArm[2];           // and the lames round the upper arm
    view::ViewEntity shoulder;                 // the shoulder joins (vr_shoulderjoin.cpp: view::drawBody)
    view::ViewEntity gadget;
    view::ViewEntity gadgetStrap[2]; // round the forearm under its lugs (the elbow's side, the wrist's)
    view::ViewEntity lighter;        // vr_lighter_pose.cpp
    view::ViewEntity flashlight;     // vr_flashlight.cpp
    view::ViewEntity fuelTank[2];    // back tank and an incoming pickup (vr_adtank.cpp)
    view::ViewEntity pouch;          // the grenade pouch at the small of the back (vr_handgrenade)
    view::ViewEntity ammoPouch;      // the ammo pouch on the front of the belt (vr_reload_mode 3)
    view::ViewEntity ammoPouchItem[pouchitems::most]; // and the rounds in it (setupAmmoPouchItems; vr_pouchitems.cpp)
    view::ViewEntity prlPair; // the taped pair in the free hand while flat play's procedural reload is locked at a key pose (setupPrlPair)
    view::ViewEntity mag[2];                     // the magazines in the guns in the hands (setupMagazines),
    view::ViewEntity magOut[2];                  // one sliding out of them (not seated, not solid: MagSlide),
    view::ViewEntity holsterMag[HolsterCount];   // in the holstered ones,
    view::ViewEntity worldMag[maxWorldWeapons];  // and in the ones lying nearest (setupWorldWeapons' nearest)
    view::ViewEntity well[2];                    // the magazine guns' wells (receivers): in the hands,
    view::ViewEntity holsterWell[HolsterCount];  // holstered,
    view::ViewEntity worldWell[maxWorldWeapons]; // and lying nearest
    view::ViewEntity pumpBody[2];   // the shotgun in a hand while its auto pump strokes: the gun without its fore-end,
    view::ViewEntity pump[2];       // drawn instead of it, and the fore-end, slid back (setupPumps)
    view::ViewEntity ssgFrame[2];   // the super shotgun open (setupSsgParts): its frame and barrels,
    view::ViewEntity ssgBarrels[2]; // in the hands,
    view::ViewEntity holsterSsgFrame[HolsterCount]; // and holstered
    view::ViewEntity holsterSsgBarrels[HolsterCount];
    view::ViewEntity worldSsgFrame[maxWorldSsgs]; // and lying about (setupWorldSsgs)
    view::ViewEntity worldSsgBarrels[maxWorldSsgs];
    view::ViewEntity rvFrame[2]; // the heavy revolver in the hands, in its parts (setupRevolverParts): the frame with its
    view::ViewEntity rvCrane[2]; // hammer and trigger, the crane, the cylinder and the shells in its chambers
    view::ViewEntity rvCyl[2];
    view::ViewEntity rvShell[2][6];
    view::ViewEntity rvWorldFrame[maxWorldRevolvers]; // and lying about or stuck, swung out (setupWorldRevolvers)
    view::ViewEntity rvWorldCrane[maxWorldRevolvers];
    view::ViewEntity rvWorldCyl[maxWorldRevolvers];
    view::ViewEntity rvWorldShell[maxWorldRevolvers][6];
    view::ViewEntity rvHolsterFrame[HolsterCount]; // and holstered, swung out (wpnstate3: setupHolsterRevolvers)
    view::ViewEntity rvHolsterCrane[HolsterCount];
    view::ViewEntity rvHolsterCyl[HolsterCount];
    view::ViewEntity rvHolsterShell[HolsterCount][6];
    view::ViewEntity sawHandle; // the chainsaw's cord's handle out of its seat (vr_chainsaw.cpp handleEntity)
    view::ViewEntity button[2];
    view::ViewEntity frontButton[2]; // the grappling gun's second button, near the muzzle (the reel-in)
    view::ViewEntity ghost[2];       // the motion review's ghost of a take's weapons (view::setGhost)
    view::ViewEntity ghostHand[2];   // Ghost Hands: each hand at its real controller (setupGhostHands)
    view::ViewEntity muzzleFlash[2]; // the weapons' programmatic muzzle flashes (vr_weaponfx.cpp)
    view::ViewEntity enemyFlash[weaponfx::maxEnemyFlashes]; // and the grunts' guns'
    view::ViewEntity adBolt[2]; // AD support: the bolts in the hands' crossbows' grooves (vr_adcrossbow.cpp)
    view::ViewEntity attach[2]; // the hands' guns' attachments (vr_attach.hpp: the bayonet; setupAttachments)
    view::ViewEntity holsterAttach[HolsterCount];  // the holstered guns'
    view::ViewEntity worldAttach[maxWorldWeapons]; // the lying guns' (dropped, thrown, stuck in a body)
    // (bayomounts) the bayonet's mount on each gun a bayonet fits (view::placeRail): the hands', the holsters', and
    // every other gun drawn in the world (lying, carried by a monster, a map's pickup: the nearest maxWorldRails)
    view::ViewEntity rail[2];
    view::ViewEntity holsterRail[HolsterCount];
    view::ViewEntity worldRail[maxWorldRails];

    // Every member, in the order forEachEntity visits them: the order they are added to cl_visedicts (keep it: draws at
    // the same depth). A zip visits its arrays per index (cap and lames, frame and barrels, ...). Every member listed:
    // checked by their sizes adding up to Entities' (below).
    template <typename F>
    decltype(auto) members(F&& f);
};

// Arrays visited per index: zip(a, b) visits a[0], b[0], a[1], b[1], ...
template <typename Visit, typename... A>
struct EntityZip
{
    Visit visit; // visit(f): f(a, b, ...)
};

template <typename... A>
[[nodiscard]] auto zip(A&... a)
{
    const auto visit = [&a...](auto&& f) { f(a...); };
    return EntityZip<decltype(visit), A...>{visit};
}

template <typename M>
constexpr za::SizeT entityBytes = sizeof(M);
template <typename Visit, typename... A>
constexpr za::SizeT entityBytes<EntityZip<Visit, A...>> = (sizeof(A) + ... + 0);

template <za::SizeT N>
struct EntityBytes
{
    static constexpr za::SizeT value = N;
};

struct CountEntityBytes
{
    template <typename... M>
    auto operator()(const M&...) const -> EntityBytes<(entityBytes<M> + ... + 0)>
    {
        return {};
    }
};

template <typename F>
decltype(auto) Entities::members(F&& f)
{
    return f(weapon,
             weaponMorph,
             hand,
             holster,
             holsterSlot,
             body,
             plate,
             zip(pauldron, pauldronArm),
             shoulder,
             gadget,
             gadgetStrap,
             lighter,
             flashlight,
             fuelTank,
             pouch,
             ammoPouch,
             ammoPouchItem,
             prlPair,
             mag,
             magOut,
             holsterMag,
             worldMag,
             well,
             holsterWell,
             worldWell,
             pumpBody,
             pump,
             zip(ssgFrame, ssgBarrels),
             zip(holsterSsgFrame, holsterSsgBarrels),
             zip(worldSsgFrame, worldSsgBarrels),
             zip(rvFrame, rvCrane, rvCyl, rvShell),
             zip(rvWorldFrame, rvWorldCrane, rvWorldCyl, rvWorldShell),
             zip(rvHolsterFrame, rvHolsterCrane, rvHolsterCyl, rvHolsterShell),
             sawHandle,
             button,
             frontButton,
             holsterButton,
             worldButton,
             holsterFrontButton,
             worldFrontButton,
             ghost,
             ghostHand,
             muzzleFlash,
             enemyFlash,
             adBolt,
             attach,
             holsterAttach,
             worldAttach,
             rail,
             holsterRail,
             worldRail);
}

static_assert(decltype(za::declVal<Entities&>().members(CountEntityBytes{}))::value == sizeof(Entities),
              "Entities::members lists every member");

inline Entities& entities();

template <typename F>
void visitEntity(F& f, view::ViewEntity& ve)
{
    f(ve);
}

template <typename F, typename T, za::SizeT N>
void visitEntity(F& f, T (&a)[N])
{
    for (T& m : a)
    {
        visitEntity(f, m);
    }
}

template <typename F, typename Visit, typename... A>
void visitEntity(F& f, const EntityZip<Visit, A...>& z)
{
    z.visit([&f](auto& first, auto&... rest)
    {
        constexpr za::SizeT n = sizeof(first) / sizeof(first[0]);
        static_assert(((sizeof(rest) / sizeof(rest[0]) == n) && ...), "zipped arrays of one length");
        for (za::SizeT i = 0; i < n; i++)
        {
            visitEntity(f, first[i]);
            (visitEntity(f, rest[i]), ...);
        }
    });
}

// f(ve) for every view entity, in Entities::members' order.
template <typename F>
void forEachEntity(F&& f)
{
    entities().members([&f](auto&&... m) { (visitEntity(f, m), ...); });
}

[[nodiscard]] bool isHandModel(const qmodel_t* model);
// Flat play's procedural reload locked at a key (the Reload Studio): its item placed on `hand` as drawn at (`pos`,
// `rot`), before that hand's grasp (vr_view.cpp; reloadstudio2). False: the lock draws no item in that hand.
bool                    placePrlItem(int hand, const glm::vec3& pos, const glm::vec3& rot);
[[nodiscard]] qmodel_t* precachedModel(int index);

// Mod_ForName(name, false) for the view entities' own models, asked for every frame: the model found for the
// same name (string) last time, while it is still that one and loaded (Mod_LoadModel's own check), without
// Mod_FindName's walk through every model known. A model that isn't there is remembered too, until the next map (or
// game) is loaded: not looked for on disk every frame.
struct ViewModelEntry
{
    const char* name;
    qmodel_t*   model;
    int         generation;
};
// 256 entries in pairs (two ways): a name goes in its hashed slot or the slot beside it, so two names that hash alike
// don't push each other out every frame.
inline ViewModelEntry viewModels[256]{};

// The bare forearms' constants (view::skinTint, vr_avatar.cpp), generated by make_vrbody.py (vr_bodybare.inc).
namespace bodybare
{
#include "vr_bodybare.inc"
} // namespace bodybare
// The look the bare forearm's lip and the hand under it share at the wrist (armseams; view::skinTint): the hand's clean
// skin round its wrist, with no painted detail and no relief.
inline constexpr const float (&wristSkin)[3] = bodybare::wristSkin;

using view::viewModel;

// The drawn hands' buffers, each frame (the main thread: the grasp solver runs there).
struct ViewScratch
{
    za::Vector<glm::vec3>       restVerts, nowVerts; // a held model's vertices at rest and as drawn (animationMotion)
    za::Vector<float>           weight;              // each vertex's weight by its distance (animationMotion)
    grasp::Shape                otherHand;           // the other hand as a shape, for a cupped grasp
    za::Vector<grasp::Triangle> otherHandTris;       // its triangles
    za::Vector<glm::vec3>       otherHandVerts;      // its vertices, posed
    za::Vector<glm::vec4>       handSpheres;         // a hand's grasp spheres, posed (emptyHandSpheres)
    za::Vector<glm::vec4>       fistSpheres;         // the closed empty hand's, in the hand (updateFist)
    za::Vector<glm::vec4>       boneSpheres;         // vr_debug_hand_bones's
    za::Vector<glm::vec4>       collideSpheres[2];   // vr_body_collide's hands (selfCollideDrawn: Drawn views them)
    za::Vector<glm::vec4>       collideRig;          // and the rig's
    za::Vector<glm::vec3>       limbPoints; // a held ragdoll limb's triangles, as the rig gives them (limbHold)
    za::Vector<grasp::Triangle> limbTris;   // and as its shape is made of
    za::Vector<glm::vec3>       magRest;    // an attached magazine's vertices (magazineShape)
    za::Vector<glm::vec3>       magNow;
    za::Vector<glm::vec4>       anywhereFist; // an empty hand's fist in the world (fistSurfaceGap)
    za::Vector<glm::vec3>       buttMiddle;   // a held gun's butt's points (heldWeaponButt)
    za::Vector<glm::vec3>       surfaceVerts; // a drawn hand's vertices, posed (drawnHandSurface)
    za::Vector<glm::vec4> openSpheres; // the open empty hand's spheres, in the hand (updateGripFrame: the palm's skin)
    auto                  members()
    {
        return qvr::mem::list(restVerts,
                              nowVerts,
                              weight,
                              otherHand,
                              otherHandTris,
                              otherHandVerts,
                              handSpheres,
                              fistSpheres,
                              boneSpheres,
                              collideSpheres,
                              collideRig,
                              limbPoints,
                              limbTris,
                              magRest,
                              magNow,
                              anywhereFist,
                              buttMiddle,
                              surfaceVerts,
                              openSpheres);
    }
};
inline mem::Scratch<ViewScratch> scratch{"view hands"};
void place(view::ViewEntity& ve, qmodel_t* model, const glm::vec3& origin, const glm::vec3& angles, int frame, bool mirrored);

// ----------------------------------------------------------------------------
// Weapons

// Per hand: the pose its weapon is drawn from this frame (the hand's own, or, for a gun carried by
// its foregrip, the pose of the hand that let it go: twohand::carriedWeapon). Everything attached
// to the weapon (the ammo screen, the button) is placed from it, never from the hand.
inline bool (&weaponCarried())[2];
inline twohand::HeldAs (&drawnAs())[2];
// (mantle3, his flat note 2026-12-01: the held weapons "keep their position static which makes them float while the
// mantling animation is playing") Your armed `hand` drawn on a flat mantle's ledge this frame (climb::mantleArmedHand):
// `pos` and `rot`, a weapon's holding pose from its controller (s.pos, the weapon's own angles `rot`), moved and turned
// as the hand is (climb::drawnHand, kept on the arm) -> true; setupHand draws the hand there (mantleHeldNow).
bool mantleHeld(const hands::State& s, int hand, glm::vec3& pos, glm::vec3& rot);
// and where that put the hand's controller this frame -> true; false: not on a mantle's ledge.
[[nodiscard]] bool mantleHeldNow(int hand, glm::vec3& pos, glm::vec3& rot);
// setupWeapon and setupHand placing another player's hands (view::solveHands: a bot's, MP_PLAN.md B11 part 3): his own
// drawing state swapped in (his jointed hands, his weapons' and hands' entities, his curls), and what only the local
// player has left out (the hand-off's carry, the reverse grip, a blade in a body, held props and limbs, the torch, the
// hands on each other's weapon, the reload's parts, the draw from a holster, the morph, the physics' record of the gun).
inline bool             otherSubject{false};
[[nodiscard]] glm::vec3 composeAngles(const glm::vec3& rot, const glm::vec3& offsets);
[[nodiscard]] glm::vec3 weaponAngleOffsets(int slot, bool mirrored);
[[nodiscard]] glm::vec3 idleAttachmentAngles(const glm::vec3& aliasAngles, int slot, bool mirrored, const glm::vec3& offsets);

// Clip sizes seen on the guns in the hands (the stats only give the held guns'), for the holstered ones' screens.
[[nodiscard]] za::String idleWeaponText(const qmodel_t* model, int clip, int clipSize, bool total);
[[nodiscard]] bool idleAmmoWarning(const qmodel_t* model, int clip, int clipSize, glm::vec3& tint, const char* seenCvar);
// The ammo screen's text alone resized and moved on its glass (wpntxt_font, wpntxt_tx, wpntxt_ty: text3d::Glyphs), the
// total's size and brightness, and, reloading on (`clip` >= 0 of `clipSize`), grown to fill the glass for the gun's
// widest numbers (`ammo`: the total shown, -1 unknown; vr_ammo_mag_scale).
[[nodiscard]] text3d::Glyphs screenGlyphs(int slot, int clip, int clipSize, int ammo);

// Floating ammo counter on a weapon (old engine's V_SetupWpnTextViewEnt and the weapon text
// in R_DrawViewModels): the clip big over the ammo left, smaller and dimmer, when reloading is on, else the ammo.
// What is done once a frame however often the view is set up: the frame each last ran in (host_framecount).
struct OncePerFrame
{
    int weaponText[2]{-1, -1}; // queueWeaponText, per hand
    int quadArcs      = -1;    // quadArcs
    int idleTexts     = -1;    // VR_SetupViewEntities: the guns not in a hand show their screens
    int gadgetTouches = -1;    // gadgetTouches
};
inline OncePerFrame& oncePerFrame();
inline glm::vec3 (&carriedTip())[2];
inline bool (&carriedTipValid())[2];
inline glm::vec3 (&carriedAngles())[2];
inline glm::vec3 (&carriedInHand())[2][2];

// vr_grapple_debug's memory: what was printed last, and when the next print may come.
struct GrappleDebug
{
    int    drawnFrame[2]{-1, -1}; // each hand's grappling gun's frame as drawn (setupWeapon)
    bool   holsteredOut = false;  // the holstered gun drawn empty (holsteredGrappleOut)
    double idleLogAt    = 0.0;    // idleAttachments (vr_grapple_debug 3)
    double frontLogAt   = 0.0;    // setupFrontButton (likewise)
};
inline GrappleDebug grappleDebug;
[[nodiscard]] int   morphKind(const qmodel_t* a, const qmodel_t* b);

struct Morph
{
    const qmodel_t* last{nullptr}; // the hand's gun model last frame
    qmodel_t*       from{nullptr}; // morphing from this one (null: not morphing)
    int             kind{0};
    double          start{0.0};
};
inline Morph (&morphs())[2];
[[nodiscard]] glm::vec3 lavaGlowPosition(const entity_t& e, bool mirrored, float zeroBlend, int slot);
[[nodiscard]] glm::mat4 hotspotFrame(const entity_t& e, bool mirrored);

// The held weapons as drawn this frame, for their bodies in Box3D (view::drawnWeapon): the entity's rigid place and
// turn (R_EntityMatrix's, as hotspotFrame) relative to the pose of the hand it was placed from (setupWeapon's: the
// drawn hand, moved out of what it was pushed into, knocked back, lagging with the weapon's weight), so that the body
// follows the tracked hand with the weapon where the hand holds it -- not held out of a prop it is swung into
// (vr_model_collide). None for the fist or a non-alias model.
inline view::DrawnWeapon (&drawnWeapons())[2];
[[nodiscard]] glm::mat3 anglesBasis(const glm::vec3& a);
[[nodiscard]] glm::vec3 basisAngles(const glm::mat3& b);
// `flip`: the share of the reverse grip's half turn (0 the normal grip, 1 reversed: gripFlip; reverseTurn).
[[nodiscard]] glm::vec3 weaponTurn(const glm::vec3& rot, int slot, bool mirrored, float flip = 0.f);
[[nodiscard]] glm::vec3 handTurnOfWeapon(const glm::vec3& wt, int slot, bool mirrored, float flip = 0.f);
// The reverse ("blade down") grip (archive/ROUND25.md, "revgrip"): the weapon turned half round in the hand, about the
// palm's normal square to its handle (its handle where it was, its blade to the little finger's side), plus its Reverse
// Grip offsets (Key::RevPitch.., in the hand's frame), `flip` of the way (eased); its move in the hand's frame
// (Key::RevX.., turned by the hand's angles `rot`). The identity and nothing at 0.
[[nodiscard]] glm::mat3 reverseTurn(int slot, bool mirrored, float flip);
// The half turn's pivot and handle line of slot `slot`'s weapon, from its model `model` (kept per slot; again when the weapon settings
// change): called by whatever has the model at hand (the held weapon, a blade in a body, one to be taken).
void                    reverseLearn(const qmodel_t* model, int slot);
[[nodiscard]] glm::vec3 reverseShift(int slot, bool mirrored, float flip, const glm::vec3& rot);
// The reverse grip's share eased as drawn (smoothstep of `flip`), and its per-weapon move alone (Key::RevX.., the hand's frame).
[[nodiscard]] float     reverseEased(float flip);
[[nodiscard]] glm::vec3 reverseTweak(int slot, bool mirrored, float flip);
// The flip grip's two-handed hold (archive/ROUND25.md "flipgrip2"; vr_revgrip_2h_mirror): held reversed, the other hand
// on the grip hotspot `h` holds it as it did upright, turned as the holding hand (`hand`, holding slot `slot`'s
// `model`), its fist's place mirrored along the handle about the holding fist's (the half turn's pivot). `qUp`: the
// hotspot's point in the holding hand's frame (x forward, y left, z up, from its controller) upright; `delta`: its move
// along the handle, reversed (add the weapon's reverseTweak too). False: not a grip, or the handle not learnt yet.
[[nodiscard]] bool flipSpot(int hand, int slot, qmodel_t* model, const weapons::Hotspot& h, glm::vec3& qUp, glm::vec3& delta);
// Whether the flip grip's two-handed hold is the mirrored one (vr_revgrip_2h_mirror) for slot `slot` held reversed `flip`.
[[nodiscard]] bool flipMirrored(int slot, float flip);
// A held hotspot's Held Hand move (`p`, the holding main hand's frame) with its part along slot `slot`'s handle
// mirrored, `flip` of the way (the hold mirrored along the handle).
[[nodiscard]] glm::vec3 flipVisualPos(int slot, float flip, const glm::vec3& p);
// Per hand, as its hotspots were last placed (placeHotspots): its weapon's first grip hotspot held reversed and mirrored, in the
// hand's frame from its controller: upright (`up`) and as placed now (`now`). The two-handed aim's turn (view::twoHandTurn).
struct FlipHold
{
    bool      valid{false};
    glm::vec3 up{0.f};
    glm::vec3 now{0.f};
};
inline FlipHold (&flipHolds())[2];
// Its handle's line (`axis`, through `pivot`, its middle) in the model's own frame, as learnt (reverseLearn); false: not yet.
[[nodiscard]] bool handleLine(int slot, glm::vec3& axis, glm::vec3& pivot);
// Whether weapon slot `slot` may be held reversed (Key::RevGrip, with vr_revgrip on).
[[nodiscard]] bool reverseGripAllowed(int slot);
// Hand `hand`'s weapon's share of the reverse grip as drawn this frame (0..1): the server's QVR_WPNFLAG_REVGRIP, turned to over
// vr_revgrip_flip_time as it changes on the same weapon (the eject button), at once for a weapon new in the hand.
[[nodiscard]] float gripFlip(int hand);
// The same for the weapon as drawn in the hand: 0 for a weapon it carries off its handle (drawn as the hand that let it
// go held it: twohand::carriedWeapon), which is drawn upright from that hand's pose (setupWeapon).
[[nodiscard]] float drawnFlip(int hand);
// The flip grip (archive/ROUND25.md, "flipgrip"): the angles `rot` of a hand holding a weapon of `slot` `flip` reversed
// turned into those of a hand that holds it upright as it is drawn (rot Rev): what the weapon's pose is as it leaves
// that hand (a drop, a throw, the hand-off's carry), so that the blade keeps its way. `rot` itself at 0.
[[nodiscard]] glm::vec3 uprightTurnOf(const glm::vec3& rot, int slot, bool mirrored, float flip);
// Where the point of a hand holding the weapon `model` (slot `slot`, lying at `origin`) reversed is, its upright
// holder's angles being `upright` (a weapon lying about's own, the pitch as a view's; a drawn weapon's
// handTurnOfWeapon): the reverse grip's handle (its butt where the guard was). False for a weapon that may not be held
// reversed.
[[nodiscard]] bool reversedHandPoint(
    const qmodel_t*  model,
    int              slot,
    bool             mirrored,
    const glm::vec3& origin,
    const glm::vec3& upright,
    glm::vec3&       point);
// A blade in a body held by its handle (STAT_QVR_EMBED*: the edict * 8 + in a ragdoll * 4 + reversed * 2 + by its
// handle; vr_axestick.cpp calcStats).
[[nodiscard]] inline int embedStatEnt(int stat)
{
    return stat / 8;
}
[[nodiscard]] inline bool embedStatHandle(int stat)
{
    return (stat & 1) != 0;
}
[[nodiscard]] inline bool embedStatReversed(int stat)
{
    return (stat & 2) != 0;
}

// A hand's turn carried by a weapon (round 21, second pass). The weapon's Pitch/Yaw/Roll are added to the hand's
// angles, which is no rigid turn: a hand turned by angle offsets of its own would slide round the weapon as the wrist
// turns (up to a few degrees), and its grasp would be solved again and again. The hand keeps instead the turn it has
// on the weapon at `rot` 0 (`handAt0`: its angles there), however the weapon is turned.
// Round 21, third pass: the turn of the weapon held by `holder` at its hand's angles `rot`: posed as weaponTurn from
// the angles the hand had before its Hand and Weapon Together turn (hands::State::wholeTurn), then turned rigidly by it
// (the weapon's own offsets are Euler angles added to the hand's: turned by them, it would turn a little otherwise).
inline glm::mat3 (&wholeTurn())[2];
// `flip`: the weapon held that much reversed (gripFlip): a hand on it (a helping hand on its hotspot) turned with it,
// round its upright pose's `handAt0` (the flip grip: the same hotspot's hold, the half turn worked out). 0 for the
// holding hand itself (it stays on its controller: only its weapon turns).
[[nodiscard]] glm::vec3 attachedTurn(
    const glm::vec3& rot,
    int              slot,
    bool             mirrored,
    const glm::vec3& handAt0,
    int              holder = -1,
    float            flip   = 0.f);
[[nodiscard]] glm::mat4 animationMotion(const view::ViewEntity& ve, const glm::vec3& at);
// What the hand on the hotspot `spot` of that weapon follows: animationMotion's, the identity for a still grip (frame 0 assumed).
[[nodiscard]] glm::mat4 gripMotion(const view::ViewEntity& ve, const weapons::Hotspot& spot, const glm::vec3& at);
[[nodiscard]] glm::mat4 partMotion(const glm::mat4& m, float t, const glm::vec3& centre);
void                    movePose(const glm::mat4& m, glm::vec3& pos, glm::vec3& angles);

// Each hand's weapon's hotspots as drawn this frame (for the helping hand, the QC's weaponhotspot, their display).
struct WorldHotspot
{
    weapons::HotspotType  type{weapons::HotspotType::None};
    glm::vec3             pos{0.f}; // a grip's point; a blade's grip's middle
    glm::vec3             end{0.f}; // a blade's: its grip's range, pos .. end
    float                 bias{0.f};
    float                 share{0.f};  // a blade's: the share of the way from the hand to the tip
    glm::vec3             angles{0.f}; // the helping hand's turn there
    weapons::HotspotStyle style{weapons::HotspotStyle::Wrap};
    float overlap{weapons::defaultOverlap}; // round 21, third pass: the hand's overlap there (0..1), its drawn pose's offset
    glm::vec3        visualPos{0.f};
    glm::vec3        visualAngles{0.f};
    weapons::Hotspot def;  // as set (its fingers set by hand, among the rest)
    bool ssgTurned{false}; // on the open super shotgun's barrels: turned down with them (the hand on it too)
};
inline WorldHotspot (&worldHotspots())[2][weapons::maxHotspots];
inline int (&chosenGrip())[2];
inline int (&chosenGripSlot())[2];
inline int (&magSpot())[2];
constexpr float magHandMargin = 1.5f; // units the helping hand's grip channel stays in from a held magazine's ends
void            drawHotspots(int hand, int edited);
void            showHotspots();

// The motion review's ghost (view::setGhost): asked for this frame, per hand.
struct GhostRequest
{
    qmodel_t* model{nullptr};
    glm::vec3 pos{0.f};
    glm::vec3 rot{0.f};
    float     alpha{0.5f};
    int       frame{-1}; // host_framecount it was asked for in
};
inline GhostRequest ghostRequests[2];
void                setupGhosts();
// Ghost Hands (vr_ghost_hands): each jointed hand also drawn translucent where its controller really is (before the
// walls, the two-handed grip and the weight's spring move it: hands::State::unresolvedPos/Rot), fading out as the drawn
// hand comes within reach of it; with forearms, a translucent forearm from the drawn elbow to it. drawHand notes the
// pose each hand is drawn at (ghostDrawn); setupGhostHands places the ghosts after both hands.
struct GhostDrawn
{
    glm::vec3 pos{0.f}, rot{0.f};
    bool      mirrored{false};
    int       frame{-1}; // host_framecount drawn in
};
inline GhostDrawn (&ghostDrawn())[2]; // (each seat's: SeatView)
void              setupGhostHands(const hands::State& s);
void              setupWeapon(hands::State& s, int hand, qmodel_t* model, int frame, bool floating = false);
[[nodiscard]] int damageLevel();

// ----------------------------------------------------------------------------
// The jointed hand (vr_handrig.cpp): drawn as entities.hand[hand], posed here: each joint of a finger at its curl.

// What a hand holds, for its fingers to wrap (vr_hand_fit, vr_grasp.cpp): an entity drawn this frame, and the pose
// of its model to wrap (-1: its own).
struct Held
{
    const entity_t* ent{nullptr};
    bool            mirrored{false};
    int             frame{-1};
    bool            weapon{false};   // a weapon (its own, or the other hand's it helps hold): the palm fit's own limit
    bool            trigger{false};  // its own weapon: the index finger pulls the trigger with the controller's
    bool            cup{false};      // the other hand's weapon, by a cup hotspot: the other hand is in the way too
    bool            thumbTop{false}; // the hotspot's style: the thumb along the top
    bool            thumbAround{false}; // (ropes12) a rope or pole: the thumb round it the other way from the fingers
    bool            thumbAlong{false};  // (ropes13) a pole too thick to wrap: the thumb resting along its side
    float ropeThick{0.f};    // (ropes14) a climbable rope or pole's thickness (units; 0 none): the thumb's tweaks
                             // (vr_rope_thumb_curl ...: ropeThumbShare)
    bool ropeCarried{false}; // (ropehand) a loose rope carried (drawn through the fist): wrapped in the grip channel
                             // as the hand is placed this frame (carriedInFist), not where the fist was last frame
    bool  inPalm{false};     // a prop held In the Palm (its Grip): the thumb round the outside of it
    float palmMost{-1.f};    // flatgrabhands: cm the palm fit may move it at most (a flat hand laid on it already:
                             // layOnSurface); negative: vr_hand_fit_palm's
    float overlap{-1.f};     // cm the fingers and palm may sink into it (round 21, third pass: the weapon's or the
                             // hotspot's overlap slider); negative: vr_hand_fit_overlap's (things)
    // Round 21, third pass: the fingers set by hand (the weapon's or the hotspot's Fingers: Manual), no solve: each
    // finger's curl (0..1 of the fist; thumb first) and the thumb across the palm (0..1).
    bool  manual{false};
    float manualCurl[handrig::FingerCount]{};
    float manualThumbAcross{0.f};
    // Round 21, third pass: where it is in the hand's rig, as the settings put it (a weapon in its hand, the other hand
    // on a hotspot: they move and turn together), worked out at the controller's origin, unturned: the grasp is solved
    // there, the same wherever the hands are (else from where it is drawn this frame, which differs from it by float
    // noise, a hundredth of a unit: enough to flip the thumb between two holds nearly as good).
    bool      canonical{false};
    glm::mat4 canonicalInRig{1.f};
    // And, with a tuning offset on the hand (the weapon's Hand Only, a hotspot's Held Hand), the place without it: the
    // palm is fitted there, and the offset moves the fitted hand (its fingers wrapping again where it puts them), so
    // the offset moves the hand by what it says (a fit searched again would pull it back towards the best grip).
    bool      offset{false};
    glm::mat4 fitInRig{1.f};
    // A shape of its own instead of `ent`'s model's (a ragdoll's limb: limbHold; `frame` its part), drawn at `toWorld`.
    const grasp::Shape* shape{nullptr};
    glm::mat4           toWorld{1.f};
};
[[nodiscard]] const grasp::Shape* heldShape(const Held& held, int frame);
[[nodiscard]] glm::mat4           heldToWorld(const Held& held);
void setManualFingers(Held& held, bool manual, const float curl[handrig::FingerCount], float thumbAcross);
void weaponFingers(Held& held, int slot);

// A hand's grasp: what it was solved against (the held thing's model, pose and place in the hand's rig space, the
// fingers' places), and the fingers' stops.
struct Grasp
{
    bool valid{false};
    // Round 21, third pass: solved afresh where what it holds rests in the hand (its place then), so that the grip is
    // the same however it came there.
    bool            rested{false};
    glm::mat4       restInRig{1.f};
    const qmodel_t* model{nullptr};
    int             frame{-1};
    glm::mat4       inRig{1.f};
    glm::vec3       shift[handrig::FingerCount]{};
    grasp::Settings settings;
    grasp::Solution solution;
    float other[handrig::FingerCount * handrig::jointsPerFinger]{}; // a cup's: the other hand's joints it was solved for
    glm::mat4 otherInRig{1.f};                                      // and where that hand was
    unsigned  rig{0};                                               // handrig::generation() it was solved with
    // reloadstudio3: the grips a held prop (not a weapon, not a cup) was last solved afresh for at rest, with the place
    // in the hand, the fingers' moves and the settings they were found for. A prop coming to rest within
    // vr_hand_fit_resolve of one takes that grip again: a taped shell pair or a magazine lay in reach of two grips (the
    // palm turned 0 or 20 degrees) a few thousandths of a unit apart, so the Reload Studio's lock and the game's real
    // reload, resting it a hair apart, drew two hands.
    struct RestGrip
    {
        const qmodel_t* model{nullptr};
        int             frame{-1};
        glm::mat4       inRig{1.f};
        glm::vec3       shift[handrig::FingerCount]{};
        grasp::Settings settings;
        grasp::Solution solution;
    };
    static constexpr int restGripCount = 8;
    RestGrip             restGrips[restGripCount];
    int                  restGripsUsed{0};
    int                  restGripNext{0};
};

struct RigHand
{
    bool                                            drawn{false};
    handrig::Pose                                   pose;
    handrig::Posed                                  posed;
    za::Array<float, handrig::data::numJoints * 12> skin{};
    Grasp                                           grasp;
    float     joints[handrig::FingerCount][handrig::jointsPerFinger]{}; // drawn curls, eased towards the grasp's
    glm::vec3 palm{0.f};                 // the drawn hand's move (rig space), eased towards the grasp's
    glm::quat turn{1.f, 0.f, 0.f, 0.f};  // and its turn
    glm::quat thumb{1.f, 0.f, 0.f, 0.f}; // the thumb's metacarpal turn drawn, eased towards the grasp's
    Held      held;                      // what it held last frame, and where the hand was (vr_grasp_dump)
    glm::mat4 rigToWorld{1.f};
    double    jointsTime{-1.0};
    glm::mat4 inRig{1.f};    // where what it holds is in the hand this frame (vr_debug_grasp_trace)
    glm::mat4 solveRig{1.f}; // the rig's place the grasp is solved at, and its size (vr_grasp_bench)
    float     rigUnit{0.f};
    glm::vec3 pushed{0.f}; // drawn held off the other hand's weapon or prop (vr_hand_collide, pushAgainst)
    double    pushedTime{-1.0};
    static constexpr int propPoints = 1 + 2 * handrig::FingerCount; // the palm's middle, the knuckles, the fingertips
    const entity_t*      propAgainst{nullptr};
    glm::vec3 propDrawn[propPoints]{}; // where each point was drawn last frame, in the prop's frame (its way in)
    bool      propDrawnValid[propPoints]{};
    bool propTouching[propPoints]{}; // held out last frame: a fingertip stays tested while it touches (not only stuck)
    // Against the other hand's weapon or prop (pushAgainst): each point's plane last frame (in the weapon's frame),
    // kept while the point is in it deeper than the hand is drawn held out (no way in found from where it was drawn, in
    // it); and whether they touched (a buzz as they meet).
    glm::vec3 propPlaneN[propPoints]{};
    glm::vec3 propPlaneAt[propPoints]{};
    bool      propPlaneValid[propPoints]{};
    bool      weaponTouching{false};
    // Brushing the other hand's weapon (vr_hand_collide, pushOut): the weapon, and the fingers solved against it
    // (setupRigHand: they rest on it or bend out of it); a finger in it at every curl ("stuck") pushes the hand instead.
    const entity_t* brushEnt{nullptr};
    bool            brushMirrored{false};
    bool            brushValid{false};
    grasp::Solution brush;
    Grasp           brushSolve; // where it was solved (solved again when the hand has moved on it: sameGrasp)
    bool            brushStuck[handrig::FingerCount]{};
    float           brushHold[handrig::FingerCount][handrig::jointsPerFinger]{}; // each finger's last pose clear of it
    bool            brushHeld[handrig::FingerCount]{};
    // The palm's fit without the tuning offset (Held::offset): where it was solved, its settings, the palm's move.
    bool            fitValid{false};
    glm::mat4       fitInRig{1.f};
    grasp::Settings fitSettings;
    const qmodel_t* fitModel{nullptr};
    glm::vec3       fitPalm{0.f};
    glm::quat       fitTurn{1.f, 0.f, 0.f, 0.f};
    glm::mat4 drawnToWorld{1.f}; // the rig as drawn (the palm's fit and the firing motion in): vr_debug_hand_bones
};
inline RigHand (&rigHands())[2];
[[nodiscard]] glm::vec3 vec3Of(const float* v);
[[nodiscard]] float     rigCurl(int hand, int finger);
[[nodiscard]] glm::vec3 drawnInRig(const RigHand& rh, const glm::vec3& p);
// Each hand's weapon, or the prop it holds alone, drawn pressed back by the other, free hand against it (pushAgainst;
// NOTES.md vrfiringrange_2026-10-01_12-12-28, 17-15-34): the model collision adds it to that hand next frame
// (view::handPress; the prop moved with it: held::viewPush), as it does a prop's in the other hand (held::drawnPush).
inline glm::vec3 (&weaponPressed())[2];
[[nodiscard]] grasp::Settings graspSettings(const Held& held, float rigUnit);
glm::mat4 rigPlacement(int hand, const glm::vec3& pos, const glm::vec3& handRot, bool mirrored, view::ViewEntity* ve);
bool      emptyHandSpheres(const hands::State& s, int hand, bool fist, za::Vector<glm::vec4>& out);
void      updateFist(const hands::State& s, int hand);
void      wristInfo_f();
void      powerupInfo_f();
void      updateGripFrame(const hands::State& s, int hand);

[[nodiscard]] int holsterStat(int h, int first); // (below, with the drawn holsters' order)

// Each drawn hand's index fingertip (view::drawnIndexTip: the gadget's side button), from its tracked place along its
// tracked turn's forward, right and up (units), and the frame it was drawn (host_framecount; -1 never).
struct IndexTip
{
    glm::vec3 local{0.f};
    int       frame{-1};
    glm::vec3 straight{0.f}; // vrmenu3: the tip with the finger fully extended (its curls 0), the same way
};
inline IndexTip (&indexTips())[2];
[[nodiscard]] glm::vec3 palmAt(int hand, const glm::vec3& pos, const glm::vec3& handRot, bool mirrored);
void                    moveDrawnHand(int              hand,
                                      bool             mirrored,
                                      const glm::vec3& frameRot,
                                      glm::vec3        p,
                                      glm::vec3        a,
                                      bool             mirror,
                                      glm::vec3&       pos,
                                      glm::vec3&       handRot);
[[nodiscard]] glm::vec3 helpingTurn(const glm::vec3& holderRot, int holder, int hand, int otherSlot, bool cup, const glm::vec3& spotAngles);
[[nodiscard]] bool groundHotspotZone(const entity_t& e, int slot, const weapons::Hotspot& h, glm::vec3& a, glm::vec3& b);
[[nodiscard]] float surfaceDistance(const entity_t& e, bool mirrored, const glm::vec3& p, float reach);
void                updateGroundSpots(const hands::State& s);
void                updateFreeSpots(const hands::State& s);

void drawHand(int              hand,
              const glm::vec3& pos,
              const glm::vec3& handRot,
              bool             mirrored,
              bool             hide,
              const Held&      held,
              const glm::mat4& motion);

// ---- A hand holding a ragdoll's limb (vr_ragdoll_grab; archive/ROUND21.md, "Hands on held ragdolls") ----
// The limb is held by a spring at the hand (vr_box3d.cpp): it lags the hand as it moves and sags under the body's
// weight, and the hand, drawn at its controller with its fingers in their fist, came off the limb. Drawn on the limb
// instead, where the hold has it (within vr_ragdoll_hand_stick of the controller), its fingers closed round the limb's
// mesh as round a carried prop's (the grasp: vr_grasp.cpp).

struct LimbHold
{
    int                 num{0};
    int                 part{-1};
    glm::vec3           pos{0.f};                 // the hand's place on the limb, as drawn (world)
    glm::quat           turn{1.f, 0.f, 0.f, 0.f}; // and its turn (the axes of the controller's angles there)
    const grasp::Shape* shape{nullptr};           // the limb's (its rest pose's triangles)
    glm::mat4           toWorld{1.f};             // drawn there
    bool tug{false};  // a tug-of-war's hold: the hand on the weapon in the limb's hand (box3d::RagdollHold)
    bool drag{false}; // a big prop dragged by its surface (box3d::PropDragHold; num the prop, part -1)
    bool kept{false}; // a limb held by flat-screen Grab / Pull, kept at the grab's arm (box3d::RagdollHold)
};
[[nodiscard]] bool limbHold(int hand, LimbHold& out);

// Whether the local player's `hand` holds a body: an enemy (the foe grab, the judo: foegrab::holding) or a ragdoll's
// limb or body, knocked down or dead, or its weapon in a tug (a listen server's: box3d::ragdollHold). No Ghost Holding
// Bodies hides its ghost; its index finger closes with the grip, as on a held prop (updateFingerFrames).
[[nodiscard]] bool holdsBody(int hand);

// A tug-of-war's hold (LimbHold::tug): where the hand took hold of the armed monster's weapon, on the weapon as drawn
// (the hold's point on the server, in the server's weapon's frame, put in the drawn weapon's: the client draws it on
// the ragdoll's drawn hand, vr_hitreact.cpp ragdollProps).
struct TugGrab
{
    int       prop{0};         // the weapon's entity
    glm::vec3 at{0.f};         // the grab, as drawn (world)
    glm::mat3 weaponTurn{1.f}; // the drawn weapon's axes
    float     drawnOff{0.f};   // units the drawn weapon is from the server's
};
[[nodiscard]] bool tugGrab(int hand, const LimbHold& limb, TugGrab& out);

// The hand drawn on its limb, eased on as it takes it and off as it lets go (limbEaseTime): the last offset kept.
struct LimbEase
{
    double    time{-1.0};
    float     blend{0.f};
    glm::vec3 offset{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    float     unclamped{0.f}; // degrees the limb has the hand turned (vr_ragdoll_hand_probe)
    // The palm rested on the limb's mesh (vr_ragdoll_hand_rest): the slide (world units, eased), and the palm's gap to
    // the mesh before it and after (units; negative: in it; 999 none near) for the probe.
    glm::vec3 rest{0.f};
    float     gapBefore{999.f}, gapAfter{999.f};
    glm::vec3 drawnPos{0.f}; // where the hand was drawn last (its controller's place moved; vr_ragdoll_hand_probe)
    // flatgrabhands: the hand laid on the held thing's surface (layOnSurface): its turn in the thing's frame (eased),
    // and whether it was laid last frame.
    glm::quat layLocal{1.f, 0.f, 0.f, 0.f};
    bool      laid{false};
    float layAxis{-1.f}; // (the probe) degrees between the grip channel and the limb's length as laid; -1: no length found
    // grabrepose: the laid hand's contact, re-found while the thing moves (reposeOnSurface, vr_flat_grab_repose): in
    // the thing's frame, its point and outward normal, and where the ease to it began (layEase 0..1 along it); when it
    // was last weighed (cl.time) and the thing's turn off the player's yaw then; a limb's grip channel's way along it
    // (the thing's frame; 0: none chosen); what it is on.
    glm::vec3 layAt{0.f}, layN{0.f}, layFromAt{0.f}, layFromN{0.f};
    float     layEase{1.f}, layEaseTime{0.2f}; // (the ease's length, s)
    double    layCheck{-1.0};
    glm::quat layThingRel{1.f, 0.f, 0.f, 0.f};
    glm::vec3 layAlong{0.f};
    int       layNum{0}, layPart{-1};
    bool      layHas{false};
    glm::vec3 layDrawnLocal{0.f}; // the laid hand's place last frame (the thing's frame), while layDrawnHas
    bool      layDrawnHas{false};
    bool      clamped{false}; // (the probe) the hand held short of where it is laid this frame (at the hold's farthest)
    bool layForce{false}; // (vr_flat_grab_repose_probe move) weighed next frame, the best other place taken whatever it saves
    // (vr_flat_grab_repose_probe, read and cleared by it) while laid and fully drawn on: frames, re-poses, the hand's
    // turn off its hold pose at most (degrees), its palm's facing away from the eyes at least and summed (dot), its
    // palm off the surface at most (cm, either way), a frame's move and turn of the hand on the thing at most (cm,
    // degrees); the hand's place and turn on the thing last frame.
    int       probeFrames{0}, probeMoves{0};
    float     probeWrist{0.f}, probePalm{2.f}, probeGap{0.f}, probeJump{0.f}, probeJumpTurn{0.f};
    double    probePalmSum{0.0};
    glm::vec3 probeLocal{0.f};
    glm::quat probeLocalTurn{1.f, 0.f, 0.f, 0.f};
    bool      probeHas{false};
};
inline LimbEase (&limbEase())[2];
// flathold3: the hold-arm probe (vr_hold_arm_probe; flatgrabthrow_test.sh): while a hand is drawn on a held limb or a dragged
// prop (LimbEase::blend > 0), every frame, how far its wrist was past its arm's reach (avatar::embedArmGapCm, last solved) and
// how far placeController pulled the drawn hand in to keep it on its arm (keepOnArm), at most since the last report.
struct HoldArmTrack
{
    bool  on{false};
    int   frames{0};
    float gapHi{0.f};    // cm
    int   pulled{0};     // frames the hand was pulled in
    float pulledHi{0.f}; // cm
    // flatdrag (his flat note 2026-11-27: "Hands/arms jitter/shake a lot when dragging a crate with H"): per hand, the drawn
    // hand's last places (world, and in the held thing's drawn frame) and frames; the most its place left a smooth path
    // (half its second difference: the middle of three frames off the line through its neighbours, cm) and the most it slid
    // on the held thing as drawn from one frame to the next (cm); `log` (vr_hold_arm_probe 2) prints each frame (holdjit:).
    bool  log{false};
    int   jitFrames{0};
    float jitHi{0.f};   // cm
    float jitSum{0.f};  // cm (the mean: jitSum / jitFrames)
    float slideHi{0.f}; // cm (only frames the hand reaches it, and the one before: not held back on its arm, keepOnArm)
    int   slideFrames{0};
    bool  lastOn[2]{false, false};
    glm::vec3 last[2][2]{};
    glm::vec3 lastLocal[2]{};
    int       lastFrame[2]{-10, -10};
    int       seen[2]{0, 0}; // consecutive frames recorded (2 or more: a second difference)
};
inline HoldArmTrack holdArmTrack; // seat-shared: a test's probe (vr_hold_arm_probe), filled and printed by one test
// A hand holding a blade in a body (vr_view_hands.cpp): each frame before the weapons, whether it holds one and, just off it, the ease
// (vr_embed_free_ease) the drawn hand and the weapon in it share: turned by `turn` about `pivot`, then moved by `offset`.
struct EmbedEase
{
    glm::vec3 pivot{0.f};
    glm::vec3 offset{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
};
void embedPinsReset();
void embedPinStep(const hands::State& s, int hand);
// holdpoint (c): each hand holding a gun stuck in a body by its handle has that gun's magazine box, and the other hand
// on it is on its magazine (vr_view_weapon.cpp; after the weapons are placed).
void embeddedMagazines();
// holdpoint (his VR notes vrtesthall_2026-12-03_01-12-45, 01-18-32): `hand` holding a blade in a body away from its
// handle (its pin not by its handle: the server's hold off its grip) records that weapon as one it takes anywhere on
// it, where it is drawn on it (twohand::recordGroundSpot): pulled out (QC VR_Embed_Free's weapongrabspot) it is carried
// there, not by its handle. False: it holds none so (updateGroundSpots goes on).
[[nodiscard]] bool embedPinGroundSpot(const hands::State& s, int hand);
// Each frame before embedPinStep: a held blade stuck in a body drawn smoothed (vr_embed_ragdoll_smooth_*), the hands on it with it.
void               embedSmoothStep();
[[nodiscard]] bool embedEase(int hand, EmbedEase& out);
// (view::embedPinLead's, view::embedPinSeen's, view::embedEasing's.)
[[nodiscard]] glm::vec3 embedPinLeadOf(int hand);
[[nodiscard]] glm::vec3 embedPinSeenOf(int hand);
[[nodiscard]] bool      embedPinEasingOf(int hand);
// (vr_embed_probe: the weapon as it would be placed without the ease, and as drawn.)
void embedEaseWeapon(int hand, const glm::vec3& pre, const glm::mat3& preTurn, const glm::vec3& drawn, const glm::mat3& drawnTurn);
void                    setupHand(const hands::State& s, int hand);
void                    drawHand(int              hand,
                                 const glm::vec3& pos,
                                 const glm::vec3& handRot,
                                 bool             mirrored,
                                 bool             hide,
                                 const Held&      held,
                                 const glm::mat4& motion);
[[nodiscard]] glm::mat3 entityTurn(const entity_t& e);
void                    placeFloating(const hands::State& s, posing::Session& ps);
void                    holdFloating(hands::State& s, const posing::Session& ps);
[[nodiscard]] int       holsterStat(int h, int first);
[[nodiscard]] glm::vec3 aliasAngles(const glm::vec3& fwd, const glm::vec3& up);

// The body's frame at a holster (turnHolster), made orthonormal: `out` away from the body, `up`, and `outwards`.
struct HolsterFrame
{
    glm::vec3 out, up, side;
};
[[nodiscard]] glm::vec3 inHolsterFrame(const HolsterFrame& f, const glm::vec3& v);

// What each holster drew last (vr_pose_check after posing in a holster): its frame and point, and the weapon in it.
struct HolsterSeen
{
    bool                 valid{false};
    bool                 floating{false};
    weapons::HolsterKind kind{weapons::HolsterKind::Hip};
    int                  slot{-1};
    glm::vec3            pivot{0.f};
    HolsterFrame         frame{};
    glm::vec3            weaponPos{0.f};
    glm::mat3            weaponTurn{1.f};
    glm::vec3 loops{0.f}; // the holster itself as drawn (its model's origin, the loops a gun hangs in), empty or not
    int       placed{-1}; // host_framecount when placed (-1: never)
};
inline HolsterSeen (&holsterSeen())[HolsterCount];

[[nodiscard]] avatar::HandPose drawnHand(const hands::State& s, int hand);
[[nodiscard]] avatar::HandPose handPoseOf(const view::ViewEntity& base, bool rig);
void                           gadgetTouches(const hands::State& s, bool posingNow);
void                           quadArcs(const hands::State& s);
void                           powerupInfo_f();
void                           wristInfo_f();

// vr_view.cpp's body pieces, shared with vr_view_body.cpp (the body, pauldrons, blood and weapon buttons).
// The build of the body drawn this frame (0 lean, 1 athletic, 2 brawny, 3 feminine; the wrist gadget's straps fit its
// bracer), and whether its forearms are bare (vr_body_bracers 0: straps and gadget fitted to the skin).
inline int&  drawnBuild();
inline bool& drawnBare();

// The light your body was last drawn in (view::bareLight, view::bareShade): with bare forearms the hands are drawn in
// it too (with bracers each hand samples its own light: the bracer's lip covers the wrist), so that the skin is lit
// alike on both sides of the wrist (each model's light, its direction and the light round it are otherwise sampled at
// its own place: the body's round the torso, a hand's round the hand).
struct BareLight
{
    int       frame{-1}; // host_framecount when the body's was kept (-1: never)
    glm::vec3 color{0.f};
    float     dir[4]{0.f, 0.f, 0.f, 0.f};
    float     ambient[6][4]{};
    glm::vec3 hand[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's own (vr_body_wrist_info)
};
inline BareLight& bareLit();

[[nodiscard]] const char* bodyModelName(int build, bool bare);
[[nodiscard]] bool        bareForearms();
[[nodiscard]] int         bareLitHand(const entity_t* e);
[[nodiscard]] int         armorWorn();
void                      showPlayerState(view::ViewEntity& ve, const hands::State& s);

// vr_view_body.cpp
// Pressing a weapon's button with the other hand's fingertip toggles its secondary ammo (old
// engine's VR_DoWpnButton, which sent keys bound to these impulses): impulse 42 (the off hand's weapon), 43 (the main
// hand's); the grappling gun's is the detach. Its front button (near the muzzle): 44, 45, the reel-in.
// Checked every frame (it was every 0.2 s: a fingertip coming at the button was first seen well inside its reach, often
// past its face, and refused as from behind: the author pressed it about once in a hundred).
struct ButtonState
{
    bool   hover{false};    // the other fingertip within reach of it (until it is buttonLeave units further out)
    double lastPress{-1.0}; // cl.time
};
constexpr float  buttonReach  = 2.7f; // units from the button's middle a fingertip presses it at
constexpr float  buttonLeave  = 0.5f; // and further out than that again it leaves it (no flicker at the edge)
constexpr double buttonRepeat = 0.2;  // seconds between two presses of a button at least
inline ButtonState (&buttonStates())[2];
inline ButtonState (&frontButtonStates())[2];
[[nodiscard]] glm::vec3 buttonFingertip(const hands::State& s, int hand);
[[nodiscard]] glm::vec3 buttonFace(const view::ViewEntity& button);
void                    setupBody(const hands::State& s);
void                    dripBlood(const hands::State& s);
void                    pressWeaponButtons(const hands::State& s);
void                    setupButton(int hand);
void                    setupFrontButton(int hand);
// (view::posePouchItems: yours and another player's, syncfix2)
int posePouchItemsIn(const view::ViewEntity& pouch,
                     bool                    placed,
                     int                     kind,
                     int                     count,
                     int                     kind2,
                     int                     count2,
                     view::ViewEntity (&out)[pouchitems::most]);

// split13: what the view draws of its player and keeps from frame to frame, each seat's (seat::Part::View): one
// shared set had each seat's pass draw over the other's (seat 2's view entities sent as seat 1's hands: seat 1's
// avatar held seat 2's gun in seat 2's view; the ammo screens queued once a frame by whichever seat came first).
// Reached through the accessors (the current seat's); one seat: seat 0's, as before.
// (mantle3) An armed hand drawn on a flat mantle's ledge this frame (mantleHeld): the controller's place and angles it
// is drawn at, its weapon placed in it there (setupWeapon) and the hand on the weapon (setupHand).
struct MantleHeld
{
    int       frame{-1};
    glm::vec3 pos{0.f}, rot{0.f};
};
struct SeatView
{
    MantleHeld    mantleHeld[2];
    float         fingerFrames[2][FingerCount]{};
    float         fingerBias[2][FingerCount]{};
    MagSlide      magSlides[2];
    SsgDrawn      ssgHands[2];
    RevolverDrawn rvHands[2];
    RevolverDrawn rvEmbedded[2]; // embedghost: a heavy revolver stuck in a body, held by the hand (setupRevolverParts)
    const entity_t* rvEmbeddedSource[2]{}; // its own entity, drawn in entities.rv* in its place this frame (its blood's key)
    RevolverDrawn rvWorld[maxWorldRevolvers]; // wpnstate: heavy revolvers lying about or stuck, swung out (setupWorldRevolvers)
    const entity_t* rvWorldSource[maxWorldRevolvers]{}; // their own entities, drawn in entities.rvWorld* in their place
    RevolverDrawn   rvHolsters[HolsterCount]; // wpnstate3: holstered heavy revolvers swung out (setupHolsterRevolvers)
    Entities        entities;
    // (mpsmooth) the player's origin the entities were set up from (VR_SetupViewEntities): view::netDrawnShift
    glm::vec3 drawnFrom{0.f};
    bool      drawnFromValid{false};
    bool      weaponCarried[2]{}; // the weapon in the hand is a gun carried by its foregrip (twohand::carriedWeapon)
    twohand::HeldAs drawnAs[2]{{glm::vec3{0.f}, glm::vec3{0.f}, true}, {glm::vec3{0.f}, glm::vec3{0.f}, false}};
    OncePerFrame    oncePerFrame;
    glm::vec3       carriedTip[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // a carried weapon's tip as drawn (setupWeapon)
    bool            carriedTipValid[2]{false, false};
    glm::vec3 carriedAngles[2]{glm::vec3{0.f},
                               glm::vec3{0.f}}; // and its entity's angles, the pitch negated (QC's thrown weapon's)
    glm::vec3 carriedInHand[2][2]{}; // and its handle and tip in the carrying hand's frame (view::carriedWeaponInHand)
    Morph     morphs[2];
    view::DrawnWeapon drawnWeapons[2];
    FlipHold          flipHolds[2];
    glm::mat3         wholeTurn[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    WorldHotspot      worldHotspots[2][weapons::maxHotspots];
    int               chosenGrip[2]{-1, -1}; // per holding hand: the grip hotspot the other hand holds, or last took
    int chosenGripSlot[2]{-1, -1}; // the weapon (slot) it is of: another weapon chooses afresh (its indices are another's)
    int magSpot[2]{-1, -1}; // per holding hand: the hotspot index its gun's attached magazine takes (setupWeapon), or -1
    RigHand     rigHands[2];
    GhostDrawn  ghostDrawn[2]; // splitfix3: each seat's own hands as drawn (was one for all: the last seat's)
    glm::vec3   weaponPressed[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    IndexTip    indexTips[2];
    LimbEase    limbEase[2];
    HolsterSeen holsterSeen[HolsterCount];
    int         drawnBuild = 1;
    bool        drawnBare  = false;
    BareLight   bareLit;
    ButtonState buttonStates[2];
    ButtonState frontButtonStates[2];
    double      fingerFramesTime = -1.0;
    SsgDrawn    ssgHolsters[HolsterCount];
    const entity_t* worldSsgSource[maxWorldSsgs]{}; // the lying gun each of entities.worldSsg* stands for (its blood's key)
    bool                   holsterLive[HolsterCount]{};
    qvr::view::PowerupLook powerupGlowState; // yours, as drawn this frame
    int pouchCounterFrame = -1; // the ammo pouch's counter queued in this frame (setupAmmoPouch: the view may be set up twice)
    bool ammoPouchPlaced = false; // the ammo pouch placed last frame, drawn or not (setupAmmoPouch; ammoPouchRounds)
    int  ammoPouchItems  = 0;     // the rounds placed in it (setupAmmoPouchItems: entities.ammoPouchItem's first)
    const entity_t* worldWeaponsNear[maxWorldWeapons]{}; // setupWorldWeapons' nearest, for their magazines (setupMagazines)
};
[[nodiscard]] SeatView& seatView();        // the current seat's (vr_view.cpp)
[[nodiscard]] SeatView& seatViewOf(int s); // seat s's (-1: the current seat's; sysseat: the server's code for a seat's player)
inline double& fingerFramesTime();
inline SsgDrawn (&ssgHolsters())[HolsterCount];
inline const entity_t* (&worldSsgSource())[maxWorldSsgs];
inline bool (&holsterLive())[HolsterCount];
inline qvr::view::PowerupLook& powerupGlowState();
inline int&                    pouchCounterFrame();
inline bool&                   ammoPouchPlaced();
inline int&                    ammoPouchItems();
inline const entity_t* (&worldWeaponsNear())[maxWorldWeapons];
inline float (&fingerFrames())[2][FingerCount]
{
    return seatView().fingerFrames;
}
inline float (&fingerBias())[2][FingerCount]
{
    return seatView().fingerBias;
}
inline MagSlide (&magSlides())[2]
{
    return seatView().magSlides;
}
inline SsgDrawn (&ssgHands())[2]
{
    return seatView().ssgHands;
}
inline RevolverDrawn (&rvHands())[2]
{
    return seatView().rvHands;
}
inline RevolverDrawn (&rvEmbedded())[2]
{
    return seatView().rvEmbedded;
}
inline const entity_t* (&rvEmbeddedSource())[2]
{
    return seatView().rvEmbeddedSource;
}
inline RevolverDrawn (&rvHolsters()) [HolsterCount]
{ return seatView().rvHolsters; } inline RevolverDrawn (&rvWorld()) [maxWorldRevolvers]
{ return seatView().rvWorld; } inline const entity_t* (&rvWorldSource()) [maxWorldRevolvers]
{ return seatView().rvWorldSource; } inline Entities& entities()
{
    return seatView().entities;
}
inline bool (&weaponCarried())[2]
{
    return seatView().weaponCarried;
}
inline twohand::HeldAs (&drawnAs())[2]
{
    return seatView().drawnAs;
}
inline OncePerFrame& oncePerFrame()
{
    return seatView().oncePerFrame;
}
inline glm::vec3 (&carriedTip())[2]
{
    return seatView().carriedTip;
}
inline bool (&carriedTipValid())[2]
{
    return seatView().carriedTipValid;
}
inline glm::vec3 (&carriedAngles())[2]
{
    return seatView().carriedAngles;
}
inline glm::vec3 (&carriedInHand())[2][2]
{
    return seatView().carriedInHand;
}
inline Morph (&morphs())[2]
{
    return seatView().morphs;
}
inline view::DrawnWeapon (&drawnWeapons())[2]
{
    return seatView().drawnWeapons;
}
inline FlipHold (&flipHolds())[2]
{
    return seatView().flipHolds;
}
inline glm::mat3 (&wholeTurn())[2]
{
    return seatView().wholeTurn;
}
inline WorldHotspot (&worldHotspots())[2][weapons::maxHotspots]
{
    return seatView().worldHotspots;
}
inline int (&chosenGrip())[2]
{
    return seatView().chosenGrip;
}
inline int (&chosenGripSlot())[2]
{
    return seatView().chosenGripSlot;
}
inline int (&magSpot())[2]
{
    return seatView().magSpot;
}
inline RigHand (&rigHands())[2]
{
    return seatView().rigHands;
}
inline GhostDrawn (&ghostDrawn())[2]
{
    return seatView().ghostDrawn;
}
inline glm::vec3 (&weaponPressed())[2]
{
    return seatView().weaponPressed;
}
inline IndexTip (&indexTips())[2]
{
    return seatView().indexTips;
}
inline LimbEase (&limbEase())[2]
{
    return seatView().limbEase;
}
inline HolsterSeen (&holsterSeen()) [HolsterCount] { return seatView().holsterSeen; } inline int& drawnBuild()
{
    return seatView().drawnBuild;
}
inline bool& drawnBare()
{
    return seatView().drawnBare;
}
inline BareLight& bareLit()
{
    return seatView().bareLit;
}
inline ButtonState (&buttonStates())[2]
{
    return seatView().buttonStates;
}
inline ButtonState (&frontButtonStates())[2]
{
    return seatView().frontButtonStates;
}
inline double& fingerFramesTime()
{
    return seatView().fingerFramesTime;
}
inline SsgDrawn (&ssgHolsters()) [HolsterCount]
{ return seatView().ssgHolsters; } inline const entity_t* (&worldSsgSource()) [maxWorldSsgs]
{ return seatView().worldSsgSource; } inline bool (&holsterLive()) [HolsterCount]
{ return seatView().holsterLive; } inline qvr::view::PowerupLook& powerupGlowState()
{
    return seatView().powerupGlowState;
}
inline int& pouchCounterFrame()
{
    return seatView().pouchCounterFrame;
}
inline bool& ammoPouchPlaced()
{
    return seatView().ammoPouchPlaced;
}
inline int& ammoPouchItems()
{
    return seatView().ammoPouchItems;
}
inline const entity_t* (&worldWeaponsNear()) [maxWorldWeapons] { return seatView().worldWeaponsNear; }
} // namespace view_detail

using namespace ::view_detail;

// Functions of qvr::view that one part defines and another calls.
namespace qvr::view
{
bool              ammoPouchCentre(glm::vec3& at);
[[nodiscard]] int ammoPouchItemCount(); // the rounds placed in the ammo pouch last frame (setupAmmoPouchItems)
glm::vec3         anchorPosition(const ViewEntity& ve, const char* anchor, const glm::vec3& extra);
glm::vec3 anchorPosition(const entity_t& e, bool mirrored, float zeroBlend, const char* anchor, const glm::vec3& extra);
// The same for a gun's ammo screen: moved with what it is mounted on (the nail pistol's slide: nailslide::screenShift).
glm::vec3 screenPosition(const ViewEntity& ve, const char* anchor, const glm::vec3& extra);
glm::vec3 screenPosition(const entity_t& e, bool mirrored, float zeroBlend, const char* anchor, const glm::vec3& extra);
const ViewEntity* find(const entity_t* e);
bool              modelLoadPort(const qmodel_t* model, float ssgOpen, glm::vec3& at, glm::vec3& axis, glm::vec3& face);
glm::vec3         modelPoint(const ViewEntity& ve, const glm::vec3& point);
bool              weaponFrame(const hands::State& s, int hand, WeaponFrame& out);
void              printDrawnAttachments(); // vr_attach_report
} // namespace qvr::view

// The engine hooks one part defines and another calls.
void controllerPreviewPose(const hands::State& s, int hand, glm::vec3& c, glm::mat3& b);
