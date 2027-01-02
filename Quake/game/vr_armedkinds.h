// vr_armedkinds.h -- the armed humanoids' rows by name (VR_AM_Row, vr_armedmon.cpp: .vr_ag_kind), and what a row's code
// asks of them; the rows 0-3 (the grunt, the enforcer, the knight, the death knight) are read as their old numbers yet.
#pragma once

#include "vr/vr_weapon_ids.h"

namespace armed
{
inline constexpr float ogre = 6.0f; // (4, 5 AD's knights: qk::VR_AM_DGUARD, qk::VR_AM_DCROSSBOW)
inline constexpr float rows = 7.0f;

inline constexpr float classFists = 0.0f; // VR_AG_CLASS_FISTS
inline constexpr float classMelee = 1.0f; // VR_AG_CLASS_MELEE
inline constexpr float classAuto = 4.0f; // VR_AG_CLASS_AUTO
inline constexpr float gripReach = 52.0f; // VR_AG_GRIP_REACH: units a fists' holder punches from
inline constexpr float actSaw = 3.0f; // VR_AGP_SAW
inline constexpr float aidRockets = 3.0f; // AID_ROCKETS
inline constexpr float chainsaw = WID_CHAINSAW;
inline constexpr float grenadeLauncher = WID_GRENADE_LAUNCHER;
} // namespace armed
