// vr_closeup.hpp -- the up-close GPU scene's tools (questspikes4): monsters placed along the view's forward
// (vr_debug_closeup) and how much of each eye they cover (vr_debug_coverage). Debug > Profiling and Memory.

#pragma once

namespace qvr::closeup
{

// After an eye's scene (r_refdef still that eye's): a coverage asked for (vr_debug_coverage) measured for it, printed
// once both eyes have one.
void afterEye(int eye);

void registerDiagCommands();

} // namespace qvr::closeup
