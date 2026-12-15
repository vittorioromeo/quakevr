#include "vr_progs.hpp"
#include "vr_impact_table.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "console.h"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::impacts
{
using namespace catalog;
namespace
{
// The row of a material and a kind the QC asked for (out of range: the empty row).
[[nodiscard]] const Row& rowOf(float material, float kind)
{
    const int m = static_cast<int>(material);
    const int k = static_cast<int>(kind);
    return m >= 0 && m < materials && k >= 0 && k < kinds ? table[m][k] : table[0][static_cast<int>(HitKind::Bolt)];
}

// QC's crandom(): 2 x (random() - 0.5).
[[nodiscard]] float crandom()
{
    return 2.f * (PR_RandomNumber() - 0.5f);
}

} // namespace

void PF_impact()
{
    const Fx& f         = rowOf(G_FLOAT(OFS_PARM0), G_FLOAT(OFS_PARM1)).thing;
    G_FLOAT(OFS_RETURN) = 0.f;
    if (f.preset == 0)
    {
        return;
    }
    const float*    o      = G_VECTOR(OFS_PARM2);
    const float*    d      = G_VECTOR(OFS_PARM3);
    const float     amount = G_FLOAT(OFS_PARM4);
    const glm::vec3 dir{d[0], d[1], d[2]};
    glm::vec3       v = dir * f.dirScale + f.dirAdd;
    if (f.spray != glm::vec3{0.f})
    {
        // (as QC's [crandom() * x, crandom() * y, random() * z + lift]: x drawn first)
        const float x = crandom() * f.spray.x;
        const float y = crandom() * f.spray.y;
        const float z = PR_RandomNumber() * f.spray.z + f.lift;
        v += glm::vec3{x, y, z};
    }
    v                       = v * f.leafScale;
    const glm::vec3 org     = glm::vec3{o[0], o[1], o[2]} + dir * f.orgAlong;
    const float     count   = za::max(f.countMin, za::min(f.countMax, amount * f.countScale));
    const float     orgF[3] = {org.x, org.y, org.z};
    const float     dirF[3] = {v.x, v.y, v.z};
    progs::sendParticle2(orgF, dirF, f.preset, static_cast<int>(count));
    G_FLOAT(OFS_RETURN) = static_cast<float>(f.preset);
}

void PF_impactsound()
{
    const Row&      r     = rowOf(G_FLOAT(OFS_PARM0), G_FLOAT(OFS_PARM1));
    const int       slot  = static_cast<int>(G_FLOAT(OFS_PARM2));
    const Sound     which = slot == VR_IMPACT_LAYER ? r.layer : (slot == VR_IMPACT_OVER ? r.over : r.sound);
    const SoundSet& set   = soundSets[static_cast<int>(which)];
    const char*     pick  = "";
    if (which != Sound::None)
    {
        const float n = PR_RandomNumber();
        for (int i = 0; i < 4 && set.samples[i]; i++)
        {
            pick = set.samples[i];
            if (n < set.below[i])
            {
                break;
            }
        }
    }
    G_INT(OFS_RETURN) = PR_SetEngineString(pick);
}


} // namespace qvr::impacts
// PF_sound: a QC sound, printed under vr_debug_impacts ("impfx snd <ent> <channel> <sample> <volume 0-255> <attn>").
extern "C" void VR_DebugImpactSound(int ent, int channel, const char* sample, int volume, float attenuation)
{
    if (qvr::vr_debug_impacts.value)
    {
        Con_Printf("impfx snd %d %d %s %d %.2f\n", ent, channel, sample, volume, attenuation);
    }
}
