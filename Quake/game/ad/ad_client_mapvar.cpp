// ad_client_mapvar.cpp -- the game code of QuakeC's ad/ad_client_mapvar.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_triggers.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client_mapvar.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_mapvar = 26706;
constexpr int ad_bitflags = 26682;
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
constexpr int ad_mapvar_setuparray = 10333;
constexpr int ad_mapvar_reset = 10334;
constexpr int ad_query_mapvar = 10335;
constexpr int ad_update_mapvar = 10336;
constexpr int ad_mapvar_range = 10337;
constexpr int ad_display_mapvar = 10338;
constexpr int ad_trigger_mapvar_base_use = 10339;
constexpr int ad_trigger_mapvar_base = 10340;
constexpr int ad_trigger_mapvar_query = 10341;
constexpr int ad_trigger_mapvar_update = 10342;
constexpr int ad_trigger_mapvar_toggle = 10343;
constexpr int ad_trigger_mapvar_multiple_fire = 10344;
constexpr int ad_trigger_mapvar_multiple = 10345;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm bank {67772}; // "Bank "
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm missing_targetname_nl {67774}; // "........ Missing targetname!\n"
constexpr game::StrImm nl {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm nl_current_system_values_nl {67771}; // "\n........ Current System Values\n"
constexpr game::StrImm only_works_in_developer_mode_nl {67769}; // "......... Only works in developer mode!\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_dash_space {67773}; // " - "
constexpr game::StrImm system_has_not_been_setup_yet {67770}; // "........ System has not been setup yet!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_client_mapvar.qc:23
void ArraySet_ad_bitflags (float indexs___, float value___)
{
	QCPP_ENTERF (24963);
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
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->ad_bitflags[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->ad_bitflags[2] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 4.0f)
					{
						G->ad_bitflags[3] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 5.0f)
					{
						G->ad_bitflags[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->ad_bitflags[5] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					if (indexs___ < 7.0f)
					{
						G->ad_bitflags[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->ad_bitflags[7] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 9.0f)
					{
						G->ad_bitflags[8] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 10.0f)
				{
					G->ad_bitflags[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_bitflags[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_bitflags[11] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 19.0f)
			{
				if (indexs___ < 16.0f)
				{
					if (indexs___ < 13.0f)
					{
						G->ad_bitflags[12] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 14.0f)
					{
						G->ad_bitflags[13] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 15.0f)
					{
						G->ad_bitflags[14] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 16.0f)
				{
					G->ad_bitflags[15] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 17.0f)
				{
					G->ad_bitflags[16] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 18.0f)
				{
					G->ad_bitflags[17] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 22.0f)
			{
				if (indexs___ < 19.0f)
				{
					G->ad_bitflags[18] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 20.0f)
				{
					G->ad_bitflags[19] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 21.0f)
				{
					G->ad_bitflags[20] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 22.0f)
			{
				G->ad_bitflags[21] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 23.0f)
			{
				G->ad_bitflags[22] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 24.0f)
			{
				G->ad_bitflags[23] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_mapvar.qc:24
void ArraySet_ad_mapvar (float indexs___, float value___)
{
	QCPP_ENTERF (24964);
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
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->ad_mapvar[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->ad_mapvar[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->ad_mapvar[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->ad_mapvar[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->ad_mapvar[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_client_mapvar.qc:24
void ArrayGet_ad_mapvar (float __indexg)
{
	QCPP_ENTERF (24965);
	// float ad_mapvar[6];    // Map variables stored in savefile
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::ad_mapvar);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::ad_mapvar + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::ad_mapvar + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::ad_mapvar + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::ad_mapvar + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::ad_mapvar + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::ad_mapvar + 5);
	return;
}

// ad/ad_client_mapvar.qc:23
void ArrayGet_ad_bitflags (float __indexg)
{
	QCPP_ENTERF (24966);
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
						QCPP_RETURNG (g::ad_bitflags);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::ad_bitflags + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::ad_bitflags + 2);
						return;
					}
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 3);
					return;
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 5);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 7);
					return;
				}
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 8);
					return;
				}
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 11);
				return;
			}
		}
		if (__indexg < 19.0f)
		{
			if (__indexg < 16.0f)
			{
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 13);
					return;
				}
				if (__indexg < 15.0f)
				{
					QCPP_RETURNG (g::ad_bitflags + 14);
					return;
				}
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 15);
				return;
			}
			if (__indexg < 17.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 16);
				return;
			}
			if (__indexg < 18.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 17);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			if (__indexg < 19.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 18);
				return;
			}
			if (__indexg < 20.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 19);
				return;
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::ad_bitflags + 20);
				return;
			}
		}
		if (__indexg < 22.0f)
		{
			QCPP_RETURNG (g::ad_bitflags + 21);
			return;
		}
		if (__indexg < 23.0f)
		{
			QCPP_RETURNG (g::ad_bitflags + 22);
			return;
		}
		if (__indexg < 24.0f)
		{
			QCPP_RETURNG (g::ad_bitflags + 23);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 24.0f));
	QCPP_RETURNG (g::ad_bitflags + 23);
	return;
}


