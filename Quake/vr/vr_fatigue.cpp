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
#include "cvar.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_progs.hpp"
#include "vr_connection.hpp"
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

// An explicit test command selects the connection to hold. Reset on disconnect, including slot reuse.
struct StaminaHold
{
    float share = -1.f;
};
seat::PerConnection<StaminaHold, seat::Replication::Authoritative> holds{"stamina test"};

[[nodiscard]] bool hasStamina()
{
    const FieldOffsets& f = fields();
    return bindings().isVrProgs && f.vr_stamina_used >= 0 && f.vr_stamina_time >= 0;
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
    if (!sv.active)
    {
        Con_Printf("vr_stamina_set: no local game\n");
        return;
    }
    const ServerVm vm;
    if (edict_t* ent = placementPlayer(Cmd_LocalSeat()); ent && hasStamina())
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
            if (vr_debug_stamina_hold.value)
                holds.get(clientSlot(ent)).share = share;
            Con_Printf("stamina: %.2f (was %.2f)%s\n", share, before, vr_debug_stamina_hold.value ? ", held" : "");
        }
    }
    else
    {
        Con_Printf("vr_stamina_set: no Quake VR progs\n");
    }
}

} // namespace

void serverFrame()
{
    if (!vr_debug_stamina_hold.value || !sv.active || !hasStamina())
        return;
    const progs::ServerVm vm;
    for (int slot = 0; slot < svs.maxclients; ++slot)
    {
        float& share  = holds.get(slot).share;
        auto&  client = svs.clients[slot];
        if (!client.active || !client.edict)
            continue;
        if (share < 0.f)
        {
            // With no explicit target the debug toggle tracks the primary local player only.
            if (progs::loopbackSeat(client.edict) != 0)
                continue;
            share = progs::staminaLeft(client.edict) / progs::staminaMax();
        }
        setStamina(client.edict, share);
    }
}

void registerCommands()
{
    Cvar_SetCallback(&vr_debug_stamina_hold,
                     [](cvar_t* var)
    {
        if (!var->value)
            for (int i = 0; i < MAX_SCOREBOARD; ++i)
                holds.get(i) = {};
    });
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
