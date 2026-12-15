// vr_ragdoll.cpp -- ragdolls (experimental: the monsters in seedTables): the rig derived from a .mdl's vertex
// animation, the skinned model made from it in memory, and the client's drawing of the server's ragdolls. See
// vr_ragdoll.hpp; the bodies and joints are vr_box3d.cpp's ("Ragdolls"); archive/ROUND21.md, "Ragdolls".

#include "vr_hand_seat_test.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_svstatus.hpp"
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
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strcpy.hpp"
#include "Zancle/Base/Strncpy.hpp"
#include "Zancle/Math/Lround.hpp"
#include "vr_engine_render.hpp"
#include "vr_ragdoll.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_netragdoll.hpp"
#include "vr_ragdoll_internal.hpp"
#include "vr_tracy.h"
#include "vr_api_render.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "vr_agarmor.hpp"
#include "vr_shoulderjoin.hpp"
#include "vr_agarms.hpp"
#include "vr_hitreact.hpp"
#include "vr_box3d.hpp"
#include "vr_decals.hpp"
#include "vr_diskcache.hpp"
#include "vr_drawnpose.hpp"
#include "vr_hands.hpp"
#include "vr_jobs.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_protocol.hpp"
#include "vr_rigdata.hpp"
#include "vr_rig2.hpp"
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
#include "vr_api_proto.h"


using namespace qvr;
using namespace qvr::ragdoll::detail;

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

// A loose piece no bigger than this (units, its largest side) in the rest pose is a speck tucked away, hidden in the
// ragdoll (derive; the zombie's and the mummy's flesh 1.2-1.4, a weapon 25 or more).
constexpr float looseSpeck = 4.f;

// ----------------------------------------------------------------------------
// The seed tables: per model, its bones (where they are in the rest pose, pose 0) and joints. Numbers of ours (measured
// on the model, archive/ROUND21.md "Ragdolls"), not the model's.
//
// Decapitation (archive/ROUND21.md, "Decapitation"; vr_box3d.cpp cutHead, QC vr_decap.qc) comes with every table: its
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
    const aliashdr_t*     hdr{nullptr};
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
    m.hdr          = hdr;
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
mem::Cache<RigCache> rigCache{"ragdoll rigs", mem::GameDirChange}; // (not a model reload: ragdolls point to their rigs)
qvr::jobs::Site      warmSite{"ragdoll rigs"};                     // (warmRigs' parallelFor: vr_jobs_sites)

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
mem::Cache<AuthoredRigs> authoredRigs{"ragdoll rigs (authored)", mem::GameDirChange};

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

constexpr const char* skinnedSuffix = "#rag";

// ----------------------------------------------------------------------------
// What the server publishes (its ragdolls' bones in the world) and what the client swapped for a frame. The main thread.

constexpr float ragdollTeleport = 100.f; // units a part moves in a step: a jump, not lerped (CL_RelinkEntities')
constexpr float heldLeadMost    = 24.f;  // units: the most a held ragdoll is drawn ahead of its step towards the hand

// The death view's (Immersive: hideHeadOf): the ragdoll drawn headless, the camera in its head (0 none).
int hiddenHeadNum = 0;

// vr_knockdown_debug 2 (Combat > Knockdowns, Print Rolls: "And Get-Ups' Motion"): a get-up as the client draws it,
// frame by frame from the moment the monster starts getting up (its ragdoll blended into its animation, then its
// animation): how fast its vertices move (units a second: the frames' lengths vary), the fastest frame against the mean
// (a jump), the frames that went back on the one before (a pose shown again: the jitter) and the frame its animated
// model is drawn again (the switch: its speed against the frames' before). vr_knockdown_debug 3: each frame's.
struct GetupWatch
{
    int    num{0};                // the entity (0 none)
    double from{0.0}, until{0.0}; // the server times it is followed from and to
    int    frames{0}, moving{0};
    float  sumSpeed{0.f}, maxSpeed{0.f}, recentSpeed{0.f}, switchRatio{0.f};
    int    maxAt{0}, backs{0}, switchAt{-1};
    bool   skinned{false}; // drawn as a ragdoll last frame
    double startTime{0.0}, lastTime{0.0};
};
GetupWatch getupWatch;

struct GetupPoints
{
    za::Vector<glm::vec3> last, step, now;
    auto                  members()
    {
        return mem::list(last, step, now);
    }
};
mem::Cache<GetupPoints> getupPoints{"get-up motion", mem::MapChange};

// The client's buffers (its drawing: the main thread).
struct DrawScratch
{
    za::Vector<glm::vec3> animated, skinned;
    za::Vector<int>       poses; // (fillAO)
    auto                  members()
    {
        return mem::list(animated, skinned, poses);
    }
};
mem::Scratch<DrawScratch> drawScratch{"ragdolls drawn"};

// The skinned model's own occlusion (the shaders' PoseAO): its .mdl's baked one (vr_ao.cpp: per pose and vertex) over its
// death animations' poses, negated in each vertex's normal's 4th byte (0: none). False if not baked yet (it is then queued).
bool fillAO(const Rig& rig, iqmvert_t* verts, int numVerts)
{
    auto*                src = const_cast<qmodel_t*>(rig.model);
    const auto*          sh  = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    const unsigned char* vis = sh ? VR_AliasVertexAO(src, sh) : nullptr;
    if (!vis)
    {
        return false;
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    // (Over its death animations' poses: what a ragdoll's limbs are like, nearer its poses than all the model's: 0.05
    // from a death's and a lying pose's on average, all its poses' 0.10-0.12, the rest pose's 0.15.)
    za::Vector<int>& poses = drawScratch.poses;
    poses.clear();
    for (int d = 0; d < rig.deaths; d++)
    {
        for (int f = rig.deathFirst[d]; f <= rig.deathLast[d]; f++)
        {
            poses.pushBack(ragdoll::poseOfFrame(rig.model, f));
        }
    }
    if (poses.empty())
    {
        poses.pushBack(0);
    }
    for (int v = 0; v < numVerts; v++)
    {
        const int s   = desc[v].vertindex;
        float     sum = 0.f;
        for (const int p : poses)
        {
            sum += static_cast<float>(
                vis[static_cast<za::SizeT>(p) * static_cast<za::SizeT>(sh->numverts) + static_cast<za::SizeT>(s)]);
        }
        const float ao   = sum / (255.f * static_cast<float>(poses.size()));
        verts[v].norm[3] = static_cast<za::I8>(-za::clamp(static_cast<int>(ao * 127.f + 0.5f), 1, 127));
    }
    return true;
}

// The skinned model `skinned` of `rig` given its occlusion once it is baked (made before it was: the map's first ragdoll
// as the map starts), looked for at most once a second for each model (one model's look doesn't hold back another's).
struct AOLook
{
    const qmodel_t* skinned{nullptr};
    double          at{-1.0};
};
za::Vector<AOLook> aoLooks; // (one per skinned model looked for)
void               catchUpAO(qmodel_t* skinned, const Rig& rig)
{
    auto* hdr   = static_cast<aliashdr_t*>(Mod_Extradata(skinned));
    auto* verts = hdr ? reinterpret_cast<iqmvert_t*>(reinterpret_cast<byte*>(hdr) + hdr->vertexes) : nullptr;
    if (!verts || hdr->numverts_vbo <= 0 || verts[0].norm[3] < 0)
    {
        return;
    }
    AOLook* look = nullptr;
    for (AOLook& l : aoLooks)
    {
        look = l.skinned == skinned ? &l : look;
    }
    if (!look)
    {
        aoLooks.pushBack(AOLook{skinned, -1.0});
        look = &aoLooks.back();
    }
    if (realtime - look->at < 1.0 && realtime >= look->at)
    {
        return;
    }
    look->at = realtime;
    if (fillAO(rig, verts, hdr->numverts_vbo))
    {
        GLMesh_DeleteVertexBuffer(skinned);
        GLMesh_LoadVertexBuffer(skinned, hdr);
    }
}

// The poses (and the blend between them) the animated model of `e` would be drawn with now: R_SetupAliasFrame's,
// without changing the entity.
void animatedPoses(const entity_t* e, const aliashdr_t* hdr, int& pose1, int& pose2, float& blend)
{
    const int frame   = za::clamp(e->frame, 0, za::max(hdr->numframes - 1, 0));
    const int posenum = hdr->frames[frame].firstpose;
    if (!r_lerpmodels.value || (e->lerpflags & LERP_RESETANIM))
    {
        pose1 = pose2 = posenum;
        blend         = 1.f;
        return;
    }
    if (e->currentpose != posenum)
    {
        pose1 = pose2 = e->currentpose; // (a new frame's lerp starts from where it was)
        blend         = 0.f;
        return;
    }
    const float span = (e->lerpflags & LERP_FINISH) ? R_FrameLerpFinish(e) - e->lerpstart : e->lerptime;
    blend            = span > 0.f ? za::clamp(static_cast<float>(cl.time - e->lerpstart) / span, 0.f, 1.f) : 1.f;
    pose1            = blend >= 1.f ? e->currentpose : e->previouspose;
    pose2            = e->currentpose;
}

// The animated model's lerp of `e` kept up with its frame while its skinned model is drawn (R_SetupAliasFrame's, which
// doesn't run for it then): a knocked-down monster's get-up plays its frames under the blend from its ragdoll
// (vr_box3d.cpp updateRecoveries), and drawn again it goes on from them. (Not kept, it went on from the frame it was
// knocked down in, a standing one, to its get-up's: a jump of 20 units and back, the get-up's jitter.)
void trackPose(entity_t* e)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    if (!hdr || hdr->numframes <= 0)
    {
        return;
    }
    const maliasframedesc_t& f       = hdr->frames[za::clamp(e->frame, 0, hdr->numframes - 1)];
    int                      posenum = f.firstpose;
    if (f.numposes > 1 && f.interval > 0.f)
    {
        posenum += static_cast<int>(cl.time / static_cast<double>(f.interval)) % f.numposes;
    }
    if (e->lerpflags & (LERP_RESETANIM | LERP_RESETANIM2))
    {
        if (e->currentpose == posenum && !(e->lerpflags & LERP_RESETANIM))
        {
            return; // (RESETANIM2: as R_SetupAliasFrame, waits for the pose to change)
        }
        e->lerpstart      = 0.f;
        e->animlerpfinish = 0.f;
        e->previouspose = e->currentpose = static_cast<short>(posenum);
        e->lerpflags &= static_cast<byte>(~((e->lerpflags & LERP_RESETANIM) ? LERP_RESETANIM : LERP_RESETANIM2));
        return;
    }
    if (e->currentpose != posenum)
    {
        e->lerpstart      = static_cast<float>(cl.time);
        e->animlerpfinish = (e->lerpflags & LERP_FINISH) ? e->lerpfinish : 0.f;
        e->previouspose   = e->currentpose;
        e->currentpose    = static_cast<short>(posenum);
    }
}