// ad/ad_client_mapvar.qc:72
void ad_mapvar_setuparray ()
{
	const FnFrame frame (fnum::ad_mapvar_setuparray);
	float ad_bitindex, ad_bitpow;
	// ad_bitindex = 0; ad_bitpow = 1;
	ad_bitindex = 0.0f;
	ad_bitpow = 1.0f;
	// while (ad_bitindex < 24) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_bitindex < 24.0f))
			break;
		// ad_bitflags[ad_bitindex] = ad_bitpow;
		qc::ArraySet_ad_bitflags (ad_bitindex, ad_bitpow);
		// ad_bitpow = ad_bitpow * 2;
		ad_bitpow = ad_bitpow * 2.0f;
		// ad_bitindex = ad_bitindex + 1;
		ad_bitindex = ad_bitindex + 1.0f;
	}
	// }
	// };
}

// ad/ad_client_mapvar.qc:87
void ad_mapvar_reset ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_mapvar_reset);
	float ad_mapv_bank;
	// ad_mapv_bank = 0;
	ad_mapv_bank = 0.0f;
	// while (ad_mapv_bank < ad_MAPV_BLCK) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_mapv_bank < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// ad_mapvar[ad_mapv_bank] = 0;
		qc::ArraySet_ad_mapvar (ad_mapv_bank, 0.0f);
		// ad_mapv_bank = ad_mapv_bank + 1;
		ad_mapv_bank = ad_mapv_bank + 1.0f;
	}
	// }
	// };
}

// ad/ad_client_mapvar.qc:100
float ad_query_mapvar (float ad_mapv_indx)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_mapvar);
	float ad_mapv_bank, ad_mapv_cell, ad_mapv_bit, t0;
	// ad_mapv_bank = floor(ad_mapv_indx/ad_MAPV_BITS);
	ad_mapv_bank = qbi::floor (ad_mapv_indx / G->VR_GUARD_NEAR_);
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
	qc::ArrayGet_ad_mapvar (ad_mapv_bank);
	t0 = F (OFS_RETURN);
	ad_mapv_bit = (float)((int)t0 & (int)(qc::ArrayGet_ad_bitflags (ad_mapv_cell), F (OFS_RETURN)));
	// if (ad_mapv_bit > 0) return ad_TRUE;
	if (ad_mapv_bit > 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_client_mapvar.qc:126
void ad_update_mapvar (float ad_mapv_indx, float ad_mapv_val)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_mapvar);
	float ad_mapv_bank, ad_mapv_cell, t0, t1;
	// ad_mapv_bank = floor(ad_mapv_indx/ad_MAPV_BITS);
	ad_mapv_bank = qbi::floor (ad_mapv_indx / G->VR_GUARD_NEAR_);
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
	qc::ArrayGet_ad_mapvar (ad_mapv_bank);
	t0 = F (OFS_RETURN);
	qc::ArrayGet_ad_mapvar (ad_mapv_bank);
	t1 = F (OFS_RETURN);
	t1 = (float)((int)t1 & (int)(qc::ArrayGet_ad_bitflags (ad_mapv_cell), F (OFS_RETURN)));
	qc::ArraySet_ad_mapvar (ad_mapv_bank, t0 - t1);
	// if (ad_mapv_val == ad_TRUE) {
	if (ad_mapv_val == G->TRUE_)
	{
		// ad_mapvar[ad_mapv_bank] = ad_mapvar[ad_mapv_bank] | ad_bitflags[ad_mapv_cell];
		qc::ArrayGet_ad_mapvar (ad_mapv_bank);
		t0 = F (OFS_RETURN);
		t0 = (float)((int)t0 | (int)(qc::ArrayGet_ad_bitflags (ad_mapv_cell), F (OFS_RETURN)));
		qc::ArraySet_ad_mapvar (ad_mapv_bank, t0);
	}
	// };
}

