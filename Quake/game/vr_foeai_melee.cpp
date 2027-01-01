// vr_foeai_melee.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): with a blade. An armed humanoid comes at you from side
// to side, lunges the last stretch with its blow in the lunge, runs past you with a slash, or leaps.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_foeai_melee.h"
#include "game_fields.h"
#include "game_ent.h"

namespace qc
{
using game::Ent;

bool VR_FA_MeleeStep (Ent, float)
{
	return false;
}

void VR_FA_MeleeFrame (Ent g)
{
	qc::VR_FA_End (g);
}

float VR_FA_MeleeAttack (Ent, float)
{
	return -1.0f;
}

} // namespace qc