// The animated model of `e` as it would be drawn now (its lerp; its place last frame; the .mdl's vertices in the
// world), for comparing a ragdoll's first frame with it (vr_debug_ragdoll).
void animatedVertices(const entity_t* e, za::Vector<glm::vec3>& out, int& pose1, int& pose2, float& blend, bool now = false)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    animatedPoses(e, hdr, pose1, pose2, blend);
    float  m16[16];
    vec3_t origin, angles;
    // Where it was drawn last frame: the message before this frame's (the server moved its origin to follow the pelvis
    // as the ragdoll was made: writeRagdoll; a listen server sends one a frame). `now`: where it is drawn this frame.
    const bool moved = !now && e->msgtime == cl.mtime[0];
    VectorCopy(moved ? e->msg_origins[1] : e->origin, origin);
    VectorCopy(moved ? e->msg_angles[1] : e->angles, angles);
    if (now && r_lerpmove.value && (e->lerpflags & LERP_MOVESTEP) && !(e->lerpflags & LERP_RESETMOVE))
    {
        // (A monster's steps lerped as R_SetupEntityTransform does, without changing the entity.)
        const bool changed = !VectorCompare(e->origin, e->currentorigin) || !VectorCompare(e->angles, e->currentangles);
        const float t      = changed ? 0.f : R_MoveLerpBlend(e);
        vec3_t      start, startA;
        R_MoveLerpStart(e, start, startA); // (a move starting: where the last one is drawn)
        const float* from  = changed ? start : e->previousorigin;
        const float* to    = e->currentorigin;
        const float* fromA = changed ? startA : e->previousangles;
        const float* toA   = e->currentangles;
        for (int i = 0; i < 3; i++)
        {
            float d   = toA[i] - fromA[i];
            d         = d > 180.f ? d - 360.f : d < -180.f ? d + 360.f : d;
            origin[i] = from[i] + (to[i] - from[i]) * t;
            angles[i] = fromA[i] + d * t;
        }
    }
    R_EntityMatrix(m16, origin, angles, e->scale);
    ApplyTranslation(m16, hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]);
    ApplyScale(m16, hdr->scale[0], hdr->scale[1], hdr->scale[2]);
    glm::mat4 m;
    for (int c = 0; c < 4; c++)
    {
        m[c] = glm::vec4{m16[c * 4], m16[c * 4 + 1], m16[c * 4 + 2], m16[c * 4 + 3]};
    }
    const auto*       base = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const trivertx_t* v1   = base + static_cast<za::SizeT>(pose1) * static_cast<za::SizeT>(hdr->numverts);
    const trivertx_t* v2   = base + static_cast<za::SizeT>(pose2) * static_cast<za::SizeT>(hdr->numverts);
    out.resize(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        const glm::vec3 a{v1[i].v[0], v1[i].v[1], v1[i].v[2]}, b{v2[i].v[0], v2[i].v[1], v2[i].v[2]};
        out[static_cast<za::SizeT>(i)] = glm::vec3{m * glm::vec4{a + (b - a) * blend, 1.f}};
    }
}

// Where cut-off bone `b` of `p` (its head, archive/ROUND21.md "Decapitation") is drawn: shrunk to nothing (neckShrink) about the
// neck, the cut's pivot on the part it was cut from, turned with that part (its normals stay whole: a zero matrix gave the
// triangles from the neck to the chest no normal, and the lighting's NaN bloomed red over the screen); with `rots`/`poss`
// the parts' places (as drawn, or the latest step's). Its vertex `v` (rest space) goes to at + rot * ((v - pivot) * k).
struct Neck
{
    glm::vec3 at{0.f};
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
    glm::vec3 pivot{0.f};
};
constexpr float neckShrink = 1e-3f;
constexpr float stumpReach = 1.25f; // a stump's flesh reaches this many times its limb's thickness round its joint (stumpLook)

template <typename Rots, typename Poss>
[[nodiscard]] Neck neckOf(const Published& p, int b, const Rots& rots, const Poss& poss)
{
    const Rig& rig  = *p.rig;
    int        root = b;
    while (rig.bones[root].parent >= 0 && (p.cut & (1u << rig.bones[root].parent)))
    {
        root = rig.bones[root].parent; // (the jaw: its head's neck)
    }
    const int parent = za::max(rig.bones[root].parent, 0);
    Neck      n;
    n.rot   = rots[static_cast<za::SizeT>(parent)];
    n.pivot = rig.bones[root].pivot;
    n.at    = n.rot * (n.pivot * p.scale) + poss[static_cast<za::SizeT>(parent)];
    return n;
}

[[nodiscard]] const Swapped* swappedOf(const entity_t* e)
{
    if (swappedHere().empty() || !cl_entities || e < cl_entities || e >= cl_entities + cl_max_edicts)
    {
        return nullptr; // not a client entity (the view entities, the static and temporary ones): none of them (the
                        // shadow casters and the alias batches ask for every model, several times a light)
    }
    // questopt5-10: found by halves (swapModels lists them in order of their number; this is asked several times a
    // model in each pass: a walk of the list was every ragdoll's for each); r_perf_off 16384: walked
    const za::Vector<Swapped>& list = swappedHere();
    const int                  num  = static_cast<int>(e - cl_entities);
    if (static_cast<int>(r_perf_off.value) & 16384)
    {
        for (const Swapped& s : list)
        {
            if (s.num == num)
            {
                return &s;
            }
        }
        return nullptr;
    }
    za::SizeT lo = 0, hi = list.size();
    while (lo < hi)
    {
        const za::SizeT mid = lo + (hi - lo) / 2;
        if (list[mid].num < num)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    return lo < list.size() && list[lo].num == num ? &list[lo] : nullptr;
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
mem::Cache<ProportionedRigs> proportionedRigs{"ragdoll rigs (proportioned)", mem::GameDirChange}; // seat-shared: rigs (data)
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

void bonePose(const Rig& rig, int pose, int b, glm::quat& rot, glm::vec3& pos)
{
    pose = za::clamp(pose, 0, rig.numPoses - 1);
    rot  = rig.poseRot[static_cast<za::SizeT>(pose * rig.numBones + b)];
    pos  = rig.posePos[static_cast<za::SizeT>(pose * rig.numBones + b)];
}

int poseOfFrame(const qmodel_t* model, int frame)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (!hdr || hdr->numframes <= 0)
    {
        return 0;
    }
    frame = za::clamp(frame, 0, hdr->numframes - 1);
    return hdr->frames[frame].firstpose;
}

float deathProgress(const Rig& rig, int frame)
{
    for (int i = 0; i < rig.deaths; i++)
    {
        if (frame >= rig.deathFirst[i] && frame <= rig.deathLast[i])
        {
            return static_cast<float>(frame - rig.deathFirst[i]) /
                   static_cast<float>(za::max(rig.deathLast[i] - rig.deathFirst[i], 1));
        }
    }
    return -1.f;
}

int deathEnd(const Rig& rig, int frame)
{
    for (int i = 0; i < rig.deaths; i++)
    {
        if (frame >= rig.deathFirst[i] && frame <= rig.deathLast[i])
        {
            return rig.deathLast[i];
        }
    }
    return -1;
}

za::U32 headBones(const Rig& rig)
{
    return rig.head < 0 ? 0u : limbBones(rig, rig.head);
}

bool limbJoint(const Rig& rig, int b)
{
    if (b <= 0 || b >= rig.numBones)
    {
        return false;
    }
    const Bone& bone = rig.bones[b];
    // (the authored rig's torso and shoulder girdle too: its spine, neck and clavicles are no limbs to cut; the head's
    // cut is at its own joint, the arm's at the shoulder)
    const bool torso = !ZA_STRCMP(bone.name, "chest") ||
                       (rig.authored && (!ZA_STRCMP(bone.name, "spine") || !ZA_STRCMP(bone.name, "neck") ||
                                         !ZA_STRNCMP(bone.name, "clavicle", 8)));
    return bone.parent >= 0 && (bone.joint == Joint::Ball || bone.joint == Joint::Hinge) && !torso;
}

za::U32 limbBones(const Rig& rig, int b)
{
    if (b < 0 || b >= rig.numBones)
    {
        return 0;
    }
    za::U32 cut = 1u << b;
    for (int c = b + 1; c < rig.numBones; c++) // (a parent comes before its children)
    {
        if (rig.bones[c].parent >= 0 && rig.bones[c].joint != Joint::Loose && (cut & (1u << rig.bones[c].parent)))
        {
            cut |= 1u << c;
        }
    }
    return cut;
}

glm::vec3 limbMiddle(const Rig& rig, za::U32 bones)
{
    glm::vec3 sum{0.f};
    za::SizeT n = 0;
    for (int b = 0; b < rig.numBones; b++)
    {
        if (bones & (1u << b))
        {
            for (const glm::vec3& p : rig.bones[b].points)
            {
                sum += p;
            }
            n += rig.bones[b].points.size();
        }
    }
    return n ? sum / static_cast<float>(n) : glm::vec3{0.f};
}

int boneRegion(const Bone& b)
{
    const auto starts = [&](const char* p) { return ZA_STRNCMP(b.name, p, ZA_STRLEN(p)) == 0; };
    if (b.joint == Joint::Loose)
    {
        return VR_REGION_NONE;
    }
    if (b.role == modelmeta::BoneRole::Head || starts("head") || starts("jaw"))
    {
        return VR_REGION_HEAD;
    }
    if (starts("thigh") || starts("shin") || starts("leg") || starts("upperleg") || starts("lowerleg") || starts("foot"))
    {
        return VR_REGION_LEG;
    }
    if (starts("upperarm") || starts("forearm") || starts("lowerarm") || starts("arm") || starts("hand"))
    {
        return VR_REGION_ARM;
    }
    if (starts("pelvis") || starts("spine") || starts("chest") || starts("neck") || starts("clavicle"))
    {
        return VR_REGION_BODY;
    }
    return VR_REGION_NONE;
}

int triangleRegion(const Rig& rig, int a, int b, int c)
{
    float      share[VR_REGION_COUNT]{};
    const int  corners[3]{a, b, c};
    const auto add = [&](int bone, float w)
    {
        const int r = bone < rig.numBones ? boneRegion(rig.bones[bone]) : VR_REGION_NONE;
        if (r != VR_REGION_NONE)
        {
            share[r] += w;
        }
    };
    for (const int v : corners)
    {
        if (v < 0 || v >= rig.numVerts)
        {
            return VR_REGION_NONE;
        }
        const auto i = static_cast<za::SizeT>(v);
        if (rig.authored && i < rig.weights.size())
        {
            const VertWeights& vw = rig.weights[i];
            for (int k = 0; k < vw.n; k++)
            {
                add(vw.bone[k], vw.w[k]);
            }
        }
        else if (i < rig.vertBone.size())
        {
            add(rig.vertBone[i], 1.f);
        }
    }
    for (int r = 0; r < VR_REGION_COUNT; r++)
    {
        if (share[r] > 1.5f) // (more than half the triangle's corners' weight: 3 in all)
        {
            return r;
        }
    }
    return VR_REGION_NONE;
}

int uncutParent(const Rig& rig, int b, za::U32 cut)
{
    int p = rig.bones[b].parent;
    while (p >= 0 && (cut & (1u << p)))
    {
        p = rig.bones[p].parent;
    }
    return p;
}

bool collapsed(const Rig& rig, int pose, int b)
{
    pose = za::clamp(pose, 0, rig.numPoses - 1);
    return rig.poseHidden[static_cast<za::SizeT>(pose * rig.numBones + b)] != 0;
}

namespace
{
// A remote server's ragdolls on its client (publishNet): any published (swapModels draws them without a server of its
// own), and the clock they are drawn at this frame (the interpolation buffer's).
struct NetDraw
{
    bool   any{false};
    double clock{0.0};
};
NetDraw netDraw;
} // namespace

void publish(int              num,
             const Rig*       rig,
             int              bodies,
             const glm::quat* rot,
             const glm::vec3* pos,
             float            scale,
             double           time,
             int              heldBy,
             za::U32          cut,
             bool             bleeds)
{
    if (num < 0)
    {
        return;
    }
    if (rig && rig->authored)
    {
        rig2::notePublished(num, *rig, bodies, rot); // (vr_rig2_record ragdoll)
    }
    if (num >= static_cast<int>(draw.byNum.size()))
    {
        draw.byNum.resize(static_cast<za::SizeT>(num) + 32);
    }
    Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    // The step before kept to draw from: not for a new one, one whose parts changed (his shotgun dropped), one a step
    // repeated (a second publish before the message: its creation), or one not published for a while.
    bool keep = p.rig == rig && p.bodies == bodies && time > p.time && time - p.time < 0.1;
    for (int b = 0; keep && b < bodies; b++)
    {
        keep = glm::distance(pos[b], p.pos[static_cast<za::SizeT>(b)]) <
               ragdollTeleport; // (as CL_RelinkEntities: a jump not lerped)
    }
    if (p.rig != rig)
    {
        p.drawn      = false; // (a new one)
        p.drawnFrame = -1;
    }
    if (keep)
    {
        p.prevRot    = p.rot;
        p.prevPos    = p.pos;
        p.prevTime   = p.time;
        p.prevHeldBy = p.heldBy;
        if (p.heldBy)
            p.prevHand = p.hand;
    }
    else if (!(p.rig == rig && time == p.time))
    {
        p.prevTime   = time;
        p.prevHeldBy = 0;
    }
    p.rig      = rig;
    p.still    = false;
    p.bodies   = bodies;
    p.cut      = cut;
    p.bleeds   = bleeds;
    p.scale    = scale;
    p.net      = false;
    p.poseTime = time;
    p.time     = time;
    for (int b = 0; b < bodies; b++)
    {
        p.rot[static_cast<za::SizeT>(b)] = rot[b];
        p.pos[static_cast<za::SizeT>(b)] = pos[b];
    }
    if (p.prevTime == time)
    {
        p.prevRot = p.rot;
        p.prevPos = p.pos;
    }
    // Only holders need a client sample. Keep the two hand histories of different
    // seats independent, even when both grabbed the same body.
    p.heldBy = 0;
    if (heldBy)
        seat::forEachLocalSeat([&](const SeatCtx& ctx)
        {
            const int first = 2 * ctx.index();
            const int mask  = heldBy & (3 << first);
            if (!mask)
                return;
            const seat::Scope   scope{ctx.mutableSeat()};
            const hands::State& hs = hands::current();
            if (!hs.valid)
                return;
            p.heldBy |= mask;
            for (int h = 0; h < 2; h++)
                p.hand[static_cast<za::SizeT>(first + h)] = hs.pos[h];
        });
}

bool republish(int num, const Rig* rig, double time)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()))
    {
        return false;
    }
    Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (p.rig != rig || !(time > p.time) || time - p.time >= 0.1 || p.heldBy != 0)
    {
        return false; // (as publish's keep: the full publish decides)
    }
    // publish's keep with the same pose again: the step before is the last one (its pose copied once: after that they
    // are the same), the hands none.
    if (!p.still)
    {
        p.prevRot    = p.rot;
        p.prevPos    = p.pos;
        p.prevHeldBy = 0;

        p.still = true;
    }
    p.prevTime = p.time;
    p.time     = time;
    return true;
}

