// vr_held.hpp -- objects the local player carries (vr_carry.qc: ammo and health boxes, backpacks,
// gibs), drawn in the hand on the client.
//
// The server places a held object from the hand positions the client sent, and the client draws
// it where the server put it, interpolated: behind or ahead of the hand drawn this frame whenever
// the player moves or turns (and by the network's delay in multiplayer). So the local player's
// own held objects are drawn in the hand instead: the server tells which entity each hand holds
// (STAT_QVR_CARRYMAIN, STAT_QVR_CARRYOFF), the client takes its place in the hand when it first
// sees it held, and from then on draws it there, turning and moving with the hand at once. Let go,
// it eases back to where the server has it. Other players see the server's position.
//
// Also the drawn box of a model (with the networked scale and offset and the weapon scaling) and
// the angle conventions, shared with the rigid bodies (vr_rigid.cpp).

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"

#include "vr_throw.hpp"

namespace qvr
{
class SeatCtx;
}

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/InPlaceVector.hpp"

namespace qvr::hands
{
struct State;
} // namespace qvr::hands

namespace qvr::disarmhull
{
struct Hull;
}

namespace qvr::held
{

// Model axes (x forward, y left, z up) of an entity's angles as the renderer turns it: an alias
// model's pitch is inverted (R_EntityMatrix tilts the model's forward up for a positive pitch, view
// angles tilt it down), a brush model's not (R_DrawBrushModels inverts it once more). View angles
// (the hands) turn as a brush model.
[[nodiscard]] glm::mat3 axesFromAngles(const float* angles, bool brush);
void                    anglesFromAxes(const glm::mat3& m, float* out, bool brush);

// The box `model` is drawn in, in its axes, relative to the entity's origin, as vr_render.cpp
// transforms it: `scale` (the networked scale, an offset from 1) about `scaleOrigin`, the weapon
// scaling, then the model's own and `offset` (on raw vertices; brush models: before the scale).
void modelBox(const qmodel_t*  model,
              const glm::vec3& scale,
              const glm::vec3& scaleOrigin,
              const glm::vec3& offset,
              glm::vec3&       lo,
              glm::vec3&       hi);
// The same transform for one point of the model's own space (its bounds'): where it is drawn, in the entity's axes,
// relative to its origin (a rigid body's frame: vr_box3d.cpp syncPropRopes's rope ends).
[[nodiscard]] glm::vec3 drawnPoint(const qmodel_t*  model,
                                   const glm::vec3& scale,
                                   const glm::vec3& scaleOrigin,
                                   const glm::vec3& offset,
                                   const glm::vec3& point);

// The middle of client entity `num` as drawn.
[[nodiscard]] glm::vec3 drawnCentre(int num);

// Server side, as a hand grips `ent` (QC's carryfit, vr_carry.qc): how far to move it so that it
// sits against the curled fingers instead of sunk into the fist or held short of it
// (vr_held_surface_fit). It is moved along the way the palm faces (`palm`) until its drawn surface
// (the alias model's frame or the brush model's faces, turned with it) just touches the drawn fist
// (a measured height field round the grip at `hand`, in the gripping player's hand axes), plus
// vr_held_fit_gap and the model's vr_held_fit_gaps; the rest of where it was gripped is kept, so it
// can still be taken by any part. Zero if nothing of it is over the fist, or with the setting off.
// Client side: the entity the local player's `hand` (0 off, 1 main) holds, drawn in that hand this frame (0: none).
[[nodiscard]] int heldEntity(int hand);

// Client side: whether entity `num` is drawn in the local player's hands this frame (one hand's, or both's): where the
// tracked hands are, in his room's coordinates, not where the server has it (vr_portals.cpp: drawn through a teleporter
// the hand reaches through, as the hands and guns are).
[[nodiscard]] bool drawnInHands(int num);

// Client side: whether the local player's `hand` (0 off, 1 main) is empty, as QC's VRIsHandEmpty: no weapon (the fist)
// and carrying nothing (STAT_QVR_CARRYMAIN, STAT_QVR_CARRYOFF: a box, a gib, a torch), and not holding a ledge
// (climb::holding). What may grip a weapon's two-handed hotspots, take the carried gun's handle or the flashlight.
[[nodiscard]] bool handEmpty(int hand);

// The entity vr_debug_carry 2's trace follows while no hand holds anything (vr_gripscan's; 0: none).
void traceEntity(int num);

// Client side, for the weight (vr_weight.cpp): where the entity `hand` holds (heldEntity) sits in it, as drawn last
// frame: its origin and axes in the hand's frame (held::axesFromAngles of the hand's angles: forward, left, up), and
// whether both hands hold it (then `otherHand`: where the other hand holds it, in this hand's frame). The entity, or 0:
// none, or not placed yet.
[[nodiscard]] int placeInHand(int hand, glm::vec3& origin, glm::mat3& axes, bool& bothHands, glm::vec3& otherHand);

// Client side: the box client entity `num` is drawn in (its model's, with the networked scale and offset), in its axes
// relative to its origin. False: no alias or brush model.
bool drawnBox(int num, glm::vec3& lo, glm::vec3& hi);
// The entity `hand` holds as drawn now, and the box it is drawn in: its middle, its axes, half its size along each. 0:
// none, or one that bends (a jointed limb: its box is not where it is).
[[nodiscard]] int heldBox(int hand, glm::vec3& centre, glm::mat3& axes, glm::vec3& half);

// Stable inputs to the held outline, independent of the entity's world pose.
struct DrawnAs
{
    const qmodel_t* model{nullptr};
    glm::vec3       scale{0.f}, scaleOrigin{0.f}, offset{0.f};
    float           size{1.f};
    int             frame{0};
    bool            operator==(const DrawnAs&) const = default;
};
[[nodiscard]] bool drawnAs(int num, DrawnAs& out);

// The same thing's outermost points (at most 26: one each way out; a brush model's box's corners), in its axes relative
// to its origin; an alias model's in its first pose (a jointed limb's straight).
// `held`: those of the part of a jointed limb that is the entity, in the hand; else the same.
inline constexpr int outlineCapacity = 26;
using Outline                        = za::InPlaceVector<glm::vec3, outlineCapacity>;
void outerPoints(const DrawnAs& d, Outline& out, Outline& held);
bool outerPoints(const qmodel_t* model, const glm::vec3& scale, const glm::vec3& scaleOrigin, const glm::vec3& offset, Outline& out);

// The corners of the box round part `part` of a jointed limb's model at rest, drawn so. False: no such limb or part.
bool limbPartBox(const qmodel_t*  model,
                 const glm::vec3& scale,
                 const glm::vec3& scaleOrigin,
                 const glm::vec3& offset,
                 int              part,
                 Outline&         out);

// Client side: how much the hands, and a round and the gun, are drawn kept apart as the round `roundHand` holds (a
// shell, a magazine: view::heldRoundRef's point) comes to the loading port of the gun in the other hand: 1 well away,
// eased to 0 within vr_reload_collide_leniency's reach of it (MP B27: pushed apart there, the drawn round and the drawn
// port, the one the server tests it against, each moved off where the server has them). 1 if that hand holds no round.
[[nodiscard]] float roundPortEase(const hands::State& s, int roundHand);

// Client side: QVR_SVC_HELDPLACE, a remote server's places of what the local player's hands hold, in his hands (MP B27;
// the server's side: VR_WriteHeldPlaces). Drawn there from the first frame held, not taken from where the server had it
// and this frame's hand (the network's delay apart).
void parsePlaces(const SeatCtx& ctx);
// QVR_SVC_SKEWER_LOAD follows parsePlaces only while a blade has a load.
inline constexpr float  loadScale = 256.f;
void                    parseSkewerLoad();
[[nodiscard]] glm::vec3 skewerLoad(int hand);
[[nodiscard]] int       remoteSkewerGrip(int hand, glm::vec3& local);
[[nodiscard]] bool      remoteSkewerInReach(const hands::State& s, int hand);

// Client side: a prop held in both hands (vr_carry2h.hpp) is drawn from both, and each hand on its grip on it: `pos`
// and `angles`, the controller's pose of `hand`, are moved there (vr_view.cpp draws the hand from them); let go of, a
// hand eases back onto its controller. False (unchanged) otherwise.
bool drawnHand(int hand, glm::vec3& pos, glm::vec3& angles);

// Client side (archive/ROUND21.md, "Held props against weapons, monsters and walls"): the entity the local player's
// `hand` holds in it alone (not in both hands), drawn there this frame (0: none), and how far it and the hand are drawn
// moved off the hand's place by meeting the other hand's prop or weapon, the walls and the player's body
// (`drawnOffset`, units).
[[nodiscard]] int heldAlone(int hand, glm::vec3* drawnOffset = nullptr);

// Client side, for vr_embed_probe (vr_view_weapon.cpp, as the weapon in `hand` is drawn: `weapon`, its entity's rigid
// place in the world; `handPose`, the hand's pose it was drawn from): the most a gib skewered on that blade (QC
// vr_skewer.qc, in the hand) is drawn off its place on the drawn blade, cm (its place in the server's hand against its
// place in the drawn hand); -1 none.
[[nodiscard]] float skewerDrawnOff(int hand, const glm::mat4& weapon, const glm::mat4& handPose);

// Client side: how far the weapon in `hand` is drawn moved back, pressed against the prop in the other hand (units;
// the view moves the hand by it, with vr_model_collide's push: modelcollide::beginView).
[[nodiscard]] glm::vec3 drawnPush(int hand);

// Client side, the view (modelcollide::beginView): the prop `hand` holds alone drawn moved by `push` from where the
// hand has it this frame, with the hand (held out of a monster: vr_model_collide).
void viewPush(int hand, const glm::vec3& push);

// Client side, the view (vr_view.cpp; flatscreen play): each prop held in one hand moved with its
// hand from the hand it was placed on as the frame began (the game's, VR_RelinkHeld) onto `drawn`, the hand as the view
// draws it now (made again from the view, with its sway, bob and turn's lag: his note 2026-11-10, a force-grabbed prop
// bobbed and lagged or led the hand as the mouse turned). Before viewPush, which moves it on from there. The gibs
// skewered on a blade in a hand (skewerFrame) too, with vr_carry_local.
void followDrawnHands(const hands::State& drawn);
// The same for the prop held in `hand` alone, onto the hand drawn at (`pos`, `rot`) (reloadstudio2: flat play's procedural
// reload's free hand as finally drawn, carried on the drawn gun: the round rigid in it, as the Reload Studio's lock draws it).
void followHand(int hand, const glm::vec3& pos, const glm::vec3& rot);

// Client side: the throw estimate of `hand` (tracking clock `at`) holding a prop in both hands: the prop's own motion
// from both hands (throwing::estimateBothAt). `release`: the hand lets go now, of a prop held in both, or held in both
// until the other let go at most vr_throw_2h_window before (a two-handed throw); else the estimate as if let
// go now, while held in both. False: not held in both (the hand's own estimate stands).
bool bothHandsThrow(int hand, double at, bool release, throwing::Estimate& out);

[[nodiscard]] glm::vec3 surfaceFit(edict_t* ent, const glm::vec3& hand, const glm::vec3& palm, glm::vec3 forward, glm::vec3 up);

// Round 21, second pass: the distance (units) from `point` to the drawn surface of `ent` (its model as drawn: the
// networked scale and offset), its nearest point in `nearest`; -1 if it has no surface to measure.
[[nodiscard]] float surfaceDistance(edict_t* ent, const glm::vec3& point, glm::vec3* nearest = nullptr);

// Server side: the convex hull of `ent`'s drawn mesh's triangles (as surfaceDistance measures it), in its axes relative
// to its origin (forward, left, up): made once per mesh (vr_disarmhull.hpp: an armed humanoid's weapon's disarm
// volume). Null: no drawn surface.
[[nodiscard]] const disarmhull::Hull* drawnHull(edict_t* ent);

// Server side: `ent`'s drawn shape's long axis (drawnHull's two corners farthest apart: whichever way its model has
// it), in its axes relative to its origin: `back` and `front` its ends along that axis (front: further along its
// forward) through its corners' middle, `radius` their most off that line. An armed humanoid's held weapon's line (QC
// VR_AG_WeaponLine: weapondrawnpose 33-35; the parry's). False: no drawn surface.
bool drawnExtent(edict_t* ent, glm::vec3& back, glm::vec3& front, float& radius);

// The gap (units) between a fist's spheres (world: middle and radius) and `ent`'s drawn surface: the least of each
// sphere's distance less its radius; ZA_FLOAT_MAX when the fist's bounds are farther than `within` from the box it is
// drawn in (not measured), or when it has no surface to measure (`surface` false). Its mesh is made once (the model's
// frame as drawn, in its own space, with a box tree: every surface query here uses it); `stopAt`: done as soon as a
// sphere is that near (the gap returned is then at most it, not the least).
[[nodiscard]] float fistGap(edict_t* ent, const za::Vector<glm::vec4>& spheres, float within, bool& surface, float stopAt = -1e30f);

// vr_agrunt_grab_bench: fistGap's cost a call against `ent` (the old per-sphere re-posing, posed once a call, the
// cached mesh's tree exact, stopping at `allowed`), printed with each one's gap.
void benchFistGap(edict_t* ent, const za::Vector<glm::vec4>& spheres, float allowed, int calls);

// Server side: the corners of `ent`'s drawn surface (as surfaceDistance measures it: the alias model's current frame,
// the brush model's faces), in its axes relative to its origin, three a triangle; false if it has none (the rigid
// bodies' convex hulls, vr_box3d.cpp).
// With `part`, only that part's of a jointed cut-off limb (the one a hand holds: the rest swings).
[[nodiscard]] bool drawnVertices(edict_t* ent, za::Vector<glm::vec3>& out, int part = -1, int* own = nullptr);

// Server side: the mean of drawnVertices (its drawn shape's middle, in its axes relative to its origin), the same bit
// for bit, kept for each model, pose and drawn transform (the buried test: every rigid body that moves, every frame);
// false as drawnVertices. forgetDrawnCentres: a new world (its models may be others at the same addresses).
[[nodiscard]] bool drawnCentre(edict_t* ent, glm::vec3& out);
void               forgetDrawnCentres();

// Server side: where the point `p` of `ent`'s model (in the model's own space: its bounds', an alias model's vertices
// as scale * v + scale_origin) is drawn, in its axes relative to its origin (the weapon scaling, the networked scale
// and offset, as drawnVertices). `p` itself without a model.
[[nodiscard]] glm::vec3 drawnModelPoint(edict_t* ent, const glm::vec3& p);

// The vertices of alias model `model`'s first pose as the view draws a weapon with it (weapons::ModelTransform), in its
// entity's axes; `mirrored` (the off hand's): its y negated. False if it has none (a held weapon's hull, vr_box3d.cpp).
[[nodiscard]] bool modelVertices(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out);

// The same pose's triangles, three corners each (a held gun's convex pieces: vr_convex.hpp). False as modelVertices.
[[nodiscard]] bool modelTriangles(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out);

// The vertices of the magazine model `mag` (made in the magazine gun `gun`'s model space: magMountFor) seated
// in it, as the view draws it on a held `gun` (vr_view.cpp setMagazine: placed by the gun's ModelTransform), in the
// gun's entity's axes; `mirrored` (the off hand's): y negated. False without Quake vertices. Its seated magazine solid
// with the gun (vr_reload_mag_collide: the gun's body in Box3D).
[[nodiscard]] bool magazineVertices(const qmodel_t* gun, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out);

// Server side: the same on the gun `gun` lying about (its networked scale and offset, as drawnVertices).
[[nodiscard]] bool drawnMagazineVertices(edict_t* gun, const qmodel_t* mag, za::Vector<glm::vec3>& out);

// Server side: the vertices of attachment `kind` (vr_attach.hpp: the bayonet's model, frame 0, and its tip) on the gun `gun`
// lying about or flying, placed by its weapon's mount and the gun's drawn transform, in the gun entity's axes (as
// drawnMagazineVertices). False if it doesn't fit. Its Box3D body's attachment piece (vr_box3d_mesh.cpp fittedAttachment).
[[nodiscard]] bool drawnAttachmentVertices(edict_t* gun, int kind, za::Vector<glm::vec3>& out);

// propguns: how far (degrees) the parts of the gun `ent` (a prop: lying, thrown, stuck, carried as a prop) are open now,
// server side: a super shotgun broken open (QVR_WPNFLAG_SSG_OPEN), a heavy revolver whose record has its cylinder out
// (.wi_rv_open); view::gunParts' pose. 0: shut, or no parts.
[[nodiscard]] float propOpen(edict_t* ent);
// propguns: drawnVertices of the gun `ent` with its parts posed `open` degrees (view::gunParts: their models placed on
// the gun and drawn with its transform), three corners a triangle. False: no parts posed (shut, or a part's model
// missing): drawnVertices is its shape then.
[[nodiscard]] bool drawnPosedVertices(edict_t* ent, float open, za::Vector<glm::vec3>& out);
// propguns: a point `p` of the gun `ent`'s attachment mount space (its model's) moved with the part that carries the
// mount, posed `open` degrees (the open super shotgun's barrels); `p` itself when no part carries it.
[[nodiscard]] glm::vec3 posedMountPoint(const qmodel_t* gun, float open, const glm::vec3& p);

// Grab reach from the fist (archive/ROUND21.md, "Grab reach from the fist; two-handed detach; brushing fingers"): a hand takes
// hold of a box, backpack, gib, head or armour only if its fist touches the thing's drawn surface: the empty hand
// closed into a fist (the jointed hand's palm and curled fingers, as the grasp's spheres). Before, the hand's point (the
// move's handpos: the front top of the fist, 13.5 cm ahead of the palm's middle; an open hand's fingertips reach 6.6 cm
// past it) within 8 cm of the surface took it (a reach setting since removed): up to 8 cm from the fist, past the open fingertips.
//
// Client side, every frame (vr_view.cpp): `hand`'s fist (0 off, 1 main) as spheres (xyz the middle, w the radius, world
// units) in the hand's frame: relative to its place (the move's handpos) along the axes of its angles (handrot,
// axesFromAngles(..., true): forward, left, up). Empty: not known (no jointed hand model: a dedicated server).
void setFist(int hand, const za::Vector<glm::vec4>& spheres);

// The fist of `hand` (0 off, 1 main) at (`pos`, `angles`) in the world (empty if not known).
void fistInWorld(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out);

// The fist of `hand` (setFist's: the hand's frame, world units; empty: not known).
[[nodiscard]] const za::Vector<glm::vec4>& fist(int hand);

// Server: `player`'s fist of `hand` (MP_PLAN.md, B3) from his slot (setPlayerFist): a remote player's as his client
// sent it, this game's own player's put there by setFist while it hosts (B9); empty: not known.
[[nodiscard]] const za::Vector<glm::vec4>& fistOf(const edict_t* player, int hand);

// fistInWorld with `player`'s fist (fistOf).
void fistInWorld(const edict_t* player, int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out);

// Server: client slot `slot`'s fist of `hand` as his client posed it (vr_clientprefs.cpp's "vr_rig"; empty: forgotten).
void setPlayerFist(int slot, int hand, const za::Vector<glm::vec4>& spheres);

// Server: the touches a remote player's own fist made (grabTouch true), per client slot (vr_mp_prefs; mp_grab).
[[nodiscard]] int playerFistGrabs(int slot);

// What a fist found against a thing's drawn surface: the least gap (units) from a sphere of it to the surface
// (negative: sunk in), that sphere's middle and the surface's nearest point to it.
struct FistContact
{
    float     gap{0.f};
    int       sphere{-1};
    glm::vec3 from{0.f}, at{0.f};
};

// The gap between `spheres` (world) and `ent`'s drawn surface (its model as drawn: the networked scale and offset); a
// sphere with its middle inside the thing is sunk in (its gap negative). False if it has no surface to measure or
// nothing is within `reach` units of the fist's bounds (out.gap is then more than reach).
bool fistContact(edict_t* ent, const za::Vector<glm::vec4>& spheres, float reach, FistContact& out);

// Whether that gap is at most `allowed` units (negative: sunk in at least so far): the same answer as fistContact's gap
// with touchReach(allowed) as its reach, by the mesh's box tree, going no further than a yes or no needs. (The grab's
// question: each tick, for each hand by a thing.)
[[nodiscard]] bool  fistTouches(edict_t* ent, const za::Vector<glm::vec4>& spheres, float allowed);
[[nodiscard]] float touchReach(float allowed);

// vr_fistcontact_test [1: print the first misses]: fistContact's gap and inside test against a brute-force reference
// (every triangle's distance, the winding number) on every gun model the server has loaded, at points by its corners,
// edges and faces and with the main fist; and fistTouches' answer against fistContact's gap, on those and the loaded
// brush boxes (vr_fistcontact_test.cpp). Ends `fistcontact: N passed, M failed`.
void fistContactTest_f();

// Whether the world point `p` is within `margin` units of the box `ent`'s model is drawn in (turned with it).
[[nodiscard]] bool nearDrawn(edict_t* ent, const glm::vec3& p, float margin);

// Server side: whether `player`'s `hand` (0 off, 1 main) touches `ent` to take hold of it: its fist at the hand's
// place and angles (the move's) within vr_carry_grab_bias (cm, may be negative) plus `slack` (units) of its drawn
// surface. Without a fist (not known), the old test: the hand's point in the thing's box and within 8 cm of its
// surface. The probe is noted for vr_debug_carry (and printed at 2).
[[nodiscard]] bool grabTouch(edict_t* ent, edict_t* player, int hand, float slack = 0.f);

// vr_debug_carry: what a hand's touch test found (the server's), and drawn by the view (lines, this frame).
void noteCarryProbe(int                          hand,
                    edict_t*                     ent,
                    const glm::vec3&             at,
                    float                        distance,
                    const glm::vec3&             nearest,
                    float                        reach,
                    const za::Vector<glm::vec4>* fist     = nullptr,
                    int                          touching = -1);
void drawCarryProbes();

// vr_carry_check (a local game): for each hand holding something, how far the prop is drawn from where the server has
// it (its physical body: what hands and shots meet) and the gap between the drawn fist and the drawn prop, in cm
// (negative: sunk in); the worst of them on a last line.
void carryCheck_f();

// The last vr_carry_check's drawn fist gap for hand `h` (1 main, 0 off), in cm (negative: sunk in); 999 when that check
// found nothing held in it (the tests: vr_bayonet3_test.cpp reads it the frame after asking for a check).
[[nodiscard]] float lastCarryCheckGap(int h);
// bayonet7: the same check's drawn handle gap for a thing with a handle (grip::handleEnds): how far the drawn handle is
// from the drawn fist's grip channel point, in cm; 999 when nothing with a handle was held in it.
[[nodiscard]] float lastCarryCheckHandle(int h);

// vr_held_report (the tests: attach_test.sh): for each hand, what the server says it carries (STAT_QVR_CARRY*), the entity
// drawn in it last frame and whether it was (`held_report: off|main carried= ent= drawn= model= x_in_hand= inview=`): its
// model's +x in the hand (forward, left, up) and how many of its drawn box's corners were in the view last drawn.
void heldReport_f();

} // namespace qvr::held
