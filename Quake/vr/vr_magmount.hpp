// Shared model-space facts and cache validation. Each caller owns its cache lifetime.
#pragma once
#include "cvar_type.h"
#include "vr_modelmetadata.hpp"
#include <glm/vec3.hpp>

namespace qvr
{
// The magazines drawn in the magazine guns (immersive reloading's phase 2; QC vr_reload.qc): each gun's attached
// magazine model (make_mags.py: vr_mag_on_<gun>.mdl, made in the gun's model space; its Scale and offsets the gun's:
// vr_weapons.cpp makeModelTransform), drawn with the gun's place, turn and mirroring while the server's mode is
// Immersive and the gun has its magazine in (not QVR_WPNFLAG_NOMAG). `anchor`: a point of the gun's body by the
// magazine (vr_anchor.hpp) whose move from frame 0 (the firing animation's kick) moves it too. `well`: its
// receiver (make_mags.py vr_magwell_on_<gun>.mdl: a collar round the magazine's top, flush with the gun at `seat`),
// drawn in Immersive whether a magazine is in or not, moved and turned about its seat by vr_reload_well_<gun>_* (visual
// only). `centre`: the magazine's middle, where the gun's two-handed grip is in Immersive (the author: gripping the
// magazine is the two-handed aim; it comes out only pulled off hard, snapped, or the hands far apart: QC vr_reload.qc).
struct MagMount
{
    modelmeta::Id gun;
    const char*   model;
    const char*   anchor;
    const char*   well;
    glm::vec3     seat;
    glm::vec3     centre;
    cvar_t*       wellOffset[6]; // x, y, z (model units), pitch, yaw, roll (degrees)
    int kind; // its magazine (magHolds): 0 the nailgun's, 1 the super nailgun's, 2 the thunderbolt's cell, 3 the nail pistol's
};

extern const MagMount         magMounts[9];
[[nodiscard]] const MagMount* magMountFor(const qmodel_s* gun);

// Mod_ForName(name, false) for models with permanent name strings, asked for every frame: the model found for the
// same name (string) last time, while it is still that one and loaded (Mod_LoadModel's own check), without
// Mod_FindName's walk through every model known. A model that isn't there is remembered too, until the next map (or
// game) is loaded: not looked for on disk every frame.
struct ViewModelEntry
{
    const char* name;
    qmodel_s*   model;
    int         generation;
};
[[nodiscard]] qmodel_s* loadedModel(ViewModelEntry& e, const char* name, int generation);
} // namespace qvr