bool published(int num)
{
    return num > 0 && num < static_cast<int>(draw.byNum.size()) && draw.byNum[static_cast<za::SizeT>(num)].rig != nullptr;
}

void unpublish(int num)
{
    if (num >= 0 && num < static_cast<int>(draw.byNum.size()))
    {
        draw.byNum[static_cast<za::SizeT>(num)].rig = nullptr;
    }
}

void unpublishAll()
{
    for (Published& p : draw.byNum)
    {
        p.rig = nullptr;
    }
    netDraw.any = false;
}

bool serverPose(int num, NetPose& out)
{
    if (!published(num))
    {
        return false;
    }
    const Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (p.net)
    {
        return false;
    }
    out.rig    = p.rig;
    out.bodies = p.bodies;
    out.cut    = p.cut;
    out.bleeds = p.bleeds;
    out.scale  = p.scale;
    out.time   = p.poseTime;
    out.rot    = p.rot.data();
    out.pos    = p.pos.data();
    return true;
}

void publishNet(int num, const NetPose& older, const NetPose& newer, double clock)
{
    if (num <= 0 || !newer.rig || newer.bodies <= 0 || newer.bodies > maxBones || older.rig != newer.rig ||
        older.bodies != newer.bodies)
    {
        return;
    }
    if (num >= static_cast<int>(draw.byNum.size()))
    {
        draw.byNum.resize(static_cast<za::SizeT>(num) + 32);
    }
    Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (p.rig != newer.rig)
    {
        p.drawn      = false;
        p.drawnFrame = -1;
    }
    p.rig      = newer.rig;
    p.net      = true;
    p.still    = false;
    p.bodies   = newer.bodies;
    p.cut      = newer.cut;
    p.bleeds   = newer.bleeds;
    p.scale    = newer.scale;
    p.prevTime = older.time;
    p.time     = newer.time;
    p.poseTime = newer.time;
    // (ragsync2) His own hands on it: led with them since these poses (leadWithHands), as the listen host's.
    const int first = 2 * CL_SeatIndex();
    p.heldBy        = hands::current().valid ? (newer.heldBy & 3) << first : 0;
    p.prevHeldBy    = (older.heldBy & 3) << first;
    for (int h = 0; h < 2; h++)
    {
        const auto i  = static_cast<za::SizeT>(first + h);
        p.hand[i]     = newer.hand[h];
        p.prevHand[i] = older.hand[h];
    }
    for (int b = 0; b < newer.bodies; b++)
    {
        const za::SizeT i = static_cast<za::SizeT>(b);
        p.prevRot[i]      = older.rot[b];
        p.prevPos[i]      = older.pos[b];
        p.rot[i]          = newer.rot[b];
        p.pos[i]          = newer.pos[b];
    }
    p.drawnFrame  = p.drawnFrame == host_framecount ? -1 : p.drawnFrame; // (drawn again with these)
    netDraw.clock = clock;
    netDraw.any   = true;
}

