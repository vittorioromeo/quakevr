// vr_ragdoll.hpp -- ragdolls (experimental: the monsters vr_ragdoll.cpp has a rig for; archive/ROUND21.md, "Ragdolls"): a dead monster's body as a few
// jointed Box3D bodies (vr_box3d.cpp, "Ragdolls") with its mesh skinned to them.
//
// A Quake .mdl has no skeleton: only each frame's vertex positions. The rig is derived from them when it is first
// needed (rigFor), from the model's own file (nothing of it is written anywhere):
// - The vertices welded (the same place in every pose: the UV seams' copies) give the mesh's pieces; a piece that leaves
//   the body in the animations (the grunt's shotgun, which falls out of his hands as he dies) is a loose bone of its own.
// - The body's vertices are clustered by how they move: those that move together, rigidly, in all the poses (K-means of
//   rigid transforms, after James and Twigg, "Skinning mesh animations", 2005): each cluster's rigid transform per pose
//   (the best fit: Horn's quaternion method), each vertex to the neighbouring cluster whose transforms carry it best.
// - The clusters become the bones of the model's seed table (by the nearest seed point: pelvis, chest, head, upper and
//   lower arms and legs), then each vertex goes once more to the neighbouring bone that carries it best.
// - The joints (their places, kinds and limits) and the bones' capsules are the seed table's, in the rest pose's space.
// Each bone then has its rigid transform in every pose: the rest pose (0) to pose p.
//
// Drawn: a model made in memory from the .mdl ("<name>#rag", VR_SyntheticModel): its rest pose as a skeletal model
// (one bone per vertex, the bones' bind pose the rest pose itself), drawn through the renderer's skeletal path with
// the ragdoll's bodies as the bones' matrices (VR_AliasBonePoses). The client swaps the corpse's model for it while it
// draws a frame (a listen server's ragdolls: the server's bodies are read directly).

#pragma once

#include "vr_modelmetadata.hpp"
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "vr_model_fwd.hpp"
#include "vr_ragdoll_fwd.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"

