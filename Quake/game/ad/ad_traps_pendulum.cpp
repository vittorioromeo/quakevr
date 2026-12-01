// ad_traps_pendulum.cpp -- the game code of QuakeC's ad/ad_traps_pendulum.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_traps_pendulum.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_pend_short = 27878;
constexpr int ad_pend_Y = 27800;
constexpr int ad_pend_X = 27722;
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_pendulum_setuparray = 11382;
constexpr int ad_trap_pendsize = 11383;
constexpr int ad_pend_idle1 = 11384;
constexpr int ad_pend_idle21 = 11385;
constexpr int ad_pend_swing1 = 11386;
constexpr int ad_pend_swing2 = 11387;
constexpr int ad_pend_swing3 = 11388;
constexpr int ad_pend_swing4 = 11389;
constexpr int ad_pend_swing5 = 11390;
constexpr int ad_pend_swing6 = 11391;
constexpr int ad_pend_swing7 = 11392;
constexpr int ad_pend_swing8 = 11393;
constexpr int ad_pend_swing9 = 11394;
constexpr int ad_pend_swing10 = 11395;
constexpr int ad_pend_swing11 = 11396;
constexpr int ad_pend_swing12 = 11397;
constexpr int ad_pend_swing13 = 11398;
constexpr int ad_pend_swing21 = 11399;
constexpr int ad_pend_swing22 = 11400;
constexpr int ad_pend_swing23 = 11401;
constexpr int ad_pend_swing24 = 11402;
constexpr int ad_pend_swing25 = 11403;
constexpr int ad_pend_swing26 = 11404;
constexpr int ad_pend_swing27 = 11405;
constexpr int ad_pend_swing28 = 11406;
constexpr int ad_pend_swing29 = 11407;
constexpr int ad_pend_swing30 = 11408;
constexpr int ad_pend_swing31 = 11409;
constexpr int ad_pend_swing32 = 11410;
constexpr int ad_pend_swing33 = 11411;
constexpr int ad_trap_pendulum_touch = 11412;
constexpr int ad_trap_pendulum_fire = 11413;
constexpr int ad_trap_pendulum_use = 11414;
constexpr int ad_trap_pendulum_on = 11415;
constexpr int ad_trap_pendulum_off = 11416;
constexpr int ad_trap_pendulum_disable = 11417;
constexpr int ad_trap_pendlong = 11418;
constexpr int ad_trap_pendlongx = 11419;
constexpr int ad_trap_pendshort = 11420;
constexpr int ad_trap_pendshortx = 11421;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_cannot_be_triggered {68654}; // ".......... missing targetname, cannot be triggered!\n"
constexpr game::StrImm progs_trap_pendlong_mdl {68648}; // "progs/trap_pendlong.mdl"
constexpr game::StrImm progs_trap_pendshort_mdl {68647}; // "progs/trap_pendshort.mdl"
constexpr game::StrImm traps_pend_hit_wav {68653}; // "traps/pend_hit.wav"
constexpr game::StrImm traps_pend_swing_wav {68652}; // "traps/pend_swing.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_short (float __indexg)
{
	QCPP_ENTERF (24988);
	// vector ad_pend_X[26], ad_pend_Y[26], ad_pend_short[26];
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
						QCPP_RETURNG (g::ad_pend_short);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::ad_pend_short + 3);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ad_pend_short + 6);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 9);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 12);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 15);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 18);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 21);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 24);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 30);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 33);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 36);
				return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 39);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 42);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ad_pend_short + 45);
					return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 48);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 51);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 54);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 57);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 60);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::ad_pend_short + 63);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::ad_pend_short + 66);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::ad_pend_short + 69);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::ad_pend_short + 72);
			return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG (g::ad_pend_short + 75);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 26.0f));
	QCPP_RETURNG (g::ad_pend_short + 75);
	return;
}

// ad/ad_traps_pendulum.qc:20
void ArraySet_ad_pend_short (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24989);
	// vector ad_pend_X[26], ad_pend_Y[26], ad_pend_short[26];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 26.0f))
		{
			if (indexs___ < 14.0f)
			{
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->ad_pend_short[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_pend_short[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_pend_short[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_pend_short[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_pend_short[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_pend_short[5] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_pend_short[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_pend_short[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_pend_short[8] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_pend_short[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_pend_short[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_pend_short[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->ad_pend_short[12] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 20.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 14.0f)
					{
						G->ad_pend_short[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_pend_short[14] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_pend_short[15] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 17.0f)
				{
					G->ad_pend_short[16] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_pend_short[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ad_pend_short[18] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 20.0f)
				{
					G->ad_pend_short[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_pend_short[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->ad_pend_short[21] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				G->ad_pend_short[22] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_pend_short[23] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 25.0f)
			{
				G->ad_pend_short[24] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 26.0f)
			{
				G->ad_pend_short[25] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_Y (float __indexg)
{
	QCPP_ENTERF (24990);
	// vector ad_pend_X[26], ad_pend_Y[26], ad_pend_short[26];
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
						QCPP_RETURNG (g::ad_pend_Y);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::ad_pend_Y + 3);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ad_pend_Y + 6);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 9);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 12);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 15);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 18);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 21);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 24);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 30);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 33);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 36);
				return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 39);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 42);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ad_pend_Y + 45);
					return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 48);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 51);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 54);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 57);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 60);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::ad_pend_Y + 63);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::ad_pend_Y + 66);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::ad_pend_Y + 69);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::ad_pend_Y + 72);
			return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG (g::ad_pend_Y + 75);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 26.0f));
	QCPP_RETURNG (g::ad_pend_Y + 75);
	return;
}