namespace
{

// Ragdoll `num`'s pose as drawn this frame (once a frame): between its last two steps at the client's time, as
// CL_RelinkEntities lerps a prop between the server's last two messages (vr_ragdoll_smooth); held by the local player's
// hands, moved with them since those steps (vr_ragdoll_held_local: a held prop is drawn in the hand each frame).

// An upper arm by its name (the active ragdolls' limb chains' rule: vr_ragactive.cpp's).
[[nodiscard]] bool upperArmBone(const char* n)
{
    return ZA_STRNCMP(n, "upperarm_", 9) == 0 || ZA_STRNCMP(n, "arm_", 4) == 0;
}

// A tug-of-war's held arm drawn longer (his note 2026-11-01: "a tunable IK stretch multiplier that applies to the
// forearm/upper arm of an enemy only during a tug of war, to make the weapon look a bit more attached to the enemy"):
// the physical tug's arms are ragdoll limbs, so the posed arms' IK stretch (agpose::stretch times
// vr_agrunt_tug_ik_stretch, QC VR_AGK_TugStretch) is laid on its drawn pose instead, the physics untouched. As the
// posed arms stretch (agarms::Placed::stretch): the upper arm stays on its shoulder S, each joint below it drawn k
// times as far from S along the arm (the forearm moved by (k - 1)(elbow - S), the hand by (k - 1)(wrist - S); a forearm
// with no hand of its own carries it: moved by (k - 1)(its far end - S)), k as much as brings the held point nearest
// the hold's target (your hand), at most the hold's stretch (eased in and out with the tug by the QC). Everything that
// reads the drawn pose (the drawn weapon on its hand, the disarm hulls, the hand drawn on the limb) follows it.
void stretchTugArms(int num, Published& p)
{
    for (int h = 0; h < 2; h++)
    {
        p.tugK[h]   = 1.f;
        p.tugGap[h] = p.tugGap0[h] = 0.f;
    }
    if (!svstatus::local().active || cls.state != ca_connected || !p.rig)
    {
        return;
    }
    const Rig& rig   = *p.rig;
    za::U32    moved = 0; // (two hands on one arm: stretched once)
    for (int h = 0; h < 2; h++)
    {
        box3d::RagdollHold hold;
        if (!box3d::ragdollHold(cl.viewentity, h, hold) || hold.num != num || !hold.tug || hold.stretch <= 1.f ||
            hold.part < 0 || hold.part >= p.bodies || hold.part >= rig.numBones)
        {
            continue;
        }
        // The held arm's chain from the held part up to its upper arm: [held (hand or forearm), (forearm), upper arm].
        int chain[3]{-1, -1, -1};
        int n     = 0;
        int upper = -1;
        for (int b = hold.part; b >= 0 && n < 3; b = rig.bones[b].parent)
        {
            chain[n++] = b;
            if (upperArmBone(rig.bones[b].name))
            {
                upper = b;
                break;
            }
        }
        if (upper < 0 || n < 2 || (p.cut & ((1u << chain[0]) | (1u << chain[1]))) || (moved & (1u << chain[0])))
        {
            continue; // (not an arm's, the upper arm itself, cut, or stretched already)
        }
        const auto drawnAt = [&](int b, const glm::vec3& rest)
        { return p.drawRot[static_cast<za::SizeT>(b)] * (rest * p.scale) + p.drawPos[static_cast<za::SizeT>(b)]; };
        const glm::vec3 shoulder = drawnAt(upper, rig.bones[upper].pivot);
        const int       fore     = chain[n - 2];
        const int       hand     = n == 3 ? chain[0] : -1;
        const glm::vec3 foreMove = (hand >= 0 ? drawnAt(fore, rig.bones[fore].pivot) : drawnAt(fore, rig.bones[fore].end)) -
                                   shoulder;
        const glm::vec3 handMove = hand >= 0 ? drawnAt(hand, rig.bones[hand].pivot) - shoulder : foreMove;
        const glm::vec3 held     = p.drawRot[static_cast<za::SizeT>(hold.part)] * hold.at +
                                   p.drawPos[static_cast<za::SizeT>(hold.part)];
        const glm::vec3 target   = hold.target + p.drawLead;
        const float     vv       = glm::dot(handMove, handMove);
        const float k = vv > 1e-4f ? 1.f + za::clamp(glm::dot(target - held, handMove) / vv, 0.f, hold.stretch - 1.f) : 1.f;
        p.tugK[h]    = k;
        p.tugGap0[h] = glm::distance(held, target);
        p.tugGap[h]  = glm::distance(held + handMove * (k - 1.f), target);
        if (k <= 1.f)
        {
            continue;
        }
        // The forearm, the hand and every part on them (by their nearest of the two up their parents).
        for (int b = 0; b < p.bodies && b < rig.numBones; b++)
        {
            int a = b;
            while (a >= 0 && a != fore && a != hand && a != upper)
            {
                a = rig.bones[a].parent;
            }
            if (a == fore || (a == hand && hand >= 0))
            {
                p.drawPos[static_cast<za::SizeT>(b)] += (a == fore ? foreMove : handMove) * (k - 1.f);
                moved |= 1u << b;
            }
        }
    }
}

// Each holding hand's place now from where it was as the drawn steps were (the same blend): the ragdoll moved by their
// mean, so the limb in the hand moves with it at the frame rate. (The client's own places, then and now: the server's
// hand and the drawn one differ by a constant offset that cancels.)
void leadWithHands(Published& p, float f, int seat, const hands::State& hs)
{
    if (!p.heldMask(seat) || !hs.valid)
    {
        return;
    }
    glm::vec3 lead{0.f};
    int       n = 0;
    for (int h = 0; h < 2; h++)
    {
        const int  bit = localHandMask(seat, h);
        const auto i   = static_cast<za::SizeT>(2 * seat + h);
        if (p.heldBy & bit)
        {
            const glm::vec3 then = (p.prevHeldBy & bit) ? glm::mix(p.prevHand[i], p.hand[i], f) : p.hand[i];
            lead += hs.pos[h] - then;
            n++;
        }
    }
    lead /= static_cast<float>(n);
    if (glm::length(lead) > heldLeadMost)
    {
        return; // (a jump: a teleport, the hand taken back)
    }
    p.drawLead = lead;
    for (int b = 0; b < p.bodies; b++)
    {
        p.drawPos[static_cast<za::SizeT>(b)] += lead;
    }
}
} // namespace
#ifndef QVR_NO_TESTS
bool checkSeatLead(const SeatCtx& first, const SeatCtx& second)
{
    Published    p{};
    hands::State hs{};
    hs.valid                                          = true;
    hs.pos[0]                                         = {10.f, 0.f, 0.f};
    p.heldBy                                          = localHandMask(first.index(), 0);
    p.hand[static_cast<za::SizeT>(first.index() * 2)] = {6.f, 0.f, 0.f};
    leadWithHands(p, 0.5f, second.index(), hs);
    if (p.drawLead != glm::vec3{0.f})
        return false;
    p.heldBy |= localHandMask(second.index(), 0);
    p.hand[static_cast<za::SizeT>(second.index() * 2)] = {12.f, 0.f, 0.f};
    leadWithHands(p, 0.5f, second.index(), hs);
    if (p.drawLead.x != -2.f)
        return false;
    leadWithHands(p, 0.5f, first.index(), hs);
    return p.drawLead.x == 4.f;
}
#endif
namespace detail
{
void drawnPose(int num)
{
    Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (p.drawnFrame == host_framecount && p.drawnSeat == CL_SeatIndex())
    {
        return;
    }
    p.drawnSeat      = CL_SeatIndex();
    p.drawnFrame     = host_framecount;
    p.drawLead       = glm::vec3{0.f};
    float        f   = 1.f;
    const double now = p.net ? netDraw.clock : cl.time; // (a remote server's: its entities' clock, netragdoll)
    if ((p.net || (vr_ragdoll_smooth.value != 0.f && !cl_nolerp.value)) && p.time > p.prevTime)
    {
        f = za::clamp(static_cast<float>((now - p.prevTime) / (p.time - p.prevTime)), 0.f, 1.f);
    }
    p.drawBlend = f;
    for (int b = 0; b < p.bodies; b++)
    {
        const za::SizeT i = static_cast<za::SizeT>(b);
        p.drawPos[i]      = glm::mix(p.prevPos[i], p.pos[i], f);
        p.drawRot[i]      = glm::slerp(p.prevRot[i], p.rot[i], f);
    }
    if (vr_ragdoll_held_local.value != 0.f && p.heldBy)
        leadWithHands(p, f, CL_SeatIndex(), hands::current());
    stretchTugArms(num, p);
}
} // namespace detail
namespace
{

void reportGetup()
{
    GetupWatch& g = getupWatch;
    if (g.moving > 0)
    {
        const float mean = g.sumSpeed / static_cast<float>(g.moving);
        Con_Printf(
            "knockdown: %d get-up drawn: %d frames over %.2f s, %.0f units/s, the fastest %.0f (%.1fx, frame %d), %d frames "
            "back on the one before; the animated model from frame %d (%.1fx the frames' before)\n",
            g.num,
            g.frames,
            g.lastTime - g.startTime,
            mean,
            g.maxSpeed,
            mean > 0.f ? g.maxSpeed / mean : 0.f,
            g.maxAt,
            g.backs,
            g.switchAt,
            g.switchRatio);
    }
    g = GetupWatch{};
}

// A frame of the get-up followed (vr_knockdown_debug 2), after the swaps: its vertices as drawn now.
void recordGetup()
{
    GetupWatch& g = getupWatch;
    if (g.num <= 0)
    {
        return;
    }
    if (g.num >= cl.num_entities || !svstatus::local().active || cl.mtime[0] > g.until ||
        cl.mtime[0] < g.from - 1.0) // (or a new map)
    {
        reportGetup();
        return;
    }
    entity_t* e       = &cl_entities[g.num];
    bool      swapped = false;
    for (const Swapped& s : swappedHere())
    {
        swapped = swapped || s.num == g.num;
    }
    GetupPoints& pts   = getupPoints;
    int          pose1 = 0, pose2 = 0;
    float        blend = 1.f;
    if (swapped ? !skinnedVertices(g.num, pts.now, nullptr, true) : !e->model || e->model->type != mod_alias)
    {
        return;
    }
    if (!swapped)
    {
        animatedVertices(e, pts.now, pose1, pose2, blend, true);
    }
    const double dt   = cl.time - g.lastTime;
    const bool   same = g.frames > 0 && pts.last.size() == pts.now.size() && dt > 0.0;
    if (g.frames > 0 && !same)
    {
        return; // (no time passed: a frame drawn twice)
    }
    const bool hadStep = same && pts.step.size() == pts.now.size() && g.frames > 1;
    float      step = 0.f, back = 0.f, along = 0.f;
    pts.step.resize(pts.now.size());
    for (za::SizeT v = 0; v < pts.now.size(); v++)
    {
        const glm::vec3 d = same ? pts.now[v] - pts.last[v] : glm::vec3{0.f};
        step += glm::length(d);
        if (hadStep)
        {
            back += za::max(-glm::dot(d, pts.step[v]), 0.f);
            along += glm::length(d) * glm::length(pts.step[v]);
        }
        pts.step[v] = d;
    }
    step /= static_cast<float>(za::max(static_cast<int>(pts.now.size()), 1));
    const float speed     = same ? step / static_cast<float>(dt) : 0.f;
    const float backShare = along > 1e-6f ? back / along : 0.f;
    if (g.frames == 0)
    {
        g.startTime = cl.time;
    }
    if (!swapped && g.skinned && g.switchAt < 0)
    {
        g.switchAt    = g.frames;
        g.switchRatio = g.recentSpeed > 0.f ? speed / g.recentSpeed : 0.f;
    }
    g.skinned = swapped;
    if (same)
    {
        g.sumSpeed += speed;
        g.moving++;
        if (speed > g.maxSpeed)
        {
            g.maxSpeed = speed;
            g.maxAt    = g.frames;
        }
        g.backs += backShare > 0.5f && step > 0.05f;
        g.recentSpeed = g.recentSpeed > 0.f ? g.recentSpeed + (speed - g.recentSpeed) * 0.2f : speed;
    }
    if (vr_knockdown_debug.value >= 3.f)
    {
        glm::vec3 mid{0.f};
        for (const glm::vec3& v : pts.now)
        {
            mid += v / static_cast<float>(pts.now.size());
        }
        Con_Printf(
            "knockdown: %d get-up frame %d: cl.time %.4f, %s, frame %d (poses %d..%d at %.2f), %.0f units/s, %.2f back, "
            "middle %.1f %.1f %.1f\n",
            g.num,
            g.frames,
            cl.time,
            swapped ? "ragdoll" : "animated",
            e->frame,
            pose1,
            pose2,
            blend,
            speed,
            backShare,
            mid.x,
            mid.y,
            mid.z);
    }
    pts.last   = pts.now;
    g.lastTime = cl.time;
    g.frames++;
}

} // namespace

void watchGetup(int num, double from, double until)
{
    if (getupWatch.num > 0)
    {
        reportGetup();
    }
    getupWatch       = GetupWatch{};
    getupWatch.num   = num;
    getupWatch.from  = from;
    getupWatch.until = until;
    getupPoints.last.clear();
    getupPoints.step.clear();
}