#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::grasp
{
struct Triangle;
}
namespace qvr::ragdoll
{
namespace detail
{
inline constexpr float deg = 0.017453292f;
}

enum class Joint : za::U8
{
    Root,  // the pelvis: no joint
    Ball,  // a cone and a twist limit (spherical)
    Hinge, // one axis, a range (revolute): knees, elbows
    Loose  // its own body, joined to nothing (the grunt's shotgun)
};

struct Bone
{
    char                name[16]{};
    modelmeta::BoneRole role{modelmeta::BoneRole::Other};
    int                 parent{-1};
    Joint               joint{Joint::Root};
    // In the rest pose's model space (units): the joint with the parent (the root: its middle) and the far end.
    glm::vec3 pivot{0.f}, end{0.f};
    glm::vec3 hinge{0.f, 1.f, 0.f}; // Hinge: its axis, bending it turns the bone that way (rest space)
    float cone{0.f}, twist{0.f}; // Ball: the cone's half angle about the bone's rest direction, the twist either way (rad)
    float lower{0.f}, upper{0.f}; // Hinge: its range from the rest pose (rad)
    float capsule{0.f}; // a capsule from the pivot to the end of this radius (units) besides its hull; 0: none
    za::Vector<glm::vec3> points; // its vertices in the rest pose, each place once (its hull's)
    // The authored rig's joints (Rig::authored; vr_rig2.cpp): the joint's frame in the parent's rest space (frameA: a
    // ball's swing cone about its z, round its middle; a hinge's axis) and in its own (frameB), unlike the derived rigs'
    // one frame for both (ragpose::jointFrame); a ball's cone an ellipse, `cone` toward frameA's x, `coneY` toward its y.
    bool      framed{false};
    glm::quat frameA{1.f, 0.f, 0.f, 0.f}, frameB{1.f, 0.f, 0.f, 0.f};
    float     coneY{0.f};
    int       source{-1}; // a cut-off limb's rig (Rig::piece): the bone it is on the monster's own
};

// A vertex's bones and weights (the authored rig's blended skin: up to 4, summing to 1, the heaviest first).
struct VertWeights
{
    int    n{0};
    za::U8 bone[4]{};
    float  w[4]{};
};

struct Rig
{
    const qmodel_t*           model{nullptr};
    int                       numBones{0};
    za::Array<Bone, maxBones> bones;
    int                       numVerts{0}; // the .mdl's (hdr->numverts)
    za::Vector<za::U8>        vertBone;    // each .mdl vertex's bone
    za::Vector<za::U32> triBones; // the bones (bits) a triangle's corners are on, each set once: a limb cut of some bones
                                  // has triangles of its own only if one of these lies within them (vr_limbmodel.cpp)
    int                   numPoses{0};
    za::Vector<glm::quat> poseRot; // [pose * numBones + bone]: rest -> pose (model space, units)
    za::Vector<glm::vec3> posePos;
    za::Vector<za::U8>    poseHidden; // [pose * numBones + bone]: all its vertices at one point in that pose
    // The bone named "head" (its pivot the neck; the bones on it go with it when he is beheaded: archive/ROUND21.md,
    // "Decapitation"); -1 none.
    int head{-1};
    // The death animations' frames (first, last), from the seed table.
    int               deaths{0};
    za::Array<int, 4> deathFirst{}, deathLast{};
    // Its loose bone hidden in every ragdoll, whatever the frame (the player's axe and gun: SeedTable::looseWeapons).
    bool hideLoose{false};
    // Its loose pieces held in its hands: each welded to the forearm nearest it, knocked down (not the part nearest
    // in the rest pose: the death fury's left sword and the zombie knight's blade hang by its hip there).
    bool looseInHands{false};
    // Its loose pieces no triangle draws (bits): the gun of an armed monster's own model, cut out of it with its
    // vertices kept for the numbering (make_vrgrunt.py). Nothing there to hit, and no body beside its corpse.
    za::U32 undrawn{0u};
    // How the derivation went (vr_ragdoll_info).
    float  clusterRms{0.f}, boneRms{0.f};
    double deriveMs{0.0};
    // made from the authored rig (quakevr/rigs/<model>.rig2.txt; vr_rig2.cpp), its bones the authored rig's
    // in its order (its "weapon" a loose bone), each vertex on up to 4 (`weights`, by .mdl vertex; `vertBone` the
    // heaviest), drawn with its "<model>#rig2" skinned copy; the frames' fits to the weighted vertices.
    bool                    authored{false};
    za::Vector<VertWeights> weights;
    // A cut-off limb's (limbRigFor): some bones of its monster's rig, bone 0 the cut one's, drawn from the entity's own
    // place (its .frame the bone that is there) with its "#rag" copy, blended by `weights` where the monster's is.
    bool piece{false};
};

// rig2::resetGame (a rig file reloaded): the rigs made from the authored rigs handed out no more (kept: ragdolls point
// to them), made again from the files when next asked for.
void retireAuthored();

// A body's own proportions on an authored rig (a dead player's: his arms and shoulders as his avatar is drawn;
// vr_mpavatar.cpp dollRig, backlog1122c): each arm's upper arm and forearm `upper` and `fore` times as long (along
// the bone, its girth kept), each clavicle and everything on it moved by `shoulder` (rest units: forward, up, and out
// along the clavicle).
struct Proportions
{
    float     upper{1.f}, fore{1.f};
    glm::vec3 shoulder{0.f};
};
// `rig` in proportions `p`: a copy made once for each (rounded) set and kept like the rigs (ragdolls point to it);
// `rig` itself for the model's own proportions, a rig that is not authored, or one without the arms' bones by their
// names (clavicle_l, upperarm_l, forearm_l, hand_l and the _r ones).
[[nodiscard]] const Rig* proportioned(const Rig* rig, const Proportions& p);

// Whether `model` has a seed table (the grunt's; vr_ragdoll 1): cheap, by its name.
[[nodiscard]] bool eligible(const qmodel_t* model);

// A seed table's death endpoints, without deriving the rig (animation smoothing); none for a model (`hdr`) the table
// doesn't fit (another vertex count: a mod's replacement).
[[nodiscard]] bool deathBoundary(const qmodel_t* model, const aliashdr_t* hdr, int frame, bool first);

// The rig of `model`, derived on first use (tens of milliseconds) and kept: nullptr if it has none or the derivation
// failed (the model isn't the one the seed table was made for).
[[nodiscard]] const Rig* rigFor(qmodel_t* model);
// ... always the derived one (rigFor gives the authored rig's where a model has one: the enforcer's torso proxy is fitted on its derived chest).
[[nodiscard]] const Rig* derivedRigFor(qmodel_t* model);
// The rig of a cut-off limb's model ("<monster>.mdl#limb<bone>"; vr_limb_rig.cpp): null for any other model and for a
// limb that is one rigid piece (a head, a limb of one bone).
[[nodiscard]] const Rig* limbRigFor(qmodel_t* model);

// The rigs of `count` models made at once, on the game's thread pool (the map's start: rigFor's for each, faster).
void warmRigs(qmodel_t* const* models, int count);
#ifdef QVR_TRACY
void tracyPlots();
#endif

// Bone `b`'s transform from the rest pose to pose `pose` (the model's space, units): p' = rot * p + pos.
void bonePose(const Rig& rig, int pose, int b, glm::quat& rot, glm::vec3& pos);

// Whether bone `b`'s vertices are all at one point in pose `pose` (hidden in that frame: vr_monstermods.cpp's dropped
// guns).
[[nodiscard]] bool collapsed(const Rig& rig, int pose, int b);

// The bones cut off with the head (Rig::head and the bones on it: a rottweiler's jaw), a bit each; 0 if it has none.
[[nodiscard]] za::U32 headBones(const Rig& rig);

// Limb gore (archive/ROUND21.md, "Limb gore"): whether bone `b` is a joint a cut takes off: a Ball or Hinge joint that
// is not the torso (the root, "chest"); never a loose piece (the grunt's shotgun). The head is one (Decapitation's).
[[nodiscard]] bool limbJoint(const Rig& rig, int b);

// The bones a cut at `b` takes off: `b` and every bone on it (bits; a parent comes before its children).
[[nodiscard]] za::U32 limbBones(const Rig& rig, int b);

// The middle of the rest pose's vertices of bones `bones` (bits; model units): a cut-off limb's model is centred on it
// (vr_limbmodel.cpp), its gib placed by it.
[[nodiscard]] glm::vec3 limbMiddle(const Rig& rig, za::U32 bones);

// Where bone `b` is on the body, by its name (the seed tables' and the authored rigs'): a VR_REGION_* (vr_region_shared.h:
// head and jaw the head, thighs, shins, legs and feet the legs, upper arms, forearms and hands the arms, pelvis, spine,
// chest, neck and clavicles the body); VR_REGION_NONE for one whose name says none (a tail, a wing, a claw, a loose piece).
[[nodiscard]] int boneRegion(const Bone& b);

// The region of the triangle with .mdl vertices a, b, c (positional damage's struck part: QC PositionalPointRegion): the
// one its corners' bones (an authored rig's weights, a derived rig's one bone each) hold more than half of;
// VR_REGION_NONE if none does (a triangle across the shoulder's three parts) or a corner is no vertex of the rig's.
[[nodiscard]] int triangleRegion(const Rig& rig, int a, int b, int c);

// The nearest of bone `b`'s ancestors not in `cut` (bits; -1 none): where a cut-off bone's place goes.
[[nodiscard]] int uncutParent(const Rig& rig, int b, za::U32 cut);

// The pose a frame of the model shows (a framegroup's first).
[[nodiscard]] int poseOfFrame(const qmodel_t* model, int frame);

// Where `frame` is in the death animation it belongs to: 0 its first frame .. 1 its last; -1 not a death frame.
[[nodiscard]] float deathProgress(const Rig& rig, int frame);

// The last frame of the death animation `frame` belongs to; -1 not a death frame.
[[nodiscard]] int deathEnd(const Rig& rig, int frame);

// Two local hand bits per seat. Network packets keep their own two recipient bits.
constexpr int localHandMask(int seat, int hand)
{
    return 1 << (2 * seat + hand);
}

// Multiplayer (ragsync, vr_netragdoll.cpp; MP_PLAN.md, "Ragdolls and physics bodies in multiplayer"). serverPose: the
// server's ragdoll `num` as last published, for a remote client's snapshot: `time` its last real publish's (a
// republish, asleep, keeps it: an unchanged record, sent nothing). publishNet: a remote server's ragdoll on its client,
// drawn between two of its poses (times older.time <= newer.time) at the client's clock `clock` (the interpolation
// buffer's, as its entities).
struct NetPose
{
    const Rig*       rig{nullptr};
    int              bodies{0};
    za::U32          cut{0};
    bool             bleeds{false};
    float            scale{1.f};
    double           time{0.0};
    const glm::quat* rot{nullptr};
    const glm::vec3* pos{nullptr};
    // (ragsync2) The client's own hands holding it (1 the off hand, 2 the main) and where the server had them at that
    // pose (world units): his drawing led with his hands since, as the listen host's (vr_ragdoll_held_local).
    int       heldBy{0};
    glm::vec3 hand[2]{glm::vec3{0.f}, glm::vec3{0.f}};
};
#ifdef QVR_CLIENT_TU
void               attachLocalView();
void               resetViewModels();
void               unpublish(int num);
[[nodiscard]] bool published(int num); // present in this client's view
void               publishNet(int num, const NetPose& older, const NetPose& newer, double clock);
#endif

// The client, around a frame's drawing: the corpses that are ragdolls drawn with their skinned model
// (CL_RelinkEntities' end), and their own models put back before the server's messages are read (CL_ReadFromServer).
void swapModels();
void restoreModels();
// vr_ragdoll_draw_info: as the ragdolls are next drawn, each one's renderer data as its skinned copy beside its .mdl's.
void drawInfo_f();

// vr_knockdown_debug 2: entity `num`'s get-up as drawn followed from server time `from` to `until` (its motion frame by
// frame, then a line of it: the client's swapModels).
void watchGetup(int num, double from, double until);

// The model a swapped entity (a ragdoll drawn with its skinned model) has of its own (the .mdl: its triangles, its
// skin's layout); null if it isn't one.
[[nodiscard]] const qmodel_t* sourceModel(const entity_t* e);

// The skinning matrices (3x4 rows) of a swapped entity, its bone count; 0 if it isn't one. `serial` (optional): the
// matrices' pose serial, the same while they are (questopt5-10: never the same for others; 0: none).
[[nodiscard]] int bonePoses(const entity_t* e, const float** matrices, za::U32* serial = nullptr);
// The box round its drawn body (vr_ao.cpp: its occluder, as a monster's frame box is the .mdl's): its middle, its axes
// (along the body level, across it level, up) and half sizes (units, its limbs' thickness in); false if it isn't one.
[[nodiscard]] bool drawnBox(const entity_t* e, glm::vec3& centre, glm::vec3 axes[3], glm::vec3& half);
// Its drawn model matrix (VR_AliasPostTransform): a translation to where its bones are given from; false if it isn't one.
[[nodiscard]] bool drawMatrix(const entity_t* e, float matrix[16]);
// Its stumps' look for the alias shaders (InstanceData's Stump; StumpFlesh in shaders/alias/functions.glsl): out[0] its
// drawn cut bones (bits 0..23, a whole number; 0 none, or not a swapped entity), out[1] how far round their joints the
// cut's flesh reaches (units: their limbs' thickness at the cut).
void stumpLook(const entity_t* e, float out[4]);
// Same data for a replacement avatar, by corpse number. The returned rig names the joints in the mask.
const Rig* stumpLook(int num, float out[4]);

#ifdef QVR_CLIENT_TU
// A ragdoll's mesh as drawn now, in the world (units): its .mdl vertices skinned to its bodies (rigid: one bone each),
// and their normals (the rest pose's turned with them) if `normals`. False if edict `num` has no ragdoll published.
// `drawn`: as drawn this frame (between the steps, after the hands: the client's model collisions), else the latest
// step received by this client. With 'only', the outputs still use model vertex indices, but only
// the requested in-range slots are written. Use those slots alone, e.g. to fit a weapon to a hand.
bool skinnedVertices(int                    num,
                     za::Vector<glm::vec3>& out,
                     za::Vector<glm::vec3>* normals = nullptr,
                     bool                   drawn   = false,
                     const za::Vector<int>* only    = nullptr);
#endif

// vr_drawn_motion_test <frames> [<entity> | nearest | held]: the drawn motion of the nearest ragdoll's parts, of a prop
// (nearest: the loose prop nearest you; held: the one a hand carries) and of the hands over the next `frames` frames:
// how evenly each moves frame to frame (Debug > Tests; vr_fixed_frames_rate 90: a headset's frames).
void motionTest_f();
void limbDrawn_f(); // vr_limb_drawn

// A hand holding a limb (vr_view.cpp: its fingers closed round it). Part `part` of edict `num`'s ragdoll as it is drawn
// now (between its last two steps, moved with the holding hands: what is drawn this frame): p_world = rot * (scale *
// p_rest) + pos; its rig. False: none, or hidden.
bool drawnPart(int num, int part, glm::quat& rot, glm::vec3& pos, float& scale, const Rig** rig = nullptr);
// A cut-off limb (Rig::piece) as drawn now: part `part`'s place in part `root`'s space (units). False: not one.
bool piecePart(int num, int root, int part, glm::quat& rot, glm::vec3& pos);
// The model `e` has on the server, also while a skinned copy is drawn in its place (swapModels to restoreModels).
[[nodiscard]] qmodel_t* ownModel(const entity_t& e);
// (grasp::setBentMesh) Its triangles as it hangs now, in its own model's coordinates as an unbent model's are: what
// grasp::shapeOf and worldTriangles give for it, so every hand pose on a held piece has the mesh that is drawn. Made
// again (`serial` another) when it has bent 20 degrees since, or 4 and hangs still. False: not one.
bool pieceMesh(const entity_t& e, int& num, int& serial, const qmodel_t*& model, za::Vector<grasp::Triangle>* out);
// Whether ragdoll `num` bleeds as last published: a corpse's or a wounded one's (not one only shoved down).
[[nodiscard]] bool drawnBleeds(int num);
// A tug's held arm as drawn now (drawnPose's stretch; the local player's `hand`, QC's: 0 the off hand): the factor its
// arm is drawn longer by (1 none), the drawn held point's distance from the hold's target (your hand) with it and
// without it (units). False: no ragdoll.
bool drawnTugStretch(int num, int hand, float& factor, float& gap, float& gapWithout);
// Whether part `part` of edict `num`'s ragdoll is drawn with its body: false for a hidden bone (the gun he dropped) and
// a cut-off one (its vertices drawn at the neck), or no ragdoll (the blood streams' rebinding: vr_bloodstream.cpp).
[[nodiscard]] bool partShown(int num, int part);
// The .mdl's triangles with a corner on bone `bone` (its rest pose, model units: three points each), the limb a hand
// closes round (all its corners carried with that bone: across a joint, a little off where the next bone bends).
void boneTriangles(const Rig& rig, int bone, za::Vector<glm::vec3>& out);

// The death view (vr_deathview.cpp, Immersive): edict `num`'s ragdoll drawn without its head this frame (the camera is
// in it), 0 none. Set before the client's swapModels.
void hideHeadOf(int num);
// ... whether edict `num`'s is (a dead player's body drawn as his own: vr_mpavatar.cpp addDolls, headless too).
[[nodiscard]] bool headHidden(int num);

// vr_ragdoll_info: the rig of the nearest dead monster's model (or the grunt's), its bones and how it was derived.
void info_f();

// vr_ragdoll_rig_sweep: every seed table's model the game folders have, its rig derived: "N rigged, M failed, K absent"
// (each failure's own line before it).
void rigSweep_f();
void rigSpans_f(); // vr_ragdoll_rig_spans <model> [max]: triangles across unjoined bones
void rigHullsTest_f(); // vr_ragdoll_rig_hulls_test: no part of the armed enforcer's reaches into its cut-out pack (enfpack2)

} // namespace qvr::ragdoll
