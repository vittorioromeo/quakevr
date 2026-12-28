// vr_mg_lights.cpp -- the game code of QuakeC's vr_mg_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg.h"
#include "decls/vr.h"
#include "gview/vr_mg_lights.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int LightStyles = 10495;
constexpr int LightStylesHalf = 10521;
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dynamiclight = 1747;
constexpr int MG_LightFractionToStyle = 1749;
constexpr int MG_LightFractionToStyleHalf = 1750;
constexpr int MG_target_lightramp_setlight = 1751;
constexpr int MG_target_lightramp_tick = 1752;
constexpr int MG_target_lightramp_use = 1753;
constexpr int MG_target_lightramp_init = 1754;
constexpr int target_lightramp = 1755;
constexpr int VR_MG_FlameModel = 1756;
constexpr int light_flame_gas = 1757;
constexpr int SUB_Null = 879;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm nl_nl_target_lightramp_with_no {55435}; // "\n\ntarget_lightramp with no target.\n\n"
constexpr game::StrImm nl_nl_target_lightramp_with_no_2 {55436}; // "\n\ntarget_lightramp with no targetname.\n\n"
constexpr game::StrImm nl_nl_target_lightramp_with_unmatched {55437}; // "\n\ntarget_lightramp with unmatched target.\n\n"
constexpr game::StrImm owned_mg1_progs_flame3_mdl {55439}; // "owned/mg1/progs/flame3.mdl"
constexpr game::StrImm owned_mg3_progs_flame3_mdl {55440}; // "owned/mg3/progs/flame3.mdl"
constexpr game::StrImm progs_flame3_mdl {55438}; // "progs/flame3.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


/*QUAKED dynamiclight (1 .8 .4) (-8 -8 -8) (8 8 8)
KEX rendering marker: authored shadow metadata, no gameplay callback.
*/
// vr_mg_lights.qc:31
void dynamiclight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dynamiclight);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	float t0 = G->coop != 0.0f;
	if (QI (t0))
	{
		t0 = (float)((int)self->spawnflags & (int)qk::DYNAMICLIGHT_NOT_IN_COOP);
	}
	if (G->coop && t0)
	{
		bi::remove (self);
	}
}

// vr_mg_lights.qc:92
Str MG_LightFractionToStyle (float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_LightFractionToStyle);
	if (frac <= 0.0f)
	{
		QCPP_RETURNG (g::LightStyles);
		return Str (I (OFS_RETURN));
	}
	if (frac >= 1.0f)
	{
		QCPP_RETURNG (g::LightStyles + 25);
		return Str (I (OFS_RETURN));
	}
	frac = frac * 26.0f;
	frac = qbi::floor (frac);
	return Str (game::at (G->LightStyles, frac));
}

// vr_mg_lights.qc:100
Str MG_LightFractionToStyleHalf (float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_LightFractionToStyleHalf);
	if (frac <= 0.0f)
	{
		QCPP_RETURNG (g::LightStylesHalf);
		return Str (I (OFS_RETURN));
	}
	if (frac >= 1.0f)
	{
		QCPP_RETURNG (g::LightStylesHalf + 12);
		return Str (I (OFS_RETURN));
	}
	frac = frac * 13.0f;
	frac = qbi::floor (frac);
	return Str (game::at (G->LightStylesHalf, frac));
}

// vr_mg_lights.qc:118
void MG_target_lightramp_setlight (Ent self, float style, float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_setlight);
	if ((float)((int)self->spawnflags & (int)qk::LIGHTRAMP_FULLRANGE) != 0.0f)
	{
		bi::lightstyle (style, Str (QI (qc::MG_LightFractionToStyle (frac).bits ())));
		return;
	}
	bi::lightstyle (style, Str (QI (qc::MG_LightFractionToStyleHalf (frac).bits ())));
}