namespace
{
// The skinned model ("<model>#rag") of `p`: the one found last while it still is (loaded, its data still cached, its
// name; view::viewModel's check: Mod_ClearAll, an evicted alias, a campaign switch's reused slot), else Mod_ForName's
// (which loads it again). No name built and no model-table scan per drawn ragdoll per frame.
[[nodiscard]] qmodel_t* skinnedOf(Published& p)
{
    if (p.rig->authored)
    {
        return rig2::skinnedFor(p.rig->model); // "<model>#rig2": its blended skin (made again after a rig file's edit)
    }
    const char*     base = p.rig->model->name;
    const za::SizeT len  = ZA_STRLEN(base);
    qmodel_t*       m    = p.skinned;
    if (m && !m->needload && m->type == mod_alias && Cache_Check(&m->cache) && !ZA_STRNCMP(m->name, base, len) &&
        !ZA_STRCMP(m->name + len, skinnedSuffix))
    {
        return m;
    }
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%s", base, skinnedSuffix);
    p.skinned = Mod_ForName(name, false);
    return p.skinned;
}
// vr_debug_ragdoll_gun: ragdoll `num`'s held weapon (its loose bone) against its hand as drawn, every 0.25 s of the
// client's time: the weapon's middle from the middle of the part nearest it in the rest pose (where its hand holds it),
// beside that distance in the rest pose. The weapon follows the hand: the two stay close; it stays behind: they part.
// Not drawn with the body (hidden: no loose body made): said so.
double gunCheckNext = 0.0;
void   gunCheck(int num, const Published& p)
{
    const Rig& rig   = *p.rig;
    int        loose = -1;
    for (int b = 0; b < rig.numBones; b++)
    {
        loose = rig.bones[b].joint == Joint::Loose ? b : loose;
    }
    if (loose < 0)
    {
        return;
    }
    const auto* hdr  = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    const auto* tv   = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    const auto  rest = [&](int v)
    {
        const trivertx_t& t = tv[v];
        return glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                         t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                         t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
    };
    glm::vec3 gunRest{0.f};
    int       gunVerts = 0;
    for (int v = 0; v < rig.numVerts; v++)
    {
        if (rig.vertBone[static_cast<za::SizeT>(v)] == loose)
        {
            gunRest += rest(v);
            gunVerts++;
        }
    }
    if (gunVerts == 0)
    {
        return;
    }
    gunRest /= static_cast<float>(gunVerts);
    int   hand  = -1;
    float handD = 1e30f;
    for (int v = 0; v < rig.numVerts; v++)
    {
        const int b = rig.vertBone[static_cast<za::SizeT>(v)];
        if (b != loose && glm::distance(rest(v), gunRest) < handD)
        {
            handD = glm::distance(rest(v), gunRest);
            hand  = b;
        }
    }
    if (hand < 0)
    {
        return;
    }
    if (loose >= p.bodies)
    {
        Con_Printf("gun: %d its %s hidden (no loose body)\n", num, rig.bones[loose].name);
        return;
    }
    za::Vector<glm::vec3>& drawn = drawScratch.skinned;
    if (!skinnedVertices(num, drawn, nullptr, true))
    {
        return;
    }
    glm::vec3 gun{0.f}, gunR{0.f}, part{0.f}, partR{0.f};
    int       partVerts = 0;
    for (int v = 0; v < rig.numVerts; v++)
    {
        const int b = rig.vertBone[static_cast<za::SizeT>(v)];
        if (b == loose)
        {
            gun += drawn[static_cast<za::SizeT>(v)];
            gunR += rest(v);
        }
        else if (b == hand)
        {
            part += drawn[static_cast<za::SizeT>(v)];
            partR += rest(v);
            partVerts++;
        }
    }
    const float n = static_cast<float>(gunVerts), m = static_cast<float>(za::max(partVerts, 1));
    Con_Printf("gun: %d its %s %.1f units from its %s (the rest pose's %.1f)\n",
               num,
               rig.bones[loose].name,
               glm::distance(gun / n, part / m),
               rig.bones[hand].name,
               glm::distance(gunR / n, partR / m) * p.scale);
}
bool drawInfoPending = false; // vr_ragdoll_draw_info: printed as the ragdolls are next swapped in (drawn)

// vr_ragdoll_draw_info: each ragdoll drawn now, the renderer's own data for it (VR_AliasInstance: its light, occlusion
// group, wounds, retro textures and lighting...) as its skinned copy beside its .mdl's in the same place: each value
// that tells them apart (the stumps' are the ragdoll's own).
void printDrawInfo()
{
    int printed = 0;
    for (const Swapped& s : swappedHere())
    {
        entity_t* e = &cl_entities[s.num];
        if (e->model != s.skinned)
        {
            continue;
        }
        vraliasinstance_t inst[2];
        for (int k = 0; k < 2; k++)
        {
            qmodel_t* m   = k == 0 ? s.original : s.skinned;
            auto*     hdr = static_cast<aliashdr_t*>(Mod_Extradata(m));
            float     matrix[16];
            for (int i = 0; i < 16; i++)
            {
                matrix[i] = i % 5 == 0 ? (k == 0 && i < 15 ? hdr->scale[i / 5] : 1.f) : 0.f; // (the .mdl's quantised steps)
            }
            e->model = m;
            VR_AliasInstance(e, matrix, hdr, 1, &inst[k]);
        }
        e->model = s.skinned;
        Con_Printf("ragdoll draw: entity %d, %s drawn as %s (look %d)\n", s.num, s.original->name, s.skinned->name, s.look);
        int differ = 0;
        for (int k = 0; k < 2; k++)
        {
            const auto*        h    = static_cast<const aliashdr_t*>(Mod_Extradata(k == 0 ? s.original : s.skinned));
            const int          skin = e->skinnum >= 0 && e->skinnum < h->numskins ? e->skinnum : 0;
            const gltexture_t* t    = h->gltextures[skin][0];
            const gltexture_t* f    = h->fbtextures[skin][0];
            Con_Printf("  %s skin %d: %s %dx%d, fullbright %s\n",
                       k == 0 ? ".mdl" : "copy",
                       skin,
                       t ? t->name : "-",
                       t ? t->width : 0,
                       t ? t->height : 0,
                       f ? f->name : "-");
        }
        const auto* h0 = static_cast<const aliashdr_t*>(Mod_Extradata(s.original));
        const auto* h1 = static_cast<const aliashdr_t*>(Mod_Extradata(s.skinned));
        if (ZA_MEMCMP(h0->gltextures, h1->gltextures, sizeof(h0->gltextures)) != 0 ||
            ZA_MEMCMP(h0->fbtextures, h1->fbtextures, sizeof(h0->fbtextures)) != 0)
        {
            differ++;
            Con_Printf("  skins: the copy's textures are not its .mdl's now\n");
        }
        const auto field = [&](const char* name, const float* a, const float* b, int n)
        {
            bool same = true;
            for (int i = 0; i < n; i++)
            {
                same = same && za::abs(a[i] - b[i]) <= 1e-4f * za::max(1.f, za::abs(a[i]));
            }
            if (same)
            {
                return;
            }
            differ++;
            Con_Printf("  %s:", name);
            for (int i = 0; i < n; i++)
            {
                Con_Printf(" %g/%g", a[i], b[i]);
            }
            Con_Printf("  (.mdl/copy)\n");
        };
#define QVR_RAG_FIELD(f) field(#f, &inst[0].f[0], &inst[1].f[0], static_cast<int>(sizeof(inst[0].f) / sizeof(float)))
        QVR_RAG_FIELD(lightdir);
        QVR_RAG_FIELD(glow);
        field("ambient", &inst[0].ambient[0][0], &inst[1].ambient[0][0], 24);
        QVR_RAG_FIELD(surface);
        QVR_RAG_FIELD(ao);
        QVR_RAG_FIELD(wound);
        QVR_RAG_FIELD(woundside);
        QVR_RAG_FIELD(retro);
        QVR_RAG_FIELD(retropart);
        QVR_RAG_FIELD(skintint);
        QVR_RAG_FIELD(skintone);
        QVR_RAG_FIELD(hotblade);
        QVR_RAG_FIELD(glove);
        QVR_RAG_FIELD(dent);
        QVR_RAG_FIELD(dentscale);
        QVR_RAG_FIELD(gloveshell);
        QVR_RAG_FIELD(stump);
        QVR_RAG_FIELD(nails);
        field("recolor", &inst[0].recolor[0][0], &inst[1].recolor[0][0], 16);
#undef QVR_RAG_FIELD
        Con_Printf("  %d of the instance's values differ (its occlusion group %g/%g, retro textures' set %g/%g)\n",
                   differ,
                   inst[0].ao[0],
                   inst[1].ao[0],
                   inst[0].retro[0],
                   inst[1].retro[0]);
        printed++;
    }
    Con_Printf("ragdoll draw: %d ragdoll(s) compared\n", printed);
}

} // namespace

void drawInfo_f()
{
    drawInfoPending = true;
}

