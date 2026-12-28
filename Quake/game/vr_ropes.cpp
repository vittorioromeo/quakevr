// vr_ropes.cpp -- the game code of QuakeC's vr_ropes.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "gview/vr_ropes.h"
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
constexpr int VR_Rope_Setup = 3569;
constexpr int vr_rope = 3570;
constexpr int vr_chain = 3571;
constexpr int vr_pole = 3572;
constexpr int vr_pole_solid = 3573;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ropes.qc:6
void VR_Rope_Setup (Ent self, float chain)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Rope_Setup);
	// if(chain)
	if (chain != 0.0f)
	{
		// self.rope_style = 1;
		self.set (&qfields::rope_style, 1.0f);
	}
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.rope_pinned = 1;
		self.set (&qfields::rope_pinned, 1.0f);
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	// (sysprefs2, A Loco 9) The climbing capability (a rope; vr_pole's spawn makes it a pole), unless the caller's.
	if (self->vr_climbable == 0.0f)
	{
		self.set (&qfields::vr_climbable, 1.0f);
	}
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// };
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
void vr_rope (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_rope);
	// VR_Rope_Setup(0);
	qc::VR_Rope_Setup (self, 0.0f);
	// };
}

/*QUAKED vr_chain (0.4 0.4 0.45) (-4 -4 -4) (4 4 4) PINNED
Quake VR: a climbable chain, hanging from its origin: a vr_rope drawn as a chain of iron links (heavier by default: 20 kg),
with the same keys and the same behaviour.
*/
// vr_ropes.qc:47
void vr_chain (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_chain);
	// VR_Rope_Setup(1);
	qc::VR_Rope_Setup (self, 1.0f);
	// };
}

/*QUAKED vr_pole (0.5 0.35 0.2) (-4 -4 -4) (4 4 4)
Quake VR (ropes7): a climbing pole, standing from its origin (its top) down to the floor, or its "rope_length" down, or
to its "target" (an info_notnull) or "rope_end" point (a slanted or level pole: past vr_rope_monkey_angle from upright
it is traversed hanging under it). It never moves (but with a mover), climbed as a rope is: hand over hand, the legs
round it. "rope_thickness": units across (3); "rope_style": 1 metal (else wood: its look, sounds and haptics).
*/
// vr_ropes.qc:58
void vr_pole (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_pole);
	// (sysprefs2, A Loco 9) a pole's capability (3 kept: a mod's rope's pole, drawn by its model)
	if (self->vr_climbable != 3.0f)
	{
		self.set (&qfields::vr_climbable, 2.0f);
	}
	// VR_Rope_Setup(0);
	qc::VR_Rope_Setup (self, 0.0f);
	// };
}

// vr_ropes.qc:68
void vr_pole_solid (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::vr_pole_solid);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, qk::SOLID_BBOX);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.takedamage = DAMAGE_YES; // (not DAMAGE_AIM: nothing aims at it)
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// setorigin(self, self.origin);
	bi::setorigin (self, self->origin);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_Rope_Setup ()
{
	float* const qg = qcvm->globals;
	qc::VR_Rope_Setup (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void vr_rope ()
{
	float* const qg = qcvm->globals;
	qc::vr_rope (game::self ());
	QCPP_DONEG ();
}
void vr_chain ()
{
	float* const qg = qcvm->globals;
	qc::vr_chain (game::self ());
	QCPP_DONEG ();
}
void vr_pole ()
{
	float* const qg = qcvm->globals;
	qc::vr_pole (game::self ());
	QCPP_DONEG ();
}
void vr_pole_solid ()
{
	float* const qg = qcvm->globals;
	qc::vr_pole_solid (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
