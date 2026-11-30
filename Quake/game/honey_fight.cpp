// honey_fight.cpp -- the game code of QuakeC's honey_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/honey_fight.h"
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
constexpr int traceline = 15;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int OgreMarksmanCheckAttack = 8318;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// honey_fight.qc:10
float OgreMarksmanCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreMarksmanCheckAttack, 2);
	const Ent self = game::self ();
	float t0;
	int targ;
	glm::vec3 spot1, spot2;
	// if(enemy_range == RANGE_MELEE)
	if (G->enemy_range == G->cVR_OffHand)
	{
		// if(CanDamage(self.enemy, self))
		t0 = qc::CanDamage(QI(self->enemy.bits ()), G->self.ofs ()) != 0.0f;
		if (QI(t0))
		{
			// self.attack_state = AS_MELEE;
			self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// return TRUE;
			return G->TRUE_;
		}
		// if(time < self.attack_finished)
	}
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!enemy_vis)
	if (!QI(G->enemy_vis))
	{
		// return FALSE;
		return 0.0f;
	}
	// targ = self.enemy;
	targ = self->enemy.ofs ();
	// spot1 = self.origin + self.view_ofs;
	spot1 = self->origin + self->view_ofs;
	// spot2 = targ.origin + targ.view_ofs;
	spot2 = E(targ)->origin + E(targ)->view_ofs;
	// traceline (spot1, spot2, FALSE, self);
	QBUILTIN(qb::traceline, spot1, spot2, G->cVR_OffHand, G->self);
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// return FALSE;            // sight line crossed contents
		return 0.0f;
	}
	// if(trace_ent != targ && !VR_Lean_Clear(targ)) // (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear(targ))
	{
		// return FALSE;    // don't have a clear shot
		return 0.0f;
	}
	// if(time < self.attack_finished)
	if (G->time < self->attack_finished)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.attack_state = AS_MISSILE;
	self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// SUB_AttackFinished (2 + 2*random());
	t0 = 2.0f * qbi::random();
	qc::SUB_AttackFinished(2.0f + t0);
	// return TRUE;
	return G->TRUE_;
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
