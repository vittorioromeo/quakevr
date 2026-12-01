// vr_mg_lights.cpp -- the game code of QuakeC's vr_mg_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace qb
{
} // namespace qb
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
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm nl_nl_target_lightramp_with_no {55435}; // "\n\ntarget_lightramp with no target.\n\n"
constexpr game::StrImm nl_nl_target_lightramp_with_no_2 {55436}; // "\n\ntarget_lightramp with no targetname.\n\n"
constexpr game::StrImm nl_nl_target_lightramp_with_unmatched {55437}; // "\n\ntarget_lightramp with unmatched target.\n\n"
constexpr game::StrImm owned_mg1_progs_flame3_mdl {55439}; // "owned/mg1/progs/flame3.mdl"
constexpr game::StrImm owned_mg3_progs_flame3_mdl {55440}; // "owned/mg3/progs/flame3.mdl"
constexpr game::StrImm progs_flame3_mdl {55438}; // "progs/flame3.mdl"
} // namespace qstr
using game::FnFrame;
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_mg_lights.qc:19
void ArrayGet_LightStyles (float __indexg)
{
	QCPP_ENTERF(24834);
	// const string LightStyles[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z"};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 14.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::LightStyles); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::LightStyles + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::LightStyles + 2); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::LightStyles + 3); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::LightStyles + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::LightStyles + 5); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::LightStyles + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::LightStyles + 7); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::LightStyles + 8); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::LightStyles + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::LightStyles + 10); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::LightStyles + 11); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::LightStyles + 12); return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::LightStyles + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::LightStyles + 14); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::LightStyles + 15); return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::LightStyles + 16); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::LightStyles + 17); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::LightStyles + 18); return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::LightStyles + 19); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::LightStyles + 20); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::LightStyles + 21); return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::LightStyles + 22); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::LightStyles + 23); return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG(g::LightStyles + 24); return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG(g::LightStyles + 25); return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 26.0f));
	QCPP_RETURNG(g::LightStyles + 25); return;
}

// vr_mg_lights.qc:21
void ArrayGet_LightStylesHalf (float __indexg)
{
	QCPP_ENTERF(24835);
	// const string LightStylesHalf[] = {"a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m"};
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 7.0f)
		{
			if (__indexg < 4.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG(g::LightStylesHalf); return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG(g::LightStylesHalf + 1); return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG(g::LightStylesHalf + 2); return;
				}
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 3); return;
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 4); return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 5); return;
			}
		}
		if (__indexg < 10.0f)
		{
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 6); return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 7); return;
			}
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG(g::LightStylesHalf + 8); return;
			}
		}
		if (__indexg < 10.0f)
		{
			QCPP_RETURNG(g::LightStylesHalf + 9); return;
		}
		if (__indexg < 11.0f)
		{
			QCPP_RETURNG(g::LightStylesHalf + 10); return;
		}
		if (__indexg < 12.0f)
		{
			QCPP_RETURNG(g::LightStylesHalf + 11); return;
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG(g::LightStylesHalf + 12); return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 13.0f));
	QCPP_RETURNG(g::LightStylesHalf + 12); return;
}


/*QUAKED dynamiclight (1 .8 .4) (-8 -8 -8) (8 8 8)
KEX rendering marker: authored shadow metadata, no gameplay callback.
*/
// vr_mg_lights.qc:31
void dynamiclight (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dynamiclight);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard(self);
	if (!QI(t0))
	{
		return;
	}
	// if(coop && self.spawnflags & DYNAMICLIGHT_NOT_IN_COOP)
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = (float)((int)self->spawnflags & (int)G->TRUE_);
	}
	if (G->coop && t0)
	{
		// remove(self);
		bi::remove (self);
	}
	// }
}

// vr_mg_lights.qc:92
Str MG_LightFractionToStyle (float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_LightFractionToStyle);
	// if(frac <= 0) return LightStyles[0];
	if (frac <= 0.0f)
	{
		QCPP_RETURNG(g::LightStyles); return Str (I(OFS_RETURN));
	}
	// if(frac >= 1) return LightStyles[LightStyles_MAX];
	if (frac >= 1.0f)
	{
		QCPP_RETURNG(g::LightStyles + 25); return Str (I(OFS_RETURN));
	}
	// frac*= LightStyles.length;
	frac = frac * 26.0f;
	// frac = floor(frac);
	frac = qbi::floor(frac);
	// return LightStyles[frac];
	return Str ((qc::ArrayGet_LightStyles(frac), I(OFS_RETURN)));
}