// ad/ad_traps_pendulum.qc:20
void ArraySet_ad_pend_X (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF (24991);
	// vector ad_pend_X[26], ad_pend_Y[26], ad_pend_short[26];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 26.0f))
		{
			if (indexs___ < 14.0f)
			{
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->ad_pend_X[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_pend_X[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_pend_X[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_pend_X[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_pend_X[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_pend_X[5] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_pend_X[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_pend_X[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_pend_X[8] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_pend_X[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_pend_X[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_pend_X[11] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 13.0f)
				{
					G->ad_pend_X[12] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 20.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 14.0f)
					{
						G->ad_pend_X[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_pend_X[14] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_pend_X[15] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 17.0f)
				{
					G->ad_pend_X[16] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_pend_X[17] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 19.0f)
				{
					G->ad_pend_X[18] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 20.0f)
				{
					G->ad_pend_X[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_pend_X[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->ad_pend_X[21] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 23.0f)
			{
				G->ad_pend_X[22] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_pend_X[23] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 25.0f)
			{
				G->ad_pend_X[24] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 26.0f)
			{
				G->ad_pend_X[25] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_X (float __indexg)
{
	QCPP_ENTERF (24992);
	// vector ad_pend_X[26], ad_pend_Y[26], ad_pend_short[26];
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
						QCPP_RETURNG (g::ad_pend_X);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::ad_pend_X + 3);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ad_pend_X + 6);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 9);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 12);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 15);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 18);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 21);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 24);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 27);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 30);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 33);
				return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 36);
				return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 39);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 42);
					return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG (g::ad_pend_X + 45);
					return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 48);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 51);
				return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 54);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 57);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 60);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::ad_pend_X + 63);
				return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::ad_pend_X + 66);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::ad_pend_X + 69);
			return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG (g::ad_pend_X + 72);
			return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG (g::ad_pend_X + 75);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 26.0f));
	QCPP_RETURNG (g::ad_pend_X + 75);
	return;
}


