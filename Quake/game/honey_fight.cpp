// honey_fight.cpp -- the game code of QuakeC's honey_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int attack_state = 473;
} // namespace fld
namespace qb
{
constexpr int traceline = 15;
} // namespace qb
} // namespace

namespace qc
{

// honey_fight.qc:10
float OgreMarksmanCheckAttack ()
{
	QCPP_ENTERF(8318, 2);
	float t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == G->cVR_OffHand)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self) != 0.0f;
		if (QI(t0))
		{
			// self.attack_state = AS_MELEE;
			QSETF(G->self, fld::attack_state, 395169, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return QRET(G->TRUE_);
		}
		// if(time < self.attack_finished)
	}
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// targ = self.enemy;
	targ = E(G->self)->enemy;
	// spot1 = self.origin + self.view_ofs;
	spot1 = E(G->self)->origin + E(G->self)->view_ofs;
	// spot2 = targ.origin + targ.view_ofs;
	spot2 = E(targ)->origin + E(targ)->view_ofs;
	// traceline (spot1, spot2, FALSE, self);
	QBUILTIN(qb::traceline, spot1, spot2, G->cVR_OffHand, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return QRET(0.0f);
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return QRET(0.0f);
	}
	// if(time < self.attack_finished)
	if (G->time < E(G->self)->attack_finished)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// self.attack_state = AS_MISSILE;
	QSETF(G->self, fld::attack_state, 395206, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::SUB_AttackFinished(2.0f + t0);
	// return TRUE;
	return QRET(G->TRUE_);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void OgreMarksmanCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::OgreMarksmanCheckAttack ();
}
} // namespace qct
