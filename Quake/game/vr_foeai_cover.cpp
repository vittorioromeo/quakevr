// vr_foeai_cover.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): behind cover. An armed humanoid with a gun looks for
// something near it that hides it from you, goes there, comes out of it to fire and goes back to reload.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_foeai_cover.h"
#include "game_fields.h"
#include "game_ent.h"

namespace qc
{
using game::Ent;

bool VR_FA_CoverStep (Ent, float)
{
	return false;
}

void VR_FA_CoverFrame (Ent g)
{
	qc::VR_FA_End (g);
}

bool VR_FA_CoverReload (Ent)
{
	return false;
}

float VR_FA_CoverAttack (Ent, float)
{
	return -1.0f;
}

} // namespace qc