// ad/ad_traps_pendulum.qc:29
void ad_pendulum_setuparray ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pendulum_setuparray);
	float ad_loopc, ad_loopd, ad_tempx;
	glm::vec3 ad_tbuffer;
	// ad_pend_Y[0] = '-8 -176 48';   ad_pend_Y[1] = '8 -120 128';
	G->ad_pend_Y[0] = glm::vec3 (-8.0f, -176.0f, 48.0f);
	G->ad_pend_Y[1] = glm::vec3 (8.0f, -120.0f, 128.0f);
	// ad_pend_Y[2] = '-8 -172 12';  ad_pend_Y[3] = '8 -112 88';
	G->ad_pend_Y[2] = glm::vec3 (-8.0f, -172.0f, 12.0f);
	G->ad_pend_Y[3] = glm::vec3 (8.0f, -112.0f, 88.0f);
	// ad_pend_Y[4] = '-8 -160 -22';  ad_pend_Y[5] = '8 -96 50';
	G->ad_pend_Y[4] = glm::vec3 (-8.0f, -160.0f, -22.0f);
	G->ad_pend_Y[5] = glm::vec3 (8.0f, -96.0f, 50.0f);
	// ad_pend_Y[6] = '-8 -138 -51';  ad_pend_Y[7] = '8 -70 17';
	G->ad_pend_Y[6] = glm::vec3 (-8.0f, -138.0f, -51.0f);
	G->ad_pend_Y[7] = glm::vec3 (8.0f, -70.0f, 17.0f);
	// ad_pend_Y[8] = '-8 -110 -72';  ad_pend_Y[9] = '8 -38 -8';
	G->ad_pend_Y[8] = glm::vec3 (-8.0f, -110.0f, -72.0f);
	G->ad_pend_Y[9] = glm::vec3 (8.0f, -38.0f, -8.0f);
	// ad_pend_Y[10] = '-8 -76 -83';  ad_pend_Y[11] = '8 0 -23';
	G->ad_pend_Y[10] = glm::vec3 (-8.0f, -76.0f, -83.0f);
	G->ad_pend_Y[11] = glm::vec3 (8.0f, 0.0f, -23.0f);
	// ad_pend_Y[12] = '-8 -40 -88';  ad_pend_Y[13] = '8 40 -32';
	G->ad_pend_Y[12] = glm::vec3 (-8.0f, -40.0f, -88.0f);
	G->ad_pend_Y[13] = glm::vec3 (8.0f, 40.0f, -32.0f);
	// ad_pend_Y[14] = '-8 0 -83';  ad_pend_Y[15] = '8 76 -23';
	G->ad_pend_Y[14] = glm::vec3 (-8.0f, 0.0f, -83.0f);
	G->ad_pend_Y[15] = glm::vec3 (8.0f, 76.0f, -23.0f);
	// ad_pend_Y[16] = '-8 38 -72';  ad_pend_Y[17] = '8 100 -8';
	G->ad_pend_Y[16] = glm::vec3 (-8.0f, 38.0f, -72.0f);
	G->ad_pend_Y[17] = glm::vec3 (8.0f, 100.0f, -8.0f);
	// ad_pend_Y[18] = '-8 70 -51';  ad_pend_Y[19] = '8 138 17';
	G->ad_pend_Y[18] = glm::vec3 (-8.0f, 70.0f, -51.0f);
	G->ad_pend_Y[19] = glm::vec3 (8.0f, 138.0f, 17.0f);
	// ad_pend_Y[20] = '-8 96 -22';  ad_pend_Y[21] = '8 160 50';
	G->ad_pend_Y[20] = glm::vec3 (-8.0f, 96.0f, -22.0f);
	G->ad_pend_Y[21] = glm::vec3 (8.0f, 160.0f, 50.0f);
	// ad_pend_Y[22] = '-8 112 12';  ad_pend_Y[23] = '8 172 88';
	G->ad_pend_Y[22] = glm::vec3 (-8.0f, 112.0f, 12.0f);
	G->ad_pend_Y[23] = glm::vec3 (8.0f, 172.0f, 88.0f);
	// ad_pend_Y[24] = '-8 120 48';  ad_pend_Y[25] = '8 176 128';
	G->ad_pend_Y[24] = glm::vec3 (-8.0f, 120.0f, 48.0f);
	G->ad_pend_Y[25] = glm::vec3 (8.0f, 176.0f, 128.0f);
	// ad_pend_short[0] = '0 64 -108'; ad_pend_short[1] = '0 56 -92';
	G->ad_pend_short[0] = glm::vec3 (0.0f, 64.0f, -108.0f);
	G->ad_pend_short[1] = glm::vec3 (0.0f, 56.0f, -92.0f);
	// ad_pend_short[2] = '0 56 -76';  ad_pend_short[3] = '0 48 -60';
	G->ad_pend_short[2] = glm::vec3 (0.0f, 56.0f, -76.0f);
	G->ad_pend_short[3] = glm::vec3 (0.0f, 48.0f, -60.0f);
	// ad_pend_short[4] = '0 36 -52';  ad_pend_short[5] = '0 16 -44';
	G->ad_pend_short[4] = glm::vec3 (0.0f, 36.0f, -52.0f);
	G->ad_pend_short[5] = glm::vec3 (0.0f, 16.0f, -44.0f);
	// ad_pend_short[6] = '0 0 -44';  ad_pend_short[7] = '0 -16 -44';
	G->ad_pend_short[6] = glm::vec3 (0.0f, 0.0f, -44.0f);
	G->ad_pend_short[7] = glm::vec3 (0.0f, -16.0f, -44.0f);
	// ad_pend_short[8] = '0 -32 -52'; ad_pend_short[9] = '0 -48 -60';
	G->ad_pend_short[8] = glm::vec3 (0.0f, -32.0f, -52.0f);
	G->ad_pend_short[9] = glm::vec3 (0.0f, -48.0f, -60.0f);
	// ad_pend_short[10] = '0 -56 -76'; ad_pend_short[11] = '0 -56 -92';
	G->ad_pend_short[10] = glm::vec3 (0.0f, -56.0f, -76.0f);
	G->ad_pend_short[11] = glm::vec3 (0.0f, -56.0f, -92.0f);
	// ad_pend_short[12] = '0 -64 -108';
	G->ad_pend_short[12] = glm::vec3 (0.0f, -64.0f, -108.0f);
	// ad_loopc = ad_loopd = 0;
	ad_loopd = 0.0f;
	ad_loopc = 0.0f;
	// while (ad_loopc < ad_PEND_ANIMGROUP) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopc < G->IID_HORN_OF_CONJURING_))
			break;
		// ad_tbuffer = ad_pend_short[ad_loopc];  // Read vector offset
		ad_tbuffer = (qc::ArrayGet_ad_pend_short ((ad_loopc * 3.0f) / 3.0f), QV (OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;     // Tempoary store
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;    // Swap around
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;     // Restore temp
		ad_tbuffer.y = ad_tempx;
		// ad_pend_short[ad_PEND_ANIMGROUP + ad_loopc] = ad_tbuffer;
		qc::ArraySet_ad_pend_short (((G->IID_HORN_OF_CONJURING_ + ad_loopc) * 3.0f) / 3.0f, ad_tbuffer);
		// ad_tbuffer = ad_pend_Y[ad_loopd];   // min bbox
		ad_tbuffer = (qc::ArrayGet_ad_pend_Y ((ad_loopd * 3.0f) / 3.0f), QV (OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;
		ad_tbuffer.y = ad_tempx;
		// ad_pend_X[ad_loopd] = ad_tbuffer;
		qc::ArraySet_ad_pend_X ((ad_loopd * 3.0f) / 3.0f, ad_tbuffer);
		// ad_tbuffer = ad_pend_Y[ad_loopd+1];   // max bbox
		ad_tbuffer = (qc::ArrayGet_ad_pend_Y (((ad_loopd + 1.0f) * 3.0f) / 3.0f), QV (OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;
		ad_tbuffer.y = ad_tempx;
		// ad_pend_X[ad_loopd+1] = ad_tbuffer;
		qc::ArraySet_ad_pend_X (((ad_loopd + 1.0f) * 3.0f) / 3.0f, ad_tbuffer);
		// ad_loopc = ad_loopc + 1;
		ad_loopc = ad_loopc + 1.0f;
		// ad_loopd = ad_loopd + 2;
		ad_loopd = ad_loopd + 2.0f;
	}
	// }
	// };
}

// ad/ad_traps_pendulum.qc:88
void ad_trap_pendsize (Ent self, float ad_frame_seq)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendsize);
	float t0;
	// self.cnt = ad_frame_seq * 2;
	self.set (&qfields::cnt, ad_frame_seq * 2.0f);
	// if (self.spawnflags & ad_PEND_SHORT) {
	if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.spawnflags & ad_PEND_XSWING) self.view_ofs = ad_pend_short[ad_PEND_ANIMGROUP+ad_frame_seq];
		if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			qc::ArrayGet_ad_pend_short (((G->IID_HORN_OF_CONJURING_ + ad_frame_seq) * 3.0f) / 3.0f);
			self.set (&qfields::view_ofs, QV (OFS_RETURN));
			// else self.view_ofs = ad_pend_short[ad_frame_seq];
		}
		else
		{
			qc::ArrayGet_ad_pend_short ((ad_frame_seq * 3.0f) / 3.0f);
			self.set (&qfields::view_ofs, QV (OFS_RETURN));
			// if (self.spawnflags & ad_PEND_XSWING) {
		}
	}
	if ((float)((int)self->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.pos1 = ad_pend_X[self.cnt] + self.view_ofs;
		qc::ArrayGet_ad_pend_X ((self->cnt * 3.0f) / 3.0f);
		self.set (&qfields::pos1, QV (OFS_RETURN) + self->view_ofs);
		// self.pos2 = ad_pend_X[self.cnt + 1] + self.view_ofs;
		qc::ArrayGet_ad_pend_X (((self->cnt + 1.0f) * 3.0f) / 3.0f);
		self.set (&qfields::pos2, QV (OFS_RETURN) + self->view_ofs);
		// else {
		// self.pos1 = ad_pend_Y[self.cnt] + self.view_ofs;
	}
	else
	{
		qc::ArrayGet_ad_pend_Y ((self->cnt * 3.0f) / 3.0f);
		self.set (&qfields::pos1, QV (OFS_RETURN) + self->view_ofs);
		// self.pos2 = ad_pend_Y[self.cnt + 1] + self.view_ofs;
		qc::ArrayGet_ad_pend_Y (((self->cnt + 1.0f) * 3.0f) / 3.0f);
		self.set (&qfields::pos2, QV (OFS_RETURN) + self->view_ofs);
		// setsize( self, self.pos1, self.pos2 );
	}
	bi::setsize (self, self->pos1, self->pos2);
	// if (self.think) {
	if (self->think)
	{
		// self.cnt = 0.05 + (fabs(ad_PEND_MIDFRAME - (ad_frame_seq + 1)) * 0.02);
		t0 = qbi::fabs (G->AID_PLASMA_ - (ad_frame_seq + 1.0f)) * 0.0199999996f;
		self.set (&qfields::cnt, 0.0500000007f + t0);
		// self.nextthink = time + self.cnt;
		self.set (&qfields::nextthink, G->time + self->cnt);
	}
	// };
}

