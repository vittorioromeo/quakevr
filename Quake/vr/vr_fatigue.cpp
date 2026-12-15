// vr_fatigue.cpp -- see vr_fatigue.hpp.

#include "vr_fatigue.hpp"
#include "cvar_type.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/constants.hpp>
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_progs.hpp"
#include "vr_weight.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Pow.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_phys.h"


namespace qvr::fatigue
{
namespace
{

using namespace progs;

float heldAt = -1.f; // vr_debug_stamina_hold: the share the game's stamina is kept at (-1: not yet taken)

// The local server's player, its stamina's fields (the VR progs), or null.
[[nodiscard]] edict_t* player()
{
    edict_t* const p = localPlayer();
    if (!p || !bindings().isVrProgs)
    {
        return nullptr;
    }
    const FieldOffsets& f = fields();
    return f.vr_stamina_used >= 0 && f.vr_stamina_time >= 0 ? p : nullptr;
}

// The game's stamina to `share` (0..1), none coming back for vr_parry_stamina_delay. On the server's VM.
void setStamina(edict_t* ent, float share)
{
    const FieldOffsets& f              = fields();
    fieldFloat(ent, f.vr_stamina_used) = progs::staminaMax() * (1.f - za::clamp(share, 0.f, 1.f));
    fieldFloat(ent, f.vr_stamina_time) = static_cast<float>(qcvm->time);
}

// vr_stamina_set <0..1>: the game's stamina at that share (0: none, 1: rested); with vr_debug_stamina_hold, kept there.
void set_f()
{
    qcvm_t* oldvm = nullptr;
    if (!sv.active)
    {
        Con_Printf("vr_stamina_set: no local game\n");
        return;
    }
    PR_PushQCVM(&sv.qcvm, &oldvm);
    if (edict_t* ent = player())
    {
        const float before = progs::staminaLeft(ent) / progs::staminaMax();
        if (Cmd_Argc() < 2)
        {
            Con_Printf("vr_stamina_set <0..1>: the stamina now %.2f\n", before);
        }
        else
        {
            const float share = za::clamp(Q_atof(Cmd_Argv(1)), 0.f, 1.f);
            setStamina(ent, share);
            heldAt = share;
            Con_Printf("stamina: %.2f (was %.2f)%s\n", share, before, vr_debug_stamina_hold.value ? ", held" : "");
        }
    }
    else
    {
        Con_Printf("vr_stamina_set: no Quake VR progs\n");
    }
    PR_PopQCVM(oldvm);
}

} // namespace

void serverFrame()
{
    if (!vr_debug_stamina_hold.value)
    {
        heldAt = -1.f;
        return;
    }
    if (!sv.active)
    {
        return;
    }
    progs::ServerVm serverVm;
    if (edict_t* ent = player())
    {
        if (heldAt < 0.f)
        {
            heldAt = progs::staminaLeft(ent) / progs::staminaMax();
        }
        setStamina(ent, heldAt);
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_stamina_set", set_f);
}

float speedScaleFor(float left)
{
    if (!vr_stamina_speed.value)
    {
        return 1.f;
    }
    const float least = za::clamp(vr_stamina_speed_min.value, 0.05f, 1.f);
    return 1.f - (1.f - least) * weight::tiredShare(left);
}

} // namespace qvr::fatigue

extern "C" cvar_t sv_maxspeed; // sv_user.c

// SV_AirMove (walking, and in the air): tired, the most speed the stick moves you at (sv_maxspeed) times this. This
// player's own stamina, as the progs sent it last frame (.vr_melee_hud: the pool on; .vr_stamina_used: what is spent).
// 1 without the VR progs, with the pool off, or rested above vr_weight_stamina_from.
extern "C" float VR_StaminaSpeedScale(edict_t* ent)
{
    using namespace qvr;
    using namespace qvr::progs;
    if (!ent || !bindings().isVrProgs)
    {
        return 1.f;
    }
    const FieldOffsets& f     = fields();
    const bool          on    = (static_cast<int>(fieldFloatOr(ent, f.vr_melee_hud, 0.f)) & 128) != 0;
    const float         left  = on ? staminaLeft(ent) / staminaMax() : 1.f; // (the QC's pool: progs::staminaMax)
    const float         scale = fatigue::speedScaleFor(left);
    return scale;
}

// SV_AirMove: holding the hammer or the mace (QC .vr_heavy_move, vr_admelee_heavy_speed), times the most walking speed.
// 1 without the VR progs or when it is unset.
extern "C" float VR_HeavyMoveScale(edict_t* ent)
{
    using namespace qvr::progs;
    if (!ent || !bindings().isVrProgs)
    {
        return 1.f;
    }
    const float share = fieldFloatOr(ent, fields().vr_heavy_move, 1.f);
    return share > 0.f && share < 1.f ? share : 1.f;
}