void swapModels()
{
    const bool gunChecks = vr_debug_ragdoll_gun.value != 0.f && cl.time >= gunCheckNext;
    if (gunChecks)
    {
        gunCheckNext = cl.time + 0.25;
    }
    // split18: last frame's swaps put back first, never dropped: a splitscreen seat's client (no restore of its own
    // before it read the server, CL_ReadFromServer's was seat 1's) kept the skinned model on a frame with no update for
    // the entity, unlisted, so it was drawn in its rest pose every other frame at high frame rates
    restoreModels();
    if ((!svstatus::local().active && !netDraw.any) || cls.state != ca_connected) // (a remote server's: vr_netragdoll.cpp)
    {
        return;
    }
    recordMotion();
    for (int num = 1; num < static_cast<int>(draw.byNum.size()) && num < cl.num_entities; num++)
    {
        Published& p = draw.byNum[static_cast<za::SizeT>(num)];
        entity_t*  e = &cl_entities[num];
        if (!p.rig || e->model != p.rig->model)
        {
            continue; // (the client shows something else: a head, a gib, nothing yet)
        }
        qmodel_t* skinned = skinnedOf(p);
        if (!skinned || skinned->type != mod_alias)
        {
            continue;
        }
        if (!p.rig->authored)
        {
            catchUpAO(skinned, *p.rig); // (the authored rig's copy: its own, rig2::skinnedFor)
        }
        if (!p.drawn)
        {
            draw.byNum[static_cast<za::SizeT>(num)].drawn = true;
            if (vr_debug_ragdoll.value)
            {
                // Its first frame drawn against what the animated model would have drawn now: the switch unseen.
                int   pose1 = 0, pose2 = 0;
                float blend = 0.f;
                animatedVertices(e, drawScratch.animated, pose1, pose2, blend);
                drawnPose(num);
                if (skinnedVertices(num, drawScratch.skinned, nullptr, true) &&
                    drawScratch.skinned.size() == drawScratch.animated.size())
                {
                    // (Its drawn vertices: not a hidden bone's, collapsed in both: the shotgun he dropped.)
                    float                      sum = 0.f, most = 0.f;
                    int                        n = 0;
                    za::Array<float, maxBones> boneMost{}; // (each bone's worst: which part the switch shows)
                    for (za::SizeT i = 0; i < drawScratch.skinned.size(); i++)
                    {
                        if (p.rig->vertBone[i] >= p.bodies || (p.cut & (1u << p.rig->vertBone[i])))
                        {
                            continue;
                        }
                        const float d = glm::distance(drawScratch.skinned[i], drawScratch.animated[i]);
                        sum += d * d;
                        most                         = za::max(most, d);
                        boneMost[p.rig->vertBone[i]] = za::max(boneMost[p.rig->vertBone[i]], d);
                        n++;
                    }
                    int worst = 0;
                    for (int b = 0; b < p.rig->numBones && b < maxBones; b++)
                    {
                        worst = boneMost[static_cast<za::SizeT>(b)] > boneMost[static_cast<za::SizeT>(worst)] ? b : worst;
                    }
                    Con_Printf(
                        "ragdoll: %d first drawn: the animated mesh (poses %d..%d at %.2f, frame %d) to the ragdoll's: "
                        "%.2f units rms, %.2f at most (%d vertices; the most on %s)\n",
                        num,
                        pose1,
                        pose2,
                        blend,
                        e->frame,
                        za::sqrt(sum / static_cast<float>(za::max(n, 1))),
                        most,
                        n,
                        p.rig->bones[worst].name);
                }
            }
        }
        drawnPose(num);
        if (gunChecks)
        {
            gunCheck(num, p);
        }
        trackPose(e);
        Swapped s;
        s.num                    = num;
        s.original               = e->model;
        s.previousPose           = e->previouspose;
        s.currentPose            = e->currentpose;
        s.lerpStart              = e->lerpstart;
        s.lerpTime               = e->lerptime;
        s.lerpFlags              = e->lerpflags;
        s.skinned                = skinned;
        s.ref                    = p.drawPos[0];
        s.bones                  = p.rig->numBones;
        const za::U32 viewHidden = num == hiddenHeadNum ? headBones(*p.rig) : 0u; // (the death view's camera in it)
        for (int b = 0; b < s.bones; b++)
        {
            // (A hidden bone: all its vertices at the pelvis, its triangles gone; a cut-off one's at the neck.)
            const bool cut   = b < p.bodies && (p.cut & (1u << b)) && !(viewHidden & (1u << b));
            const bool shown = b < p.bodies && !cut && !(viewHidden & (1u << b));
            glm::mat3  r     = shown ? glm::mat3_cast(p.drawRot[static_cast<za::SizeT>(b)]) * p.scale : glm::mat3{0.f};
            glm::vec3  t     = shown ? p.drawPos[static_cast<za::SizeT>(b)] - s.ref : glm::vec3{0.f};
            if (cut)
            {
                const Neck n = neckOf(p, b, p.drawRot, p.drawPos);
                r            = glm::mat3_cast(n.rot) * (p.scale * neckShrink);
                t            = n.at - r * n.pivot - s.ref;
            }
            float* out = &s.skin[static_cast<za::SizeT>(b * 12)];
            for (int row = 0; row < 3; row++)
            {
                out[row * 4 + 0] = r[0][row];
                out[row * 4 + 1] = r[1][row];
                out[row * 4 + 2] = r[2][row];
                out[row * 4 + 3] = t[row];
            }
        }
        // Its limbs' ends: blood trails when flung (vr_ragdoll_blood), a corpse's or a wounded one's (not shoved down unhurt).
        for (int b = 0; b < p.bodies; b++)
        {
            const Bone& bone = p.rig->bones[b];
            if (bone.joint != Joint::Loose && bone.parent >= 0 && !(p.cut & (1u << b)))
            {
                decals::limbTrail(num * maxBones + b,
                                  p.drawRot[static_cast<za::SizeT>(b)] * (bone.end * p.scale) +
                                      p.drawPos[static_cast<za::SizeT>(b)],
                                  p.bleeds);
            }
        }
        s.look  = za::clamp(static_cast<int>(vr_debug_ragdoll_look.value), 0, 3);
        s.frame = e->frame;
        s.alpha = e->alpha;
        if (s.look == 1)
        {
            // Its skinned model in its rest pose (every bone's matrix the identity) at the entity's own matrix
            // (drawMatrix: none): where the .mdl's pose 0 is drawn (look 2).
            for (int b = 0; b < s.bones; b++)
            {
                for (int i = 0; i < 12; i++)
                {
                    s.skin[static_cast<za::SizeT>(b * 12 + i)] = i % 5 == 0 ? 1.f : 0.f;
                }
            }
        }
        // questopt5-10: its pose's serial, a new one whenever the matrices differ from the last drawn (a still body
        // keeps its own: the renderer keeps its posed box, R_AliasPosedBox)
        const za::SizeT skinBytes = static_cast<za::SizeT>(s.bones) * 12 * sizeof(float);
        if (s.bones != p.lastBones || ZA_MEMCMP(s.skin.data(), p.lastSkin.data(), skinBytes) != 0)
        {
            p.poseSerial = VR_NewPoseSerial();
            p.lastBones  = s.bones;
            ZA_MEMCPY(p.lastSkin.data(), s.skin.data(), skinBytes);
        }
        s.serial = p.poseSerial;
        if (s.look >= 2)
        {
            // The .mdl itself in pose 0 (frame 0, no lerp), or nothing drawn (3): the look to compare with.
            e->frame        = 0;
            e->previouspose = e->currentpose = 0;
            e->lerpflags |= LERP_RESETANIM;
            e->alpha = s.look == 3 ? static_cast<byte>(ENTALPHA_ZERO) : e->alpha;
            swappedHere().pushBack(s);
            continue;
        }
        e->model        = skinned;
        e->previouspose = e->currentpose = 0; // (its one pose: no lerp from the corpse's)
        e->lerpflags &= static_cast<byte>(~(LERP_RESETANIM | LERP_RESETANIM2));
        swappedHere().pushBack(s);
    }
    recordGetup();
    if (drawInfoPending)
    {
        drawInfoPending = false;
        printDrawInfo();
    }
}

#ifdef QVR_TRACY
void tracyPlots()
{
    int count = 0, bodies = 0;
    for (const auto& p : draw.byNum)
        if (p.rig)
        {
            ++count;
            bodies += p.bodies;
        }
    VR_TracyPlot("Published ragdolls", count);
    VR_TracyPlot("Published ragdoll bodies", bodies);
}
#endif
void restoreModels()
{
    for (const Swapped& s : swappedHere())
    {
        entity_t* e = &cl_entities[s.num];
        if (s.look >= 2 && e->model == s.original)
        {
            e->frame        = s.frame;
            e->alpha        = s.alpha;
            e->previouspose = s.previousPose;
            e->currentpose  = s.currentPose;
            e->lerpstart    = s.lerpStart;
            e->lerptime     = s.lerpTime;
            e->lerpflags    = s.lerpFlags;
        }
        else if (e->model == s.skinned)
        {
            e->model        = s.original;
            e->previouspose = s.previousPose;
            e->currentpose  = s.currentPose;
            e->lerpstart    = s.lerpStart;
            e->lerptime     = s.lerpTime;
            e->lerpflags    = s.lerpFlags;
        }
    }
    swappedHere().clear();
}

const qmodel_t* sourceModel(const entity_t* e)
{
    const Swapped* s = swappedOf(e);
    return s && e->model == s->skinned ? s->original : nullptr;
}

int bonePoses(const entity_t* e, const float** matrices, za::U32* serial)
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned)
    {
        return 0;
    }
    if (matrices)
    {
        *matrices = s->skin.data();
    }
    if (serial)
    {
        *serial = s->serial;
    }
    return s->bones;
}

void stumpLook(const entity_t* e, float out[4])
{
    const Swapped* s = swappedOf(e);
    stumpLook(s && e->model == s->skinned ? s->num : -1, out);
}

const Rig* stumpLook(int num, float out[4])
{
    out[0] = out[1] = out[2] = out[3] = 0.f;
    if (!published(num))
    {
        return nullptr;
    }
    const Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (!p.cut)
    {
        return nullptr;
    }
    // Each cut bone's thickness at its cut: its rest vertices' mean distance from its axis, over the third of it by its
    // joint (the parent's ring the cone closes; vr_glsl.h StumpFlesh). Their mean, a little past it.
    za::U32 bits = 0;
    float   sum  = 0.f;
    int     n    = 0;
    for (int b = 0; b < za::min(p.bodies, 24); b++)
    {
        if (!(p.cut & (1u << b)))
        {
            continue;
        }
        bits |= 1u << b;
        const Bone&     bone  = p.rig->bones[b];
        const glm::vec3 along = bone.end - bone.pivot;
        const float     len   = glm::length(along);
        float           r     = 0.f;
        int             k     = 0;
        if (len > 1e-3f)
        {
            const glm::vec3 axis = along / len;
            for (const glm::vec3& q : bone.points)
            {
                const float t = glm::dot(q - bone.pivot, axis);
                if (t >= 0.f && t <= len * 0.35f)
                {
                    r += glm::length(q - bone.pivot - axis * t);
                    k++;
                }
            }
        }
        sum += k > 0 ? r / static_cast<float>(k) : za::max(bone.capsule, len * 0.25f);
        n++;
    }
    out[0] = static_cast<float>(bits);
    out[1] = za::max(stumpReach * sum / static_cast<float>(za::max(n, 1)) * p.scale, 0.5f);
    return p.rig;
}

