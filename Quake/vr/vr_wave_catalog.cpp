#include "vr_wave_catalog.hpp"
#include "vr_progs.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "strl_fn.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::wavecatalog
{
void refresh(Catalogue& c)
{
    if (!sv.active)
    {
        c.kinds  = 0;
        c.infect = 0;
        c.progs  = nullptr;
        return;
    }
    if (c.progs == sv.qcvm.progs && !ZA_STRCMP(c.map, sv.name) && c.ad == vr_ad_mounted.value)
    {
        return;
    }
    c.progs = sv.qcvm.progs;
    c.ad    = vr_ad_mounted.value;
    q_strlcpy(c.map, sv.name, sizeof(c.map));
    const progs::ServerVm vm;
    const func_t          kindCount   = progs::findFunction("VR_ARENA_KindCount");
    const func_t          kindName    = progs::findFunction("VR_ARENA_KindName");
    const func_t          kindRow     = progs::findFunction("VR_ARENA_ArmedRow");
    const func_t          infectCount = progs::findFunction("VR_Infect_UiCount");
    const func_t          infectName  = progs::findFunction("VR_Infect_UiName");
    c.kinds                           = za::clamp(static_cast<int>(progs::qcFloat(kindCount)), 0, maxKinds);
    for (int i = 0; i < c.kinds; i++)
    {
        progs::qcText(c.kindName[i], sizeof(c.kindName[i]), kindName, static_cast<float>(i));
        c.kindRow[i] = static_cast<int>(progs::qcFloat(kindRow, static_cast<float>(i)));
    }
    const func_t weapon     = progs::findFunction("VR_AM_UiWeapon");
    const func_t weaponName = progs::findFunction("VR_AM_UiWeaponName");
    c.codeCount             = 0;
    for (int code = 1; code < codeTop; code++)
    {
        int klass = -1;
        for (int row = 0; row < armedRows; row++)
        {
            c.fits[row][code] = static_cast<int>(progs::qcFloat(weapon, static_cast<float>(row), static_cast<float>(code)));
            if (c.fits[row][code] && klass < 0)
            {
                klass = c.fits[row][code] / 4;
            }
        }
        if (klass < 0)
        {
            continue;
        }
        progs::qcText(c.codeName[code], sizeof(c.codeName[code]), weaponName, static_cast<float>(code));
        const auto classOf = [&](int other)
        {
            for (int row = 0; row < armedRows; row++)
            {
                if (c.fits[row][other])
                {
                    return c.fits[row][other] / 4;
                }
            }
            return 0;
        };
        int at = c.codeCount++;
        while (at > 0 && classOf(c.codes[at - 1]) > klass)
        {
            c.codes[at] = c.codes[at - 1];
            at--;
        }
        c.codes[at] = code;
    }
    c.infect = za::clamp(static_cast<int>(progs::qcFloat(infectCount)), 0, maxInfect);
    for (int i = 0; i < c.infect; i++)
    {
        progs::qcText(c.infectName[i], sizeof(c.infectName[i]), infectName, static_cast<float>(i));
    }
}


Playback playback()
{
    if (!sv.active)
        return {};
    const auto& b     = progs::bindings();
    const float began = b.arenaWaveAt ? *b.arenaWaveAt : 0.f;
    return {began,
            began > 0.f && b.arenaWave ? static_cast<int>(*b.arenaWave) : 0,
            b.arenaPresetWaves ? static_cast<int>(*b.arenaPresetWaves) : 0};
}
} // namespace qvr::wavecatalog
