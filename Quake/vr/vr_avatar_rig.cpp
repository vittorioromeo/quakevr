// Living and ragdoll avatars use the same measured arm lengths and shoulder offsets.
#include "vr_mpavatar_cal.hpp"
#include "vr_arm_dimensions.hpp"
#include "vr_ragdoll.hpp"
#include "vr_units_bot.hpp"
#include "common.h"
#include "gl_model.h"
#include "vr_modelmetadata.hpp"
#include "console.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>

namespace qvr::avatar
{
float armBoneLength(float modelLen, float armLength, float measuredCm, float tweakCm, float cm)
{
    return za::max(5.f * cm, (measuredCm > 0.f ? measuredCm * cm : modelLen * CLAMP(0.5f, armLength, 2.f)) + tweakCm * cm);
}

} // namespace qvr::avatar
namespace qvr::mpavatar
{
using namespace calibration;
namespace
{

// Calibration `c`'s (null: none came, a bot's: the default body's) arms and shoulders on the doll rig `rig` (its rest
// units at size `scale` are world units): his upper arm's and forearm's drawn lengths over the rig's (setupBody's
// Subject, avatar::armBoneLength: measured, else the model's times his arm length, his tweaks on top), his shoulders'
// offset (metres of the model at his scale, as solveArm's clavicle: back, up, out) in its rest units.
[[nodiscard]] ragdoll::Proportions dollProportions(const Calibration* c, const ragdoll::Rig& rig, float scale)
{
    ragdoll::Proportions p;
    int                  upper = -1, fore = -1;
    for (int b = 0; b < rig.numBones; b++)
    {
        upper = ZA_STRCMP(rig.bones[b].name, "upperarm_l") == 0 ? b : upper;
        fore  = ZA_STRCMP(rig.bones[b].name, "forearm_l") == 0 ? b : fore;
    }
    if (upper < 0 || fore < 0 || scale <= 0.f)
    {
        return p;
    }
    const float worldScale = c ? static_cast<float>(c->v[calScale]) / 1000.f : units::defaultWorldScale();
    const float cm         = units::perMetre * worldScale * 0.01f;
    const float armLength  = c ? static_cast<float>(c->v[calArm]) / 1000.f : 1.f;
    const int   bones[2]   = {upper, fore};
    float       ratio[2];
    for (int k = 0; k < 2; k++)
    {
        const ragdoll::Bone& bone     = rig.bones[bones[k]];
        const float          modelLen = glm::distance(bone.pivot, bone.end) * scale;
        const float          measured = c ? static_cast<float>(c->v[calUpper + k]) / 10.f : 0.f;
        const float          tweak    = c ? static_cast<float>(c->v[calTweakUpper + k]) / 10.f : 0.f;
        ratio[k] = modelLen > 1e-3f ? avatar::armBoneLength(modelLen, armLength, measured, tweak, cm) / modelLen : 1.f;
    }
    p.upper            = ratio[0];
    p.fore             = ratio[1];
    const glm::vec3 so = c ? glm::vec3{static_cast<float>(c->v[calShoulders]),
                                       static_cast<float>(c->v[calShoulders + 1]),
                                       static_cast<float>(c->v[calShoulders + 2])} /
                                 1000.f
                           : bodycal::defaultShoulders;
    p.shoulder         = glm::vec3{-so.x, so.y, so.z} * units::perMetre; // (back -> forward)
    return p;
}

} // namespace

bool calibration::isDollRig(const ragdoll::Rig* rig)
{
    return rig && rig->model && modelmeta::has(rig->model, modelmeta::Trait::Doll);
}

const ragdoll::Rig* calibration::fitRig(const ragdoll::Rig* rig, const Calibration* c, float scale, int owner)
{
    if (!isDollRig(rig))
        return rig;
    const auto          p   = dollProportions(c, *rig, scale);
    const ragdoll::Rig* out = ragdoll::proportioned(rig, p);
    if (owner > 0)
        Con_DPrintf("dollrig: owner %d, %s, scale %.3f: upper arm x%.3f, forearm x%.3f, shoulders %.2f %.2f %.2f%s\n",
                    owner,
                    rig->model->name,
                    scale,
                    p.upper,
                    p.fore,
                    p.shoulder.x,
                    p.shoulder.y,
                    p.shoulder.z,
                    out == rig ? " (the model's own)" : "");
    return out;
}


} // namespace qvr::mpavatar
