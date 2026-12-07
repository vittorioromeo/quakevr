#pragma once

// vr_restocktest.hpp -- vr_restock_test [seconds, 60] (vr_restocktest.cpp; archive/ROUND26.md "tutfix3"): a map's supplies
// (QC func_vr_restock: vrtutorial's blades table, its ammo, rocks and crates) stay bounded while nobody takes them.
// Verdict "restock_test: N passed, M failed".

namespace qvr::restocktest
{

void init();  // the command: vr_restock_test
void frame(); // vr_main's client frame: a running test's step (nothing otherwise)

} // namespace qvr::restocktest
