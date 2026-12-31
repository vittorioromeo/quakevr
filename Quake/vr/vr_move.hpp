// vr_move.hpp -- the VR block appended to clc_move (see vr_protocol.hpp).

#pragma once

#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "common.h"
#include "vr_bodyaction.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Vocabulary/Optional.hpp"


namespace qvr
{

struct VrHandMove
{
    glm::vec3 pos{0.f};      // world position
    glm::vec3 rot{0.f};      // angles (pitch, yaw, roll)
    glm::vec3 vel{0.f};      // metres / second (play space, turned with it; not the player's own motion)
    glm::vec3 throwVel{0.f}; // smoothed velocity used for throwing
    float     velMag{0.f};
    glm::vec3 angVel{0.f};     // radians / second, of the throw
    glm::vec3 throwFlick{0.f}; // metres / second: the part of throwVel the wrist's flick gives (throwing::Estimate::flick)
    glm::vec3 throwPos{0.f}; // world position the thrown object left the hand at
    float     throwAge{0.f}; // seconds since it left the hand
    glm::vec3 tracked{0.f};  // world position of the controller's own point: `pos` before the level held the drawn hand
                             // out of it (vr_handpose.cpp; the climbing grab takes a hold at either)
    glm::vec3 ownVel{0.f}; // as `vel`, the controller's own (hands::State::ownVel: in slow motion the slowed hand lags it)
};

// A hand as its client drew it (MP_PLAN.md, B2b): the jointed hand's entity (its place and turn after the palm's fit and the
// firing motion), its fingers' curls as posed (handrig::Pose: the grasp's wrap of what it holds included) and its thumb's
// turn, and the held weapon's model entity. The server passes it on in the avatar (QVR_SVC_AVATAR): other players draw
// that hand and weapon where this client drew them (vr_mpavatar.cpp), no solve of their own. Written compactly
// (writeDrawnHand): places in eighths of a unit from an origin, angles in 16 bits, curls in sixteenths of a frame.
struct VrDrawnHand
{
    static constexpr za::U8 handBit         = 1; // the jointed hand drawn
    static constexpr za::U8 handMirrorBit   = 2;
    static constexpr za::U8 weaponBit       = 4; // a weapon model drawn (weaponModel: its model_precache index)
    static constexpr za::U8 weaponMirrorBit = 8;
    // A bot's hand (the server's, B11 part 3): not drawn by a client but its controller (handOrigin, handAngles: QC's
    // handpos, handrot) and the weapon in it (weaponModel, weaponFrame), for the receiving client to place as it places
    // its own (view::solveHands). Written: the place, the turn, the model and the frame (11 B); with weaponBit the
    // weapon's place and turn as the server placed it (12 B more: view::placeHeld, drawn as is; bots3).
    static constexpr za::U8                      solveBit = 16;
    static constexpr int                         fingers = 5, joints = 3;
    za::U8                                       flags{0};
    glm::vec3                                    handOrigin{0.f}; // world
    glm::vec3                                    handAngles{0.f}; // the entity's (pitch as entities have it)
    za::Array<za::Array<float, joints>, fingers> curl{};          // curl frames, thumb .. little, knuckle first
    glm::quat                                    thumb{1.f, 0.f, 0.f, 0.f}; // the thumb's metacarpal turn
    za::U16                                      weaponModel{0};
    za::U8                                       weaponFrame{0};
    za::U8                                       weaponSkin{0};
    glm::vec3                                    weaponOrigin{0.f};
    glm::vec3                                    weaponAngles{0.f};
};

// Bytes of a hand written: flags, then the hand (24 B: place, turn, curls, thumb) and the weapon (16 B) if drawn.
void                      writeDrawnHand(sizebuf_t* buf, const VrDrawnHand& h, const glm::vec3& origin);
[[nodiscard]] VrDrawnHand readDrawnHand(const glm::vec3& origin);
// A curl as written (sixteenths of a frame, -8 .. 7.94): what the reader gets for `c`.
[[nodiscard]] float quantizedCurl(float c);

// How this client poses its body (vr_avatar.cpp's inputs beyond the head and hands): the torso's yaw
// (hands::State::bodyYaw), the head's height over the play space's floor and its learnt standing height (metres: the
// crouch, the legs' fit) and how sure a lean is. Multiplayer only (valid): the other players pose his body by it
// (MP_PLAN.md, B2d). Written as a byte (valid), then a 16-bit angle, two shorts (mm) and a byte (255ths): 8 B; then his
// body action (flatanimsync: the kick, the stomp, the leg sweep, the wall kick, as his own client poses them: a byte,
// 12 B more while one runs; vr_bodyaction.hpp).
struct VrBodyPose
{
    bool              valid{false};
    float             yaw{0.f};
    float             headHeight{0.f};
    float             standingHeight{0.f};
    float             leanHold{0.f};
    bodyaction::State action;
};
void                     writeBodyPose(sizebuf_t* buf, const VrBodyPose& p);
[[nodiscard]] VrBodyPose readBodyPose();

// The holsters as this client drew them last (view::netHolsters; MP_PLAN.md, B6b): each holster's point (body::Holster's
// order, world: QC's holsterpos for him on the server) and the weapon drawn in it, as the hands' (the others draw his
// holstered weapons as he does: his holster places, seated layout, Holstered poses). Multiplayer only (valid).
struct VrDrawnHolsters
{
    static constexpr int        count = 6;
    bool                        valid{false};
    za::Array<glm::vec3, count> at{};
    za::U8                      weapons{0};  // bit h: a weapon drawn in holster h
    za::U8                      mirrored{0}; // bit h: drawn mirrored (the left-hand holsters)
    za::Array<za::U16, count>   model{}; // view::gearModel's index (the view's own models: the server precaches none)
    za::Array<za::U8, count>    frame{};
    za::Array<za::U8, count>    skin{};
    za::Array<glm::vec3, count> origin{}; // world
    za::Array<glm::vec3, count> angles{};

