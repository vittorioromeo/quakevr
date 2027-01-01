// The host's co-op controls, shared by the preset and the guest's rule lock.
#pragma once

#include "cvars/vr_cvars_mp.hpp"

namespace qvr
{
struct CoopRule
{
    cvar_t* var;
    float   classic;
    float   enhanced;
};
inline constexpr CoopRule coopRules[] = {
    {&vr_mp_friendly_fire, 1, 0},
    {&vr_mp_respawn_ammo, 0, 1},
    {&vr_mp_ammo_delay, 30, 30},
    {&vr_mp_respawn_health, 0, 1},
    {&vr_mp_health_delay, 30, 30},
    {&vr_mp_respawn_armor, 0, 0},
    {&vr_mp_armor_delay, 30, 30},
    {&vr_mp_respawn_mega, 0, 0},
    {&vr_mp_respawn_quad, 0, 0},
    {&vr_mp_respawn_pent, 0, 0},
    {&vr_mp_respawn_powerups, 0, 0},
    {&vr_mp_powerup_delay, 120, 120},
    {&vr_mp_death_mode, 0, 0},
    {&vr_mp_downed_ragdoll, 0, 0},
    {&vr_mp_keep_weapons, 0, 1},
    {&vr_mp_keep_ammo, 0, 1},
    {&vr_mp_min_ammo, 0, 1},
    {&vr_mp_spawn_health, 0, 100},
    {&vr_mp_share_keys, 0, 1},
    {&vr_mp_rejoin_keep, 1, 1},
};
} // namespace qvr