// ad/ad_traps_pendulum.qc:122
void ad_pend_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_idle1);
	// void() ad_pend_idle1 =[ $pend_frame1, ad_pend_idle1 ] {};
	game::self ().state (0.0f, G->ad_pend_idle1);
}

// ad/ad_traps_pendulum.qc:123
void ad_pend_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_idle21);
	// void() ad_pend_idle21 =[ $pend_frame13, ad_pend_idle21 ] {};
	game::self ().state (12.0f, G->ad_pend_idle21);
}

// ad/ad_traps_pendulum.qc:128
void ad_pend_swing1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing1);
	float t0;
	int t1;
	// void() ad_pend_swing1 =[ $pend_frame1, ad_pend_swing2 ] {
	self.state (0.0f, G->ad_pend_swing2);
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.think = ad_pend_idle1;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::think, G->ad_pend_idle1);
		// };
		return;
	}
	// else if (self.state == ad_STATE_OFF) self.think = ad_pend_idle1;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::think, G->ad_pend_idle1);
		// };
		return;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if (self.spawnflags & ad_PEND_ONESWING && self.count > 2) {
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->count > 2.0f);
	}
	if (t0 && QF (t1))
	{
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.think = ad_pend_idle1;
		self.set (&qfields::think, G->ad_pend_idle1);
		// };
		return;
	}
	// ad_trap_pendsize(0); // Move bbox to frame 0
	qc::ad_trap_pendsize (self, 0.0f);
	// self.aflag = 1;  // Direction of pendulum blade (touch function)
	self.set (&qfields::aflag, 1.0f);
	// };
}

// ad/ad_traps_pendulum.qc:144
void ad_pend_swing2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing2);
	// void() ad_pend_swing2 =[ $pend_frame2, ad_pend_swing3 ] { ad_trap_pendsize(1);};
	self.state (1.0f, G->ad_pend_swing3);
	qc::ad_trap_pendsize (self, 1.0f);
}

// ad/ad_traps_pendulum.qc:145
void ad_pend_swing3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing3);
	// void() ad_pend_swing3 =[ $pend_frame3, ad_pend_swing4 ] { ad_trap_pendsize(2);};
	self.state (2.0f, G->ad_pend_swing4);
	qc::ad_trap_pendsize (self, 2.0f);
}

