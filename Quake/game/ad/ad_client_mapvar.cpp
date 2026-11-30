// ad_client_mapvar.cpp -- the game code of QuakeC's ad/ad_client_mapvar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
constexpr int ad_mapvar = 26706;
constexpr int ad_bitflags = 26682;
} // namespace g
namespace fld
{
constexpr int impulse = 68;
constexpr int lefty = 471;
constexpr int targetname = 91;
constexpr int ad_oldenemy = 3030;
constexpr int frame = 30;
constexpr int ad_attack_finished = 3034;
constexpr int count = 527;
constexpr int cnt = 519;
constexpr int use = 43;
constexpr int ad_estate_use = 3342;
constexpr int ad_estate = 3338;
constexpr int ad_classtype = 3226;
constexpr int style = 461;
constexpr int target = 90;
constexpr int message = 99;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int spawnflags = 89;
constexpr int wait = 511;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_idle_soundcom2 = 3510;
constexpr int ad_target2 = 3220;
constexpr int ad_message2 = 3217;
constexpr int ad_estate_fire = 3343;
} // namespace fld
namespace qb
{
constexpr int error = 9;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int ftos = 23;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_client_mapvar.qc:23
void ArraySet_ad_bitflags (float indexs___, float value___)
{
	QCPP_ENTERF(24963, 2);
	// float ad_bitflags[24];    // Bitflag values
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 24.0f))
		{
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 7.0f)
				{
					if (indexs___ < 4.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->ad_bitflags[0] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_bitflags[1] = value___;
							QCPP_LEAVE(); return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_bitflags[2] = value___;
							QCPP_LEAVE(); return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_bitflags[3] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_bitflags[4] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_bitflags[5] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_bitflags[6] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_bitflags[7] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_bitflags[8] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_bitflags[9] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_bitflags[10] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_bitflags[11] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 19.0f)
			{
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->ad_bitflags[12] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 14.0f)
					{
						G->ad_bitflags[13] = value___;
						QCPP_LEAVE(); return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_bitflags[14] = value___;
						QCPP_LEAVE(); return;
					}
				}
				if (indexs___ < 16.0f)
				{
					G->ad_bitflags[15] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 17.0f)
				{
					G->ad_bitflags[16] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_bitflags[17] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				if (indexs___ < 19.0f)
				{
					G->ad_bitflags[18] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 20.0f)
				{
					G->ad_bitflags[19] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_bitflags[20] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 22.0f)
			{
				G->ad_bitflags[21] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 23.0f)
			{
				G->ad_bitflags[22] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_bitflags[23] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:24
void ArraySet_ad_mapvar (float indexs___, float value___)
{
	QCPP_ENTERF(24964, 2);
	// float ad_mapvar[6];    // Map variables stored in savefile
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->ad_mapvar[0] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 2.0f)
				{
					G->ad_mapvar[1] = value___;
					QCPP_LEAVE(); return;
				}
				if (indexs___ < 3.0f)
				{
					G->ad_mapvar[2] = value___;
					QCPP_LEAVE(); return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->ad_mapvar[3] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 5.0f)
			{
				G->ad_mapvar[4] = value___;
				QCPP_LEAVE(); return;
			}
			if (indexs___ < 6.0f)
			{
				G->ad_mapvar[5] = value___;
				QCPP_LEAVE(); return;
			}
		}
	}
	QBUILTIN(qb::error, QSTR(76599, "bounds check failed\n"));
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:24
void ArrayGet_ad_mapvar (float __indexg)
{
	QCPP_ENTERF(24965, 2);
	// float ad_mapvar[6];    // Map variables stored in savefile
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG(g::ad_mapvar); return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG(g::ad_mapvar + 1); return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG(g::ad_mapvar + 2); return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG(g::ad_mapvar + 3); return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG(g::ad_mapvar + 4); return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG(g::ad_mapvar + 5); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 6.0f));
	QCPP_RETURNG(g::ad_mapvar + 5); return;
}

