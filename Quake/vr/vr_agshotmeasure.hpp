// vr_agshotmeasure.hpp -- a measurement (agshotmeasure, 2026-12-04; archive/ROUND26.md): the armed humanoids' shots against
// their guns' drawn lines (vr_agrunt_shot_drawn, QC VR_AG_DrawnMuzzle). Recorded between vr_agshot_start and
// vr_agshot_stop, each shot as fired and as the other setting would fire it; vr_agshot_dump <file> writes a row a shot,
// vr_agshot_report prints the totals. Reads the game, never changes it.
#pragma once

#include "q_defs.h"
#include "progs.h"

#include <glm/vec3.hpp>

namespace qvr::agshotmeasure
{

// A shot as VR_AG_SetHand made it (the game's numbers: what the engine can't know).
struct Shot
{
    edict_t*  shooter{nullptr};
    edict_t*  prop{nullptr};
    glm::vec3 m0{0.f};          // the server's muzzle (weaponmuzzle, the AI's)
    glm::vec3 dirAI{0.f};       // as aimed (its error and kick in it), before any drawn turn or convergence
    glm::vec3 m{0.f};           // as fired: its muzzle
    glm::vec3 dir{0.f};         // ... its line
    glm::vec3 at{0.f};          // the AI's aim point (converged only)
    glm::vec3 straight{0.f};    // the AI's line with no error (vr_ag_shot_straight)
    bool      converged{false}; // the line made from the muzzle to `at` (VR_AG_SetHand's vr_ag_shot_on branch)
    bool      ragdoll{false};   // a ragdoll's shot (VR_AG_RagFire: never turned)
    bool      turned{false};    // the drawn turn applied (vr_ag_dm_turn > 0)
    bool      fallen{false};    // knocked down (vr_ag_fall_down)
};

[[nodiscard]] bool on();
void               note(const Shot& s);
void               registerCommands();

} // namespace qvr::agshotmeasure