// ad/ad_traps_pendulum.qc:146
void ad_pend_swing4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing4);
	// void() ad_pend_swing4 =[ $pend_frame4, ad_pend_swing5 ] { ad_trap_pendsize(3);
	self.state (3.0f, G->ad_pend_swing5);
	qc::ad_trap_pendsize (self, 3.0f);
	// sound ( self, ad_CHAN_VOICE, self.noise1, 0.5, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->noise1.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 0.5f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (535699, 5, qct::sound);
}

// ad/ad_traps_pendulum.qc:148
void ad_pend_swing5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing5);
	// void() ad_pend_swing5 =[ $pend_frame5,  ad_pend_swing6 ] {ad_trap_pendsize(4);};
	self.state (4.0f, G->ad_pend_swing6);
	qc::ad_trap_pendsize (self, 4.0f);
}

// ad/ad_traps_pendulum.qc:149
void ad_pend_swing6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing6);
	// void() ad_pend_swing6 =[ $pend_frame6,  ad_pend_swing7 ] {ad_trap_pendsize(5);};
	self.state (5.0f, G->ad_pend_swing7);
	qc::ad_trap_pendsize (self, 5.0f);
}

// ad/ad_traps_pendulum.qc:150
void ad_pend_swing7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing7);
	// void() ad_pend_swing7 =[ $pend_frame7,  ad_pend_swing8 ] {ad_trap_pendsize(6);};
	self.state (6.0f, G->ad_pend_swing8);
	qc::ad_trap_pendsize (self, 6.0f);
}

// ad/ad_traps_pendulum.qc:151
void ad_pend_swing8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing8);
	// void() ad_pend_swing8 =[ $pend_frame8,  ad_pend_swing9 ] {ad_trap_pendsize(7);};
	self.state (7.0f, G->ad_pend_swing9);
	qc::ad_trap_pendsize (self, 7.0f);
}

// ad/ad_traps_pendulum.qc:152
void ad_pend_swing9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing9);
	// void() ad_pend_swing9 =[ $pend_frame9,  ad_pend_swing10 ] {ad_trap_pendsize(8);};
	self.state (8.0f, G->ad_pend_swing10);
	qc::ad_trap_pendsize (self, 8.0f);
}

// ad/ad_traps_pendulum.qc:153
void ad_pend_swing10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing10);
	// void() ad_pend_swing10 =[ $pend_frame10, ad_pend_swing11 ] {ad_trap_pendsize(9);};
	self.state (9.0f, G->ad_pend_swing11);
	qc::ad_trap_pendsize (self, 9.0f);
}

// ad/ad_traps_pendulum.qc:154
void ad_pend_swing11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing11);
	// void() ad_pend_swing11 =[ $pend_frame11, ad_pend_swing12 ] {ad_trap_pendsize(10);};
	self.state (10.0f, G->ad_pend_swing12);
	qc::ad_trap_pendsize (self, 10.0f);
}

// ad/ad_traps_pendulum.qc:155
void ad_pend_swing12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing12);
	// void() ad_pend_swing12 =[ $pend_frame12, ad_pend_swing13 ] {ad_trap_pendsize(11);};
	self.state (11.0f, G->ad_pend_swing13);
	qc::ad_trap_pendsize (self, 11.0f);
}

// ad/ad_traps_pendulum.qc:157
void ad_pend_swing13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing13);
	// void() ad_pend_swing13 =[ $pend_frame13, ad_pend_swing21 ] {ad_trap_pendsize(12);};
	self.state (12.0f, G->ad_pend_swing21);
	qc::ad_trap_pendsize (self, 12.0f);
}

// ad/ad_traps_pendulum.qc:160
void ad_pend_swing21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing21);
	float t0;
	int t1;
	// void() ad_pend_swing21 =[ $pend_frame13, ad_pend_swing22 ] {
	self.state (12.0f, G->ad_pend_swing22);
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.think = ad_pend_idle21;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::think, G->ad_pend_idle21);
		// };
		return;
	}
	// else if (self.state == ad_STATE_OFF) self.think = ad_pend_idle21;
	if (self->state == G->VR_ATT_DAGGER_)
	{
		self.set (&qfields::think, G->ad_pend_idle21);
		// };
		return;
	}
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if (self.spawnflags & ad_PEND_ONESWING && self.count > 2) {
	t0 = (float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI (self->count > 2.0f);
	}
	if (t0 && QF (t1))
	{
		// self.state = ad_STATE_OFF;
		self.set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.think = ad_pend_idle21;
		self.set (&qfields::think, G->ad_pend_idle21);
		// };
		return;
	}
	// ad_trap_pendsize(12); // Move bbox to frame 12
	qc::ad_trap_pendsize (self, 12.0f);
	// self.aflag = -1;  // Direction of pendulum blade (touch function)
	self.set (&qfields::aflag, -1.0f);
	// };
}

// ad/ad_traps_pendulum.qc:176
void ad_pend_swing22 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing22);
	// void() ad_pend_swing22 =[ $pend_frame12, ad_pend_swing23 ] {ad_trap_pendsize(11);};
	self.state (11.0f, G->ad_pend_swing23);
	qc::ad_trap_pendsize (self, 11.0f);
}

