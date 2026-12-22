#pragma once

// Model retention counters (vr_modelcache.cpp) and local diagnostics (vr_modelkeep.cpp).

namespace qvr::modelkeep
{

void printInfo(); // shared model retention counters
void init();      // VR_ClientInit: vr_model_keep_info, vr_model_slot_test
void testFrame(); // vr_model_slot_test's steps (questcrash)

} // namespace qvr::modelkeep
