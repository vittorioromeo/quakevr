// Rig queries shared by simulation and presentation. No draw or physics state.
#include "q_defs.h"
#include "gl_model.h"
#include "vr_ragdoll.hpp"
#include "vr_region_shared.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::ragdoll
{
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

bool belowChest(const Bone& b)
{
    return boneRegion(b) == VR_REGION_LEG || !ZA_STRNCMP(b.name, "pelvis", 6) || !ZA_STRNCMP(b.name, "spine", 5);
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
} // namespace qvr::ragdoll
