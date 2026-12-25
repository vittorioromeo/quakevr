// vr_grip.hpp -- how a carried prop sits in the hand (Held Object Offsets' Grip, vr_props.inc; archive/ROUND21.md, "Held props:
// grip modes, live offsets, palm grip, torch handle").
//
// A prop is placed in the hand once, as the hand takes it (QC's carrygrip, vr_carry.qc VR_Carry_Start), by its Grip
// mode, from where it was when taken. A direct VR grab of a freeGrip uses the local surface under the
// fingers and the rotation as reached. Fixed/manual poses, catches and flat play keep their authored placement:
// - Where Taken (0): as it was (moved against the curled fingers: vr_held_surface_fit);
// - Fixed (1): the same place every time: its origin at Grip X/Y/Z, turned by Grip Pitch/Yaw/Roll;
// - In the Palm (2): a small thing (a rock, a half brick, a grenade) with its middle (its centre of mass) in the middle of
//   the palm, resting on it, the face of it nearest the palm flat on it, turned about the palm's normal as it was taken;
// - Along the Handle (3): a stick (a torch) with its handle through the fist: its long axis along the fist's grip
//   channel (at most Handle Tilt degrees off it, leaning as taken), held at the point of the handle the fist was at
//   (Handle From .. To), its head (its melee tip's end: a knife's blade; else its weight's: a torch's flame) towards the index
//   finger unless taken the other way round, its roll as taken.
// Then, in every mode but Fixed, the same six sliders are an offset on top: moved (X forward, Y left, Z up) and turned
// (Pitch up, Yaw left, Roll right) in the hand's frame, about where the hand holds it (the palm; In the Palm, its
// middle; Along the Handle, the grip channel), the left hand's mirrored.
//
// The place is kept (the server's: by entity) with what it was worked out from, so a change to any of the prop's settings
// (props::settingsGeneration) places it again at once, from where it was taken: the Held Object Offsets page's sliders
// and its Grip mode move what the hand holds while it holds it. The client draws the local player's held props from the
// server's place when it has it (a listen server: vr_held.cpp), in the same frame.
//
// The hand's frame is the move's: its place and the axes of its angles (held::axesFromAngles(handrot, true): x forward,
// y left, z up). A place in it: the model's origin, and its axes (as held::axesFromAngles of its angles).

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "edict.h"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Span.hpp"