// ad/ad_client_mapvar.qc:148
void ad_mapvar_range (glm::vec3 ad_mapv_range)
{
	const FnFrame frame (fnum::ad_mapvar_range);
	float ad_mapv_swap, ad_mapv_loop;
	glm::vec3 ad_mapv_dest;
	// ad_mapv_dest_x = fabs(rint(ad_mapv_range_x));
	ad_mapv_dest.x = qbi::fabs (qbi::rint (ad_mapv_range.x));
	// ad_mapv_dest_y = fabs(rint(ad_mapv_range_y));
	ad_mapv_dest.y = qbi::fabs (qbi::rint (ad_mapv_range.y));
	// ad_mapv_dest_z = fabs(rint(ad_mapv_range_z));
	ad_mapv_dest.z = qbi::fabs (qbi::rint (ad_mapv_range.z));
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
		frame.loop ();
		if (!(ad_mapv_loop <= ad_mapv_dest.y))
			break;
		// ad_update_mapvar(ad_mapv_loop, ad_mapv_dest_z);
		qc::ad_update_mapvar (ad_mapv_loop, ad_mapv_dest.z);
		// ad_mapv_loop = ad_mapv_loop + 1;
		ad_mapv_loop = ad_mapv_loop + 1.0f;
	}
	// }
	// };
}

// ad/ad_client_mapvar.qc:183
void ad_display_mapvar (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_mapvar);
	float ad_loopbank, ad_loopcell, ad_loopspace, ad_loopval;
	// if ( !(self.flags & ad_FL_CLIENT) ) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_developer == 0) {
	if (G->ad_developer == 0.0f)
	{
		// sprint(self,"\b[IMPULSE]\b Only works in developer mode!\n");
		qc::sprint (self, qstr::only_works_in_developer_mode_nl);
		// return;
		return;
	}
	// if (!ad_mapvar_cvar) {
	if (!QI (G->ad_mapvar_cvar))
	{
		// sprint(self,"\b[MAPVAR]\b System has not been setup yet!\n");
		qc::sprint (self, qstr::system_has_not_been_setup_yet);
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_loopbank = ad_loopcell = 0;
	ad_loopcell = 0.0f;
	ad_loopbank = 0.0f;
	// dprint("\n\b[MAPVAR]\b Current System Values\n");
	// dprint("--------------------------------------\n");
	game::dprint (qstr::nl_current_system_values_nl, qstr::nl);
	// while (ad_loopbank < ad_MAPV_BLCK) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopbank < G->QVR_HS_RIGHT_HIP_HOLSTER_))
			break;
		// dprint("Bank "); dprint(ftos(ad_loopbank)); dprint(" - ");
		game::dprint (qstr::bank, ad_loopbank, qstr::space_dash_space);
		// ad_loopcell = 0; ad_loopspace = 4;
		ad_loopcell = 0.0f;
		ad_loopspace = 4.0f;
		// while (ad_loopcell < ad_MAPV_BITS) {
		for (;;)
		{
			frame.loop ();
			if (!(ad_loopcell < G->VR_GUARD_NEAR_))
				break;
			// ad_loopval = ad_query_mapvar((ad_loopbank*ad_MAPV_BITS)+ad_loopcell);
			ad_loopval = qc::ad_query_mapvar ((ad_loopbank * G->VR_GUARD_NEAR_) + ad_loopcell);
			// dprint(ftos(ad_loopval));
			game::dprint (ad_loopval);
			// ad_loopcell = ad_loopcell+1;
			ad_loopcell = ad_loopcell + 1.0f;
			// if (ad_loopcell == ad_loopspace) {
			if (!(ad_loopcell == ad_loopspace))
				continue;
			// dprint(" ");
			bi::dprint (qstr::space);
			// ad_loopspace = ad_loopspace+4;
			ad_loopspace = ad_loopspace + 4.0f;
		}
		// }
		// dprint("\n");
		bi::dprint (qstr::nl_2);
		// ad_loopbank = ad_loopbank+1;
		ad_loopbank = ad_loopbank + 1.0f;
	}
	// }
	// dprint("--------------------------------------\n");
	bi::dprint (qstr::nl);
	// };
}

