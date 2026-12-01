// vr_cvars.hpp -- Quake VR cvars by name (definitions generated from vr_cvars.inc): include it only where one is read
// (vr_x.value), so an edit of the list recompiles those files alone. A file that reads a few cvars includes their areas
// instead (cvars/vr_cvars_<area>.hpp, generated from vr_cvars.inc by Misc/quakevr/includes/gen_cvar_areas.py: rerun it
// after adding a cvar; the build's cvar_areas check says so). The rest that was here has headers of its own:
// - vr_tunables.hpp: the tuning constants by name (vr_tunables.inc); their type and functions: vr_tunables_api.hpp;
// - vr_monstervalues.hpp, vr_weaponvalues.hpp: the data tables' named values (vr_monsterdata.inc, vr_weaponvalues.inc);
// - vr_cvars_util.hpp: cvars::forEach, cvars::Override, cvars::Snapshot;
// - vr_config.hpp: registerCvars, the config's writer (saveConfigNow, configFrame), standInTables.

#pragma once

// Only the cvar type (no C library, no cvar functions: cvar.h): modules that need nothing else of the engine stay free
// of its headers.
#include "cvar_type.h"

#include "Zancle/Base/InitializerList.hpp"


namespace qvr
{

// A setting's kind in multiplayer (MP_PLAN B3's "settings in three kinds"), or'ed into its flags in vr_cvars.inc where
// the game's balance or the player's choices are concerned: QVR_RULE a server rule (the host's value governs every
// player: vr_serverrules.cpp), QVR_PREF a per-player preference the server judges each player by (vr_clientprefs.cpp's
// list), QVR_OWN the player's own (his senses, his own hands' look and feel: never sent). Kept apart from the engine's
// cvarflags_t (vr_cvars.cpp masks them out); cvars::kindOf reads them. A setting on a rule page of the menu without one
// is warned about (vr_serverrules.cpp checkKinds).
inline constexpr unsigned QVR_RULE    = 1u << 28;
inline constexpr unsigned QVR_PREF    = 1u << 29;
inline constexpr unsigned QVR_OWN     = 1u << 30;
inline constexpr unsigned qvrKindMask = QVR_RULE | QVR_PREF | QVR_OWN;

#define QVR_CVAR(name, def, flags) extern cvar_t name;
#include "vr_cvars.inc"
#undef QVR_CVAR

extern cvar_t vr_backend;

// The weapon table's slots (vr_weapons.hpp numSlots; vr_weaponvalues.hpp's table). Here, not there:
// gen_vr_cvars_qc reads it from this file.
inline constexpr int weaponSlotCount = 58;

namespace obs
{
// Clean recording (vr_obs.cpp): what OBS recording now leaves out (vr_obsrec_*; false while it doesn't record).
enum class Hide
{
    GhostHands, // vr_obsrec_ghost_hands
    Debug,      // vr_obsrec_debug: debug markers (hotspot marks, the profiler's panel)
    Messages,   // vr_obsrec_messages: Recording Mode (recordingClean)
};
[[nodiscard]] bool hides(Hide what);
} // namespace obs

// Recording mode (vr_recording_clean, the player's; vr_recording_clean_map, the map's: the trailer scene; and while OBS
// records, vr_obsrec_messages): no tips, no messages on the wrist gadget and no head-locked text, in the headset too.
[[nodiscard]] inline bool recordingClean()
{
    return vr_recording_clean.value != 0.f || vr_recording_clean_map.value != 0.f || obs::hides(obs::Hide::Messages);
}

// The highest reloading mode of any gun: the global vr_reload_mode and the Per-Weapon Reload Overrides
// (vr_reload_mode_<gun>, -1 follows the global). 3 (Immersive) when any gun is loaded by hand.
[[nodiscard]] inline int reloadModeBest()
{
    int best = static_cast<int>(vr_reload_mode.value);
    for (const cvar_t* gun :
         {&vr_reload_mode_shot,
          &vr_reload_mode_sshot,
          &vr_reload_mode_nail,
          &vr_reload_mode_snail,
          &vr_reload_mode_gl,
          &vr_reload_mode_prox,
          &vr_reload_mode_rl,
          &vr_reload_mode_light,
          &vr_reload_mode_widow,
          &vr_reload_mode_adplasma})
    {
        best = static_cast<int>(gun->value) > best ? static_cast<int>(gun->value) : best;
    }
    return best;
}

} // namespace qvr
