#include "vr_hitmodel.hpp"
// Authored and frame-derived ragdoll skeletons, shared by simulation and presentation.
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "modelgen.h"
#include "gl_model.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strncpy.hpp"
#include "Zancle/Math/Lround.hpp"
#include "vr_ragdoll.hpp"
#include "vr_arm_bindings.hpp"
#include "vr_rigpose.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_tracy.h"
#include "vr_diskcache.hpp"
#include "vr_jobs.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_local_events.hpp"
#include "vr_api_proto.h"
#include "vr_rigdata.hpp"
#include "vr_rig2.hpp"
#include "vr_asset_cache.hpp"
#include "vr_region_shared.h"
#include "vr_testkit.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"


using namespace qvr;

namespace qvr::ragdoll
{

// A rig's heap memory (mem::Cache's count).
[[nodiscard]] za::SizeT heldBytes(const Rig& r)
{
    za::SizeT n = mem::heldBytes(r.vertBone) + mem::heldBytes(r.triBones) + mem::heldBytes(r.poseRot) +
                  mem::heldBytes(r.posePos) + mem::heldBytes(r.poseHidden);
    for (const Bone& b : r.bones)
    {
        n += mem::heldBytes(b.points);
    }
    return n;
}

} // namespace qvr::ragdoll

namespace
{

using ragdoll::Bone;
using ragdoll::Joint;
using ragdoll::maxBones;
using ragdoll::Rig;
using ragdoll::detail::deg;

// A loose piece no bigger than this (units, its largest side) in the rest pose is a speck tucked away, hidden in the
// ragdoll (derive; the zombie's and the mummy's flesh 1.2-1.4, a weapon 25 or more).
constexpr float looseSpeck = 4.f;

// ----------------------------------------------------------------------------
// The seed tables: per model, its bones (where they are in the rest pose, pose 0) and joints. Numbers of ours (measured
// on the model, archive/ROUND21.md "Ragdolls"), not the model's.
//
// Decapitation (archive/ROUND21.md, "Decapitation"; vr_box3d.hpp ragdollCutLimb, Quake/game/vr_decap.cpp) comes with every table: its
// bone named "head" (Rig::head) is what a slash cuts off, its pivot the neck the stump is at, the bones on it (a
// rottweiler's jaw) go with it. A new monster's table gets it by naming its head "head", its pivot where the head meets
// the chest; QC's VR_Decap_HeadModel names its head gib (else none is thrown) and PositionalHead its head zone.

struct Seed
{
    const char* name;
    int         parent;
    Joint       joint;
    glm::vec3   centre;  // about where the bone's vertices are (the clusters go to the nearest)
    glm::vec3   pivot;   // the joint with the parent (the root: its middle)
    glm::vec3   end;     // the far end
    float       capsule; // a capsule pivot..end of this radius besides its hull (units; 0: none)
    float       cone;    // Ball: degrees
    float       twist;   // Ball: degrees either way
    float       flex;    // Hinge: how far it bends at most (degrees from straight)
    glm::vec3   hinge;   // Hinge: its axis when the rest pose is (nearly) straight; bending turns it that way
    bool keepHinge{false}; // Hinge: `hinge` is its axis whatever the rest pose's bend (a leg bent a little sideways at rest)
};

struct SeedTable
{
    modelmeta::Id model{};
    int           numVerts{}; // the model the table was made for (Quake VR's grunt): another one is not rigged
    const Seed*   seeds{};
    int           count{};
    int           deaths{};
    int           deathFirst[2]{}, deathLast[2]{};
    int clusters{18}; // the motion clusters (more than the bones: the seeds gather them); more for a rig whose 18 merge
                      // two of its bones (the fiend's right thigh and shin, rig.py's k)
    bool wholePieces{false}; // every piece but the body (welded meshes of their own) one bone's, the seed nearest its
                             // middle, and the clusters only the body's: the centroid's six legs, arms and pincers move
                             // so alike that the motion clusters mix them (rig.py's "wholepieces", "pN")
    bool looseWeapons{false}; // every piece but the body loose (one loose bone, hidden in the ragdoll: Rig::hideLoose):
                              // the player's axe and gun, in his hands or on his back by the frame (rig.py LOOSE_PIECES)
    bool loosePerPiece{false}; // each loose piece a loose bone of its own (not one for them all): the death fury's two
                               // swords, one in each hand, each welded to its own hand when knocked down
    bool looseKept{false};     // every piece but the body loose though no frame hides it: drawn and held (welded in its
                           // hand) while it lives, gone from its dead ragdoll (the zombie knight's blade: it drops it,
                           // and its falls are its knockdown's, no death frames to hide it in)
};

// Quake VR's grunt (quakevr/progs/soldier.mdl: 555 vertices, 120 frames). The rest pose: x forward, y left, z up; he
// crouches a little with the shotgun in both hands. Death frames 8-17 ($death1-10) and 18-28 ($deathc1-11).
constexpr Seed gruntSeeds[] = {
    {"pelvis", -1, Joint::Root, {-7.f, 0.f, 0.f}, {-5.5f, 0.f, -1.f}, {-4.7f, 0.9f, 4.8f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-1.f, 0.f, 12.f}, {-4.7f, 0.9f, 4.8f}, {2.7f, 0.6f, 17.7f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {5.f, 0.f, 21.f}, {2.7f, 0.6f, 17.7f}, {5.f, 0.f, 26.f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {1.6f, 8.8f, 9.6f}, {0.7f, 6.3f, 14.5f}, {3.5f, 10.1f, 4.2f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {9.9f, 6.f, 2.4f}, {3.5f, 10.1f, 4.2f}, {13.f, 6.f, 2.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {-0.4f, -9.7f, 12.1f}, {0.1f, -7.7f, 16.3f}, {0.2f, -10.8f, 7.f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {4.7f, -5.6f, 4.9f}, {0.2f, -10.8f, 7.f}, {7.5f, -3.5f, 5.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {-4.5f, 7.4f, -13.2f}, {-6.3f, 4.3f, -4.1f}, {-4.5f, 7.5f, -14.f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {-9.7f, 7.6f, -23.f}, {-4.5f, 7.5f, -14.f}, {-9.f, 7.5f, -19.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {3.1f, -6.7f, -10.5f}, {-4.5f, -5.3f, -1.5f}, {3.5f, -6.7f, -11.5f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {2.f, -7.2f, -23.f}, {3.5f, -6.7f, -11.5f}, {1.f, -7.f, -20.f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
};

// Quake VR's knight (quakevr/progs/knight.mdl: 655 vertices, 97 frames). The rest pose: x forward, y left, z up; his
// right leg forward, his sword arm bent forward (the sword in its hand), his left arm down at his side. His arms move
// as one piece from the shoulder to the wrist in all his frames (no elbow): an arm and a hand each. Measured on his
// frames (Misc/quakevr/ragdoll/knight_rig.py: the motion clusters, the joints' centres by least squares between the
// bones' motions). His sword is a piece of its own, collapsed in his death frames (he drops it: vr_monstermods.cpp): a
// loose bone, hidden in his ragdoll (as the grunt's shotgun). Death frames 76-85 ($death1-10) and 86-96 ($deathb1-11).
constexpr Seed knightSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {2.8f, 1.8f, 1.8f}, {2.8f, 1.8f, 1.f}, {2.3f, 1.4f, 7.f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {3.5f, 1.9f, 11.8f}, {2.3f, 1.4f, 7.f}, {4.3f, 1.4f, 16.f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {5.7f, 1.7f, 20.1f}, {4.3f, 1.4f, 16.f}, {6.f, 1.7f, 25.f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"arm_l", 1, Joint::Ball, {-2.3f, 12.4f, 8.8f}, {2.f, 10.2f, 13.f}, {-3.8f, 14.1f, 3.5f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"hand_l", 3, Joint::Ball, {-2.3f, 14.1f, 1.f}, {-3.8f, 14.1f, 3.5f}, {-2.5f, 14.5f, -1.6f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"arm_r", 1, Joint::Ball, {9.1f, -9.1f, 5.f}, {5.5f, -7.6f, 12.f}, {11.5f, -7.3f, 1.5f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"hand_r", 5, Joint::Ball, {10.1f, -7.2f, -0.1f}, {11.5f, -7.3f, 1.5f}, {10.3f, -6.5f, -4.5f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {2.6f, 6.8f, -10.1f}, {2.1f, 6.f, -1.5f}, {-1.f, 6.f, -16.3f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {-3.4f, 6.f, -20.1f}, {-1.f, 6.f, -16.3f}, {-4.f, 6.f, -21.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {7.1f, -2.6f, -6.4f}, {2.6f, -1.5f, -1.8f}, {10.8f, -2.2f, -12.2f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {9.3f, -2.2f, -18.6f}, {10.8f, -2.2f, -12.2f}, {10.5f, -2.3f, -21.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Quake VR's ogre (quakevr/progs/ogre.mdl: 497 vertices, 149 frames). The rest pose ($stand1): x forward, y left, z up;
// hunched, his left arm forward, his right arm back with the chainsaw. Measured on his frames
// (Misc/quakevr/ragdoll/rig.py ogre ogre_bones.json). His animation bends more than the others' (1.5 units rms with
// hands of their own, 1.8 without). His chainsaw is four pieces (one tied to his hand by a triangle with a repeated
// corner, which joins nothing), collapsed in his death frames (he drops it: vr_monstermods.cpp): the loose bone,
// hidden. Death frames 112-125 ($death1-14) and 126-135 ($bdeath1-10).
constexpr Seed ogreSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {0.4f, 0.4f, 6.2f}, {0.4f, 0.4f, 6.2f}, {2.f, -2.5f, 13.6f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {2.4f, -0.8f, 21.f}, {2.f, -2.5f, 13.6f}, {6.5f, -5.4f, 26.4f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {10.f, -6.9f, 31.4f}, {6.5f, -5.4f, 26.4f}, {13.4f, -8.5f, 36.4f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {11.2f, 13.2f, 19.f}, {10.4f, 7.5f, 24.4f}, {15.2f, 14.2f, 14.1f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {20.f, 16.3f, 4.4f}, {15.2f, 14.2f, 14.1f}, {25.1f, 13.5f, 1.4f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {28.7f, 12.5f, 3.8f}, {25.1f, 13.5f, 1.4f}, {32.3f, 11.5f, 6.3f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {-9.6f, -13.9f, 21.3f}, {-3.4f, -13.5f, 24.2f}, {-14.f, -17.2f, 17.2f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {-18.1f, -16.1f, 14.7f}, {-14.f, -17.2f, 17.2f}, {-25.6f, -16.4f, 8.4f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {-27.3f, -16.6f, 5.7f}, {-25.6f, -16.4f, 8.4f}, {-28.9f, -16.9f, 3.f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {10.2f, 5.2f, -0.6f}, {5.5f, 4.2f, 3.4f}, {14.8f, 2.8f, -6.f}, 4.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {14.2f, 7.3f, -14.5f}, {14.8f, 2.8f, -6.f}, {13.9f, 10.2f, -20.f}, 4.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {-5.1f, -7.1f, -5.f}, {-4.3f, -3.9f, 1.9f}, {-4.6f, -11.2f, -9.9f}, 4.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {-10.1f, -8.7f, -16.4f}, {-4.6f, -11.2f, -9.9f}, {-13.2f, -7.3f, -20.f}, 4.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Quake VR's enforcer (quakevr/progs/enforcer.mdl: 479 vertices, 108 frames). The rest pose ($stand1): x forward, y left,
// z up; upright, his laser rifle in both hands before him, a pack on his back (on his chest bone). As the grunt's, his
// legs' long triangles have no vertices of their own: a thigh's bone is its knee's ring, a shin's its boot. Measured on
// his frames (Misc/quakevr/ragdoll/rig.py enforcer enforcer_bones.json): 0.97 units rms. His knees (rig.py's 'knee') at
// the ring's lower edge the shin's triangles hang from, z -11.6 (the motions' fit put them at the boot's top, -18: his
// shin stretches 8-12.6 units in his frames, so his ragdoll bent at the ankle); his shins down to the ankle, a hinge
// across him (keepHinge: they lean back and out a little at rest). His rifle is collapsed in his
// death frames (he drops it: vr_monstermods.cpp, vr_enemyguns.qc): the loose bone, hidden.
// Death frames 41-54 ($death1-14) and 55-65 ($fdeath1-11).
constexpr Seed enforcerSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-4.4f, -0.5f, 2.3f}, {-4.4f, -0.5f, 2.3f}, {-5.7f, 1.7f, 6.f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-11.2f, -1.2f, 18.7f}, {-5.7f, 1.7f, 6.f}, {-5.9f, -1.5f, 25.4f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {-2.2f, -1.2f, 28.f}, {-5.9f, -1.5f, 25.4f}, {1.5f, -0.9f, 30.6f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-5.9f, 12.2f, 21.7f}, {-5.9f, 7.2f, 22.8f}, {-5.1f, 13.7f, 14.5f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {2.2f, 13.3f, 13.3f}, {-5.1f, 13.7f, 14.5f}, {9.6f, 12.8f, 12.1f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {-4.3f, -14.6f, 19.4f}, {-6.2f, -11.3f, 21.8f}, {-1.6f, -17.8f, 15.2f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {2.f, -11.4f, 13.f}, {-1.6f, -17.8f, 15.2f}, {5.7f, -5.1f, 10.7f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {-2.4f, 5.8f, -9.2f}, {-4.f, 4.5f, -3.5f}, {-3.8f, 6.7f, -11.6f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {-3.3f, 8.f, -22.3f}, {-3.8f, 6.7f, -11.6f}, {-6.6f, 7.4f, -21.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}, true},
    {"thigh_r", 0, Joint::Ball, {-3.f, -7.3f, -9.3f}, {-3.1f, -7.8f, -3.7f}, {-4.4f, -8.3f, -11.5f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {-4.6f, -9.6f, -22.3f}, {-4.4f, -8.3f, -11.5f}, {-7.8f, -8.8f, -21.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}, true},
    // clang-format on
};

// Quake VR's hell knight, the death knight (quakevr/progs/hknight.mdl: 538 vertices, 167 frames). The rest pose
// ($stand1): x forward, y left, z up; upright, his sword in his right hand. A thigh's bone is the hip's piece, a shin's
// the knee's, a foot's the boot (long triangles between them); his right hand is a bone of its own, his left on its
// forearm. Measured on his frames (Misc/quakevr/ragdoll/rig.py hknight hknight_bones.json): 1.29 units rms (his
// pauldrons move as neither his chest nor his arms: 2.5 on the left arm). His blade and its guard are collapsed in his
// death frames (he drops the sword: vr_monstermods.cpp): the loose bone, hidden.
// Death frames 42-53 ($death1-12) and 54-62 ($deathc1-9).
constexpr Seed hknightSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-0.3f, -0.3f, 10.2f}, {-0.3f, -0.3f, 10.2f}, {1.f, 0.5f, 12.6f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {0.4f, 0.2f, 19.9f}, {1.f, 0.5f, 12.6f}, {3.9f, 0.7f, 27.6f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {8.7f, -0.9f, 31.7f}, {3.9f, 0.7f, 27.6f}, {13.5f, -2.4f, 35.8f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {1.9f, 10.4f, 26.2f}, {1.9f, 5.1f, 27.f}, {-1.4f, 10.2f, 19.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {2.3f, 13.9f, 13.f}, {-1.4f, 10.2f, 19.3f}, {6.1f, 17.5f, 6.6f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {2.3f, -11.5f, 27.2f}, {1.1f, -4.1f, 24.3f}, {0.6f, -12.5f, 21.9f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {-2.4f, -15.2f, 16.1f}, {0.6f, -12.5f, 21.9f}, {3.1f, -18.3f, 11.3f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 6, Joint::Ball, {5.3f, -19.9f, 9.8f}, {3.1f, -18.3f, 11.3f}, {7.5f, -21.6f, 8.3f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {1.6f, 5.7f, 2.1f}, {0.f, 3.4f, 6.5f}, {6.3f, 6.4f, -8.1f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 8, Joint::Hinge, {4.5f, 8.9f, -9.7f}, {6.3f, 6.4f, -8.1f}, {0.9f, 11.5f, -20.2f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_l", 9, Joint::Ball, {3.4f, 11.8f, -21.8f}, {0.9f, 11.5f, -20.2f}, {5.9f, 12.2f, -23.5f}, 0.f, 35.f, 15.f, 0.f, {}},
    {"thigh_r", 0, Joint::Ball, {1.5f, -6.1f, 2.f}, {-0.2f, -3.9f, 7.1f}, {5.9f, -7.7f, -7.2f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {4.8f, -8.6f, -9.8f}, {5.9f, -7.7f, -7.2f}, {1.2f, -9.3f, -21.6f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_r", 12, Joint::Ball, {3.9f, -11.f, -22.f}, {1.2f, -9.3f, -21.6f}, {6.6f, -12.7f, -22.4f}, 0.f, 35.f, 15.f, 0.f, {}},
    // clang-format on
};

// Quake VR's rottweiler (quakevr/progs/dog.mdl: 655 vertices, 86 frames, numbered: id's order). The rest pose
// ($attack1): x forward, y left, z up; lunging, his mouth open. A quadruped: the pelvis (the hips and the back) the
// root, the chest (shoulders and ribs) on it by the spine (a ball, 30/20), the head on the chest by the neck, his jaw
// on the head (a hinge that only opens, 40 degrees at most), the tail on the pelvis; each leg an upper part (a ball at
// the shoulder or the hip, 60/20) and a lower one: a hinge across him (keepHinge: his legs lean a little sideways), the
// forearm folding forward (140 degrees: lying, his forearms on the ground before him), the shin backward (120).
// Measured on his frames (Misc/quakevr/ragdoll/rig.py dog dog_bones.json): 0.62 units rms. He holds nothing. Death
// frames 8-16 ($death1-9) and 17-25 ($deathb1-9).
constexpr Seed dogSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-8.5f, -0.1f, -0.6f}, {-8.5f, -0.1f, -0.6f}, {1.8f, 0.f, 0.6f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {8.8f, -1.1f, -3.2f}, {1.8f, 0.f, 0.6f}, {15.6f, 0.2f, -2.3f}, 0.f, 30.f, 20.f, 0.f, {}},
    {"head", 1, Joint::Ball, {23.6f, -0.1f, 0.5f}, {15.6f, 0.2f, -2.3f}, {31.5f, -0.4f, 3.3f}, 0.f, 50.f, 40.f, 0.f, {}},
    {"jaw", 2, Joint::Hinge, {26.7f, -0.4f, -3.6f}, {21.3f, -0.5f, -2.7f}, {32.1f, -0.4f, -4.4f}, 0.f, 0.f, 0.f, 40.f, {0.f, 1.f, 0.f}},
    {"upperleg_fl", 1, Joint::Ball, {8.4f, 8.6f, -7.1f}, {9.3f, 4.6f, -1.4f}, {6.7f, 10.6f, -13.6f}, 2.f, 60.f, 20.f, 0.f, {}},
    {"lowerleg_fl", 4, Joint::Hinge, {11.5f, 9.7f, -19.8f}, {6.7f, 10.6f, -13.6f}, {13.7f, 9.3f, -22.6f}, 1.6f, 0.f, 0.f, 140.f, {0.f, -1.f, 0.f}, true},
    {"upperleg_fr", 1, Joint::Ball, {14.7f, -7.5f, -11.5f}, {10.7f, -6.f, -3.8f}, {18.f, -6.f, -18.f}, 2.f, 60.f, 20.f, 0.f, {}},
    {"lowerleg_fr", 6, Joint::Hinge, {24.3f, -8.8f, -22.6f}, {18.f, -6.f, -18.f}, {23.9f, -8.6f, -22.3f}, 1.6f, 0.f, 0.f, 140.f, {0.f, -1.f, 0.f}, true},
    {"thigh_bl", 0, Joint::Ball, {-6.3f, 7.2f, -8.6f}, {-9.8f, 6.f, -0.9f}, {-7.3f, 7.5f, -14.9f}, 2.5f, 60.f, 20.f, 0.f, {}},
    {"shin_bl", 8, Joint::Hinge, {-6.8f, 6.3f, -20.4f}, {-7.3f, 7.5f, -14.9f}, {-6.6f, 5.8f, -22.8f}, 1.6f, 0.f, 0.f, 120.f, {0.f, 1.f, 0.f}, true},
    {"thigh_br", 0, Joint::Ball, {-13.1f, -7.1f, -8.8f}, {-10.3f, -6.1f, -0.6f}, {-15.7f, -6.9f, -13.5f}, 2.5f, 60.f, 20.f, 0.f, {}},
    {"shin_br", 10, Joint::Hinge, {-19.4f, -6.6f, -19.9f}, {-15.7f, -6.9f, -13.5f}, {-21.2f, -6.4f, -23.f}, 1.6f, 0.f, 0.f, 120.f, {0.f, 1.f, 0.f}, true},
    {"tail", 0, Joint::Ball, {-17.5f, -0.1f, -1.f}, {-14.8f, -0.6f, 3.5f}, {-20.3f, 0.4f, -5.4f}, 0.f, 50.f, 30.f, 0.f, {}},
    // clang-format on
};

// Quake VR's scrag (quakevr/progs/wizard.mdl: 310 vertices, 55 frames). The rest pose ($hover1): x forward, y left, z
// up; upright in the air, his arms out, his tail curled back under him. No legs: the pelvis (his ribbed belly) the
// root, the chest, head, arms and hands (his claws) on it, his tail four bones on the pelvis (balls, 40/20). Measured
// on his frames (Misc/quakevr/ragdoll/rig.py wizard wizard_bones.json): 0.90 units rms (his tail's tip bends: 1.5).
// (His head's centre is set back from its vertices' middle, 7.8 0 29.7: the back of his head's cluster was nearer his
// right arm's.) He flies: dead, the QC lets him fall (monster_death_use clears FL_FLY) and his ragdoll falls limp. He
// holds nothing. Death frames 46-53 ($death1-8).
constexpr Seed wizardSeeds[] = {
    {"pelvis", -1, Joint::Root, {-2.3f, -0.7f, 4.1f}, {-2.3f, -0.7f, 4.1f}, {0.f, 1.4f, 11.7f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {2.f, -0.7f, 19.4f}, {0.f, 1.4f, 11.7f}, {6.f, -1.f, 24.7f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {5.f, -0.4f, 29.f}, {6.f, -1.f, 24.7f}, {9.7f, 0.5f, 34.7f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"arm_l", 1, Joint::Ball, {2.9f, 10.3f, 20.9f}, {1.9f, 6.3f, 15.2f}, {1.6f, 11.2f, 17.1f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"hand_l", 3, Joint::Ball, {0.9f, 18.8f, 14.7f}, {1.6f, 11.2f, 17.1f}, {0.1f, 26.3f, 12.2f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"arm_r", 1, Joint::Ball, {0.9f, -6.8f, 22.9f}, {-0.1f, -5.3f, 19.2f}, {3.1f, -11.3f, 16.4f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"hand_r", 5, Joint::Ball, {0.5f, -20.3f, 14.1f}, {3.1f, -11.3f, 16.4f}, {-2.2f, -29.3f, 11.7f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"tail1", 0, Joint::Ball, {-8.f, -0.6f, -12.f}, {-3.3f, -1.8f, -10.6f}, {-10.4f, 0.3f, -19.3f}, 0.f, 40.f, 20.f, 0.f, {}},
    {"tail2", 7, Joint::Ball, {-17.7f, 0.7f, -18.8f}, {-10.4f, 0.3f, -19.3f}, {-23.6f, 1.8f, -19.8f}, 0.f, 40.f, 20.f, 0.f, {}},
    {"tail3", 8, Joint::Ball, {-28.3f, 0.8f, -17.8f}, {-23.6f, 1.8f, -19.8f}, {-34.3f, 0.9f, -17.f}, 0.f, 40.f, 20.f, 0.f, {}},
    {"tail4", 9, Joint::Ball, {-38.3f, -1.3f, -15.2f}, {-34.3f, 0.9f, -17.f}, {-42.3f, -3.5f, -13.4f}, 0.f, 40.f, 20.f, 0.f, {}},
};

// Quake VR's zombie (quakevr/progs/zombie.mdl: 481 vertices, 199 frames). The rest pose ($stand1): x forward, y left, z
// up; upright, his arms hanging at his sides, his left leg forward. His ragdoll is made only when he is beheaded (he is
// gibbed otherwise), from any frame. Measured on his frames (Misc/quakevr/ragdoll/rig.py zombie zombie_bones.json):
// clusters 0.62 units rms, bones 0.79. His knees as the enforcer's (rig.py's 'knee': the knee ring's lower edge, z
// -13.4 and -14.1, not the boot's top; keepHinge). The flesh he throws is a piece collapsed in some frames: the loose
// bone, hidden. No death frames: his falls stand in (their poses' occlusion, Go Limp At), painb1-14 (103-116) and
// paine1-17 (162-178).
constexpr Seed zombieSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {0.f, 0.2f, 4.1f}, {0.f, 0.2f, 4.1f}, {-0.6f, -0.3f, 8.2f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-0.6f, 0.2f, 14.1f}, {-0.6f, -0.3f, 8.2f}, {-2.f, 0.9f, 21.4f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {-2.1f, 0.7f, 24.2f}, {-2.f, 0.9f, 21.4f}, {-2.3f, 0.5f, 27.f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-0.4f, 7.1f, 12.7f}, {-1.f, 6.2f, 18.6f}, {0.5f, 7.5f, 6.9f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {1.f, 8.1f, 0.f}, {0.5f, 7.5f, 6.9f}, {1.6f, 8.7f, -6.8f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {-2.5f, -6.5f, 12.2f}, {-2.6f, -5.9f, 18.5f}, {-2.6f, -6.6f, 5.9f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {-2.4f, -6.9f, -2.1f}, {-2.6f, -6.6f, 5.9f}, {-2.3f, -7.2f, -10.2f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {4.1f, 5.2f, -10.f}, {4.9f, 4.7f, -6.4f}, {4.4f, 5.6f, -13.4f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {5.6f, 6.6f, -21.2f}, {4.4f, 5.6f, -13.4f}, {2.4f, 6.6f, -21.2f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}, true},
    {"thigh_r", 0, Joint::Ball, {-2.4f, -4.6f, -11.3f}, {-0.1f, -2.2f, -5.f}, {-3.7f, -4.8f, -14.1f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {-4.8f, -5.7f, -21.3f}, {-3.7f, -4.8f, -14.1f}, {-8.4f, -5.4f, -21.2f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}, true},
    // clang-format on
};

// Quake VR's fiend (quakevr/progs/demon.mdl: 1095 vertices, 69 frames). The rest pose ($stand1): x forward, y left, z
// up; crouched low, his head thrust forward, his arms hanging to the ground before him, his tail along it behind.
// Pelvis, chest, head, upper arms, forearms (elbow hinges) and claws, thighs, shins (knee hinges) and feet (balls
// 35/15), the tail one bone (his rig's 16th). Measured on his frames (Misc/quakevr/ragdoll/rig.py demon
// demon_bones.json, 24 clusters: 0.74 units rms): bones 0.83 (his ankles and right knee at their boundaries: the fit
// put them off the leg). He holds nothing. Death frames 45-53 ($death1-9).
constexpr Seed demonSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-3.2f, -0.9f, -4.6f}, {-3.2f, -0.9f, -4.6f}, {0.5f, -1.2f, 1.7f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {11.4f, -0.2f, 1.f}, {0.5f, -1.2f, 1.7f}, {20.1f, 0.9f, -3.6f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {26.7f, 0.9f, -5.4f}, {20.1f, 0.9f, -3.6f}, {33.2f, 0.9f, -7.2f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {16.3f, 13.2f, -2.5f}, {17.8f, 11.f, -1.4f}, {14.3f, 13.8f, -4.5f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {12.9f, 14.5f, -10.6f}, {14.3f, 13.8f, -4.5f}, {11.f, 12.7f, -14.9f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {12.3f, 5.1f, -21.4f}, {11.f, 12.7f, -14.9f}, {13.6f, -2.5f, -27.9f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {14.5f, -12.8f, -7.2f}, {16.3f, -11.f, -1.4f}, {11.5f, -14.f, -10.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {15.2f, -13.3f, -14.6f}, {11.5f, -14.f, -10.3f}, {16.3f, -11.4f, -17.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {20.5f, -2.2f, -22.7f}, {16.3f, -11.4f, -17.5f}, {24.7f, 7.f, -28.f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {-1.8f, 7.3f, -10.1f}, {-3.4f, 3.4f, -5.6f}, {-4.3f, 7.4f, -13.8f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {-5.4f, 7.5f, -14.8f}, {-4.3f, 7.4f, -13.8f}, {-2.5f, 7.9f, -17.2f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_l", 10, Joint::Ball, {1.6f, 7.7f, -20.7f}, {-2.5f, 7.9f, -17.2f}, {5.8f, 7.5f, -24.2f}, 0.f, 35.f, 15.f, 0.f, {}},
    {"thigh_r", 0, Joint::Ball, {-2.5f, -9.1f, -12.1f}, {-1.5f, -8.4f, -6.4f}, {-6.3f, -8.8f, -14.6f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 12, Joint::Hinge, {-6.4f, -9.1f, -15.5f}, {-6.3f, -8.8f, -14.6f}, {-0.8f, -8.8f, -17.9f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_r", 13, Joint::Ball, {1.8f, -9.2f, -21.3f}, {-0.8f, -8.8f, -17.9f}, {4.4f, -9.6f, -24.7f}, 0.f, 35.f, 15.f, 0.f, {}},
    {"tail", 0, Joint::Ball, {-21.8f, -3.4f, -19.f}, {-11.7f, 1.1f, -12.4f}, {-31.9f, -7.9f, -25.6f}, 0.f, 40.f, 20.f, 0.f, {}},
    // clang-format on
};

// Quake VR's shambler (quakevr/progs/shambler.mdl: 648 vertices, 94 frames, unnamed). The rest pose ($stand1): x
// forward, y left, z up; upright, his arms out and down, his claws spread. Pelvis (his belly), chest (the shoulders'
// hump), head (the face at the hump's front), upper arms (the shoulders on them), forearms (elbow hinges) and claws,
// thighs and shins (the foot on it; knee hinges; capsules 5.5 and 5). Measured on his frames
// (Misc/quakevr/ragdoll/rig.py shambler shambler_bones.json, 24 clusters: 1.21 units rms): bones 1.57 (his hump and
// claws bend: 2.0). He holds nothing. Death frames 83-93 ($death1-11).
constexpr Seed shamblerSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-12.2f, -1.2f, 16.6f}, {-12.2f, -1.2f, 16.6f}, {-11.1f, -1.9f, 26.6f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-3.1f, -1.8f, 43.5f}, {-11.1f, -1.9f, 26.6f}, {6.7f, -2.2f, 49.2f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {16.9f, -3.f, 48.f}, {6.7f, -2.2f, 49.2f}, {27.1f, -3.7f, 46.8f}, 0.f, 30.f, 30.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-1.9f, 27.4f, 39.1f}, {-2.8f, 14.5f, 52.1f}, {-3.8f, 33.4f, 29.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {9.f, 33.8f, 22.3f}, {-3.8f, 33.4f, 29.3f}, {18.8f, 35.1f, 18.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {29.3f, 29.5f, 18.f}, {18.8f, 35.1f, 18.5f}, {39.7f, 23.9f, 17.5f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {-5.3f, -25.8f, 40.7f}, {-4.4f, -18.1f, 49.4f}, {-7.9f, -31.1f, 28.6f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {-3.4f, -35.2f, 18.7f}, {-7.9f, -31.1f, 28.6f}, {7.7f, -39.6f, 8.4f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {18.1f, -40.f, 4.6f}, {7.7f, -39.6f, 8.4f}, {28.5f, -40.3f, 0.8f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {-4.f, 12.7f, 0.9f}, {-11.5f, 9.6f, 14.8f}, {-7.f, 14.4f, -7.5f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {-10.f, 13.6f, -17.6f}, {-7.f, 14.4f, -7.5f}, {-10.3f, 13.6f, -18.8f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {-1.8f, -14.4f, 0.5f}, {-9.9f, -13.3f, 14.f}, {-2.7f, -14.2f, -12.1f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {-2.8f, -16.7f, -19.2f}, {-2.7f, -14.2f, -12.1f}, {-2.8f, -16.6f, -18.8f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Hipnotic's gremlin (Scourge of Armagon's progs/grem.mdl: 123 vertices, 179 frames). The rest pose ($stand1): x forward,
// y left, z up; hunched, his head forward, his arms out, his ears up. Few vertices and loose frames: the body one bone (the
// pelvis: belly, back and hump; its seed's centre moved up to 0 2 3 so his hump's cluster isn't the head's), the head on
// it, upper arms and forearms (elbow hinges), thighs and shins (knee hinges; capsules 2 and 1.8). Measured on his frames
// (Misc/quakevr/ragdoll/rig.py grem grem_bones.json, RIG_PAK: Hipnotic's pak0): clusters 1.33 units rms, bones 1.50. The gun he
// steals is a piece of its own, collapsed in his death frames (he drops it: vr_monstermods.cpp): the loose bone, hidden.
// Death frames 104-115 ($death1-12) and 116-123 ($flip1-8: thrown up and back).
constexpr Seed gremSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {0.f, 2.f, 3.f}, {-2.6f, 1.8f, -0.7f}, {4.8f, 1.6f, 7.9f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"head", 0, Joint::Ball, {10.5f, 0.3f, 7.9f}, {4.8f, 1.6f, 7.9f}, {16.1f, -1.f, 7.8f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 0, Joint::Ball, {3.8f, 13.6f, 0.6f}, {0.f, 8.9f, 4.8f}, {8.2f, 16.9f, -4.1f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 2, Joint::Hinge, {11.4f, 13.5f, -7.8f}, {8.2f, 16.9f, -4.1f}, {14.5f, 10.2f, -11.4f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 0, Joint::Ball, {2.1f, -8.1f, 5.f}, {2.4f, -3.6f, 8.f}, {1.9f, -12.1f, 0.8f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 4, Joint::Hinge, {6.6f, -13.9f, -5.6f}, {1.9f, -12.1f, 0.8f}, {11.2f, -15.7f, -11.9f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {1.9f, 10.7f, -9.6f}, {4.3f, 10.f, -5.2f}, {1.5f, 10.5f, -15.5f}, 2.f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 6, Joint::Hinge, {2.2f, 11.7f, -21.1f}, {1.5f, 10.5f, -15.5f}, {2.3f, 11.8f, -21.4f}, 1.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {2.1f, -9.4f, -5.2f}, {3.1f, -10.1f, -3.7f}, {-4.1f, -9.6f, -11.f}, 2.f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 8, Joint::Hinge, {-5.1f, -11.f, -16.9f}, {-4.1f, -9.6f, -11.f}, {-6.f, -12.1f, -21.7f}, 1.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Rogue's mummy (Dissolution of Eternity's progs/mummy.mdl: 177 vertices, 192 frames, the zombie's animations). The rest
// pose ($stand1): x forward, y left, z up; upright, his arms at his sides. As the zombie's: pelvis, chest, head, upper arms
// and forearms (elbow hinges), thighs (the knee's ring) and shins (knee hinges). His ragdoll is made only when he is
// beheaded (his death gibs him otherwise: mummy_die). Measured on his frames (Misc/quakevr/ragdoll/rig.py mummy
// mummy_bones.json, RIG_PAK: Rogue's pak0): clusters 0.52 units rms, bones 0.72. The flesh he throws is the loose bone,
// hidden. No death frames: his falls stand in, painb1-14 (103-116) and paine1-17 (162-178), as the zombie's. His knees as
// the enforcer's (rig.py's 'knee': the ring's lower edge, z -9.7 and -11.1, not the boot's top, -20; keepHinge). His
// hips (the motions' fit) sit low and in front of the ring, so the thigh's line leans back past the shin's: at rest it
// bends 12-20 degrees forward, though the leg he shows (the long triangles from his pelvis) bends 12-20 back. So the
// knee straightens no further than his stand, and flex 118 folds it to 150 degrees as seen (150 would be 182).
constexpr Seed mummySeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-0.2f, 0.2f, 9.3f}, {-0.2f, 0.2f, 9.3f}, {-0.9f, -0.2f, 13.4f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-1.3f, 0.4f, 21.7f}, {-0.9f, -0.2f, 13.4f}, {-2.5f, 0.9f, 29.1f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {-2.1f, 0.9f, 31.7f}, {-2.5f, 0.9f, 29.1f}, {-1.7f, 0.9f, 34.3f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-0.6f, 8.2f, 19.9f}, {-0.9f, 7.3f, 25.9f}, {0.5f, 8.6f, 14.1f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {1.f, 9.2f, 6.2f}, {0.5f, 8.6f, 14.1f}, {1.4f, 9.9f, -1.6f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {-2.9f, -7.4f, 19.5f}, {-2.8f, -6.9f, 25.9f}, {-2.9f, -7.5f, 13.f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {-2.9f, -7.8f, 4.1f}, {-2.9f, -7.5f, 13.f}, {-3.f, -8.1f, -4.8f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {5.3f, 6.4f, -8.6f}, {6.2f, 7.1f, -5.7f}, {5.2f, 6.6f, -9.7f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {7.7f, 8.f, -22.7f}, {5.2f, 6.6f, -9.7f}, {4.8f, 8.1f, -21.4f}, 2.8f, 0.f, 0.f, 118.f, {0.f, 1.f, 0.f}, true},
    {"thigh_r", 0, Joint::Ball, {-2.9f, -5.7f, -10.2f}, {1.f, -3.7f, -6.4f}, {-3.4f, -5.8f, -11.1f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {-5.1f, -7.1f, -22.7f}, {-3.4f, -5.8f, -11.1f}, {-7.8f, -6.8f, -21.4f}, 2.8f, 0.f, 0.f, 118.f, {0.f, 1.f, 0.f}, true},
    // clang-format on
};

// The vore (Quake VR's progs/shalrath.mdl, its own: 371 vertices, 36 frames; 43 with its shove's, posed by these bones:
// Misc/quakevr/make_voreshove.py, every bone fitting them; clusters and bones then 1.18 units rms, the head's cluster
// changed: unfit in its attack poses, vr_anim_smooth_info shalrath 1). The rest pose ($attack1, the model's stand1):
// x forward, y left, z up; upright on three legs (two forward and out, one back), his arms out wide. Pelvis (the round
// belly the legs meet), chest, head, jaw (his two hanging tendrils, meshes of their own: on the head, they go with it when
// it's cut off), upper arms and forearms (elbow hinges folding forward), and each leg a thigh (ball) and a shin (knee
// hinge, from his bent rest). The back leg's thigh is its knee's knob (its long triangles have no vertices of their own):
// its pivot set at his back by hand, as the jaw's (rig.py's fit sits between the tendrils). Measured on his frames
// (Misc/quakevr/ragdoll/rig.py shalrath shalrath_bones.json): clusters 1.20 units rms, bones 1.28. Death frames 16-22
// ($death1-7).
constexpr Seed shalrathSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {2.8f, -1.1f, 14.1f}, {2.8f, -1.1f, 14.1f}, {0.2f, -1.2f, 21.5f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {1.9f, -0.4f, 31.3f}, {0.2f, -1.2f, 21.5f}, {-0.8f, 0.1f, 40.1f}, 0.f, 30.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {-0.2f, -0.5f, 44.7f}, {-0.8f, 0.1f, 40.1f}, {0.4f, -1.2f, 49.4f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"jaw", 2, Joint::Ball, {5.2f, -0.6f, 39.f}, {4.f, -0.5f, 41.f}, {6.f, -0.5f, 33.5f}, 0.f, 30.f, 20.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {0.4f, 20.6f, 28.2f}, {-2.4f, 12.5f, 36.8f}, {3.f, 29.4f, 23.9f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 4, Joint::Hinge, {4.5f, 36.7f, 20.2f}, {3.f, 29.4f, 23.9f}, {5.9f, 44.1f, 16.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, 0.f, -1.f}},
    {"upperarm_r", 1, Joint::Ball, {0.9f, -19.3f, 27.4f}, {0.4f, -11.6f, 34.3f}, {4.5f, -24.9f, 20.6f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {4.1f, -37.3f, 20.4f}, {4.5f, -24.9f, 20.6f}, {3.6f, -49.8f, 20.2f}, 0.f, 0.f, 0.f, 145.f, {0.f, 0.f, 1.f}},
    {"thigh_fl", 0, Joint::Ball, {11.8f, 18.3f, 20.5f}, {7.9f, 5.3f, 16.5f}, {17.3f, 24.3f, 19.3f}, 2.5f, 60.f, 25.f, 0.f, {}},
    {"shin_fl", 8, Joint::Hinge, {18.7f, 28.9f, 6.f}, {17.3f, 24.3f, 19.3f}, {20.1f, 33.4f, -7.3f}, 2.f, 0.f, 0.f, 140.f, {0.8f, -0.5f, 0.f}},
    {"thigh_fr", 0, Joint::Ball, {12.6f, -23.6f, 17.7f}, {3.f, -10.3f, 17.9f}, {14.5f, -26.2f, 16.8f}, 2.5f, 60.f, 25.f, 0.f, {}},
    {"shin_fr", 10, Joint::Hinge, {12.8f, -29.2f, 3.2f}, {14.5f, -26.2f, 16.8f}, {11.2f, -32.2f, -10.5f}, 2.f, 0.f, 0.f, 140.f, {0.8f, 0.5f, 0.f}},
    {"thigh_b", 0, Joint::Ball, {-20.6f, -0.2f, 18.5f}, {-7.f, -0.2f, 15.5f}, {-23.f, 2.f, 12.9f}, 2.5f, 60.f, 25.f, 0.f, {}},
    {"shin_b", 12, Joint::Hinge, {-25.9f, -0.1f, 4.f}, {-23.f, 2.f, 12.9f}, {-28.8f, -2.2f, -4.9f}, 2.f, 0.f, 0.f, 140.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Hipnotic's centroid (Scourge of Armagon's monster_scourge, progs/scor.mdl: 235 vertices, 41 frames). The rest pose
// ($stand1): x forward, y left, z up; a scorpion's body, its tail curled up over it to the sting, its two arms (gun
// pods) forward and out with a pincer pair at each end, three legs a side. The legs, arms and pincers are meshes of
// their own whose motions are so alike that the motion clusters mix them (one cluster over two legs): wholePieces (each
// one bone's, by its middle; rig.py "wholepieces"). The body: pelvis (its back), head (its front, below: h_scourg.mdl
// the gib), the tail three bones; each arm a bone, its pincers its claw; each leg one bone (16 at most); the tail's and
// the claws' capsules give them weight (a part's mass is its share of the volume: the flat pincers alone weighed 0.3 kg
// against an arm's 47, and shook). Measured on his frames (rig.py scor scor_bones.json, RIG_PAK: Hipnotic's pak0; k
// 26): clusters 0.99 units rms, bones 1.42. Death frames 36-40 ($death1-5).
constexpr Seed scorSeeds[] = {
    {"pelvis", -1, Joint::Root, {-10.1f, -1.1f, -4.1f}, {-10.1f, -1.1f, -4.1f}, {6.9f, -0.1f, -9.f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"head", 0, Joint::Ball, {12.9f, -0.2f, -9.2f}, {6.9f, -0.1f, -9.f}, {19.f, -0.4f, -9.4f}, 0.f, 30.f, 30.f, 0.f, {}},
    {"tail1", 0, Joint::Ball, {-23.7f, 1.1f, 5.6f}, {-20.3f, 2.6f, 0.2f}, {-25.5f, -1.4f, 14.2f}, 3.f, 40.f, 20.f, 0.f, {}},
    {"tail2", 2, Joint::Ball, {-21.2f, -0.2f, 20.f}, {-25.5f, -1.4f, 14.2f}, {-9.8f, -1.f, 23.7f}, 2.5f, 45.f, 20.f, 0.f, {}},
    {"tail3", 3, Joint::Ball, {-5.1f, -0.2f, 16.8f}, {-9.8f, -1.f, 23.7f}, {-1.2f, 0.5f, 10.9f}, 2.f, 50.f, 20.f, 0.f, {}},
    {"arm_l", 0, Joint::Ball, {8.3f, 20.6f, -14.8f}, {8.8f, 0.4f, -9.2f}, {13.2f, 25.9f, -15.7f}, 0.f, 60.f, 30.f, 0.f, {}},
    {"claw_l", 5, Joint::Ball, {12.4f, 30.1f, -15.1f}, {13.2f, 25.9f, -15.7f}, {11.5f, 34.3f, -14.5f}, 2.5f, 40.f, 20.f, 0.f, {}},
    {"arm_r", 0, Joint::Ball, {8.7f, -20.9f, -15.4f}, {5.6f, -0.9f, -7.2f}, {12.7f, -29.6f, -15.9f}, 0.f, 60.f, 30.f, 0.f, {}},
    {"claw_r", 7, Joint::Ball, {12.7f, -31.7f, -16.9f}, {12.7f, -29.6f, -15.9f}, {12.7f, -33.8f, -16.9f}, 2.5f, 40.f, 20.f, 0.f, {}},
    {"leg_bl", 0, Joint::Ball, {-15.9f, 12.4f, -11.7f}, {-9.5f, 3.3f, -9.7f}, {-22.4f, 21.5f, -13.7f}, 0.f, 60.f, 25.f, 0.f, {}},
    {"leg_ml", 0, Joint::Ball, {-8.3f, 12.7f, -13.1f}, {-5.8f, 3.2f, -11.f}, {-10.9f, 22.2f, -15.2f}, 0.f, 60.f, 25.f, 0.f, {}},
    {"leg_fl", 0, Joint::Ball, {-1.7f, 10.4f, -11.8f}, {-0.4f, 2.4f, -9.3f}, {-3.f, 18.3f, -14.2f}, 0.f, 60.f, 25.f, 0.f, {}},
    {"leg_br", 0, Joint::Ball, {-16.2f, -12.9f, -12.f}, {-10.9f, -4.3f, -7.9f}, {-21.5f, -21.4f, -16.f}, 0.f, 60.f, 25.f, 0.f, {}},
    {"leg_mr", 0, Joint::Ball, {-8.3f, -13.1f, -13.2f}, {-6.1f, -3.f, -8.6f}, {-10.6f, -23.3f, -17.9f}, 0.f, 60.f, 25.f, 0.f, {}},
    {"leg_fr", 0, Joint::Ball, {-1.7f, -10.8f, -11.9f}, {-0.7f, -2.9f, -8.2f}, {-2.6f, -18.8f, -15.6f}, 0.f, 60.f, 25.f, 0.f, {}},
};

// Dawn of the Machine's rocket ogre (owned/mg3/progs/ogre_rocket.mdl, read from MG3's pack in place: 982 vertices, 147
// frames in id's ogre's order: its death frames checked against Quake VR's ogre's, archive/ROUND21.md "Dawn of the Machine (MG3):
// monsters"). The rest pose ($stand1): x forward, y left, z up; upright, his left arm down (his rocket launcher on its
// forearm), his chainsaw (a box and a long bar behind him) in his right hand: collapsed in his death frames (he drops
// it: vr_monstermods.cpp), the loose bone, hidden; his right hand's bone on his fist (rig.py had it on the chainsaw).
// Measured on his frames
// (Misc/quakevr/ragdoll/rig.py ogre_rocket ogre_rocket_bones.json, RIG_PAK MG3's pak0.pak): clusters 1.06 units rms,
// bones 1.19. Death frames 112-125 ($death1-14) and 126-135 ($bdeath1-10), as the ogre's.
constexpr Seed ogreRocketSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {1.4f, -1.1f, 4.5f}, {1.4f, -1.1f, 4.5f}, {-2.4f, -0.6f, 13.f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {3.9f, -0.4f, 23.5f}, {-2.4f, -0.6f, 13.f}, {5.4f, -2.1f, 24.2f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {11.f, -1.6f, 31.4f}, {5.4f, -2.1f, 24.2f}, {16.5f, -1.f, 38.6f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {2.6f, 14.8f, 26.2f}, {3.7f, 9.2f, 25.2f}, {-2.4f, 15.3f, 19.2f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {1.6f, 17.6f, 6.9f}, {-2.4f, 15.3f, 19.2f}, {3.1f, 17.7f, 1.7f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {10.3f, 17.4f, -13.7f}, {3.1f, 17.7f, 1.7f}, {17.5f, 17.1f, -29.1f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {2.8f, -16.5f, 17.3f}, {3.6f, -13.5f, 21.5f}, {0.f, -20.6f, 11.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {0.4f, -19.7f, 7.2f}, {0.f, -20.6f, 11.3f}, {1.9f, -20.5f, 0.3f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {0.2f, -20.4f, -2.f}, {1.9f, -20.5f, 0.3f}, {-0.9f, -20.6f, -5.f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {2.9f, 6.9f, -5.8f}, {-3.2f, 5.7f, 4.4f}, {4.7f, 12.7f, -10.4f}, 4.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {4.f, 7.4f, -20.9f}, {4.7f, 12.7f, -10.4f}, {4.f, 7.7f, -20.4f}, 4.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {1.3f, -8.6f, -10.6f}, {-0.4f, -11.6f, -2.1f}, {-2.3f, -12.8f, -19.5f}, 4.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {2.1f, -9.5f, -22.6f}, {-2.3f, -12.8f, -19.5f}, {-1.1f, -11.9f, -20.4f}, 4.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Dawn of the Machine's demo dog (owned/mg3/progs/dog_explosive.mdl, read in place: 915 vertices, 86 frames in id's
// rottweiler's order, checked: frameorder.py dog dog_explosive). The rottweiler's build with a bomb pack on his back
// (its two barrels on the pelvis and the chest); the rest pose $attack1 as the rottweiler's; his bones the rottweiler's
// (keepHinge on the lower legs, as his). Measured on his frames (rig.py dog_explosive dog_explosive_bones.json, RIG_PAK
// MG3's pak0.pak): clusters 0.58 units rms, bones 0.71. Death frames 8-16 ($death1-9) and 17-25 ($deathb1-9), used
// only knocked down or beheaded (he always bursts otherwise: QC vr_mg3_demodog.qc).
constexpr Seed dogExplosiveSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-6.7f, -0.1f, 3.8f}, {-6.7f, -0.1f, 3.8f}, {0.8f, -0.1f, 1.9f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {6.1f, -0.3f, 4.6f}, {0.8f, -0.1f, 1.9f}, {15.2f, 0.1f, -2.2f}, 0.f, 30.f, 20.f, 0.f, {}},
    {"head", 1, Joint::Ball, {23.4f, -0.1f, 0.3f}, {15.2f, 0.1f, -2.2f}, {31.6f, -0.3f, 2.8f}, 0.f, 50.f, 40.f, 0.f, {}},
    {"jaw", 2, Joint::Hinge, {26.5f, -0.5f, -3.7f}, {21.2f, -0.4f, -2.8f}, {31.8f, -0.5f, -4.7f}, 0.f, 0.f, 0.f, 40.f, {0.f, 1.f, 0.f}},
    {"upperleg_fl", 1, Joint::Ball, {8.8f, 8.f, -3.4f}, {8.2f, 3.8f, 0.4f}, {7.2f, 10.8f, -7.8f}, 2.f, 60.f, 20.f, 0.f, {}},
    {"lowerleg_fl", 4, Joint::Hinge, {10.8f, 9.5f, -18.f}, {7.2f, 10.8f, -7.8f}, {12.4f, 8.8f, -22.6f}, 1.6f, 0.f, 0.f, 140.f, {0.f, -1.f, 0.f}, true},
    {"upperleg_fr", 1, Joint::Ball, {12.4f, -7.5f, -6.8f}, {10.f, -3.9f, -1.7f}, {14.7f, -9.8f, -16.9f}, 2.f, 60.f, 20.f, 0.f, {}},
    {"lowerleg_fr", 6, Joint::Hinge, {20.5f, -8.3f, -19.4f}, {14.7f, -9.8f, -16.9f}, {26.3f, -6.8f, -21.9f}, 1.6f, 0.f, 0.f, 140.f, {0.f, -1.f, 0.f}, true},
    {"thigh_bl", 0, Joint::Ball, {-6.5f, 6.9f, -8.2f}, {-9.7f, 6.f, -0.9f}, {-7.3f, 8.1f, -14.8f}, 2.5f, 60.f, 20.f, 0.f, {}},
    {"shin_bl", 8, Joint::Hinge, {-6.8f, 6.3f, -20.4f}, {-7.3f, 8.1f, -14.8f}, {-6.6f, 5.5f, -22.9f}, 1.6f, 0.f, 0.f, 120.f, {0.f, 1.f, 0.f}, true},
    {"thigh_br", 0, Joint::Ball, {-13.2f, -6.9f, -8.4f}, {-10.f, -5.8f, -1.f}, {-15.9f, -6.3f, -13.8f}, 2.5f, 60.f, 20.f, 0.f, {}},
    {"shin_br", 10, Joint::Hinge, {-19.4f, -6.5f, -19.9f}, {-15.9f, -6.3f, -13.8f}, {-21.3f, -6.6f, -23.1f}, 1.6f, 0.f, 0.f, 120.f, {0.f, 1.f, 0.f}, true},
    {"tail", 0, Joint::Ball, {-17.5f, -0.1f, -1.1f}, {-14.8f, -0.5f, 3.3f}, {-20.2f, 0.4f, -5.6f}, 0.f, 50.f, 30.f, 0.f, {}},
    // clang-format on
};

// Dawn of the Machine's ranged knight (owned/mg3/progs/rknight.mdl, read in place: 1155 vertices, 166 frames in id's
// death knight's order, checked: frameorder.py hknight rknight). The rest pose ($stand1): x forward, y left, z up;
// upright, clawed, no weapon: pauldrons on the upper arms, his left hand on its forearm, his right claw a piece of its
// own (the hand). The death knight's bones. Measured on his frames (rig.py rknight rknight_bones.json, RIG_PAK MG3's
// pak0.pak): clusters 0.63 units rms, bones 0.77 (the death knight: 1.02, 1.29).
// Death frames 42-53 ($death1-12) and 54-62 ($deathb1-9).
constexpr Seed rknightSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {0.4f, -0.4f, 9.7f}, {0.4f, -0.4f, 9.7f}, {0.f, 0.3f, 14.f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {3.9f, -0.6f, 23.8f}, {0.f, 0.3f, 14.f}, {5.7f, -1.1f, 25.6f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {8.8f, -1.4f, 33.f}, {5.7f, -1.1f, 25.6f}, {11.9f, -1.7f, 40.5f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-0.9f, 12.8f, 21.2f}, {1.5f, 9.9f, 26.7f}, {-1.9f, 12.7f, 16.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {7.7f, 15.5f, 5.5f}, {-1.9f, 12.7f, 16.3f}, {17.4f, 18.4f, -5.2f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {-0.5f, -14.9f, 19.6f}, {1.3f, -12.1f, 25.2f}, {-1.7f, -16.f, 13.4f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {4.4f, -19.6f, 11.f}, {-1.7f, -16.f, 13.4f}, {5.5f, -20.9f, 9.7f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 6, Joint::Ball, {11.6f, -23.8f, 6.3f}, {5.5f, -20.9f, 9.7f}, {17.7f, -26.7f, 2.8f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {3.f, 7.2f, -2.3f}, {0.6f, 4.7f, 4.5f}, {5.4f, 7.9f, -8.1f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 8, Joint::Hinge, {3.8f, 8.8f, -10.9f}, {5.4f, 7.9f, -8.1f}, {-0.2f, 11.7f, -20.2f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_l", 9, Joint::Ball, {2.3f, 12.f, -22.6f}, {-0.2f, 11.7f, -20.2f}, {4.8f, 12.4f, -25.1f}, 0.f, 35.f, 15.f, 0.f, {}},
    {"thigh_r", 0, Joint::Ball, {2.7f, -7.3f, -0.9f}, {0.2f, -4.5f, 5.4f}, {5.7f, -8.2f, -7.6f}, 3.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {4.7f, -8.9f, -10.4f}, {5.7f, -8.2f, -7.6f}, {0.5f, -11.3f, -20.2f}, 3.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"foot_r", 12, Joint::Ball, {2.7f, -11.4f, -23.f}, {0.5f, -11.3f, -20.2f}, {4.9f, -11.6f, -25.7f}, 0.f, 35.f, 15.f, 0.f, {}},
    // clang-format on
};

// Dawn of the Machine's super shambler (MG3's progs/shambler_blood.mdl, read in place from the owned pack: 1076
// vertices, 96 frames, unnamed; the shambler's 94 first, as its QC's $frames). The rest pose ($stand1): x forward, y
// left, z up; taller than Quake VR's shambler (74 up, his face further forward), his claws low. The shambler's bones:
// pelvis (his belly), chest (the hump), head (the face and jaw at the hump's front), upper arms, forearms (elbow
// hinges) and claws, thighs and shins (knee hinges; capsules 5.5 and 5). Measured on his frames
// (Misc/quakevr/ragdoll/rig.py shambler_blood shambler_blood_bones.json, RIG_PAK: MG3's pak0; 24 clusters: 1.29 units
// rms): bones 1.77. Seed centres set by hand where the fit's would give a cluster to another bone (rig.py's warnings):
// pelvis 7 -1 26 (the belly's front, not the head's), chest 12 -3 55, head 31 -3.5 52 (its brow, not the hump's),
// thigh_l 5.4 12.9 8.4 (the hip's cluster the pelvis's). Death frames 83-93 ($death1-11).
constexpr Seed shamblerBloodSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {7.f, -1.f, 26.f}, {7.6f, -0.9f, 30.1f}, {8.6f, 0.4f, 32.8f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {12.f, -3.f, 55.f}, {8.6f, 0.4f, 32.8f}, {22.2f, -1.1f, 48.f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {31.f, -3.5f, 52.f}, {22.2f, -1.1f, 48.f}, {42.6f, -5.5f, 47.3f}, 0.f, 30.f, 30.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {8.2f, 22.9f, 44.f}, {10.1f, 11.4f, 53.8f}, {8.8f, 30.7f, 32.6f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {25.9f, 33.8f, 19.6f}, {8.8f, 30.7f, 32.6f}, {30.9f, 36.6f, 18.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {40.8f, 29.4f, 17.7f}, {30.9f, 36.6f, 18.5f}, {50.7f, 22.2f, 16.9f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {3.9f, -26.7f, 41.3f}, {10.1f, -17.3f, 51.3f}, {0.3f, -30.8f, 28.3f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {13.f, -38.5f, 12.f}, {0.3f, -30.8f, 28.3f}, {17.8f, -45.6f, 11.8f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {26.8f, -42.6f, 7.2f}, {17.8f, -45.6f, 11.8f}, {35.9f, -39.6f, 2.7f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {5.4f, 12.9f, 8.4f}, {-0.5f, 5.8f, 20.6f}, {6.3f, 15.1f, 0.2f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {1.7f, 12.9f, -13.8f}, {6.3f, 15.1f, 0.2f}, {-0.3f, 11.9f, -20.1f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {5.9f, -13.7f, 5.2f}, {-1.2f, -8.4f, 19.1f}, {7.1f, -12.6f, -9.3f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {5.2f, -15.7f, -18.f}, {7.1f, -12.6f, -9.3f}, {4.6f, -16.6f, -20.7f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// Dwell's Brute (Dwell's progs/e2/mon_brute.mdl, read from Dwell's folder: 876 vertices, 235 frames, unnamed; QC
// dwell/dw_monsters.qc; DWELL.md P2b). The rest pose (frame 0): x forward, y left, z up; a hunched giant (head 52-73 up),
// a grenade cannon on his left forearm held across his front, his right fist under it. Measured with
// Misc/quakevr/ragdoll/rig.py (RIG_MDL=<Dwell>/progs/e2/mon_brute.mdl rig.py mon_brute 22, mon_brute_bones.json; 22
// clusters: 1.06 units rms; bones 1.31): the shambler's 13 bones; the cannon (its muzzle pieces too) the left hand, the
// right forearm's spike the right hand's. Wrists set by hand (the fit put them at his belly: few frames bend them):
// hand_l's pivot 14 20 22 (between the forearm's and the cannon's middles), hand_r's 11 -15 24.5. Seed centres by hand (the
// engine gives each cluster to the nearest seed: the fit's left hand_r none): the chest 0.6 0 46 (its clusters' middle; the
// shoulders go with the upper arms), hand_r the fist's cluster 11.3 -13.4 26. Deaths 199-211, 221-233.
constexpr Seed dwBruteSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-1.8f, -1.7f, 24.6f}, {-1.8f, -1.7f, 24.6f}, {-1.2f, -1.6f, 45.3f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {0.6f, 0.f, 46.f}, {-1.2f, -1.6f, 45.3f}, {0.2f, -0.4f, 57.1f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {6.1f, -0.3f, 60.9f}, {0.2f, -0.4f, 57.1f}, {12.f, -0.2f, 64.7f}, 0.f, 30.f, 30.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-5.8f, 22.1f, 41.8f}, {-1.f, 17.6f, 53.f}, {-1.9f, 24.5f, 29.6f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {7.1f, 16.8f, 19.8f}, {-1.9f, 24.5f, 29.6f}, {14.f, 20.f, 22.f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_l", 4, Joint::Ball, {21.5f, 23.7f, 25.3f}, {14.f, 20.f, 22.f}, {29.f, 27.4f, 28.6f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"upperarm_r", 1, Joint::Ball, {-0.6f, -24.9f, 42.5f}, {-1.6f, -17.6f, 51.1f}, {12.5f, -24.2f, 28.2f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 6, Joint::Hinge, {10.9f, -16.2f, 23.3f}, {12.5f, -24.2f, 28.2f}, {11.f, -15.f, 24.5f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"hand_r", 7, Joint::Ball, {11.3f, -13.4f, 26.f}, {11.f, -15.f, 24.5f}, {14.f, -12.f, 32.f}, 0.f, 40.f, 30.f, 0.f, {}},
    {"thigh_l", 0, Joint::Ball, {2.3f, 13.3f, 3.5f}, {-2.7f, 7.1f, 17.2f}, {0.9f, 13.4f, -2.1f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 9, Joint::Hinge, {-1.5f, 15.f, -14.7f}, {0.9f, 13.4f, -2.1f}, {-2.3f, 15.5f, -18.9f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {0.1f, -13.9f, -2.3f}, {-1.4f, -8.7f, 6.7f}, {-5.2f, -8.1f, -16.6f}, 5.5f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 11, Joint::Hinge, {-1.2f, -16.5f, -19.5f}, {-5.2f, -8.1f, -16.6f}, {-1.9f, -15.f, -18.9f}, 5.f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

// The player (Quake VR's progs/player.mdl: 733 vertices, 144 frames; archive/ROUND21.md, "Player ragdolls"). The rest pose
// ($axrun1, frame 0): x forward, y left, z up; mid-stride, his left leg forward, his right one back, his left arm swung
// back, the axe in his right hand and the gun on his back. His axe and gun are pieces of their own (each in his hands or
// on his back by the frame: rigid with no bone): loose, hidden in his ragdoll (looseWeapons). Measured with
// Misc/quakevr/ragdoll/rig.py (player_bones.json; 18 clusters: 0.70 units rms; bones 0.82). The chest's seed centre moved
// by hand 2 units back and down (cluster 15, the left shoulder blade's, is the chest's: rig.py had it nearer the upper
// arm's). Death frames 50-60 ($deatha1-11) and 61-69 ($deathb1-9) of his six.
constexpr Seed playerSeeds[] = {
    // clang-format off
    {"pelvis", -1, Joint::Root, {-6.8f, 0.4f, 2.7f}, {-6.8f, 0.4f, 2.7f}, {-3.8f, 0.f, 7.4f}, 0.f, 0.f, 0.f, 0.f, {}},
    {"chest", 0, Joint::Ball, {-1.5f, 0.5f, 13.f}, {-3.8f, 0.f, 7.4f}, {3.f, -0.6f, 19.8f}, 0.f, 35.f, 25.f, 0.f, {}},
    {"head", 1, Joint::Ball, {7.5f, 0.1f, 22.1f}, {3.f, -0.6f, 19.8f}, {12.1f, 0.8f, 24.4f}, 0.f, 45.f, 50.f, 0.f, {}},
    {"upperarm_l", 1, Joint::Ball, {-4.6f, 9.7f, 15.2f}, {-0.2f, 6.f, 18.f}, {-8.1f, 12.f, 10.8f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_l", 3, Joint::Hinge, {-11.9f, 14.2f, 4.5f}, {-8.1f, 12.f, 10.8f}, {-15.6f, 16.3f, -1.8f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"upperarm_r", 1, Joint::Ball, {2.3f, -10.3f, 12.f}, {3.1f, -8.f, 16.7f}, {2.5f, -11.7f, 5.1f}, 0.f, 85.f, 45.f, 0.f, {}},
    {"forearm_r", 5, Joint::Hinge, {6.3f, -11.6f, 1.f}, {2.5f, -11.7f, 5.1f}, {10.2f, -11.6f, -3.2f}, 0.f, 0.f, 0.f, 145.f, {0.f, -1.f, 0.f}},
    {"thigh_l", 0, Joint::Ball, {6.1f, 4.2f, -6.8f}, {-2.8f, 5.1f, -0.4f}, {7.8f, 5.7f, -14.3f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_l", 7, Joint::Hinge, {10.3f, 4.3f, -19.f}, {7.8f, 5.7f, -14.3f}, {10.f, 4.5f, -18.5f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    {"thigh_r", 0, Joint::Ball, {-11.4f, -4.8f, -10.5f}, {-8.1f, -6.7f, 0.4f}, {-19.4f, -4.7f, -11.9f}, 3.2f, 70.f, 30.f, 0.f, {}},
    {"shin_r", 9, Joint::Hinge, {-22.4f, -4.5f, -16.3f}, {-19.4f, -4.7f, -11.9f}, {-24.6f, -4.4f, -19.4f}, 2.8f, 0.f, 0.f, 150.f, {0.f, 1.f, 0.f}},
    // clang-format on
};

#define QVR_AD_RIG_SEEDS
#include "vr_ad_rigs.inc" // AD support: Arcane Dimensions' monsters' seeds
#undef QVR_AD_RIG_SEEDS

constexpr SeedTable seedTables[] = {
#include "vr_ad_rigs.inc" // AD support: their tables
    {modelmeta::Id::Soldier, 555, gruntSeeds, static_cast<int>(sizeof(gruntSeeds) / sizeof(gruntSeeds[0])), 2, {8, 18}, {17, 28}},
    // The armed grunt (QC vr_armedgrunt.qc, vr_armedmon.qc): the grunt's model without its gun's triangles (its
    // vertices kept: the same numbering, frames and rig).
    // clang-format off
    {modelmeta::Id::VrGrunt, 555, gruntSeeds, static_cast<int>(sizeof(gruntSeeds) / sizeof(gruntSeeds[0])), 2, {8, 18}, {17, 28}},
    {modelmeta::Id::Knight, 655, knightSeeds, static_cast<int>(sizeof(knightSeeds) / sizeof(knightSeeds[0])), 2, {76, 86}, {85, 96}},
    {modelmeta::Id::Ogre, 497, ogreSeeds, static_cast<int>(sizeof(ogreSeeds) / sizeof(ogreSeeds[0])), 2, {112, 126}, {125, 135}},
    // (the armed ogre: the ogre's model without his weapons' triangles, his stand made neutral: rigged by its authored
    // rig only, quakevr/rigs/vrogre.rig2.txt; the ogre's seeds are of his own stand)
    {modelmeta::Id::VrOgre, 497, nullptr, 0, 2, {112, 126}, {125, 135}},
    {modelmeta::Id::Enforcer, 479, enforcerSeeds, static_cast<int>(sizeof(enforcerSeeds) / sizeof(enforcerSeeds[0])), 2, {41, 55}, {54, 65}},
    // clang-format on
    // The armed enforcer (QC vr_armedmon.qc): the enforcer's model without its rifle's triangles (as the armed grunt).
    {modelmeta::Id::VrEnforcer,
     479,
     enforcerSeeds,
     static_cast<int>(sizeof(enforcerSeeds) / sizeof(enforcerSeeds[0])),
     2,
     {41, 55},
     {54, 65}},
    // The armed knight (QC vr_armedmon.qc, vr_agknight): the knight's model without his sword's triangles (its authored
    // rig: quakevr/rigs/vrknight.rig2.txt; knight.mdl keeps the derived one).
    {modelmeta::Id::VrKnight,
     655,
     knightSeeds,
     static_cast<int>(sizeof(knightSeeds) / sizeof(knightSeeds[0])),
     2,
     {76, 86},
     {85, 96}},
    // The armed death knight (vr_agdknight): the hell knight's model without his sword's triangles (quakevr/rigs/vrhknight.rig2.txt).
    // clang-format off
    {modelmeta::Id::VrHknight, 538, hknightSeeds, static_cast<int>(sizeof(hknightSeeds) / sizeof(hknightSeeds[0])), 2, {42, 54}, {53, 62}},
    {modelmeta::Id::Hknight, 538, hknightSeeds, static_cast<int>(sizeof(hknightSeeds) / sizeof(hknightSeeds[0])), 2, {42, 54}, {53, 62}},
    {modelmeta::Id::Dog, 655, dogSeeds, static_cast<int>(sizeof(dogSeeds) / sizeof(dogSeeds[0])), 2, {8, 17}, {16, 25}},
    {modelmeta::Id::Wizard, 310, wizardSeeds, static_cast<int>(sizeof(wizardSeeds) / sizeof(wizardSeeds[0])), 1, {46, 0}, {53, 0}},
    {modelmeta::Id::Zombie, 481, zombieSeeds, static_cast<int>(sizeof(zombieSeeds) / sizeof(zombieSeeds[0])), 2, {103, 162}, {116, 178}},
    {modelmeta::Id::Demon, 1095, demonSeeds, static_cast<int>(sizeof(demonSeeds) / sizeof(demonSeeds[0])), 1, {45, 0}, {53, 0}, 24},
    {modelmeta::Id::Shambler, 648, shamblerSeeds, static_cast<int>(sizeof(shamblerSeeds) / sizeof(shamblerSeeds[0])), 1, {83, 0}, {93, 0}, 24},
    {modelmeta::Id::Grem, 123, gremSeeds, static_cast<int>(sizeof(gremSeeds) / sizeof(gremSeeds[0])), 2, {104, 116}, {115, 123}},
    {modelmeta::Id::Mummy, 177, mummySeeds, static_cast<int>(sizeof(mummySeeds) / sizeof(mummySeeds[0])), 2, {103, 162}, {116, 178}},
    {modelmeta::Id::Shalrath, 371, shalrathSeeds, static_cast<int>(sizeof(shalrathSeeds) / sizeof(shalrathSeeds[0])), 1, {16, 0}, {22, 0}},
    {modelmeta::Id::Scor, 235, scorSeeds, static_cast<int>(sizeof(scorSeeds) / sizeof(scorSeeds[0])), 1, {36, 0}, {40, 0}, 26, true},
    {modelmeta::Id::Mg3DogExplosive, 915, dogExplosiveSeeds, static_cast<int>(sizeof(dogExplosiveSeeds) / sizeof(dogExplosiveSeeds[0])), 2, {8, 17}, {16, 25}},
    {modelmeta::Id::Mg3Rknight, 1155, rknightSeeds, static_cast<int>(sizeof(rknightSeeds) / sizeof(rknightSeeds[0])), 2, {42, 54}, {53, 62}},
    {modelmeta::Id::Mg3OgreRocket, 982, ogreRocketSeeds, static_cast<int>(sizeof(ogreRocketSeeds) / sizeof(ogreRocketSeeds[0])), 2, {112, 126}, {125, 135}},
    {modelmeta::Id::Mg3ShamblerBlood, 1076, shamblerBloodSeeds, static_cast<int>(sizeof(shamblerBloodSeeds) / sizeof(shamblerBloodSeeds[0])), 1, {83, 0}, {93, 0}, 24},
    {modelmeta::Id::DwBrute, 876, dwBruteSeeds, static_cast<int>(sizeof(dwBruteSeeds) / sizeof(dwBruteSeeds[0])), 2, {199, 221}, {211, 233}, 22},
    {modelmeta::Id::Player, 733, playerSeeds, static_cast<int>(sizeof(playerSeeds) / sizeof(playerSeeds[0])), 2, {50, 61}, {60, 69}, 18, false, true},
    // clang-format on
    // A dead player's body as his avatar's own (avatardoll; QC vr_deathdoll.qc, Misc/quakevr/make_vrdoll.py): each build's body,
    // rigged by its authored rig only (quakevr/rigs/vrdoll*.rig2.txt; one frame, no death frames: no seeds, never derived).
    {modelmeta::Id::VrDollLean, 1250, nullptr, 0, 0, {0, 0}, {0, 0}},
    {modelmeta::Id::VrDoll, 1250, nullptr, 0, 0, {0, 0}, {0, 0}},
    {modelmeta::Id::VrDollBrawny, 1250, nullptr, 0, 0, {0, 0}, {0, 0}},
    {modelmeta::Id::VrDollFem, 1250, nullptr, 0, 0, {0, 0}, {0, 0}},
};

[[nodiscard]] const SeedTable* tableOf(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(model);
    for (const SeedTable& t : seedTables)
    {
        if (info.is(t.model))
        {
            return &t;
        }
    }
    return nullptr;
}

// ----------------------------------------------------------------------------
// The rigid fit (Horn, "Closed-form solution of absolute orientation using unit quaternions", 1987): the rotation that
// best carries centred points a onto centred points b is the eigenvector of the largest eigenvalue of a symmetric 4x4.

// A symmetric 4x4's eigenvector of its largest eigenvalue (cyclic Jacobi).
glm::quat largestEigenQuat(float n[4][4])
{
    float v[4][4] = {{1.f, 0.f, 0.f, 0.f}, {0.f, 1.f, 0.f, 0.f}, {0.f, 0.f, 1.f, 0.f}, {0.f, 0.f, 0.f, 1.f}};
    for (int sweep = 0; sweep < 24; sweep++)
    {
        float off = 0.f;
        for (int p = 0; p < 4; p++)
        {
            for (int q = p + 1; q < 4; q++)
            {
                off += n[p][q] * n[p][q];
            }
        }
        if (off < 1e-18f)
        {
            break;
        }
        for (int p = 0; p < 3; p++)
        {
            for (int q = p + 1; q < 4; q++)
            {
                if (za::abs(n[p][q]) < 1e-20f)
                {
                    continue;
                }
                const float theta = (n[q][q] - n[p][p]) / (2.f * n[p][q]);
                const float t     = (theta >= 0.f ? 1.f : -1.f) / (za::abs(theta) + za::sqrt(theta * theta + 1.f));
                const float c = 1.f / za::sqrt(t * t + 1.f), s = t * c;
                for (int k = 0; k < 4; k++)
                {
                    const float a = n[k][p], b = n[k][q];
                    n[k][p] = c * a - s * b;
                    n[k][q] = s * a + c * b;
                }
                for (int k = 0; k < 4; k++)
                {
                    const float a = n[p][k], b = n[q][k];
                    n[p][k] = c * a - s * b;
                    n[q][k] = s * a + c * b;
                }
                for (int k = 0; k < 4; k++)
                {
                    const float a = v[k][p], b = v[k][q];
                    v[k][p] = c * a - s * b;
                    v[k][q] = s * a + c * b;
                }
            }
        }
    }
    int best = 0;
    for (int i = 1; i < 4; i++)
    {
        if (n[i][i] > n[best][best])
        {
            best = i;
        }
    }
    const glm::quat q{v[0][best], v[1][best], v[2][best], v[3][best]}; // (w, x, y, z)
    const float     len = glm::length(q);
    return len > 1e-12f ? q / len : glm::quat{1.f, 0.f, 0.f, 0.f};
}

// Accumulates point pairs (rest a, posed b) and gives the best rigid transform b = rot * a + pos.
struct Fit
{
    glm::vec3 sa{0.f}, sb{0.f};
    float     s[3][3]{}; // sum of a_i b_j
    int       n{0};

    void add(const glm::vec3& a, const glm::vec3& b)
    {
        sa += a;
        sb += b;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                s[i][j] += a[i] * b[j];
            }
        }
        n++;
    }

    void solve(glm::quat& rot, glm::vec3& pos) const
    {
        if (n == 0)
        {
            rot = glm::quat{1.f, 0.f, 0.f, 0.f};
            pos = glm::vec3{0.f};
            return;
        }
        const float     inv = 1.f / static_cast<float>(n);
        const glm::vec3 ca = sa * inv, cb = sb * inv;
        float           m[3][3];
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                m[i][j] = s[i][j] - static_cast<float>(n) * ca[i] * cb[j];
            }
        }
        const float sxx = m[0][0], sxy = m[0][1], sxz = m[0][2], syx = m[1][0], syy = m[1][1], syz = m[1][2],
                    szx = m[2][0], szy = m[2][1], szz = m[2][2];
        float       nm[4][4] = {{sxx + syy + szz, syz - szy, szx - sxz, sxy - syx},
                                {syz - szy, sxx - syy - szz, sxy + syx, szx + sxz},
                                {szx - sxz, sxy + syx, -sxx + syy - szz, syz + szy},
                                {sxy - syx, szx + sxz, syz + szy, -sxx - syy + szz}};
        rot                  = largestEigenQuat(nm);
        pos                  = cb - rot * ca;
    }
};

// ... weighted: the best rigid transform for pairs each weighing `w` (the authored rig's blended vertices).
struct WeightedFit
{
    glm::vec3 sa{0.f}, sb{0.f};
    float     s[3][3]{};
    float     w{0.f};
    int       n{0};

    void add(const glm::vec3& a, const glm::vec3& b, float k)
    {
        sa += a * k;
        sb += b * k;
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                s[i][j] += k * a[i] * b[j];
            }
        }
        w += k;
        n++;
    }

    void solve(glm::quat& rot, glm::vec3& pos) const
    {
        if (w <= 1e-9f)
        {
            rot = glm::quat{1.f, 0.f, 0.f, 0.f};
            pos = glm::vec3{0.f};
            return;
        }
        const glm::vec3 ca = sa / w, cb = sb / w;
        float           m[3][3];
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                m[i][j] = s[i][j] - w * ca[i] * cb[j];
            }
        }
        const float sxx = m[0][0], sxy = m[0][1], sxz = m[0][2], syx = m[1][0], syy = m[1][1], syz = m[1][2],
                    szx = m[2][0], szy = m[2][1], szz = m[2][2];
        float       nm[4][4] = {{sxx + syy + szz, syz - szy, szx - sxz, sxy - syx},
                                {syz - szy, sxx - syy - szz, sxy + syx, szx + sxz},
                                {szx - sxz, sxy + syx, -sxx + syy - szz, syz + szy},
                                {sxy - syx, szx + sxz, syz + szy, -sxx - syy + szz}};
        rot                  = largestEigenQuat(nm);
        pos                  = cb - rot * ca;
    }
};

// ----------------------------------------------------------------------------
// The derivation.

struct Mesh
{
    int                   nv{0}, np{0};
    za::Vector<glm::vec3> p;             // [pose * nv + v]
    za::Vector<int>       rep;           // each vertex's welded representative (the first of its place in every pose)
    za::Vector<int>       adjStart, adj; // the representatives' neighbours (CSR, by representative)

    [[nodiscard]] const glm::vec3& at(int pose, int v) const
    {
        return p[static_cast<za::SizeT>(pose * nv + v)];
    }
};

bool loadMesh(const aliashdr_t* hdr, Mesh& m)
{
    m.nv           = hdr->numverts;
    m.np           = hdr->numposes;
    const auto* tv = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    m.p.resize(static_cast<za::SizeT>(m.nv * m.np));
    for (int pose = 0; pose < m.np; pose++)
    {
        for (int v = 0; v < m.nv; v++)
        {
            const trivertx_t& t                          = tv[pose * m.nv + v];
            m.p[static_cast<za::SizeT>(pose * m.nv + v)] = glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                                                                     t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                                                                     t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
        }
    }

    // Welded: the same bytes in every pose (the copies along the skin's seams).
    m.rep.resize(static_cast<za::SizeT>(m.nv));
    ankerl::unordered_dense::map<za::U64, int> first;
    for (int v = 0; v < m.nv; v++)
    {
        za::U64 h = 1469598103934665603ull;
        for (int pose = 0; pose < m.np; pose++)
        {
            const trivertx_t& t = tv[pose * m.nv + v];
            h = (h ^
                 (static_cast<za::U64>(t.v[0]) | static_cast<za::U64>(t.v[1]) << 8 | static_cast<za::U64>(t.v[2]) << 16)) *
                1099511628211ull;
        }
        m.rep[static_cast<za::SizeT>(v)] = v;
        const auto it                    = first.find(h);
        if (it == first.end())
        {
            first.emplace(h, v);
            continue;
        }
        const int u    = it->second;
        bool      same = true;
        for (int pose = 0; pose < m.np && same; pose++)
        {
            const trivertx_t& a = tv[pose * m.nv + v];
            const trivertx_t& b = tv[pose * m.nv + u];
            same                = a.v[0] == b.v[0] && a.v[1] == b.v[1] && a.v[2] == b.v[2];
        }
        if (same)
        {
            m.rep[static_cast<za::SizeT>(v)] = u;
        }
    }

    // The triangles' edges between representatives.
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    za::Vector<za::U64> edges;
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        int c[3];
        for (int k = 0; k < 3; k++)
        {
            c[k] = desc[idx[i + k]].vertindex;
        }
        if (c[0] == c[1] || c[1] == c[2] || c[0] == c[2])
        {
            continue; // (a triangle with a repeated corner draws nothing and joins nothing: the ogre's chainsaw to his hand)
        }
        for (int k = 0; k < 3; k++)
        {
            c[k] = m.rep[static_cast<za::SizeT>(c[k])];
        }
        for (int k = 0; k < 3; k++)
        {
            const int a = c[k], b = c[(k + 1) % 3];
            if (a != b)
            {
                edges.pushBack(static_cast<za::U64>(a) << 32 | static_cast<za::U64>(b));
                edges.pushBack(static_cast<za::U64>(b) << 32 | static_cast<za::U64>(a));
            }
        }
    }
    za::Vector<int> count(static_cast<za::SizeT>(m.nv + 1), 0);
    for (const za::U64 e : edges)
    {
        count[static_cast<za::SizeT>(e >> 32) + 1]++;
    }
    m.adjStart.resize(static_cast<za::SizeT>(m.nv + 1), 0);
    for (int v = 0; v < m.nv; v++)
    {
        m.adjStart[static_cast<za::SizeT>(v + 1)] = m.adjStart[static_cast<za::SizeT>(v)] +
                                                    count[static_cast<za::SizeT>(v + 1)];
    }
    m.adj.resize(edges.size());
    za::Vector<int> fill(m.adjStart.data(), m.adjStart.data() + m.adjStart.size());
    for (const za::U64 e : edges)
    {
        const int a                                                      = static_cast<int>(e >> 32);
        m.adj[static_cast<za::SizeT>(fill[static_cast<za::SizeT>(a)]++)] = static_cast<int>(e & 0xffffffffu);
    }
    return true;
}

// Each label's rigid transform per pose, fitted to its members (the representatives labelled so).
qvr::jobs::Site fitSite{"ragdoll fit"}; // (Transforms::fit's poses: vr_jobs_sites)

struct Transforms
{
    int                   labels{0}, np{0};
    za::Vector<glm::quat> rot;
    za::Vector<glm::vec3> pos;
    za::Vector<int>       members;

    void fit(const Mesh& m, const za::Vector<int>& reps, const za::Vector<int>& label, int count)
    {
        labels = count;
        np     = m.np;
        rot.resize(static_cast<za::SizeT>(count * np));
        pos.resize(static_cast<za::SizeT>(count * np));
        members.clear();
        members.resize(static_cast<za::SizeT>(count), 0);
        for (const int v : reps)
        {
            const int l = label[static_cast<za::SizeT>(v)];
            if (l >= 0 && l < count)
            {
                members[static_cast<za::SizeT>(l)]++;
            }
        }
        // (each pose's fits its own: the poses shared out on the pool, the same numbers as one after another; a rig is
        // derived again and again in refine, its model's poses each time: tens to hundreds of milliseconds a model)
        qvr::jobs::parallelFor(fitSite,
                               static_cast<za::SizeT>(za::max(np, 0)),
                               4,
                               [&](za::SizeT begin, za::SizeT end)
        {
            za::Vector<Fit> fits(static_cast<za::SizeT>(count));
            for (int pose = static_cast<int>(begin); pose < static_cast<int>(end); pose++)
            {
                for (Fit& f : fits)
                {
                    f = Fit{};
                }
                for (const int v : reps)
                {
                    const int l = label[static_cast<za::SizeT>(v)];
                    if (l >= 0 && l < count)
                    {
                        fits[static_cast<za::SizeT>(l)].add(m.at(0, v), m.at(pose, v));
                    }
                }
                for (int l = 0; l < count; l++)
                {
                    fits[static_cast<za::SizeT>(l)].solve(rot[static_cast<za::SizeT>(l * np + pose)],
                                                          pos[static_cast<za::SizeT>(l * np + pose)]);
                }
            }
        });
    }

    // How badly label l's transforms carry vertex v (the squared distances summed over the poses).
    [[nodiscard]] float error(const Mesh& m, int l, int v) const
    {
        if (members[static_cast<za::SizeT>(l)] < 3)
        {
            return 1e30f;
        }
        const glm::vec3 r = m.at(0, v);
        float           e = 0.f;
        for (int pose = 0; pose < np; pose++)
        {
            const za::SizeT i = static_cast<za::SizeT>(l * np + pose);
            const glm::vec3 d = rot[i] * r + pos[i] - m.at(pose, v);
            e += glm::dot(d, d);
        }
        return e;
    }
};

// Reassigns each representative to the label (its own, or a neighbour's) whose transforms carry it best, until none
// moves. `fixed`: labels that never change (loose pieces). Returns the rms error (units).
float refine(const Mesh& m, const za::Vector<int>& reps, za::Vector<int>& label, int count, int maxIterations, Transforms& t)
{
    float total = 0.f;
    for (int it = 0; it < maxIterations; it++)
    {
        t.fit(m, reps, label, count);
        int changed = 0;
        total       = 0.f;
        for (const int v : reps)
        {
            const int own = label[static_cast<za::SizeT>(v)];
            if (own < 0 || own >= count)
            {
                continue;
            }
            int   best  = own;
            float bestE = t.error(m, own, v);
            for (int k = m.adjStart[static_cast<za::SizeT>(v)]; k < m.adjStart[static_cast<za::SizeT>(v) + 1]; k++)
            {
                const int l = label[static_cast<za::SizeT>(m.adj[static_cast<za::SizeT>(k)])];
                if (l == best || l < 0 || l >= count)
                {
                    continue;
                }
                const float e = t.error(m, l, v);
                if (e < bestE)
                {
                    bestE = e;
                    best  = l;
                }
            }
            total += bestE < 1e29f ? bestE : 0.f;
            if (best != own)
            {
                label[static_cast<za::SizeT>(v)] = best;
                changed++;
            }
        }
        if (changed == 0)
        {
            break;
        }
    }
    t.fit(m, reps, label, count);
    return za::sqrt(total / static_cast<float>(za::max<za::SizeT>(reps.size(), 1) * static_cast<za::SizeT>(m.np)));
}

// derive's bones no motion cluster went to: each one its parent's vertices (labelled) past its pivot, on the side away
// from the parent's pivot, when that leaves both 3 or more (else it stays empty: no ragdoll).
void adoptPastPivot(const Mesh& m, const za::Vector<int>& moving, const SeedTable& table, za::Vector<int>& label)
{
    za::Vector<int> count(static_cast<za::SizeT>(table.count), 0);
    for (const int v : moving)
    {
        const int l = label[static_cast<za::SizeT>(v)];
        count[static_cast<za::SizeT>(l)] += l >= 0 && l < table.count ? 1 : 0;
    }
    for (int b = 0; b < table.count; b++)
    {
        const Seed& s = table.seeds[b];
        if (count[static_cast<za::SizeT>(b)] > 0 || s.parent < 0)
        {
            continue;
        }
        const glm::vec3 axis = s.pivot - table.seeds[s.parent].pivot;
        if (glm::dot(axis, axis) < 1e-6f)
        {
            continue;
        }
        const auto past = [&](int v)
        { return label[static_cast<za::SizeT>(v)] == s.parent && glm::dot(m.at(0, v) - s.pivot, axis) > 0.f; };
        int n = 0;
        for (const int v : moving)
        {
            n += past(v) ? 1 : 0;
        }
        if (n < 3 || count[static_cast<za::SizeT>(s.parent)] - n < 3)
        {
            continue;
        }
        for (const int v : moving)
        {
            if (past(v))
            {
                label[static_cast<za::SizeT>(v)] = b;
            }
        }
        count[static_cast<za::SizeT>(s.parent)] -= n;
        count[static_cast<za::SizeT>(b)] += n;
    }
}

// What derive has to say, said by the main thread after it (the rigs are made on the pool: warmRigs).
struct DeriveLog
{
    bool developer{true}; // Con_DPrintf, else Con_Printf
    char text[256]{};
};

void sayLog(const DeriveLog& log)
{
    if (log.text[0])
    {
        if (log.developer)
        {
            Con_DPrintf("%s", log.text);
        }
        else
        {
            Con_Printf("%s", log.text);
        }
    }
}

// derive's working state, from phase to phase (derive below: its phases in the order they run).
struct DeriveWork
{
    Mesh               m;
    za::Vector<int>    piece; // each vertex's piece (welded), -1 none
    za::Vector<int>    pieceSize;
    int                body{0};     // the largest piece
    za::Vector<int>    reps;        // the welded vertices' representatives
    za::Vector<int>    loosePieces; // the loose pieces' ids
    za::Vector<za::U8> isLoose;
    int                looseBones{0};
    za::Vector<int>    moving; // the representatives not in a loose piece
    za::Vector<int>    label;  // each representative's cluster, then its bone
    int                k{0};   // the clusters
    Transforms         t;
};

// The pieces (welded), the largest the body; a piece some pose hides is loose.
void derivePieces(DeriveWork& w)
{
    Mesh&            m         = w.m;
    za::Vector<int>& piece     = w.piece;
    za::Vector<int>& pieceSize = w.pieceSize;
    int&             body      = w.body;
    za::Vector<int>& reps      = w.reps;
    piece.resize(static_cast<za::SizeT>(m.nv), -1);
    za::Vector<int> stack;
    for (int v = 0; v < m.nv; v++)
    {
        if (m.rep[static_cast<za::SizeT>(v)] != v || piece[static_cast<za::SizeT>(v)] >= 0)
        {
            continue;
        }
        const int id = static_cast<int>(pieceSize.size());
        pieceSize.pushBack(0);
        piece[static_cast<za::SizeT>(v)] = id;
        stack.clear();
        stack.pushBack(v);
        while (!stack.empty())
        {
            const int u = stack.back();
            stack.popBack();
            pieceSize[static_cast<za::SizeT>(id)]++;
            for (int k = m.adjStart[static_cast<za::SizeT>(u)]; k < m.adjStart[static_cast<za::SizeT>(u) + 1]; k++)
            {
                const int w = m.adj[static_cast<za::SizeT>(k)];
                if (piece[static_cast<za::SizeT>(w)] < 0)
                {
                    piece[static_cast<za::SizeT>(w)] = id;
                    stack.pushBack(w);
                }
            }
        }
    }
    body = 0;
    for (int i = 1; i < static_cast<int>(pieceSize.size()); i++)
    {
        body = pieceSize[static_cast<za::SizeT>(i)] > pieceSize[static_cast<za::SizeT>(body)] ? i : body;
    }
    for (int v = 0; v < m.nv; v++)
    {
        if (m.rep[static_cast<za::SizeT>(v)] == v)
        {
            reps.pushBack(v);
        }
    }
}

// The loose pieces: those a frame hides, all of each at one point (the weapon he drops as he dies, which
// vr_monstermods.cpp collapses in his death frames: the grunt's shotgun, the knight's sword, the ogre's chainsaw in
// four pieces). One loose bone for them all, after the seeds'. A piece of the body that only parts from it (the
// knight's right gauntlet) is the body's: clustered with it.
void deriveLoose(DeriveWork& w, const SeedTable& table)
{
    Mesh&               m           = w.m;
    za::Vector<int>&    piece       = w.piece;
    za::Vector<int>&    pieceSize   = w.pieceSize;
    int&                body        = w.body;
    za::Vector<int>&    reps        = w.reps;
    za::Vector<int>&    loosePieces = w.loosePieces;
    za::Vector<za::U8>& isLoose     = w.isLoose;
    int&                looseBones  = w.looseBones;
    isLoose.resize(pieceSize.size(), 0);
    for (int id = 0; id < static_cast<int>(pieceSize.size()) && table.count < maxBones; id++)
    {
        if (id == body || pieceSize[static_cast<za::SizeT>(id)] < 4)
        {
            continue;
        }
        bool hidden = false;
        for (int pose = 0; pose < m.np && !hidden; pose++)
        {
            glm::vec3 lo{1e30f}, hi{-1e30f};
            for (const int v : reps)
            {
                if (piece[static_cast<za::SizeT>(v)] == id)
                {
                    lo = glm::min(lo, m.at(pose, v));
                    hi = glm::max(hi, m.at(pose, v));
                }
            }
            hidden = za::max(hi.x - lo.x, za::max(hi.y - lo.y, hi.z - lo.z)) < 0.5f;
        }
        if (hidden || table.looseWeapons || table.looseKept)
        {
            isLoose[static_cast<za::SizeT>(id)] = 1;
            loosePieces.pushBack(id);
        }
    }

    // The loose bones: one for them all, or one each (loosePerPiece; never past maxBones).
    looseBones = loosePieces.empty()   ? 0
                 : table.loosePerPiece ? za::min(static_cast<int>(loosePieces.size()), maxBones - table.count)
                                       : 1;
}

// The motion clusters: the farthest trajectories as the first centres, then each representative to its nearest
// centre, then refined by the clusters' rigid motion.
void deriveClusters(DeriveWork& w, const SeedTable& table, Rig& rig)
{
    Mesh&               m       = w.m;
    za::Vector<int>&    piece   = w.piece;
    za::Vector<int>&    reps    = w.reps;
    za::Vector<za::U8>& isLoose = w.isLoose;
    za::Vector<int>&    moving  = w.moving;
    za::Vector<int>&    label   = w.label;
    int&                k       = w.k;
    Transforms&         t       = w.t;
    for (const int v : reps)
    {
        if (!isLoose[static_cast<za::SizeT>(piece[static_cast<za::SizeT>(v)])])
        {
            moving.pushBack(v);
        }
    }
    const auto trajDist = [&](int a, int b)
    {
        float d = 0.f;
        for (int pose = 0; pose < m.np; pose++)
        {
            const glm::vec3 e = m.at(pose, a) - m.at(pose, b);
            d += glm::dot(e, e);
        }
        return d;
    };
    za::Vector<int>   centres;
    za::Vector<float> nearestD(static_cast<za::SizeT>(m.nv), 1e30f);
    centres.pushBack(moving[0]);
    while (static_cast<int>(centres.size()) < table.clusters &&
           static_cast<int>(centres.size()) < static_cast<int>(moving.size()))
    {
        const int c        = centres.back();
        int       farthest = -1;
        float     farD     = -1.f;
        for (const int v : moving)
        {
            float& d = nearestD[static_cast<za::SizeT>(v)];
            d        = za::min(d, trajDist(v, c));
            if (d > farD)
            {
                farD     = d;
                farthest = v;
            }
        }
        centres.pushBack(farthest);
    }
    k = static_cast<int>(centres.size());
    label.resize(static_cast<za::SizeT>(m.nv), -1);
    for (const int v : moving)
    {
        int   best  = 0;
        float bestD = 1e30f;
        for (int c = 0; c < k; c++)
        {
            const float d = trajDist(v, centres[static_cast<za::SizeT>(c)]);
            if (d < bestD)
            {
                bestD = d;
                best  = c;
            }
        }
        label[static_cast<za::SizeT>(v)] = best;
    }
    rig.clusterRms = refine(m, moving, label, k, 30, t);
}

// The clusters to the seeds' bones: each to the bone whose seed is nearest its middle in the rest pose (wholePieces:
// its middle in the body, and each other piece below).
void deriveBones(DeriveWork& w, const SeedTable& table)
{
    Mesh&               m           = w.m;
    za::Vector<int>&    piece       = w.piece;
    za::Vector<int>&    pieceSize   = w.pieceSize;
    int&                body        = w.body;
    za::Vector<int>&    reps        = w.reps;
    za::Vector<int>&    loosePieces = w.loosePieces;
    za::Vector<za::U8>& isLoose     = w.isLoose;
    int&                looseBones  = w.looseBones;
    za::Vector<int>&    moving      = w.moving;
    za::Vector<int>&    label       = w.label;
    int&                k           = w.k;
    const auto          nearestSeed = [&](const glm::vec3& at)
    {
        int   best  = 0;
        float bestD = 1e30f;
        for (int b = 0; b < table.count; b++)
        {
            const glm::vec3 d = at - table.seeds[b].centre;
            if (glm::dot(d, d) < bestD)
            {
                bestD = glm::dot(d, d);
                best  = b;
            }
        }
        return best;
    };
    za::Vector<int> boneOfCluster(static_cast<za::SizeT>(k), 0);
    for (int c = 0; c < k; c++)
    {
        glm::vec3 sum{0.f};
        int       n = 0;
        for (const int v : moving)
        {
            if (label[static_cast<za::SizeT>(v)] == c && (!table.wholePieces || piece[static_cast<za::SizeT>(v)] == body))
            {
                sum += m.at(0, v);
                n++;
            }
        }
        if (n == 0)
        {
            continue;
        }
        boneOfCluster[static_cast<za::SizeT>(c)] = nearestSeed(sum / static_cast<float>(n));
    }
    for (const int v : moving)
    {
        label[static_cast<za::SizeT>(v)] = boneOfCluster[static_cast<za::SizeT>(label[static_cast<za::SizeT>(v)])];
    }
    if (table.wholePieces)
    {
        for (int id = 0; id < static_cast<int>(pieceSize.size()); id++)
        {
            if (id == body || isLoose[static_cast<za::SizeT>(id)])
            {
                continue;
            }
            glm::vec3 sum{0.f};
            int       n = 0;
            for (const int v : moving)
            {
                if (piece[static_cast<za::SizeT>(v)] == id)
                {
                    sum += m.at(0, v);
                    n++;
                }
            }
            if (n == 0)
            {
                continue;
            }
            const int b = nearestSeed(sum / static_cast<float>(n));
            for (const int v : moving)
            {
                if (piece[static_cast<za::SizeT>(v)] == id)
                {
                    label[static_cast<za::SizeT>(v)] = b;
                }
            }
        }
    }
    for (const int v : reps)
    {
        if (isLoose[static_cast<za::SizeT>(piece[static_cast<za::SizeT>(v)])])
        {
            // (Its own loose bone with loosePerPiece: the pieces in their order, the last ones sharing the last bone.)
            int k = 0;
            if (table.loosePerPiece)
            {
                while (k < static_cast<int>(loosePieces.size()) &&
                       loosePieces[static_cast<za::SizeT>(k)] != piece[static_cast<za::SizeT>(v)])
                {
                    k++;
                }
            }
            label[static_cast<za::SizeT>(v)] = table.count + za::min(k, looseBones - 1);
        }
    }
}

// The rig.
void deriveRig(DeriveWork& w, qmodel_t* model, const aliashdr_t* hdr, const SeedTable& table, int numBones, Rig& rig)
{
    Mesh&            m     = w.m;
    za::Vector<int>& reps  = w.reps;
    za::Vector<int>& label = w.label;
    Transforms&      t     = w.t;
    rig.model              = model;
    rig.numBones           = numBones;
    rig.numVerts           = m.nv;
    rig.numPoses           = m.np;
    rig.vertBone.resize(static_cast<za::SizeT>(m.nv));
    for (int v = 0; v < m.nv; v++)
    {
        rig.vertBone[static_cast<za::SizeT>(v)] = static_cast<za::U8>(
            label[static_cast<za::SizeT>(m.rep[static_cast<za::SizeT>(v)])]);
    }
    rig.triBones.clear();
    {
        const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            za::U32 bits = 0;
            for (int k = 0; k < 3; k++)
            {
                bits |= 1u << rig.vertBone[static_cast<za::SizeT>(desc[idx[i + k]].vertindex)];
            }
            bool known = false;
            for (const za::U32 b : rig.triBones)
            {
                known = known || b == bits;
            }
            if (!known)
            {
                rig.triBones.pushBack(bits);
            }
        }
    }
    rig.poseRot.resize(static_cast<za::SizeT>(m.np * numBones));
    rig.posePos.resize(static_cast<za::SizeT>(m.np * numBones));
    rig.poseHidden.resize(static_cast<za::SizeT>(m.np * numBones), 0);
    for (int pose = 0; pose < m.np; pose++)
    {
        za::Array<glm::vec3, maxBones> lo{}, hi{};
        for (int b = 0; b < numBones; b++)
        {
            lo[static_cast<za::SizeT>(b)] = glm::vec3{1e30f};
            hi[static_cast<za::SizeT>(b)] = glm::vec3{-1e30f};
        }
        for (const int v : reps)
        {
            const int b                   = label[static_cast<za::SizeT>(v)];
            lo[static_cast<za::SizeT>(b)] = glm::min(lo[static_cast<za::SizeT>(b)], m.at(pose, v));
            hi[static_cast<za::SizeT>(b)] = glm::max(hi[static_cast<za::SizeT>(b)], m.at(pose, v));
        }
        for (int b = 0; b < numBones; b++)
        {
            const glm::vec3 size = hi[static_cast<za::SizeT>(b)] - lo[static_cast<za::SizeT>(b)];
            rig.poseHidden[static_cast<za::SizeT>(pose * numBones + b)] = za::max(size.x, za::max(size.y, size.z)) < 0.5f ? 1 : 0;
        }
    }
    for (int pose = 0; pose < m.np; pose++)
    {
        for (int b = 0; b < numBones; b++)
        {
            rig.poseRot[static_cast<za::SizeT>(pose * numBones + b)] = t.rot[static_cast<za::SizeT>(b * m.np + pose)];
            rig.posePos[static_cast<za::SizeT>(pose * numBones + b)] = t.pos[static_cast<za::SizeT>(b * m.np + pose)];
        }
    }
    for (int b = 0; b < numBones; b++)
    {
        Bone& bone = rig.bones[b];
        bone.points.clear();
        for (const int v : reps)
        {
            if (label[static_cast<za::SizeT>(v)] == b)
            {
                bone.points.pushBack(m.at(0, v));
            }
        }
        if (b >= table.count)
        {
            glm::vec3 mid{0.f};
            for (const glm::vec3& p : bone.points)
            {
                mid += p;
            }
            mid /= static_cast<float>(za::max<za::SizeT>(bone.points.size(), 1));
            ZA_STRCPY(bone.name, "loose");
            bone.parent = -1;
            bone.joint  = Joint::Loose;
            bone.pivot = bone.end = mid;
            continue;
        }
        const Seed& s = table.seeds[b];
        ZA_STRNCPY(bone.name, s.name, sizeof(bone.name) - 1);
        bone.role = modelmeta::boneRole(s.name);
        if (bone.role == modelmeta::BoneRole::Head)
        {
            rig.head = b;
        }
        bone.parent  = s.parent;
        bone.joint   = s.joint;
        bone.pivot   = s.pivot;
        bone.end     = s.end;
        bone.capsule = s.capsule;
        bone.cone    = s.cone * deg;
        bone.twist   = s.twist * deg;
        if (s.joint == Joint::Hinge)
        {
            // Its axis from how it bends at rest (the parent's direction crossed with its own: bending further turns
            // it that way); nearly straight, the table's.
            const Seed&     p = table.seeds[s.parent];
            const glm::vec3 u = glm::normalize(p.end - p.pivot), l = glm::normalize(s.end - s.pivot);
            const glm::vec3 c    = glm::cross(u, l);
            const float     bend = za::acos(za::clamp(glm::dot(u, l), -1.f, 1.f));
            bone.hinge           = glm::length(c) > 0.2f && !s.keepHinge ? glm::normalize(c) : s.hinge;
            float rest           = glm::dot(glm::cross(u, l), bone.hinge) >= 0.f ? bend : -bend;
            if (s.keepHinge)
            {
                // (Its bend about that axis: the two directions flattened across it.)
                const glm::vec3 h = glm::normalize(s.hinge), uf = u - h * glm::dot(u, h), lf = l - h * glm::dot(l, h);
                rest = za::atan2(glm::dot(glm::cross(uf, lf), h), glm::dot(uf, lf));
            }
            bone.lower = -za::max(rest - 3.f * deg, 0.f);
            bone.upper = za::max(s.flex * deg - rest, 5.f * deg);
        }
    }
    const SeedTable& tb = table;
    rig.hideLoose       = tb.looseWeapons;
    rig.looseInHands    = tb.loosePerPiece || tb.looseKept;
    // A loose piece tucked away in the rest pose (the zombie's and the mummy's flesh, shrunk inside the chest until he
    // throws it): its ragdoll part would be that speck (a part is its rest pose's hull), its 3 kg in a fraction of a
    // unit, welded in a knocked-down one's chest 166 times denser than the body and whirling
    // so fast it shook the whole ragdoll apart (a judo-thrown mummy's parts hitting the floor at 4000-12000 u/s, fall
    // damage on flat ground; archive/ROUND22.md). Hidden in every ragdoll, as the player's weapons are.
    for (int b = table.count; b < numBones; b++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): table.count >= 0
        const Bone& bone = rig.bones[b];
        glm::vec3   lo{1e30f}, hi{-1e30f};
        for (const glm::vec3& p : bone.points)
        {
            lo = glm::min(lo, p);
            hi = glm::max(hi, p);
        }
        if (bone.joint == Joint::Loose && !bone.points.empty() &&
            za::max(hi.x - lo.x, za::max(hi.y - lo.y, hi.z - lo.z)) < looseSpeck)
        {
            rig.hideLoose = true;
        }
    }
    rig.deaths = tb.deaths;
    for (int i = 0; i < tb.deaths; i++)
    {
        rig.deathFirst[i] = tb.deathFirst[i];
        rig.deathLast[i]  = tb.deathLast[i];
    }
}

// Any thread: reads the model's data `hdr` (Mod_Extradata, taken on the main thread: Cache_Check relinks the cache's
// LRU list, which a worker must never touch; the cache does not move while the pool runs this) and writes `rig` and
// `log` only.
bool derive(qmodel_t* model, const aliashdr_t* hdr, const SeedTable& table, Rig& rig, DeriveLog& log)
{
    const double t0 = Sys_DoubleTime();
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || Mod_NextSurface(const_cast<aliashdr_t*>(hdr)) ||
        hdr->numverts != table.numVerts || hdr->numposes < 2 || table.count > maxBones)
    {
        // (Said once a model, not only to developers: another .mdl or an .md5 in its place, a model pack's, leaves that
        // monster's dead without ragdolls; a player's console shows why. rigFor remembers the failure.)
        log.developer = false;
        q_snprintf(log.text,
                   sizeof(log.text),
                   "ragdoll: %s is not the model its seed table was made for (%d vertices, the table's %d; pose type %d; %d poses; "
                   "surfaces %s)\n",
                   model->name,
                   hdr ? hdr->numverts : -1,
                   table.numVerts,
                   hdr ? static_cast<int>(hdr->poseverttype) : -1,
                   hdr ? hdr->numposes : -1,
                   hdr && Mod_NextSurface(const_cast<aliashdr_t*>(hdr)) ? "several" : "one");
        return false;
    }
    DeriveWork w;
    Mesh&      m = w.m;
    loadMesh(hdr, m);

    derivePieces(w);
    deriveLoose(w, table);
    deriveClusters(w, table, rig);
    deriveBones(w, table);
    za::Vector<int>& reps       = w.reps;
    int&             looseBones = w.looseBones;
    za::Vector<int>& moving     = w.moving;
    za::Vector<int>& label      = w.label;
    Transforms&      t          = w.t;

    // A bone no cluster went to (its seed's middle in the weapon its hand held when the table was measured, the weapon
    // since loose: the hunter ogres' and the death guard's hands, the death knight's sword hand): its parent's
    // vertices past its pivot (away from the parent's), the motions' refining then moving the boundary.
    adoptPastPivot(m, moving, table, label);
    rig.boneRms        = refine(m, moving, label, table.count, 40, t);
    const int numBones = table.count + looseBones;
    for (int b = 0; b < table.count; b++)
    {
        if (t.members[static_cast<za::SizeT>(b)] < 3)
        {
            log.developer = false;
            q_snprintf(log.text,
                       sizeof(log.text),
                       "ragdoll: %s: bone %s got %d vertices: no ragdoll (each bone's:",
                       model->name,
                       table.seeds[b].name,
                       t.members[static_cast<za::SizeT>(b)]);
            for (int c = 0; c < table.count; c++)
            {
                const za::SizeT len = ZA_STRLEN(log.text);
                q_snprintf(log.text + len, sizeof(log.text) - len, " %d", t.members[static_cast<za::SizeT>(c)]);
            }
            const za::SizeT len = ZA_STRLEN(log.text);
            q_snprintf(log.text + len, sizeof(log.text) - len, ")\n");
            return false;
        }
    }
    t.fit(m, reps, label, numBones); // (the loose pieces' too)

    deriveRig(w, model, hdr, table, numBones, rig);
    za::Vector<int>& loosePieces = w.loosePieces;
    rig.deriveMs                 = (Sys_DoubleTime() - t0) * 1000.0;
    q_snprintf(log.text,
               sizeof(log.text),
               "ragdoll: %s rigged: %d bones (%d loose), clusters %.2f, bones %.2f units rms, %.1f ms\n",
               model->name,
               numBones,
               static_cast<int>(loosePieces.size()),
               rig.clusterRms,
               rig.boneRms,
               rig.deriveMs);
    return true;
}

// ----------------------------------------------------------------------------
// archive/ROUND22.md, "Grunt rig, stage 2": the authored rig (vr_rig2.cpp, quakevr/rigs/<model>.rig2.txt) as the
// ragdoll rig, not derived: its bones in its order (its "weapon", fixed on the right hand, a loose bone), its joints and
// limits (Bone::framed: a ball's elliptical cone round its swing's middle, a hinge's range from its rest bend), each
// part's hull of the vertices weighing at least hullShare on it, each vertex's blended weights (Rig::weights; vertBone
// its heaviest), and each frame's bone motions fitted to the frame's vertices by their weights (Horn's, weighted), each
// bone's pivot held to its parent's as fitted (a heavy pair: the small bones, a clavicle or a hand, keep to their joints).
constexpr float hullShare = 0.5f;  // a vertex in a part's hull with at least this weight on its bone
constexpr float fitShare  = 0.25f; // ... in its bone's fit with at least this (weighing its weight)

bool fromAuthored(qmodel_t* model, const aliashdr_t* hdr, const SeedTable& table, const rig2::Rig& a, Rig& rig, DeriveLog& log)
{
    const double t0 = Sys_DoubleTime();
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numverts != table.numVerts ||
        Mod_NextSurface(const_cast<aliashdr_t*>(hdr)) || a.numBones < 2 || a.numBones > maxBones ||
        static_cast<int>(a.weights.size()) != hdr->numverts)
    {
        q_snprintf(log.text,
                   sizeof(log.text),
                   "ragdoll: %s: its authored rig doesn't fit it (%d bones, %d weights, %d vertices): "
                   "the derived rig\n",
                   model->name,
                   a.numBones,
                   static_cast<int>(a.weights.size()),
                   hdr ? hdr->numverts : 0);
        log.developer = false;
        return false;
    }
    Mesh m;
    if (!loadMesh(hdr, m))
    {
        return false;
    }
    const int nb = a.numBones, nv = m.nv, np = m.np;
    rig.model    = model;
    rig.authored = true;
    rig.numBones = nb;
    rig.numVerts = nv;
    rig.numPoses = np;
    for (int b = 0; b < nb; b++)
    {
        const rig2::Bone& s    = a.bones[b];
        Bone&             bone = rig.bones[b];
        q_strlcpy(bone.name, s.name, sizeof(bone.name));
        bone.role   = modelmeta::boneRole(bone.name);
        rig.head    = bone.role == modelmeta::BoneRole::Head ? b : rig.head;
        bone.pivot  = s.pivot;
        bone.end    = s.end;
        bone.parent = s.parent;
        if (s.joint == rig2::Joint::Fixed)
        {
            bone.joint  = Joint::Loose; // (his gun: dropped as he dies, welded to his hand when knocked down)
            bone.parent = -1;
            continue;
        }
        if (s.joint == rig2::Joint::Root)
        {
            bone.joint = Joint::Root;
            continue;
        }
        const rig2::PhysJoint j = rig2::physJoint(a, b);
        bone.framed             = true;
        bone.frameA             = j.frameA;
        bone.frameB             = j.frameB;
        if (s.joint == rig2::Joint::Ball)
        {
            bone.joint = Joint::Ball;
            bone.cone  = j.coneX;
            bone.coneY = j.coneY;
            bone.twist = j.twist;
        }
        else
        {
            bone.joint = Joint::Hinge;
            bone.hinge = glm::length(s.axis) > 1e-4f ? glm::normalize(s.axis) : glm::vec3{0.f, 1.f, 0.f};
            bone.lower = j.lower;
            bone.upper = j.upper;
        }
    }
    // The blended weights (the heaviest first), each vertex's heaviest bone.
    rig.weights.resize(static_cast<za::SizeT>(nv));
    rig.vertBone.resize(static_cast<za::SizeT>(nv), 0);
    for (int v = 0; v < nv; v++)
    {
        const rig2::Weights&  w                       = a.weights[static_cast<za::SizeT>(v)];
        ragdoll::VertWeights& o                       = rig.weights[static_cast<za::SizeT>(v)];
        int                   order[rig2::maxWeights] = {0, 1, 2, 3};
        const int             n                       = za::clamp(w.n, 0, 4);
        for (int i = 0; i < n; i++)
        {
            for (int k = i + 1; k < n; k++)
            {
                if (w.w[order[k]] > w.w[order[i]])
                {
                    const int x = order[i];
                    order[i]    = order[k];
                    order[k]    = x;
                }
            }
        }
        o.n = 0;
        for (int i = 0; i < n; i++)
        {
            const int bone = w.bone[order[i]];
            if (bone < 0 || bone >= nb || w.w[order[i]] <= 0.f)
            {
                continue;
            }
            o.bone[o.n] = static_cast<za::U8>(bone);
            o.w[o.n]    = w.w[order[i]];
            o.n++;
        }
        if (o.n == 0)
        {
            o.n       = 1;
            o.bone[0] = 0;
            o.w[0]    = 1.f;
        }
        float sum = 0.f;
        for (int i = 0; i < o.n; i++)
        {
            sum += o.w[i];
        }
        for (int i = 0; i < o.n; i++)
        {
            o.w[i] /= za::max(sum, 1e-6f);
        }
        rig.vertBone[static_cast<za::SizeT>(v)] = o.bone[0];
    }
    const auto weightOn = [&](int v, int b)
    {
        const ragdoll::VertWeights& w = rig.weights[static_cast<za::SizeT>(v)];
        for (int i = 0; i < w.n; i++)
        {
            if (w.bone[i] == b)
            {
                return w.w[i];
            }
        }
        return 0.f;
    };
    za::Vector<int> reps; // (each place once)
    for (int v = 0; v < nv; v++)
    {
        if (m.rep[static_cast<za::SizeT>(v)] == v)
        {
            reps.pushBack(v);
        }
    }
    // The vertices a triangle draws: a piece cut out of the model (the enforcer's backpack, worn as its own entity since
    // enfpack, its vertices kept for the numbering) is no part of a hull (enfpack2: its chest's hull had the pack's box).
    za::Vector<za::U8> drawnVert(static_cast<za::SizeT>(hdr->numverts), za::U8{0});
    {
        const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        for (int i = 0; i < hdr->numindexes; i++)
        {
            const int v = idx[i] < hdr->numverts_vbo ? desc[idx[i]].vertindex : -1;
            if (v >= 0 && v < hdr->numverts)
            {
                drawnVert[static_cast<za::SizeT>(v)]                                = 1;
                drawnVert[static_cast<za::SizeT>(m.rep[static_cast<za::SizeT>(v)])] = 1; // (its welded representative)
            }
        }
    }
    // Each part's hull: its vertices weighing hullShare or more on it (else those it is the heaviest of), the drawn
    // ones (all of them for a part with none drawn: a held weapon's bone, as before).
    for (int b = 0; b < nb; b++)
    {
        Bone& bone      = rig.bones[b];
        bool  drawnOnly = false;
        for (const int v : reps)
        {
            drawnOnly = drawnOnly || (drawnVert[static_cast<za::SizeT>(v)] && rig.vertBone[static_cast<za::SizeT>(v)] == b);
        }
        const auto takes = [&](int v) { return !drawnOnly || drawnVert[static_cast<za::SizeT>(v)] != 0; };
        bone.points.clear();
        for (const int v : reps)
        {
            if (weightOn(v, b) >= hullShare && takes(v))
            {
                bone.points.pushBack(m.at(0, v));
            }
        }
        if (bone.points.size() < 4)
        {
            bone.points.clear();
            for (const int v : reps)
            {
                if (rig.vertBone[static_cast<za::SizeT>(v)] == b && takes(v))
                {
                    bone.points.pushBack(m.at(0, v));
                }
            }
        }
        // (enftank) A part left thin by the drawn ones (the enforcer's chest: most of it was the cut-out pack, 3 points
        // left, too few for agbody's body proxies, 8): its drawn vertices weighing a fifth or more on it as well.
        if (drawnOnly && bone.points.size() < 8)
        {
            bone.points.clear();
            for (const int v : reps)
            {
                if (drawnVert[static_cast<za::SizeT>(v)] != 0 &&
                    (weightOn(v, b) >= 0.2f || rig.vertBone[static_cast<za::SizeT>(v)] == b))
                {
                    bone.points.pushBack(m.at(0, v));
                }
            }
        }
        // A small part (the neck, a clavicle: a few vertices of their own, a sliver of a hull) jointed between two
        // big ones is too light for its joints (pulled apart, flung): a capsule along it as thick as its vertices lie
        // from it (all of them weighing fitShare or more on it) gives it its body's share.
        if (bone.joint != Joint::Loose && bone.points.size() < 24 && glm::length(bone.end - bone.pivot) > 0.5f)
        {
            const glm::vec3 a0 = bone.pivot, ab = bone.end - bone.pivot;
            float           sum = 0.f;
            int             n   = 0;
            for (const int v : reps)
            {
                if (weightOn(v, b) >= fitShare)
                {
                    const glm::vec3 p = m.at(0, v);
                    const float     u = za::clamp(glm::dot(p - a0, ab) / glm::dot(ab, ab), 0.f, 1.f);
                    sum += glm::length(p - (a0 + ab * u));
                    n++;
                }
            }
            bone.capsule = za::clamp(n ? sum / static_cast<float>(n) : 1.5f, 1.f, 3.5f);
        }
    }
    // Each frame's fits, parents first (the rig's order); a bone with too few vertices of its own carried by its parent.
    rig.poseRot.resize(static_cast<za::SizeT>(np * nb));
    rig.posePos.resize(static_cast<za::SizeT>(np * nb));
    rig.poseHidden.resize(static_cast<za::SizeT>(np * nb), 0);
    double    err2 = 0.0;
    za::SizeT errN = 0;
    for (int pose = 0; pose < np; pose++)
    {
        glm::quat* R = rig.poseRot.data() + static_cast<za::SizeT>(pose * nb);
        glm::vec3* T = rig.posePos.data() + static_cast<za::SizeT>(pose * nb);
        for (int b = 0; b < nb; b++)
        {
            const Bone& bone = rig.bones[b];
            WeightedFit f;
            glm::vec3   lo{1e30f}, hi{-1e30f};
            int         own = 0;
            for (const int v : reps)
            {
                const float w = weightOn(v, b);
                if (w >= fitShare)
                {
                    f.add(m.at(0, v), m.at(pose, v), w);
                }
                if (w >= hullShare)
                {
                    lo = glm::min(lo, m.at(pose, v));
                    hi = glm::max(hi, m.at(pose, v));
                    own++;
                }
            }
            const glm::vec3 size = hi - lo;
            rig.poseHidden[static_cast<za::SizeT>(pose * nb + b)] = own > 0 && za::max(size.x, za::max(size.y, size.z)) < 0.5f
                                                                        ? 1
                                                                        : 0;
            const int p = bone.parent;
            if (p >= 0 && p < b && bone.joint != Joint::Loose)
            {
                if (f.n < 3)
                {
                    R[b] = R[p];
                    T[b] = T[p];
                    continue;
                }
                const glm::vec3 joint = R[p] * bone.pivot + T[p]; // (its pivot where its parent carries it)
                f.add(bone.pivot, joint, za::max(1.f, 0.5f * f.w));
            }
            f.solve(R[b], T[b]);
        }
        // How near the blend of the fits comes to the frame (vr_ragdoll_info's "bones rms").
        for (const int v : reps)
        {
            const ragdoll::VertWeights& w = rig.weights[static_cast<za::SizeT>(v)];
            if (rig.poseHidden[static_cast<za::SizeT>(pose * nb + w.bone[0])])
            {
                continue;
            }
            glm::vec3 q{0.f};
            for (int i = 0; i < w.n; i++)
            {
                q += w.w[i] * (R[w.bone[i]] * m.at(0, v) + T[w.bone[i]]);
            }
            const glm::vec3 d = q - m.at(pose, v);
            err2 += static_cast<double>(glm::dot(d, d));
            errN++;
        }
    }
    rig.boneRms    = static_cast<float>(za::sqrt(err2 / static_cast<double>(za::max<za::SizeT>(errN, 1))));
    rig.clusterRms = 0.f;
    rig.triBones.clear();
    {
        const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
        const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
        {
            za::U32 bits = 0;
            for (int k = 0; k < 3; k++)
            {
                bits |= 1u << rig.vertBone[static_cast<za::SizeT>(desc[idx[i + k]].vertindex)];
            }
            bool known = false;
            for (const za::U32 b : rig.triBones)
            {
                known = known || b == bits;
            }
            if (!known)
            {
                rig.triBones.pushBack(bits);
            }
        }
    }
    rig.hideLoose    = table.looseWeapons;
    rig.looseInHands = table.loosePerPiece || table.looseKept;
    rig.deaths       = table.deaths;
    for (int i = 0; i < table.deaths; i++)
    {
        rig.deathFirst[i] = table.deathFirst[i];
        rig.deathLast[i]  = table.deathLast[i];
    }
    rig.deriveMs = (Sys_DoubleTime() - t0) * 1000.0;
    q_snprintf(log.text,
               sizeof(log.text),
               "ragdoll: %s rigged from its authored rig: %d bones, its blend %.2f units rms off its frames, "
               "%.1f ms\n",
               model->name,
               nb,
               rig.boneRms,
               rig.deriveMs);
    return true;
}

// ----------------------------------------------------------------------------
// The rigs kept on disk (vr_ragdoll_rig_cache; vr_diskcache.hpp, cache/rigs): a map's monsters' rigs read back
// instead of derived (tens of ms each, at every map load of every session). BUMP rigVersion whenever derive, loadMesh,
// their constants or a seed table (vr_ad_rigs.inc's too) change. vr_ragdoll_rig_cache 2 derives anyway and compares.
// The key: all derive reads of the model (its vertices in every pose, scale and origin, its triangles' vertices) and
// which seed table it is.

constexpr unsigned rigVersion = 5; // (2: the enforcer's and the zombie's knees; 3: the mummy's, AD's enforcers' and zombie's;
                                   // 5: the death fury's two loose swords, the zombie knight's kept blade, in their hands)
const za::String rigBuild = []
{
    const unsigned parts[] = {rigVersion,
                              static_cast<unsigned>(maxBones),
                              static_cast<unsigned>(sizeof(seedTables) / sizeof(seedTables[0]))};
    return qvr::diskcache::buildOf(parts, sizeof(parts) / sizeof(parts[0]));
}();
constexpr char rigMagic[5] = "QVRR";

// A rig derived to be written (by the main thread: writeRig).
struct RigFile
{
    unsigned long long key{0};
    za::Vector<char>   bytes;
};

[[nodiscard]] unsigned long long rigKey(const aliashdr_t* hdr, const SeedTable& table)
{
    using qvr::diskcache::fnv;
    const int ints[6] =
        {static_cast<int>(&table - seedTables), table.numVerts, table.count, hdr->numverts, hdr->numposes, hdr->numindexes};
    unsigned long long h = fnv(qvr::diskcache::fnvStart, ints, sizeof(ints));
    h                    = fnv(h, hdr->scale, sizeof(hdr->scale));
    h                    = fnv(h, hdr->scale_origin, sizeof(hdr->scale_origin));
    h                    = fnv(h,
                               reinterpret_cast<const byte*>(hdr) + hdr->vertexes,
                               static_cast<za::SizeT>(hdr->numposes) * hdr->numverts * sizeof(trivertx_t));
    const auto* desc     = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx      = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    for (int i = 0; i < hdr->numindexes; i++)
    {
        const unsigned short v = idx[i] < hdr->numverts_vbo ? desc[idx[i]].vertindex : 0xffffu;
        h                      = fnv(h, &v, sizeof(v));
    }
    return h;
}

// A rig's bytes (RigOut) or read back (RigIn): every field but model and deriveMs, in one order.
struct RigOut
{
    za::Vector<char>& b;
    template <typename T>
    void pod(const T& v)
    {
        const za::SizeT at = b.size();
        b.resize(at + sizeof(T));
        ZA_MEMCPY(b.data() + at, &v, sizeof(T));
    }
    template <typename T>
    void vec(const za::Vector<T>& v)
    {
        const za::U32 n = static_cast<za::U32>(v.size());
        pod(n);
        const za::SizeT at = b.size();
        b.resize(at + n * sizeof(T));
        if (n)
        {
            ZA_MEMCPY(b.data() + at, v.data(), n * sizeof(T));
        }
    }
};

struct RigIn
{
    const char* p{};
    const char* end{};
    bool        ok{true};
    template <typename T>
    void pod(T& v)
    {
        if (!ok || static_cast<za::SizeT>(end - p) < sizeof(T))
        {
            ok = false;
            return;
        }
        ZA_MEMCPY(&v, p, sizeof(T));
        p += sizeof(T);
    }
    template <typename T>
    void vec(za::Vector<T>& v)
    {
        za::U32 n = 0;
        pod(n);
        if (!ok || n > static_cast<za::SizeT>(end - p) / sizeof(T))
        {
            ok = false;
            return;
        }
        v.resize(n);
        if (n)
        {
            ZA_MEMCPY(v.data(), p, n * sizeof(T));
        }
        p += n * sizeof(T);
    }
};

template <typename S>
bool rigFields(S& s, Rig& r)
{
    s.pod(r.numBones);
    if (r.numBones < 0 || r.numBones > maxBones)
    {
        return false;
    }
    for (int i = 0; i < r.numBones; i++)
    {
        Bone& b = r.bones[i];
        s.pod(b.name);
        s.pod(b.role);
        s.pod(b.parent);
        s.pod(b.joint);
        s.pod(b.pivot);
        s.pod(b.end);
        s.pod(b.hinge);
        s.pod(b.cone);
        s.pod(b.twist);
        s.pod(b.lower);
        s.pod(b.upper);
        s.pod(b.capsule);
        s.vec(b.points);
    }
    s.pod(r.numVerts);
    s.vec(r.vertBone);
    s.vec(r.triBones);
    s.pod(r.numPoses);
    s.vec(r.poseRot);
    s.vec(r.posePos);
    s.vec(r.poseHidden);
    s.pod(r.head);
    s.pod(r.deaths);
    s.pod(r.deathFirst);
    s.pod(r.deathLast);
    s.pod(r.hideLoose);
    s.pod(r.looseInHands);
    s.pod(r.clusterRms);
    s.pod(r.boneRms);
    return true;
}

// derive, or its rig read from the disk (vr_ragdoll_rig_cache; any thread). One derived to be kept goes into `file`.
bool deriveCached(qmodel_t* model, const aliashdr_t* hdr, const SeedTable& table, Rig& rig, DeriveLog& log, RigFile& file)
{
    using qvr::diskcache::Product;
    const int mode = qvr::diskcache::modeOf(Product::Rigs);
    if (!mode || !hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numverts != table.numVerts)
    {
        return derive(model, hdr, table, rig, log); // (its own checks, its own message)
    }
    const double             t0  = Sys_DoubleTime();
    const unsigned long long key = rigKey(hdr, table);
    unsigned                 a = 0, b = 0;
    za::Vector<char>         data;
    Rig                      fromFile;
    bool read = qvr::diskcache::read(Product::Rigs, rigBuild.cStr(), key, "rig", rigMagic, a, b, data, model->name);
    if (read)
    {
        RigIn in{data.data(), data.data() + data.size()};
        read = rigFields(in, fromFile) && in.ok && in.p == in.end && fromFile.numVerts == hdr->numverts;
        if (!read)
        {
            qvr::diskcache::noteRejected(Product::Rigs);
        }
    }
    if (read && mode == 1)
    {
        rig          = ZA_MOVE(fromFile);
        rig.model    = model;
        rig.deriveMs = (Sys_DoubleTime() - t0) * 1000.0;
        q_snprintf(log.text,
                   sizeof(log.text),
                   "ragdoll: %s rigged: %d bones, read from the cache, %.1f ms\n",
                   model->name,
                   rig.numBones,
                   rig.deriveMs);
        return true;
    }
    if (!derive(model, hdr, table, rig, log))
    {
        return false;
    }
    za::Vector<char> bytes;
    RigOut           out{bytes};
    (void)rigFields(out, rig);
    if (read)
    {
        za::Vector<char> before;
        RigOut           old{before};
        (void)rigFields(old, fromFile);
        qvr::diskcache::noteChecked(Product::Rigs,
                                    before.size() == bytes.size() && !ZA_MEMCMP(before.data(), bytes.data(), bytes.size()),
                                    model->name);
        return true;
    }
    file.key   = key;
    file.bytes = ZA_MOVE(bytes);
    return true;
}

// The main thread: a rig deriveCached left to keep, written on the pool.
void writeRig(RigFile& file)
{
    if (!file.bytes.empty())
    {
        qvr::diskcache::write(qvr::diskcache::Product::Rigs,
                              rigBuild.cStr(),
                              file.key,
                              "rig",
                              rigMagic,
                              0,
                              0,
                              file.bytes.data(),
                              file.bytes.size());
        file.bytes.clear();
    }
}

// ----------------------------------------------------------------------------
// The rigs (models' slots: a game dir change, a model reload), and the skinned models made from them.

struct RigCache
{
    za::Vector<za::UniquePtr<Rig>> rigs; // made (and kept) for these models (a rig stays where it is: ragdolls point to it)
    za::Vector<const qmodel_t*> failed; // tried, not rigged
    auto                        members()
    {
        return mem::list(rigs, failed);
    }
};
mem::AssetCache<RigCache> rigCache{"ragdoll rigs"}; // (not a model reload: ragdolls point to their rigs)
qvr::jobs::Site           warmSite{"ragdoll rigs"}; // (warmRigs' parallelFor: vr_jobs_sites)

// The rigs made from the authored rigs (fromAuthored), apart (both kept: a ragdoll points to its own); those
// of an older file (retireAuthored: a map spawned after the file changed) kept too, no more handed out.
struct AuthoredRigs
{
    za::Vector<za::UniquePtr<Rig>> rigs, retired;
    za::Vector<const qmodel_t*>    failed;
    auto                           members()
    {
        return mem::list(rigs, retired, failed);
    }
};
mem::AssetCache<AuthoredRigs> authoredRigs{"ragdoll rigs (authored)"};

// Rig::undrawn of a rig just made (or read from the disk) for the model with `hdr`.
void noteUndrawn(Rig& rig, const aliashdr_t* hdr)
{
    za::U32 drawn = 0u;
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return;
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    for (int i = 0; i < hdr->numindexes; i++)
    {
        const int v = idx[i] < hdr->numverts_vbo ? desc[idx[i]].vertindex : -1;
        if (v >= 0 && v < static_cast<int>(rig.vertBone.size()) && rig.vertBone[static_cast<za::SizeT>(v)] < maxBones)
        {
            drawn |= 1u << rig.vertBone[static_cast<za::SizeT>(v)];
        }
    }
    rig.undrawn = 0u;
    for (int b = 0; b < rig.numBones; b++)
    {
        rig.undrawn |= rig.bones[b].joint == Joint::Loose && !(drawn & (1u << b)) ? 1u << b : 0u;
    }
}

[[nodiscard]] Rig* findAuthored(const qmodel_t* model)
{
    for (za::UniquePtr<Rig>& r : authoredRigs.rigs)
    {
        if (r->model == model)
        {
            return r.get();
        }
    }
    return nullptr;
}

[[nodiscard]] Rig* findRig(const qmodel_t* model)
{
    for (za::UniquePtr<Rig>& r : rigCache.rigs)
    {
        if (r->model == model)
        {
            return r.get();
        }
    }
    return nullptr;
}

} // namespace

namespace qvr::ragdoll
{
bool eligible(const qmodel_t* model)
{
    return tableOf(model) != nullptr;
}

bool deathBoundary(const qmodel_t* model, const aliashdr_t* hdr, int frame, bool first)
{
    // (only for the model the table was made for, as derive() checks: a mod's other soldier.mdl has its own frames)
    if (const SeedTable* t = tableOf(model);
        t && hdr && hdr->poseverttype == aliashdr_t::PV_QUAKE1 && hdr->numverts == t->numVerts &&
        !Mod_NextSurface(const_cast<aliashdr_t*>(hdr)))
    {
        for (int i = 0; i < t->deaths; i++)
        {
            if (frame == (first ? t->deathFirst[i] : t->deathLast[i]))
            {
                return true;
            }
        }
    }
    return false;
}

const Rig* rigFor(qmodel_t* model)
{
    const SeedTable* table = tableOf(model);
    if (!table)
    {
        return nullptr;
    }
    // The authored rig's, if it has one (and it fits: else the derived one)
    if (Rig* r = findAuthored(model))
    {
        return r;
    }
    // (every model with an authored rig file: the grunt's, soldier.mdl and the armed vrgrunt.mdl; the enforcer's,
    // enforcer.mdl and the armed vrenforcer.mdl; the armed knight's vrknight.mdl)
    const rig2::Rig* a = za::find(authoredRigs.failed.begin(), authoredRigs.failed.end(), model) == authoredRigs.failed.end()
                             ? rig2::rigFor(model)
                             : nullptr;
    if (a)
    {
        za::UniquePtr<Rig> r = za::makeUnique<Rig>();
        DeriveLog          log;
        if (fromAuthored(model, static_cast<const aliashdr_t*>(Mod_Extradata(model)), *table, *a, *r, log))
        {
            sayLog(log);
            noteUndrawn(*r, static_cast<const aliashdr_t*>(Mod_Extradata(model)));
            Rig* made = r.get();
            authoredRigs.rigs.pushBack(static_cast<za::UniquePtr<Rig>&&>(r));
            return made;
        }
        sayLog(log);
        authoredRigs.failed.pushBack(model);
    }
    return derivedRigFor(model);
}

const Rig* derivedRigFor(qmodel_t* model)
{
    const SeedTable* table = tableOf(model);
    if (!table || !table->seeds)
    {
        return nullptr; // (none, or rigged by its authored rig only: the avatar's doll)
    }
    if (Rig* r = findRig(model))
    {
        return r;
    }
    for (const qmodel_t* f : rigCache.failed)
    {
        if (f == model)
        {
            return nullptr;
        }
    }
    za::UniquePtr<Rig> r = za::makeUnique<Rig>();
    DeriveLog          log;
    RigFile            file;
    const bool ok = deriveCached(model, static_cast<const aliashdr_t*>(Mod_Extradata(model)), *table, *r, log, file);
    writeRig(file);
    sayLog(log);
    if (!ok)
    {
        rigCache.failed.pushBack(model);
        return nullptr;
    }
    // (the Rig Studio's overrides, quakevr/rigs/<model>.rig.txt, laid on it: nothing without the file)
    (void)rigdata::applyToRig(model, static_cast<const aliashdr_t*>(Mod_Extradata(model)), *r);
    noteUndrawn(*r, static_cast<const aliashdr_t*>(Mod_Extradata(model)));
    Rig* made = r.get();
    rigCache.rigs.pushBack(static_cast<za::UniquePtr<Rig>&&>(r));
    return made;
}

void warmRigs(qmodel_t* const* models, int count)
{
    // Those not made yet (nor failed), their models' data loaded here (the cache: the main thread's).
    struct Job
    {
        qmodel_t*          model{nullptr};
        const aliashdr_t*  hdr{nullptr}; // (Mod_Extradata here, on the main thread: derive runs on the pool)
        const SeedTable*   table{nullptr};
        za::UniquePtr<Rig> rig;
        DeriveLog          log;
        RigFile            file; // (written by the main thread below)
        bool               ok{false};
    };
    za::Vector<Job> work;
    for (int i = 0; i < count; i++)
    {
        qmodel_t*        model = models[i];
        const SeedTable* table = model ? tableOf(model) : nullptr;
        if (!table || !table->seeds || findRig(model) ||
            za::find(rigCache.failed.begin(), rigCache.failed.end(), model) != rigCache.failed.end())
        {
            continue; // (an authored-only table, the avatar's doll: its rig made below)
        }
        bool twice = false;
        for (const Job& j : work)
        {
            twice = twice || j.model == model;
        }
        const auto* hdr = twice ? nullptr : static_cast<const aliashdr_t*>(Mod_Extradata(model));
        if (!hdr)
        {
            continue;
        }
        Job j;
        j.model = model;
        j.hdr   = hdr;
        j.table = table;
        j.rig   = za::makeUnique<Rig>();
        work.pushBack(static_cast<Job&&>(j));
    }
    // The headers again once every model is loaded (a load above may have let an earlier one go from the cache):
    // Cache_Check loads nothing, so these stay put until the pool is done.
    for (za::SizeT k = work.size(); k-- > 0;)
    {
        work[k].hdr = static_cast<const aliashdr_t*>(Cache_Check(&work[k].model->cache));
        if (!work[k].hdr)
        {
            work.erase(work.begin() + static_cast<za::PtrDiffT>(k));
        }
    }
    // Each its own on the pool (tens of milliseconds each: the map's monsters were a quarter of a second in a row).
    qvr::jobs::parallelFor(warmSite,
                           work.size(),
                           1,
                           [&work](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT k = begin; k < end; k++)
        {
            Job& j = work[k];
            j.ok   = deriveCached(j.model, j.hdr, *j.table, *j.rig, j.log, j.file);
        }
    });
    // Kept in the order asked (as rigFor one by one would have).
    for (Job& j : work)
    {
        writeRig(j.file);
        sayLog(j.log);
        if (j.ok)
        {
            (void)rigdata::applyToRig(j.model, j.hdr, *j.rig); // (the Rig Studio's overrides: rigFor's)
            noteUndrawn(*j.rig, j.hdr);
            rigCache.rigs.pushBack(static_cast<za::UniquePtr<Rig>&&>(j.rig));
        }
        else
        {
            rigCache.failed.pushBack(j.model);
        }
    }
    // The authored rigs made here too (a few ms each, on this thread)
    for (int i = 0; i < count; i++)
    {
        if (models[i] && tableOf(models[i]) && rig2::rigFor(models[i]))
        {
            (void)rigFor(models[i]);
        }
    }
}

void rigSweep_f()
{
    // Every seed table's model the game folders have (the mission packs', AD's with -game ad): their derived rigs made
    // (on the pool, as a map's), then counted. A table made for a weapon in the hand that a later change made loose
    // (vr_monstermods.cpp knownSwords) shows here as "bone hand_r got 0 vertices" (archive/ROUND23.md, "AD ragdolls lost again").
    za::Vector<qmodel_t*> models;
    int                   absent = 0;
    for (const SeedTable& t : seedTables)
    {
        if (!t.seeds)
        {
            continue; // (authored only: nothing to derive)
        }
        const char* path  = modelmeta::path(t.model);
        qmodel_t*   model = path && COM_FileExists(path, nullptr) ? Mod_ForName(path, false) : nullptr;
        if (!model || model->type != mod_alias)
        {
            absent++;
            continue;
        }
        if (za::find(models.begin(), models.end(), model) == models.end())
        {
            models.pushBack(model);
        }
    }
    warmRigs(models.data(), static_cast<int>(models.size()));
    int rigged = 0, failed = 0;
    for (qmodel_t* model : models)
    {
        if (derivedRigFor(model))
        {
            rigged++;
        }
        else
        {
            failed++;
            Con_Printf("vr_ragdoll_rig_sweep: %s: no ragdoll\n", model->name);
        }
    }
    Con_Printf("vr_ragdoll_rig_sweep: %d rigged, %d failed, %d absent\n", rigged, failed, absent);
}

// vr_ragdoll_rig_spans <model> [max]: the rig's triangles whose corners lie on bones not joined to each other (neither
// the same bone nor parent and child): each stretches across the ragdoll as its limbs part (Dwell's Brute: a cannon
// vertex on the right hand, a triangle across his arms, his note 2026-11-21). Each one's corners (vertex, bone,
// rest-pose place), then "vr_ragdoll_rig_spans: <model>: N spanning triangles".
void rigSpans_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_ragdoll_rig_spans <model> [max]\n");
        return;
    }
    qmodel_t*   model = Mod_ForName(Cmd_Argv(1), false);
    const Rig*  rig   = model && model->type == mod_alias ? rigFor(model) : nullptr;
    const auto* hdr   = rig ? static_cast<const aliashdr_t*>(Mod_Extradata(model)) : nullptr;
    if (!rig || !hdr || rig->numVerts != hdr->numverts)
    {
        Con_Printf("vr_ragdoll_rig_spans: %s: no rig\n", Cmd_Argv(1));
        return;
    }
    const int max = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 8;
    const auto joined = [rig](int a, int b) { return a == b || rig->bones[a].parent == b || rig->bones[b].parent == a; };
    const auto* desc  = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx   = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    const auto* rest  = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    int         spans = 0;
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        int v[3], b[3];
        for (int k = 0; k < 3; k++)
        {
            v[k] = desc[idx[i + k]].vertindex;
            b[k] = rig->vertBone[static_cast<za::SizeT>(v[k])];
        }
        if (joined(b[0], b[1]) && joined(b[1], b[2]) && joined(b[0], b[2]))
        {
            continue;
        }
        if (++spans <= max)
        {
            char line[256] = {};
            for (int k = 0; k < 3; k++)
            {
                const trivertx_t& t = rest[v[k]];
                const za::SizeT   n = ZA_STRLEN(line);
                q_snprintf(line + n,
                           sizeof(line) - n,
                           " %d %s (%.1f %.1f %.1f)",
                           v[k],
                           rig->bones[b[k]].name,
                           hdr->scale_origin[0] + hdr->scale[0] * t.v[0],
                           hdr->scale_origin[1] + hdr->scale[1] * t.v[1],
                           hdr->scale_origin[2] + hdr->scale[2] * t.v[2]);
            }
            Con_Printf("vr_ragdoll_rig_spans: triangle %d:%s\n", i / 3, line);
        }
    }
    Con_Printf("vr_ragdoll_rig_spans: %s: %d spanning triangles\n", model->name, spans);
}

// vr_ragdoll_rig_hulls_test (enfpack2): the armed enforcer's ragdoll parts hold nothing of the backpack cut out of its
// model (progs/vrenfpack.mdl: its box behind x -14 at rest), its chest a hull still; the armed grunt's and knight's
// parts each a hull as before. "rig_hulls: N passed, M failed".
void rigHullsTest_f()
{
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what, const char* model, float value)
    {
        tally.check(ok);
        Con_Printf("rig_hulls: %s %s: %s (%.2f)\n", ok ? "PASS" : "FAIL", model, what, value);
    };
    const char* const models[] = {"progs/vrenforcer.mdl", "progs/vrgrunt.mdl", "progs/vrknight.mdl"};
    for (const char* name : models)
    {
        qmodel_t*  model = Mod_ForName(name, false);
        const Rig* rig   = model && model->type == mod_alias ? rigFor(model) : nullptr;
        if (!rig)
        {
            check(false, "has a rig", name, 0.f);
            continue;
        }
        // A dedicated server has no view to populate the skin cache.
        for (int side = 0; side < 2; ++side)
        {
            int                          bone = -1;
            rigpose::Rigid               grip, fromMesh;
            const za::Vector<int>*       verts = nullptr;
            const za::Vector<glm::vec3>* rest  = nullptr;
            const za::Vector<int>*       palm  = nullptr;
            const bool ok = agarms::ragdollGrip(model, side, grip, bone) && bone >= 0 && bone < rig->numBones &&
                            agarms::handSkin(model, side, verts, rest, fromMesh) && !verts->empty() &&
                            rest->size() == static_cast<za::SizeT>(rig->numVerts) && grip.pos == fromMesh.pos &&
                            agarms::armPart(model, side, 0, palm) && !palm->empty();
            check(ok, side ? "left hand bindings" : "right hand bindings", name, static_cast<float>(bone));
        }
        float backMost = 1e9f;
        int   empty    = 0;
        for (int b = 0; b < rig->numBones; b++)
        {
            const Bone& bone = rig->bones[b];
            empty += bone.points.empty() && bone.capsule <= 0.f ? 1 : 0;
            for (const glm::vec3& p : bone.points)
            {
                backMost = ZA_STRCMP(bone.name, "weapon") ? za::min(backMost, p.x) : backMost;
            }
        }
        check(empty == 0, "every part a hull (parts without one)", name, static_cast<float>(empty));
        int chestPoints = -1; // (enftank: agbody's body proxies want 8 on the chest)
        for (int b = 0; b < rig->numBones; b++)
        {
            chestPoints = !ZA_STRCMP(rig->bones[b].name, "chest") ? static_cast<int>(rig->bones[b].points.size()) : chestPoints;
        }
        check(chestPoints < 0 || chestPoints >= 8, "its chest's hull 8 points or more", name, static_cast<float>(chestPoints));
        if (!ZA_STRCMP(name, "progs/vrenforcer.mdl"))
        {
            check(backMost > -14.f,
                  "no part reaches into the cut-out pack (its hindmost point's x, the pack's from -23)",
                  name,
                  backMost);
        }
    }
    tally.verdict("rig_hulls");
}

void retireAuthored()
{
    for (za::UniquePtr<Rig>& r : authoredRigs.rigs)
    {
        authoredRigs.retired.pushBack(static_cast<za::UniquePtr<Rig>&&>(r));
    }
    authoredRigs.rigs.clear();
    authoredRigs.failed.clear();
}

// ----------------------------------------------------------------------------
// Proportioned rigs (backlog1122c): an authored rig's copy in a body's own proportions (proportioned).

namespace
{

// A proportioned rig's key: its base and the proportions rounded (thousandths of the lengths, hundredths of a unit).
struct ProportionKey
{
    const Rig*         base{nullptr};
    int                v[5]{};
    [[nodiscard]] bool operator==(const ProportionKey& o) const
    {
        return base == o.base && v[0] == o.v[0] && v[1] == o.v[1] && v[2] == o.v[2] && v[3] == o.v[3] && v[4] == o.v[4];
    }
};
struct ProportionedRigs
{
    za::Vector<za::UniquePtr<Rig>> rigs; // (kept: ragdolls point to them)
    za::Vector<ProportionKey>      keys; // rigs[i]'s
    auto                           members()
    {
        return mem::list(rigs, keys);
    }
};
mem::AssetCache<ProportionedRigs> proportionedRigs{"ragdoll rigs (proportioned)"}; // seat-shared: rigs (data)
constexpr za::SizeT mostProportioned = 64; // (more: the base rig; a player's own changes of size make a few)

[[nodiscard]] int boneNamed(const Rig& rig, const char* name)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        if (ZA_STRCMP(rig.bones[b].name, name) == 0)
        {
            return b;
        }
    }
    return -1;
}

// `r` (a copy of its base) in proportions `p`: each bone's rest geometry moved as its parent's deformation moves its
// pivot, then stretched along itself by its own ratio (the upper arms', the forearms'); the clavicles moved by the
// shoulders' offset as well. Its poses' turns kept, their places moved with the pivots (the parent's posed turn carries
// a pivot's move): a joint stays where its parent's part has it. False: a side's arm bones not found by their names.
[[nodiscard]] bool proportion(Rig& r, const Proportions& p)
{
    float     ratio[maxBones];
    glm::vec3 shift[maxBones]; // the shoulders' offset, the clavicles' own
    for (int b = 0; b < maxBones; b++)
    {
        ratio[b] = 1.f;
        shift[b] = glm::vec3{0.f};
    }
    const char* const names[2][4] = {{"clavicle_l", "upperarm_l", "forearm_l", "hand_l"},
                                     {"clavicle_r", "upperarm_r", "forearm_r", "hand_r"}};
    for (const auto& side : names)
    {
        const int clav = boneNamed(r, side[0]), upper = boneNamed(r, side[1]), fore = boneNamed(r, side[2]);
        if (clav < 0 || upper < 0 || fore < 0 || boneNamed(r, side[3]) < 0)
        {
            return false;
        }
        const Bone&     c     = r.bones[clav];
        const glm::vec3 along = c.end - c.pivot;
        const glm::vec3 out   = glm::length(along) > 1e-4f ? glm::normalize(along) : glm::vec3{0.f};
        shift[clav]           = glm::vec3{p.shoulder.x, 0.f, p.shoulder.y} + out * p.shoulder.z;
        ratio[upper]          = p.upper;
        ratio[fore]           = p.fore;
    }
    // Each bone's deformation: x -> x + move + dir * dot(x - pivot, dir) * (ratio - 1) (its old pivot and unit direction).
    glm::vec3 move[maxBones], dir[maxBones], oldPivot[maxBones];
    for (int b = 0; b < r.numBones; b++)
    {
        Bone& bone          = r.bones[b];
        oldPivot[b]         = bone.pivot;
        const glm::vec3 len = bone.end - bone.pivot;
        dir[b]              = glm::length(len) > 1e-4f ? glm::normalize(len) : glm::vec3{0.f};
        const int parent    = bone.parent;
        move[b]             = shift[b];
        if (parent >= 0 && parent < b)
        {
            const glm::vec3 d = bone.pivot - oldPivot[parent];
            move[b] += move[parent] + dir[parent] * (glm::dot(d, dir[parent]) * (ratio[parent] - 1.f));
        }
        const auto deform = [&](const glm::vec3& x)
        { return x + move[b] + dir[b] * (glm::dot(x - oldPivot[b], dir[b]) * (ratio[b] - 1.f)); };
        bone.end = deform(bone.end);
        for (glm::vec3& v : bone.points)
        {
            v = deform(v);
        }
        bone.pivot += move[b];
    }
    for (int pose = 0; pose < r.numPoses; pose++)
    {
        glm::vec3 dt[maxBones];
        for (int b = 0; b < r.numBones; b++)
        {
            const za::SizeT i         = static_cast<za::SizeT>(pose * r.numBones + b);
            const int       parent    = r.bones[b].parent;
            const bool      hasParent = parent >= 0 && parent < b;
            const glm::quat rp        = hasParent ? r.poseRot[static_cast<za::SizeT>(pose * r.numBones + parent)]
                                                  : glm::quat{1.f, 0.f, 0.f, 0.f};
            dt[b] = (hasParent ? dt[parent] : glm::vec3{0.f}) + rp * move[b] - r.poseRot[i] * move[b];
            r.posePos[i] += dt[b];
        }
    }
    return true;
}

} // namespace

const Rig* proportioned(const Rig* rig, const Proportions& p)
{
    if (!rig || !rig->authored)
    {
        return rig;
    }
    ProportionKey key;
    key.base = rig;
    key.v[0] = static_cast<int>(ZA_MATH_LROUNDF(za::clamp(p.upper, 0.25f, 4.f) * 1000.f));
    key.v[1] = static_cast<int>(ZA_MATH_LROUNDF(za::clamp(p.fore, 0.25f, 4.f) * 1000.f));
    for (int k = 0; k < 3; k++)
    {
        key.v[2 + k] = static_cast<int>(ZA_MATH_LROUNDF(za::clamp(p.shoulder[k], -20.f, 20.f) * 100.f));
    }
    if (key.v[0] == 1000 && key.v[1] == 1000 && key.v[2] == 0 && key.v[3] == 0 && key.v[4] == 0)
    {
        return rig;
    }
    for (za::SizeT i = 0; i < proportionedRigs.keys.size(); i++)
    {
        if (proportionedRigs.keys[i] == key)
        {
            return proportionedRigs.rigs[i].get();
        }
    }
    if (proportionedRigs.rigs.size() >= mostProportioned)
    {
        return rig;
    }
    za::UniquePtr<Rig> made = za::makeUnique<Rig>(*rig);
    const Proportions q{static_cast<float>(key.v[0]) / 1000.f,
                        static_cast<float>(key.v[1]) / 1000.f,
                        glm::vec3{static_cast<float>(key.v[2]), static_cast<float>(key.v[3]), static_cast<float>(key.v[4])} /
                            100.f};
    if (!proportion(*made, q))
    {
        return rig;
    }
    const Rig* out = made.get();
    proportionedRigs.rigs.pushBack(static_cast<za::UniquePtr<Rig>&&>(made));
    proportionedRigs.keys.pushBack(key);
    return out;
}

} // namespace qvr::ragdoll

void qvr::rig2::resetGame()
{
    ragdoll::retireAuthored();
    localEvents::rigsChanged();
    localEvents::modelsReloaded();
    rigdata::newMap();
}

extern "C" void VR_Rig2Latch()
{
    if (qvr::rig2::latchChanges())
    {
        qvr::rig2::resetGame();
        Con_Printf("rig2: an authored rig's file changed: what is made from it made again\n");
    }
}

namespace qvr::hitmodel
{
int detail::cornersRegion(const qmodel_t* model, int numverts, int a, int b, int c)
{
    qmodel_t*           mod = const_cast<qmodel_t*>(model);
    const ragdoll::Rig* rig = mod && ragdoll::eligible(mod) ? ragdoll::rigFor(mod) : nullptr;
    if (!rig || rig->numVerts != numverts)
    {
        return VR_REGION_NONE;
    }
    return ragdoll::triangleRegion(*rig, a, b, c);
}
} // namespace qvr::hitmodel
