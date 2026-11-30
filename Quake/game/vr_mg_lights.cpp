// vr_mg_lights.cpp -- the game code of QuakeC's vr_mg_lights.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int LightStyles = 10495;
constexpr int LightStylesHalf = 10521;
} // namespace g
namespace fld
{
constexpr int cnt = 519;
constexpr int state = 529;
constexpr int think = 44;
constexpr int targetname = 91;
constexpr int owner = 95;
constexpr int use = 43;
constexpr int MG_tick = 1962;
constexpr int delay = 512;
constexpr int nextthink = 46;
constexpr int alpha = 662;
constexpr int frame = 30;
constexpr int angles = 19;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int remove = 14;
constexpr int lightstyle = 31;
constexpr int objerror = 10;
constexpr int find = 17;
constexpr int fileexists = 301;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg_lights.qc:19
void ArrayGet_LightStyles (float __indexg)
{
	QCPP_ENTERF(24834, 2);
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
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 26.0f));
	QCPP_RETURNG(g::LightStyles + 25); return;
}

// vr_mg_lights.qc:21
void ArrayGet_LightStylesHalf (float __indexg)
{
	QCPP_ENTERF(24835, 2);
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
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 13.0f));
	QCPP_RETURNG(g::LightStylesHalf + 12); return;
}