bool drawnBox(const entity_t* e, glm::vec3& centre, glm::vec3 axes[3], glm::vec3& half)
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned || s->look == 1 || s->num >= static_cast<int>(draw.byNum.size()))
    {
        return false; // (vr_debug_ragdoll_look 1: drawn at rest where the entity stands, its .mdl's frame box)
    }
    const Published& p = draw.byNum[static_cast<za::SizeT>(s->num)];
    if (!p.rig || p.bodies <= 0)
    {
        return false;
    }
    // Its bones' ends as drawn, each with its capsule's radius (its thickness; a quarter of its length without one).
    za::Array<glm::vec4, maxBones * 2> points{};
    int                                n = 0;
    glm::vec3                          mid{0.f};
    for (int b = 0; b < p.bodies && b < p.rig->numBones; b++)
    {
        if (p.cut & (1u << b))
        {
            continue;
        }
        const Bone&      bone = p.rig->bones[b];
        const glm::quat& r    = p.drawRot[static_cast<za::SizeT>(b)];
        const glm::vec3& t    = p.drawPos[static_cast<za::SizeT>(b)];
        const float radius = (bone.capsule > 0.f ? bone.capsule : 0.25f * glm::distance(bone.pivot, bone.end)) * p.scale;
        for (const glm::vec3& at : {bone.pivot, bone.end})
        {
            const glm::vec3 w                   = r * (at * p.scale) + t;
            points[static_cast<za::SizeT>(n++)] = glm::vec4{w, radius};
            mid += w;
        }
    }
    if (n < 2)
    {
        return false;
    }
    mid /= static_cast<float>(n);
    // Its length: from the end farthest from its middle to the end farthest from that; then across it, level, and up.
    const auto farthest = [&](const glm::vec3& from)
    {
        int best = 0;
        for (int i = 1; i < n; i++)
        {
            best = glm::distance(glm::vec3{points[static_cast<za::SizeT>(i)]}, from) >
                           glm::distance(glm::vec3{points[static_cast<za::SizeT>(best)]}, from)
                       ? i
                       : best;
        }
        return glm::vec3{points[static_cast<za::SizeT>(best)]};
    };
    const glm::vec3 a = farthest(mid), b = farthest(a);
    glm::vec3       length = b - a;
    length.z = 0.f; // (level: a body lying or slumped is long along the floor; the box stands on it as the monster's)
    axes[0]  = glm::length(length) > 1e-3f ? glm::normalize(length) : glm::vec3{1.f, 0.f, 0.f};
    axes[2]  = glm::vec3{0.f, 0.f, 1.f};
    axes[1]  = glm::cross(axes[2], axes[0]);
    glm::vec3 lo{1e30f}, hi{-1e30f};
    for (int i = 0; i < n; i++)
    {
        const glm::vec3 w{points[static_cast<za::SizeT>(i)]};
        for (int k = 0; k < 3; k++)
        {
            const float d = glm::dot(w - mid, axes[k]);
            lo[k]         = za::min(lo[k], d - points[static_cast<za::SizeT>(i)].w);
            hi[k]         = za::max(hi[k], d + points[static_cast<za::SizeT>(i)].w);
        }
    }
    centre = mid + axes[0] * ((lo[0] + hi[0]) * 0.5f) + axes[1] * ((lo[1] + hi[1]) * 0.5f) +
             axes[2] * ((lo[2] + hi[2]) * 0.5f);
    half   = (hi - lo) * 0.5f;
    return true;
}

bool drawMatrix(const entity_t* e, float matrix[16])
{
    const Swapped* s = swappedOf(e);
    if (!s || e->model != s->skinned || s->look == 1)
    {
        return false; // (vr_debug_ragdoll_look 1: the entity's own matrix)
    }
    for (int i = 0; i < 16; i++)
    {
        matrix[i] = i % 5 == 0 ? 1.f : 0.f;
    }
    matrix[12] = s->ref.x;
    matrix[13] = s->ref.y;
    matrix[14] = s->ref.z;
    return true;
}

bool skinnedVertices(int num, za::Vector<glm::vec3>& out, za::Vector<glm::vec3>* normals, bool drawn)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.byNum[static_cast<za::SizeT>(num)].rig)
    {
        return false;
    }
    const Published& p       = draw.byNum[static_cast<za::SizeT>(num)];
    const Rig&       rig     = *p.rig;
    const bool       asDrawn = drawn && p.drawnSeat == CL_SeatIndex() && p.drawnFrame >= 0 &&
                               host_framecount - p.drawnFrame <= 1; // (this frame's or the last's)
    const auto&      rots    = asDrawn ? p.drawRot : p.rot;
    const auto&      poss    = asDrawn ? p.drawPos : p.pos;
    const auto*      hdr     = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    const auto*      tv      = reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
    out.resize(static_cast<za::SizeT>(rig.numVerts));
    if (normals)
    {
        normals->resize(static_cast<za::SizeT>(rig.numVerts));
    }
    za::Array<Neck, maxBones> necks{}; // (each cut bone's, once: not once per vertex)
    for (int b = 0; b < p.bodies && p.cut; b++)
    {
        if (p.cut & (1u << b))
        {
            necks[static_cast<za::SizeT>(b)] = neckOf(p, b, rots, poss);
        }
    }
    for (int v = 0; v < rig.numVerts; v++)
    {
        const trivertx_t& t = tv[v]; // the rest pose (0)
        const glm::vec3   r{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                            t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                            t.v[2] * hdr->scale[2] + hdr->scale_origin[2]};
        const int         b     = rig.vertBone[static_cast<za::SizeT>(v)];
        const bool        cut   = b < p.bodies && (p.cut & (1u << b)); // (its head cut off: at the neck)
        const Neck&       neck  = necks[static_cast<za::SizeT>(cut ? b : 0)];
        const auto        place = [&](int bone)
        {
            const bool  c  = bone < p.bodies && (p.cut & (1u << bone));
            const Neck& nk = necks[static_cast<za::SizeT>(c ? bone : 0)];
            return c ? nk.at + nk.rot * ((r - nk.pivot) * (p.scale * neckShrink))
                   : bone < p.bodies
                       ? rots[static_cast<za::SizeT>(bone)] * (r * p.scale) + poss[static_cast<za::SizeT>(bone)]
                       : poss[0];
        };
        out[static_cast<za::SizeT>(v)] = place(b);
        if (rig.authored && v < static_cast<int>(rig.weights.size()))
        {
            // (the authored rig's blend, as its skinned copy draws it: a cut bone's share at the neck, a hidden one's
            // at the pelvis)
            const ragdoll::VertWeights& w = rig.weights[static_cast<za::SizeT>(v)];
            if (w.n > 1)
            {
                glm::vec3 at{0.f};
                for (int i = 0; i < w.n; i++)
                {
                    at += w.w[i] * place(w.bone[i]);
                }
                out[static_cast<za::SizeT>(v)] = at;
            }
        }
        if (normals)
        {
            const glm::vec3 n{r_avertexnormals[t.lightnormalindex][0],
                              r_avertexnormals[t.lightnormalindex][1],
                              r_avertexnormals[t.lightnormalindex][2]};
            (*normals)[static_cast<za::SizeT>(v)] = cut            ? neck.rot * n
                                                    : b < p.bodies ? rots[static_cast<za::SizeT>(b)] * n
                                                                   : glm::vec3{0.f};
        }
    }
    return true;
}

namespace
{
// skinnedView's makings, one an entity (its last): what made them and the vertices.
struct SkinMemo
{
    int                            num{0};
    const Rig*                     rig{nullptr};
    const qmodel_t*                model{nullptr};
    int                            numVerts{0}, bodies{0};
    za::U32                        cut{0};
    float                          scale{0.f};
    za::Array<glm::quat, maxBones> rot{};
    za::Array<glm::vec3, maxBones> pos{};
    za::U32                        build{0};
    za::Vector<glm::vec3>          verts, nors;
    [[nodiscard]] bool             same(const Published& p) const
    {
        // (bit for bit: a value that only compares equal, -0 and 0, is made again)
        return rig == p.rig && model == p.rig->model && numVerts == p.rig->numVerts && bodies == p.bodies &&
               cut == p.cut && !ZA_MEMCMP(&scale, &p.scale, sizeof(scale)) &&
               !ZA_MEMCMP(rot.data(), p.rot.data(), sizeof(glm::quat) * maxBones) &&
               !ZA_MEMCMP(pos.data(), p.pos.data(), sizeof(glm::vec3) * maxBones);
    }
};
[[nodiscard]] za::SizeT heldBytes(const SkinMemo& x) // (vr_mem.hpp)
{
    return mem::heldBytes(x.verts) + mem::heldBytes(x.nors);
}
struct SkinMemos
{
    za::Vector<SkinMemo> memos;
    auto                 members()
    {
        return mem::list(memos);
    }
};
mem::Cache<SkinMemos> skinMemos{"ragdoll skinned vertices", mem::MapChange | mem::ModelReload | mem::GameDirChange};
constexpr za::SizeT   maxSkinMemos = 256; // (past it: all begun again)
} // namespace

bool skinnedView(int num, const glm::vec3*& pos, const glm::vec3*& nor, za::SizeT& count, za::U32& build)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.byNum[static_cast<za::SizeT>(num)].rig)
    {
        return false;
    }
    const Published&      p     = draw.byNum[static_cast<za::SizeT>(num)];
    za::Vector<SkinMemo>& memos = skinMemos.memos;
    SkinMemo*             m     = nullptr;
    for (SkinMemo& x : memos)
    {
        if (x.num == num)
        {
            m = &x;
            break;
        }
    }
    if (!m || !m->same(p))
    {
        if (!m)
        {
            if (memos.size() >= maxSkinMemos)
            {
                memos.clear(); // (entities gone: begun again)
            }
            memos.pushBack(SkinMemo{});
            m      = &memos.back();
            m->num = num;
        }
        if (!skinnedVertices(num, m->verts, &m->nors, false))
        {
            m->rig = nullptr; // (never the same as a ragdoll's)
            return false;
        }
        m->rig      = p.rig;
        m->model    = p.rig->model;
        m->numVerts = p.rig->numVerts;
        m->bodies   = p.bodies;
        m->cut      = p.cut;
        m->scale    = p.scale;
        m->rot      = p.rot;
        m->pos      = p.pos;
        m->build    = drawnpose::newBuild();
    }
    pos   = m->verts.data();
    nor   = m->nors.data();
    count = za::min(m->verts.size(), m->nors.size());
    build = m->build;
    return true;
}

bool drawnPart(int num, int part, glm::quat& rot, glm::vec3& pos, float& scale, const Rig** rig)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.byNum[static_cast<za::SizeT>(num)].rig ||
        part < 0 || part >= draw.byNum[static_cast<za::SizeT>(num)].bodies)
    {
        return false;
    }
    // As drawn this frame (drawnPose: between the steps, moved with the holding hands; made now if not drawn yet).
    drawnPose(num);
    const Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    if (rig)
    {
        *rig = p.rig;
    }
    rot   = p.drawRot[static_cast<za::SizeT>(part)];
    pos   = p.drawPos[static_cast<za::SizeT>(part)];
    scale = p.scale;
    return true;
}

bool drawnTugStretch(int num, int hand, float& factor, float& gap, float& gapWithout)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()) || !draw.byNum[static_cast<za::SizeT>(num)].rig ||
        hand < 0 || hand > 1)
    {
        return false;
    }
    drawnPose(num);
    const Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    factor             = p.tugK[hand];
    gap                = p.tugGap[hand];
    gapWithout         = p.tugGap0[hand];
    return true;
}

bool partShown(int num, int part)
{
    if (num < 0 || num >= static_cast<int>(draw.byNum.size()))
    {
        return false;
    }
    const Published& p = draw.byNum[static_cast<za::SizeT>(num)];
    return p.rig && part >= 0 && part < p.bodies && !(p.cut & (1u << part));
}

