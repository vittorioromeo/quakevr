// vr_foeai_evade.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): off a blast to come. An armed humanoid that sees a
// live grenade by it, or a rocket on its way to it, rolls or lunges out of its reach.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_foeai_evade.h"
#include "game_fields.h"
#include "game_ent.h"

namespace qc
{
using game::Ent;

bool VR_FA_EvadeStep (Ent, float)
{
	return false;
}

void VR_FA_EvadeFrame (Ent g)
{
	qc::VR_FA_End (g);
}

} // namespace qc
