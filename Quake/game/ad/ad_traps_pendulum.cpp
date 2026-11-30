// ad_traps_pendulum.cpp -- the game code of QuakeC's ad/ad_traps_pendulum.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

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
constexpr int cnt = 519;
constexpr int view_ofs = 62;
constexpr int pos1 = 530;
constexpr int pos2 = 533;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int count = 527;
constexpr int state = 529;
constexpr int aflag = 517;
constexpr int ad_attack_finished = 3034;
constexpr int ad_pain_finished = 3035;
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
constexpr int frame = 30;
constexpr int spawnflags = 89;
constexpr int ad_estate = 3338;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int mdl = 496;
constexpr int oldorigin = 13;
constexpr int noise1 = 102;
constexpr int noise2 = 103;
constexpr int ad_classtype = 3226;
constexpr int dmg = 518;
constexpr int wait = 511;
constexpr int waitmin = 537;
constexpr int angles = 19;
constexpr int ad_frame_override = 3247;
constexpr int use = 43;
constexpr int ad_estate_on = 3339;
constexpr int ad_estate_off = 3340;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate_disable = 3341;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int sprintf = 65;
constexpr int error = 9;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int dprint = 22;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_short (float __indexg)
{
	QCPP_ENTERF(24988, 2);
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
						QCPP_RETURNG(g::ad_pend_short); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::ad_pend_short + 3); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::ad_pend_short + 6); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 9); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 12); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 15); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 18); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 21); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 24); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 27); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 30); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 33); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 36); return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 39); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 42); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::ad_pend_short + 45); return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 48); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 51); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 54); return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 57); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 60); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::ad_pend_short + 63); return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::ad_pend_short + 66); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::ad_pend_short + 69); return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG(g::ad_pend_short + 72); return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG(g::ad_pend_short + 75); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 26.0f));
	QCPP_RETURNG(g::ad_pend_short + 75); return;
}

// ad/ad_traps_pendulum.qc:20
void ArraySet_ad_pend_short (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(24989, 2);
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
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_pend_short[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_pend_short[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_pend_short[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_pend_short[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_pend_short[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_pend_short[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_pend_short[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_pend_short[8] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_pend_short[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_pend_short[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_pend_short[11] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 13.0f)
				{
					G->ad_pend_short[12] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 20.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 14.0f)
					{
						G->ad_pend_short[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_pend_short[14] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_pend_short[15] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 17.0f)
				{
					G->ad_pend_short[16] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_pend_short[17] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 19.0f)
				{
					G->ad_pend_short[18] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 20.0f)
				{
					G->ad_pend_short[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_pend_short[20] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 22.0f)
				{
					G->ad_pend_short[21] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 23.0f)
			{
				G->ad_pend_short[22] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_pend_short[23] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 25.0f)
			{
				G->ad_pend_short[24] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 26.0f)
			{
				G->ad_pend_short[25] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_Y (float __indexg)
{
	QCPP_ENTERF(24990, 2);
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
						QCPP_RETURNG(g::ad_pend_Y); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::ad_pend_Y + 3); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::ad_pend_Y + 6); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 9); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 12); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 15); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 18); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 21); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 24); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 27); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 30); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 33); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 36); return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 39); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 42); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::ad_pend_Y + 45); return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 48); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 51); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 54); return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 57); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 60); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::ad_pend_Y + 63); return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::ad_pend_Y + 66); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::ad_pend_Y + 69); return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG(g::ad_pend_Y + 72); return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG(g::ad_pend_Y + 75); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 26.0f));
	QCPP_RETURNG(g::ad_pend_Y + 75); return;
}

// ad/ad_traps_pendulum.qc:20
void ArraySet_ad_pend_X (float indexs___, glm::vec3 value___)
{
	QCPP_ENTERF(24991, 2);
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
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_pend_X[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_pend_X[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_pend_X[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_pend_X[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_pend_X[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_pend_X[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_pend_X[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_pend_X[8] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_pend_X[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_pend_X[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_pend_X[11] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 13.0f)
				{
					G->ad_pend_X[12] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 20.0f)
			{
				if (indexs___ < 17.0f)
				{
					if (indexs___ < 14.0f)
					{
						G->ad_pend_X[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_pend_X[14] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 16.0f)
					{
						G->ad_pend_X[15] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 17.0f)
				{
					G->ad_pend_X[16] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_pend_X[17] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 19.0f)
				{
					G->ad_pend_X[18] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 23.0f)
			{
				if (indexs___ < 20.0f)
				{
					G->ad_pend_X[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_pend_X[20] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 22.0f)
				{
					G->ad_pend_X[21] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 23.0f)
			{
				G->ad_pend_X[22] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_pend_X[23] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 25.0f)
			{
				G->ad_pend_X[24] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 26.0f)
			{
				G->ad_pend_X[25] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:20
void ArrayGet_ad_pend_X (float __indexg)
{
	QCPP_ENTERF(24992, 2);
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
						QCPP_RETURNG(g::ad_pend_X); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::ad_pend_X + 3); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::ad_pend_X + 6); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 9); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 12); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 15); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 18); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 21); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 24); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 27); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 30); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 33); return;
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 36); return;
			}
		}
		if (__indexg < 20.0f)
		{
			if (__indexg < 17.0f)
			{
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 39); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 42); return;
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(g::ad_pend_X + 45); return;
				}
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 48); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 51); return;
			}
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 54); return;
			}
		}
		if (__indexg < 23.0f)
		{
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 57); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 60); return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(g::ad_pend_X + 63); return;
			}
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::ad_pend_X + 66); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::ad_pend_X + 69); return;
		}
		if (__indexg < 25.0f)
		{
			QCPP_RETURNG(g::ad_pend_X + 72); return;
		}
		if (__indexg < 26.0f)
		{
			QCPP_RETURNG(g::ad_pend_X + 75); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 26.0f));
	QCPP_RETURNG(g::ad_pend_X + 75); return;
}