/*QUAKED dynamiclight (1 .8 .4) (-8 -8 -8) (8 8 8)
KEX rendering marker: authored shadow metadata, no gameplay callback.
*/
// vr_mg_lights.qc:31
void dynamiclight ()
{
	QCPP_ENTERF(1747, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(coop && self.spawnflags & DYNAMICLIGHT_NOT_IN_COOP)
	t0 = G->coop != 0.0f;
	if (QI(t0))
	{
		t0 = (float)((int)E(G->self)->spawnflags & (int)G->TRUE_);
	}
	if (G->coop && t0)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:41
void MG_InitLightStyles ()
{
	QCPP_ENTERF(1748, 3);
	// lightstyle(0, "m");
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(149328, 2, 31); // lightstyle
	// lightstyle(1, "mmnmmommommnonmmonqnmmo");
	F(OFS_PARM0) = 1.0f;
	I(OFS_PARM1) = QSTR(55422, "mmnmmommommnonmmonqnmmo");
	QCPP_BUILTIN(149331, 2, 31); // lightstyle
	// lightstyle(2, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba");
	F(OFS_PARM0) = 2.0f;
	I(OFS_PARM1) = QSTR(55423, "abcdefghijklmnopqrstuvwxyzyxwvutsrqponmlkjihgfedcba");
	QCPP_BUILTIN(149334, 2, 31); // lightstyle
	// lightstyle(3, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg");
	F(OFS_PARM0) = 3.0f;
	I(OFS_PARM1) = QSTR(55424, "mmmmmaaaaammmmmaaaaaabcdefgabcdefg");
	QCPP_BUILTIN(149337, 2, 31); // lightstyle
	// lightstyle(4, "ma");
	F(OFS_PARM0) = 4.0f;
	I(OFS_PARM1) = QSTR(55425, "ma");
	QCPP_BUILTIN(149340, 2, 31); // lightstyle
	// lightstyle(5,"jklmnopqrstuvwxyzyxwvutsrqponmlkj");
	F(OFS_PARM0) = 5.0f;
	I(OFS_PARM1) = QSTR(55426, "jklmnopqrstuvwxyzyxwvutsrqponmlkj");
	QCPP_BUILTIN(149343, 2, 31); // lightstyle
	// lightstyle(6, "nmonqnmomnmomomno");
	F(OFS_PARM0) = 6.0f;
	I(OFS_PARM1) = QSTR(55427, "nmonqnmomnmomomno");
	QCPP_BUILTIN(149346, 2, 31); // lightstyle
	// lightstyle(7, "mmmaaaabcdefgmmmmaaaammmaamm");
	F(OFS_PARM0) = 7.0f;
	I(OFS_PARM1) = QSTR(55428, "mmmaaaabcdefgmmmmaaaammmaamm");
	QCPP_BUILTIN(149349, 2, 31); // lightstyle
	// lightstyle(8, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa");
	F(OFS_PARM0) = 8.0f;
	I(OFS_PARM1) = QSTR(55429, "mmmaaammmaaammmabcdefaaaammmmabcdefmmmaaaa");
	QCPP_BUILTIN(149352, 2, 31); // lightstyle
	// lightstyle(9, "aaaaaaaazzzzzzzz");
	F(OFS_PARM0) = 9.0f;
	I(OFS_PARM1) = QSTR(55430, "aaaaaaaazzzzzzzz");
	QCPP_BUILTIN(149355, 2, 31); // lightstyle
	// lightstyle(10, "mmamammmmammamamaaamammma");
	F(OFS_PARM0) = 10.0f;
	I(OFS_PARM1) = QSTR(55431, "mmamammmmammamamaaamammma");
	QCPP_BUILTIN(149358, 2, 31); // lightstyle
	// lightstyle(11, "abcdefghijklmnopqrrqponmlkjihgfedcba");
	F(OFS_PARM0) = 11.0f;
	I(OFS_PARM1) = QSTR(55432, "abcdefghijklmnopqrrqponmlkjihgfedcba");
	QCPP_BUILTIN(149361, 2, 31); // lightstyle
	// lightstyle(63, "a");
	F(OFS_PARM0) = 63.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(149364, 2, 31); // lightstyle
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:92
int MG_LightFractionToStyle (float frac)
{
	QCPP_ENTERF(1749, 2);
	// if(frac <= 0) return LightStyles[0];
	if (frac <= 0.0f)
	{
		QCPP_RETURNG(g::LightStyles); return I(OFS_RETURN);
	}
	// if(frac >= 1) return LightStyles[LightStyles_MAX];
	if (frac >= 1.0f)
	{
		QCPP_RETURNG(g::LightStyles + 25); return I(OFS_RETURN);
	}
	// frac*= LightStyles.length;
	frac = frac * 26.0f;
	// frac = floor(frac);
	frac = qbi::floor(frac);
	// return LightStyles[frac];
	return QRET((qc::ArrayGet_LightStyles(frac), I(OFS_RETURN)));
}

// vr_mg_lights.qc:100
int MG_LightFractionToStyleHalf (float frac)
{
	QCPP_ENTERF(1750, 2);
	// if(frac <= 0) return LightStylesHalf[0];
	if (frac <= 0.0f)
	{
		QCPP_RETURNG(g::LightStylesHalf); return I(OFS_RETURN);
	}
	// if(frac >= 1) return LightStylesHalf[LightStylesHalf_MAX];
	if (frac >= 1.0f)
	{
		QCPP_RETURNG(g::LightStylesHalf + 12); return I(OFS_RETURN);
	}
	// frac*= LightStylesHalf.length;
	frac = frac * 13.0f;
	// frac = floor(frac);
	frac = qbi::floor(frac);
	// return LightStylesHalf[frac];
	return QRET((qc::ArrayGet_LightStylesHalf(frac), I(OFS_RETURN)));
}

// vr_mg_lights.qc:118
void MG_target_lightramp_setlight (float style, float frac)
{
	QCPP_ENTERF(1751, 4);
	// if(self.spawnflags & LIGHTRAMP_FULLRANGE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// lightstyle(style, MG_LightFractionToStyle(frac));
		I(OFS_RETURN) = qc::MG_LightFractionToStyle(frac);
		QBUILTIN(qb::lightstyle, style, F(OFS_RETURN));
		// }
		QCPP_LEAVE(); return;
	}
	// lightstyle(style, MG_LightFractionToStyleHalf(frac));
	I(OFS_RETURN) = qc::MG_LightFractionToStyleHalf(frac);
	QBUILTIN(qb::lightstyle, style, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:125
void MG_target_lightramp_tick (float dt)
{
	QCPP_ENTERF(1752, 4);
	float diff, t0;
	// float diff = dt * self.delay;
	diff = dt * E(G->self)->delay;
	// switch(self.state)
	t0 = E(G->self)->state;
	goto s149422;
	// self.cnt-= diff;
s149412:
	QCPP_LOOP(5);
	QSETF(G->self, fld::cnt, 149414, E(G->self)->cnt - diff);
	// break;
	goto s149426;
	// self.cnt+= diff;
s149417:
	QCPP_LOOP(5);
	QSETF(G->self, fld::cnt, 149419, E(G->self)->cnt + diff);
	// break;
	goto s149426;
	// switch(self.state)
s149422:
	if (t0 == 3.0f) goto s149412;
	if (t0 == 1.0f) goto s149417;
	// MG_target_lightramp_setlight(self.owner.style, self.cnt);
s149426:
	qc::MG_target_lightramp_setlight(E(E(G->self)->owner)->style, E(G->self)->cnt);
	// if(self.cnt >= 1)
	if (E(G->self)->cnt >= 1.0f)
	{
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 149433, 1.0f);
		// self.state = LightRampStateOn;
		QSETF(G->self, fld::state, 149435, 2.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self);
	}
	// if(self.cnt <= 0)
	if (E(G->self)->cnt <= 0.0f)
	{
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 149442, 0.0f);
		// self.state = LightRampStateOff;
		QSETF(G->self, fld::state, 149444, 0.0f);
		// MG_RemoveFrameTickEntity(self);
		qc::MG_RemoveFrameTickEntity(G->self);
	}
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:153
void MG_target_lightramp_use ()
{
	QCPP_ENTERF(1753, 2);
	float t0;
	// switch(self.state)
	t0 = E(G->self)->state;
	goto s149467;
	// self.state = LightRampStateFadeUp;
s149451:
	QCPP_LOOP(3);
	QSETF(G->self, fld::state, 149451, 1.0f);
	// return;
	QCPP_LEAVE(); return;
	// self.state = LightRampStateFadeUp;
s149454:
	QCPP_LOOP(4);
	QSETF(G->self, fld::state, 149454, 1.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// return;
	QCPP_LEAVE(); return;
	// self.state = LightRampStateFadeDown;
s149459:
	QCPP_LOOP(4);
	QSETF(G->self, fld::state, 149459, 3.0f);
	// MG_RegisterFrameTickEntity(self);
	qc::MG_RegisterFrameTickEntity(G->self);
	// return;
	QCPP_LEAVE(); return;
	// self.state = LightRampStateFadeDown;
s149464:
	QCPP_LOOP(3);
	QSETF(G->self, fld::state, 149464, 3.0f);
	// return;
	QCPP_LEAVE(); return;
	// switch(self.state)
s149467:
	if (t0 == 3.0f) goto s149451;
	if (!(t0 != 0.0f)) goto s149454;
	if (t0 == 2.0f) goto s149459;
	if (t0 == 1.0f) goto s149464;
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:175
void MG_target_lightramp_init ()
{
	QCPP_ENTERF(1754, 5);
	// self.think = SUB_Null;
	QSETI(G->self, fld::think, 149476, G->SUB_Null);
	// if(!self.target) objerror("\n\ntarget_lightramp with no target.\n\n");
	if (QCPP_SNOT(E(G->self)->target))
	{
		QBUILTIN(qb::objerror, QSTR(55435, "\n\ntarget_lightramp with no target.\n\n"));
	}
	// if(!self.targetname) objerror("\n\ntarget_lightramp with no targetname.\n\n");
	if (QCPP_SNOT(E(G->self)->targetname))
	{
		QBUILTIN(qb::objerror, QSTR(55436, "\n\ntarget_lightramp with no targetname.\n\n"));
	}
	// self.owner = find(world, targetname, self.target);
	QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	QSETI(G->self, fld::owner, 149492, I(OFS_RETURN));
	// if(!self.owner) objerror("\n\ntarget_lightramp with unmatched target.\n\n");
	if (!E(G->self)->owner)
	{
		QBUILTIN(qb::objerror, QSTR(55437, "\n\ntarget_lightramp with unmatched target.\n\n"));
	}
	// if(self.owner.spawnflags & START_OFF)
	if ((float)((int)E(E(G->self)->owner)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.state = LightRampStateOff;
		QSETF(G->self, fld::state, 149503, 0.0f);
		// self.cnt = 0;
		QSETF(G->self, fld::cnt, 149505, 0.0f);
		// else
		// self.state = LightRampStateOn;
	}
	else
	{
		QSETF(G->self, fld::state, 149508, 2.0f);
		// self.cnt = 1;
		QSETF(G->self, fld::cnt, 149510, 1.0f);
		// self.use = MG_target_lightramp_use;
	}
	QSETI(G->self, fld::use, 149512, G->MG_target_lightramp_use);
	// self.MG_tick = MG_target_lightramp_tick;
	QSETI(G->self, fld::MG_tick, 149514, G->MG_target_lightramp_tick);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:198
void target_lightramp ()
{
	QCPP_ENTERF(1755, 1);
	float t0;
	// if(!MG_WorldGuard()) return;
	t0 = qc::MG_WorldGuard();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!self.delay) self.delay = 1;
	if (!QI(E(G->self)->delay))
	{
		QSETF(G->self, fld::delay, 149523, 1.0f);
	}
	// self.delay = 1 / self.delay;
	QSETF(G->self, fld::delay, 149527, 1.0f / E(G->self)->delay);
	// self.think = MG_target_lightramp_init;
	QSETI(G->self, fld::think, 149529, G->MG_target_lightramp_init);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 149532, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// vr_mg_lights.qc:214
int VR_MG_FlameModel ()
{
	QCPP_ENTERF(1756, 2);
	bool t0;
	// if(fileexists("progs/flame3.mdl")) { return "progs/flame3.mdl"; }
	t0 = QBUILTINF(qb::fileexists, QSTR(55438, "progs/flame3.mdl")) != 0.0f;
	if (t0)
	{
		return QRET(QSTR(55438, "progs/flame3.mdl"));
	}
	// if(fileexists("owned/mg1/progs/flame3.mdl")) { return "owned/mg1/progs/flame3.mdl"; }
	t0 = QBUILTINF(qb::fileexists, QSTR(55439, "owned/mg1/progs/flame3.mdl")) != 0.0f;
	if (t0)
	{
		return QRET(QSTR(55439, "owned/mg1/progs/flame3.mdl"));
	}
	// if(fileexists("owned/mg3/progs/flame3.mdl")) { return "owned/mg3/progs/flame3.mdl"; }
	t0 = QBUILTINF(qb::fileexists, QSTR(55440, "owned/mg3/progs/flame3.mdl")) != 0.0f;
	if (t0)
	{
		return QRET(QSTR(55440, "owned/mg3/progs/flame3.mdl"));
	}
	// return "";
	return QRET(QSTR(53425, ""));
}

/*QUAKED light_flame_gas (0 1 0) (-10 -10 -40) (10 10 40) START_OFF
Gas flare (spawns two entites)
*/
// vr_mg_lights.qc:222
void light_flame_gas ()
{
	QCPP_ENTERF(1757, 1);
	int m, s;
	// string m = VR_MG_FlameModel();
	m = qc::VR_MG_FlameModel();
	// if(m == "") { remove(self); return; }
	if (QCPP_SEQ(m, QSTR(53425, "")))
	{
		QBUILTIN(qb::remove, G->self);
		QCPP_LEAVE(); return;
	}
	// precache_model (m);
	QBUILTIN(qb::precache_model, m);
	// setmodel (self, m);
	QBUILTIN(qb::setmodel, G->self, m);
	// self.alpha = 0.6;
	QSETF(G->self, fld::alpha, 149563, 0.600000024f);
	// entity s = spawn();
	s = QBUILTINI(qb::spawn);
	// setorigin(s, self.origin);
	QBUILTIN(qb::setorigin, s, E(G->self)->origin);
	// setmodel (s, m);
	QBUILTIN(qb::setmodel, s, m);
	// s.alpha = 0.4;
	QSETF(s, fld::alpha, 149573, 0.400000006f);
	// s.frame = 1;
	QSETF(s, fld::frame, 149575, 1.0f);
	// s.angles = self.angles;
	QSETV3(s, fld::angles, 149578, E(G->self)->angles);
	// VR_FireSpot(0);
	qc::VR_FireSpot(0.0f);
	// };
	QCPP_LEAVE(); return;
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
	qc::dynamiclight ();
	QCPP_DONEG();
}
void MG_InitLightStyles ()
{
	float *const qg = qcvm->globals;
	qc::MG_InitLightStyles ();
	QCPP_DONEG();
}
void MG_LightFractionToStyle ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_LightFractionToStyle (F(OFS_PARM0));
}
void MG_LightFractionToStyleHalf ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG_LightFractionToStyleHalf (F(OFS_PARM0));
}
void MG_target_lightramp_setlight ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_setlight (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MG_target_lightramp_tick ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_tick (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG_target_lightramp_use ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_use ();
	QCPP_DONEG();
}
void MG_target_lightramp_init ()
{
	float *const qg = qcvm->globals;
	qc::MG_target_lightramp_init ();
	QCPP_DONEG();
}
void target_lightramp ()
{
	float *const qg = qcvm->globals;
	qc::target_lightramp ();
	QCPP_DONEG();
}
void VR_MG_FlameModel ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::VR_MG_FlameModel ();
}
void light_flame_gas ()
{
	float *const qg = qcvm->globals;
	qc::light_flame_gas ();
	QCPP_DONEG();
}
} // namespace qct
