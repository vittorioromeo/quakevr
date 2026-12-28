// vr_armedgrunt_defs.cpp -- the game code of QuakeC's vr_armedgrunt_defs.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_armedgrunt_defs.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AG_Still = 604;
constexpr int VR_AG_Freed = 605;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
} // namespace qstr
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_armedgrunt_defs.qc:270
float VR_AG_Still (game::Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Still);
	float t0, t1;
	// float(entity g) VR_AG_Still = { return cvar_hget(cvarh_vr_agrunt_freeze) && g.health > 0 && !g.vr_agk_live; };
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_freeze);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (g_)->health > 0.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (g_)->vr_agk_live;
	}
	return t0 && t1;
}

// vr_armedgrunt_defs.qc:320
float VR_AG_Freed (game::Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AG_Freed);
	float t1 = F (77998); // (read before written on a path: the VM's slot)
	float t0;
	// return e != world && !e.modelindex && e.nextthink == -1 && e.solid == SOLID_NOT && e.takedamage == DAMAGE_NO;
	t0 = e != G->world;
	if (QI (t0))
	{
		t1 = !E (e)->modelindex;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->nextthink == -1.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->solid == qk::SOLID_NOT;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->takedamage == qk::DAMAGE_NO;
	}
	return t0 && t1;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AG_Still ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Still (game::Ent (I (OFS_PARM0)));
}
void VR_AG_Freed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AG_Freed (game::Ent (I (OFS_PARM0)));
}
} // namespace qct