// ad/ad_client_mapvar.qc:225
void ad_trigger_mapvar_base_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_base_use);
	const Ent self = game::self ();
	// if (self.ad_estate & ad_ESTATE_BLOCK) return;
	if ((float)((int)self->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
	{
		return;
	}
	// if (self.ad_attack_finished > time) return;
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// if (self.style == ad_MAPV_UPDATE) {
	if (self->style == G->VR_ATT_DAGGER_)
	{
		// self.lefty = self.cnt;
		self.set (&qfields::lefty, self->cnt);
		// ad_update_mapvar(self.count, self.cnt);
		qc::ad_update_mapvar (self->count, self->cnt);
		// else if (self.style == ad_MAPV_TOGGLE) {
	}
	else if (self->style == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// self.lefty = ad_query_mapvar(self.count);
		self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
		// self.lefty = 1 - self.lefty;
		self.set (&qfields::lefty, 1.0f - self->lefty);
		// ad_update_mapvar(self.count, self.lefty);
		qc::ad_update_mapvar (self->count, self->lefty);
		// else {
		// self.lefty = ad_query_mapvar(self.count);
	}
	else
	{
		self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
		// if (self.lefty == ad_FALSE) {
	}
	if (self->lefty == G->cVR_OffHand)
	{
		// if (self.target != "") ad_trigger_strs(self.target, ad_activator);
		if (QI (QCPP_SNE (self->target, qstr::empty)))
		{
			qc::ad_trigger_strs (self->target, G->ad_activator);
		}
		// else {
		// if (self.ad_target2 != "") ad_trigger_strs(self.ad_target2, ad_activator);
	}
	else if (QI (QCPP_SNE (self->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (self->ad_target2, G->ad_activator);
	}
	// if (self.noise != "") {
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		// if (!self.ad_oldenemy)
		if (!self->ad_oldenemy)
		{
			// self.ad_oldenemy = find(world, targetname, self.noise);
			self.set (&qfields::ad_oldenemy, bi::find (G->world, fld::targetname, self->noise));
		}
		// if (self.ad_oldenemy.ad_bsporigin) {
		if (E (self->ad_oldenemy)->ad_bsporigin != 0.0f)
		{
			// if (self.lefty == ad_TRUE) self.ad_oldenemy.frame = 0;
			if (self->lefty == G->TRUE_)
			{
				self->ad_oldenemy.set (&qfields::frame, 0.0f);
				// else self.ad_oldenemy.frame = 1;
			}
			else
			{
				self->ad_oldenemy.set (&qfields::frame, 1.0f);
				// if (self.wait < 0) self.ad_attack_finished = ad_LARGE_TIMER;
			}
		}
	}
	if (self->wait < 0.0f)
	{
		self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
		// };
		return;
	}
	// else self.ad_attack_finished = time + self.wait;
	self.set (&qfields::ad_attack_finished, G->time + self->wait);
	// };
}

// ad/ad_client_mapvar.qc:275
void ad_trigger_mapvar_base (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_base);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if (self.targetname == "") dprint("\b[MAPVAR]\b Missing targetname!\n");
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		bi::dprint (qstr::missing_targetname_nl);
	}
	// self.count = fabs(rint(self.count));
	self.set (&qfields::count, qbi::fabs (qbi::rint (self->count)));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (self->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		self.set (&qfields::count, 131.0f);
	}
	// if (self.cnt < ad_FALSE || self.cnt > ad_TRUE) self.cnt = ad_FALSE;
	t0 = QI (self->cnt < G->cVR_OffHand);
	if (!t0)
	{
		t1 = self->cnt > G->TRUE_;
	}
	if (QF (t0) || t1)
	{
		self.set (&qfields::cnt, 0.0f);
	}
	// if (self.targetname != "") self.use = ad_entity_state_use;
	if (QI (QCPP_SNE (self->targetname, qstr::empty)))
	{
		self.set (&qfields::use, G->ad_entity_state_use);
	}
	// self.ad_estate_use = ad_trigger_mapvar_base_use;
	self.set (&qfields::ad_estate_use, G->ad_trigger_mapvar_base_use);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// };
}

