// decls/vr_foeai_climb.h -- foe tactics: fiends climbing walls (vr_foeai_climb.cpp; docs/vr-port/FOE_TACTICS.md). Its own
// header: the function table (game_funcs.h) takes its thinks, and vr_foeai.h has names a test of vr.h has too.
#pragma once
#include "../game_types_fwd.h"

namespace qc
{
bool VR_FA_ClimbStep (game::Ent self, float dist); // a step of its run (VR_NAV_Step): true, it has made it
void VR_FC_Hang (game::Ent self); // its think on the wall
void VR_FC_Rig (game::Ent self); // ... its rig's
bool VR_FA_ClimbDownStep (game::Ent self, float dist); // ... its leap down at you (vr_foeai_climb_down.cpp)
void VR_FC_DownRig (game::Ent self); // ... that one's rig's think
void VR_FC_DownTouch (); // ... its touch in the air
void VR_FC_TestFrame (); // (vr_foeai_climb_test.cpp)
bool VR_FC_DownTestFrame (bool begins); // (vr_foeai_climb_down_test.cpp) false: over
} // namespace qc