// vr_mg_lights.qc:125
void MG_target_lightramp_tick (Ent self, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_tick);
	float diff = dt * self->delay;
	float t0 = self->state;
	switch (qcpp_case (t0))
	{
		case 3:
			self.set (&qfields::cnt, self->cnt - diff);
			break;
		case 1:
			self.set (&qfields::cnt, self->cnt + diff);
			break;
	}
	qc::MG_target_lightramp_setlight (self, E (self->owner)->style, self->cnt);
	if (self->cnt >= 1.0f)
	{
		self.set (&qfields::cnt, 1.0f);
		self.set (&qfields::state, 2.0f);
		qc::MG_RemoveFrameTickEntity (self);
	}
	if (self->cnt <= 0.0f)
	{
		self.set (&qfields::cnt, 0.0f);
		self.set (&qfields::state, 0.0f);
		qc::MG_RemoveFrameTickEntity (self);
	}
}

// vr_mg_lights.qc:153
void MG_target_lightramp_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_use);
	float t0 = self->state;
	switch (qcpp_case (t0))
	{
		case 3:
			self.set (&qfields::state, 1.0f);
			return;
		case 0:
			self.set (&qfields::state, 1.0f);
			qc::MG_RegisterFrameTickEntity (self);
			return;
		case 2:
			self.set (&qfields::state, 3.0f);
			qc::MG_RegisterFrameTickEntity (self);
			return;
		case 1:
			self.set (&qfields::state, 3.0f);
			return;
	}
}

// vr_mg_lights.qc:175
void MG_target_lightramp_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_init);
	self.set (&qfields::think, game::Fn (fnum::SUB_Null));
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_no);
	}
	if (QCPP_SNOT (self->targetname))
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_no_2);
	}
	self.set (&qfields::owner, bi::find (G->world, fld::targetname, self->target));
	if (!self->owner)
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_unmatched);
	}
	if ((float)((int)E (self->owner)->spawnflags & (int)qk::START_OFF) != 0.0f)
	{
		self.set (&qfields::state, 0.0f);
		self.set (&qfields::cnt, 0.0f);
	}
	else
	{
		self.set (&qfields::state, 2.0f);
		self.set (&qfields::cnt, 1.0f);
	}
	self.set (&qfields::use, game::Fn (fnum::MG_target_lightramp_use));
	self.set (&qfields::MG_tick, game::Fn (fnum::MG_target_lightramp_tick));
}

// vr_mg_lights.qc:198
void target_lightramp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_lightramp);
	if (!QI (qc::MG_WorldGuard (self)))
	{
		return;
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 1.0f);
	}
	self.set (&qfields::delay, 1.0f / self->delay);
	self.set (&qfields::think, game::Fn (fnum::MG_target_lightramp_init));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg_lights.qc:214
Str VR_MG_FlameModel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG_FlameModel);
	if (bi::fileexists (qstr::progs_flame3_mdl) != 0.0f)
	{
		return qstr::progs_flame3_mdl;
	}
	if (bi::fileexists (qstr::owned_mg1_progs_flame3_mdl) != 0.0f)
	{
		return qstr::owned_mg1_progs_flame3_mdl;
	}
	if (bi::fileexists (qstr::owned_mg3_progs_flame3_mdl) != 0.0f)
	{
		return qstr::owned_mg3_progs_flame3_mdl;
	}
	return qstr::empty;
}

/*QUAKED light_flame_gas (0 1 0) (-10 -10 -40) (10 10 40) START_OFF
Gas flare (spawns two entites)
*/
// vr_mg_lights.qc:222
void light_flame_gas (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_flame_gas);
	int m = qc::VR_MG_FlameModel ().id ();
	if (QCPP_SEQ (m, qstr::empty))
	{
		bi::remove (self);
		return;
	}
	bi::precache_model (Str (m));
	bi::setmodel (self, Str (m));
	self.set (&qfields::alpha, 0.600000024f);
	int s = bi::spawn ().ofs ();
	bi::setorigin (Ent (s), self->origin);
	bi::setmodel (Ent (s), Str (m));
	Ent (s).set (&qfields::alpha, 0.400000006f);
	Ent (s).set (&qfields::frame, 1.0f);
	Ent (s).set (&qfields::angles, self->angles);
	qc::VR_FireSpot (self, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
