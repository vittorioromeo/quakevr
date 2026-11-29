// vr_ropes.cpp -- the game code of QuakeC's vr_ropes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int rope_style = 449;
constexpr int rope_pinned = 450;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int takedamage = 59;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// vr_ropes.qc:6
void VR_Rope_Setup (float chain)
{
	QCPP_ENTERF(3569, 2);
	// if(chain)
	if (chain != 0.0f)
	{
		// self.rope_style = 1;
		QSETF(G->self, fld::rope_style, 242827, 1.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.rope_pinned = 1;
		QSETF(G->self, fld::rope_pinned, 242833, 1.0f);
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 242835, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 242837, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 242839, 0.0f);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 242841, G->TRUE_);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED vr_rope (0.55 0.4 0.2) (-4 -4 -4) (4 4 4) PINNED
Quake VR: a climbable rope, hanging from its origin (put it just under a ceiling or a beam). A physical rope: it swings,
falls and lies on the floor where it is longer than the drop, and is pushed by hands, players, monsters, props, explosions
and shots. "rope_length": its length in units (256); "rope_thickness": units across (1.5); "rope_segments": its pieces
(one every 16 units); "rope_mass": kg, the whole rope (5); "rope_stiffness": 0.05-1, how little it stretches (1);
"rope_damping": per second, how fast its swing dies down (0.5); "rope_style": 1 drawn as a chain; "target": its bottom
pinned at that entity's origin (an info_notnull); PINNED: its bottom pinned where it first hangs. (ropes7) "rope_end": its
bottom pinned at that point instead of a target; with either, "rope_slack": its length over the straight line between its
ends (0.1: 10% longer; unset with no rope_length: taut). Strung level or slanted past vr_rope_monkey_angle from upright,
it is traversed hanging under it, hand over hand (a monkey traverse).
*/
// vr_ropes.qc:38
void vr_rope ()
{
	QCPP_ENTERF(3570, 2);
	// VR_Rope_Setup(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(242848, 1, qct::VR_Rope_Setup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED vr_chain (0.4 0.4 0.45) (-4 -4 -4) (4 4 4) PINNED
Quake VR: a climbable chain, hanging from its origin: a vr_rope drawn as a chain of iron links (heavier by default: 20 kg),
with the same keys and the same behaviour.
*/
// vr_ropes.qc:47
void vr_chain ()
{
	QCPP_ENTERF(3571, 2);
	// VR_Rope_Setup(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(242851, 1, qct::VR_Rope_Setup);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED vr_pole (0.5 0.35 0.2) (-4 -4 -4) (4 4 4)
Quake VR (ropes7): a climbing pole, standing from its origin (its top) down to the floor, or its "rope_length" down, or
to its "target" (an info_notnull) or "rope_end" point (a slanted or level pole: past vr_rope_monkey_angle from upright
it is traversed hanging under it). It never moves (but with a mover), climbed as a rope is: hand over hand, the legs
round it. "rope_thickness": units across (3); "rope_style": 1 metal (else wood: its look, sounds and haptics).
*/
// vr_ropes.qc:58
void vr_pole ()
{
	QCPP_ENTERF(3572, 2);
	// VR_Rope_Setup(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(242854, 1, qct::VR_Rope_Setup);
	// };
	QCPP_LEAVE(); return;
}

// vr_ropes.qc:68
void vr_pole_solid ()
{
	QCPP_ENTERF(3573, 11);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 242856, G->VR_ATT_DAGGER_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 242858, 0.0f);
	// self.takedamage = DAMAGE_YES; // (not DAMAGE_AIM: nothing aims at it)
	QSETF(G->self, fld::takedamage, 242860, G->TRUE_);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 242862, 0.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Rope_Setup ()
{
	float *const qg = qcvm->globals;
	qc::VR_Rope_Setup (F(OFS_PARM0));
	QCPP_DONEG();
}
void vr_rope ()
{
	float *const qg = qcvm->globals;
	qc::vr_rope ();
	QCPP_DONEG();
}
void vr_chain ()
{
	float *const qg = qcvm->globals;
	qc::vr_chain ();
	QCPP_DONEG();
}
void vr_pole ()
{
	float *const qg = qcvm->globals;
	qc::vr_pole ();
	QCPP_DONEG();
}
void vr_pole_solid ()
{
	float *const qg = qcvm->globals;
	qc::vr_pole_solid ();
	QCPP_DONEG();
}
} // namespace qct