    // Both the grab points and the visible weapons come from the last drawn frame.
    void translate(const glm::vec3& shift)
    {
        if (!valid)
            return;
        for (int i = 0; i < count; ++i)
        {
            at[i] += shift;
            if (weapons & (1 << i))
                origin[i] += shift;
        }
    }
};
// Written as a byte (valid), then, valid, the points (eighths from `origin`, 36 B) when `points`, the weapons' and the
// mirrored bytes and 16 B a drawn weapon (model, frame, skin, place, turn). Avatars (no points) use the
// transmitted body's yaw for the places and turns. Raw moves (points) retain world axes.
void writeDrawnHolsters(sizebuf_t* buf, const VrDrawnHolsters& h, const glm::vec3& origin, bool points, float bodyYaw = 0.f);
[[nodiscard]] VrDrawnHolsters readDrawnHolsters(const glm::vec3& origin, bool points, float bodyYaw = 0.f);

// A gun's look beyond its model, frame and skin (MP_PLAN.md, "Held weapons' state"): what the server has of it (QC's
// fields), drawn by the same code for this client's own guns (view::ownGunLook, from the stats) and another player's
// (his avatar: the server writes his, writeGunLook). Its revolver's crane and cylinder, the super shotgun broken open,
// its magazine in or out and the rounds it shows, the ammo screen's clip.
struct VrGunLook
{
    static constexpr za::U8 gunBit       = 1;  // a gun in that hand (the rest written)
    static constexpr za::U8 magsShownBit = 2;  // the guns' magazines drawn (immersive reloading, or flat-screen play)
    static constexpr za::U8 clipFullBit  = 4;  // no clips at all (the reload mode 0): drawn full
    static constexpr za::U8 magOutBit    = 8;  // its magazine sliding out (QC .vr_mag_out)
    static constexpr za::U8 ssgBreaksBit = 16; // the super shotgun breaks open (drawn open by its flag)
    static constexpr za::U8 revolverBit  = 32; // a heavy revolver's state follows (QC .vr_rv_hud nonzero)
    static constexpr za::U8 ammoByMagBit = 64; // its ammo follows the rounds loaded (ammomags): its ammo button not drawn
    za::U8             bits{0};
    za::U16            flags{0};      // QC's weaponflags (QVR_WPNFLAG_*: no magazine, broken open, its chambers...)
    za::U8             clip{0};       // the rounds in it (its record's wi_clip)
    za::U8             clipSize{0};   // its magazine's size (the ammo screen's warning colour)
    za::I32            revolver{0};   // QC .vr_rv_hud (vr_view.cpp setupRevolverParts: chambers, swung out, the rod)
    float              cylinder{0.f}; // QC .vr_rv_cyl, degrees (written in 256ths of a turn)
    za::U8             attach{0};     // its attachment (vr_attach.hpp Kind: its record's .wi_attach; 0 none)
    [[nodiscard]] bool has(za::U8 bit) const
    {
        return (bits & bit) != 0;
    }
};
// Written as the bits, then with a gun its flags, clip, clip size and attachment (5 B), with a revolver its state and turn (4 B).
void                    writeGunLook(sizebuf_t* buf, const VrGunLook& l);
[[nodiscard]] VrGunLook readGunLook();

// This client's torch as drawn (flashlight::netLamp; MP_PLAN.md, "Held weapons' state"): where it is (on the belt, in a
// hand, on a gun, at the head), its model shown or not, lit; the others draw it there and light its beam from its lens
// along its +x. Multiplayer only.
struct VrDrawnLamp
{
    // Independent of the hand slots: a thrown lighter can remain out after both hands fill.
    static constexpr za::U8 lighterBit = 8;
    static constexpr za::U8 burning = 16, loose = 32, main = 64;
    za::U8                  lid{}, size16{16};
    glm::vec3               lighterAt{};
    glm::quat               lighterRot{1.f, 0.f, 0.f, 0.f};
    float                   lighterScale() const
    {
        return size16 < 8 ? 0.5f : size16 > 32 ? 2.f : size16 / 16.f;
    }
    static constexpr za::U8 placedBit = 1; // placed (the rest written)
    static constexpr za::U8 shownBit  = 2; // its model drawn (flat-screen play hides it at the eyes)
    static constexpr za::U8 litBit    = 4; // lit (its reach follows)
    za::U8                  flags{0};
    glm::vec3               origin{0.f};             // world (the move: absolute; the avatar: from his entity's origin)
    glm::quat               rot{1.f, 0.f, 0.f, 0.f}; // its model's axes to the world (+x the beam)
    float                   range{0.f};              // the beam's reach, units
};
// Written as the flags, then placed its place (eighths from `origin`) and turn (16-bit x, y, z; w >= 0), lit its reach.
void                      writeDrawnLamp(sizebuf_t* buf, const VrDrawnLamp& l, const glm::vec3& origin);
[[nodiscard]] VrDrawnLamp readDrawnLamp(const glm::vec3& origin);

// A player's worn gear as his client drew it (syncfix, MP_PLAN.md "Sync audit": batch 2), drawn on his copy as he drew
// it (B6b's way for his holstered weapons): the holster sheaths (body::Holster's order: the hips' and the uppers'
// drawn), the wrist gadget and its two straps, the grenade pouch, the ammo pouch. A bot's (solveBit): none drawn by a
// client -- each client places its holstered weapons and sheaths on its body as drawn (mpavatar.cpp, solveBotGear).
struct VrDrawnGear
{
    static constexpr int        gadget = 6, strap = 7, pouch = 9, ammoPouch = 10;
    static constexpr int        count    = 11;
    static constexpr za::U16    solveBit = 0x8000; // in `shown`: a bot's, placed by each client
    za::U16                     shown{0};          // bit i: piece i drawn
    za::U16                     mirrored{0};       // bit i: drawn mirrored
    za::Array<za::U16, count>   model{};           // model_precache index
    za::Array<za::U8, count>    frame{};
    za::Array<za::U8, count>    skin{};
    za::Array<za::U8, count>    scale{};  // thirty-seconds (its size: Holster Setup's for a sheath)
    za::Array<glm::vec3, count> origin{}; // world (the avatar: from his entity's origin)
    za::Array<glm::vec3, count> angles{}; // entity_t's
    // Whether piece `i`'s place goes over the network (78). The sheaths' (before `gadget`) are worked out from the body
    // by each client, but a flat-screen player's hips' (2 and 3: body::LeftHip, RightHip): they ride his thighs.
    [[nodiscard]] static constexpr bool placed(int i, bool flat)
    {
        return i >= gadget || (flat && (i == 2 || i == 3));
    }
    // What the ammo pouch holds (syncfix2: the avatar only, the server's word: QC .vr_pouch_kind, .vr_pouch_count, what
    // your STAT_QVR_POUCHKIND and _POUCHCOUNT carry), its rounds drawn in his pouch by your pouch's code.
    za::U8 pouchKind{0};
    za::U8 pouchCount{0};
    za::U8 pouchKind2{0}; // (ammomags: its left half's, a gun's other kind: STAT_QVR_POUCHKIND2, _POUCHCOUNT2; 0 none)
    za::U8 pouchCount2{0};
    // The hand whose wrist wears the gadget (0 off, 1 main: VrMove::drawn's): the move sends the gadget and its straps
    // from that hand, the rest from the body (syncfix3: still while he walks or turns; the wire only).
    za::U8 wrist{0};
};
// Written as the shown and mirrored shorts, then each piece drawn: its model, frame, skin, scale, place (eighths from
// `origin`), turn (16-bit): 17 B a piece; the ammo pouch's kind and count after it when it is drawn (2 B; ammomags: its
// left half's kind and count, 2 B more). syncfix3: the wrist byte after the shorts, and each piece's place and turn from
// what wears it: the gadget and its straps from `hands[wrist]` (full basis, missing hand falls back to body),
// the rest from `origin` turned by `bodyYaw` (writer and reader the same values: the avatar's hands and body as they are written and read).
void writeDrawnGear(sizebuf_t* buf, const VrDrawnGear& g, const glm::vec3& origin, float bodyYaw, const VrDrawnHand* hands);
[[nodiscard]] VrDrawnGear readDrawnGear(const glm::vec3& origin, float bodyYaw, const VrDrawnHand* hands);

// Full extension relative to the moving player, before contact clips the drawn leg.
// A kick can start before its first pose or run with the avatar disabled.
struct VrKick
{
    static constexpr za::U8 active = 1, jump = 2, posed = 4;
    // Posed with a heading (upper nibble) carries a tracked foot instead.
    // hip encodes world velocity direction times 8 * strength. foot is
    // relative to the player's floor centre.
    // Only the horizontal component gains reach. Retain the old vertical
    // bound and limit horizontal range even for a fully stretched kick.
    static bool inReach(const glm::vec3& point)
    {
        const float xy = point.x * point.x + point.y * point.y;
        return point.z >= 0.f && xy <= 48.f * 48.f && xy / (1.25f * 1.25f) + point.z * point.z <= 48.f * 48.f;
    }
    static constexpr za::U8 sweepLeft = 8;
    enum class Kind
    {
        None,
        Posed,
        Strike,
        Invalid
    };
    Kind kind() const
    {
        if (flags & 0xf0)
            return (flags & (posed | active | jump)) == (posed | active) ? Kind::Strike : Kind::Invalid;
        return flags & posed ? Kind::Posed : Kind::None;
    }
    bool tracked() const
    {
        return kind() == Kind::Strike;
    }
    za::U8    flags{};
    glm::vec3 hip{0.f}, foot{0.f};
};

// The tracked legs as this client drew them, for the bodies that push things (vr_box3d_legs.cpp): each part a hull, its
// corners round its joint (hip, knee, ankle) in the part's own axes (forward, left, up along its bone), units, taken
// from the drawn mesh itself, unstretched (avatar::drawnLegs). The right leg's are the left's mirrored. The corners
// are a calibration. Only the revision and the moving parts go up with a move. The server restores
// the matching hulls before the usual bounds checks and physics, or ignores uncalibrated contacts.
struct VrLegs
{
    static constexpr int    parts    = 3; // thigh, shin, foot
    static constexpr int    corners  = 24;
    static constexpr za::U8 striking = 1 << (2 * parts); // in `shown`: a strike is on, whose blow does the pushing (the
                                                         // bodies stay out of it; the boots still press buttons)
    struct Part
    {
        glm::vec3 at{0.f}; // its joint, from the player's origin
        glm::quat rot{1.f, 0.f, 0.f, 0.f};
        float     length{1.f}; // how much longer it is drawn along its bone (the leg fit, Leg IK Stretch)
    };
    za::U8                               shown{0}; // bit side (0 left) * parts + part: that part pushes things
    za::Array<za::Array<Part, parts>, 2> part{};
    using Shape = za::Array<za::Array<glm::vec3, corners>, parts>;
    Shape              shape{};
    za::U16            revision{};
    [[nodiscard]] bool has(int side, int which) const
    {
        return (shown & (1 << (side * parts + which))) != 0;
    }
    // Whether the player moves this leg himself: of a leg the walk's animation has only the boot is sent.
    [[nodiscard]] bool own(int side) const
    {
        return has(side, 1) && has(side, 2);
    }
};

struct VrMove
{
    glm::vec3                headAngles{0.f}; // -> .v_viewangle (.v_angle carries the aim angles)
    float                    vrYaw{0.f};      // accumulated snap/smooth turn
    za::Array<VrHandMove, 2> hands;           // [0] off hand, [1] main hand
    glm::vec3                headVel{0.f};
    za::Array<glm::vec3, 2>  muzzlePos{glm::vec3{0.f}, glm::vec3{0.f}}; // [0] off hand, [1] main hand
    za::U8                   armStroke{};                               // 0 idle, 1 running, 2 alternating
    za::U16                  vrBits0{0};                                // QVR_VRBITS0_*
    glm::vec3                teleportTarget{0.f};
    za::Array<za::U8, 2>     hotspots{0, 0};     // QVR_HS_* for [0] off hand, [1] main hand
    glm::vec3                roomscaleMove{0.f}; // world units / second
    za::U8                   buttons{0};         // protocol::QVR_BUTTON_*
    za::U8                   sawCord{0};         // the chainsaws' cords (vr_chainsaw.cpp moveBits) -> .sawcord
    za::U8                   handDrop{0}; // a heavy weapon wrenched out of a hand (vr_weight.cpp dropBits) -> .handdrop
    za::U16 handSynth{0}; // the hands whose motion is synthesized, not for gestures (vr_handsource.cpp moveBits) -> .handsynth
    glm::vec3 origin{0.f};  // the player origin the client placed the hands from
    glm::vec3 headPos{0.f}; // the head (between the eyes), world
    // Where each hand's shots go (angles): its aim turned by the held weapon's Shot Pitch and Yaw (weapons::shotAngles);
    // -> .offshotrot, .shotrot (QC VRGetWeaponFireRot).
    za::Array<glm::vec3, 2> shotRot{glm::vec3{0.f}, glm::vec3{0.f}}; // [0] off hand, [1] main hand
    // Each held gun's loading port as drawn (immersive reloading; vr_view.cpp loadPorts; the hand's position when it
    // has none); -> .offloadportpos, .loadportpos (QC vr_reload.qc).
    za::Array<glm::vec3, 2> loadPort{glm::vec3{0.f}, glm::vec3{0.f}}; // [0] off hand, [1] main hand
    // And the way a round lies going in there (hands::State::loadPortAxis; zero: none); -> .offloadportaxis,
    // .loadportaxis.
    za::Array<glm::vec3, 2> loadPortAxis{glm::vec3{0.f}, glm::vec3{0.f}};
    // And the way its opening faces (hands::State::loadPortFace); -> .offloadportface, .loadportface.
    za::Array<glm::vec3, 2> loadPortFace{glm::vec3{0.f}, glm::vec3{0.f}};
    // Where each hand's projectile leaves from, from its muzzle in the shot's frame (forward, right, up; zero: the
    // muzzle): the AD crossbow's drawn bolt (adcrossbow::launchOffset); -> .offlaunchofs, .launchofs.
    za::Array<glm::vec3, 2> launchOfs{glm::vec3{0.f}, glm::vec3{0.f}};
    // The magazine attached to each hand's gun as drawn (hands::State::magBox: its middle, then its three half-axes;
    // all zero: none); -> .offmagbox*, .magbox* (QC vr_reload.qc: grips and hits on its whole shape).
    using Box = za::Array<glm::vec3, 4>;
    za::Array<Box, 2> magBox{};
    // Where the rounds stand in the ammo pouch, as placed (view::ammoPouchRounds: a box, its middle and half-axes, the
    // last up along the rounds; all zero: no pouch); -> .ammopouchpos, .ammopouchx/y/z (QC vr_reload.qc: pouch reloading).
    Box ammoPouch{};
    // The stealth AI's view of this player (QC vr_stealth.qc; vr_stealth.cpp): his flashlight's beam as his client lit
    // it (flashlight::beamNow; sent only while lit) and the light on him as his client measures it (stealth::lightAt:
    // his map's lightmaps and the dynamic lights he sees, his own lamp's aside; -1 unknown).
    bool lampLit{false};
    // The poses' time (hands::State::poseTime) modulo VR_POSE_CLOCK_WRAP s (a float's precision kept; -1 unknown) ->
    // .vr_posetime: the melee's speeds over the poses' own times (vr_melee.qc VR_Melee_Track, vr_legsweep.cpp).
    float     poseClock{-1.f};
    glm::vec3 lampLens{0.f};
    glm::vec3 lampDir{1.f, 0.f, 0.f};
    float     lampRange{0.f};
    float     lampCos{1.f};
    float     light{-1.f};
    // The hands as this client drew them last ([0] off, [1] main; view::netHands): for the other players (the avatar).
    za::Array<VrDrawnHand, 2> drawn;
    VrBodyPose                body;     // (multiplayer, with `drawn`)
    VrDrawnHolsters           holsters; // (multiplayer, with `drawn`: B6b)
    VrDrawnLamp               lamp;     // (multiplayer, with `drawn`: his torch as drawn, wpnsync)
    VrDrawnGear               gear;     // (multiplayer, with `drawn`: his worn gear as drawn, syncfix)
    // Flatscreen play: the button this client's hand is reaching for right now (flathandpress; vr_flatpress.cpp): its
    // edict (0: none) and the reaching hand (0 off, 1 main, -1 none). The server takes this as the truth for the body's
    // touch claims on the button (VR_FlatPressClaims), so the hand's own touch presses it and the body does not.
    int    pressButton{0};
    int    pressHand{-1};
    VrKick kick;
    VrLegs legs;
};

void writeVrMove(sizebuf_t* buf, const VrMove& move);

// The block, read whole (the message stays in step); none if any of its floats is not finite (NaN, infinity): the
// move is dropped, the client's previous one stands.
[[nodiscard]] za::Optional<VrMove> readVrMove();

} // namespace qvr
