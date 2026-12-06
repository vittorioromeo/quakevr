#pragma once

// vr_modelkeep.hpp -- a campaign switch keeps the alias models whose files are the same in its game folders (vr_api.h's
// VR_ModelSources*, VR_ModelsKeep*).

namespace qvr::modelkeep
{

void init();      // VR_Init: vr_model_keep_info, vr_model_slot_test
void testFrame(); // vr_model_slot_test's steps (questcrash)

} // namespace qvr::modelkeep