void boneTriangles(const Rig& rig, int bone, za::Vector<glm::vec3>& out)
{
    out.clear();
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(rig.model)));
    if (!hdr || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc)
    {
        return;
    }
    const auto* tv = reinterpret_cast<const trivertx_t*>(
        reinterpret_cast<const byte*>(hdr) + hdr->vertexes); // the rest pose (0)
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(hdr) + hdr->meshdesc);
    const auto* idx  = reinterpret_cast<const unsigned short*>(reinterpret_cast<const byte*>(hdr) + hdr->indexes);
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        int  c[3];
        bool on = false;
        for (int k = 0; k < 3; k++)
        {
            c[k] = desc[idx[i + k]].vertindex;
            on   = on || (c[k] < rig.numVerts && rig.vertBone[static_cast<za::SizeT>(c[k])] == bone);
        }
        if (!on || c[0] == c[1] || c[1] == c[2] || c[0] == c[2])
        {
            continue;
        }
        for (const int v : c)
        {
            const trivertx_t& t = tv[v];
            out.pushBack(glm::vec3{t.v[0] * hdr->scale[0] + hdr->scale_origin[0],
                                   t.v[1] * hdr->scale[1] + hdr->scale_origin[1],
                                   t.v[2] * hdr->scale[2] + hdr->scale_origin[2]});
        }
    }
}

void hideHeadOf(int num)
{
    hiddenHeadNum = num;
}

bool headHidden(int num)
{
    return num > 0 && num == hiddenHeadNum;
}

} // namespace qvr::ragdoll

// ----------------------------------------------------------------------------
// The skinned model ("<model>#rag"), made as Mod_LoadModel loads it: the .mdl's rest pose as a skeletal (IQM-style)
// mesh, each vertex on its bone, the bones' bind pose the rest pose itself; every frame shows its one pose. The skins
// are the .mdl's (its textures, not copies).
extern "C" int VR_SyntheticModel(qmodel_t* mod)
{
    if (rig2::makeSkinnedModel(mod))
    {
        return true; // "<model>#rig2": the authored rig's skinned body (vr_rig2.cpp)
    }
    if (shoulderjoin::makeModel(mod))
    {
        return true; // "<body>#shoulder": the player body's shoulder joins (vr_shoulderjoin.cpp)
    }
    if (agarmor::makeModel(mod))
    {
        return true; // "<model>#armor": its armour shells (vr_agarmor.cpp)
    }
    const za::SizeT len = ZA_STRLEN(mod->name), suffix = ZA_STRLEN(skinnedSuffix);
    if (len <= suffix || !modelmeta::has(mod, modelmeta::Trait::Ragdoll))
    {
        return false;
    }
    char base[MAX_QPATH];
    q_strlcpy(base, mod->name, za::min(sizeof(base), len - suffix + 1));
    qmodel_t*  src = Mod_ForName(base, false);
    const Rig* rig = src ? ragdoll::derivedRigFor(src) : nullptr; // (an authored rig's ragdoll: "#rig2", vr_rig2.cpp)
    if (!rig)
    {
        return false;
    }
    const auto* sh       = static_cast<const aliashdr_t*>(Mod_Extradata(src));
    const int   numVerts = sh->numverts_vbo, numIndexes = sh->numindexes, numBones = rig->numBones,
                numFrames = za::max(sh->numframes, 1);

    const int       start   = Hunk_LowMark();
    const za::SizeT hdrSize = sizeof(aliashdr_t) + sizeof(maliasframedesc_t) * static_cast<za::SizeT>(numFrames - 1);
    auto*           hdr     = static_cast<aliashdr_t*>(Hunk_Alloc(static_cast<int>(hdrSize)));
    auto*           bones   = static_cast<boneinfo_t*>(Hunk_Alloc(static_cast<int>(sizeof(boneinfo_t)) * numBones));
    auto*           bind    = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           poses   = static_cast<bonepose_t*>(Hunk_Alloc(static_cast<int>(sizeof(bonepose_t)) * numBones));
    auto*           verts   = static_cast<iqmvert_t*>(Hunk_Alloc(static_cast<int>(sizeof(iqmvert_t)) * numVerts));
    auto* indexes = static_cast<unsigned short*>(Hunk_Alloc(static_cast<int>(sizeof(unsigned short)) * numIndexes));

    hdr->ident    = sh->ident;
    hdr->version  = sh->version;
    hdr->scale[0] = hdr->scale[1] = hdr->scale[2] = 1.f;
    hdr->boundingradius                           = sh->boundingradius;
    hdr->numskins                                 = sh->numskins;
    hdr->skinwidth                                = sh->skinwidth;
    hdr->skinheight                               = sh->skinheight;
    hdr->numverts                                 = numVerts;
    hdr->numverts_vbo                             = numVerts;
    hdr->numtris                                  = sh->numtris;
    hdr->numframes                                = numFrames;
    hdr->synctype                                 = sh->synctype;
    hdr->flags                                    = sh->flags;
    hdr->size                                     = sh->size;
    hdr->numindexes                               = numIndexes;
    hdr->numposes                                 = 1;
    hdr->numbones                                 = numBones;
    hdr->poseverttype                             = aliashdr_t::PV_IQM;
    hdr->nextsurface                              = 0;
    for (int f = 0; f < numFrames; f++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): numframes >= 1 (Mod_LoadAliasModel's)
        hdr->frames[f]           = sh->frames[za::min(f, sh->numframes - 1)];
        hdr->frames[f].firstpose = 0;
        hdr->frames[f].numposes  = 1;
    }
    ZA_MEMCPY(hdr->gltextures, sh->gltextures, sizeof(hdr->gltextures));
    ZA_MEMCPY(hdr->fbtextures, sh->fbtextures, sizeof(hdr->fbtextures));
    for (int i = 0; i < MAX_SKINS; i++) // the source's texels, as offsets from this header (they are other blocks)
        hdr->texels[i] = sh->texels[i]
                             ? reinterpret_cast<const byte*>(sh) + sh->texels[i] - reinterpret_cast<const byte*>(hdr)
                             : 0;
    for (int b = 0; b < numBones; b++)
    {
        q_strlcpy(bones[b].name, rig->bones[b].name, sizeof(bones[b].name));
        bones[b].parent = -1;
        for (int i = 0; i < 12; i++)
        {
            const float id          = i % 5 == 0 ? 1.f : 0.f;
            bones[b].inverse.mat[i] = id;
            bind[b].mat[i]          = id;
            poses[b].mat[i]         = id;
        }
    }
    const auto* desc = reinterpret_cast<const aliasmesh_t*>(reinterpret_cast<const byte*>(sh) + sh->meshdesc);
    mdldequant::prepare(src); // (its dequantised offsets now if it isn't drawn yet: restVertex)
    for (int v = 0; v < numVerts; v++)
    {
        iqmvert_t& o = verts[v];
        // Shaded as the .mdl's rest pose is drawn (its dequantised place, its smoothed normal), as the monster was alive.
        signed char n[3];
        mdldequant::restVertex(sh, v, o.xyz, n);
        for (int i = 0; i < 3; i++)
        {
            o.norm[i] = static_cast<za::I8>(n[i]);
        }
        o.norm[3] = 0;
        o.st[0] = (static_cast<float>(desc[v].st[0]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinwidth));
        o.st[1] = (static_cast<float>(desc[v].st[1]) + 0.5f) / static_cast<float>(TexMgr_PadConditional(sh->skinheight));
        o.weight[0] = 255;
        o.weight[1] = o.weight[2] = o.weight[3] = 0;
        o.idx[0]                                = rig->vertBone[desc[v].vertindex];
        o.idx[1] = o.idx[2] = o.idx[3] = 0;
    }
    (void)fillAO(*rig, verts, numVerts); // (else later: catchUpAO)
    ZA_MEMCPY(indexes,
              reinterpret_cast<const byte*>(sh) + sh->indexes,
              sizeof(unsigned short) * static_cast<za::SizeT>(numIndexes));
    hdr->boneinfo     = reinterpret_cast<byte*>(bones) - reinterpret_cast<byte*>(hdr);
    hdr->bindpose     = reinterpret_cast<byte*>(bind) - reinterpret_cast<byte*>(hdr);
    hdr->boneposedata = reinterpret_cast<byte*>(poses) - reinterpret_cast<byte*>(hdr);
    hdr->vertexes     = reinterpret_cast<byte*>(verts) - reinterpret_cast<byte*>(hdr);
    hdr->indexes      = reinterpret_cast<byte*>(indexes) - reinterpret_cast<byte*>(hdr);

    if (mod->meshvbo)
    {
        GLMesh_DeleteVertexBuffer(mod); // (made again: its cache was given back)
    }
    GLMesh_LoadVertexBuffer(mod, hdr);
    mod->type      = mod_alias;
    mod->needload  = false;
    mod->numframes = numFrames;
    mod->synctype  = src->synctype;
    mod->flags     = src->flags;
    mod->path_id   = src->path_id;
    // Its bounds: everything it can reach lying about (the renderer doesn't cull a posed entity by them).
    for (int i = 0; i < 3; i++)
    {
        mod->mins[i] = mod->ymins[i] = mod->rmins[i] = -64.f;
        mod->maxs[i] = mod->ymaxs[i] = mod->rmaxs[i] = 64.f;
    }
    Hunk_MoveToCache(start, &mod->cache, hdr, mod->name); // its hunk blocks, without a copy (archive/ROUND25.md, "nohunk")
    Con_DPrintf("ragdoll: %s made (%d vertices, %d bones)\n", mod->name, numVerts, numBones);
    return true;
}

extern "C" void VR_RagdollSwap(void)
{
    netrag::clientFrame(); // (a remote server's ragdolls: their poses around this frame's clock, vr_netragdoll.cpp)
    ragdoll::swapModels(); // (the authored rig's: VR_Rig2Swap, after the armed ones' arms are solved)
    netrag::logFrame();    // (vr_mp_bodylog)
    rig2::advanceLerps();  // (the live grunts' frame lerps, as drawing their .mdl would)
}

extern "C" void VR_Rig2Swap(void)
{
    rig2::liveAll();      // (the live grunts not drawn by their arms' solve, vr_rig2_game.cpp)
    agarmor::benchPose(); // (vr_agarmor_bend: the armoured bodies' elbows and knees bent, debug)
    rig2::swapModels();   // (and the Rig Studio's subject on the authored rig: vr_rig2.cpp)
    agarmor::relink();    // (their armour, drawn with their bones: vr_agarmor.cpp)
}

extern "C" void VR_Rig2Restore(void)
{
    rig2::restoreModels(); // (once drawn: code between frames, the console's, the Rig Studio's, sees their own models)
    rig2::motionSample();  // (vr_rig2_motion_test: the meshes as just drawn)
}

extern "C" void VR_Rig2Latch(void)
{
    rig2::latch();
}

extern "C" void VR_RagdollRestore(void)
{
    ragdoll::restoreModels();
    rig2::restoreModels();
}