// ad/ad_traps_pendulum.qc:177
void ad_pend_swing23 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing23);
	// void() ad_pend_swing23 =[ $pend_frame11, ad_pend_swing24 ] {ad_trap_pendsize(10);};
	self.state (10.0f, G->ad_pend_swing24);
	qc::ad_trap_pendsize (self, 10.0f);
}

// ad/ad_traps_pendulum.qc:178
void ad_pend_swing24 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing24);
	// void() ad_pend_swing24 =[ $pend_frame10, ad_pend_swing25 ] {ad_trap_pendsize(9);
	self.state (9.0f, G->ad_pend_swing25);
	qc::ad_trap_pendsize (self, 9.0f);
	// sound ( self, ad_CHAN_VOICE, self.noise1, 0.5, ad_ATTN_NORM);};
	F (OFS_PARM2) = self->noise1.bits ();
	I (OFS_PARM0) = self.ofs ();
	F (OFS_PARM1) = G->VR_ATT_DAGGER_;
	F (OFS_PARM3) = 0.5f;
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (535789, 5, qct::sound);
}

// ad/ad_traps_pendulum.qc:180
void ad_pend_swing25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing25);
	// void() ad_pend_swing25 =[ $pend_frame9, ad_pend_swing26 ] {ad_trap_pendsize(8);};
	self.state (8.0f, G->ad_pend_swing26);
	qc::ad_trap_pendsize (self, 8.0f);
}

// ad/ad_traps_pendulum.qc:181
void ad_pend_swing26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing26);
	// void() ad_pend_swing26 =[ $pend_frame8, ad_pend_swing27 ] {ad_trap_pendsize(7);};
	self.state (7.0f, G->ad_pend_swing27);
	qc::ad_trap_pendsize (self, 7.0f);
}

// ad/ad_traps_pendulum.qc:182
void ad_pend_swing27 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing27);
	// void() ad_pend_swing27 =[ $pend_frame7, ad_pend_swing28 ] {ad_trap_pendsize(6);};
	self.state (6.0f, G->ad_pend_swing28);
	qc::ad_trap_pendsize (self, 6.0f);
}

// ad/ad_traps_pendulum.qc:183
void ad_pend_swing28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing28);
	// void() ad_pend_swing28 =[ $pend_frame6, ad_pend_swing29 ] {ad_trap_pendsize(5);};
	self.state (5.0f, G->ad_pend_swing29);
	qc::ad_trap_pendsize (self, 5.0f);
}

// ad/ad_traps_pendulum.qc:184
void ad_pend_swing29 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing29);
	// void() ad_pend_swing29 =[ $pend_frame5, ad_pend_swing30 ] {ad_trap_pendsize(4);};
	self.state (4.0f, G->ad_pend_swing30);
	qc::ad_trap_pendsize (self, 4.0f);
}

// ad/ad_traps_pendulum.qc:185
void ad_pend_swing30 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing30);
	// void() ad_pend_swing30 =[ $pend_frame4, ad_pend_swing31 ] {ad_trap_pendsize(3);};
	self.state (3.0f, G->ad_pend_swing31);
	qc::ad_trap_pendsize (self, 3.0f);
}

// ad/ad_traps_pendulum.qc:186
void ad_pend_swing31 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing31);
	// void() ad_pend_swing31 =[ $pend_frame3, ad_pend_swing32 ] {ad_trap_pendsize(2);};
	self.state (2.0f, G->ad_pend_swing32);
	qc::ad_trap_pendsize (self, 2.0f);
}

// ad/ad_traps_pendulum.qc:187
void ad_pend_swing32 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing32);
	// void() ad_pend_swing32 =[ $pend_frame2, ad_pend_swing33 ] {ad_trap_pendsize(1);};
	self.state (1.0f, G->ad_pend_swing33);
	qc::ad_trap_pendsize (self, 1.0f);
}

// ad/ad_traps_pendulum.qc:189
void ad_pend_swing33 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pend_swing33);
	// void() ad_pend_swing33 =[ $pend_frame1, ad_pend_swing1 ] {ad_trap_pendsize(0);};
	self.state (0.0f, G->ad_pend_swing1);
	qc::ad_trap_pendsize (self, 0.0f);
}

// ad/ad_traps_pendulum.qc:195
void ad_trap_pendulum_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_touch);
	float t0;
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return;
	}
	// if (ad_trigger_check_body(other,ad_DEAD_EXPLODE)) return;
	t0 = qc::ad_trigger_check_body (G->other, G->AID_LAVA_NAILS_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E (G->other)->health < 1.0f || E (G->other)->takedamage == G->cVR_OffHand)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E (G->self)->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.waitmin > 0) self.ad_attack_finished = time + self.waitmin;
	if (E (G->self)->waitmin > 0.0f)
	{
		game::self ().set (&qfields::ad_attack_finished, G->time + E (G->self)->waitmin);
	}
	// if (self.ad_pain_finished < time) {
	if (E (G->self)->ad_pain_finished < G->time)
	{
		// sound ( self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->noise2.bits ())), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	}
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E (G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage (G->other, G->self, G->self, E (G->self)->dmg, G->TRUE_);
		// if (self.spawnflags & ad_PEND_XSWING) other.velocity_x = self.aflag * 250;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF (G->other, fld::velocity_x, 535894, E (G->self)->aflag * 250.0f);
		// else other.velocity_y = self.aflag * 250;
	}
	else
	{
		QSETF (G->other, fld::velocity_y, 535899, E (G->self)->aflag * 250.0f);
		// other.velocity_z = 200;  // Little upward lift
	}
	QSETF (G->other, fld::velocity_z, 535901, 200.0f);
	// ad_SpawnMeatSpray (other, other, ad_crandom() * 200);
	t0 = qc::ad_crandom () * 200.0f;
	qc::ad_SpawnMeatSpray (G->other, G->other, t0);
	// };
}

