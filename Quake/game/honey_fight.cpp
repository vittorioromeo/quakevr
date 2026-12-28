// honey_fight.cpp -- the game code of QuakeC's honey_fight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/honey_fight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int OgreMarksmanCheckAttack = 8318;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// honey_fight.qc:10
float OgreMarksmanCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::OgreMarksmanCheckAttack);
	if (G->enemy_range == qk::RANGE_MELEE)
	{
		if (qc::CanDamage (self, self->enemy, self) != 0.0f)
		{
			self.set (&qfields::attack_state, qk::AS_MELEE);
			return 1.0f;
		}
	}
	if (G->time < self->attack_finished)
	{
		return 0.0f;
	}
	if (!QI (G->enemy_vis))
	{
		return 0.0f;
	}
	int targ = self->enemy.ofs ();
	glm::vec3 spot1 = self->origin + self->view_ofs;
	glm::vec3 spot2 = E (targ)->origin + E (targ)->view_ofs;
	bi::traceline (spot1, spot2, 0.0f, self);
	if (G->trace_inopen && G->trace_inwater)
	{
		// sight line crossed contents
		return 0.0f;
	}
	// (QVR: or seen leaning from cover: vr_leanaim.qc)
	if (G->trace_ent.ofs () != targ && !qc::VR_Lean_Clear (self, Ent (targ)))
	{
		// don't have a clear shot
		return 0.0f;
	}
	if (G->time < self->attack_finished)
	{
		return 0.0f;
	}
	self.set (&qfields::attack_state, qk::AS_MISSILE);
	qc::SUB_AttackFinished (self, 2.0f + (2.0f * qbi::random ()));
	return 1.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
