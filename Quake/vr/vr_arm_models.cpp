#include "q_types.h"
#include "q_defs.h"
#include "gl_model.h"
#include "vr_agarms.hpp"
#include "vr_arm_models.hpp"
#include <glm/mat3x3.hpp>
#include "vr_mdldequant.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace hitreact_detail
{
// (the enforcer's: its torso's sides from its lower 0.6, under its shoulder pads; its wrist 20 degrees more, its guns
// held turned further on its long forearms; its twist share as the grunt's, 0.75 left elbows stuck the wrong way:
// archive/ROUND22.md, "The enforcer's rig fixed")
const ArmedRig armedRigs[] = {
    {modelmeta::Id::VrGrunt,
     555,
     {32, 26, 31},
     {{463, 548}},
     1,
     {497, 545},
     {498, 514},
     529,
     496,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     148,
     1.f,
     0.5f,
     0.f},
    {modelmeta::Id::VrEnforcer,
     479,
     {41, 364, 365},
     {{22, 23}, {100, 100}, {400, 430}, {455, 478}},
     4,
     {425, 420},
     {407, 100},
     409,
     412,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     322,
     0.6f,
     0.5f,
     20.f},
    // (the knight, vr_agknight: his sword's pieces hidden (vr_monstermods.cpp knownSwords), its pommel 568/571, its
    // tip 561/564, its guard's ends 537/594 the roll; his fist 106, 110, 114; the chest's front 224)
    {modelmeta::Id::VrKnight,
     655,
     {106, 110, 114},
     {{334, 336}, {363, 365}, {524, 524}, {535, 540}, {557, 648}},
     5,
     {568, 571},
     {561, 564},
     537,
     594,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     224,
     1.f,
     0.5f,
     0.f},
    // (the death knight, vr_agdknight: his sword's blade and guard hidden (knownSwords: 42.., 332.., 525..), its pommel
    // 55/56, its tip 46/45, its guard's ends 351/342 the roll; his fist 79, 67, 75 (the stillest in the sword's space
    // over his living frames, 2.2-2.6 rms); the chest's front 74; his torso's sides under the pauldrons, as the enforcer's)
    {modelmeta::Id::VrHknight,
     538,
     {79, 67, 75},
     {{42, 58}, {332, 365}, {525, 532}},
     3,
     {55, 56},
     {46, 45},
     351,
     342,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     74,
     0.6f,
     0.5f,
     0.f},
    // (AD's death guard and crossbow knight as armed knights, QC rows 4 and 5: AD's meshes made without their weapons
    // in the knight's frames (vr_monstermods.cpp VR_AdArmedModelFile), on their authored rigs
    // (quakevr/rigs/vrdguard.rig2.txt, vrdcrossbow.rig2.txt); their own pose kinds (agpose::adKnight, adCrossbow:
    // nothing shared since unsharead). The death guard's sword 544..584, its pommel 566/571, its tip 554/565, its
    // guard's ends 575/578; his fist 511, 519, 521 (the stillest in the sword's space over his living frames, 0.3 rms).
    // The crossbow 772..1119, its stock 1008/1068, its bow's front 917/817, its top and bottom 924/1007; his fist 494,
    // 495, 502 (0.4 rms). One body, vertex for vertex: the chest's front 51. The crossbow knight's arms retargeted to
    // the death guard's (adrigs2): his shoulders (vrdguard.rig2.txt) moved by QC's fit shifts' difference (-1 1.6
    // -0.3), his arms' bones 6.52/11.08 (right), 6.41/11.21 (left))
    {modelmeta::Id::VrDguard,
     585,
     {511, 519, 521},
     {{544, 584}},
     1,
     {566, 571},
     {554, 565},
     575,
     578,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     51,
     1.f,
     0.5f,
     0.f,
     4,
     {-1, 5},
     {{1.f, 0.f, 0.f, 0.f}, {0.7457f, 0.5337f, 0.1364f, 0.3749f}}},
    {modelmeta::Id::VrDcrossbow,
     1120,
     {494, 495, 502},
     {{772, 1119}},
     1,
     {1008, 1068},
     {917, 817},
     924,
     1007,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     51,
     1.f,
     0.5f,
     0.f,
     5,
     {4, -1},
     {{0.8973f, 0.3567f, -0.2089f, 0.1548f}, {1.f, 0.f, 0.f, 0.f}},
     {{2.5f, -7.4f, 17.2f, 6.52f, 11.08f}, {2.5f, 10.1f, 16.7f, 6.41f, 11.21f}},
     4.f},
    // (the ogre, vr_agogre: his grenade launcher 382..415, his chainsaw 416..496, its motor's back 451/456, its bar's
    // tip 418/430, its sides 445/447 the roll; his fist 371, 368, 381 (0.6-1.2 units still in the saw's space over his
    // living frames); the chest's front 176; his own pose kind, agpose::ogre)
    {modelmeta::Id::VrOgre,
     497,
     {371, 368, 381},
     {{382, 496}},
     1,
     {451, 456},
     {418, 430},
     445,
     447,
     "upperarm_r",
     "forearm_r",
     "upperarm_l",
     "forearm_l",
     176,
     1.f,
     0.5f,
     0.f},
};

// The kind whose pose keys and grips row `a` takes (agpose, aggrip).
[[nodiscard]] int armedPoseKind(const ArmedRig* a)
{
    return a->poseKind >= 0 ? a->poseKind : static_cast<int>(a - armedRigs);
}

// `model`'s row (nullptr: not an armed monster's model).
[[nodiscard]] const ArmedRig* armedRigOf(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    const modelmeta::ModelMetadata& meta = modelmeta::get(model);
    for (const ArmedRig& a : armedRigs)
    {
        if (meta.is(a.model))
        {
            return &a;
        }
    }
    return nullptr;
}

[[nodiscard]] bool isGunVertex(const ArmedRig& a, int v)
{
    for (int i = 0; i < a.numGun; i++)
    {
        if (v >= a.gun[i].first && v <= a.gun[i].last)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] int boneNamed(const ragdoll::Rig& rig, const char* name)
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

[[nodiscard]] Region regionOf(const ragdoll::Bone& b)
{
    // (ragdoll::boneRegion: positional damage's struck part's too; a loose piece, a tail or a wing moves with the body)
    const int r = ragdoll::boneRegion(b);
    return r == VR_REGION_NONE ? Region::Body : static_cast<Region>(r);
}

[[nodiscard]] int findBone(const ragdoll::Rig& rig, Region region, int parent)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        if (regionOf(rig.bones[b]) == region && (parent < -1 || rig.bones[b].parent == parent) &&
            rig.bones[b].joint != ragdoll::Joint::Loose)
        {
            return b;
        }
    }
    return -1;
}