// ad/ad_traps_pendulum.qc:229
void ad_trap_pendulum_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_fire);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.count = 0;
	self.set (&qfields::count, 0.0f);
	// if (self.frame != 0 && self.frame != ad_PEND_MAXFRAME)
	t0 = QI (self->frame != 0.0f);
	if (t0)
	{
		t1 = self->frame != G->IID_EMPATHY_SHIELDS_;
	}
	if (QF (t0) && t1)
	{
		// self.frame = self.ad_frame_override;
		self.set (&qfields::frame, self->ad_frame_override);
	}
	// if (self.frame == 0) self.think = ad_pend_swing1;
	if (self->frame == 0.0f)
	{
		self.set (&qfields::think, G->ad_pend_swing1);
		// else self.think = ad_pend_swing13;
	}
	else
	{
		self.set (&qfields::think, G->ad_pend_swing13);
		// self.nextthink = time + 0.01 + self.wait;
	}
	t0 = QI ((G->time + 0.00999999978f) + self->wait);
	self.set (&qfields::nextthink, QF (t0));
	// };
}

// ad/ad_traps_pendulum.qc:244
void ad_trap_pendulum_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_use);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		game::self ().set (&qfields::spawnflags, E (G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.state = ad_STATE_OFF; // use toggle function
		game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
		// self.ad_estate_on();  // switch on
		QCALLD (E (G->self)->ad_estate_on);
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E (G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E (G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		game::self ().set (&qfields::state, G->TRUE_);
		// ad_trap_pendulum_fire();
		qc::ad_trap_pendulum_fire (game::self ());
		// };
		return;
	}
	// else self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_traps_pendulum.qc:266
void ad_trap_pendulum_on (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_on);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.solid = ad_SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setmodel (self, self.mdl);
	bi::setmodel (self, self->mdl);
	// setsize (self, self.mins , self.maxs);
	bi::setsize (self, self->mins, self->maxs);
	// ad_trap_pendsize(self.frame);
	qc::ad_trap_pendsize (self, self->frame);
	// };
}

// ad/ad_traps_pendulum.qc:278
void ad_trap_pendulum_off (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_off);
	// self.ad_estate = ad_ESTATE_OFF;
	self.set (&qfields::ad_estate, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// setmodel (self, "");
	bi::setmodel (self, qstr::empty);
	// self.frame = self.ad_frame_override;
	self.set (&qfields::frame, self->ad_frame_override);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	self.set (&qfields::think, G->ad_SUB_Null);
	// };
}

// ad/ad_traps_pendulum.qc:290
void ad_trap_pendulum_disable (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendulum_disable);
	// self.state = ad_STATE_OFF;
	self.set (&qfields::state, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_traps_pendulum.qc:296
void ad_trap_pendlong ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendlong);
	// if (self.spawnflags & ad_PEND_SHORT) self.mdl = "progs/trap_pendshort.mdl";
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		game::self ().set (&qfields::mdl, qstr::progs_trap_pendshort_mdl);
		// else self.mdl = "progs/trap_pendlong.mdl";
	}
	else
	{
		game::self ().set (&qfields::mdl, qstr::progs_trap_pendlong_mdl);
		// precache_model (self.mdl);
	}
	bi::precache_model (E (G->self)->mdl);
	// self.view_ofs = '0 0 -108'; // Offset bbox vectors (new model different location)
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, -108.0f));
	// self.oldorigin = '0 0 0'; // Entity is correct location
	game::self ().set (&qfields::oldorigin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.noise1 = "traps/pend_swing.wav";
	game::self ().set (&qfields::noise1, qstr::traps_pend_swing_wav);
	// self.noise2 = "traps/pend_hit.wav";
	game::self ().set (&qfields::noise2, qstr::traps_pend_hit_wav);
	// precache_sound (self.noise1);
	bi::precache_sound (E (G->self)->noise1);
	// precache_sound (self.noise2);
	bi::precache_sound (E (G->self)->noise2);
	// self.ad_classtype = ad_CT_PENDULUM;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_PENDULUM);
	// if (self.dmg == 0) self.dmg = 5; // Default touch damage
	if (E (G->self)->dmg == 0.0f)
	{
		game::self ().set (&qfields::dmg, 5.0f);
	}
	// if (self.dmg < 0) self.dmg = 0;  // Use -1 for no damage option
	if (E (G->self)->dmg < 0.0f)
	{
		game::self ().set (&qfields::dmg, 0.0f);
	}
	// if (self.wait <= 0) self.wait = 0; // Default starting delay
	if (E (G->self)->wait <= 0.0f)
	{
		game::self ().set (&qfields::wait, 0.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.5; // Damage throttle
	if (!QI (E (G->self)->waitmin))
	{
		game::self ().set (&qfields::waitmin, 0.5f);
	}
	// self.state = ad_STATE_OFF;
	game::self ().set (&qfields::state, G->VR_ATT_DAGGER_);
	// if (self.targetname == "") {
	if (QCPP_SEQ (E (G->self)->targetname, qstr::empty))
	{
		// dprint("\b[PENDULUM]\b missing targetname, cannot be triggered!\n");
		bi::dprint (qstr::missing_targetname_cannot_be_triggered);
	}
	// if (self.spawnflags & ad_PEND_XSWING) self.angles = '0 270 0';
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, 270.0f, 0.0f));
		// else self.angles = '0 0 0';
	}
	else
	{
		game::self ().set (&qfields::angles, glm::vec3 (0.0f, 0.0f, 0.0f));
		// if (self.spawnflags & ad_PEND_REVERSE) self.ad_frame_override = ad_PEND_MAXFRAME;
	}
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		game::self ().set (&qfields::ad_frame_override, G->IID_EMPATHY_SHIELDS_);
		// else self.ad_frame_override = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_frame_override, 0.0f);
		// self.frame = self.ad_frame_override;
	}
	game::self ().set (&qfields::frame, E (G->self)->ad_frame_override);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (E (G->self)->targetname, qstr::empty)))
	{
		game::self ().set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trap_pendulum_on;
	game::self ().set (&qfields::ad_estate_on, G->ad_trap_pendulum_on);
	// self.ad_estate_off = ad_trap_pendulum_off;
	game::self ().set (&qfields::ad_estate_off, G->ad_trap_pendulum_off);
	// self.ad_estate_use = ad_trap_pendulum_use;
	game::self ().set (&qfields::ad_estate_use, G->ad_trap_pendulum_use);
	// self.ad_estate_disable = ad_trap_pendulum_disable;
	game::self ().set (&qfields::ad_estate_disable, G->ad_trap_pendulum_disable);
	// self.touch = ad_trap_pendulum_touch;
	game::self ().set (&qfields::touch, G->ad_trap_pendulum_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD (E (G->self)->ad_estate_off);
		// };
		return;
	}
	// else self.ad_estate_on();
	QCALLD (E (G->self)->ad_estate_on);
	// };
}

