#include "vr_physsound_client.hpp"
#include "vr_impact_catalog.hpp"
#include "vr_grunts.hpp"
#include "vr_device.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_foegrab.hpp"
#include "cmd.h"
#include "q_sound.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::physsound
{
namespace
{
// The client's own impacts (localImpact): each recording's sound (null: not found yet), and whose turn it is.
struct LocalSounds
{
    sfx_t*   impacts[materialCount][3][5]{};
    unsigned turn{0};
};
mem::Device<LocalSounds> localSounds; // seat-shared: the recordings are the one sound system's, whichever seat hears them

} // namespace

void registerPreviews()
{
    Cmd_AddCommand("vr_climb_mantle_grunt_test",
                   [] { S_LocalSound(climb::gruntSample(vr_climb_mantle_grunt_sound.value)); });
    Cmd_AddCommand("vr_foegrab_throw_grunt_test",
                   [] { S_LocalSound(climb::gruntSample(vr_foegrab_throw_grunt_sound.value)); });
}

void localPrecache()
{
    for (int m = 0; m < materialCount; m++)
    {
        for (int w = 0; w < 3; w++)
        {
            for (int i = 0; i < impactSets[m][w].count; i++)
            {
                localSounds.impacts[m][w][i] = S_PrecacheSound(impactSets[m][w].files[i]);
            }
        }
    }
}

void localImpact(Material material, int weight, const glm::vec3& at, float volume, float pitch)
{
    const int  m   = static_cast<int>(material);
    const int  w   = za::clamp(weight, 0, 2);
    const Set& set = impactSets[m][w];
    volume *= master() * materialGain[m];
    if (set.count <= 0 || volume <= 0.f)
    {
        return;
    }
    const unsigned k   = localSounds.turn++ % static_cast<unsigned>(set.count);
    sfx_t*&        sfx = localSounds.impacts[m][w][k];
    if (!sfx)
    {
        sfx = S_PrecacheSound(set.files[k]); // (no localPrecache yet: a client that joined in the middle of a map)
    }
    if (sfx)
    {
        vec3_t org{at.x, at.y, at.z};
        S_StartSoundPitch(0, 0, sfx, org, za::min(volume, 1.f), 1.5f, pitch);
    }
}

} // namespace qvr::physsound