// ad/ad_client_mapvar.qc:296
void ad_trigger_mapvar_query (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_query);
	// self.ad_classtype = ad_CT_MAPVAR;
	self.set (&qfields::ad_classtype, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_QUERY;
	self.set (&qfields::style, G->TRUE_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base (self);
	// };
}

// ad/ad_client_mapvar.qc:304
void ad_trigger_mapvar_update (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_update);
	// self.ad_classtype = ad_CT_MAPVAR;
	self.set (&qfields::ad_classtype, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_UPDATE;
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base (self);
	// };
}

// ad/ad_client_mapvar.qc:312
void ad_trigger_mapvar_toggle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_toggle);
	// self.ad_classtype = ad_CT_MAPVAR;
	self.set (&qfields::ad_classtype, G->VR_BUZZ_FLING_);
	// self.style = ad_MAPV_TOGGLE;
	self.set (&qfields::style, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_trigger_mapvar_base();
	qc::ad_trigger_mapvar_base (self);
	// };
}

// ad/ad_client_mapvar.qc:341
void ad_trigger_mapvar_multiple_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_multiple_fire);
	const Ent self = game::self ();
	// if (self.ad_attack_finished > time) return; // Trigger once?
	if (self->ad_attack_finished > G->time)
	{
		return;
	}
	// self.lefty = ad_query_mapvar(self.count);
	self.set (&qfields::lefty, qc::ad_query_mapvar (self->count));
	// if (self.lefty == ad_FALSE) {
	if (self->lefty == G->cVR_OffHand)
	{
		// self.target = self.ad_idle_sound;
		self.set (&qfields::target, self->ad_idle_sound);
		// self.message = self.ad_idle_soundcom;
		self.set (&qfields::message, self->ad_idle_soundcom);
		// else {
		// self.target = self.ad_idle_sound2;
	}
	else
	{
		self.set (&qfields::target, self->ad_idle_sound2);
		// self.message = self.ad_idle_soundcom2;
		self.set (&qfields::message, self->ad_idle_soundcom2);
		// if (self.noise != "") sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	if (QI (QCPP_SNE (self->noise, qstr::empty)))
	{
		qc::sound (G->self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	}
	// ad_activator = self.ad_bmodel_act;
	G->ad_activator = self->ad_bmodel_act;
	// ad_SUB_UseTargets();
	qc::ad_SUB_UseTargets ();
	// if (self.wait > 0) {
	if (self->wait > 0.0f)
	{
		// self.ad_attack_finished = time + self.wait;
		self.set (&qfields::ad_attack_finished, G->time + self->wait);
		// self.nextthink = self.ad_attack_finished;
		self.set (&qfields::nextthink, self->ad_attack_finished);
		// self.think = self.ad_estate_on;
		self.set (&qfields::think, self->ad_estate_on);
		// };
		return;
	}
	// self.ad_attack_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_attack_finished, G->ad_LARGE_TIMER);
	// self.ad_estate_off();
	QCALLD (self->ad_estate_off);
	// };
}

// ad/ad_client_mapvar.qc:378
void ad_trigger_mapvar_multiple ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_trigger_mapvar_multiple);
	float t0;
	// if (ad_check_bmodel_keys()) return; // Check for bmodel errors
	t0 = qc::ad_check_bmodel_keys (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.lefty = 0;
	game::self ().set (&qfields::lefty, 0.0f);
	// if (self.spawnflags & ad_MAPV_MONSTERS) self.lefty = self.lefty | ad_MAPV_MONSTERS;
	if ((float)((int)E (G->self)->spawnflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::lefty, (float)((int)E (G->self)->lefty | (int)G->FL_MONSTER_));
	}
	// if (self.spawnflags & ad_ENT_STARTOFF) self.lefty = self.lefty | ad_ENT_STARTOFF;
	if ((float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		game::self ().set (&qfields::lefty, (float)((int)E (G->self)->lefty | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	}
	// self.spawnflags = self.lefty;
	game::self ().set (&qfields::spawnflags, E (G->self)->lefty);
	// self.count = fabs(rint(self.count));
	game::self ().set (&qfields::count, qbi::fabs (qbi::rint (E (G->self)->count)));
	// if (self.count >= (ad_MAPV_BLCK*ad_MAPV_BITS))
	if (E (G->self)->count >= 132.0f)
	{
		// self.count = (ad_MAPV_BLCK*ad_MAPV_BITS) - 1;
		game::self ().set (&qfields::count, 131.0f);
	}
	// ad_trigger_bmodel_sounds();
	qc::ad_trigger_bmodel_sounds (game::self ());
	// self.ad_classtype = ad_CT_MAPVAR;
	game::self ().set (&qfields::ad_classtype, G->VR_BUZZ_FLING_);
	// ad_InitTrigger ();
	qc::ad_InitTrigger (game::self ());
	// if (!self.wait) self.wait = 0.2;
	if (!QI (E (G->self)->wait))
	{
		game::self ().set (&qfields::wait, 0.200000003f);
	}
	// self.ad_idle_sound = self.target;
	game::self ().set (&qfields::ad_idle_sound, E (G->self)->target);
	// self.ad_idle_sound2 = self.ad_target2;
	game::self ().set (&qfields::ad_idle_sound2, E (G->self)->ad_target2);
	// self.ad_idle_soundcom = self.message;
	game::self ().set (&qfields::ad_idle_soundcom, E (G->self)->message);
	// self.ad_idle_soundcom2 = self.ad_message2;
	game::self ().set (&qfields::ad_idle_soundcom2, E (G->self)->ad_message2);
	// self.target = ""; self.ad_target2 = "";
	game::self ().set (&qfields::target, qstr::empty);
	game::self ().set (&qfields::ad_target2, qstr::empty);
	// self.message = ""; self.ad_message2 = "";
	game::self ().set (&qfields::message, qstr::empty);
	game::self ().set (&qfields::ad_message2, qstr::empty);
	// self.ad_estate_fire = ad_trigger_mapvar_multiple_fire;
	game::self ().set (&qfields::ad_estate_fire, G->ad_trigger_mapvar_multiple_fire);
	// ad_trigger_bmodel_setup();
	qc::ad_trigger_bmodel_setup ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_bitflags ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_bitflags (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_ad_mapvar ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_mapvar (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_mapvar ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_mapvar (F (OFS_PARM0));
}
void ArrayGet_ad_bitflags ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_bitflags (F (OFS_PARM0));
}
void ad_mapvar_setuparray ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapvar_setuparray ();
	QCPP_DONEG ();
}
void ad_mapvar_reset ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapvar_reset ();
	QCPP_DONEG ();
}
void ad_query_mapvar ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_query_mapvar (F (OFS_PARM0));
}
void ad_update_mapvar ()
{
	float* const qg = qcvm->globals;
	qc::ad_update_mapvar (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_mapvar_range ()
{
	float* const qg = qcvm->globals;
	qc::ad_mapvar_range (QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_display_mapvar ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_mapvar (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_mapvar_base_use ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_base_use ();
	QCPP_DONEG ();
}
void ad_trigger_mapvar_base ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_base (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_mapvar_query ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_query (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_mapvar_update ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_update (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_mapvar_toggle ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_toggle (game::self ());
	QCPP_DONEG ();
}
void ad_trigger_mapvar_multiple_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_multiple_fire ();
	QCPP_DONEG ();
}
void ad_trigger_mapvar_multiple ()
{
	float* const qg = qcvm->globals;
	qc::ad_trigger_mapvar_multiple ();
	QCPP_DONEG ();
}
} // namespace qct