// ad/ad_traps_pendulum.qc:345
void ad_trap_pendlongx ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendlongx);
	// self.spawnflags = self.spawnflags | ad_PEND_XSWING;
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->FL_MONSTER_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong ();
	// }
}

// ad/ad_traps_pendulum.qc:352
void ad_trap_pendshort ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendshort);
	// self.spawnflags = self.spawnflags | ad_PEND_SHORT;
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong ();
	// }
}

// ad/ad_traps_pendulum.qc:359
void ad_trap_pendshortx ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trap_pendshortx);
	// self.spawnflags = self.spawnflags | ad_PEND_SHORT;
	game::self ().set (&qfields::spawnflags,
	                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.spawnflags = self.spawnflags | ad_PEND_XSWING;
	game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->FL_MONSTER_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong ();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_ad_pend_short ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_short (F (OFS_PARM0));
}
void ArraySet_ad_pend_short ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_pend_short (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_pend_Y ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_Y (F (OFS_PARM0));
}
void ArraySet_ad_pend_X ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_pend_X (F (OFS_PARM0), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_pend_X ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_X (F (OFS_PARM0));
}
void ad_pendulum_setuparray ()
{
	float* const qg = qcvm->globals;
	qc::ad_pendulum_setuparray ();
	QCPP_DONEG ();
}
void ad_trap_pendsize ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendsize (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_pend_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_idle1 ();
	QCPP_DONEG ();
}
void ad_pend_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_idle21 ();
	QCPP_DONEG ();
}
void ad_pend_swing1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing1 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing2 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing3 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing4 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing5 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing6 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing7 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing8 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing9 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing10 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing11 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing12 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing13 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing21 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing22 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing23 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing24 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing25 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing25 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing26 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing26 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing27 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing27 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing28 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing28 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing29 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing29 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing30 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing30 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing31 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing31 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing32 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing32 (game::self ());
	QCPP_DONEG ();
}
void ad_pend_swing33 ()
{
	float* const qg = qcvm->globals;
	qc::ad_pend_swing33 (game::self ());
	QCPP_DONEG ();
}
void ad_trap_pendulum_touch ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_touch ();
	QCPP_DONEG ();
}
void ad_trap_pendulum_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_fire (game::self ());
	QCPP_DONEG ();
}
void ad_trap_pendulum_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_use ();
	QCPP_DONEG ();
}
void ad_trap_pendulum_on ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_on (game::self ());
	QCPP_DONEG ();
}
void ad_trap_pendulum_off ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_off (game::self ());
	QCPP_DONEG ();
}
void ad_trap_pendulum_disable ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendulum_disable (game::self ());
	QCPP_DONEG ();
}
void ad_trap_pendlong ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendlong ();
	QCPP_DONEG ();
}
void ad_trap_pendlongx ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendlongx ();
	QCPP_DONEG ();
}
void ad_trap_pendshort ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendshort ();
	QCPP_DONEG ();
}
void ad_trap_pendshortx ()
{
	float* const qg = qcvm->globals;
	qc::ad_trap_pendshortx ();
	QCPP_DONEG ();
}
} // namespace qct