[[nodiscard]] int chestOf(const ragdoll::Rig& rig)
{
    for (int b = 0; b < rig.numBones; b++)
    {
        if (rig.bones[b].role == modelmeta::BoneRole::Chest)
        {
            return b;
        }
    }
    return findBone(rig, Region::Body, 0); // (a child of the root that is the body's)
}

// A frame (x forward, z up) as a rotation.
[[nodiscard]] glm::quat frameRot(const glm::vec3& fw, const glm::vec3& upHint)
{
    const glm::vec3 x = glm::length(fw) > 1e-5f ? glm::normalize(fw) : glm::vec3{1.f, 0.f, 0.f};
    glm::vec3       z = upHint - x * glm::dot(upHint, x);
    z = glm::length(z) > 1e-4f ? glm::normalize(z)
                               : glm::normalize(glm::cross(x, glm::vec3{0.f, 1.f, 0.f}) + glm::vec3{0.f, 0.f, 1e-3f});
    const glm::vec3 y = glm::cross(z, x);
    return glm::normalize(glm::quat_cast(glm::mat3{x, y, z}));
}
static bool isGunOf(const void* row, int v)
{
    return isGunVertex(*static_cast<const ArmedRig*>(row), v);
}
// The skin's spec of an armed rig's model (vr_agarms): its arms' bones, its chest, its rest gun's turn (the hands' grips).
bool specOf(const ArmedRig& a, const ragdoll::Rig& rig, const aliashdr_t* hdr, agarms::Spec& s)
{
    if (hdr->numverts != a.numVerts || rig.numVerts != hdr->numverts)
    {
        return false;
    }
    s.kind                 = static_cast<int>(&a - armedRigs);
    s.upper[0]             = boneNamed(rig, a.upperR);
    s.fore[0]              = boneNamed(rig, a.foreR);
    s.upper[1]             = boneNamed(rig, a.upperL);
    s.fore[1]              = boneNamed(rig, a.foreL);
    s.chest                = boneNamed(rig, "chest");
    s.chest                = s.chest >= 0 ? s.chest : chestOf(rig);
    const glm::vec3 rear   = (mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunRear[0]) +
                              mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunRear[1])) *
                             0.5f;
    const glm::vec3 muzzle = (mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunMuzzle[0]) +
                              mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunMuzzle[1])) *
                             0.5f;
    s.gunRear              = rear;
    s.gunMuzzle            = muzzle;
    s.gunRot               = frameRot(muzzle - rear,
                                      mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunTop) -
                                          mdldequant::modelVertex(hdr, 0, 0, 0.f, a.gunBottom));
    for (int side = 0; side < 2; side++)
    {
        // (a hand's frame carried from another row's model: vr_agarms_handframes' numbers; an identity left there means
        // none measured yet: its own rest gun's)
        const float* q       = a.handTurn[side];
        const bool   carried = a.handFrom[side] >= 0 && !(q[0] == 1.f && q[1] == 0.f && q[2] == 0.f && q[3] == 0.f);
        s.gripRot[side]      = carried ? glm::normalize(glm::quat{q[0], q[1], q[2], q[3]}) : s.gunRot;
        const float* r       = a.armsRef[side];
        s.refS[side]         = glm::vec3{r[0], r[1], r[2]};
        s.refLu[side]        = r[3];
        s.refLf[side]        = r[4];
    }
    s.isGun      = isGunOf;
    s.row        = &a;
    s.torsoSides = a.torsoSides;
    s.torsoWide  = a.torsoWide;
    s.twistShare = a.twistShare;
    s.wristMore  = a.wristMore;
    return true;
}

} // namespace hitreact_detail
