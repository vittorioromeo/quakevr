#pragma once

// vr_aliasprep.hpp -- aliaspool (vr_alias_jobs): parts of the alias models' set-up run ahead on the job pool.
//
// R_DrawAliasModels (r_alias.c) sets each model of its list up and batches it in turn on the main thread. With
// vr_alias_jobs on, it first runs ahead, on the job pool, the parts of each model's set-up that depend on that model
// alone (its light direction: modellight; its light grid reading: ambient's grid; aliaspool2: its frame and move lerps
// and its matrix, R_AliasTransform's part that reads and writes only the entity: on a copy of it), each into the
// model's own slot from a copy of its cached state; the main thread then sets the models up in order as before, and
// where one of those parts is called for the model being set up now, from the same state and the same place, it takes
// the slot's result instead of working it out (the "take"). A model the list never reaches that far (culled,
// see-through, taken from the frame cache) leaves its slot untaken: nothing it did ahead is kept. So every cache ends
// as without it, and the instance rows and their batches are the same (vr_alias_rows_hash; vr_alias_jobs 2 works each
// taken part out again and compares). The plan for the rest of the set-up (transforms, cull, the instance data's hooks,
// the smooth rows): archive/ROUND26.md, "aliaspool".

#include "q_defs.h"
#include "render.h"

namespace qvr::aliasprep
{

enum class Part
{
    LightDir,  // modellight::direction
    Grid,      // the light grid's reading (vr_ambient.cpp gridLight)
    Transform, // aliaspool2: the frame lerp, the move lerp and the entity's matrix (r_alias.c R_AliasTransformAhead)
    Count
};

// e's slot when e is the model R_DrawAliasModels is setting up now and its list was run ahead; else -1 (main thread)
[[nodiscard]] int slotOf(const entity_t* e);
// vr_alias_jobs 2: a part taken is worked out again on the main thread and compared (that result kept)
[[nodiscard]] bool checking();
void               checked(Part part, bool same);
void               taken(Part part);

void init();

} // namespace qvr::aliasprep

// (r_alias.c's calls, VR_AliasPrepBegin/Select/End and VR_AliasRowsHash: vr_api_render.h)
