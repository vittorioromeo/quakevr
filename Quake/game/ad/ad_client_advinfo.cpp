// ad_client_advinfo.cpp -- the game code of QuakeC's ad/ad_client_advinfo.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int self = 28;
constexpr int ad_as_finalmonhp = 26919;
constexpr int ad_as_monlist = 26891;
constexpr int ad_as_monqty = 26890;
constexpr int ad_as_backammo = 26909;
constexpr int ad_as_cooponly = 26908;
constexpr int ad_as_nightonly = 26907;
constexpr int ad_as_monnocount = 26912;
constexpr int ad_as_mondelay = 26911;
constexpr int ad_as_zombiehp = 26918;
constexpr int ad_as_monzombie = 26910;
constexpr int ad_FALSE = 616;
constexpr int parm0 = 4;
constexpr int world = 30;
constexpr int ad_FL_MONSTER = 622;
constexpr int ad_TRUE = 617;
constexpr int ad_skill = 23898;
constexpr int ad_SKILL_NIGHTMARE = 633;
constexpr int coop = 36;
constexpr int ad_shellqty = 26848;
constexpr int ad_nailqty = 26858;
constexpr int ad_rockqty = 26868;
constexpr int ad_cellqty = 26878;
constexpr int ad_CG_ZOMBIE = 25099;
constexpr int ad_MON_CRUCIFIED = 618;
constexpr int ad_MON_SPAWN_DELAY = 623;
constexpr int parm1 = 7;
constexpr int ad_MAX_MONARRAY = 714;
constexpr int parm2 = 10;
constexpr int parm3 = 13;
constexpr int parm4 = 16;
constexpr int parm5 = 19;
constexpr int parm6 = 22;
constexpr int return_ = 1;
} // namespace g
namespace fld
{
constexpr int impulse = 68;
constexpr int owner = 95;
constexpr int state = 529;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int flags = 76;
constexpr int ad_nightmare = 3193;
constexpr int ad_cooponly = 3194;
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int ad_classgroup = 3227;
constexpr int spawnflags = 89;
constexpr int max_health = 79;
constexpr int ad_nomonstercount = 3531;
constexpr int ad_delaymonstercount = 3532;
constexpr int ad_bossflag = 3374;
constexpr int ad_reset_health = 3124;
constexpr int ad_classtype = 3226;
constexpr int classname = 28;
constexpr int count = 527;
constexpr int enemy = 75;
constexpr int cnt = 519;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int avelocity = 22;
constexpr int velocity = 16;
constexpr int view_ofs = 62;
constexpr int angles = 19;
constexpr int v_angle = 70;
constexpr int fixangle = 69;
constexpr int teleport_time = 80;
constexpr int weapon = 50;
constexpr int currentammo = 53;
constexpr int weaponmodel = 51;
constexpr int weaponframe = 52;
constexpr int button2 = 67;
constexpr int button1 = 66;
constexpr int button0 = 65;
constexpr int origin = 10;
constexpr int waitmin = 537;
constexpr int frame = 30;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int ftos = 23;
constexpr int spawn = 13;
constexpr int nextent = 41;
constexpr int vtos = 24;
constexpr int find = 17;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int ad_centerprint_msg3 = 9666;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_advinfo.qc:43
void ArraySet_ad_nailqty (float indexs___, float value___)
{
	QCPP_ENTERF(24967, 2);
	// float ad_shellqty[10], ad_nailqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_nailqty[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_nailqty[1] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_nailqty[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_nailqty[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_nailqty[4] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_nailqty[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_nailqty[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_nailqty[7] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_nailqty[8] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_nailqty[9] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:43
void ArraySet_ad_shellqty (float indexs___, float value___)
{
	QCPP_ENTERF(24968, 2);
	// float ad_shellqty[10], ad_nailqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_shellqty[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_shellqty[1] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_shellqty[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_shellqty[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_shellqty[4] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_shellqty[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_shellqty[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_shellqty[7] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_shellqty[8] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_shellqty[9] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:44
void ArraySet_ad_cellqty (float indexs___, float value___)
{
	QCPP_ENTERF(24969, 2);
	// float ad_rockqty[10], ad_cellqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_cellqty[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_cellqty[1] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_cellqty[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_cellqty[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_cellqty[4] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_cellqty[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_cellqty[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_cellqty[7] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_cellqty[8] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_cellqty[9] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:44
void ArraySet_ad_rockqty (float indexs___, float value___)
{
	QCPP_ENTERF(24970, 2);
	// float ad_rockqty[10], ad_cellqty[10];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 10.0f))
		{
			if (indexs___ < 6.0f)
			{
				if (indexs___ < 3.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_rockqty[0] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_rockqty[1] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 3.0f)
				{
					G->ad_rockqty[2] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 4.0f)
				{
					G->ad_rockqty[3] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 5.0f)
				{
					G->ad_rockqty[4] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				if (indexs___ < 6.0f)
				{
					G->ad_rockqty[5] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_rockqty[6] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 8.0f)
			{
				G->ad_rockqty[7] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 9.0f)
			{
				G->ad_rockqty[8] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 10.0f)
			{
				G->ad_rockqty[9] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1034
void ArraySet_ad_asmonent (float indexs___, int value___)
{
	QCPP_ENTERF(24971, 2);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								indexs___ = QF(value___);
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								// (a copy to itself)
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								I(l_ad_asmonent + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							I(l_ad_asmonent + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							I(l_ad_asmonent + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							I(l_ad_asmonent + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							I(l_ad_asmonent + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							I(l_ad_asmonent + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							I(l_ad_asmonent + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						I(l_ad_asmonent + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						I(l_ad_asmonent + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						I(l_ad_asmonent + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							I(l_ad_asmonent + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							I(l_ad_asmonent + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							I(l_ad_asmonent + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						I(l_ad_asmonent + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						I(l_ad_asmonent + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						I(l_ad_asmonent + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						I(l_ad_asmonent + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						I(l_ad_asmonent + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						I(l_ad_asmonent + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					I(l_ad_asmonent + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					I(l_ad_asmonent + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					I(l_ad_asmonent + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					I(l_ad_asmonent + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							I(l_ad_asmonent + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							I(l_ad_asmonent + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							I(l_ad_asmonent + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						I(l_ad_asmonent + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						I(l_ad_asmonent + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						I(l_ad_asmonent + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						I(l_ad_asmonent + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						I(l_ad_asmonent + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						I(l_ad_asmonent + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					I(l_ad_asmonent + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					I(l_ad_asmonent + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					I(l_ad_asmonent + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						I(l_ad_asmonent + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						I(l_ad_asmonent + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						I(l_ad_asmonent + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					I(l_ad_asmonent + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					I(l_ad_asmonent + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					I(l_ad_asmonent + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					I(l_ad_asmonent + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					I(l_ad_asmonent + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					I(l_ad_asmonent + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				I(l_ad_asmonent + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				I(l_ad_asmonent + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				I(l_ad_asmonent + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				I(l_ad_asmonent + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty (float indexs___, float value___)
{
	QCPP_ENTERF(24972, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonqty) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp (float indexs___, float value___)
{
	QCPP_ENTERF(24973, 2);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonhp) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1034
void ArrayGet_ad_asmonent (float __indexg)
{
	QCPP_ENTERF(24974, 2);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							F(OFS_RETURN) = __indexg; QCPP_LEAVE(); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonent + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonent + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonent + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonhp (float __indexg)
{
	QCPP_ENTERF(24975, 2);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonhp + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty (float __indexg)
{
	QCPP_ENTERF(24976, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonqty + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty_24977 (float indexs___, float value___)
{
	QCPP_ENTERF(24977, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonqty) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1034
void ArraySet_ad_asmonent_24978 (float indexs___, int value___)
{
	QCPP_ENTERF(24978, 2);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								indexs___ = QF(value___);
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								// (a copy to itself)
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								I(l_ad_asmonent + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							I(l_ad_asmonent + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							I(l_ad_asmonent + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							I(l_ad_asmonent + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							I(l_ad_asmonent + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							I(l_ad_asmonent + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							I(l_ad_asmonent + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						I(l_ad_asmonent + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						I(l_ad_asmonent + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						I(l_ad_asmonent + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							I(l_ad_asmonent + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							I(l_ad_asmonent + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							I(l_ad_asmonent + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						I(l_ad_asmonent + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						I(l_ad_asmonent + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						I(l_ad_asmonent + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						I(l_ad_asmonent + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						I(l_ad_asmonent + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						I(l_ad_asmonent + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					I(l_ad_asmonent + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					I(l_ad_asmonent + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					I(l_ad_asmonent + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					I(l_ad_asmonent + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							I(l_ad_asmonent + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							I(l_ad_asmonent + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							I(l_ad_asmonent + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						I(l_ad_asmonent + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						I(l_ad_asmonent + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						I(l_ad_asmonent + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						I(l_ad_asmonent + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						I(l_ad_asmonent + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						I(l_ad_asmonent + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					I(l_ad_asmonent + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					I(l_ad_asmonent + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					I(l_ad_asmonent + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						I(l_ad_asmonent + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						I(l_ad_asmonent + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						I(l_ad_asmonent + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					I(l_ad_asmonent + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					I(l_ad_asmonent + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					I(l_ad_asmonent + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					I(l_ad_asmonent + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					I(l_ad_asmonent + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					I(l_ad_asmonent + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				I(l_ad_asmonent + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				I(l_ad_asmonent + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				I(l_ad_asmonent + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				I(l_ad_asmonent + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonqty_24979 (float indexs___, float value___)
{
	QCPP_ENTERF(24979, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonqty) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonqty + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonqty + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonqty + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonqty + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonqty + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonqty + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonqty + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonqty + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonqty + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonqty + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonqty + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonqty + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonqty + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonqty + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonqty + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonqty + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonqty + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonqty + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonqty + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonqty + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonqty + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonqty + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonqty + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonqty + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonqty + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonqty + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonqty + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonqty + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonqty + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonqty + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonqty + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonqty + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonqty + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonqty + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonqty + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonqty + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonqty + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonqty + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonqty + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonqty + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonqty + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonqty + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonqty + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonqty + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonqty + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonqty + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonqty + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonqty + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonqty + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp_24980 (float indexs___, float value___)
{
	QCPP_ENTERF(24980, 2);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonhp) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1034
void ArrayGet_ad_asmonent_24981 (float __indexg)
{
	QCPP_ENTERF(24981, 2);
	constexpr int l_ad_asmonent = 77499;
	// local entity ad_asmonent[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							F(OFS_RETURN) = __indexg; QCPP_LEAVE(); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonent + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonent + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonent + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonent + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonent + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonent + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonent + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArraySet_ad_asmonhp_24982 (float indexs___, float value___)
{
	QCPP_ENTERF(24982, 2);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 50.0f))
		{
			if (indexs___ < 26.0f)
			{
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 7.0f)
					{
						if (indexs___ < 4.0f)
						{
							if (indexs___ < 1.0f)
							{
								F(l_ad_asmonhp) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 2.0f)
							{
								F(l_ad_asmonhp + 1) = value___;
								QCPP_LEAVE(); return;
							}
							if (indexs___ < 3.0f)
							{
								F(l_ad_asmonhp + 2) = value___;
								QCPP_LEAVE(); return;
							}
						}
						if (indexs___ < 4.0f)
						{
							F(l_ad_asmonhp + 3) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 5.0f)
						{
							F(l_ad_asmonhp + 4) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 6.0f)
						{
							F(l_ad_asmonhp + 5) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						if (indexs___ < 7.0f)
						{
							F(l_ad_asmonhp + 6) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 8.0f)
						{
							F(l_ad_asmonhp + 7) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 9.0f)
						{
							F(l_ad_asmonhp + 8) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 10.0f)
					{
						F(l_ad_asmonhp + 9) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 11.0f)
					{
						F(l_ad_asmonhp + 10) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 12.0f)
					{
						F(l_ad_asmonhp + 11) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 19.0f)
				{
					if (indexs___ < 16.0f)
					{
						if (indexs___ < 13.0f)
						{
							F(l_ad_asmonhp + 12) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 14.0f)
						{
							F(l_ad_asmonhp + 13) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 15.0f)
						{
							F(l_ad_asmonhp + 14) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 16.0f)
					{
						F(l_ad_asmonhp + 15) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 17.0f)
					{
						F(l_ad_asmonhp + 16) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 18.0f)
					{
						F(l_ad_asmonhp + 17) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					if (indexs___ < 19.0f)
					{
						F(l_ad_asmonhp + 18) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 20.0f)
					{
						F(l_ad_asmonhp + 19) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 21.0f)
					{
						F(l_ad_asmonhp + 20) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 22.0f)
				{
					F(l_ad_asmonhp + 21) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 23.0f)
				{
					F(l_ad_asmonhp + 22) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 24.0f)
				{
					F(l_ad_asmonhp + 23) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 25.0f)
				{
					F(l_ad_asmonhp + 24) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 38.0f)
			{
				if (indexs___ < 32.0f)
				{
					if (indexs___ < 29.0f)
					{
						if (indexs___ < 26.0f)
						{
							F(l_ad_asmonhp + 25) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 27.0f)
						{
							F(l_ad_asmonhp + 26) = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 28.0f)
						{
							F(l_ad_asmonhp + 27) = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 29.0f)
					{
						F(l_ad_asmonhp + 28) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 30.0f)
					{
						F(l_ad_asmonhp + 29) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 31.0f)
					{
						F(l_ad_asmonhp + 30) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					if (indexs___ < 32.0f)
					{
						F(l_ad_asmonhp + 31) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 33.0f)
					{
						F(l_ad_asmonhp + 32) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 34.0f)
					{
						F(l_ad_asmonhp + 33) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 35.0f)
				{
					F(l_ad_asmonhp + 34) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 36.0f)
				{
					F(l_ad_asmonhp + 35) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 37.0f)
				{
					F(l_ad_asmonhp + 36) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 44.0f)
			{
				if (indexs___ < 41.0f)
				{
					if (indexs___ < 38.0f)
					{
						F(l_ad_asmonhp + 37) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 39.0f)
					{
						F(l_ad_asmonhp + 38) = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 40.0f)
					{
						F(l_ad_asmonhp + 39) = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 41.0f)
				{
					F(l_ad_asmonhp + 40) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 42.0f)
				{
					F(l_ad_asmonhp + 41) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 43.0f)
				{
					F(l_ad_asmonhp + 42) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				if (indexs___ < 44.0f)
				{
					F(l_ad_asmonhp + 43) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 45.0f)
				{
					F(l_ad_asmonhp + 44) = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 46.0f)
				{
					F(l_ad_asmonhp + 45) = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 47.0f)
			{
				F(l_ad_asmonhp + 46) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 48.0f)
			{
				F(l_ad_asmonhp + 47) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 49.0f)
			{
				F(l_ad_asmonhp + 48) = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 50.0f)
			{
				F(l_ad_asmonhp + 49) = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty_24983 (float __indexg)
{
	QCPP_ENTERF(24983, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonqty + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonhp_24984 (float __indexg)
{
	QCPP_ENTERF(24984, 2);
	constexpr int l_ad_asmonhp = 77599;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonhp + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonhp + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonhp + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonhp + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonhp + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonhp + 49); return;
}

// ad/ad_client_advinfo.qc:1035
void ArrayGet_ad_asmonqty_24985 (float __indexg)
{
	QCPP_ENTERF(24985, 2);
	constexpr int l_ad_asmonqty = 77549;
	// local float ad_asmonqty[ad_MAX_MONARRAY], ad_asmonhp[ad_MAX_MONARRAY];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 26.0f)
		{
			if (__indexg < 13.0f)
			{
				if (__indexg < 7.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty); return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 1); return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG(l_ad_asmonqty + 2); return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 3); return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 4); return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 5); return;
					}
				}
				if (__indexg < 10.0f)
				{
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 6); return;
					}
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 7); return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 8); return;
					}
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 9); return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 10); return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 11); return;
				}
			}
			if (__indexg < 19.0f)
			{
				if (__indexg < 16.0f)
				{
					if (__indexg < 13.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 12); return;
					}
					if (__indexg < 14.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 13); return;
					}
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 14); return;
					}
				}
				if (__indexg < 16.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 15); return;
				}
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 16); return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 17); return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 18); return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 19); return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 20); return;
				}
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 21); return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 22); return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 23); return;
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 24); return;
			}
		}
		if (__indexg < 38.0f)
		{
			if (__indexg < 32.0f)
			{
				if (__indexg < 29.0f)
				{
					if (__indexg < 26.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 25); return;
					}
					if (__indexg < 27.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 26); return;
					}
					if (__indexg < 28.0f)
					{
						QCPP_RETURNG(l_ad_asmonqty + 27); return;
					}
				}
				if (__indexg < 29.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 28); return;
				}
				if (__indexg < 30.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 29); return;
				}
				if (__indexg < 31.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 30); return;
				}
			}
			if (__indexg < 35.0f)
			{
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 31); return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 32); return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 33); return;
				}
			}
			if (__indexg < 35.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 34); return;
			}
			if (__indexg < 36.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 35); return;
			}
			if (__indexg < 37.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 36); return;
			}
		}
		if (__indexg < 44.0f)
		{
			if (__indexg < 41.0f)
			{
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 37); return;
				}
				if (__indexg < 39.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 38); return;
				}
				if (__indexg < 40.0f)
				{
					QCPP_RETURNG(l_ad_asmonqty + 39); return;
				}
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 40); return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 41); return;
			}
			if (__indexg < 43.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 42); return;
			}
		}
		if (__indexg < 47.0f)
		{
			if (__indexg < 44.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 43); return;
			}
			if (__indexg < 45.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 44); return;
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG(l_ad_asmonqty + 45); return;
			}
		}
		if (__indexg < 47.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 46); return;
		}
		if (__indexg < 48.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 47); return;
		}
		if (__indexg < 49.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 48); return;
		}
		if (__indexg < 50.0f)
		{
			QCPP_RETURNG(l_ad_asmonqty + 49); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 50.0f));
	QCPP_RETURNG(l_ad_asmonqty + 49); return;
}


// ad/ad_client_advinfo.qc:65
void ad_zerofill_number (int ad_targ, float ad_ammoqty, int ad_zero10, int ad_zero100, int ad_zero1000, int ad_zero10000, int ad_zero100000)
{
	QCPP_ENTERF(10456, 4);
	// if (ad_ammoqty > 99999 && ad_zero100000 == "") ad_ammoqty = 99999;
	if ((ad_ammoqty > 99999.0f) && QCPP_SEQ(ad_zero100000, QSTR(53425, "")))
	{
		ad_ammoqty = 99999.0f;
	}
	// if (ad_ammoqty > 9999 && ad_zero10000 == "") ad_ammoqty = 9999;
	if ((ad_ammoqty > 9999.0f) && QCPP_SEQ(ad_zero10000, QSTR(53425, "")))
	{
		ad_ammoqty = 9999.0f;
	}
	// if (ad_ammoqty > 999 && ad_zero1000 == "") ad_ammoqty = 999;
	if ((ad_ammoqty > 999.0f) && QCPP_SEQ(ad_zero1000, QSTR(53425, "")))
	{
		ad_ammoqty = 999.0f;
	}
	// if (ad_ammoqty > 99 && ad_zero100 == "") ad_ammoqty = 99;
	if ((ad_ammoqty > 99.0f) && QCPP_SEQ(ad_zero100, QSTR(53425, "")))
	{
		ad_ammoqty = 99.0f;
	}
	// if (ad_ammoqty < 100000 && ad_zero100000 != "") sprint(ad_targ, ad_zero100000);
	if ((ad_ammoqty < 100000.0f) && QCPP_SNE(ad_zero100000, QSTR(53425, "")))
	{
		qc::sprint(ad_targ, ad_zero100000);
	}
	// if (ad_ammoqty < 10000 && ad_zero10000 != "") sprint(ad_targ, ad_zero10000);
	if ((ad_ammoqty < 10000.0f) && QCPP_SNE(ad_zero10000, QSTR(53425, "")))
	{
		qc::sprint(ad_targ, ad_zero10000);
	}
	// if (ad_ammoqty < 1000 && ad_zero1000 != "") sprint(ad_targ, ad_zero1000);
	if ((ad_ammoqty < 1000.0f) && QCPP_SNE(ad_zero1000, QSTR(53425, "")))
	{
		qc::sprint(ad_targ, ad_zero1000);
	}
	// if (ad_ammoqty < 100 && ad_zero100 != "") sprint(ad_targ, ad_zero100);
	if ((ad_ammoqty < 100.0f) && QCPP_SNE(ad_zero100, QSTR(53425, "")))
	{
		qc::sprint(ad_targ, ad_zero100);
	}
	// if (ad_ammoqty < 10 && ad_zero10 != "") sprint(ad_targ, ad_zero10);
	if ((ad_ammoqty < 10.0f) && QCPP_SNE(ad_zero10, QSTR(53425, "")))
	{
		qc::sprint(ad_targ, ad_zero10);
	}
	// sprint(ad_targ, ftos(ad_ammoqty));
	QBUILTIN(qb::ftos, ad_ammoqty);
	qc::sprint(ad_targ, QI(F(OFS_RETURN)));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:82
void ad_display_ammostats ()
{
	QCPP_ENTERF(10457, 1);
	float ad_statloop, t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 492273, 0.0f);
	// if (!ad_ammocontrol) ad_ammocontrol = spawn();
	if (!G->ad_ammocontrol)
	{
		G->ad_ammocontrol = QBUILTINI(qb::spawn);
	}
	// if (ad_ammocontrol.state == ad_AC_PHASE0) {
	if (E(G->ad_ammocontrol)->state == G->cVR_OffHand)
	{
		// ad_statloop = 0;
		ad_statloop = 0.0f;
		// while(ad_statloop < ad_MAX_AMMOARRAY) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(ad_statloop < G->MOVETYPE_BOUNCE_)) break;
			// ad_shellqty[ad_statloop] = ad_nailqty[ad_statloop] = 0;
			qc::ArraySet_ad_nailqty(ad_statloop, 0.0f);
			qc::ArraySet_ad_shellqty(ad_statloop, 0.0f);
			// ad_rockqty[ad_statloop] = ad_cellqty[ad_statloop] = 0;
			qc::ArraySet_ad_cellqty(ad_statloop, 0.0f);
			qc::ArraySet_ad_rockqty(ad_statloop, 0.0f);
			// ad_statloop = ad_statloop + 1;
			ad_statloop = ad_statloop + 1.0f;
		}
		// }
		// if (world.ammo_shells > ad_AMMO_MAXSHELLS) ad_shellqty[ad_AC_WORLDSPN] = ad_AMMO_MAXSHELLS;
		if (E(G->world)->ammo_shells > G->MAX_CHARMER_DISTANCE_)
		{
			G->ad_shellqty[7] = G->MAX_CHARMER_DISTANCE_;
			// else ad_shellqty[ad_AC_WORLDSPN] = world.ammo_shells;
		}
		else
		{
			G->ad_shellqty[7] = E(G->world)->ammo_shells;
			// if (world.ammo_nails > ad_AMMO_MAXNAILS) ad_nailqty[ad_AC_WORLDSPN] = ad_AMMO_MAXNAILS;
		}
		if (E(G->world)->ammo_nails > G->MAX_CHARMER_DISTANCE_)
		{
			G->ad_nailqty[7] = G->MAX_CHARMER_DISTANCE_;
			// else ad_nailqty[ad_AC_WORLDSPN] = world.ammo_nails;
		}
		else
		{
			G->ad_nailqty[7] = E(G->world)->ammo_nails;
			// if (world.ammo_rockets > ad_AMMO_MAXROCKETS) ad_rockqty[ad_AC_WORLDSPN] = ad_AMMO_MAXROCKETS;
		}
		if (E(G->world)->ammo_rockets > G->VR_SHOVE_MINSPEED_)
		{
			G->ad_rockqty[7] = G->VR_SHOVE_MINSPEED_;
			// else ad_rockqty[ad_AC_WORLDSPN] = world.ammo_rockets;
		}
		else
		{
			G->ad_rockqty[7] = E(G->world)->ammo_rockets;
			// if (world.ammo_cells > ad_AMMO_MAXCELLS) ad_cellqty[ad_AC_WORLDSPN] = ad_AMMO_MAXCELLS;
		}
		if (E(G->world)->ammo_cells > G->VR_SHOVE_MINSPEED_)
		{
			G->ad_cellqty[7] = G->VR_SHOVE_MINSPEED_;
			// else ad_cellqty[ad_AC_WORLDSPN] = world.ammo_cells;
		}
		else
		{
			G->ad_cellqty[7] = E(G->world)->ammo_cells;
			// ad_ammocontrol.owner = self;
		}
		QSETI(G->ad_ammocontrol, fld::owner, 492322, G->self);
		// ad_ammocontrol.state = ad_AC_PHASE1;
		QSETF(G->ad_ammocontrol, fld::state, 492324, G->TRUE_);
		// ad_ammocontrol.think = ad_ammostats_phase1;
		QSETI(G->ad_ammocontrol, fld::think, 492326, G->ad_ammostats_phase1);
		// ad_ammocontrol.nextthink = time + 0.1;
		QSETF(G->ad_ammocontrol, fld::nextthink, 492329, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:126
void ad_ammostats_phase1 ()
{
	QCPP_ENTERF(10458, 11);
	float ad_as_shadaxe, ad_as_windowmaker, ad_as_plasmagun, t0, t1;
	int ad_entlist;
	// ad_as_wpnqty = ad_as_shadaxe = ad_as_plasmagun = ad_as_windowmaker = 0;
	ad_as_windowmaker = 0.0f;
	ad_as_plasmagun = 0.0f;
	ad_as_shadaxe = 0.0f;
	G->ad_as_wpnqty = 0.0f;
	// ad_as_artsuit = ad_as_artpent = ad_as_artinv = ad_as_artquad = 0;
	G->ad_as_artquad = 0.0f;
	G->ad_as_artinv = 0.0f;
	G->ad_as_artpent = 0.0f;
	G->ad_as_artsuit = 0.0f;
	// sprint(self.owner, "\b[--  Ammo and Monster Statistics  --]\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67928, ".....................................\n"));
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
	// sprint(self.owner, "\bNo Type Ammo Weapon Name\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67929, "........................\n"));
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_WEAPON) {
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classgroup == G->VR_THROW_MISSILE_SPEED_;
		}
		if (t0 && t1)
		{
			// ad_as_wpnqty = ad_as_wpnqty + 1;
			G->ad_as_wpnqty = G->ad_as_wpnqty + 1.0f;
			// if (ad_entlist.ad_classtype == ad_CT_SHOTGUN || ad_entlist.ad_classtype == ad_CT_SUPER_SHOTGUN
			t0 = E(ad_entlist)->ad_classtype == G->ad_CT_SHOTGUN;
			if (!QI(t0))
			{
				t1 = E(ad_entlist)->ad_classtype == G->ad_CT_SUPER_SHOTGUN;
			}
			t0 = t0 || t1;
			// || ad_entlist.ad_classtype == ad_CT_UPGRADE_SSG) {
			if (!QI(t0))
			{
				t1 = E(ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_SSG;
			}
			if (t0 || t1)
			{
				// ad_shellqty[ad_AC_WEAPON] = ad_shellqty[ad_AC_WEAPON] + ad_entlist.aflag;
				G->ad_shellqty[5] = G->ad_shellqty[5] + E(ad_entlist)->aflag;
				// ad_shellqty[ad_AC_SHOTSTART] = ad_TRUE;
				G->ad_shellqty[8] = G->TRUE_;
				// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
				if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
				{
					// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " SHEL  ");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67930, " SHEL  "));
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
					qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
					// sprint(self.owner, "\n");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
					// if (ad_entlist.ad_classtype == ad_CT_UPGRADE_SSG) ad_as_windowmaker = ad_TRUE;
					if (E(ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_SSG)
					{
						ad_as_windowmaker = G->TRUE_;
					}
					// else if (ad_entlist.ad_classtype == ad_CT_NAILGUN || ad_entlist.ad_classtype == ad_CT_SUPER_NAILGUN) {
				}
			}
			else
			{
				if (E(ad_entlist)->ad_classtype == G->ad_CT_NAILGUN || E(ad_entlist)->ad_classtype == G->ad_CT_SUPER_NAILGUN)
				{
					// ad_nailqty[ad_AC_WEAPON] = ad_nailqty[ad_AC_WEAPON] + ad_entlist.aflag;
					G->ad_nailqty[5] = G->ad_nailqty[5] + E(ad_entlist)->aflag;
					// ad_nailqty[ad_AC_SHOTSTART] = ad_TRUE;
					G->ad_nailqty[8] = G->TRUE_;
					// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
					if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
					{
						// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
						qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
						// sprint(self.owner, " NAIL  ");
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67931, " NAIL  "));
						// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
						qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
						// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
						qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
						// sprint(self.owner, "\n");
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
					}
					// else if (ad_entlist.ad_classtype == ad_CT_GRENADE_LAUNCHER || ad_entlist.ad_classtype == ad_CT_ROCKET_LAUNCHER) {
				}
				else
				{
					if (E(ad_entlist)->ad_classtype == G->ad_CT_GRENADE_LAUNCHER || E(ad_entlist)->ad_classtype == G->ad_CT_ROCKET_LAUNCHER)
					{
						// ad_rockqty[ad_AC_WEAPON] = ad_rockqty[ad_AC_WEAPON] + ad_entlist.aflag;
						G->ad_rockqty[5] = G->ad_rockqty[5] + E(ad_entlist)->aflag;
						// ad_rockqty[ad_AC_SHOTSTART] = ad_TRUE;
						G->ad_rockqty[8] = G->TRUE_;
						// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
						if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
						{
							// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " ROCK  ");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67932, " ROCK  "));
							// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
							qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
							// sprint(self.owner, "\n");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
						}
						// else if (ad_entlist.ad_classtype == ad_CT_LIGHTNING || ad_entlist.ad_classtype == ad_CT_UPGRADE_LG) {
					}
					else
					{
						if (E(ad_entlist)->ad_classtype == G->ad_CT_LIGHTNING || E(ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_LG)
						{
							// ad_cellqty[ad_AC_WEAPON] = ad_cellqty[ad_AC_WEAPON] + ad_entlist.aflag;
							G->ad_cellqty[5] = G->ad_cellqty[5] + E(ad_entlist)->aflag;
							// ad_cellqty[ad_AC_SHOTSTART] = ad_TRUE;
							G->ad_cellqty[8] = G->TRUE_;
							// if (ad_as_wpnqty <= ad_MAX_WPNDISP) {
							if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
							{
								// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
								qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
								// sprint(self.owner, " CELL  ");
								qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67933, " CELL  "));
								// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
								qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
								// sprint(self.owner, " "); sprint(self.owner, ad_entlist.netname);
								qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
								qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
								// sprint(self.owner, "\n");
								qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
								// if (ad_entlist.ad_classtype == ad_CT_UPGRADE_LG) ad_as_plasmagun = ad_TRUE;
								if (E(ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_LG)
								{
									ad_as_plasmagun = G->TRUE_;
								}
								// else if (ad_entlist.ad_classtype == ad_CT_UPGRADE_AXE && ad_as_wpnqty <= ad_MAX_WPNDISP) {
							}
						}
						else if ((E(ad_entlist)->ad_classtype == G->ad_CT_UPGRADE_AXE) && (G->ad_as_wpnqty <= G->IID_ROCKETS_))
						{
							// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, "   --   -- Shadow Axe\n");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67934, "   --   -- Shadow Axe\n"));
							// ad_as_shadaxe = ad_TRUE;
							ad_as_shadaxe = G->TRUE_;
							// else {
							// if (ad_as_wpnqty <= ad_MAX_WPNDISP)
						}
						else
						{
							if (G->ad_as_wpnqty <= G->IID_ROCKETS_)
							{
								// ad_zerofill_number(self.owner, ad_as_wpnqty, "0", "", "", "", "");
								qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_wpnqty, QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							}
							// sprint(self.owner, "   --   -- Unknown Weapon\n");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67935, "   --   -- Unknown Weapon\n"));
							// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_ARTIFACT) {
						}
					}
				}
			}
		}
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classgroup == G->VR_BUZZ_FLING_;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.ad_classtype == ad_CT_ARTSUIT)
			if (E(ad_entlist)->ad_classtype == G->ad_CT_ARTSUIT)
			{
				// ad_as_artsuit = ad_as_artsuit + 1;
				G->ad_as_artsuit = G->ad_as_artsuit + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTPENT)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_ARTPENT)
			{
				// ad_as_artpent = ad_as_artpent + 1;
				G->ad_as_artpent = G->ad_as_artpent + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTINVS)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_ARTINVS)
			{
				// ad_as_artinv = ad_as_artinv + 1;
				G->ad_as_artinv = G->ad_as_artinv + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARTQUAD)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_ARTQUAD)
			{
				// ad_as_artquad = ad_as_artquad + 1;
				G->ad_as_artquad = G->ad_as_artquad + 1.0f;
			}
			// ad_entlist = nextent(ad_entlist);
		}
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// if (ad_as_wpnqty == 0) sprint(self.owner, "NO weapon pickups found!\n");
	if (G->ad_as_wpnqty == 0.0f)
	{
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67936, "NO weapon pickups found!\n"));
	}
	// if (ad_as_wpnqty > ad_MAX_WPNDISP) {
	if (G->ad_as_wpnqty > G->IID_ROCKETS_)
	{
		// sprint(self.owner, " * Found ("); sprint(self.owner, ftos(ad_as_wpnqty));
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67937, " * Found ("));
		QBUILTIN(qb::ftos, G->ad_as_wpnqty);
		qc::sprint(QI(QF(E(G->self)->owner)), QI(F(OFS_RETURN)));
		// sprint(self.owner, ") showing ("); sprint(self.owner, ftos(ad_MAX_WPNDISP));
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67938, ") showing ("));
		QBUILTIN(qb::ftos, G->IID_ROCKETS_);
		qc::sprint(QI(QF(E(G->self)->owner)), QI(F(OFS_RETURN)));
		// sprint(self.owner, ") only!\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67939, ") only!\n"));
	}
	// if (ad_as_shadaxe || ad_as_plasmagun || ad_as_windowmaker)
	if ((ad_as_shadaxe || ad_as_plasmagun) || ad_as_windowmaker)
	{
		// sprint(self.owner, " * Alt weapons exist to kill zombies!\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67940, " * Alt weapons exist to kill zombies!\n"));
	}
	// ad_ammocontrol.state = ad_AC_PHASE2;
	QSETF(G->ad_ammocontrol, fld::state, 492633, G->VR_ATT_DAGGER_);
	// ad_ammocontrol.think = ad_ammostats_phase2;
	QSETI(G->ad_ammocontrol, fld::think, 492635, G->ad_ammostats_phase2);
	// ad_ammocontrol.nextthink = time + 0.1;
	QSETF(G->ad_ammocontrol, fld::nextthink, 492638, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:259
void ad_ammostats_phase2 ()
{
	QCPP_ENTERF(10459, 5);
	float ad_mixedval, t0, t1;
	int ad_entlist;
	// ad_as_wpnqty = ad_as_backammo = 0;
	G->ad_as_backammo = 0.0f;
	G->ad_as_wpnqty = 0.0f;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
	// sprint(self.owner, "\b No Type  Qty L X R Ammo Name\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67941, ".............................\n"));
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_AMMOITEM) {
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classgroup == G->MAX_CHARMER_DISTANCE_;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.ad_classtype == ad_CT_AMMOSHELLS) {
			if (E(ad_entlist)->ad_classtype == G->ad_CT_AMMOSHELLS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_shellqty[ad_AC_AMMOQTY] = ad_shellqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_shellqty[0] = G->ad_shellqty[0] + E(ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_shellqty[ad_AC_LARGEBOX] = ad_shellqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_shellqty[2] = G->ad_shellqty[2] + 1.0f;
					// else ad_shellqty[ad_AC_SMALLBOX] = ad_shellqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_shellqty[1] = G->ad_shellqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = E(ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_shellqty[ad_AC_RESPAWN] = ad_shellqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_shellqty[3] = G->ad_shellqty[3] + E(ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_ammoqty, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " SHELL ");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67942, " SHELL "));
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_A_LID) sprint(self.owner, " Y");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67944, " Y "));
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67773, " - "));
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
					// sprint(self.owner, "\n");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMONAILS) {
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_AMMONAILS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_nailqty[ad_AC_AMMOQTY] = ad_nailqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_nailqty[0] = G->ad_nailqty[0] + E(ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_nailqty[ad_AC_LARGEBOX] = ad_nailqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_nailqty[2] = G->ad_nailqty[2] + 1.0f;
					// else ad_nailqty[ad_AC_SMALLBOX] = ad_nailqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_nailqty[1] = G->ad_nailqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = E(ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_nailqty[ad_AC_RESPAWN] = ad_nailqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_nailqty[3] = G->ad_nailqty[3] + E(ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_ammoqty, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " NAIL  ");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67931, " NAIL  "));
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_A_LID) sprint(self.owner, " Y");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67944, " Y "));
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67773, " - "));
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
					// sprint(self.owner, "\n");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOROCKETS) {
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_AMMOROCKETS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_rockqty[ad_AC_AMMOQTY] = ad_rockqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_rockqty[0] = G->ad_rockqty[0] + E(ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_rockqty[ad_AC_LARGEBOX] = ad_rockqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_rockqty[2] = G->ad_rockqty[2] + 1.0f;
					// else ad_rockqty[ad_AC_SMALLBOX] = ad_rockqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_rockqty[1] = G->ad_rockqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = E(ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_rockqty[ad_AC_RESPAWN] = ad_rockqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_rockqty[3] = G->ad_rockqty[3] + E(ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_ammoqty, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " ROCKT ");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67945, " ROCKT "));
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.ad_frame_box != 0) sprint(self.owner, " Y");
					}
					if (E(ad_entlist)->ad_frame_box != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67944, " Y "));
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67773, " - "));
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
					// sprint(self.owner, "\n");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOCELLS) {
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_AMMOCELLS)
			{
				// ad_as_ammoqty = ad_as_ammoqty + 1;
				G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
				// ad_cellqty[ad_AC_AMMOQTY] = ad_cellqty[ad_AC_AMMOQTY] + ad_entlist.aflag;
				G->ad_cellqty[0] = G->ad_cellqty[0] + E(ad_entlist)->aflag;
				// if (ad_entlist.spawnflags & ad_A_LARGE) ad_cellqty[ad_AC_LARGEBOX] = ad_cellqty[ad_AC_LARGEBOX] + 1;
				if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
				{
					G->ad_cellqty[2] = G->ad_cellqty[2] + 1.0f;
					// else ad_cellqty[ad_AC_SMALLBOX] = ad_cellqty[ad_AC_SMALLBOX] + 1;
				}
				else
				{
					G->ad_cellqty[1] = G->ad_cellqty[1] + 1.0f;
					// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN || ad_entlist.use == ad_SUB_regen)
				}
				t0 = (float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
				t1 = t0 != 0.0f;
				if (!QI(t1))
				{
					t1 = E(ad_entlist)->use == G->ad_SUB_regen;
				}
				if (t0 || t1)
				{
					// ad_cellqty[ad_AC_RESPAWN] = ad_cellqty[ad_AC_RESPAWN] + ad_entlist.aflag;
					G->ad_cellqty[3] = G->ad_cellqty[3] + E(ad_entlist)->aflag;
				}
				// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
				if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_ammoqty, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self.owner, " CELL  ");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67933, " CELL  "));
					// ad_zerofill_number(self.owner, ad_entlist.aflag, "0", " ", "", "", "");
					qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->aflag, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self.owner, " Y");
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.ad_frame_box != 0) sprint(self.owner, " Y");
					}
					if (E(ad_entlist)->ad_frame_box != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67943, " Y"));
						// else sprint(self.owner, " -");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67068, " -"));
						// if (ad_entlist.spawnflags & ad_ITEM_RESPAWN) sprint(self.owner, " Y ");
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67944, " Y "));
						// else sprint(self.owner, " - ");
					}
					else
					{
						qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67773, " - "));
						// sprint(self.owner, ad_entlist.netname);
					}
					qc::sprint(QI(QF(E(G->self)->owner)), QI(QF(E(ad_entlist)->netname)));
					// sprint(self.owner, "\n");
					qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
				}
				// else if (ad_entlist.ad_classtype == ad_CT_AMMOITEMPACK && ad_entlist.count == 0) {
			}
			else
			{
				t0 = E(ad_entlist)->ad_classtype == G->ad_CT_AMMOITEMPACK;
				if (QI(t0))
				{
					t1 = E(ad_entlist)->count == 0.0f;
				}
				if (t0 && t1)
				{
					// ad_mixedval = 0;
					ad_mixedval = 0.0f;
					// if (ad_entlist.ammo_shells > 0) ad_mixedval = ad_mixedval + 1;
					if (E(ad_entlist)->ammo_shells > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_nails > 0) ad_mixedval = ad_mixedval + 1;
					if (E(ad_entlist)->ammo_nails > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_rockets > 0) ad_mixedval = ad_mixedval + 1;
					if (E(ad_entlist)->ammo_rockets > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_entlist.ammo_cells > 0) ad_mixedval = ad_mixedval + 1;
					if (E(ad_entlist)->ammo_cells > 0.0f)
					{
						ad_mixedval = ad_mixedval + 1.0f;
					}
					// if (ad_mixedval > 0) {
					if (ad_mixedval > 0.0f)
					{
						// ad_as_ammoqty = ad_as_ammoqty + 1;
						G->ad_as_ammoqty = G->ad_as_ammoqty + 1.0f;
						// ad_as_backammo = ad_TRUE;
						G->ad_as_backammo = G->TRUE_;
						// ad_shellqty[ad_AC_BACKPACK]= ad_shellqty[ad_AC_BACKPACK]+ ad_entlist.ammo_shells;
						G->ad_shellqty[4] = G->ad_shellqty[4] + E(ad_entlist)->ammo_shells;
						// ad_nailqty[ad_AC_BACKPACK] = ad_nailqty[ad_AC_BACKPACK] + ad_entlist.ammo_nails;
						G->ad_nailqty[4] = G->ad_nailqty[4] + E(ad_entlist)->ammo_nails;
						// ad_rockqty[ad_AC_BACKPACK] = ad_rockqty[ad_AC_BACKPACK] + ad_entlist.ammo_rockets;
						G->ad_rockqty[4] = G->ad_rockqty[4] + E(ad_entlist)->ammo_rockets;
						// ad_cellqty[ad_AC_BACKPACK] = ad_cellqty[ad_AC_BACKPACK] + ad_entlist.ammo_cells;
						G->ad_cellqty[4] = G->ad_cellqty[4] + E(ad_entlist)->ammo_cells;
						// if (ad_as_ammoqty <= ad_MAX_AMMODISP) {
						if (G->ad_as_ammoqty <= G->GH_HOLD_SPEED_)
						{
							// ad_zerofill_number(self.owner, ad_as_ammoqty, "0", "0", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_ammoqty, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " BACKP S=");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67946, " BACKP S="));
							// ad_zerofill_number(self.owner, ad_entlist.ammo_shells, "0", "0", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->ammo_shells, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " N=");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67598, " N="));
							// ad_zerofill_number(self.owner, ad_entlist.ammo_nails, "0", "0", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->ammo_nails, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " R=");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67599, " R="));
							// ad_zerofill_number(self.owner, ad_entlist.ammo_rockets, "0", "0", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->ammo_rockets, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, " C=");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67600, " C="));
							// ad_zerofill_number(self.owner, ad_entlist.ammo_cells, "0", "0", "", "", "");
							qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(ad_entlist)->ammo_cells, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
							// sprint(self.owner, "\n");
							qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
						}
						// ad_entlist = nextent(ad_entlist);
					}
				}
			}
		}
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// if (ad_as_ammoqty == 0) {
	if (G->ad_as_ammoqty == 0.0f)
	{
		// sprint(self.owner, "--------------------------------------\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
		// sprint(self.owner, "\b[ERROR]\b No Ammo ITEMS found!\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67947, "....... No Ammo ITEMS found!\n"));
		// sprint(self.owner, " * Cannot create Ammo & Monster Stats!\n\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67948, " * Cannot create Ammo & Monster Stats!\n\n"));
		// ad_ammocontrol.state = ad_AC_PHASE0;
		QSETF(G->ad_ammocontrol, fld::state, 493103, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (ad_as_ammoqty > ad_MAX_AMMODISP) {
	if (G->ad_as_ammoqty > G->GH_HOLD_SPEED_)
	{
		// sprint(self.owner, " * Found ("); sprint(self.owner, ftos(ad_as_ammoqty));
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67937, " * Found ("));
		QBUILTIN(qb::ftos, G->ad_as_ammoqty);
		qc::sprint(QI(QF(E(G->self)->owner)), QI(F(OFS_RETURN)));
		// sprint(self.owner, ") showing ("); sprint(self.owner, ftos(ad_MAX_AMMODISP));
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67938, ") showing ("));
		QBUILTIN(qb::ftos, G->GH_HOLD_SPEED_);
		qc::sprint(QI(QF(E(G->self)->owner)), QI(F(OFS_RETURN)));
		// sprint(self.owner, ") only\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67949, ") only\n"));
	}
	// ad_ammocontrol.state = ad_AC_PHASE3;
	QSETF(G->ad_ammocontrol, fld::state, 493127, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// ad_ammocontrol.think = ad_ammostats_phase3;
	QSETI(G->ad_ammocontrol, fld::think, 493129, G->ad_ammostats_phase3);
	// ad_ammocontrol.nextthink = time + 0.1;
	QSETF(G->ad_ammocontrol, fld::nextthink, 493132, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:452
void ad_ammostats_monsummary (int ad_targ)
{
	QCPP_ENTERF(10460, 3);
	// sprint(ad_targ,   "======================================\n");
	qc::sprint(ad_targ, QSTR(67950, "======================================\n"));
	// sprint(ad_targ, "\bMonstrs Qty NoC Dly +NM +CO Zomb    HP\b\n");
	qc::sprint(ad_targ, QSTR(67951, "......................................\n"));
	// sprint(ad_targ, "Total   ");
	qc::sprint(ad_targ, QSTR(67952, "Total   "));
	// ad_zerofill_number(ad_targ, ad_as_monqty, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_monqty, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_monnocount, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_monnocount, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_mondelay, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_mondelay, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_nightonly, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_nightonly, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_cooponly, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_cooponly, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_monzombie, " ", " ", "", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_monzombie, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, " ");
	qc::sprint(ad_targ, QSTR(53739, " "));
	// ad_zerofill_number(ad_targ, ad_as_finalmonhp, "0", "0", " ", " ", " ");
	qc::ad_zerofill_number(ad_targ, G->ad_as_finalmonhp, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
	// sprint(ad_targ, "\n");
	qc::sprint(ad_targ, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:479
void ad_ammostats_artsummary (int ad_targ)
{
	QCPP_ENTERF(10461, 3);
	float ad_artqty;
	// sprint(ad_targ,   "--------------------------------------\n");
	qc::sprint(ad_targ, QSTR(67122, "--------------------------------------\n"));
	// sprint(ad_targ, "\bArtifact Suit  Pent  InvR  Quad  Total\b\n");
	qc::sprint(ad_targ, QSTR(67953, "......................................\n"));
	// ad_artqty = ad_as_artsuit + ad_as_artpent + ad_as_artinv + ad_as_artquad;
	ad_artqty = ((G->ad_as_artsuit + G->ad_as_artpent) + G->ad_as_artinv) + G->ad_as_artquad;
	// sprint(ad_targ, "Totals   ");
	qc::sprint(ad_targ, QSTR(67954, "Totals   "));
	// ad_zerofill_number(ad_targ, ad_as_artsuit, " ", " ", " ", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_artsuit, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, "  ");
	qc::sprint(ad_targ, QSTR(67955, "  "));
	// ad_zerofill_number(ad_targ, ad_as_artpent, " ", " ", " ", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_artpent, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, "  ");
	qc::sprint(ad_targ, QSTR(67955, "  "));
	// ad_zerofill_number(ad_targ, ad_as_artinv, " ", " ", " ", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_artinv, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, "  ");
	qc::sprint(ad_targ, QSTR(67955, "  "));
	// ad_zerofill_number(ad_targ, ad_as_artquad, " ", " ", " ", "", "");
	qc::ad_zerofill_number(ad_targ, G->ad_as_artquad, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, "   ");
	qc::sprint(ad_targ, QSTR(67956, "   "));
	// ad_zerofill_number(ad_targ, ad_artqty, " ", " ", " ", "", "");
	qc::ad_zerofill_number(ad_targ, ad_artqty, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(ad_targ, "\n");
	qc::sprint(ad_targ, QSTR(53510, "\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:504
void ad_ammostats_phase3 ()
{
	QCPP_ENTERF(10462, 11);
	float t0, t1;
	int ad_entlist;
	// ad_as_monqty = ad_as_monlist = ad_as_finalmonhp = ad_as_zombiehp = 0;
	G->ad_as_zombiehp = 0.0f;
	G->ad_as_finalmonhp = 0.0f;
	G->ad_as_monlist = 0.0f;
	G->ad_as_monqty = 0.0f;
	// ad_as_nightonly = ad_as_cooponly = 0;
	G->ad_as_cooponly = 0.0f;
	G->ad_as_nightonly = 0.0f;
	// ad_as_monzombie = ad_as_mondelay = ad_as_monnocount = 0;
	G->ad_as_monnocount = 0.0f;
	G->ad_as_mondelay = 0.0f;
	G->ad_as_monzombie = 0.0f;
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// if (ad_entlist.flags & ad_FL_MONSTER) {
		if ((float)((int)E(ad_entlist)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// if (ad_entlist.ad_nightmare == ad_TRUE)
			if (E(ad_entlist)->ad_nightmare == G->TRUE_)
			{
				// ad_as_nightonly = ad_as_nightonly + 1;
				G->ad_as_nightonly = G->ad_as_nightonly + 1.0f;
			}
			// if (ad_entlist.ad_cooponly == ad_TRUE)
			if (E(ad_entlist)->ad_cooponly == G->TRUE_)
			{
				// ad_as_cooponly = ad_as_cooponly + 1;
				G->ad_as_cooponly = G->ad_as_cooponly + 1.0f;
			}
			// if (ad_entlist.ad_nightmare && ad_skill != ad_SKILL_NIGHTMARE) {
			t0 = E(ad_entlist)->ad_nightmare;
			if (t0 && (G->ad_skill != G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
			{
				// else if (ad_entlist.ad_cooponly && coop == ad_FALSE) {
			}
			else
			{
				t0 = E(ad_entlist)->ad_cooponly;
				t1 = G->coop == G->cVR_OffHand;
				if (t0 && t1)
				{
					// else {
					// ad_as_monqty = ad_as_monqty + 1;
				}
				else
				{
					G->ad_as_monqty = G->ad_as_monqty + 1.0f;
					// ad_shellqty[ad_AC_MONSTER]= ad_shellqty[ad_AC_MONSTER]+ ad_entlist.ammo_shells;
					G->ad_shellqty[6] = G->ad_shellqty[6] + E(ad_entlist)->ammo_shells;
					// ad_nailqty[ad_AC_MONSTER] = ad_nailqty[ad_AC_MONSTER] + ad_entlist.ammo_nails;
					G->ad_nailqty[6] = G->ad_nailqty[6] + E(ad_entlist)->ammo_nails;
					// ad_rockqty[ad_AC_MONSTER] = ad_rockqty[ad_AC_MONSTER] + ad_entlist.ammo_rockets;
					G->ad_rockqty[6] = G->ad_rockqty[6] + E(ad_entlist)->ammo_rockets;
					// ad_cellqty[ad_AC_MONSTER] = ad_cellqty[ad_AC_MONSTER] + ad_entlist.ammo_cells;
					G->ad_cellqty[6] = G->ad_cellqty[6] + E(ad_entlist)->ammo_cells;
					// if (ad_entlist.ad_classgroup == ad_CG_ZOMBIE) {
					if (E(ad_entlist)->ad_classgroup == G->ad_CG_ZOMBIE)
					{
						// if (!(ad_entlist.spawnflags & ad_MON_CRUCIFIED)) {
						if (!QI((float)((int)E(ad_entlist)->spawnflags & (int)G->VR_ATT_DAGGER_)))
						{
							// ad_as_monzombie = ad_as_monzombie + 1;
							G->ad_as_monzombie = G->ad_as_monzombie + 1.0f;
							// ad_as_zombiehp = ad_as_zombiehp + ad_entlist.max_health;
							G->ad_as_zombiehp = G->ad_as_zombiehp + E(ad_entlist)->max_health;
						}
						// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY)
					}
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						// ad_as_mondelay = ad_as_mondelay + 1;
						G->ad_as_mondelay = G->ad_as_mondelay + 1.0f;
					}
					// if (ad_entlist.ad_nomonstercount > 0 || ad_entlist.ad_delaymonstercount > 0)
					t0 = E(ad_entlist)->ad_nomonstercount > 0.0f;
					if (!QI(t0))
					{
						t1 = E(ad_entlist)->ad_delaymonstercount > 0.0f;
					}
					if (t0 || t1)
					{
						// ad_as_monnocount = ad_as_monnocount + 1;
						G->ad_as_monnocount = G->ad_as_monnocount + 1.0f;
					}
					// if (ad_entlist.max_health > 0 && !ad_entlist.ad_bossflag) {
					t0 = E(ad_entlist)->max_health > 0.0f;
					if (QI(t0))
					{
						t1 = !E(ad_entlist)->ad_bossflag;
					}
					if (t0 && t1)
					{
						// if (ad_entlist.ad_reset_health > 0)
						if (E(ad_entlist)->ad_reset_health > 0.0f)
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.ad_reset_health;
							G->ad_as_finalmonhp = G->ad_as_finalmonhp + E(ad_entlist)->ad_reset_health;
							// else if (ad_entlist.max_health < 9999) {
						}
						else if (E(ad_entlist)->max_health < 9999.0f)
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.max_health;
							G->ad_as_finalmonhp = G->ad_as_finalmonhp + E(ad_entlist)->max_health;
						}
						// ad_entlist = nextent(ad_entlist);
					}
				}
			}
		}
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// if (ad_as_monqty == 0) {
	if (G->ad_as_monqty == 0.0f)
	{
		// sprint(self.owner, "--------------------------------------\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
		// sprint(self.owner, "\b[ERROR]\b Missing any MONSTERS!\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67957, "....... Missing any MONSTERS!\n"));
		// sprint(self.owner, " * Cannot create Ammo & Monster Stats!\n\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67948, " * Cannot create Ammo & Monster Stats!\n\n"));
		// ad_ammocontrol.state = ad_AC_PHASE0;
		QSETF(G->ad_ammocontrol, fld::state, 493391, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_ammostats_monsummary(self.owner);
	qc::ad_ammostats_monsummary(QI(QF(E(G->self)->owner)));
	// ad_ammostats_artsummary(self.owner);
	qc::ad_ammostats_artsummary(QI(QF(E(G->self)->owner)));
	// ad_ammocontrol.state = ad_AC_PHASE4;
	QSETF(G->ad_ammocontrol, fld::state, 493398, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_ammocontrol.think = ad_ammostats_phase4;
	QSETI(G->ad_ammocontrol, fld::think, 493400, G->ad_ammostats_phase4);
	// ad_ammocontrol.nextthink = time + 0.1;
	QSETF(G->ad_ammocontrol, fld::nextthink, 493403, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:597
void ad_ammostats_phase4 ()
{
	QCPP_ENTERF(10463, 17);
	float t0, t1;
	int ad_entlist;
	// ad_as_armgrnqty = ad_as_armyelqty = ad_as_armredqty = ad_as_armhpqty = 0;
	G->ad_as_armhpqty = 0.0f;
	G->ad_as_armredqty = 0.0f;
	G->ad_as_armyelqty = 0.0f;
	G->ad_as_armgrnqty = 0.0f;
	// ad_as_hp15qty = ad_as_hp25qty = ad_as_hp100qty = ad_as_hpqty = ad_as_hpsec = 0;
	G->ad_as_hpsec = 0.0f;
	G->ad_as_hpqty = 0.0f;
	G->ad_as_hp100qty = 0.0f;
	G->ad_as_hp25qty = 0.0f;
	G->ad_as_hp15qty = 0.0f;
	// ad_as_backgrnqty = ad_as_backyelqty = ad_as_backredqty = 0;
	G->ad_as_backredqty = 0.0f;
	G->ad_as_backyelqty = 0.0f;
	G->ad_as_backgrnqty = 0.0f;
	// ad_as_backarmqty = ad_as_backarmsec = ad_as_hpfinal = 0;
	G->ad_as_hpfinal = 0.0f;
	G->ad_as_backarmsec = 0.0f;
	G->ad_as_backarmqty = 0.0f;
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_HEALTH) {
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classgroup == G->VR_SHOVE_MINSPEED_;
		}
		if (t0 && t1)
		{
			// ad_as_hpqty = ad_as_hpqty + ad_entlist.healamount;
			G->ad_as_hpqty = G->ad_as_hpqty + E(ad_entlist)->healamount;
			// if (ad_entlist.ad_classtype == ad_CT_HEALROT)
			if (E(ad_entlist)->ad_classtype == G->ad_CT_HEALROT)
			{
				// ad_as_hp15qty = ad_as_hp15qty + 1;
				G->ad_as_hp15qty = G->ad_as_hp15qty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_HEALNORM)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_HEALNORM)
			{
				// ad_as_hp25qty = ad_as_hp25qty + 1;
				G->ad_as_hp25qty = G->ad_as_hp25qty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_HEALMEGA)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_HEALMEGA)
			{
				// ad_as_hp100qty = ad_as_hp100qty + 1;
				G->ad_as_hp100qty = G->ad_as_hp100qty + 1.0f;
			}
			// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classgroup == ad_CG_ARMOR) {
		}
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classgroup == G->ad_CG_ARMOR;
		}
		if (t0 && t1)
		{
			// ad_as_armhpqty = ad_as_armhpqty + ad_entlist.armorvalue;
			G->ad_as_armhpqty = G->ad_as_armhpqty + E(ad_entlist)->armorvalue;
			// if (ad_entlist.ad_classtype == ad_CT_ARMOR1)
			if (E(ad_entlist)->ad_classtype == G->ad_CT_ARMOR1)
			{
				// ad_as_armgrnqty = ad_as_armgrnqty + 1;
				G->ad_as_armgrnqty = G->ad_as_armgrnqty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARMOR2)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_ARMOR2)
			{
				// ad_as_armyelqty = ad_as_armyelqty + 1;
				G->ad_as_armyelqty = G->ad_as_armyelqty + 1.0f;
				// else if (ad_entlist.ad_classtype == ad_CT_ARMORINV)
			}
			else if (E(ad_entlist)->ad_classtype == G->ad_CT_ARMORINV)
			{
				// ad_as_armredqty = ad_as_armredqty + 1;
				G->ad_as_armredqty = G->ad_as_armredqty + 1.0f;
			}
			// if (ad_entlist.flags & ad_FL_ITEM && ad_entlist.ad_classtype == ad_CT_ARMORITEMPACK) {
		}
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_);
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = E(ad_entlist)->ad_classtype == G->ad_CT_ARMORITEMPACK;
		}
		if (t0 && t1)
		{
			// if (ad_entlist.armorvalue > 0) {
			if (E(ad_entlist)->armorvalue > 0.0f)
			{
				// ad_as_backarmqty = ad_as_backarmqty + ad_entlist.armorvalue;
				G->ad_as_backarmqty = G->ad_as_backarmqty + E(ad_entlist)->armorvalue;
				// if (ad_entlist.armortype == ad_ARMOR_GRN_TYPE || ad_entlist.armortype == 0)
				t0 = E(ad_entlist)->armortype == G->VR_BLADE_FROM_CLUB_;
				if (!QI(t0))
				{
					t1 = E(ad_entlist)->armortype == 0.0f;
				}
				if (t0 || t1)
				{
					// ad_as_backgrnqty = ad_as_backgrnqty + 1;
					G->ad_as_backgrnqty = G->ad_as_backgrnqty + 1.0f;
					// else if (ad_entlist.armortype == ad_ARMOR_YEL_TYPE)
				}
				else if (E(ad_entlist)->armortype == G->VR_MELEE_POMMEL_SWORD_)
				{
					// ad_as_backyelqty = ad_as_backyelqty + 1;
					G->ad_as_backyelqty = G->ad_as_backyelqty + 1.0f;
					// else if (ad_entlist.armortype == ad_ARMOR_RED_TYPE)
				}
				else if (E(ad_entlist)->armortype == G->VR_MELEE_RELOAD_DOWN_)
				{
					// ad_as_backredqty = ad_as_backredqty + 1;
					G->ad_as_backredqty = G->ad_as_backredqty + 1.0f;
				}
				// if (ad_entlist.armortype != ad_ARMOR_YEL_TYPE && ad_entlist.armortype != ad_ARMOR_RED_TYPE)
				t0 = E(ad_entlist)->armortype != G->VR_MELEE_POMMEL_SWORD_;
				if (QI(t0))
				{
					t1 = E(ad_entlist)->armortype != G->VR_MELEE_RELOAD_DOWN_;
				}
				if (t0 && t1)
				{
					// ad_as_backarmsec = ad_as_backarmsec + ad_entlist.armorvalue;
					G->ad_as_backarmsec = G->ad_as_backarmsec + E(ad_entlist)->armorvalue;
				}
				// ad_entlist = nextent(ad_entlist);
			}
		}
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// ad_as_hpsec = (ad_as_hp15qty*ad_HEAL_ROT) + (ad_as_hp25qty*ad_HEAL_NORM);
	G->ad_as_hpsec = (G->ad_as_hp15qty * G->VR_GRAB_AMMO_POUCH_) + (G->ad_as_hp25qty * G->IID_ROCKETS_);
	// ad_as_hpsec = ad_as_hpsec + (ad_as_armgrnqty*ad_ARMOR_GRN_VALUE) + (ad_as_armyelqty*ad_ARMOR_YEL_VALUE);
	G->ad_as_hpsec = (G->ad_as_hpsec + (G->ad_as_armgrnqty * G->VR_SHOVE_MINSPEED_)) + (G->ad_as_armyelqty * G->MIN_CHARMER_DISTANCE_);
	// ad_as_hpfinal = ad_as_hpsec + ad_as_backarmsec;
	G->ad_as_hpfinal = G->ad_as_hpsec + G->ad_as_backarmsec;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
	// sprint(self.owner, "\bHEALTH  15 25 MH GA YA RA Total  -MHRA\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67958, "......................................\n"));
	// sprint(self.owner, "Pickup  ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67959, "Pickup  "));
	// ad_zerofill_number(self.owner, ad_as_hp15qty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_hp15qty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_hp25qty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_hp25qty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_hp100qty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_hp100qty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_armgrnqty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_armgrnqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_armyelqty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_armyelqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_armredqty, " ", "", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_armredqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_hpqty+ad_as_armhpqty, "0", " ", " ", " ", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_hpqty + G->ad_as_armhpqty, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, "  ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	// ad_zerofill_number(self.owner, ad_as_hpsec, "0", " ", " ", " ", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_hpsec, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, "\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	// if (ad_as_backarmqty > 0) {
	if (G->ad_as_backarmqty > 0.0f)
	{
		// sprint(self.owner, "BackPck          ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67960, "BackPck          "));
		// ad_zerofill_number(self.owner, ad_as_backgrnqty, " ", "", "", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_backgrnqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_backyelqty, " ", "", "", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_backyelqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_backredqty, " ", "", "", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_backredqty, QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_backarmqty, "0", " ", " ", " ", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_backarmqty, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""));
		// sprint(self.owner, "  ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		// ad_zerofill_number(self.owner, ad_as_backarmsec, "0", " ", " ", " ", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_backarmsec, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""));
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// ad_ammocontrol.state = ad_AC_PHASE5;
	QSETF(G->ad_ammocontrol, fld::state, 493683, G->AID_LAVA_NAILS_);
	// ad_ammocontrol.think = ad_ammostats_phase5;
	QSETI(G->ad_ammocontrol, fld::think, 493685, G->ad_ammostats_phase5);
	// ad_ammocontrol.nextthink = time + 0.1;
	QSETF(G->ad_ammocontrol, fld::nextthink, 493688, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:703
void ad_ammostats_phase5 ()
{
	QCPP_ENTERF(10464, 3);
	float ad_subtwbm, ad_subtsml, ad_subtlrg, ad_totalrock, ad_hpmon_ammo_ratio, ad_hparm_hpmon_ratio, ad_nozombammo, ad_nozombmonhp, ad_nobackammo, ad_shotgunstart, ad_nobackshell, ad_nobacknail, ad_nobackrock, ad_nobackcell;
	int t0;
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
	// sprint(self.owner, "\bSource        Shell  Nail  Rock   Cell\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67961, "......................................\n"));
	// if (self.owner.ammo_shells != 25) {
	if (E(E(G->self)->owner)->ammo_shells != 25.0f)
	{
		// sprint(self.owner, "Player Inv     ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67962, "Player Inv     "));
		// ad_zerofill_number(self.owner, self.owner.ammo_shells, " ", " ", " ", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->ammo_shells, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, self.owner.ammo_nails, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->ammo_nails, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, self.owner.ammo_rockets, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->ammo_rockets, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, self.owner.ammo_cells, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(E(G->self)->owner)->ammo_cells, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// sprint(self.owner, "Ammo Boxes     ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67963, "Ammo Boxes     "));
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner,"\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	// ad_subtwbm = ad_shellqty[ad_AC_RESPAWN] + ad_nailqty[ad_AC_RESPAWN] + ad_rockqty[ad_AC_RESPAWN] + ad_cellqty[ad_AC_RESPAWN];
	ad_subtwbm = ((G->ad_shellqty[3] + G->ad_nailqty[3]) + G->ad_rockqty[3]) + G->ad_cellqty[3];
	// if (ad_subtwbm > 0) {
	if (ad_subtwbm > 0.0f)
	{
		// sprint(self.owner, "Respawn Ammo   ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67964, "Respawn Ammo   "));
		// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[3], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[3], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[3], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_RESPAWN], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[3], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner,"\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// sprint(self.owner, "Weapon Pickups ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67965, "Weapon Pickups "));
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_WEAPON], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner,"\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	// ad_subtwbm = world.ammo_shells + world.ammo_nails + world.ammo_rockets + world.ammo_cells;
	t0 = QI(E(G->world)->ammo_shells + E(G->world)->ammo_nails);
	t0 = QI(QF(t0) + E(G->world)->ammo_rockets);
	ad_subtwbm = QF(t0) + E(G->world)->ammo_cells;
	// if (ad_subtwbm > 0) {
	if (ad_subtwbm > 0.0f)
	{
		// sprint(self.owner, "Worldspawn     ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67966, "Worldspawn     "));
		// ad_zerofill_number(self.owner, world.ammo_shells, " ", " ", " ", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(G->world)->ammo_shells, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, world.ammo_nails, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(G->world)->ammo_nails, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, world.ammo_rockets, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(G->world)->ammo_rockets, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, world.ammo_cells, " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), E(G->world)->ammo_cells, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// if (ad_as_backammo == ad_TRUE) {
	if (G->ad_as_backammo == G->TRUE_)
	{
		// sprint(self.owner, "Backpacks      ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67967, "Backpacks      "));
		// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[4], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[4], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[4], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_BACKPACK], " ", " ", " ", "", "");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[4], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
		// sprint(self.owner,"\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// sprint(self.owner, "Monster Drops  ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67968, "Monster Drops  "));
	// ad_zerofill_number(self.owner, ad_shellqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[6], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[6], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[6], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_MONSTER], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67956, "   "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[6], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner,"\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	// ad_totalrock = ad_rockqty[ad_AC_AMMOQTY] + ad_rockqty[ad_AC_BACKPACK] + ad_rockqty[ad_AC_WORLDSPN] + ad_rockqty[ad_AC_WEAPON] + ad_rockqty[ad_AC_MONSTER];
	ad_totalrock = (((G->ad_rockqty[0] + G->ad_rockqty[4]) + G->ad_rockqty[7]) + G->ad_rockqty[5]) + G->ad_rockqty[6];
	// if (ad_totalrock < ad_as_monzombie)
	if (ad_totalrock < G->ad_as_monzombie)
	{
		// sprint(self.owner, " * Rocket quantity less than zombies!\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67969, " * Rocket quantity less than zombies!\n"));
	}
	// sprint(self.owner,   "--------------------------------------\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67122, "--------------------------------------\n"));
	// sprint(self.owner, "\bAmmo   Sml Lrg  Qty Wpn WBM Dmg  Total\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67970, "......................................\n"));
	// ad_subtwbm = ad_shellqty[ad_AC_WORLDSPN] + ad_shellqty[ad_AC_BACKPACK] + ad_shellqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_shellqty[7] + G->ad_shellqty[4]) + G->ad_shellqty[6];
	// ad_shellqty[ad_AC_AMMOFINAL] = ( ad_shellqty[ad_AC_AMMOQTY] + ad_shellqty[ad_AC_WEAPON] + ad_subtwbm ) * ad_DAMAGE_SHELL;
	G->ad_shellqty[9] = ((G->ad_shellqty[0] + G->ad_shellqty[5]) + ad_subtwbm) * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	// ad_as_finalammo = ad_shellqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_shellqty[9];
	// sprint(self.owner, "Shell  "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67971, "Shell  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[1], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[2], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtwbm, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_SHELL, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_shellqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_shellqty[9], QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, " \n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67092, " \n"));
	// ad_subtwbm = ad_nailqty[ad_AC_WORLDSPN] + ad_nailqty[ad_AC_BACKPACK] + ad_nailqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_nailqty[7] + G->ad_nailqty[4]) + G->ad_nailqty[6];
	// ad_nailqty[ad_AC_AMMOFINAL] = (ad_nailqty[ad_AC_AMMOQTY] + ad_nailqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_NGSPIKE;
	G->ad_nailqty[9] = ((G->ad_nailqty[0] + G->ad_nailqty[5]) + ad_subtwbm) * G->QVR_HS_RIGHT_UPPER_HOLSTER_;
	// ad_as_finalammo = ad_as_finalammo + ad_nailqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_nailqty[9];
	// sprint(self.owner, "Nail   "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67972, "Nail   "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[1], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[2], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtwbm, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_NGSPIKE, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->QVR_HS_RIGHT_UPPER_HOLSTER_, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_nailqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_nailqty[9], QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, " \n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67092, " \n"));
	// ad_subtwbm = ad_rockqty[ad_AC_WORLDSPN] + ad_rockqty[ad_AC_BACKPACK] + ad_rockqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_rockqty[7] + G->ad_rockqty[4]) + G->ad_rockqty[6];
	// ad_rockqty[ad_AC_AMMOFINAL] = (ad_rockqty[ad_AC_AMMOQTY] + ad_rockqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_PLAYGRENADE;
	G->ad_rockqty[9] = ((G->ad_rockqty[0] + G->ad_rockqty[5]) + ad_subtwbm) * G->TOOCLOSE_CHARMER_DISTANCE_;
	// ad_as_finalammo = ad_as_finalammo + ad_rockqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_rockqty[9];
	// sprint(self.owner, "Rocket "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67973, "Rocket "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[1], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[2], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtwbm, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_PLAYGRENADE, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->TOOCLOSE_CHARMER_DISTANCE_, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_rockqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_rockqty[9], QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, " \n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67092, " \n"));
	// ad_subtwbm = ad_cellqty[ad_AC_WORLDSPN] + ad_cellqty[ad_AC_BACKPACK] + ad_cellqty[ad_AC_MONSTER];
	ad_subtwbm = (G->ad_cellqty[7] + G->ad_cellqty[4]) + G->ad_cellqty[6];
	// ad_cellqty[ad_AC_AMMOFINAL] = (ad_cellqty[ad_AC_AMMOQTY] + ad_cellqty[ad_AC_WEAPON] + ad_subtwbm) * ad_DAMAGE_LGPLAYER;
	G->ad_cellqty[9] = ((G->ad_cellqty[0] + G->ad_cellqty[5]) + ad_subtwbm) * G->IID_LAVA_NAILGUN_;
	// ad_as_finalammo = ad_as_finalammo + ad_cellqty[ad_AC_AMMOFINAL];
	G->ad_as_finalammo = G->ad_as_finalammo + G->ad_cellqty[9];
	// sprint(self.owner, "Cell   "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_SMALLBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67974, "Cell   "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[1], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_LARGEBOX], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[2], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOQTY], " ", " ", " ", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[0], QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_WEAPON], " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[5], QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_subtwbm, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtwbm, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " "); ad_zerofill_number(self.owner, ad_DAMAGE_LGPLAYER, " ", " ", "", "", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->IID_LAVA_NAILGUN_, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "  "); ad_zerofill_number(self.owner, ad_cellqty[ad_AC_AMMOFINAL], "0", "0", "0", " ", "");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67955, "  "));
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_cellqty[9], QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53739, " "), QSTR(53425, ""));
	// sprint(self.owner, " \n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67092, " \n"));
	// ad_subtsml = ad_shellqty[ad_AC_SMALLBOX] + ad_nailqty[ad_AC_SMALLBOX] + ad_rockqty[ad_AC_SMALLBOX] + ad_cellqty[ad_AC_SMALLBOX];
	ad_subtsml = ((G->ad_shellqty[1] + G->ad_nailqty[1]) + G->ad_rockqty[1]) + G->ad_cellqty[1];
	// ad_subtlrg = ad_shellqty[ad_AC_LARGEBOX] + ad_nailqty[ad_AC_LARGEBOX] + ad_rockqty[ad_AC_LARGEBOX] + ad_cellqty[ad_AC_LARGEBOX];
	ad_subtlrg = ((G->ad_shellqty[2] + G->ad_nailqty[2]) + G->ad_rockqty[2]) + G->ad_cellqty[2];
	// sprint(self.owner, "Total  ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67975, "Total  "));
	// ad_zerofill_number(self.owner, ad_subtsml, " ", " ", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtsml, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_subtlrg, " ", " ", "", "", "");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_subtlrg, QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
	// sprint(self.owner, "                  ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67976, "                  "));
	// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalammo, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
	// sprint(self.owner, " \n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67092, " \n"));
	// sprint(self.owner,   "======================================\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67950, "======================================\n"));
	// sprint(self.owner, "\bSkill (\b"); sprint(self.owner, ftos(ad_skill));
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67977, "......."));
	QBUILTIN(qb::ftos, G->ad_skill);
	qc::sprint(QI(QF(E(G->self)->owner)), QI(F(OFS_RETURN)));
	// sprint(self.owner, "\b)    HPvMo  MonHP   Ammo Ratio\b\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67978, "..............................\n"));
	// ad_hpmon_ammo_ratio = ad_as_finalammo / ad_as_finalmonhp;
	ad_hpmon_ammo_ratio = G->ad_as_finalammo / G->ad_as_finalmonhp;
	// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
	ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
	// sprint(self.owner, "All Monsters ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67979, "All Monsters "));
	// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalmonhp, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
	qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalammo, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
	// sprint(self.owner, " ");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
	// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
	// sprint(self.owner, "\n");
	qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	// if (ad_as_monzombie > 0) {
	if (G->ad_as_monzombie > 0.0f)
	{
		// ad_nozombmonhp = ad_as_finalmonhp-ad_as_zombiehp;
		ad_nozombmonhp = G->ad_as_finalmonhp - G->ad_as_zombiehp;
		// ad_nozombammo = ad_as_finalammo - (ad_as_monzombie * ad_DAMAGE_PLAYGRENADE);
		ad_nozombammo = G->ad_as_finalammo - (G->ad_as_monzombie * G->TOOCLOSE_CHARMER_DISTANCE_);
		// ad_hpmon_ammo_ratio = ad_nozombammo / ad_nozombmonhp;
		ad_hpmon_ammo_ratio = ad_nozombammo / ad_nozombmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_nozombmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / ad_nozombmonhp) * 1000.0f;
		// sprint(self.owner, "No Zombies   ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67980, "No Zombies   "));
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_nozombmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_nozombmonhp, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_nozombammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), ad_nozombammo, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// if (ad_as_backammo == ad_TRUE) {
	if (G->ad_as_backammo == G->TRUE_)
	{
		// ad_nobackshell = ad_shellqty[ad_AC_BACKPACK] * ad_DAMAGE_SHELL;
		ad_nobackshell = G->ad_shellqty[4] * G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
		// ad_nobacknail = ad_nailqty[ad_AC_BACKPACK] * ad_DAMAGE_NGSPIKE;
		ad_nobacknail = G->ad_nailqty[4] * G->QVR_HS_RIGHT_UPPER_HOLSTER_;
		// ad_nobackrock = ad_rockqty[ad_AC_BACKPACK] * ad_DAMAGE_PLAYGRENADE;
		ad_nobackrock = G->ad_rockqty[4] * G->TOOCLOSE_CHARMER_DISTANCE_;
		// ad_nobackcell = ad_cellqty[ad_AC_BACKPACK] * ad_DAMAGE_LGPLAYER;
		ad_nobackcell = G->ad_cellqty[4] * G->IID_LAVA_NAILGUN_;
		// ad_nobackammo = ad_nobackshell + ad_nobacknail + ad_nobackrock + ad_nobackcell;
		ad_nobackammo = ((ad_nobackshell + ad_nobacknail) + ad_nobackrock) + ad_nobackcell;
		// ad_hpmon_ammo_ratio = (ad_as_finalammo - ad_nobackammo) / ad_as_finalmonhp;
		ad_hpmon_ammo_ratio = (G->ad_as_finalammo - ad_nobackammo) / G->ad_as_finalmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
		// sprint(self.owner, "No Backpacks ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67981, "No Backpacks "));
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalmonhp, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_finalammo - ad_nobackammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalammo - ad_nobackammo, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// ad_shotgunstart = ad_FALSE;
	ad_shotgunstart = G->cVR_OffHand;
	// if (ad_shellqty[ad_AC_SHOTSTART] == ad_FALSE && ad_shellqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_shellqty[8] == G->cVR_OffHand) && (G->ad_shellqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_nailqty[ad_AC_SHOTSTART] == ad_FALSE && ad_nailqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_nailqty[8] == G->cVR_OffHand) && (G->ad_nailqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_rockqty[ad_AC_SHOTSTART] == ad_FALSE && ad_rockqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_rockqty[8] == G->cVR_OffHand) && (G->ad_rockqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_cellqty[ad_AC_SHOTSTART] == ad_FALSE && ad_rockqty[ad_AC_AMMOFINAL] > 0)
	if ((G->ad_cellqty[8] == G->cVR_OffHand) && (G->ad_rockqty[9] > 0.0f))
	{
		// ad_shotgunstart = ad_TRUE;
		ad_shotgunstart = G->TRUE_;
	}
	// if (ad_shotgunstart == ad_TRUE) {
	if (ad_shotgunstart == G->TRUE_)
	{
		// ad_as_finalammo = 0;
		G->ad_as_finalammo = 0.0f;
		// if (ad_shellqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_shellqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_shellqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_shellqty[9];
		}
		// if (ad_nailqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_nailqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_nailqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_nailqty[9];
		}
		// if (ad_rockqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_rockqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_rockqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_rockqty[9];
		}
		// if (ad_cellqty[ad_AC_SHOTSTART] == ad_TRUE)
		if (G->ad_cellqty[8] == G->TRUE_)
		{
			// ad_as_finalammo = ad_as_finalammo + ad_cellqty[ad_AC_AMMOFINAL];
			G->ad_as_finalammo = G->ad_as_finalammo + G->ad_cellqty[9];
		}
		// ad_hpmon_ammo_ratio = ad_as_finalammo / ad_as_finalmonhp;
		ad_hpmon_ammo_ratio = G->ad_as_finalammo / G->ad_as_finalmonhp;
		// ad_hparm_hpmon_ratio = (ad_as_hpfinal / ad_as_finalmonhp)*1000;
		ad_hparm_hpmon_ratio = (G->ad_as_hpfinal / G->ad_as_finalmonhp) * 1000.0f;
		// sprint(self.owner, "Shotgun Strt ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(67982, "Shotgun Strt "));
		// ad_lftos(self.owner, ad_hparm_hpmon_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hparm_hpmon_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_finalmonhp, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalmonhp, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_zerofill_number(self.owner, ad_as_finalammo, "0", " ", " ", " ", " ");
		qc::ad_zerofill_number(QI(QF(E(G->self)->owner)), G->ad_as_finalammo, QSTR(53525, "0"), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "));
		// sprint(self.owner, " ");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53739, " "));
		// ad_lftos(self.owner, ad_hpmon_ammo_ratio, 2, 2, ad_BUFFER_SPRINT);
		qc::ad_lftos(QI(QF(E(G->self)->owner)), ad_hpmon_ammo_ratio, 2.0f, 2.0f, G->VR_ATT_DAGGER_);
		// sprint(self.owner, "\n");
		qc::sprint(QI(QF(E(G->self)->owner)), QSTR(53510, "\n"));
	}
	// ad_ammocontrol.state = ad_AC_PHASE0;
	QSETF(G->ad_ammocontrol, fld::state, 494701, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:963
void ad_display_monsleft ()
{
	QCPP_ENTERF(10465, 1);
	float ad_entcount, ad_montotal, ad_monalive, ad_mondead, t0;
	int ad_entlist;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 494712, 0.0f);
	// ad_entcount = ad_montotal = ad_monalive = ad_mondead = 0;
	ad_mondead = 0.0f;
	ad_monalive = 0.0f;
	ad_montotal = 0.0f;
	ad_entcount = 0.0f;
	// sprint(self, "\b[-- Monsters Alive and Kicking --]\b\n");
	qc::sprint(G->self, QSTR(67983, "..................................\n"));
	// sprint(self, "--------------------------------------\n");
	qc::sprint(G->self, QSTR(67122, "--------------------------------------\n"));
	// sprint(self, " No   HP D Classname + XYZ location\n");
	qc::sprint(G->self, QSTR(67984, " No   HP D Classname + XYZ location\n"));
	// ad_entlist = nextent(world);
	ad_entlist = QBUILTINI(qb::nextent, G->world);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_LOOP(1);
		if (!ad_entlist) break;
		// ad_entcount = ad_entcount + 1;
		ad_entcount = ad_entcount + 1.0f;
		// if (ad_entlist.flags & ad_FL_MONSTER || ad_entlist.ad_bossflag) {
		t0 = (float)((int)E(ad_entlist)->flags & (int)G->FL_MONSTER_);
		if (t0 || E(ad_entlist)->ad_bossflag)
		{
			// ad_montotal = ad_montotal + 1;
			ad_montotal = ad_montotal + 1.0f;
			// if (ad_entlist.health > 0) {
			if (E(ad_entlist)->health > 0.0f)
			{
				// ad_monalive = ad_monalive + 1;
				ad_monalive = ad_monalive + 1.0f;
				// if (ad_monalive <= ad_MAX_MONCOUNT) {
				if (ad_monalive <= G->GH_HOLD_SPEED_)
				{
					// ad_zerofill_number(self, ad_monalive, "0", "0", "", "", "");
					qc::ad_zerofill_number(G->self, ad_monalive, QSTR(53525, "0"), QSTR(53525, "0"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, ""));
					// sprint(self, " ");
					qc::sprint(G->self, QSTR(53739, " "));
					// ad_zerofill_number(self, ad_entlist.health, " ", " ", " ", "", "");
					qc::ad_zerofill_number(G->self, E(ad_entlist)->health, QSTR(53739, " "), QSTR(53739, " "), QSTR(53739, " "), QSTR(53425, ""), QSTR(53425, ""));
					// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY) sprint(self, " Y ");
					if ((float)((int)E(ad_entlist)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
					{
						qc::sprint(G->self, QSTR(67944, " Y "));
						// else sprint(self, " - ");
					}
					else
					{
						qc::sprint(G->self, QSTR(67773, " - "));
						// sprint(self, ad_entlist.classname); sprint(self, " ");
					}
					qc::sprint(G->self, QI(QF(E(ad_entlist)->classname)));
					qc::sprint(G->self, QSTR(53739, " "));
					// sprint(self, vtos(ad_entlist.origin)); sprint(self, "\n");
					QBUILTIN(qb::vtos, E(ad_entlist)->origin);
					qc::sprint(G->self, QI(F(OFS_RETURN)));
					qc::sprint(G->self, QSTR(53510, "\n"));
				}
				// if (ad_monalive == (ad_MAX_MONCOUNT+1)) {
				if (ad_monalive == 401.0f)
				{
					// sprint(self, " * Can only list ");
					qc::sprint(G->self, QSTR(67986, " * Can only list "));
					// sprint(self, ftos(ad_MAX_MONCOUNT));
					QBUILTIN(qb::ftos, G->GH_HOLD_SPEED_);
					qc::sprint(G->self, QI(F(OFS_RETURN)));
					// sprint(self, "monsters!\n");
					qc::sprint(G->self, QSTR(67987, "monsters!\n"));
				}
				// else ad_mondead = ad_mondead + 1;
			}
			else
			{
				ad_mondead = ad_mondead + 1.0f;
				// ad_entlist = nextent(ad_entlist);
			}
		}
		ad_entlist = QBUILTINI(qb::nextent, ad_entlist);
	}
	// }
	// sprint(self, "--------------------------------------\n");
	qc::sprint(G->self, QSTR(67122, "--------------------------------------\n"));
	// sprint(self, "Monster Total ("); sprint(self, ftos(ad_montotal));
	qc::sprint(G->self, QSTR(67988, "Monster Total ("));
	QBUILTIN(qb::ftos, ad_montotal);
	qc::sprint(G->self, QI(F(OFS_RETURN)));
	// sprint(self, ") Alive ("); sprint(self, ftos(ad_monalive));
	qc::sprint(G->self, QSTR(67989, ") Alive ("));
	QBUILTIN(qb::ftos, ad_monalive);
	qc::sprint(G->self, QI(F(OFS_RETURN)));
	// sprint(self, ") Dead ("); sprint(self, ftos(ad_mondead));
	qc::sprint(G->self, QSTR(67990, ") Dead ("));
	QBUILTIN(qb::ftos, ad_mondead);
	qc::sprint(G->self, QI(F(OFS_RETURN)));
	// sprint(self, ")\n");
	qc::sprint(G->self, QSTR(62831, ")\n"));
	// sprint(self, "Player location "); sprint(self, vtos(self.origin));
	qc::sprint(G->self, QSTR(67991, "Player location "));
	QBUILTIN(qb::vtos, E(G->self)->origin);
	qc::sprint(G->self, QI(F(OFS_RETURN)));
	// sprint(self, "\n\n");
	qc::sprint(G->self, QSTR(55727, "\n\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1032
void ad_display_monsqty ()
{
	qcvm_t *const vm = qcvm;
	float *const qg = vm->globals;
	QCCpp_EnterFn (vm, 10466);
	constexpr int l_locked_8609 = 77654;
	constexpr int l_return = 1;
	constexpr int l_ad_monarrayfull = 77651;
	constexpr int l_ad_entlist = 77653;
	constexpr int l_locked_8610 = 77655;
	constexpr int l_ad_monloop = 77649;
	constexpr int l_ad_monfound = 77650;
	constexpr int l_ad_subtmonhp = 77652;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	QCPP_COUNT(1, 494850);
	QCPP_CALL(494850, 0, qct::ad_impulse_activecameras);
	QCPP_COUNT(2, 494851);
	F(l_locked_8609) = F(l_return) != 0.0f;
	if (I(l_locked_8609))
	{
		QCPP_COUNT(1, 494853);
		QCPP_RETURN(0, 494853); return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	QCPP_COUNT(1, 494854);
	QCPP_CALL(494854, 0, qct::ad_impulse_playeronly);
	QCPP_COUNT(2, 494855);
	F(l_locked_8609) = F(l_return) != 0.0f;
	if (I(l_locked_8609))
	{
		QCPP_COUNT(1, 494857);
		QCPP_RETURN(0, 494857); return;
	}
	// self.impulse = 0;
	QCPP_COUNT(15, 494858);
	I(l_locked_8609) = QCPP_ADDRESS(I(g::self), fld::impulse, 494858);
	QCPP_STOREP(I(l_locked_8609), I(616));
	// ad_as_monqty = ad_as_monlist = ad_as_finalmonhp = 0;
	F(g::ad_as_finalmonhp) = 0.0f;
	F(g::ad_as_monlist) = 0.0f;
	F(g::ad_as_monqty) = 0.0f;
	// ad_as_nightonly = ad_as_cooponly = ad_as_backammo = 0;
	F(g::ad_as_backammo) = 0.0f;
	F(g::ad_as_cooponly) = 0.0f;
	F(g::ad_as_nightonly) = 0.0f;
	// ad_as_monzombie = ad_as_zombiehp = ad_as_mondelay = ad_as_monnocount = 0;
	F(g::ad_as_monnocount) = 0.0f;
	F(g::ad_as_mondelay) = 0.0f;
	F(g::ad_as_zombiehp) = 0.0f;
	F(g::ad_as_monzombie) = 0.0f;
	// ad_monarrayfull = ad_FALSE;
	I(l_ad_monarrayfull) = I(g::ad_FALSE);
	// ad_entlist = nextent(world);
	I(g::parm0) = I(g::world);
	QCPP_BUILTIN(494872, 1, 41); // nextent
	QCPP_COUNT(1, 494873);
	I(l_ad_entlist) = I(l_return);
	// while (ad_entlist) {
	for (;;)
	{
		QCPP_COUNT(1, 494874);
		if (!I(l_ad_entlist)) break;
		// if (ad_entlist.flags & ad_FL_MONSTER) {
		QCPP_COUNT(4, 494875);
		I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::flags);
		F(l_locked_8609) = (float)((int)F(l_locked_8609) & (int)F(g::ad_FL_MONSTER));
		F(l_locked_8609) = F(l_locked_8609) != 0.0f;
		if (I(l_locked_8609))
		{
			// if (ad_entlist.ad_nightmare == ad_TRUE)
			QCPP_COUNT(3, 494879);
			I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_nightmare);
			F(l_locked_8609) = F(l_locked_8609) == F(g::ad_TRUE);
			if (I(l_locked_8609))
			{
				// ad_as_nightonly = ad_as_nightonly + 1;
				QCPP_COUNT(1, 494882);
				F(g::ad_as_nightonly) = F(g::ad_as_nightonly) + 1.0f;
			}
			// if (ad_entlist.ad_cooponly == ad_TRUE)
			QCPP_COUNT(3, 494883);
			I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_cooponly);
			F(l_locked_8609) = F(l_locked_8609) == F(g::ad_TRUE);
			if (I(l_locked_8609))
			{
				// ad_as_cooponly = ad_as_cooponly + 1;
				QCPP_COUNT(1, 494886);
				F(g::ad_as_cooponly) = F(g::ad_as_cooponly) + 1.0f;
			}
			// if (ad_entlist.ad_nightmare && ad_skill != ad_SKILL_NIGHTMARE) {
			QCPP_COUNT(5, 494887);
			I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_nightmare);
			F(l_locked_8610) = F(l_locked_8609) != 0.0f;
			F(l_locked_8610) = F(g::ad_skill) != F(g::ad_SKILL_NIGHTMARE);
			F(l_locked_8609) = F(l_locked_8609) && F(l_locked_8610);
			if (I(l_locked_8609))
			{
				// else if (ad_entlist.ad_cooponly && coop == ad_FALSE) {
				QCPP_COUNT(1, 494892);
			}
			else
			{
				QCPP_COUNT(5, 494893);
				I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_cooponly);
				F(l_locked_8610) = F(l_locked_8609) != 0.0f;
				F(l_locked_8610) = F(g::coop) == F(g::ad_FALSE);
				F(l_locked_8609) = F(l_locked_8609) && F(l_locked_8610);
				if (I(l_locked_8609))
				{
					// else {
					QCPP_COUNT(1, 494898);
					// ad_as_monqty = ad_as_monqty + 1;
				}
				else
				{
					QCPP_COUNT(12, 494899);
					F(g::ad_as_monqty) = F(g::ad_as_monqty) + 1.0f;
					// ad_shellqty[ad_AC_MONSTER]= ad_shellqty[ad_AC_MONSTER]+ ad_entlist.ammo_shells;
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ammo_shells);
					F(g::ad_shellqty + 6) = F(g::ad_shellqty + 6) + F(l_locked_8609);
					// ad_nailqty[ad_AC_MONSTER] = ad_nailqty[ad_AC_MONSTER] + ad_entlist.ammo_nails;
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ammo_nails);
					F(g::ad_nailqty + 6) = F(g::ad_nailqty + 6) + F(l_locked_8609);
					// ad_rockqty[ad_AC_MONSTER] = ad_rockqty[ad_AC_MONSTER] + ad_entlist.ammo_rockets;
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ammo_rockets);
					F(g::ad_rockqty + 6) = F(g::ad_rockqty + 6) + F(l_locked_8609);
					// ad_cellqty[ad_AC_MONSTER] = ad_cellqty[ad_AC_MONSTER] + ad_entlist.ammo_cells;
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ammo_cells);
					F(g::ad_cellqty + 6) = F(g::ad_cellqty + 6) + F(l_locked_8609);
					// if (ad_entlist.ad_classgroup == ad_CG_ZOMBIE) {
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_classgroup);
					F(l_locked_8609) = F(l_locked_8609) == F(g::ad_CG_ZOMBIE);
					if (I(l_locked_8609))
					{
						// if (!(ad_entlist.spawnflags & ad_MON_CRUCIFIED)) {
						QCPP_COUNT(3, 494911);
						I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::spawnflags);
						F(l_locked_8609) = (float)((int)F(l_locked_8609) & (int)F(g::ad_MON_CRUCIFIED));
						if (!I(l_locked_8609))
						{
							// ad_as_monzombie = ad_as_monzombie + 1;
							QCPP_COUNT(3, 494914);
							F(g::ad_as_monzombie) = F(g::ad_as_monzombie) + 1.0f;
							// ad_as_zombiehp = ad_as_zombiehp + ad_entlist.max_health;
							I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
							F(g::ad_as_zombiehp) = F(g::ad_as_zombiehp) + F(l_locked_8609);
						}
						// if (ad_entlist.spawnflags & ad_MON_SPAWN_DELAY)
					}
					QCPP_COUNT(4, 494917);
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::spawnflags);
					F(l_locked_8609) = (float)((int)F(l_locked_8609) & (int)F(g::ad_MON_SPAWN_DELAY));
					F(l_locked_8609) = F(l_locked_8609) != 0.0f;
					if (I(l_locked_8609))
					{
						// ad_as_mondelay = ad_as_mondelay + 1;
						QCPP_COUNT(1, 494921);
						F(g::ad_as_mondelay) = F(g::ad_as_mondelay) + 1.0f;
					}
					// if (ad_entlist.ad_nomonstercount > 0 || ad_entlist.ad_delaymonstercount > 0)
					QCPP_COUNT(3, 494922);
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_nomonstercount);
					F(l_locked_8609) = F(l_locked_8609) > 0.0f;
					if (!I(l_locked_8609))
					{
						QCPP_COUNT(2, 494925);
						I(l_locked_8610) = QCPP_LOAD(I(l_ad_entlist), fld::ad_delaymonstercount);
						F(l_locked_8610) = F(l_locked_8610) > 0.0f;
					}
					QCPP_COUNT(2, 494927);
					F(l_locked_8609) = F(l_locked_8609) || F(l_locked_8610);
					if (I(l_locked_8609))
					{
						// ad_as_monnocount = ad_as_monnocount + 1;
						QCPP_COUNT(1, 494929);
						F(g::ad_as_monnocount) = F(g::ad_as_monnocount) + 1.0f;
					}
					// if (ad_entlist.max_health > 0 && !ad_entlist.ad_bossflag) {
					QCPP_COUNT(3, 494930);
					I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
					F(l_locked_8609) = F(l_locked_8609) > 0.0f;
					if (I(l_locked_8609))
					{
						QCPP_COUNT(2, 494933);
						I(l_locked_8610) = QCPP_LOAD(I(l_ad_entlist), fld::ad_bossflag);
						F(l_locked_8610) = !F(l_locked_8610);
					}
					QCPP_COUNT(2, 494935);
					F(l_locked_8609) = F(l_locked_8609) && F(l_locked_8610);
					if (I(l_locked_8609))
					{
						// if (ad_entlist.ad_reset_health > 0)
						QCPP_COUNT(3, 494937);
						I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_reset_health);
						F(l_locked_8609) = F(l_locked_8609) > 0.0f;
						if (I(l_locked_8609))
						{
							// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.ad_reset_health;
							QCPP_COUNT(3, 494940);
							I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_reset_health);
							F(g::ad_as_finalmonhp) = F(g::ad_as_finalmonhp) + F(l_locked_8609);
							// else if (ad_entlist.max_health < 9999) {
						}
						else
						{
							QCPP_COUNT(3, 494943);
							I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
							F(l_locked_8609) = F(l_locked_8609) < 9999.0f;
							if (I(l_locked_8609))
							{
								// ad_as_finalmonhp = ad_as_finalmonhp + ad_entlist.max_health;
								QCPP_COUNT(2, 494946);
								I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
								F(g::ad_as_finalmonhp) = F(g::ad_as_finalmonhp) + F(l_locked_8609);
							}
							// if (ad_as_monlist == 0) {
						}
					}
					QCPP_COUNT(2, 494948);
					F(l_locked_8609) = F(g::ad_as_monlist) == 0.0f;
					if (I(l_locked_8609))
					{
						// ad_asmonent[ad_as_monlist] = ad_entlist;
						QCPP_COUNT(3, 494950);
						I(g::parm0) = I(g::ad_as_monlist);
						I(g::parm1) = I(l_ad_entlist);
						QCPP_CALL(494952, 2, qct::ArraySet_ad_asmonent);
						// ad_asmonqty[ad_as_monlist] = 1;
						QCPP_COUNT(3, 494953);
						I(g::parm0) = I(g::ad_as_monlist);
						F(g::parm1) = 1.0f;
						QCPP_CALL(494955, 2, qct::ArraySet_ad_asmonqty);
						// if (ad_entlist.ad_bossflag) ad_asmonhp[ad_as_monlist] = ad_NOHP_MONARRAY;
						QCPP_COUNT(3, 494956);
						I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_bossflag);
						F(l_locked_8609) = F(l_locked_8609) != 0.0f;
						if (I(l_locked_8609))
						{
							QCPP_COUNT(3, 494959);
							I(g::parm0) = I(g::ad_as_monlist);
							F(g::parm1) = 0.0f;
							QCPP_CALL(494961, 2, qct::ArraySet_ad_asmonhp);
							// else ad_asmonhp[ad_as_monlist] = ad_entlist.max_health;
							QCPP_COUNT(1, 494962);
						}
						else
						{
							QCPP_COUNT(4, 494963);
							I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
							I(g::parm0) = I(g::ad_as_monlist);
							I(g::parm1) = I(l_locked_8609);
							QCPP_CALL(494966, 2, qct::ArraySet_ad_asmonhp);
							// ad_as_monlist = 1;
						}
						QCPP_COUNT(2, 494967);
						F(g::ad_as_monlist) = 1.0f;
						// else {
						// ad_monloop = 0;
					}
					else
					{
						QCPP_COUNT(2, 494969);
						F(l_ad_monloop) = 0.0f;
						// ad_monfound = ad_FALSE;
						I(l_ad_monfound) = I(g::ad_FALSE);
						// while (ad_monloop < ad_as_monlist) {
						for (;;)
						{
							QCPP_COUNT(2, 494971);
							F(l_locked_8609) = F(l_ad_monloop) < F(g::ad_as_monlist);
							if (!I(l_locked_8609)) break;
							// if (ad_entlist.ad_classtype == ad_asmonent[ad_monloop].ad_classtype
							QCPP_COUNT(3, 494973);
							I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_classtype);
							I(g::parm0) = I(l_ad_monloop);
							QCPP_CALL(494975, 1, qct::ArrayGet_ad_asmonent);
							QCPP_COUNT(3, 494976);
							I(l_locked_8610) = QCPP_LOAD(I(l_return), fld::ad_classtype);
							F(l_locked_8609) = F(l_locked_8609) == F(l_locked_8610);
							// && ad_entlist.max_health == ad_asmonhp[ad_monloop]) {
							if (I(l_locked_8609))
							{
								QCPP_COUNT(3, 494979);
								I(l_locked_8610) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
								I(g::parm0) = I(l_ad_monloop);
								QCPP_CALL(494981, 1, qct::ArrayGet_ad_asmonhp);
								QCPP_COUNT(1, 494982);
								F(l_locked_8610) = F(l_locked_8610) == F(l_return);
							}
							QCPP_COUNT(2, 494983);
							F(l_locked_8609) = F(l_locked_8609) && F(l_locked_8610);
							if (I(l_locked_8609))
							{
								// ad_asmonqty[ad_monloop] = ad_asmonqty[ad_monloop] + 1;
								QCPP_COUNT(2, 494985);
								I(g::parm0) = I(l_ad_monloop);
								QCPP_CALL(494986, 1, qct::ArrayGet_ad_asmonqty);
								QCPP_COUNT(4, 494987);
								F(l_locked_8609) = F(l_return) + 1.0f;
								I(g::parm0) = I(l_ad_monloop);
								I(g::parm1) = I(l_locked_8609);
								QCPP_CALL(494990, 2, qct::ArraySet_ad_asmonqty_24977);
								// ad_monfound = ad_TRUE;
								QCPP_COUNT(1, 494991);
								I(l_ad_monfound) = I(g::ad_TRUE);
							}
							// ad_monloop = ad_monloop + 1;
							QCPP_COUNT(2, 494992);
							F(l_ad_monloop) = F(l_ad_monloop) + 1.0f;
						}
						// }
						// if (ad_monfound == ad_FALSE) {
						QCPP_COUNT(2, 494994);
						F(l_locked_8609) = F(l_ad_monfound) == F(g::ad_FALSE);
						if (I(l_locked_8609))
						{
							// if (ad_as_monlist < ad_MAX_MONARRAY) {
							QCPP_COUNT(2, 494996);
							F(l_locked_8609) = F(g::ad_as_monlist) < F(g::ad_MAX_MONARRAY);
							if (I(l_locked_8609))
							{
								// ad_asmonent[ad_as_monlist] = ad_entlist;
								QCPP_COUNT(3, 494998);
								I(g::parm0) = I(g::ad_as_monlist);
								I(g::parm1) = I(l_ad_entlist);
								QCPP_CALL(495000, 2, qct::ArraySet_ad_asmonent_24978);
								// ad_asmonqty[ad_as_monlist] = 1;
								QCPP_COUNT(3, 495001);
								I(g::parm0) = I(g::ad_as_monlist);
								F(g::parm1) = 1.0f;
								QCPP_CALL(495003, 2, qct::ArraySet_ad_asmonqty_24979);
								// if (ad_entlist.ad_bossflag) ad_asmonhp[ad_as_monlist] = ad_NOHP_MONARRAY;
								QCPP_COUNT(3, 495004);
								I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::ad_bossflag);
								F(l_locked_8609) = F(l_locked_8609) != 0.0f;
								if (I(l_locked_8609))
								{
									QCPP_COUNT(3, 495007);
									I(g::parm0) = I(g::ad_as_monlist);
									F(g::parm1) = 0.0f;
									QCPP_CALL(495009, 2, qct::ArraySet_ad_asmonhp_24980);
									// else ad_asmonhp[ad_as_monlist] = ad_entlist.max_health;
									QCPP_COUNT(1, 495010);
								}
								else
								{
									QCPP_COUNT(4, 495011);
									I(l_locked_8609) = QCPP_LOAD(I(l_ad_entlist), fld::max_health);
									I(g::parm0) = I(g::ad_as_monlist);
									I(g::parm1) = I(l_locked_8609);
									QCPP_CALL(495014, 2, qct::ArraySet_ad_asmonhp_24980);
									// ad_as_monlist = ad_as_monlist + 1;
								}
								QCPP_COUNT(2, 495015);
								F(g::ad_as_monlist) = F(g::ad_as_monlist) + 1.0f;
								// else ad_monarrayfull = ad_TRUE;
							}
							else
							{
								QCPP_COUNT(1, 495017);
								I(l_ad_monarrayfull) = I(g::ad_TRUE);
								// ad_entlist = nextent(ad_entlist);
							}
						}
					}
				}
			}
		}
		QCPP_COUNT(2, 495018);
		I(g::parm0) = I(l_ad_entlist);
		QCPP_BUILTIN(495019, 1, 41); // nextent
		QCPP_COUNT(2, 495020);
		I(l_ad_entlist) = I(l_return);
	}
	// }
	// if (ad_as_monqty == 0) {
	QCPP_COUNT(2, 495022);
	F(l_locked_8609) = F(g::ad_as_monqty) == 0.0f;
	if (I(l_locked_8609))
	{
		// sprint(self, "--------------------------------------\n");
		QCPP_COUNT(3, 495024);
		I(g::parm0) = I(g::self);
		I(g::parm1) = QSTR(67122, "--------------------------------------\n");
		QCPP_CALL(495026, 2, qct::sprint);
		// sprint(self, "\b[ERROR]\b Missing any MONSTERS!\n");
		QCPP_COUNT(3, 495027);
		I(g::parm0) = I(g::self);
		I(g::parm1) = QSTR(67957, "\333\305\322\322\317\322\335 Missing any MONSTERS!\n");
		QCPP_CALL(495029, 2, qct::sprint);
		// sprint(self, " * Cannot create Monster Stats!\n\n");
		QCPP_COUNT(3, 495030);
		I(g::parm0) = I(g::self);
		I(g::parm1) = PR_SetEngineString (" * Cannot create Monster Stats!\n\n");
		QCPP_CALL(495032, 2, qct::sprint);
		// return;
		QCPP_COUNT(1, 495033);
		QCPP_RETURN(0, 495033); return;
	}
	// ad_monloop = 0;
	QCPP_COUNT(4, 495034);
	F(l_ad_monloop) = 0.0f;
	// sprint(self, "\b[-- Advanced Monsters Statistics --]\b\n");
	I(g::parm0) = I(g::self);
	I(g::parm1) = PR_SetEngineString ("\333\255\255\240\301\344\366\341\356\343\345\344\240\315\357\356\363\364\345\362\363\240\323\364\341\364\351\363\364\351\343\363\240\255\255\335\n");
	QCPP_CALL(495037, 2, qct::sprint);
	// sprint(self, "--------------------------------------\n");
	QCPP_COUNT(3, 495038);
	I(g::parm0) = I(g::self);
	I(g::parm1) = QSTR(67122, "--------------------------------------\n");
	QCPP_CALL(495040, 2, qct::sprint);
	// sprint(self, "\bNo  Qty   HP  Total Classname\b\n");
	QCPP_COUNT(3, 495041);
	I(g::parm0) = I(g::self);
	I(g::parm1) = PR_SetEngineString ("\316\357\240\240\321\364\371\240\240\240\310\320\240\240\324\357\364\341\354\240\303\354\341\363\363\356\341\355\345\n");
	QCPP_CALL(495043, 2, qct::sprint);
	// while (ad_monloop < ad_as_monlist) {
	for (;;)
	{
		QCPP_COUNT(2, 495044);
		F(l_locked_8609) = F(l_ad_monloop) < F(g::ad_as_monlist);
		if (!I(l_locked_8609)) break;
		// ad_zerofill_number(self, ad_monloop+1, "0", "", "", "", "");
		QCPP_COUNT(9, 495046);
		F(l_locked_8609) = F(l_ad_monloop) + 1.0f;
		I(g::parm0) = I(g::self);
		I(g::parm1) = I(l_locked_8609);
		I(g::parm2) = QSTR(45497, "0");
		I(g::parm3) = 1; // "" (the string table's empty string)
		I(g::parm4) = 1; // "" (the string table's empty string)
		I(g::parm5) = 1; // "" (the string table's empty string)
		I(g::parm6) = 1; // "" (the string table's empty string)
		QCPP_CALL(495054, 7, qct::ad_zerofill_number);
		// sprint(self, " ");
		QCPP_COUNT(3, 495055);
		I(g::parm0) = I(g::self);
		I(g::parm1) = QSTR(53739, " ");
		QCPP_CALL(495057, 2, qct::sprint);
		// if (ad_asmonent[ad_monloop].ad_reset_health > 0) {
		QCPP_COUNT(2, 495058);
		I(g::parm0) = I(l_ad_monloop);
		QCPP_CALL(495059, 1, qct::ArrayGet_ad_asmonent_24981);
		QCPP_COUNT(3, 495060);
		I(l_locked_8609) = QCPP_LOAD(I(l_return), fld::ad_reset_health);
		F(l_locked_8609) = F(l_locked_8609) > 0.0f;
		if (I(l_locked_8609))
		{
			// ad_asmonhp[ad_monloop] = ad_asmonent[ad_monloop].ad_reset_health;
			QCPP_COUNT(2, 495063);
			I(g::parm0) = I(l_ad_monloop);
			QCPP_CALL(495064, 1, qct::ArrayGet_ad_asmonent_24981);
			QCPP_COUNT(4, 495065);
			I(l_locked_8609) = QCPP_LOAD(I(l_return), fld::ad_reset_health);
			I(g::parm0) = I(l_ad_monloop);
			I(g::parm1) = I(l_locked_8609);
			QCPP_CALL(495068, 2, qct::ArraySet_ad_asmonhp_24982);
		}
		// if (ad_asmonent[ad_monloop].ad_bossflag == ad_FALSE) {
		QCPP_COUNT(2, 495069);
		I(g::parm0) = I(l_ad_monloop);
		QCPP_CALL(495070, 1, qct::ArrayGet_ad_asmonent_24981);
		QCPP_COUNT(3, 495071);
		I(l_locked_8609) = QCPP_LOAD(I(l_return), fld::ad_bossflag);
		F(l_locked_8609) = F(l_locked_8609) == F(g::ad_FALSE);
		if (I(l_locked_8609))
		{
			// ad_zerofill_number(self, ad_asmonqty[ad_monloop], "0", " ", " ", "", "");
			QCPP_COUNT(2, 495074);
			I(g::parm0) = I(l_ad_monloop);
			QCPP_CALL(495075, 1, qct::ArrayGet_ad_asmonqty_24983);
			QCPP_COUNT(8, 495076);
			I(g::parm0) = I(g::self);
			I(g::parm1) = I(l_return);
			I(g::parm2) = QSTR(45497, "0");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = 1; // "" (the string table's empty string)
			I(g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL(495083, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			QCPP_COUNT(3, 495084);
			I(g::parm0) = I(g::self);
			I(g::parm1) = QSTR(53739, " ");
			QCPP_CALL(495086, 2, qct::sprint);
			// ad_zerofill_number(self, ad_asmonhp[ad_monloop], "0", " ", " ", "", "");
			QCPP_COUNT(2, 495087);
			I(g::parm0) = I(l_ad_monloop);
			QCPP_CALL(495088, 1, qct::ArrayGet_ad_asmonhp_24984);
			QCPP_COUNT(8, 495089);
			I(g::parm0) = I(g::self);
			I(g::parm1) = I(l_return);
			I(g::parm2) = QSTR(45497, "0");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = 1; // "" (the string table's empty string)
			I(g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL(495096, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			QCPP_COUNT(3, 495097);
			I(g::parm0) = I(g::self);
			I(g::parm1) = QSTR(53739, " ");
			QCPP_CALL(495099, 2, qct::sprint);
			// ad_subtmonhp = ad_asmonhp[ad_monloop] * ad_asmonqty[ad_monloop];
			QCPP_COUNT(2, 495100);
			I(g::parm0) = I(l_ad_monloop);
			QCPP_CALL(495101, 1, qct::ArrayGet_ad_asmonhp_24984);
			QCPP_COUNT(3, 495102);
			I(g::parm0) = I(l_ad_monloop);
			I(l_locked_8609) = I(g::return_);
			QCPP_CALL(495104, 1, qct::ArrayGet_ad_asmonqty_24983);
			QCPP_COUNT(9, 495105);
			F(l_ad_subtmonhp) = F(l_locked_8609) * F(l_return);
			// ad_zerofill_number(self, ad_subtmonhp, "0", " ", " ", " ", " ");
			I(g::parm0) = I(g::self);
			I(g::parm1) = I(l_ad_subtmonhp);
			I(g::parm2) = QSTR(45497, "0");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = QSTR(53739, " ");
			I(g::parm6) = QSTR(53739, " ");
			QCPP_CALL(495113, 7, qct::ad_zerofill_number);
			// else {
			QCPP_COUNT(1, 495114);
			// ad_zerofill_number(self, ad_asmonqty[ad_monloop], "0", " ", " ", "", "");
		}
		else
		{
			QCPP_COUNT(2, 495115);
			I(g::parm0) = I(l_ad_monloop);
			QCPP_CALL(495116, 1, qct::ArrayGet_ad_asmonqty_24985);
			QCPP_COUNT(8, 495117);
			I(g::parm0) = I(g::self);
			I(g::parm1) = I(l_return);
			I(g::parm2) = QSTR(45497, "0");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = 1; // "" (the string table's empty string)
			I(g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL(495124, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			QCPP_COUNT(3, 495125);
			I(g::parm0) = I(g::self);
			I(g::parm1) = QSTR(53739, " ");
			QCPP_CALL(495127, 2, qct::sprint);
			// ad_zerofill_number(self, 0, " ", " ", " ", "", "");
			QCPP_COUNT(8, 495128);
			I(g::parm0) = I(g::self);
			F(g::parm1) = 0.0f;
			I(g::parm2) = QSTR(53739, " ");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = 1; // "" (the string table's empty string)
			I(g::parm6) = 1; // "" (the string table's empty string)
			QCPP_CALL(495135, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
			QCPP_COUNT(3, 495136);
			I(g::parm0) = I(g::self);
			I(g::parm1) = QSTR(53739, " ");
			QCPP_CALL(495138, 2, qct::sprint);
			// ad_zerofill_number(self, 0, " ", " ", " ", " ", " ");
			QCPP_COUNT(8, 495139);
			I(g::parm0) = I(g::self);
			F(g::parm1) = 0.0f;
			I(g::parm2) = QSTR(53739, " ");
			I(g::parm3) = QSTR(53739, " ");
			I(g::parm4) = QSTR(53739, " ");
			I(g::parm5) = QSTR(53739, " ");
			I(g::parm6) = QSTR(53739, " ");
			QCPP_CALL(495146, 7, qct::ad_zerofill_number);
			// sprint(self, " ");
		}
		QCPP_COUNT(3, 495147);
		I(g::parm0) = I(g::self);
		I(g::parm1) = QSTR(53739, " ");
		QCPP_CALL(495149, 2, qct::sprint);
		// sprint(self, ad_asmonent[ad_monloop].classname);
		QCPP_COUNT(2, 495150);
		I(g::parm0) = I(l_ad_monloop);
		QCPP_CALL(495151, 1, qct::ArrayGet_ad_asmonent_24981);
		QCPP_COUNT(3, 495152);
		I(g::parm1) = QCPP_LOAD(I(l_return), fld::classname);
		I(g::parm0) = I(g::self);
		QCPP_CALL(495154, 2, qct::sprint);
		// sprint(self, "\n");
		QCPP_COUNT(3, 495155);
		I(g::parm0) = I(g::self);
		I(g::parm1) = QSTR(11808, "\n");
		QCPP_CALL(495157, 2, qct::sprint);
		// ad_monloop = ad_monloop + 1;
		QCPP_COUNT(2, 495158);
		F(l_ad_monloop) = F(l_ad_monloop) + 1.0f;
	}
	// }
	// if (ad_monarrayfull == ad_TRUE) {
	QCPP_COUNT(2, 495160);
	F(l_locked_8609) = F(l_ad_monarrayfull) == F(g::ad_TRUE);
	if (I(l_locked_8609))
	{
		// sprint(self, " * Monster Array table is incomplete\n");
		QCPP_COUNT(3, 495162);
		I(g::parm0) = I(g::self);
		I(g::parm1) = PR_SetEngineString (" * Monster Array table is incomplete\n");
		QCPP_CALL(495164, 2, qct::sprint);
	}
	// ad_ammostats_monsummary(self);
	QCPP_COUNT(2, 495165);
	I(g::parm0) = I(g::self);
	QCPP_CALL(495166, 1, qct::ad_ammostats_monsummary);
	// };
	QCPP_COUNT(1, 495167);
	QCPP_RETURN(0, 495167); return;
}

// ad/ad_client_advinfo.qc:1227
void ad_display_secrets ()
{
	QCPP_ENTERF(10467, 1);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_secloc_running) {
	if (G->ad_secloc_running != 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint(G->self, QSTR(67110, "[Impulse "));
		// sprint(self, ftos(self.impulse));
		QBUILTIN(qb::ftos, E(G->self)->impulse);
		qc::sprint(G->self, QI(F(OFS_RETURN)));
		// sprint(self, "] cannot work, \bSecret Cam\b active!\n");
		qc::sprint(G->self, QSTR(68011, "] cannot work, .......... active!\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 495190, 0.0f);
	// if (!ad_secloc_cam) ad_secloc_cam = spawn();
	if (!G->ad_secloc_cam)
	{
		G->ad_secloc_cam = QBUILTINI(qb::spawn);
	}
	// ad_secloc_cam.count = 0;
	QSETF(G->ad_secloc_cam, fld::count, 495195, 0.0f);
	// sprint(self, "\n--------------------------------------\n");
	qc::sprint(G->self, QSTR(68012, "\n--------------------------------------\n"));
	// sprint(self, "List of secret locations:\n\n");
	qc::sprint(G->self, QSTR(68013, "List of secret locations:\n\n"));
	// ad_secloc_cam.enemy = find(world, classname, "trigger_secret");
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(55125, "trigger_secret"));
	QSETI(G->ad_secloc_cam, fld::enemy, 495207, I(OFS_RETURN));
	// if (!ad_secloc_cam.enemy) { sprint(self, "No secrets found!\n"); return; }
	if (!E(G->ad_secloc_cam)->enemy)
	{
		qc::sprint(G->self, QSTR(68014, "No secrets found!\n"));
		QCPP_LEAVE(); return;
	}
	// while (ad_secloc_cam.enemy) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!E(G->ad_secloc_cam)->enemy) break;
		// ad_secloc_cam.count = ad_secloc_cam.count + 1;
		QSETF(G->ad_secloc_cam, fld::count, 495219, E(G->ad_secloc_cam)->count + 1.0f);
		// ad_secloc_cam.enemy.cnt = ad_secloc_cam.count;
		QSETF(E(G->ad_secloc_cam)->enemy, fld::cnt, 495223, E(G->ad_secloc_cam)->count);
		// sprint(self, "(");
		qc::sprint(G->self, QSTR(68015, "("));
		// if (ad_secloc_cam.enemy.cnt < 10) sprint(self, "0");
		if (E(E(G->ad_secloc_cam)->enemy)->cnt < 10.0f)
		{
			qc::sprint(G->self, QSTR(53525, "0"));
		}
		// sprint(self, ftos(ad_secloc_cam.enemy.cnt));
		QBUILTIN(qb::ftos, E(E(G->ad_secloc_cam)->enemy)->cnt);
		qc::sprint(G->self, QI(F(OFS_RETURN)));
		// sprint(self, ") = ");
		qc::sprint(G->self, QSTR(68016, ") = "));
		// sprint(self, vtos(ad_secloc_cam.enemy.oldorigin));
		QBUILTIN(qb::vtos, E(E(G->ad_secloc_cam)->enemy)->oldorigin);
		qc::sprint(G->self, QI(F(OFS_RETURN)));
		// if (ad_CheckZeroVector(ad_secloc_cam.enemy.oldorigin)) sprint(self, " [Err]");
		t0 = qc::ad_CheckZeroVector(E(E(G->ad_secloc_cam)->enemy)->oldorigin) != 0.0f;
		if (QI(t0))
		{
			qc::sprint(G->self, QSTR(68017, " [Err]"));
		}
		// if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_OFF) sprint(self, " [Off]");
		if ((float)((int)E(E(G->ad_secloc_cam)->enemy)->ad_estate & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			qc::sprint(G->self, QSTR(68018, " [Off]"));
			// else if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_DISABLE) sprint(self, "[Disabled]");
		}
		else if ((float)((int)E(E(G->ad_secloc_cam)->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			qc::sprint(G->self, QSTR(68019, "[Disabled]"));
		}
		// sprint(self, "\n");
		qc::sprint(G->self, QSTR(53510, "\n"));
		// ad_secloc_cam.enemy = find(ad_secloc_cam.enemy, classname, "trigger_secret");
		QBUILTIN(qb::find, QF(E(G->ad_secloc_cam)->enemy), fld::classname, QSTR(55125, "trigger_secret"));
		QSETI(G->ad_secloc_cam, fld::enemy, 495282, I(OFS_RETURN));
	}
	// }
	// sprint(self, "--------------------------------------\n");
	qc::sprint(G->self, QSTR(67122, "--------------------------------------\n"));
	// sprint(self, "Total secrets found (");
	qc::sprint(G->self, QSTR(68020, "Total secrets found ("));
	// sprint(self, ftos(ad_secloc_cam.count));
	QBUILTIN(qb::ftos, E(G->ad_secloc_cam)->count);
	qc::sprint(G->self, QI(F(OFS_RETURN)));
	// sprint(self, ")\n\n");
	qc::sprint(G->self, QSTR(66973, ")\n\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1280
void ad_FinishSecretCamera ()
{
	QCPP_ENTERF(10468, 3);
	// setmodel (self, ad_MODEL_PLAYER);
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_PLAYER);
	// ad_modelindex_player = self.modelindex;
	G->ad_modelindex_player = E(G->self)->modelindex;
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 495308, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_WALK;
	QSETF(G->self, fld::movetype, 495310, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.takedamage = ad_DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 495312, G->VR_ATT_DAGGER_);
	// self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 495314, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 495316, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.flags = ad_secloc_cam.flags;
	QSETF(G->self, fld::flags, 495319, E(G->ad_secloc_cam)->flags);
	// setorigin(self, ad_secloc_cam.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->ad_secloc_cam)->origin);
	// self.view_ofs = ad_secloc_cam.view_ofs;
	QSETV3(G->self, fld::view_ofs, 495325, E(G->ad_secloc_cam)->view_ofs);
	// self.angles = ad_secloc_cam.angles;
	QSETV3(G->self, fld::angles, 495328, E(G->ad_secloc_cam)->angles);
	// self.v_angle = ad_secloc_cam.v_angle;
	QSETV3(G->self, fld::v_angle, 495331, E(G->ad_secloc_cam)->v_angle);
	// self.fixangle = ad_TRUE;
	QSETF(G->self, fld::fixangle, 495333, G->TRUE_);
	// self.teleport_time = time + 0.2;
	QSETF(G->self, fld::teleport_time, 495336, G->time + 0.200000003f);
	// self.weapon = ad_secloc_cam.weapon;
	QSETF(G->self, fld::weapon, 495339, E(G->ad_secloc_cam)->weapon);
	// self.currentammo = ad_secloc_cam.currentammo;
	QSETF(G->self, fld::currentammo, 495342, E(G->ad_secloc_cam)->currentammo);
	// self.weaponmodel = ad_secloc_cam.weaponmodel;
	QSETI(G->self, fld::weaponmodel, 495345, E(G->ad_secloc_cam)->weaponmodel);
	// self.weaponframe = ad_secloc_cam.weaponframe;
	QSETF(G->self, fld::weaponframe, 495348, E(G->ad_secloc_cam)->weaponframe);
	// ad_secloc_cam.flags = 0;
	QSETF(G->ad_secloc_cam, fld::flags, 495350, 0.0f);
	// ad_secloc_cam.view_ofs = '0 0 0';
	QSETV3(G->ad_secloc_cam, fld::view_ofs, 495352, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_secloc_cam.angles = ad_secloc_cam.v_angle = '0 0 0';
	QSETV3(G->ad_secloc_cam, fld::v_angle, 495354, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->ad_secloc_cam, fld::angles, 495356, glm::vec3(0.0f, 0.0f, 0.0f));
	// ad_secloc_cam.weaponmodel = ad_string_null;
	QSETI(G->ad_secloc_cam, fld::weaponmodel, 495358, G->ad_string_null);
	// ad_secloc_cam.weaponframe = 0;
	QSETF(G->ad_secloc_cam, fld::weaponframe, 495360, 0.0f);
	// ad_secloc_running = ad_FALSE;
	G->ad_secloc_running = G->cVR_OffHand;
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 495363, 0.0f);
	// self.button0 = self.button1 = self.button2 = 0;
	QSETF(G->self, fld::button2, 495365, 0.0f);
	QSETF(G->self, fld::button1, 495367, 0.0f);
	QSETF(G->self, fld::button0, 495369, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1323
void ad_SaveSecretCamera ()
{
	QCPP_ENTERF(10469, 29);
	// ad_secloc_running = ad_TRUE;
	G->ad_secloc_running = G->TRUE_;
	// ad_secloc_cam.flags = self.flags;
	QSETF(G->ad_secloc_cam, fld::flags, 495374, E(G->self)->flags);
	// ad_secloc_cam.origin = self.origin;
	QSETV3(G->ad_secloc_cam, fld::origin, 495377, E(G->self)->origin);
	// ad_secloc_cam.view_ofs = self.view_ofs;
	QSETV3(G->ad_secloc_cam, fld::view_ofs, 495380, E(G->self)->view_ofs);
	// ad_secloc_cam.angles = self.angles;
	QSETV3(G->ad_secloc_cam, fld::angles, 495383, E(G->self)->angles);
	// ad_secloc_cam.v_angle = self.v_angle;
	QSETV3(G->ad_secloc_cam, fld::v_angle, 495386, E(G->self)->v_angle);
	// ad_secloc_cam.weapon = self.weapon;
	QSETF(G->ad_secloc_cam, fld::weapon, 495389, E(G->self)->weapon);
	// ad_secloc_cam.currentammo = self.currentammo;
	QSETF(G->ad_secloc_cam, fld::currentammo, 495392, E(G->self)->currentammo);
	// ad_secloc_cam.weaponmodel = self.weaponmodel;
	QSETI(G->ad_secloc_cam, fld::weaponmodel, 495395, E(G->self)->weaponmodel);
	// ad_secloc_cam.weaponframe = self.weaponframe;
	QSETF(G->ad_secloc_cam, fld::weaponframe, 495398, E(G->self)->weaponframe);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1341
void ad_NextSecretCamera ()
{
	QCPP_ENTERF(10470, 2);
	// if (!ad_secloc_cam.enemy) { ad_FinishSecretCamera(); return; }
	if (!E(G->ad_secloc_cam)->enemy)
	{
		qc::ad_FinishSecretCamera();
		QCPP_LEAVE(); return;
	}
	// ad_secloc_cam.count = ad_secloc_cam.count + 1;
	QSETF(G->ad_secloc_cam, fld::count, 495407, E(G->ad_secloc_cam)->count + 1.0f);
	// ad_secloc_cam.enemy.cnt = ad_secloc_cam.count;
	QSETF(E(G->ad_secloc_cam)->enemy, fld::cnt, 495411, E(G->ad_secloc_cam)->count);
	// if (ad_secloc_cam.enemy.ad_estate & ad_ESTATE_BLOCK)
	if ((float)((int)E(E(G->ad_secloc_cam)->enemy)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		// ad_centerprint_msg3(self, "Secret (", ftos(ad_secloc_cam.enemy.cnt), ") Disabled\n");
		QBUILTIN(qb::ftos, E(E(G->ad_secloc_cam)->enemy)->cnt);
		QBUILTIN(qb::ad_centerprint_msg3, G->self, QSTR(68021, "Secret ("), F(OFS_RETURN), QSTR(68022, ") Disabled\n"));
		// else
		// ad_centerprint_msg3(self, "Secret (", ftos(ad_secloc_cam.enemy.cnt), ")\n");
	}
	else
	{
		QBUILTIN(qb::ftos, E(E(G->ad_secloc_cam)->enemy)->cnt);
		QBUILTIN(qb::ad_centerprint_msg3, G->self, QSTR(68021, "Secret ("), F(OFS_RETURN), QSTR(62831, ")\n"));
		// setorigin(self, ad_secloc_cam.enemy.oldorigin);
	}
	QBUILTIN(qb::setorigin, G->self, E(E(G->ad_secloc_cam)->enemy)->oldorigin);
	// ad_secloc_cam.enemy = find(ad_secloc_cam.enemy, classname, "trigger_secret");
	QBUILTIN(qb::find, QF(E(G->ad_secloc_cam)->enemy), fld::classname, QSTR(55125, "trigger_secret"));
	QSETI(G->ad_secloc_cam, fld::enemy, 495443, I(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1360
void ad_CheckSecretCamera ()
{
	QCPP_ENTERF(10471, 1);
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (!ad_secloc_running) return;
	if (!QI(G->ad_secloc_running))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.waitmin > time) return;  // delay input
	if (E(G->self)->waitmin > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.button1 || self.button2) {
	t0 = E(G->self)->button1;
	if (t0 || E(G->self)->button2)
	{
		// ad_FinishSecretCamera();
		qc::ad_FinishSecretCamera();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (self.button0) {
	if (E(G->self)->button0 != 0.0f)
	{
		// self.button0 = self.button1 = self.button2 = 0;
		QSETF(G->self, fld::button2, 495466, 0.0f);
		QSETF(G->self, fld::button1, 495468, 0.0f);
		QSETF(G->self, fld::button0, 495470, 0.0f);
		// self.waitmin = time + 0.5;
		QSETF(G->self, fld::waitmin, 495473, G->time + 0.5f);
		// ad_NextSecretCamera();
		qc::ad_NextSecretCamera();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_advinfo.qc:1381
void ad_display_secretlocs ()
{
	QCPP_ENTERF(10472, 1);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_secloc_running) return;
	if (G->ad_secloc_running != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 495488, 0.0f);
	// if (!ad_secloc_cam) ad_secloc_cam = spawn();
	if (!G->ad_secloc_cam)
	{
		G->ad_secloc_cam = QBUILTINI(qb::spawn);
	}
	// ad_secloc_cam.count = 0;
	QSETF(G->ad_secloc_cam, fld::count, 495493, 0.0f);
	// ad_secloc_cam.enemy = find(world, classname, "trigger_secret");
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(55125, "trigger_secret"));
	QSETI(G->ad_secloc_cam, fld::enemy, 495499, I(OFS_RETURN));
	// if (!ad_secloc_cam.enemy) { sprint(self, "No secrets found!\n"); return; }
	if (!E(G->ad_secloc_cam)->enemy)
	{
		qc::sprint(G->self, QSTR(68014, "No secrets found!\n"));
		QCPP_LEAVE(); return;
	}
	// ad_SaveSecretCamera();
	qc::ad_SaveSecretCamera();
	// self.flags = self.flags + (ad_FL_NOTARGET || ad_FL_GODMODE);
	QSETF(G->self, fld::flags, 495510, E(G->self)->flags + 1.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 495516, t0);
	// self.view_ofs = self.velocity = self.avelocity = '0 0 0';
	QSETV3(G->self, fld::avelocity, 495518, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::velocity, 495520, glm::vec3(0.0f, 0.0f, 0.0f));
	QSETV3(G->self, fld::view_ofs, 495522, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.solid = ad_SOLID_NOT;
	QSETF(G->self, fld::solid, 495524, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // no more movement
	QSETF(G->self, fld::movetype, 495526, 0.0f);
	// self.takedamage = ad_DAMAGE_NO;  // no more damage
	QSETF(G->self, fld::takedamage, 495528, 0.0f);
	// setmodel(self, ad_MODEL_EMPTY);  // Hide player model
	QBUILTIN(qb::setmodel, G->self, G->ad_MODEL_EMPTY);
	// setsize(self, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// self.weaponmodel = ad_string_null;  // No vmodel updates
	QSETI(G->self, fld::weaponmodel, 495537, G->ad_string_null);
	// self.frame = self.weaponframe = 0; // reset all frames
	QSETF(G->self, fld::weaponframe, 495539, 0.0f);
	QSETF(G->self, fld::frame, 495541, 0.0f);
	// ad_NextSecretCamera();
	qc::ad_NextSecretCamera();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_nailqty ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_nailqty (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_shellqty ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_shellqty (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_cellqty ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_cellqty (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_rockqty ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_rockqty (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonent ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonent (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonqty ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonhp ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_asmonent ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonent (F(OFS_PARM0));
}
void ArrayGet_ad_asmonhp ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonhp (F(OFS_PARM0));
}
void ArrayGet_ad_asmonqty ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty (F(OFS_PARM0));
}
void ArraySet_ad_asmonqty_24977 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty_24977 (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonent_24978 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonent_24978 (F(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonqty_24979 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonqty_24979 (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_asmonhp_24980 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp_24980 (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_asmonent_24981 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonent_24981 (F(OFS_PARM0));
}
void ArraySet_ad_asmonhp_24982 ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_asmonhp_24982 (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_asmonqty_24983 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty_24983 (F(OFS_PARM0));
}
void ArrayGet_ad_asmonhp_24984 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonhp_24984 (F(OFS_PARM0));
}
void ArrayGet_ad_asmonqty_24985 ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_asmonqty_24985 (F(OFS_PARM0));
}
void ad_zerofill_number ()
{
	float *const qg = qcvm->globals;
	qc::ad_zerofill_number (I(OFS_PARM0), F(OFS_PARM1), I(OFS_PARM2), I(OFS_PARM3), I(OFS_PARM4), I(OFS_PARM5), I(OFS_PARM6));
	QCPP_DONEG();
}
void ad_display_ammostats ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_ammostats ();
	QCPP_DONEG();
}
void ad_ammostats_phase1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_phase1 ();
	QCPP_DONEG();
}
void ad_ammostats_phase2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_phase2 ();
	QCPP_DONEG();
}
void ad_ammostats_monsummary ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_monsummary (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ammostats_artsummary ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_artsummary (I(OFS_PARM0));
	QCPP_DONEG();
}
void ad_ammostats_phase3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_phase3 ();
	QCPP_DONEG();
}
void ad_ammostats_phase4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_phase4 ();
	QCPP_DONEG();
}
void ad_ammostats_phase5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_ammostats_phase5 ();
	QCPP_DONEG();
}
void ad_display_monsleft ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_monsleft ();
	QCPP_DONEG();
}
void ad_display_monsqty ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_monsqty ();
	QCPP_DONEG();
}
void ad_display_secrets ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_secrets ();
	QCPP_DONEG();
}
void ad_FinishSecretCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_FinishSecretCamera ();
	QCPP_DONEG();
}
void ad_SaveSecretCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_SaveSecretCamera ();
	QCPP_DONEG();
}
void ad_NextSecretCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_NextSecretCamera ();
	QCPP_DONEG();
}
void ad_CheckSecretCamera ()
{
	float *const qg = qcvm->globals;
	qc::ad_CheckSecretCamera ();
	QCPP_DONEG();
}
void ad_display_secretlocs ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_secretlocs ();
	QCPP_DONEG();
}
} // namespace qct