// ad/ad_client_mapvar.qc:23
void ArrayGet_ad_bitflags (float __indexg)
{
	QCPP_ENTERF(24966, 2);
	// float ad_bitflags[24];    // Bitflag values
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 13.0f)
		{
			if (__indexg < 7.0f)
			{
				if (__indexg < 4.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG(g::ad_bitflags); return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG(g::ad_bitflags + 1); return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG(g::ad_bitflags + 2); return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 3); return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 4); return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 5); return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 6); return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 7); return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 8); return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 9); return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 10); return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 11); return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 12); return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 13); return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG(g::ad_bitflags + 14); return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 15); return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 16); return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 17); return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 18); return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 19); return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG(g::ad_bitflags + 20); return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG(g::ad_bitflags + 21); return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG(g::ad_bitflags + 22); return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG(g::ad_bitflags + 23); return;
		}
	}
	QBUILTIN(qb::error, QBUILTINF(qb::sprintf, QSTR(76598, "bounds check failed (0 <= %g < %g is false)\n"), __indexg, 24.0f));
	QCPP_RETURNG(g::ad_bitflags + 23); return;
}


// ad/ad_client_mapvar.qc:72
void ad_mapvar_setuparray ()
{
	QCPP_ENTERF(10333, 2);
	float ad_bitindex, ad_bitpow;
	// ad_bitindex = 0; ad_bitpow = 1;
	ad_bitindex = 0.0f;
	ad_bitpow = 1.0f;
	// while (ad_bitindex < 24) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_bitindex < 24.0f)) break;
		// ad_bitflags[ad_bitindex] = ad_bitpow;
		qc::ArraySet_ad_bitflags(ad_bitindex, ad_bitpow);
		// ad_bitpow = ad_bitpow * 2;
		ad_bitpow = ad_bitpow * 2.0f;
		// ad_bitindex = ad_bitindex + 1;
		ad_bitindex = ad_bitindex + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:87
void ad_mapvar_reset ()
{
	QCPP_ENTERF(10334, 1);
	float ad_mapv_bank;
	// ad_mapv_bank = 0;
	ad_mapv_bank = 0.0f;
	// while (ad_mapv_bank < ad_MAPV_BLCK) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_mapv_bank < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// ad_mapvar[ad_mapv_bank] = 0;
		qc::ArraySet_ad_mapvar(ad_mapv_bank, 0.0f);
		// ad_mapv_bank = ad_mapv_bank + 1;
		ad_mapv_bank = ad_mapv_bank + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:100
float ad_query_mapvar (float ad_mapv_indx)
{
	QCPP_ENTERF(10335, 2);
	float ad_mapv_bank, ad_mapv_cell, ad_mapv_bit, t0;
	// ad_mapv_bank = floor(ad_mapv_indx/ad_MAPV_BITS);
	ad_mapv_bank = qbi::floor(ad_mapv_indx / G->VR_GUARD_NEAR_);
	// ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank*ad_MAPV_BITS);
	ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank * G->VR_GUARD_NEAR_);
	// if (ad_mapv_bank < 0 || ad_mapv_bank >= ad_MAPV_BLCK) ad_mapv_bank = 0;
	if ((ad_mapv_bank < 0.0f) || (ad_mapv_bank >= G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		ad_mapv_bank = 0.0f;
	}
	// if (ad_mapv_cell < 0 || ad_mapv_cell >= ad_MAPV_BITS) ad_mapv_cell = 0;
	if ((ad_mapv_cell < 0.0f) || (ad_mapv_cell >= G->VR_GUARD_NEAR_))
	{
		ad_mapv_cell = 0.0f;
	}
	// ad_mapv_bit = ad_mapvar[ad_mapv_bank] & ad_bitflags[ad_mapv_cell];
	qc::ArrayGet_ad_mapvar(ad_mapv_bank);
	t0 = F(OFS_RETURN);
	ad_mapv_bit = (float)((int)t0 & (int)(qc::ArrayGet_ad_bitflags(ad_mapv_cell), F(OFS_RETURN)));
	// if (ad_mapv_bit > 0) return ad_TRUE;
	if (ad_mapv_bit > 0.0f)
	{
		return QRET(G->TRUE_);
	}
	// else return ad_FALSE;
	return QRET(0.0f);
}

// ad/ad_client_mapvar.qc:126
void ad_update_mapvar (float ad_mapv_indx, float ad_mapv_val)
{
	QCPP_ENTERF(10336, 2);
	float ad_mapv_bank, ad_mapv_cell, t0, t1;
	// ad_mapv_bank = floor(ad_mapv_indx/ad_MAPV_BITS);
	ad_mapv_bank = qbi::floor(ad_mapv_indx / G->VR_GUARD_NEAR_);
	// ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank*ad_MAPV_BITS);
	ad_mapv_cell = ad_mapv_indx - (ad_mapv_bank * G->VR_GUARD_NEAR_);
	// if (ad_mapv_bank < 0 || ad_mapv_bank >= ad_MAPV_BLCK) ad_mapv_bank = 0;
	if ((ad_mapv_bank < 0.0f) || (ad_mapv_bank >= G->QVR_HS_RIGHT_HIP_HOLSTER_))
	{
		ad_mapv_bank = 0.0f;
	}
	// if (ad_mapv_cell < 0 || ad_mapv_cell >= ad_MAPV_BITS) ad_mapv_cell = 0;
	if ((ad_mapv_cell < 0.0f) || (ad_mapv_cell >= G->VR_GUARD_NEAR_))
	{
		ad_mapv_cell = 0.0f;
	}
	// ad_mapvar[ad_mapv_bank] = ad_mapvar[ad_mapv_bank] - (ad_mapvar[ad_mapv_bank] & ad_bitflags[ad_mapv_cell]);
	qc::ArrayGet_ad_mapvar(ad_mapv_bank);
	t0 = F(OFS_RETURN);
	qc::ArrayGet_ad_mapvar(ad_mapv_bank);
	t1 = F(OFS_RETURN);
	t1 = (float)((int)t1 & (int)(qc::ArrayGet_ad_bitflags(ad_mapv_cell), F(OFS_RETURN)));
	qc::ArraySet_ad_mapvar(ad_mapv_bank, t0 - t1);
	// if (ad_mapv_val == ad_TRUE) {
	if (ad_mapv_val == G->TRUE_)
	{
		// ad_mapvar[ad_mapv_bank] = ad_mapvar[ad_mapv_bank] | ad_bitflags[ad_mapv_cell];
		qc::ArrayGet_ad_mapvar(ad_mapv_bank);
		t0 = F(OFS_RETURN);
		t0 = (float)((int)t0 | (int)(qc::ArrayGet_ad_bitflags(ad_mapv_cell), F(OFS_RETURN)));
		qc::ArraySet_ad_mapvar(ad_mapv_bank, t0);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:148
void ad_mapvar_range (glm::vec3 ad_mapv_range)
{
	QCPP_ENTERF(10337, 2);
	float ad_mapv_swap, ad_mapv_loop;
	glm::vec3 ad_mapv_dest;
	// ad_mapv_dest_x = fabs(rint(ad_mapv_range_x));
	ad_mapv_dest.x = qbi::fabs(qbi::rint(ad_mapv_range.x));
	// ad_mapv_dest_y = fabs(rint(ad_mapv_range_y));
	ad_mapv_dest.y = qbi::fabs(qbi::rint(ad_mapv_range.y));
	// ad_mapv_dest_z = fabs(rint(ad_mapv_range_z));
	ad_mapv_dest.z = qbi::fabs(qbi::rint(ad_mapv_range.z));
	// if (ad_mapv_dest_x >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (ad_mapv_dest.x >= 132.0f)
	{
		// ad_mapv_dest_x = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		ad_mapv_dest.x = 131.0f;
	}
	// if (ad_mapv_dest_y >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (ad_mapv_dest.y >= 132.0f)
	{
		// ad_mapv_dest_y = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		ad_mapv_dest.y = 131.0f;
	}
	// if (ad_mapv_dest_z > 1) ad_mapv_dest_z = 1;
	if (ad_mapv_dest.z > 1.0f)
	{
		ad_mapv_dest.z = 1.0f;
	}
	// if (ad_mapv_dest_x > ad_mapv_dest_y) {
	if (ad_mapv_dest.x > ad_mapv_dest.y)
	{
		// ad_mapv_swap = ad_mapv_dest_x;
		ad_mapv_swap = ad_mapv_dest.x;
		// ad_mapv_dest_x = ad_mapv_dest_y;
		ad_mapv_dest.x = ad_mapv_dest.y;
		// ad_mapv_dest_y = ad_mapv_swap;
		ad_mapv_dest.y = ad_mapv_swap;
	}
	// ad_mapv_loop = ad_mapv_dest_x;
	ad_mapv_loop = ad_mapv_dest.x;
	// while (ad_mapv_loop <= ad_mapv_dest_y) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_mapv_loop <= ad_mapv_dest.y)) break;
		// ad_update_mapvar(ad_mapv_loop, ad_mapv_dest_z);
		qc::ad_update_mapvar(ad_mapv_loop, ad_mapv_dest.z);
		// ad_mapv_loop = ad_mapv_loop + 1;
		ad_mapv_loop = ad_mapv_loop + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:183
void ad_display_mapvar ()
{
	QCPP_ENTERF(10338, 3);
	float ad_loopbank, ad_loopcell, ad_loopspace, ad_loopval;
	// if ( !(self.flags & ad_FL_CLIENT) ) return;
	if (!QI((float)((int)E(G->self)->flags & (int)G->FL_CLIENT_)))
	{
		QCPP_LEAVE(); return;
	}
	// if (ad_developer == 0) {
	if (G->ad_developer == 0.0f)
	{
		// sprint(self,"\b[IMPULSE]\b Only works in developer mode!\n");
		qc::sprint(G->self, QSTR(67769, "......... Only works in developer mode!\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!ad_mapvar_cvar) {
	if (!QI(G->ad_mapvar_cvar))
	{
		// sprint(self,"\b[MAPVAR]\b System has not been setup yet!\n");
		qc::sprint(G->self, QSTR(67770, "........ System has not been setup yet!\n"));
		// return;
		QCPP_LEAVE(); return;
	}
	// self.impulse = 0;
	QSETF(G->self, fld::impulse, 483940, 0.0f);
	// ad_loopbank = ad_loopcell = 0;
	ad_loopcell = 0.0f;
	ad_loopbank = 0.0f;
	// dprint("\n\b[MAPVAR]\b Current System Values\n");
	QBUILTIN(qb::dprint, QSTR(67771, "\n........ Current System Values\n"));
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// while (ad_loopbank < ad_MAPV_BLCK) {
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(ad_loopbank < G->QVR_HS_RIGHT_HIP_HOLSTER_)) break;
		// dprint("Bank "); dprint(ftos(ad_loopbank)); dprint(" - ");
		QBUILTIN(qb::dprint, QSTR(67772, "Bank "));
		QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_loopbank));
		QBUILTIN(qb::dprint, QSTR(67773, " - "));
		// ad_loopcell = 0; ad_loopspace = 4;
		ad_loopcell = 0.0f;
		ad_loopspace = 4.0f;
		// while (ad_loopcell < ad_MAPV_BITS) {
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(ad_loopcell < G->VR_GUARD_NEAR_)) break;
			// ad_loopval = ad_query_mapvar((ad_loopbank*ad_MAPV_BITS)+ad_loopcell);
			ad_loopval = qc::ad_query_mapvar((ad_loopbank * G->VR_GUARD_NEAR_) + ad_loopcell);
			// dprint(ftos(ad_loopval));
			QBUILTIN(qb::dprint, QBUILTINF(qb::ftos, ad_loopval));
			// ad_loopcell = ad_loopcell+1;
			ad_loopcell = ad_loopcell + 1.0f;
			// if (ad_loopcell == ad_loopspace) {
			if (!(ad_loopcell == ad_loopspace)) continue;
			// dprint(" ");
			QBUILTIN(qb::dprint, QSTR(53739, " "));
			// ad_loopspace = ad_loopspace+4;
			ad_loopspace = ad_loopspace + 4.0f;
		}
		// }
		// dprint("\n");
		QBUILTIN(qb::dprint, QSTR(53510, "\n"));
		// ad_loopbank = ad_loopbank+1;
		ad_loopbank = ad_loopbank + 1.0f;
	}
	// }
	// dprint("--------------------------------------\n");
	QBUILTIN(qb::dprint, QSTR(67122, "--------------------------------------\n"));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:225
void ad_trigger_mapvar_base_use ()
{
	QCPP_ENTERF(10339, 4);
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)E(G->self)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_finished > time) return;
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.style == ad_MAPV_UPDATE) {
	if (E(G->self)->style == G->VR_ATT_DAGGER_)
	{
		// self.lefty = self.cnt;
		QSETF(G->self, fld::lefty, 483997, E(G->self)->cnt);
		// ad_update_mapvar(self.count, self.cnt);
		qc::ad_update_mapvar(E(G->self)->count, E(G->self)->cnt);
		// else if (self.style == ad_MAPV_TOGGLE) {
	}
	else if (E(G->self)->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.lefty = ad_query_mapvar(self.count);
		F(OFS_RETURN) = qc::ad_query_mapvar(E(G->self)->count);
		QSETF(G->self, fld::lefty, 484008, F(OFS_RETURN));
		// self.lefty = 1 - self.lefty;
		QSETF(G->self, fld::lefty, 484012, 1.0f - E(G->self)->lefty);
		// ad_update_mapvar(self.count, self.lefty);
		qc::ad_update_mapvar(E(G->self)->count, E(G->self)->lefty);
		// else {
		// self.lefty = ad_query_mapvar(self.count);
	}
	else
	{
		F(OFS_RETURN) = qc::ad_query_mapvar(E(G->self)->count);
		QSETF(G->self, fld::lefty, 484020, F(OFS_RETURN));
		// if (self.lefty == ad_FALSE) {
	}
	if (E(G->self)->lefty == G->cVR_OffHand)
	{
		// if (self.target != "") ad_trigger_strs(self.target, ad_activator);
		if (QI(QCPP_SNE(E(G->self)->target, QSTR(53425, ""))))
		{
			qc::ad_trigger_strs(QI(QF(E(G->self)->target)), G->ad_activator);
		}
		// else {
		// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, ad_activator);
	}
	else if (QI(QCPP_SNE(E(G->self)->ad_target2, QSTR(53425, ""))))
	{
		qc::ad_trigger_strs(QI(QF(E(G->self)->ad_target2)), G->ad_activator);
	}
	// if (self.noise != "") {
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		// if (!self.ad_oldenemy)
		if (!E(G->self)->ad_oldenemy)
		{
			// self.ad_oldenemy = find(world, targetname, self.noise);
			QBUILTIN(qb::find, G->world, fld::targetname, QF(E(G->self)->noise));
			QSETI(G->self, fld::ad_oldenemy, 484047, I(OFS_RETURN));
		}
		// if (self.ad_oldenemy.ad_bsporigin) {
		if (E(E(G->self)->ad_oldenemy)->ad_bsporigin != 0.0f)
		{
			// if (self.lefty == ad_TRUE) self.ad_oldenemy.frame = 0;
			if (E(G->self)->lefty == G->TRUE_)
			{
				QSETF(E(G->self)->ad_oldenemy, fld::frame, 484057, 0.0f);
				// else self.ad_oldenemy.frame = 1;
			}
			else
			{
				QSETF(E(G->self)->ad_oldenemy, fld::frame, 484061, 1.0f);
				// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			}
		}
	}
	if (E(G->self)->wait < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_finished, 484066, G->ad_LARGE_TIMER);
		// };
		QCPP_LEAVE(); return;
	}
	// else self.ad_attack_finished = time + self.wait;
	QSETF(G->self, fld::ad_attack_finished, 484071, G->time + E(G->self)->wait);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:275
void ad_trigger_mapvar_base ()
{
	QCPP_ENTERF(10340, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "") dprint("\b[MAPVAR]\b Missing targetname!\n");
	if (QCPP_SEQ(E(G->self)->targetname, QSTR(53425, "")))
	{
		QBUILTIN(qb::dprint, QSTR(67774, "........ Missing targetname!\n"));
	}
	// self.count = fabs(rint(self.count));
	F(OFS_RETURN) = qbi::fabs(qbi::rint(E(G->self)->count));
	QSETF(G->self, fld::count, 484083, F(OFS_RETURN));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (E(G->self)->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		QSETF(G->self, fld::count, 484088, 131.0f);
	}
	// if (self.cnt < ad_FALSE || self.cnt > ad_TRUE) self.cnt = ad_FALSE;
	t0 = QI(E(G->self)->cnt < G->cVR_OffHand);
	if (!t0)
	{
		t1 = E(G->self)->cnt > G->TRUE_;
	}
	if (QF(t0) || t1)
	{
		QSETF(G->self, fld::cnt, 484097, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI(QCPP_SNE(E(G->self)->targetname, QSTR(53425, ""))))
	{
		QSETI(G->self, fld::use, 484102, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_mapvar_base_use;
	QSETI(G->self, fld::ad_estate_use, 484104, G->ad_trigger_mapvar_base_use);
	// self.ad_estate = ad_ESTATE_ON;
	QSETF(G->self, fld::ad_estate, 484106, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:296
void ad_trigger_mapvar_query ()
{
	QCPP_ENTERF(10341, 5);
	// self.ad_classtype = ad_CT_MAPVAR;
	QSETF(G->self, fld::ad_classtype, 484109, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_QUERY;
	QSETF(G->self, fld::style, 484111, G->TRUE_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:304
void ad_trigger_mapvar_update ()
{
	QCPP_ENTERF(10342, 5);
	// self.ad_classtype = ad_CT_MAPVAR;
	QSETF(G->self, fld::ad_classtype, 484115, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_UPDATE;
	QSETF(G->self, fld::style, 484117, G->VR_ATT_DAGGER_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:312
void ad_trigger_mapvar_toggle ()
{
	QCPP_ENTERF(10343, 5);
	// self.ad_classtype = ad_CT_MAPVAR;
	QSETF(G->self, fld::ad_classtype, 484121, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_TOGGLE;
	QSETF(G->self, fld::style, 484123, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:341
void ad_trigger_mapvar_multiple_fire ()
{
	QCPP_ENTERF(10344, 3);
	// if (self.ad_attack_finished > time) return; // Trigger once?
	if (E(G->self)->ad_attack_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// self.lefty = ad_query_mapvar(self.count);
	F(OFS_RETURN) = qc::ad_query_mapvar(E(G->self)->count);
	QSETF(G->self, fld::lefty, 484133, F(OFS_RETURN));
	// if (self.lefty == ad_FALSE) {
	if (E(G->self)->lefty == G->cVR_OffHand)
	{
		// self.target = self.ad_idle_sound;
		QSETI(G->self, fld::target, 484139, E(G->self)->ad_idle_sound);
		// self.message = self.ad_idle_soundcom;
		QSETI(G->self, fld::message, 484142, E(G->self)->ad_idle_soundcom);
		// else {
		// self.target = self.ad_idle_sound2;
	}
	else
	{
		QSETI(G->self, fld::target, 484146, E(G->self)->ad_idle_sound2);
		// self.message = self.ad_idle_soundcom2;
		QSETI(G->self, fld::message, 484149, E(G->self)->ad_idle_soundcom2);
		// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	if (QI(QCPP_SNE(E(G->self)->noise, QSTR(53425, ""))))
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise)), 1.0f, G->TRUE_);
	}
	// ad_activator = self.ad_bmodel_act;
	G->ad_activator = E(G->self)->ad_bmodel_act;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets();
	// if (self.wait > 0) {
	if (E(G->self)->wait > 0.0f)
	{
		// self.ad_attack_finished = time + self.wait;
		QSETF(G->self, fld::ad_attack_finished, 484167, G->time + E(G->self)->wait);
		// self.nextthink = self.ad_attack_finished;
		QSETF(G->self, fld::nextthink, 484170, E(G->self)->ad_attack_finished);
		// self.think = self.ad_estate_on;
		QSETI(G->self, fld::think, 484173, E(G->self)->ad_estate_on);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	QSETF(G->self, fld::ad_attack_finished, 484176, G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD(E(G->self)->ad_estate_off);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_client_mapvar.qc:378
void ad_trigger_mapvar_multiple ()
{
	QCPP_ENTERF(10345, 1);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.lefty = 0;
	QSETF(G->self, fld::lefty, 484185, 0.0f);
	// if (self.spawnflags & ad_MAPV_MONSTERS) self.lefty = self.lefty | ad_MAPV_MONSTERS;
	if ((float)((int)E(G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		QSETF(G->self, fld::lefty, 484193, (float)((int)E(G->self)->lefty | (int)G->FL_MONSTER_));
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.lefty = self.lefty | ad_ENT_STARTOFF;
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		QSETF(G->self, fld::lefty, 484201, (float)((int)E(G->self)->lefty | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	// self.spawnflags = self.lefty;
	QSETF(G->self, fld::spawnflags, 484204, E(G->self)->lefty);
	// self.count = fabs(rint(self.count));
	F(OFS_RETURN) = qbi::fabs(qbi::rint(E(G->self)->count));
	QSETF(G->self, fld::count, 484210, F(OFS_RETURN));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (E(G->self)->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		QSETF(G->self, fld::count, 484215, 131.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds();
	// self.ad_classtype = ad_CT_MAPVAR;
	QSETF(G->self, fld::ad_classtype, 484218, G->VR_BUZZ_FLING_);
	// ad_InitTrigger ();
	qc::ad_InitTrigger();
	// if (!self.wait) self.wait = 0.2;
	if (!QI(E(G->self)->wait))
	{
		QSETF(G->self, fld::wait, 484223, 0.200000003f);
	}
	// self.ad_idle_sound = self.target;
	QSETI(G->self, fld::ad_idle_sound, 484226, E(G->self)->target);
	// self.ad_idle_sound2 = self.ad_target2;
	QSETI(G->self, fld::ad_idle_sound2, 484229, E(G->self)->ad_target2);
	// self.ad_idle_soundcom = self.message;
	QSETI(G->self, fld::ad_idle_soundcom, 484232, E(G->self)->message);
	// self.ad_idle_soundcom2 = self.ad_message2;
	QSETI(G->self, fld::ad_idle_soundcom2, 484235, E(G->self)->ad_message2);
	// self.target = ""; self.ad_target2 = "";
	QSETI(G->self, fld::target, 484237, QSTR(53425, ""));
	QSETI(G->self, fld::ad_target2, 484239, QSTR(53425, ""));
	// self.message = ""; self.ad_message2 = "";
	QSETI(G->self, fld::message, 484241, QSTR(53425, ""));
	QSETI(G->self, fld::ad_message2, 484243, QSTR(53425, ""));
	// self.ad_estate_fire = ad_trigger_mapvar_multiple_fire;
	QSETI(G->self, fld::ad_estate_fire, 484245, G->ad_trigger_mapvar_multiple_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_bitflags ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_bitflags (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArraySet_ad_mapvar ()
{
	float *const qg = qcvm->globals;
	qc::ArraySet_ad_mapvar (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ArrayGet_ad_mapvar ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_mapvar (F(OFS_PARM0));
}
void ArrayGet_ad_bitflags ()
{
	float *const qg = qcvm->globals;
	qc::ArrayGet_ad_bitflags (F(OFS_PARM0));
}
void ad_mapvar_setuparray ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapvar_setuparray ();
	QCPP_DONEG();
}
void ad_mapvar_reset ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapvar_reset ();
	QCPP_DONEG();
}
void ad_query_mapvar ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::ad_query_mapvar (F(OFS_PARM0));
}
void ad_update_mapvar ()
{
	float *const qg = qcvm->globals;
	qc::ad_update_mapvar (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void ad_mapvar_range ()
{
	float *const qg = qcvm->globals;
	qc::ad_mapvar_range (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_display_mapvar ()
{
	float *const qg = qcvm->globals;
	qc::ad_display_mapvar ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_base_use ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_base_use ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_base ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_base ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_query ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_query ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_update ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_update ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_toggle ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_toggle ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_multiple_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_multiple_fire ();
	QCPP_DONEG();
}
void ad_trigger_mapvar_multiple ()
{
	float *const qg = qcvm->globals;
	qc::ad_trigger_mapvar_multiple ();
	QCPP_DONEG();
}
} // namespace qct