// ad/ad_traps_pendulum.qc:29
void ad_pendulum_setuparray ()
{
	QCPP_ENTERF(11382, 41);
	float ad_loopc, ad_loopd, ad_tempx;
	glm::vec3 ad_tbuffer;
	// ad_pend_Y[0] = '-8 -176 48';   ad_pend_Y[1] = '8 -120 128';
	G->ad_pend_Y[0] = glm::vec3(-8.0f, -176.0f, 48.0f);
	G->ad_pend_Y[1] = glm::vec3(8.0f, -120.0f, 128.0f);
	// ad_pend_Y[2] = '-8 -172 12';  ad_pend_Y[3] = '8 -112 88';
	G->ad_pend_Y[2] = glm::vec3(-8.0f, -172.0f, 12.0f);
	G->ad_pend_Y[3] = glm::vec3(8.0f, -112.0f, 88.0f);
	// ad_pend_Y[4] = '-8 -160 -22';  ad_pend_Y[5] = '8 -96 50';
	G->ad_pend_Y[4] = glm::vec3(-8.0f, -160.0f, -22.0f);
	G->ad_pend_Y[5] = glm::vec3(8.0f, -96.0f, 50.0f);
	// ad_pend_Y[6] = '-8 -138 -51';  ad_pend_Y[7] = '8 -70 17';
	G->ad_pend_Y[6] = glm::vec3(-8.0f, -138.0f, -51.0f);
	G->ad_pend_Y[7] = glm::vec3(8.0f, -70.0f, 17.0f);
	// ad_pend_Y[8] = '-8 -110 -72';  ad_pend_Y[9] = '8 -38 -8';
	G->ad_pend_Y[8] = glm::vec3(-8.0f, -110.0f, -72.0f);
	G->ad_pend_Y[9] = glm::vec3(8.0f, -38.0f, -8.0f);
	// ad_pend_Y[10] = '-8 -76 -83';  ad_pend_Y[11] = '8 0 -23';
	G->ad_pend_Y[10] = glm::vec3(-8.0f, -76.0f, -83.0f);
	G->ad_pend_Y[11] = glm::vec3(8.0f, 0.0f, -23.0f);
	// ad_pend_Y[12] = '-8 -40 -88';  ad_pend_Y[13] = '8 40 -32';
	G->ad_pend_Y[12] = glm::vec3(-8.0f, -40.0f, -88.0f);
	G->ad_pend_Y[13] = glm::vec3(8.0f, 40.0f, -32.0f);
	// ad_pend_Y[14] = '-8 0 -83';  ad_pend_Y[15] = '8 76 -23';
	G->ad_pend_Y[14] = glm::vec3(-8.0f, 0.0f, -83.0f);
	G->ad_pend_Y[15] = glm::vec3(8.0f, 76.0f, -23.0f);
	// ad_pend_Y[16] = '-8 38 -72';  ad_pend_Y[17] = '8 100 -8';
	G->ad_pend_Y[16] = glm::vec3(-8.0f, 38.0f, -72.0f);
	G->ad_pend_Y[17] = glm::vec3(8.0f, 100.0f, -8.0f);
	// ad_pend_Y[18] = '-8 70 -51';  ad_pend_Y[19] = '8 138 17';
	G->ad_pend_Y[18] = glm::vec3(-8.0f, 70.0f, -51.0f);
	G->ad_pend_Y[19] = glm::vec3(8.0f, 138.0f, 17.0f);
	// ad_pend_Y[20] = '-8 96 -22';  ad_pend_Y[21] = '8 160 50';
	G->ad_pend_Y[20] = glm::vec3(-8.0f, 96.0f, -22.0f);
	G->ad_pend_Y[21] = glm::vec3(8.0f, 160.0f, 50.0f);
	// ad_pend_Y[22] = '-8 112 12';  ad_pend_Y[23] = '8 172 88';
	G->ad_pend_Y[22] = glm::vec3(-8.0f, 112.0f, 12.0f);
	G->ad_pend_Y[23] = glm::vec3(8.0f, 172.0f, 88.0f);
	// ad_pend_Y[24] = '-8 120 48';  ad_pend_Y[25] = '8 176 128';
	G->ad_pend_Y[24] = glm::vec3(-8.0f, 120.0f, 48.0f);
	G->ad_pend_Y[25] = glm::vec3(8.0f, 176.0f, 128.0f);
	// ad_pend_short[0] = '0 64 -108'; ad_pend_short[1] = '0 56 -92';
	G->ad_pend_short[0] = glm::vec3(0.0f, 64.0f, -108.0f);
	G->ad_pend_short[1] = glm::vec3(0.0f, 56.0f, -92.0f);
	// ad_pend_short[2] = '0 56 -76';  ad_pend_short[3] = '0 48 -60';
	G->ad_pend_short[2] = glm::vec3(0.0f, 56.0f, -76.0f);
	G->ad_pend_short[3] = glm::vec3(0.0f, 48.0f, -60.0f);
	// ad_pend_short[4] = '0 36 -52';  ad_pend_short[5] = '0 16 -44';
	G->ad_pend_short[4] = glm::vec3(0.0f, 36.0f, -52.0f);
	G->ad_pend_short[5] = glm::vec3(0.0f, 16.0f, -44.0f);
	// ad_pend_short[6] = '0 0 -44';  ad_pend_short[7] = '0 -16 -44';
	G->ad_pend_short[6] = glm::vec3(0.0f, 0.0f, -44.0f);
	G->ad_pend_short[7] = glm::vec3(0.0f, -16.0f, -44.0f);
	// ad_pend_short[8] = '0 -32 -52'; ad_pend_short[9] = '0 -48 -60';
	G->ad_pend_short[8] = glm::vec3(0.0f, -32.0f, -52.0f);
	G->ad_pend_short[9] = glm::vec3(0.0f, -48.0f, -60.0f);
	// ad_pend_short[10] = '0 -56 -76'; ad_pend_short[11] = '0 -56 -92';
	G->ad_pend_short[10] = glm::vec3(0.0f, -56.0f, -76.0f);
	G->ad_pend_short[11] = glm::vec3(0.0f, -56.0f, -92.0f);
	// ad_pend_short[12] = '0 -64 -108';
	G->ad_pend_short[12] = glm::vec3(0.0f, -64.0f, -108.0f);
	// ad_loopc = ad_loopd = 0;
	ad_loopd = 0.0f;
	ad_loopc = 0.0f;
	// while (ad_loopc < ad_PEND_ANIMGROUP) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopc < G->IID_HORN_OF_CONJURING_)) break;
		// ad_tbuffer = ad_pend_short[ad_loopc];  // Read vector offset
		ad_tbuffer = (qc::ArrayGet_ad_pend_short((ad_loopc * 3.0f) / 3.0f), QV(OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;     // Tempoary store
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;    // Swap around
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;     // Restore temp
		ad_tbuffer.y = ad_tempx;
		// ad_pend_short[ad_PEND_ANIMGROUP + ad_loopc] = ad_tbuffer;
		qc::ArraySet_ad_pend_short(((G->IID_HORN_OF_CONJURING_ + ad_loopc) * 3.0f) / 3.0f, ad_tbuffer);
		// ad_tbuffer = ad_pend_Y[ad_loopd];   // min bbox
		ad_tbuffer = (qc::ArrayGet_ad_pend_Y((ad_loopd * 3.0f) / 3.0f), QV(OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;
		ad_tbuffer.y = ad_tempx;
		// ad_pend_X[ad_loopd] = ad_tbuffer;
		qc::ArraySet_ad_pend_X((ad_loopd * 3.0f) / 3.0f, ad_tbuffer);
		// ad_tbuffer = ad_pend_Y[ad_loopd+1];   // max bbox
		ad_tbuffer = (qc::ArrayGet_ad_pend_Y(((ad_loopd + 1.0f) * 3.0f) / 3.0f), QV(OFS_RETURN));
		// ad_tempx = ad_tbuffer_x;
		ad_tempx = ad_tbuffer.x;
		// ad_tbuffer_x = ad_tbuffer_y;
		ad_tbuffer.x = ad_tbuffer.y;
		// ad_tbuffer_y = ad_tempx;
		ad_tbuffer.y = ad_tempx;
		// ad_pend_X[ad_loopd+1] = ad_tbuffer;
		qc::ArraySet_ad_pend_X(((ad_loopd + 1.0f) * 3.0f) / 3.0f, ad_tbuffer);
		// ad_loopc = ad_loopc + 1;
		ad_loopc = ad_loopc + 1.0f;
		// ad_loopd = ad_loopd + 2;
		ad_loopd = ad_loopd + 2.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:88
void ad_trap_pendsize (float ad_frame_seq)
{
	QCPP_ENTERF(11383, 7);
	float t0;
	// self.cnt = ad_frame_seq * 2;
	QSETF(G->self, fld::cnt, 535564, ad_frame_seq * 2.0f);
	// if (self.spawnflags & ad_PEND_SHORT) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		// if (self.spawnflags & ad_PEND_XSWING) self.view_ofs = ad_pend_short[ad_PEND_ANIMGROUP+ad_frame_seq];
		if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			qc::ArrayGet_ad_pend_short(((G->IID_HORN_OF_CONJURING_ + ad_frame_seq) * 3.0f) / 3.0f);
			QSETV3(G->self, fld::view_ofs, 535578, QV(OFS_RETURN));
			// else self.view_ofs = ad_pend_short[ad_frame_seq];
		}
		else
		{
			qc::ArrayGet_ad_pend_short((ad_frame_seq * 3.0f) / 3.0f);
			QSETV3(G->self, fld::view_ofs, 535584, QV(OFS_RETURN));
			// if (self.spawnflags & ad_PEND_XSWING) {
		}
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// self.pos1 = ad_pend_X[self.cnt] + self.view_ofs;
		qc::ArrayGet_ad_pend_X((E(G->self)->cnt * 3.0f) / 3.0f);
		QSETV3(G->self, fld::pos1, 535596, QV(OFS_RETURN) + E(G->self)->view_ofs);
		// self.pos2 = ad_pend_X[self.cnt + 1] + self.view_ofs;
		qc::ArrayGet_ad_pend_X(((E(G->self)->cnt + 1.0f) * 3.0f) / 3.0f);
		QSETV3(G->self, fld::pos2, 535605, QV(OFS_RETURN) + E(G->self)->view_ofs);
		// else {
		// self.pos1 = ad_pend_Y[self.cnt] + self.view_ofs;
	}
	else
	{
		qc::ArrayGet_ad_pend_Y((E(G->self)->cnt * 3.0f) / 3.0f);
		QSETV3(G->self, fld::pos1, 535614, QV(OFS_RETURN) + E(G->self)->view_ofs);
		// self.pos2 = ad_pend_Y[self.cnt + 1] + self.view_ofs;
		qc::ArrayGet_ad_pend_Y(((E(G->self)->cnt + 1.0f) * 3.0f) / 3.0f);
		QSETV3(G->self, fld::pos2, 535623, QV(OFS_RETURN) + E(G->self)->view_ofs);
		// setsize( self, self.pos1, self.pos2 );
	}
	QBUILTIN(qb::setsize, G->self, E(G->self)->pos1, E(G->self)->pos2);
	// if (self.think) {
	if (E(G->self)->think)
	{
		// self.cnt = 0.05 + (fabs(ad_PEND_MIDFRAME - (ad_frame_seq + 1)) * 0.02);
		t0 = qbi::fabs(G->AID_PLASMA_ - (ad_frame_seq + 1.0f)) * 0.0199999996f;
		QSETF(G->self, fld::cnt, 535636, 0.0500000007f + t0);
		// self.nextthink = time + self.cnt;
		QSETF(G->self, fld::nextthink, 535640, G->time + E(G->self)->cnt);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:122
void ad_pend_idle1 ()
{
	QCPP_ENTERF(11384, 2);
	// void() ad_pend_idle1 =[ $pend_frame1, ad_pend_idle1 ] {};
	QCPP_STATE(0.0f, G->ad_pend_idle1);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:123
void ad_pend_idle21 ()
{
	QCPP_ENTERF(11385, 2);
	// void() ad_pend_idle21 =[ $pend_frame13, ad_pend_idle21 ] {};
	QCPP_STATE(12.0f, G->ad_pend_idle21);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:128
void ad_pend_swing1 ()
{
	QCPP_ENTERF(11386, 5);
	float t0;
	int t1;
	// void() ad_pend_swing1 =[ $pend_frame1, ad_pend_swing2 ] {
	QCPP_STATE(0.0f, G->ad_pend_swing2);
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.think = ad_pend_idle1;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETI(G->self, fld::think, 535652, G->ad_pend_idle1);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_OFF) self.think = ad_pend_idle1;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETI(G->self, fld::think, 535658, G->ad_pend_idle1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.count = self.count + 1;
	QSETF(G->self, fld::count, 535663, E(G->self)->count + 1.0f);
	// if (self.spawnflags & ad_PEND_ONESWING && self.count > 2) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->count > 2.0f);
	}
	if (t0 && QF(t1))
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 535673, G->VR_ATT_DAGGER_);
		// self.think = ad_pend_idle1;
		QSETI(G->self, fld::think, 535675, G->ad_pend_idle1);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_trap_pendsize(0); // Move bbox to frame 0
	qc::ad_trap_pendsize(0.0f);
	// self.aflag = 1;  // Direction of pendulum blade (touch function)
	QSETF(G->self, fld::aflag, 535680, 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:144
void ad_pend_swing2 ()
{
	QCPP_ENTERF(11387, 3);
	// void() ad_pend_swing2 =[ $pend_frame2, ad_pend_swing3 ] { ad_trap_pendsize(1);};
	QCPP_STATE(1.0f, G->ad_pend_swing3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(535685, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:145
void ad_pend_swing3 ()
{
	QCPP_ENTERF(11388, 3);
	// void() ad_pend_swing3 =[ $pend_frame3, ad_pend_swing4 ] { ad_trap_pendsize(2);};
	QCPP_STATE(2.0f, G->ad_pend_swing4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(535689, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:146
void ad_pend_swing4 ()
{
	QCPP_ENTERF(11389, 3);
	// void() ad_pend_swing4 =[ $pend_frame4, ad_pend_swing5 ] { ad_trap_pendsize(3);
	QCPP_STATE(3.0f, G->ad_pend_swing5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(535693, 1, qct::ad_trap_pendsize);
	// sound ( self, ad_CHAN_VOICE, self.noise1, 0.5, ad_ATTN_NORM);};
	F(OFS_PARM2) = QF(E(G->self)->noise1);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 0.5f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(535699, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:148
void ad_pend_swing5 ()
{
	QCPP_ENTERF(11390, 3);
	// void() ad_pend_swing5 =[ $pend_frame5,  ad_pend_swing6 ] {ad_trap_pendsize(4);};
	QCPP_STATE(4.0f, G->ad_pend_swing6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(535703, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:149
void ad_pend_swing6 ()
{
	QCPP_ENTERF(11391, 3);
	// void() ad_pend_swing6 =[ $pend_frame6,  ad_pend_swing7 ] {ad_trap_pendsize(5);};
	QCPP_STATE(5.0f, G->ad_pend_swing7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(535707, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:150
void ad_pend_swing7 ()
{
	QCPP_ENTERF(11392, 3);
	// void() ad_pend_swing7 =[ $pend_frame7,  ad_pend_swing8 ] {ad_trap_pendsize(6);};
	QCPP_STATE(6.0f, G->ad_pend_swing8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(535711, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:151
void ad_pend_swing8 ()
{
	QCPP_ENTERF(11393, 3);
	// void() ad_pend_swing8 =[ $pend_frame8,  ad_pend_swing9 ] {ad_trap_pendsize(7);};
	QCPP_STATE(7.0f, G->ad_pend_swing9);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(535715, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:152
void ad_pend_swing9 ()
{
	QCPP_ENTERF(11394, 3);
	// void() ad_pend_swing9 =[ $pend_frame9,  ad_pend_swing10 ] {ad_trap_pendsize(8);};
	QCPP_STATE(8.0f, G->ad_pend_swing10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(535719, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:153
void ad_pend_swing10 ()
{
	QCPP_ENTERF(11395, 3);
	// void() ad_pend_swing10 =[ $pend_frame10, ad_pend_swing11 ] {ad_trap_pendsize(9);};
	QCPP_STATE(9.0f, G->ad_pend_swing11);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(535723, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:154
void ad_pend_swing11 ()
{
	QCPP_ENTERF(11396, 3);
	// void() ad_pend_swing11 =[ $pend_frame11, ad_pend_swing12 ] {ad_trap_pendsize(10);};
	QCPP_STATE(10.0f, G->ad_pend_swing12);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(535727, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:155
void ad_pend_swing12 ()
{
	QCPP_ENTERF(11397, 3);
	// void() ad_pend_swing12 =[ $pend_frame12, ad_pend_swing13 ] {ad_trap_pendsize(11);};
	QCPP_STATE(11.0f, G->ad_pend_swing13);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(535731, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:157
void ad_pend_swing13 ()
{
	QCPP_ENTERF(11398, 3);
	// void() ad_pend_swing13 =[ $pend_frame13, ad_pend_swing21 ] {ad_trap_pendsize(12);};
	QCPP_STATE(12.0f, G->ad_pend_swing21);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(535735, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:160
void ad_pend_swing21 ()
{
	QCPP_ENTERF(11399, 5);
	float t0;
	int t1;
	// void() ad_pend_swing21 =[ $pend_frame13, ad_pend_swing22 ] {
	QCPP_STATE(12.0f, G->ad_pend_swing22);
	// if (self.ad_estate & ad_ESTATE_BLOCK) self.think = ad_pend_idle21;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QSETI(G->self, fld::think, 535742, G->ad_pend_idle21);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.state == ad_STATE_OFF) self.think = ad_pend_idle21;
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		QSETI(G->self, fld::think, 535748, G->ad_pend_idle21);
		// };
		QCPP_LEAVE(); return;
	}
	// self.count = self.count + 1;
	QSETF(G->self, fld::count, 535753, E(G->self)->count + 1.0f);
	// if (self.spawnflags & ad_PEND_ONESWING && self.count > 2) {
	t0 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(E(G->self)->count > 2.0f);
	}
	if (t0 && QF(t1))
	{
		// self.state = ad_STATE_OFF;
		QSETF(G->self, fld::state, 535763, G->VR_ATT_DAGGER_);
		// self.think = ad_pend_idle21;
		QSETI(G->self, fld::think, 535765, G->ad_pend_idle21);
		// };
		QCPP_LEAVE(); return;
	}
	// ad_trap_pendsize(12); // Move bbox to frame 12
	qc::ad_trap_pendsize(12.0f);
	// self.aflag = -1;  // Direction of pendulum blade (touch function)
	QSETF(G->self, fld::aflag, 535770, -1.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:176
void ad_pend_swing22 ()
{
	QCPP_ENTERF(11400, 3);
	// void() ad_pend_swing22 =[ $pend_frame12, ad_pend_swing23 ] {ad_trap_pendsize(11);};
	QCPP_STATE(11.0f, G->ad_pend_swing23);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(535775, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:177
void ad_pend_swing23 ()
{
	QCPP_ENTERF(11401, 3);
	// void() ad_pend_swing23 =[ $pend_frame11, ad_pend_swing24 ] {ad_trap_pendsize(10);};
	QCPP_STATE(10.0f, G->ad_pend_swing24);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(535779, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:178
void ad_pend_swing24 ()
{
	QCPP_ENTERF(11402, 3);
	// void() ad_pend_swing24 =[ $pend_frame10, ad_pend_swing25 ] {ad_trap_pendsize(9);
	QCPP_STATE(9.0f, G->ad_pend_swing25);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(535783, 1, qct::ad_trap_pendsize);
	// sound ( self, ad_CHAN_VOICE, self.noise1, 0.5, ad_ATTN_NORM);};
	F(OFS_PARM2) = QF(E(G->self)->noise1);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	F(OFS_PARM3) = 0.5f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(535789, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:180
void ad_pend_swing25 ()
{
	QCPP_ENTERF(11403, 3);
	// void() ad_pend_swing25 =[ $pend_frame9, ad_pend_swing26 ] {ad_trap_pendsize(8);};
	QCPP_STATE(8.0f, G->ad_pend_swing26);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(535793, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:181
void ad_pend_swing26 ()
{
	QCPP_ENTERF(11404, 3);
	// void() ad_pend_swing26 =[ $pend_frame8, ad_pend_swing27 ] {ad_trap_pendsize(7);};
	QCPP_STATE(7.0f, G->ad_pend_swing27);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(535797, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:182
void ad_pend_swing27 ()
{
	QCPP_ENTERF(11405, 3);
	// void() ad_pend_swing27 =[ $pend_frame7, ad_pend_swing28 ] {ad_trap_pendsize(6);};
	QCPP_STATE(6.0f, G->ad_pend_swing28);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(535801, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:183
void ad_pend_swing28 ()
{
	QCPP_ENTERF(11406, 3);
	// void() ad_pend_swing28 =[ $pend_frame6, ad_pend_swing29 ] {ad_trap_pendsize(5);};
	QCPP_STATE(5.0f, G->ad_pend_swing29);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(535805, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:184
void ad_pend_swing29 ()
{
	QCPP_ENTERF(11407, 3);
	// void() ad_pend_swing29 =[ $pend_frame5, ad_pend_swing30 ] {ad_trap_pendsize(4);};
	QCPP_STATE(4.0f, G->ad_pend_swing30);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(535809, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:185
void ad_pend_swing30 ()
{
	QCPP_ENTERF(11408, 3);
	// void() ad_pend_swing30 =[ $pend_frame4, ad_pend_swing31 ] {ad_trap_pendsize(3);};
	QCPP_STATE(3.0f, G->ad_pend_swing31);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(535813, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:186
void ad_pend_swing31 ()
{
	QCPP_ENTERF(11409, 3);
	// void() ad_pend_swing31 =[ $pend_frame3, ad_pend_swing32 ] {ad_trap_pendsize(2);};
	QCPP_STATE(2.0f, G->ad_pend_swing32);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(535817, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:187
void ad_pend_swing32 ()
{
	QCPP_ENTERF(11410, 3);
	// void() ad_pend_swing32 =[ $pend_frame2, ad_pend_swing33 ] {ad_trap_pendsize(1);};
	QCPP_STATE(1.0f, G->ad_pend_swing33);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(535821, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:189
void ad_pend_swing33 ()
{
	QCPP_ENTERF(11411, 3);
	// void() ad_pend_swing33 =[ $pend_frame1, ad_pend_swing1 ] {ad_trap_pendsize(0);};
	QCPP_STATE(0.0f, G->ad_pend_swing1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(535825, 1, qct::ad_trap_pendsize);
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:195
void ad_trap_pendulum_touch ()
{
	QCPP_ENTERF(11412, 4);
	float t0;
	// if (self.ad_estate & ad_ESTATE_OFF) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_trigger_check_body(other,ad_DEAD_EXPLODE)) return;
	t0 = qc::ad_trigger_check_body(G->other, G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other.health < 1 || other.takedamage == ad_DAMAGE_NO) return;
	if (E(G->other)->health < 1.0f || E(G->other)->takedamage == G->cVR_OffHand)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > 0) self.ad_attack_finished = time + self.waitmin;
	if (E(G->self)->waitmin > 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 535855, G->time + E(G->self)->waitmin);
	}
	// if (self.ad_pain_finished < time) {
	if (E(G->self)->ad_pain_finished < G->time)
	{
		// sound ( self, ad_CHAN_VOICE, self.noise2, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise2)), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 535867, G->time + 1.0f);
	}
	// if (other.flags & ad_FL_MONSTER)
	if ((float)((int)E(G->other)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// ad_T_Damage (other, self, self, other.max_health + 100, ad_DAMARMOR);
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->other)->max_health + 100.0f, G->TRUE_);
		// else
		// ad_T_Damage (other, self, self, self.dmg, ad_DAMARMOR);
	}
	else
	{
		qc::ad_T_Damage(G->other, G->self, G->self, E(G->self)->dmg, G->TRUE_);
		// if (self.spawnflags & ad_PEND_XSWING) other.velocity_x = self.aflag * 250;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->other, fld::velocity_x, 535894, E(G->self)->aflag * 250.0f);
		// else other.velocity_y = self.aflag * 250;
	}
	else
	{
		QSETF(G->other, fld::velocity_y, 535899, E(G->self)->aflag * 250.0f);
		// other.velocity_z = 200;  // Little upward lift
	}
	QSETF(G->other, fld::velocity_z, 535901, 200.0f);
	// ad_SpawnMeatSpray (other, other, ad_crandom() * 200);
	t0 = qc::ad_crandom() * 200.0f;
	qc::ad_SpawnMeatSpray(G->other, G->other, t0);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:229
void ad_trap_pendulum_fire ()
{
	QCPP_ENTERF(11413, 5);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// self.count = 0;
	QSETF(G->self, fld::count, 535910, 0.0f);
	// if (self.frame != 0 && self.frame != ad_PEND_MAXFRAME)
	t0 = QI(E(G->self)->frame != 0.0f);
	if (t0)
	{
		t1 = E(G->self)->frame != G->IID_EMPATHY_SHIELDS_;
	}
	if (QF(t0) && t1)
	{
		// self.frame = self.ad_frame_override;
		QSETF(G->self, fld::frame, 535920, E(G->self)->ad_frame_override);
	}
	// if (self.frame == 0) self.think = ad_pend_swing1;
	if (E(G->self)->frame == 0.0f)
	{
		QSETI(G->self, fld::think, 535925, G->ad_pend_swing1);
		// else self.think = ad_pend_swing13;
	}
	else
	{
		QSETI(G->self, fld::think, 535928, G->ad_pend_swing13);
		// self.nextthink = time + 0.01 + self.wait;
	}
	t0 = QI((G->time + 0.00999999978f) + E(G->self)->wait);
	QSETF(G->self, fld::nextthink, 535933, QF(t0));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:244
void ad_trap_pendulum_use ()
{
	QCPP_ENTERF(11414, 4);
	// if (self.spawnflags & ad_ENT_STARTOFF) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// self.spawnflags = self.spawnflags - ad_ENT_STARTOFF;
		QSETF(G->self, fld::spawnflags, 535942, E(G->self)->spawnflags - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// self.state = ad_STATE_OFF; // use toggle function
		QSETF(G->self, fld::state, 535944, G->VR_ATT_DAGGER_);
		// self.ad_estate_on();  // switch on
		QCALLD(E(G->self)->ad_estate_on);
	}
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.state == ad_STATE_OFF) {
	if (E(G->self)->state == G->VR_ATT_DAGGER_)
	{
		// self.state = ad_STATE_ON;
		QSETF(G->self, fld::state, 535956, G->TRUE_);
		// ad_trap_pendulum_fire();
		qc::ad_trap_pendulum_fire();
		// };
		QCPP_LEAVE(); return;
	}
	// else self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535960, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:266
void ad_trap_pendulum_on ()
{
	QCPP_ENTERF(11415, 9);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 535963, G->TRUE_);
	// self.solid = ad_SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 535965, G->TRUE_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 535967, 0.0f);
	// setmodel (self, self.mdl);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->mdl));
	// setsize (self, self.mins , self.maxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->mins, E(G->self)->maxs);
	// ad_trap_pendsize(self.frame);
	qc::ad_trap_pendsize(E(G->self)->frame);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:278
void ad_trap_pendulum_off ()
{
	QCPP_ENTERF(11416, 9);
	// self.ad_estate = ad_ESTATE_OFF;
	QSETF(G->self, fld::ad_estate, 535979, G->VR_ATT_DAGGER_);
	// self.movetype = ad_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 535981, 0.0f);
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 535983, 0.0f);
	// setmodel (self, "");
	QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
	// self.frame = self.ad_frame_override;
	QSETF(G->self, fld::frame, 535989, E(G->self)->ad_frame_override);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535991, G->VR_ATT_DAGGER_);
	// self.think = ad_SUB_Null;
	QSETI(G->self, fld::think, 535993, G->ad_SUB_Null);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:290
void ad_trap_pendulum_disable ()
{
	QCPP_ENTERF(11417, 3);
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 535996, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:296
void ad_trap_pendlong ()
{
	QCPP_ENTERF(11418, 4);
	// if (self.spawnflags & ad_PEND_SHORT) self.mdl = "progs/trap_pendshort.mdl";
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		QSETI(G->self, fld::mdl, 536003, QSTR(68647, "progs/trap_pendshort.mdl"));
		// else self.mdl = "progs/trap_pendlong.mdl";
	}
	else
	{
		QSETI(G->self, fld::mdl, 536006, QSTR(68648, "progs/trap_pendlong.mdl"));
		// precache_model (self.mdl);
	}
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// self.view_ofs = '0 0 -108'; // Offset bbox vectors (new model different location)
	QSETV3(G->self, fld::view_ofs, 536010, glm::vec3(0.0f, 0.0f, -108.0f));
	// self.oldorigin = '0 0 0'; // Entity is correct location
	QSETV3(G->self, fld::oldorigin, 536012, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.noise1 = "traps/pend_swing.wav";
	QSETI(G->self, fld::noise1, 536014, QSTR(68652, "traps/pend_swing.wav"));
	// self.noise2 = "traps/pend_hit.wav";
	QSETI(G->self, fld::noise2, 536016, QSTR(68653, "traps/pend_hit.wav"));
	// precache_sound (self.noise1);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise1));
	// precache_sound (self.noise2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->noise2));
	// self.ad_classtype = ad_CT_PENDULUM;
	QSETF(G->self, fld::ad_classtype, 536022, G->ad_CT_PENDULUM);
	// if (self.dmg == 0) self.dmg = 5; // Default touch damage
	if (E(G->self)->dmg == 0.0f)
	{
		QSETF(G->self, fld::dmg, 536027, 5.0f);
	}
	// if (self.dmg < 0) self.dmg = 0;  // Use -1 for no damage option
	if (E(G->self)->dmg < 0.0f)
	{
		QSETF(G->self, fld::dmg, 536032, 0.0f);
	}
	// if (self.wait <= 0) self.wait = 0; // Default starting delay
	if (E(G->self)->wait <= 0.0f)
	{
		QSETF(G->self, fld::wait, 536037, 0.0f);
	}
	// if (!self.waitmin) self.waitmin = 0.5; // Damage throttle
	if (!QI(E(G->self)->waitmin))
	{
		QSETF(G->self, fld::waitmin, 536041, 0.5f);
	}
	// self.state = ad_STATE_OFF;
	QSETF(G->self, fld::state, 536043, G->VR_ATT_DAGGER_);
	// if (self.targetname == "") {
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		// dprint("\b[PENDULUM]\b missing targetname, cannot be triggered!\n");
		QBUILTIN(qb::dprint, QSTR(68654, ".......... missing targetname, cannot be triggered!\n"));
	}
	// if (self.spawnflags & ad_PEND_XSWING) self.angles = '0 270 0';
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETV3(G->self, fld::angles, 536054, glm::vec3(0.0f, 270.0f, 0.0f));
		// else self.angles = '0 0 0';
	}
	else
	{
		QSETV3(G->self, fld::angles, 536057, glm::vec3(0.0f, 0.0f, 0.0f));
		// if (self.spawnflags & ad_PEND_REVERSE) self.ad_frame_override = ad_PEND_MAXFRAME;
	}
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		QSETF(G->self, fld::ad_frame_override, 536063, G->IID_EMPATHY_SHIELDS_);
		// else self.ad_frame_override = 0;
	}
	else
	{
		QSETF(G->self, fld::ad_frame_override, 536066, 0.0f);
		// self.frame = self.ad_frame_override;
	}
	QSETF(G->self, fld::frame, 536069, E(G->self)->ad_frame_override);
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 536074, G->ad_entity_state_use);
	}
	// self.ad_estate_on = ad_trap_pendulum_on;
	QSETI(G->self, fld::ad_estate_on, 536076, G->ad_trap_pendulum_on);
	// self.ad_estate_off = ad_trap_pendulum_off;
	QSETI(G->self, fld::ad_estate_off, 536078, G->ad_trap_pendulum_off);
	// self.ad_estate_use = ad_trap_pendulum_use;
	QSETI(G->self, fld::ad_estate_use, 536080, G->ad_trap_pendulum_use);
	// self.ad_estate_disable = ad_trap_pendulum_disable;
	QSETI(G->self, fld::ad_estate_disable, 536082, G->ad_trap_pendulum_disable);
	// self.touch = ad_trap_pendulum_touch;
	QSETI(G->self, fld::touch, 536084, G->ad_trap_pendulum_touch);
	// if (self.spawnflags & ad_ENT_STARTOFF) self.ad_estate_off();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QCALLD(E(G->self)->ad_estate_off);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_estate_on();
	QCALLD(E(G->self)->ad_estate_on);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:345
void ad_trap_pendlongx ()
{
	QCPP_ENTERF(11419, 5);
	// self.spawnflags = self.spawnflags | ad_PEND_XSWING;
	QSETF(G->self, fld::spawnflags, 536098, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:352
void ad_trap_pendshort ()
{
	QCPP_ENTERF(11420, 5);
	// self.spawnflags = self.spawnflags | ad_PEND_SHORT;
	QSETF(G->self, fld::spawnflags, 536104, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong();
	// }
	QCPP_LEAVE(); return;
}

// ad/ad_traps_pendulum.qc:359
void ad_trap_pendshortx ()
{
	QCPP_ENTERF(11421, 9);
	// self.spawnflags = self.spawnflags | ad_PEND_SHORT;
	QSETF(G->self, fld::spawnflags, 536110, (float)((int)E(G->self)->spawnflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
	// self.spawnflags = self.spawnflags | ad_PEND_XSWING;
	QSETF(G->self, fld::spawnflags, 536114, (float)((int)E(G->self)->spawnflags | (int)G->FL_MONSTER_));
	// ad_trap_pendlong();
	qc::ad_trap_pendlong();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_ad_pend_short ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_short (F(OFS_PARM0));
}
void ArraySet_ad_pend_short ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_pend_short (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_pend_Y ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_Y (F(OFS_PARM0));
}
void ArraySet_ad_pend_X ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_pend_X (F(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_pend_X ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_pend_X (F(OFS_PARM0));
}
void ad_pendulum_setuparray ()
{
	float *const qg = qcvm->globals;
	qc::ad_pendulum_setuparray ();
	QCPP_DONEG();
}
void ad_trap_pendsize ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendsize (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_pend_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_idle1 ();
	QCPP_DONEG();
}
void ad_pend_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_idle21 ();
	QCPP_DONEG();
}
void ad_pend_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing1 ();
	QCPP_DONEG();
}
void ad_pend_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing2 ();
	QCPP_DONEG();
}
void ad_pend_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing3 ();
	QCPP_DONEG();
}
void ad_pend_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing4 ();
	QCPP_DONEG();
}
void ad_pend_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing5 ();
	QCPP_DONEG();
}
void ad_pend_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing6 ();
	QCPP_DONEG();
}
void ad_pend_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing7 ();
	QCPP_DONEG();
}
void ad_pend_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing8 ();
	QCPP_DONEG();
}
void ad_pend_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing9 ();
	QCPP_DONEG();
}
void ad_pend_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing10 ();
	QCPP_DONEG();
}
void ad_pend_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing11 ();
	QCPP_DONEG();
}
void ad_pend_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing12 ();
	QCPP_DONEG();
}
void ad_pend_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing13 ();
	QCPP_DONEG();
}
void ad_pend_swing21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing21 ();
	QCPP_DONEG();
}
void ad_pend_swing22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing22 ();
	QCPP_DONEG();
}
void ad_pend_swing23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing23 ();
	QCPP_DONEG();
}
void ad_pend_swing24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing24 ();
	QCPP_DONEG();
}
void ad_pend_swing25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing25 ();
	QCPP_DONEG();
}
void ad_pend_swing26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing26 ();
	QCPP_DONEG();
}
void ad_pend_swing27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing27 ();
	QCPP_DONEG();
}
void ad_pend_swing28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing28 ();
	QCPP_DONEG();
}
void ad_pend_swing29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing29 ();
	QCPP_DONEG();
}
void ad_pend_swing30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing30 ();
	QCPP_DONEG();
}
void ad_pend_swing31 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing31 ();
	QCPP_DONEG();
}
void ad_pend_swing32 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing32 ();
	QCPP_DONEG();
}
void ad_pend_swing33 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pend_swing33 ();
	QCPP_DONEG();
}
void ad_trap_pendulum_touch ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_touch ();
	QCPP_DONEG();
}
void ad_trap_pendulum_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_fire ();
	QCPP_DONEG();
}
void ad_trap_pendulum_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_use ();
	QCPP_DONEG();
}
void ad_trap_pendulum_on ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_on ();
	QCPP_DONEG();
}
void ad_trap_pendulum_off ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_off ();
	QCPP_DONEG();
}
void ad_trap_pendulum_disable ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendulum_disable ();
	QCPP_DONEG();
}
void ad_trap_pendlong ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendlong ();
	QCPP_DONEG();
}
void ad_trap_pendlongx ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendlongx ();
	QCPP_DONEG();
}
void ad_trap_pendshort ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendshort ();
	QCPP_DONEG();
}
void ad_trap_pendshortx ()
{
	float *const qg = qcvm->globals;
	qc::ad_trap_pendshortx ();
	QCPP_DONEG();
}
} // namespace qct