namespace qvr::grip
{

enum class Mode : int
{
    WhereTaken = 0,
    Fixed      = 1,
    Palm       = 2,
    Handle     = 3,
};

struct Place
{
    glm::vec3 pos{0.f}; // the model's origin in the hand's frame
    glm::mat3 rot{1.f}; // its axes there
};

// Where the empty hand holds things, in its frame: the middle of the palm's side and the way the palm faces (towards
// what it holds), and the grip channel (grasp::gripChannel: where a handle lies in the half-closed fingers;
// `channelDir` from the little finger's side to the index's). Measured from the jointed hand as it is drawn
// (vr_view.cpp, every frame); without it (a dedicated server, another player) the default hand's.
struct HandFrame
{
    bool      measured{false};
    glm::vec3 palm{0.f};
    glm::vec3 palmNormal{0.f, 0.f, 1.f};
    glm::vec3 channelPoint{0.f};
    glm::vec3 channelDir{0.f, 0.f, 1.f};
    float     channelRadius{0.f};
};

// Client side, every frame: `hand`'s (0 off, 1 main) frame, measured (or not: `f.measured` false). Hosting, it goes
// into its own player's slot too (setPlayerFrame, clientprefs::ownSlot). ownFrame: the last one set.
[[nodiscard]] HandFrame defaultFrame(bool left);
void                    setHandFrame(int hand, const HandFrame& f);
[[nodiscard]] HandFrame ownFrame(int hand);
// The local player's measured frame of `hand`, or the default hand's (mirrored for the off hand when `left`).
[[nodiscard]] HandFrame handFrame(int hand, bool left, bool local);
// Server: `player`'s frame of `hand` as his client measured it (setPlayerFrame: a remote player's rig up, B3d; this
// game's own player's directly, B9), else the default hand's (mirrored when `left`).
[[nodiscard]] HandFrame handFrameOf(const edict_t* player, int hand, bool left);
// Server: the middle of what `player`'s closing `hand` closes round (its grip channel's), in the world.
[[nodiscard]] glm::vec3 fistPoint(edict_t* player, int hand);
// Server: client slot `slot`'s measured frame of `hand` (vr_clientprefs.cpp's "vr_rigframe"; `f.measured` false: none).
void setPlayerFrame(int slot, int hand, const HandFrame& f);

// The prop, as the grip sees it: its drawn box (its axes, relative to its origin), its drawn vertices (may be empty:
// then the box's corners), whether it is a brush model (its angles' pitch), and its model's settings slot.
struct Prop
{
    glm::vec3             lo{0.f}, hi{0.f};
    za::Vector<glm::vec3> vertices;
    int                   own{0}; // a jointed limb's: how many of them, the first, are its held part's (0: not one)
    bool                  brush{false};
    int                   slot{-1};
};

// What can lie in the hand of its drawn vertices: all of them, or a jointed limb's held part's.
[[nodiscard]] inline za::Span<const glm::vec3> heldVertices(const Prop& prop)
{
    return {prop.vertices.data(), prop.own > 0 ? static_cast<za::SizeT>(prop.own) : prop.vertices.size()};
}

// The place of `prop` in the hand for its settings now (`left`: the left hand's, mirrored), taken at `taken` (the place
// it had as the hand took it). `pivot`: where the offset turns it about (hand frame); `mode`: the settings' mode.
[[nodiscard]] Place place(const Prop&      prop,
                          const HandFrame& frame,
                          bool             left,
                          const Place&     taken,
                          Mode*            mode  = nullptr,
                          glm::vec3*       pivot = nullptr);

// The In the Palm place alone (no offset): `taken` moved and turned the least so that it rests in `frame`'s palm, its
// middle (`centre`, its axes) on the palm's normal through the palm's middle. For anything held in the palm (the hand
// grenades).
[[nodiscard]] Place palmPlace(const Prop& prop, const glm::vec3& centre, const HandFrame& frame, const Place& taken);

// Server side (QC's carrygrip, carryplace; vr_builtins.cpp).
// As `player`'s `hand` (0 off, 1 main; `left`: the left one) at `handAngles` takes `e`: its place in the hand, taken
// from where it is now (its angles, and `offset`: its origin in the hand, forward, right, up, as .carry_offset). Kept,
// its turn set (its angles now) and its origin's place in the hand returned (forward, right, up). `fit` false: no grip
// fit (vr_gripfit.hpp), the hand already on its drawn surface (a gib pulled off a blade as the hand held it there).
// `caught`: a force grab's catch; a thing with a handle (Handle From .. To) is taken by it however it flew in (its long
// axis along the grip channel, its head towards the index finger, its thinnest side on the palm), then placed by its grip.
// `torn`: a piece torn off a body by the hand: in the closed hand, however the pull had turned it (vr_foegrab_rip).
[[nodiscard]] glm::vec3 serverTake(
    edict_t*         e,
    edict_t*         player,
    int              hand,
    bool             left,
    const float*     handAngles,
    const glm::vec3& offset,
    bool             fit    = true,
    bool             caught = false,
    bool             torn   = false);
// Each frame it is held in one hand: its place in the hand (forward, right, up), placed again if its settings changed;
// its turn with the hand set (its angles). `offset`: .carry_offset as QC has it (kept if the grip has no place for it).
[[nodiscard]] glm::vec3 serverFrame(edict_t* e, const float* handAngles, const glm::vec3& offset);
// Held from where it is now (QC's carryangles at a regrip: the other hand let go of it, held in both): what it was
// taken at becomes where it is (its offset taken off), so that its settings still move it.
void serverKeep(edict_t* e, const float* handAngles, const glm::vec3& offset);
// A hand grenade just taken from the pouch (QC's carrypouch, after carrygrip): taken at a fixed place in the hand (its
// origin and axes the hand's, however the hand was turned), then turned on top of its grip by
// vr_grenade_pouch_hold_* (about its middle; mirrored for the left hand), placed again at once when they change, until a
// regrip. Its turn set (its angles now) and its origin's place returned (`offset` if it isn't held). `front`: a
// launcher's round just taken from the ammo pouch on the front of the belt (QC's carryfrontpouch: a rocket, a grenade, a
// multi-grenade or -rocket, a proximity grenade): whatever its grip, its middle in the grip channel, its long axis along
// the hand's forward, turned about its middle by vr_reload_front_hold_*.
[[nodiscard]] glm::vec3 serverFromPouch(edict_t* e, const float* handAngles, const glm::vec3& offset, bool front = false);
// The hand (0 off, 1 main) entity `num` was taken by (serverTake), -1 if none is kept for it.
[[nodiscard]] int serverHand(int num);
// Procedural grips, excluding manual poses, fixed placements and tiny pinches.
[[nodiscard]] int  longAxis(const Prop& prop);
[[nodiscard]] bool freeGrip(const Prop& prop);
// Origin in the hand for a direct grip, on the local surface under the fingers.
[[nodiscard]] glm::vec3 surfacePlace(const Prop& prop, const HandFrame& frame, const Place& taken);
// Wrist translation in hand space for a procedural grip. fitLimit on success is the remaining correction
// allowed against the collision hull, in world units (zero: already fitted to its drawn surface). `turn` (the grab's):
// the hand may turn too, to lie flat on it (gripfit::seat); its turn, in its own frame.
[[nodiscard]] bool palmShift(edict_t*     ent,
                             edict_t*     player,
                             int          hand,
                             const Place& current,
                             glm::vec3&   shift,
                             float*       fitLimit,
                             glm::mat3*   turn = nullptr);
// Hand-off: refresh the hand/frame before serverKeep records its new relative grip.
bool handOff(int num, edict_t* player, int hand, Place& current, const glm::mat3& recorded);
// Let go of by the other hand (before serverKeep): `num` stays where it is, `at` in this hand's frame, and goes to its place
// on this hand's palm, `rest`, as the hand moves (serverFrame), the drawn hand with it (handSlack): nothing moves by itself.
void slacken(int num, edict_t* player, const Place& at, const Place& rest);
// How far off its controller the hand that holds `num` is drawn, for that (its frame). False: not at all.
[[nodiscard]] bool handSlack(int num, glm::vec3& pos, glm::quat& turn);
void               forget(int num);
void               resetServer();

// Client side, a listen server: the place in the hand the server has for entity `num` (placed again first if the
// settings changed). False: none (not held, or a remote server).
[[nodiscard]] bool serverPlace(int num, Place& out);

// A thing with a handle (Handle From .. To set; `e` a server entity): its handle's two ends in its model's axes (from
// its origin), as a force grab's catch holds it (bayonet7's measure: vr_carry_check's handle gap). False: no handle.
[[nodiscard]] bool handleEnds(edict_t* e, glm::vec3& from, glm::vec3& to);
// The frame the server took entity `num` with (serverTake: the hand's frame as measured then). False: none kept.
[[nodiscard]] bool serverTakeFrame(int num, HandFrame& out);

// vr_gripscan (vr_gripscan_test.cpp): any thing put at a hand at random, for grip_scan_test.py.
void scanPlace_f();

} // namespace qvr::grip