// vr_mg_lights.qc:100
Str MG_LightFractionToStyleHalf (float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_LightFractionToStyleHalf);
	// if(frac <= 0) return LightStylesHalf[0];
	if (frac <= 0.0f)
	{
		QCPP_RETURNG(g::LightStylesHalf); return Str (I(OFS_RETURN));
	}
	// if(frac >= 1) return LightStylesHalf[LightStylesHalf_MAX];
	if (frac >= 1.0f)
	{
		QCPP_RETURNG(g::LightStylesHalf + 12); return Str (I(OFS_RETURN));
	}
	// frac*= LightStylesHalf.length;
	frac = frac * 13.0f;
	// frac = floor(frac);
	frac = qbi::floor(frac);
	// return LightStylesHalf[frac];
	return Str ((qc::ArrayGet_LightStylesHalf(frac), I(OFS_RETURN)));
}

// vr_mg_lights.qc:118
void MG_target_lightramp_setlight (Ent self, float style, float frac)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_setlight);
	// if(self.spawnflags & LIGHTRAMP_FULLRANGE)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// lightstyle(style, MG_LightFractionToStyle(frac));
		bi::lightstyle (style, Str (QI (qc::MG_LightFractionToStyle(frac).bits ())));
		// }
		return;
	}
	// lightstyle(style, MG_LightFractionToStyleHalf(frac));
	bi::lightstyle (style, Str (QI (qc::MG_LightFractionToStyleHalf(frac).bits ())));
	// }
}

// vr_mg_lights.qc:125
void MG_target_lightramp_tick (Ent self, float dt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_tick);
	float diff, t0;
	// float diff = dt * self.delay;
	diff = dt * self->delay;
	// switch(self.state)
	t0 = self->state;
	goto s149422;
	// self.cnt-= diff;
s149412:
	frame.loop ();
	self.set (&qfields::cnt, self->cnt - diff);
	// break;
	goto s149426;
	// self.cnt+= diff;
s149417:
	frame.loop ();
	self.set (&qfields::cnt, self->cnt + diff);
	// break;
	goto s149426;
	// switch(self.state)
s149422:
	if (t0 == 3.0f) goto s149412;
	if (t0 == 1.0f) goto s149417;
	// MG_target_lightramp_setlight(self.owner.style, self.cnt);
s149426:
	qc::MG_target_lightramp_setlight(self, E(self->owner)->style, self->cnt);
	// if(self.cnt >= 1)
	if (self->cnt >= 1.0f)
	{
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// self.state = LightRampStateOn;
		self.set (&qfields::state, 2.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(self);
	}
	// if(self.cnt <= 0)
	if (self->cnt <= 0.0f)
	{
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// self.state = LightRampStateOff;
		self.set (&qfields::state, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(self);
	}
	// }
}

// vr_mg_lights.qc:153
void MG_target_lightramp_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_use);
	float t0;
	// switch(self.state)
	t0 = self->state;
	goto s149467;
	// self.state = LightRampStateFadeUp;
s149451:
	frame.loop ();
	self.set (&qfields::state, 1.0f);
	// return;
	return;
	// self.state = LightRampStateFadeUp;
s149454:
	frame.loop ();
	self.set (&qfields::state, 1.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(self);
	// return;
	return;
	// self.state = LightRampStateFadeDown;
s149459:
	frame.loop ();
	self.set (&qfields::state, 3.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(self);
	// return;
	return;
	// self.state = LightRampStateFadeDown;
s149464:
	frame.loop ();
	self.set (&qfields::state, 3.0f);
	// return;
	return;
	// switch(self.state)
s149467:
	if (t0 == 3.0f) goto s149451;
	if (!(t0 != 0.0f)) goto s149454;
	if (t0 == 2.0f) goto s149459;
	if (t0 == 1.0f) goto s149464;
	// }
}

// vr_mg_lights.qc:175
void MG_target_lightramp_init (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG_target_lightramp_init);
	// self.think = SUB_Null;
	self.set (&qfields::think, G->SUB_Null);
	// if(!self.target) objerror("\n\ntarget_lightramp with no target.\n\n");
	if (QCPP_SNOT(self->target))
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_no);
	}
	// if(!self.targetname) objerror("\n\ntarget_lightramp with no targetname.\n\n");
	if (QCPP_SNOT(self->targetname))
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_no_2);
	}
	// self.owner = find(world, targetname, self.target);
	self.set (&qfields::owner, bi::find (G->world, fld::targetname, self->target));
	// if(!self.owner) objerror("\n\ntarget_lightramp with unmatched target.\n\n");
	if (!self->owner)
	{
		bi::objerror (qstr::nl_nl_target_lightramp_with_unmatched);
	}
	// if(self.owner.spawnflags & START_OFF)
	if ((float)((int)E(self->owner)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = LightRampStateOff;
		self.set (&qfields::state, 0.0f);
		// self.cnt = 0;
		self.set (&qfields::cnt, 0.0f);
		// else
		// self.state = LightRampStateOn;
	}
	else
	{
		self.set (&qfields::state, 2.0f);
		// self.cnt = 1;
		self.set (&qfields::cnt, 1.0f);
		// self.use = MG_target_lightramp_use;
	}
	self.set (&qfields::use, G->MG_target_lightramp_use);
	// self.MG_tick = MG_target_lightramp_tick;
	self.set (&qfields::MG_tick, G->MG_target_lightramp_tick);
	// }
}

