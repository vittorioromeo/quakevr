#pragma once
#include "vr_modelmetadata.hpp"
#include "vr_ragdoll_fwd.hpp"
#include "vr_model_fwd.hpp"
namespace qvr::ragdoll
{
struct Bone;
}
#include "vr_region_shared.h"
#include <glm/fwd.hpp>
namespace qvr::agarms
{
struct Spec;
}
namespace hitreact_detail
{
using namespace qvr;
// The armed monsters' table (QC vr_armedmon.qc VR_AM_Row; docs/vr-port/ARMED_MONSTERS.md): the model it is drawn with
// (its gun's triangles dropped: Misc/quakevr/make_vrgrunt.py), its right hand's vertices (where the server puts its
// weapon's grip), its hidden gun's vertices (never a hand's) and their line (the carry's turn), its arms' bones.
struct VertRange
{
    int first;
    int last;
};
struct ArmedRig
{
    modelmeta::Id model;
    int           numVerts;
    int           rightHand[3];
    VertRange     gun[5];
    int           numGun;
    int           gunRear[2];
    int           gunMuzzle[2];
    int           gunTop;
    int           gunBottom;
    const char*   upperR;
    const char*   foreR;
    const char*   upperL;
    const char*   foreL;
    int   anchor; // vr_agarms: its chest's vertex the poses are placed from (QC vr_am_anchor; vr_agarms_info finds it)
    float torsoSides; // vr_agarms: its torso proxy's sides and back fitted from this share of the chest from the waist
    float twistShare; // ... the hand's twist about the forearm the forearm takes
    float wristMore;  // ... degrees its wrist bends past vr_agarms_wrist_most
    int poseKind{-1}; // the kind whose pose keys and grips it takes (-1: its own row's; AD's death guard agpose::adKnight, 4,
                      // the crossbow knight agpose::adCrossbow, 5: retarget2; his grips his own since unsharead)
    // Each hand's grip frame (right, left) carried from another row's model (-1: its own rest gun's turn, Spec::gunRot):
    // two rows sharing one body vertex for vertex and one pose kind (AD's death guard and crossbow knight) hold with one
    // frame per hand, so their shared grips and keys turn the same weapon the same way in either's hand (adrigs). Each
    // hand's frame from the rest pose where that hand truly holds a weapon: the right from the death guard's sword, the
    // left from the crossbow knight's crossbow front (the death guard's left hand hangs free: its sword's turn on it
    // was no grip, the shotgun's pump never taken). handTurn: that frame in this model's space (w x y z), as
    // vr_agarms_handframes prints it (the hand's vertices' rigid fit from that model's rest to this one's).
    int   handFrom[2]{-1, -1};
    float handTurn[2][4]{{1.f, 0.f, 0.f, 0.f}, {1.f, 0.f, 0.f, 0.f}};
    // Its arms' goals retargeted to another body's arms (agarms::Spec::refLu; adrigs2): each arm's (right, left) shoulder
    // in this model's rest space as the shared poses' fits put that body's (x y z), its upper arm's and forearm's lengths.
    // Zero lengths: none. AD's crossbow knight to the death guard's (its right forearm 7.9 in AD's mesh, his 11.1).
    float armsRef[2][5]{{0.f, 0.f, 0.f, 0.f, 0.f}, {0.f, 0.f, 0.f, 0.f, 0.f}};
    // vr_agarms: its torso proxy fitted from its own chest alone, its left and right radii at most this (units; 0: as
    // fitted). AD's crossbow knight (rigsolve3): its authored chest is twice as deep behind as in front (5.8, 2.7),
    // so agbody::of gave it the enforcer's power-pack rule (the derived rig's chest from its lower 0.4): a front of
    // 4.2 where its chest's front is 3.0 from the bone, and sides of 6.3 and 7.0, the right one 0.2 units from its
    // right shoulder joint with an upper arm 2.6 thick (every other armed rig keeps 2.3 to 8.9 there). Its weapon
    // arm's skin read as in the torso on nearly every key and its wrist was turned out of it, 0.6 to 1.4 units off
    // the pose key (67 of the Rig Studio's measures on his keys). The death guard, the same body vertex for vertex,
    // has sides of 3.0 and 4.0: the crossbow knight's at most the wider of those.
    float torsoWide{0.f};
};
extern const ArmedRig armedRigs[7];
// Where a bone is on the body, by its name (the seed tables': vr_ragdoll.cpp): the QC's positional parts
// (vr_region_shared.h), so a hit's part is its region.
enum class Region : za::U8
{
    Body = VR_REGION_BODY,
    Head = VR_REGION_HEAD,
    Arm  = VR_REGION_ARM,
    Leg  = VR_REGION_LEG
};

Region          regionOf(const ragdoll::Bone& b);
int             findBone(const ragdoll::Rig& rig, Region region, int parent);
int             chestOf(const ragdoll::Rig& rig);
int             boneNamed(const ragdoll::Rig& rig, const char* name);
glm::quat       frameRot(const glm::vec3& fw, const glm::vec3& upHint);
bool            specOf(const ArmedRig& a, const ragdoll::Rig& rig, const aliashdr_t* hdr, agarms::Spec& s);
int             armedPoseKind(const ArmedRig* a);
const ArmedRig* armedRigOf(const qmodel_t* model);
bool            isGunVertex(const ArmedRig& a, int v);
} // namespace hitreact_detail
