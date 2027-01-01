// vr_foeai_charge.cpp -- foe tactics (docs/vr-port/FOE_TACTICS.md): an ogre's charge. A short wind-up, then straight at
// you, its weapon up; what it meets is struck, and thrown back and aside.
#include "game_rt.h"
#include "game_consts.h"
#include "game_bi.h"
#include "decls/vr_foeai.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_foeai_charge.h"
#include "game_fields.h"
#include "game_ent.h"

namespace qc
{
using game::Ent;

bool VR_FA_ChargeStep (Ent, float)
{
	return false;
}

void VR_FA_ChargeFrame (Ent g)
{
	qc::VR_FA_End (g);
}

} // namespace qc