// vr_mg_lights.qc:198
void target_lightramp (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::target_lightramp);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard(self);
	if (!QI(t0))
	{
		return;
	}
	// if(!self.delay) self.delay = 1;
	if (!QI(self->delay))
	{
		self.set (&qfields::delay, 1.0f);
	}
	// self.delay = 1 / self.delay;
	self.set (&qfields::delay, 1.0f / self->delay);
	// self.think = MG_target_lightramp_init;
	self.set (&qfields::think, G->MG_target_lightramp_init);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// vr_mg_lights.qc:214
Str VR_MG_FlameModel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_MG_FlameModel);
	bool t0;
	// if(fileexists("progs/flame3.mdl")) { return "progs/flame3.mdl"; }
	t0 = bi::fileexists (qstr::progs_flame3_mdl) != 0.0f;
	if (t0)
	{
		return qstr::progs_flame3_mdl;
	}
	// if(fileexists("owned/mg1/progs/flame3.mdl")) { return "owned/mg1/progs/flame3.mdl"; }
	t0 = bi::fileexists (qstr::owned_mg1_progs_flame3_mdl) != 0.0f;
	if (t0)
	{
		return qstr::owned_mg1_progs_flame3_mdl;
	}
	// if(fileexists("owned/mg3/progs/flame3.mdl")) { return "owned/mg3/progs/flame3.mdl"; }
	t0 = bi::fileexists (qstr::owned_mg3_progs_flame3_mdl) != 0.0f;
	if (t0)
	{
		return qstr::owned_mg3_progs_flame3_mdl;
	}
	// return "";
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
	int m, s;
	// string m = VR_MG_FlameModel();
	m = qc::VR_MG_FlameModel().id ();
	// if(m == "") { remove(self); return; }
	if (QCPP_SEQ(m, qstr::empty))
	{
		bi::remove (self);
		return;
	}
	// precache_model (m);
	bi::precache_model (Str (m));
	// setmodel (self, m);
	bi::setmodel (self, Str (m));
	// self.alpha = 0.6;
	self.set (&qfields::alpha, 0.600000024f);
	// entity s = spawn();
	s = bi::spawn ().ofs ();
	// setorigin(s, self.origin);
	bi::setorigin (Ent (s), self->origin);
	// setmodel (s, m);
	bi::setmodel (Ent (s), Str (m));
	// s.alpha = 0.4;
	Ent (s).set (&qfields::alpha, 0.400000006f);
	// s.frame = 1;
	Ent (s).set (&qfields::frame, 1.0f);
	// s.angles = self.angles;
	Ent (s).set (&qfields::angles, self->angles);
	// VR_FireSpot(0);
	qc::VR_FireSpot(self, 0.0f);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_LightStyles ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_LightStyles (F(OFS_PARM0));
}
void ArrayGet_LightStylesHalf ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_LightStylesHalf (F(OFS_PARM0));
}
void dynamiclight ()
{
	float *const qg = qcvm->globals;
	qc::dynamiclight (game::self ());
	QCPP_DONEG();
}
void MG_LightFractionToStyle ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_LightFractionToStyle (F(OFS_PARM0)).id ();
}
void MG_LightFractionToStyleHalf ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_LightFractionToStyleHalf (F(OFS_PARM0)).id ();
}
void MG_target_lightramp_setlight ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_setlight (game::self (), F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MG_target_lightramp_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_tick (game::self (), F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_target_lightramp_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_use (game::self ());
	QCPP_DONEG();
}
void MG_target_lightramp_init ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_init (game::self ());
	QCPP_DONEG();
}
void target_lightramp ()
{
	float *const qg = qcvm->globals;
	qc::target_lightramp (game::self ());
	QCPP_DONEG();
}
void VR_MG_FlameModel ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_MG_FlameModel ().id ();
}
void light_flame_gas ()
{
	float *const qg = qcvm->globals;
	qc::light_flame_gas (game::self ());
	QCPP_DONEG();
}
} // namespace qct
