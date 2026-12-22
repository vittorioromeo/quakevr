// vr_arena_perks.cpp -- the game code of QuakeC's vr_arena_perks.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_perks.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int VR_ARK_PERKS_ = 39200;
constexpr int ark_offer_bit = 39270;
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_ARK_PoolBit = 20694;
constexpr int VR_ARK_IndexOf = 20695;
constexpr int VR_ARK_Name = 20696;
constexpr int VR_ARK_What = 20697;
constexpr int VR_ARK_Model = 20698;
constexpr int VR_ARK_Colour = 20699;
constexpr int VR_ARK_Opt_On = 20700;
constexpr int VR_ARK_Opt_Count = 20701;
constexpr int VR_ARK_Running = 20702;
constexpr int VR_ARK_Has = 20703;
constexpr int VR_ARK_CountTaken = 20704;
constexpr int VR_ARK_CountLeft = 20705;
constexpr int VR_ARK_Take = 20706;
constexpr int VR_ARK_Untaken = 20707;
constexpr int VR_ARK_CanOffer = 20708;
constexpr int VR_ARK_OfferTurn = 20709;
constexpr int VR_ARK_Choose = 20710;
constexpr int VR_ARK_Resume = 20711;
constexpr int VR_ARK_CloseOffer = 20712;
constexpr int VR_ARK_Hold = 20713;
constexpr int VR_ARK_HoldThink = 20714;
constexpr int VR_ARK_Offer = 20715;
constexpr int VR_ARK_CardSerial = 20716;
constexpr int VR_ARK_CardCount = 20717;
constexpr int VR_ARK_CardBit = 20718;
constexpr int VR_ARK_CardTitle = 20719;
constexpr int VR_ARK_PoolSize = 20720;
constexpr int VR_ARK_CardsSeen = 20721;
constexpr int VR_ARK_CardPick = 20722;
constexpr int VR_ARK_DebugOffer = 20723;
constexpr int VR_ARK_Heal = 20724;
constexpr int VR_ARK_GiveQuad = 20725;
constexpr int VR_ARK_SecondWind = 20726;
constexpr int VR_ARK_TopUp = 20727;
constexpr int VR_ARK_Quartermaster = 20728;
constexpr int VR_ARK_Frame = 20729;
constexpr int VR_ARK_WaveDone = 20730;
constexpr int VR_ARK_Kill = 20731;
constexpr int VR_ARK_Decap = 20732;
constexpr int VR_ARK_ArmorBonus = 20733;
constexpr int VR_ARK_Kept = 20734;
constexpr int VR_ARK_PlateCost = 20735;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm arena_every_perk_is_taken_already {72365}; // "ARENA - every perk is taken already\n"
constexpr game::StrImm arena_no_perk_panel_to_choose {72362}; // "ARENA - no perk panel to choose on: the offer is withdrawn\n"
constexpr game::StrImm arena_perk_cards_come_only_between {72375}; // "ARENA - perk cards come only between two waves\n"
constexpr game::StrImm arena_perks_a_boss_wave_offers {72364}; // "arena_perks: a boss wave offers nothing (vr_arena_perks 0)\n"
constexpr game::StrImm arena_perks_feeder_g_back_for {72381}; // "arena_perks: Feeder: %g back for %s (%g health)\n"
constexpr game::StrImm arena_perks_iron_skin_armour_worth {72383}; // "arena_perks: Iron Skin: armour worth %g, not %g\n"
constexpr game::StrImm arena_perks_neck_snapper_g_back {72382}; // "arena_perks: Neck Snapper: %g back for %s (%g health)\n"
constexpr game::StrImm arena_perks_no_panel_showed_the {72363}; // "arena_perks: no panel showed the cards, the offer is with..."
constexpr game::StrImm arena_perks_no_survival_arena_run {72374}; // "arena_perks: no Survival Arena run here (not an arena map)\n"
constexpr game::StrImm arena_perks_quad_strike_g_s {72380}; // "arena_perks: Quad Strike: %g s of quad for a hand kill of..."
constexpr game::StrImm arena_perks_quartermaster_wave_g_gave {72379}; // "arena_perks: Quartermaster: wave %g gave %g rounds to %g ..."
constexpr game::StrImm arena_perks_s_chosen_card_g {72373}; // "arena_perks: %s chosen (card %g of %g, %g perks)\n"
constexpr game::StrImm arena_perks_s_taken_g_of {72358}; // "arena_perks: %s taken (%g of %g)\n"
constexpr game::StrImm arena_perks_second_wind_s_s {72377}; // "arena_perks: Second Wind: %s's health tops at %g\n"
constexpr game::StrImm arena_perks_the_arena_goes_on {72360}; // "arena_perks: the arena goes on after %g s held (%g s of i..."
constexpr game::StrImm arena_perks_the_arena_waits_for {72361}; // "arena_perks: the arena waits for the choice (%g s of its ..."
constexpr game::StrImm arena_perks_the_panel_shows_the {72370}; // "arena_perks: the panel shows the %g cards\n"
constexpr game::StrImm arena_perks_the_pool_is_empty {72366}; // "arena_perks: the pool is empty, nothing to offer\n"
constexpr game::StrImm arena_perks_wave_g_offers_g {72367}; // "arena_perks: wave %g offers %g cards (%g perks left)\n"
constexpr game::StrImm arena_quartermaster_g_rounds_back_g {72378}; // "ARENA - Quartermaster: %g rounds back (%g armed)\n"
constexpr game::StrImm arena_s_taken_nl {72372}; // "ARENA - %s taken\n"
constexpr game::StrImm arena_s_taken_nl_nl_s {72371}; // "ARENA - %s taken\n\n%s\n"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm boss_wave_g_cleared {72369}; // "BOSS WAVE %g CLEARED"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm the_arena_s_quad_strike {72376}; // "the arena's Quad Strike"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_arena_perks.qc:80
void ArrayGet_VR_ARK_PERKS (float __indexg)
{
	QCPP_ENTERF (25048);
	// {
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 29.0f)
		{
			if (__indexg < 15.0f)
			{
				if (__indexg < 8.0f)
				{
					if (__indexg < 4.0f)
					{
						if (__indexg < 1.0f)
						{
							QCPP_RETURNG (g::VR_ARK_PERKS_);
							return;
						}
						if (__indexg < 2.0f)
						{
							QCPP_RETURNG (g::VR_ARK_PERKS_ + 1);
							return;
						}
						if (__indexg < 3.0f)
						{
							QCPP_RETURNG (g::VR_ARK_PERKS_ + 2);
							return;
						}
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 3);
						return;
					}
					if (__indexg < 5.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 4);
						return;
					}
					if (__indexg < 6.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 5);
						return;
					}
					if (__indexg < 7.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 6);
						return;
					}
				}
				if (__indexg < 11.0f)
				{
					if (__indexg < 8.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 7);
						return;
					}
					if (__indexg < 9.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 8);
						return;
					}
					if (__indexg < 10.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 9);
						return;
					}
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 11);
					return;
				}
				if (__indexg < 13.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 12);
					return;
				}
				if (__indexg < 14.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 13);
					return;
				}
			}
			if (__indexg < 22.0f)
			{
				if (__indexg < 18.0f)
				{
					if (__indexg < 15.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 14);
						return;
					}
					if (__indexg < 16.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 15);
						return;
					}
					if (__indexg < 17.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 16);
						return;
					}
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 19);
					return;
				}
				if (__indexg < 21.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 20);
					return;
				}
			}
			if (__indexg < 25.0f)
			{
				if (__indexg < 22.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 21);
					return;
				}
				if (__indexg < 23.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 22);
					return;
				}
				if (__indexg < 24.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 23);
					return;
				}
			}
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 27);
				return;
			}
		}
		if (__indexg < 43.0f)
		{
			if (__indexg < 36.0f)
			{
				if (__indexg < 32.0f)
				{
					if (__indexg < 29.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 28);
						return;
					}
					if (__indexg < 30.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 29);
						return;
					}
					if (__indexg < 31.0f)
					{
						QCPP_RETURNG (g::VR_ARK_PERKS_ + 30);
						return;
					}
				}
				if (__indexg < 32.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 31);
					return;
				}
				if (__indexg < 33.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 32);
					return;
				}
				if (__indexg < 34.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 33);
					return;
				}
				if (__indexg < 35.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 34);
					return;
				}
			}
			if (__indexg < 39.0f)
			{
				if (__indexg < 36.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 35);
					return;
				}
				if (__indexg < 37.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 36);
					return;
				}
				if (__indexg < 38.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 37);
					return;
				}
			}
			if (__indexg < 39.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 38);
				return;
			}
			if (__indexg < 40.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 39);
				return;
			}
			if (__indexg < 41.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 40);
				return;
			}
			if (__indexg < 42.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 41);
				return;
			}
		}
		if (__indexg < 50.0f)
		{
			if (__indexg < 46.0f)
			{
				if (__indexg < 43.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 42);
					return;
				}
				if (__indexg < 44.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 43);
					return;
				}
				if (__indexg < 45.0f)
				{
					QCPP_RETURNG (g::VR_ARK_PERKS_ + 44);
					return;
				}
			}
			if (__indexg < 46.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 45);
				return;
			}
			if (__indexg < 47.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 46);
				return;
			}
			if (__indexg < 48.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 47);
				return;
			}
			if (__indexg < 49.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 48);
				return;
			}
		}
		if (__indexg < 53.0f)
		{
			if (__indexg < 50.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 49);
				return;
			}
			if (__indexg < 51.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 50);
				return;
			}
			if (__indexg < 52.0f)
			{
				QCPP_RETURNG (g::VR_ARK_PERKS_ + 51);
				return;
			}
		}
		if (__indexg < 53.0f)
		{
			QCPP_RETURNG (g::VR_ARK_PERKS_ + 52);
			return;
		}
		if (__indexg < 54.0f)
		{
			QCPP_RETURNG (g::VR_ARK_PERKS_ + 53);
			return;
		}
		if (__indexg < 55.0f)
		{
			QCPP_RETURNG (g::VR_ARK_PERKS_ + 54);
			return;
		}
		if (__indexg < 56.0f)
		{
			QCPP_RETURNG (g::VR_ARK_PERKS_ + 55);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 56.0f));
	QCPP_RETURNG (g::VR_ARK_PERKS_ + 55);
	return;
}

// vr_arena_perks.qc:203
void ArraySet_ark_offer_bit (float indexs___, float value___)
{
	QCPP_ENTERF (25049);
	// float ark_offer_bit[8]; // the perks the last offer showed, ark_offer_n of them
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 8.0f))
		{
			if (indexs___ < 5.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->ark_offer_bit[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->ark_offer_bit[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->ark_offer_bit[2] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 4.0f)
				{
					G->ark_offer_bit[3] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 5.0f)
			{
				G->ark_offer_bit[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->ark_offer_bit[5] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 7.0f)
			{
				G->ark_offer_bit[6] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 8.0f)
			{
				G->ark_offer_bit[7] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_arena_perks.qc:203
void ArrayGet_ark_offer_bit (float __indexg)
{
	QCPP_ENTERF (25050);
	// float ark_offer_bit[8]; // the perks the last offer showed, ark_offer_n of them
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 5.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::ark_offer_bit);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::ark_offer_bit + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::ark_offer_bit + 2);
				return;
			}
			if (__indexg < 4.0f)
			{
				QCPP_RETURNG (g::ark_offer_bit + 3);
				return;
			}
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::ark_offer_bit + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::ark_offer_bit + 5);
			return;
		}
		if (__indexg < 7.0f)
		{
			QCPP_RETURNG (g::ark_offer_bit + 6);
			return;
		}
		if (__indexg < 8.0f)
		{
			QCPP_RETURNG (g::ark_offer_bit + 7);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 8.0f));
	QCPP_RETURNG (g::ark_offer_bit + 7);
	return;
}


// vr_arena_perks.qc:93
float VR_ARK_PoolBit (float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_PoolBit);
	float i;
	// for(float i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// if(xIndex == i) { return VR_ARK_PERKS[i].bit; }
		if (xIndex == i)
		{
			return (qc::ArrayGet_VR_ARK_PERKS (i * 7.0f), F (OFS_RETURN));
		}
		// }
		i = i + 1.0f;
	}
	// return 0;
	return 0.0f;
}

// vr_arena_perks.qc:103
float VR_ARK_IndexOf (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_IndexOf);
	float i;
	bool t0;
	// for(float i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// if(VR_ARK_PERKS[i].bit == xBit) { return i; }
		t0 = (qc::ArrayGet_VR_ARK_PERKS (i * 7.0f), F (OFS_RETURN)) == xBit;
		if (t0)
		{
			return i;
		}
		// }
		i = i + 1.0f;
	}
	// return -1;
	return -1.0f;
}

// vr_arena_perks.qc:112
game::Str VR_ARK_Name (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Name);
	float i, t0;
	int ternary;
	// float i = VR_ARK_IndexOf(xBit);
	i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].name : "";
	if (i >= 0.0f)
	{
		t0 = (qc::ArrayGet_VR_ARK_PERKS ((i * 7.0f) + 1.0f), F (OFS_RETURN));
		ternary = QI (t0);
		return game::Str (ternary);
	}
	ternary = qstr::empty.id ();
	return game::Str (ternary);
}

// vr_arena_perks.qc:118
game::Str VR_ARK_What (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_What);
	float i, t0;
	int ternary;
	// float i = VR_ARK_IndexOf(xBit);
	i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].what : "";
	if (i >= 0.0f)
	{
		t0 = (qc::ArrayGet_VR_ARK_PERKS ((i * 7.0f) + 2.0f), F (OFS_RETURN));
		ternary = QI (t0);
		return game::Str (ternary);
	}
	ternary = qstr::empty.id ();
	return game::Str (ternary);
}

// vr_arena_perks.qc:124
game::Str VR_ARK_Model (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Model);
	float i, t0;
	int ternary;
	// float i = VR_ARK_IndexOf(xBit);
	i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].model : "";
	if (i >= 0.0f)
	{
		t0 = (qc::ArrayGet_VR_ARK_PERKS ((i * 7.0f) + 3.0f), F (OFS_RETURN));
		ternary = QI (t0);
		return game::Str (ternary);
	}
	ternary = qstr::empty.id ();
	return game::Str (ternary);
}

// vr_arena_perks.qc:130
glm::vec3 VR_ARK_Colour (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Colour);
	float i, t0;
	glm::vec3 ternary, v0;
	// float i = VR_ARK_IndexOf(xBit);
	i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].colour : '0.5 0.5 0.5';
	if (i >= 0.0f)
	{
		t0 = (i * 7.0f) + 4.0f;
		v0.x = (qc::ArrayGet_VR_ARK_PERKS (t0), F (OFS_RETURN));
		v0.y = (qc::ArrayGet_VR_ARK_PERKS (t0 + 1.0f), F (OFS_RETURN));
		v0.z = (qc::ArrayGet_VR_ARK_PERKS (t0 + 2.0f), F (OFS_RETURN));
		ternary = v0;
		return ternary;
	}
	ternary = glm::vec3 (0.5f, 0.5f, 0.5f);
	return ternary;
}

// vr_arena_perks.qc:139
float VR_ARK_Opt_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Opt_On);
	float t0;
	// float() VR_ARK_Opt_On    { return cvar_hget(cvarh_vr_arena_perks) != 0; }
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_perks) != 0.0f;
	return t0;
}

// vr_arena_perks.qc:145
float VR_ARK_Opt_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Opt_Count);
	float t0;
	// return clamp(VR_ARENA_SkillWhole(cvar_hget(cvarh_vr_arena_perk_count) * VR_ARENA_Skill(0.75, 1.25, 1.5)), 1, ARK_POOL_N);
	t0 = qbi::cvar_hget (G->cvarh_vr_arena_perk_count);
	F (OFS_PARM0) = qc::VR_ARENA_SkillWhole (t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f));
	F (OFS_PARM1) = 1.0f;
	F (OFS_PARM2) = G->FL_CLIENT_;
	QCPP_CALL (695992, 3, qct::clamp);
	return F (OFS_RETURN);
}

// vr_arena_perks.qc:151
float VR_ARK_Running ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Running);
	// if(!ar_mgr) { return FALSE; }
	if (!G->ar_mgr)
	{
		return 0.0f;
	}
	// return VR_ARENA_On();
	return qc::VR_ARENA_On ();
}

// vr_arena_perks.qc:157
float VR_ARK_Has (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Has);
	float t0;
	// if(!VR_ARK_Running()) { return FALSE; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return (ar_mgr.ark_taken & xBit) != 0;
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)xBit) != 0.0f;
}

// vr_arena_perks.qc:164
float VR_ARK_CountTaken ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CountTaken);
	float n, i, t0;
	// float n = 0;
	n = 0.0f;
	// if(!VR_ARK_Running()) { return 0; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// for(i = 0; i < ARK_POOL_N; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->FL_CLIENT_))
			break;
		// if((ar_mgr.ark_taken & VR_ARK_PoolBit(i)) != 0) { n = n + 1; }
		t0 = E (G->ar_mgr)->ark_taken;
		t0 = (float)((int)t0 & (int)qc::VR_ARK_PoolBit (i));
		if (t0 != 0.0f)
		{
			n = n + 1.0f;
		}
		// }
		i = i + 1.0f;
	}
	// return n;
	return n;
}

// vr_arena_perks.qc:175
float VR_ARK_CountLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CountLeft);
	// float() VR_ARK_CountLeft = { return ARK_POOL_N - VR_ARK_CountTaken(); }
	F (OFS_RETURN) = qc::VR_ARK_CountTaken ();
	return G->FL_CLIENT_ - F (OFS_RETURN);
}

// vr_arena_perks.qc:179
float VR_ARK_Take (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Take);
	float t0;
	// if(!VR_ARK_Running()) { return FALSE; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// if(VR_ARK_Has(xBit)) { return FALSE; }
	t0 = qc::VR_ARK_Has (xBit) != 0.0f;
	if (QI (t0))
	{
		return 0.0f;
	}
	// ar_mgr.ark_taken = ar_mgr.ark_taken | xBit;
	G->ar_mgr.set (&qfields::ark_taken, (float)((int)E (G->ar_mgr)->ark_taken | (int)xBit));
	// if(cvar_hget(cvarh_developer)) dprint(sprintf("arena_perks: %s taken (%g of %g)\n", VR_ARK_Name(xBit),
	t0 = qbi::cvar_hget (G->cvarh_developer) != 0.0f;
	if (QI (t0))
	{
		// VR_ARK_CountTaken(), ARK_POOL_N));
		t0 = qc::VR_ARK_Name (xBit).bits ();
		F (OFS_RETURN) = qc::VR_ARK_CountTaken ();
		bi::dprint (bi::sprintf (qstr::arena_perks_s_taken_g_of, t0, F (OFS_RETURN), G->FL_CLIENT_));
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_arena_perks.qc:189
float VR_ARK_Untaken (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Untaken);
	float t0;
	// if(!VR_ARK_Running()) { return TRUE; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return G->TRUE_;
	}
	// return (ar_mgr.ark_taken & xBit) == 0;
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)xBit) == 0.0f;
}

// vr_arena_perks.qc:195
float VR_ARK_CanOffer (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CanOffer);
	float t0;
	// float(float xBit) VR_ARK_CanOffer = { return (xBit != 0) && VR_ARK_Untaken(xBit); }
	t0 = xBit != 0.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::VR_ARK_Untaken (xBit);
	}
	return t0 && F (OFS_RETURN);
}

// vr_arena_perks.qc:214
float VR_ARK_OfferTurn (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_OfferTurn);
	// float(float xWave) VR_ARK_OfferTurn = { return VR_ARENA_Mod(xWave, ARK_POOL_N); }
	return qc::VR_ARENA_Mod (xWave, G->FL_CLIENT_);
}

// vr_arena_perks.qc:219
void VR_ARK_Choose (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Choose);
	float want, left, turn, n, i, bit, t0;
	// float want = VR_ARK_Opt_Count();
	want = qc::VR_ARK_Opt_Count ();
	// float left = VR_ARK_CountLeft();
	left = qc::VR_ARK_CountLeft ();
	// float turn = VR_ARK_OfferTurn(xWave);
	turn = qc::VR_ARK_OfferTurn (xWave);
	// float n = 0;
	n = 0.0f;
	// if(want > left) { want = left; }
	if (want > left)
	{
		want = left;
	}
	// for(i = 0; (i < ARK_POOL_N) && (n < want); i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!((i < G->FL_CLIENT_) && (n < want)))
			break;
		// float bit = VR_ARK_PoolBit(VR_ARENA_Mod(turn + i, ARK_POOL_N));
		bit = qc::VR_ARK_PoolBit (qc::VR_ARENA_Mod (turn + i, G->FL_CLIENT_));
		// if(!VR_ARK_CanOffer(bit)) { continue; }
		t0 = qc::VR_ARK_CanOffer (bit);
		if (!QI (t0))
		{
			// ark_offer_bit[n] = bit;
		}
		else
		{
			qc::ArraySet_ark_offer_bit (n, bit);
			// n = n + 1;
			n = n + 1.0f;
			// }
		}
		i = i + 1.0f;
	}
	// ark_offer_n = n;
	G->ark_offer_n = n;
	// }
}

// vr_arena_perks.qc:240
void VR_ARK_Resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Resume);
	float held;
	// if(!ar_mgr) { return; }
	if (!G->ar_mgr)
	{
		return;
	}
	// if(ar_mgr.think != VR_ARK_HoldThink) { return; }
	if (E (G->ar_mgr)->think != G->VR_ARK_HoldThink)
	{
		return;
	}
	// float held = time - ark_hold_at;
	held = G->time - G->ark_hold_at;
	// if(ar_rest_at > 0) { ar_rest_at = ar_rest_at + held; }
	if (G->ar_rest_at > 0.0f)
	{
		G->ar_rest_at = G->ar_rest_at + held;
	}
	// ar_mgr.think = ar_mgr.ark_resume;
	G->ar_mgr.set (&qfields::think, E (G->ar_mgr)->ark_resume);
	// ar_mgr.nextthink = time + ar_mgr.ark_resume_left;
	G->ar_mgr.set (&qfields::nextthink, G->time + E (G->ar_mgr)->ark_resume_left);
	// ark_hold_at = 0;
	G->ark_hold_at = 0.0f;
	// ar_mgr.ark_resume_left));
	bi::dprint (bi::sprintf (qstr::arena_perks_the_arena_goes_on, held, E (G->ar_mgr)->ark_resume_left));
	// }
}

// vr_arena_perks.qc:254
void VR_ARK_CloseOffer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CloseOffer);
	// ark_open = 0;
	G->ark_open = 0.0f;
	// VR_ARK_Resume();
	qc::VR_ARK_Resume ();
	// }
}

// vr_arena_perks.qc:262
void VR_ARK_Hold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Hold);
	int t0;
	// if(!ar_mgr) { return; }
	if (!G->ar_mgr)
	{
		return;
	}
	// if(ar_mgr.think == VR_ARK_HoldThink) { return; }
	if (E (G->ar_mgr)->think == G->VR_ARK_HoldThink)
	{
		return;
	}
	// if(!VR_ARENA_Between()) { return; }
	t0 = QI (qc::VR_ARENA_Between ());
	if (!t0)
	{
		return;
	}
	// ar_mgr.ark_resume = ar_mgr.think;
	G->ar_mgr.set (&qfields::ark_resume, E (G->ar_mgr)->think);
	// ar_mgr.ark_resume_left = max(0, ar_mgr.nextthink - time);
	F (OFS_RETURN) = qbi::max_ (0.0f, E (G->ar_mgr)->nextthink - G->time);
	G->ar_mgr.set (&qfields::ark_resume_left, F (OFS_RETURN));
	// ar_mgr.think = VR_ARK_HoldThink;
	G->ar_mgr.set (&qfields::think, G->VR_ARK_HoldThink);
	// ar_mgr.nextthink = time + AR_TICK;
	G->ar_mgr.set (&qfields::nextthink, G->time + G->cVR_Forcegrab_AfterFoe);
	// ark_hold_at = time;
	G->ark_hold_at = G->time;
	// dprint(sprintf("arena_perks: the arena waits for the choice (%g s of its rest left)\n", ar_mgr.ark_resume_left));
	bi::dprint (bi::sprintf (qstr::arena_perks_the_arena_waits_for, E (G->ar_mgr)->ark_resume_left));
	// }
}

// vr_arena_perks.qc:277
void VR_ARK_HoldThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_HoldThink);
	// if(ark_open && (ark_seen_at <= 0) && (time - ark_open_at > ARK_UNSEEN))
	if ((G->ark_open && (G->ark_seen_at <= 0.0f)) && (G->time - G->ark_open_at) > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// VR_ARENA_PrintAll("ARENA - no perk panel to choose on: the offer is withdrawn\n");
		qc::VR_ARENA_PrintAll (qstr::arena_no_perk_panel_to_choose);
		// dprint("arena_perks: no panel showed the cards, the offer is withdrawn\n");
		bi::dprint (qstr::arena_perks_no_panel_showed_the);
		// ark_open = 0;
		G->ark_open = 0.0f;
	}
	// if(!ark_open)
	if (!QI (G->ark_open))
	{
		// VR_ARK_Resume();
		qc::VR_ARK_Resume ();
		// return;
		return;
	}
	// self.nextthink = time + AR_TICK;
	self.set (&qfields::nextthink, G->time + G->cVR_Forcegrab_AfterFoe);
	// }
}

// vr_arena_perks.qc:295
void VR_ARK_Offer (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Offer);
	int t0;
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// ark_offer_n = 0;
	G->ark_offer_n = 0.0f;
	// (a game for several players has no panel to choose on, arenacards::canOffer: no offer, and nothing said of it)
	if (svs.maxclients != 1)
	{
		return;
	}
	// ar_mgr.ark_offer_wave = xWave;
	G->ar_mgr.set (&qfields::ark_offer_wave, xWave);
	// if(!VR_ARK_Opt_On())
	t0 = QI (qc::VR_ARK_Opt_On ());
	if (!t0)
	{
		// dprint("arena_perks: a boss wave offers nothing (vr_arena_perks 0)\n");
		bi::dprint (qstr::arena_perks_a_boss_wave_offers);
		// return;
		return;
	}
	// VR_ARK_Choose(xWave);
	qc::VR_ARK_Choose (xWave);
	// if(ark_offer_n == 0)
	if (G->ark_offer_n == 0.0f)
	{
		// VR_ARENA_PrintAll("ARENA - every perk is taken already\n");
		qc::VR_ARENA_PrintAll (qstr::arena_every_perk_is_taken_already);
		// dprint("arena_perks: the pool is empty, nothing to offer\n");
		bi::dprint (qstr::arena_perks_the_pool_is_empty);
		// return;
		return;
	}
	// ark_open = 1;
	G->ark_open = 1.0f;
	// ark_open_serial = ark_open_serial + 1;
	G->ark_open_serial = G->ark_open_serial + 1.0f;
	// ark_open_at = time;
	G->ark_open_at = G->time;
	// ark_seen_at = 0;
	G->ark_seen_at = 0.0f;
	// VR_ARK_Hold();
	qc::VR_ARK_Hold ();
	// dprint(sprintf("arena_perks: wave %g offers %g cards (%g perks left)\n", xWave, ark_offer_n, VR_ARK_CountLeft()));
	F (OFS_RETURN) = qc::VR_ARK_CountLeft ();
	bi::dprint (bi::sprintf (qstr::arena_perks_wave_g_offers_g, xWave, G->ark_offer_n, F (OFS_RETURN)));
	// }
}

// vr_arena_perks.qc:325
float VR_ARK_CardSerial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardSerial);
	bool t0;
	// if(!VR_ARK_Running() || !ark_open) { return 0; }
	t0 = !qc::VR_ARK_Running ();
	if (t0 || (!G->ark_open))
	{
		return 0.0f;
	}
	// return ark_open_serial;
	return G->ark_open_serial;
}

// vr_arena_perks.qc:330
float VR_ARK_CardCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardCount);
	float ternary;
	bool t0;
	// float() VR_ARK_CardCount = { return VR_ARK_CardSerial() ? ark_offer_n : 0; }
	t0 = qc::VR_ARK_CardSerial () != 0.0f;
	if (t0)
	{
		ternary = G->ark_offer_n;
		return ternary;
	}
	ternary = 0.0f;
	return ternary;
}

// vr_arena_perks.qc:333
float VR_ARK_CardBit (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardBit);
	// if(i < 0 || i >= ark_offer_n) { return 0; }
	if ((i < 0.0f) || (i >= G->ark_offer_n))
	{
		return 0.0f;
	}
	// return ark_offer_bit[i];
	return (qc::ArrayGet_ark_offer_bit (i), F (OFS_RETURN));
}

// vr_arena_perks.qc:338
game::Str VR_ARK_CardTitle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardTitle);
	// string() VR_ARK_CardTitle = { return sprintf("BOSS WAVE %g CLEARED", ar_mgr.ark_offer_wave); }
	F (OFS_PARM1) = E (G->ar_mgr)->ark_offer_wave;
	I (OFS_PARM0) = qstr::boss_wave_g_cleared.id ();
	QCPP_BUILTIN (696246, 2, 65); // sprintf
	return game::Str (I (OFS_RETURN));
}

// vr_arena_perks.qc:340
float VR_ARK_PoolSize ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_PoolSize);
	// float() VR_ARK_PoolSize = { return ARK_POOL_N; }
	return G->FL_CLIENT_;
}

// vr_arena_perks.qc:343
float VR_ARK_CardsSeen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardsSeen);
	// if(ark_open && ark_seen_at <= 0) { dprint(sprintf("arena_perks: the panel shows the %g cards\n", ark_offer_n)); }
	if (G->ark_open && (G->ark_seen_at <= 0.0f))
	{
		bi::dprint (bi::sprintf (qstr::arena_perks_the_panel_shows_the, G->ark_offer_n));
	}
	// ark_seen_at = time;
	G->ark_seen_at = G->time;
	// return VR_ARK_CountTaken();
	return qc::VR_ARK_CountTaken ();
}

// vr_arena_perks.qc:351
float VR_ARK_CardPick (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardPick);
	float bit, t0;
	int name, p, o;
	// if(!ark_open || !ar_mgr) { return 0; }
	if ((!G->ark_open) || QCPP_ENOT (G->ar_mgr))
	{
		return 0.0f;
	}
	// float bit = VR_ARK_CardBit(i);
	bit = qc::VR_ARK_CardBit (i);
	// if(bit == 0) { return 0; }
	if (bit == 0.0f)
	{
		return 0.0f;
	}
	// string name = VR_ARK_Name(bit);
	name = qc::VR_ARK_Name (bit).id ();
	// VR_ARK_Take(bit);
	qc::VR_ARK_Take (bit);
	// VR_ARK_CloseOffer();
	qc::VR_ARK_CloseOffer ();
	// entity p = VR_PlayerAlive();
	p = qc::VR_PlayerAlive ().ofs ();
	// entity o = VR_Player();
	o = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(o)
	for (;;)
	{
		frame.loop ();
		if (!o)
			break;
		// if(o == p) { VR_ARENA_Show(o, sprintf("ARENA - %s taken\n\n%s\n", name, VR_ARK_What(bit)), AR_SAY); }
		if (o == p)
		{
			I (OFS_RETURN) = qc::VR_ARK_What (bit).id ();
			bi::sprintf (qstr::arena_s_taken_nl_nl_s, name, F (OFS_RETURN));
			qc::VR_ARENA_Show (Ent (o), game::Str (QI (F (OFS_RETURN))), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// else { VR_ARENA_Show(o, sprintf("ARENA - %s taken\n", name), AR_SAY); }
		}
		else
		{
			bi::sprintf (qstr::arena_s_taken_nl, name);
			qc::VR_ARENA_Show (Ent (o), game::Str (QI (F (OFS_RETURN))), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// o = VR_NextPlayer(o);
		}
		o = bi::find (Ent (o), fld::classname, qstr::player).ofs ();
	}
	// }
	// if(p != world) { stuffcmd(p, "bf\n"); } // (the same little haptic the shipped pickups give)
	if (p != G->world.ofs ())
	{
		qc::stuffcmd (Ent (p), qstr::bf_nl);
	}
	// dprint(sprintf("arena_perks: %s chosen (card %g of %g, %g perks)\n", name, i + 1, ark_offer_n, VR_ARK_CountTaken()));
	t0 = i + 1.0f;
	F (OFS_RETURN) = qc::VR_ARK_CountTaken ();
	bi::dprint (bi::sprintf (qstr::arena_perks_s_chosen_card_g, name, t0, G->ark_offer_n, F (OFS_RETURN)));
	// return 1;
	return 1.0f;
}

// vr_arena_perks.qc:377
void VR_ARK_DebugOffer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_DebugOffer);
	float every, t0;
	// if(!VR_ARK_Running()) { dprint("arena_perks: no Survival Arena run here (not an arena map)\n"); return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		bi::dprint (qstr::arena_perks_no_survival_arena_run);
		return;
	}
	// if(!VR_ARENA_Between())
	t0 = qc::VR_ARENA_Between ();
	if (!QI (t0))
	{
		// VR_ARENA_PrintAll("ARENA - perk cards come only between two waves\n");
		qc::VR_ARENA_PrintAll (qstr::arena_perk_cards_come_only_between);
		// return;
		return;
	}
	// float every = max(1, VR_ARENA_BossEvery());
	every = qbi::max_ (1.0f, qc::VR_ARENA_BossEvery ());
	// VR_ARK_Offer(max(every, ceil(max(ar_wave, 1) / every) * every));
	t0 = qbi::ceil (qbi::max_ (G->ar_wave, 1.0f) / every) * every;
	qc::VR_ARK_Offer (qbi::max_ (every, t0));
	// }
}

// vr_arena_perks.qc:395
void VR_ARK_Heal (Ent p, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Heal);
	// if(!(p.flags & FL_CLIENT)) { return; }
	if (!QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if(p.health <= 0) { return; }
	if (E (p)->health <= 0.0f)
	{
		return;
	}
	// if(p.max_health <= 0) { p.max_health = VR_MaxHealth(p); }
	if (E (p)->max_health <= 0.0f)
	{
		p.set (&qfields::max_health, qc::VR_MaxHealth (p));
	}
	// if(p.health >= p.max_health) { return; }
	if (E (p)->health >= E (p)->max_health)
	{
		return;
	}
	// p.health = min(p.health + xUp, p.max_health);
	p.set (&qfields::health, qbi::min_ (E (p)->health + xUp, E (p)->max_health));
	// }
}

// vr_arena_perks.qc:406
void VR_ARK_GiveQuad (Ent p, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_GiveQuad);
	// if(p.super_damage_finished >= time + xSecs) { return; }
	if (E (p)->super_damage_finished >= (G->time + xSecs))
	{
		return;
	}
	// p.super_time = 1;
	p.set (&qfields::super_time, 1.0f);
	// p.super_damage_finished = time + xSecs;
	p.set (&qfields::super_damage_finished, G->time + xSecs);
	// VR_ItemUtil_EntAddItem(p, IID_QUAD);
	qc::VR_ItemUtil_EntAddItem (p, G->MOVETYPE_BOUNCE_);
	// VR_QuadSound(p, "the arena's Quad Strike");
	qc::VR_QuadSound (p, qstr::the_arena_s_quad_strike);
	// }
}

// vr_arena_perks.qc:418
void VR_ARK_SecondWind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_SecondWind);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float top, was, t0;
	int p;
	// for(p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(!(p.flags & FL_CLIENT)) { continue; }
		if (!QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_)))
		{
			// float top = VR_MaxHealth(p) + ARK_WIND_HP;
		}
		else
		{
			F (OFS_RETURN) = qc::VR_MaxHealth (Ent (p));
			top = F (OFS_RETURN) + G->VR_GRAB_AMMO_POUCH_;
			// if(p.max_health < top)
			if (E (p)->max_health < top)
			{
				// float was = p.max_health;
				was = E (p)->max_health;
				// p.max_health = top;
				Ent (p).set (&qfields::max_health, top);
				// if((was > 0) && (p.health > 0) && (p.health >= was)) { p.health = top; } // (full at the old top: 15 more)
				t0 = was > 0.0f;
				if (QI (t0))
				{
					t1 = E (p)->health > 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (p)->health >= was;
				}
				if (t0 && t1)
				{
					Ent (p).set (&qfields::health, top);
				}
				// dprint(sprintf("arena_perks: Second Wind: %s's health tops at %g\n", p.classname, top));
				bi::dprint (bi::sprintf (qstr::arena_perks_second_wind_s_s, E (p)->classname.bits (), top));
			}
			// }
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// }
}

// vr_arena_perks.qc:437
float VR_ARK_TopUp (Ent p, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_TopUp);
	float have, top, gave;
	// float have = VR_AmmoUtil_GetAmmoCountByAmmoId(p, xAid);
	have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, xAid);
	// float top = VR_MaxAmmo(p, xAid);
	top = qc::VR_MaxAmmo (p, xAid);
	// if(have >= top) { return 0; }
	if (have >= top)
	{
		return 0.0f;
	}
	// float gave = min(ARK_QUART_AMMO, top - have);
	gave = qbi::min_ (G->VR_GRAB_AMMO_POUCH_, top - have);
	// VR_AmmoUtil_AddAmmoCountByAmmoId(p, xAid, gave);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (p, xAid, gave);
	// return gave;
	return gave;
}

// vr_arena_perks.qc:448
float VR_ARK_Quartermaster (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Quartermaster);
	float gave;
	// float gave = 0;
	gave = 0.0f;
	// if(((p.items & IT_SHOTGUN) != 0) || ((p.items & IT_SUPER_SHOTGUN) != 0)) { gave = gave + VR_ARK_TopUp(p, AID_SHELLS); }
	if ((float)((int)E (p)->items & (int)G->TRUE_) != 0.0f || (float)((int)E (p)->items & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, G->TRUE_);
	}
	// if(((p.items & IT_NAILGUN) != 0) || ((p.items & IT_SUPER_NAILGUN) != 0)) { gave = gave + VR_ARK_TopUp(p, AID_NAILS); }
	if ((float)((int)E (p)->items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f ||
	    (float)((int)E (p)->items & (int)G->FL_CLIENT_) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, G->VR_ATT_DAGGER_);
	}
	// if(((p.items & IT_GRENADE_LAUNCHER) != 0) || ((p.items & IT_ROCKET_LAUNCHER) != 0)) { gave = gave + VR_ARK_TopUp(p, AID_ROCKETS); }
	if ((float)((int)E (p)->items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f ||
	    (float)((int)E (p)->items & (int)G->FL_MONSTER_) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// if((p.items & IT_LIGHTNING) != 0) { gave = gave + VR_ARK_TopUp(p, AID_CELLS); }
	if ((float)((int)E (p)->items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// return gave;
	return gave;
}

// vr_arena_perks.qc:463
void VR_ARK_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Frame);
	float t0;
	// if(!VR_ARK_Running()) { return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return;
	}
	// if((ar_mgr.ark_taken & ARK_WIND) != 0) { VR_ARK_SecondWind(); }
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::VR_ARK_SecondWind ();
	}
	// }
}

// vr_arena_perks.qc:469
void VR_ARK_WaveDone (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_WaveDone);
	float gave, living, t0;
	int p;
	// if(!VR_ARK_Running()) { return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return;
	}
	// if((ar_mgr.ark_taken & ARK_QUART) != 0)
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)G->FL_MONSTER_) != 0.0f)
	{
		// float gave = 0;
		gave = 0.0f;
		// float living = 0;
		living = 0.0f;
		// for(p = VR_Player(); p; p = VR_NextPlayer(p))
		p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!p)
				break;
			// if(!(p.flags & FL_CLIENT)) { continue; }
			if (!QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_)))
			{
				// if(p.health <= 0) { continue; }
			}
			else if (E (p)->health <= 0.0f)
			{
				// gave = gave + VR_ARK_Quartermaster(p);
			}
			else
			{
				gave = gave + qc::VR_ARK_Quartermaster (Ent (p));
				// living = living + 1;
				living = living + 1.0f;
				// }
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		// VR_ARENA_PrintAll(sprintf("ARENA - Quartermaster: %g rounds back (%g armed)\n", gave, living));
		qc::VR_ARENA_PrintAll (
		    game::Str (QI (bi::sprintf (qstr::arena_quartermaster_g_rounds_back_g, gave, living).bits ())));
		// dprint(sprintf("arena_perks: Quartermaster: wave %g gave %g rounds to %g players\n", xWave, gave, living));
		bi::dprint (bi::sprintf (qstr::arena_perks_quartermaster_wave_g_gave, xWave, gave, living));
	}
	// if(VR_ARENA_IsBossWave(xWave)) { VR_ARK_Offer(xWave); }
	t0 = qc::VR_ARENA_IsBossWave (xWave) != 0.0f;
	if (QI (t0))
	{
		qc::VR_ARK_Offer (xWave);
	}
	// }
}

// vr_arena_perks.qc:494
void VR_ARK_Kill (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Kill);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float bits, before, t0;
	// if(!VR_ARK_Running()) { return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return;
	}
	// if(!by || !(by.flags & FL_CLIENT)) { return; }
	if (QCPP_ENOT (by) || !(float)((int)E (by)->flags & (int)G->FL_CLIENT_))
	{
		return;
	}
	// float bits = ar_mgr.ark_taken;
	bits = E (G->ar_mgr)->ark_taken;
	// if(bits == 0) { return; }
	if (bits == 0.0f)
	{
		return;
	}
	// if(((bits & ARK_QUAD) != 0) && (hit_kind == QVR_HITKIND_MELEE))
	t1 = G->hit_kind == G->TRUE_;
	if (((float)((int)bits & (int)G->TRUE_) != 0.0f) && t1)
	{
		// VR_ARK_GiveQuad(by, ARK_QUAD_SECS);
		qc::VR_ARK_GiveQuad (by, G->VR_ATT_DAGGER_);
		// dprint(sprintf("arena_perks: Quad Strike: %g s of quad for a hand kill of %s\n", ARK_QUAD_SECS, e.classname));
		bi::dprint (bi::sprintf (qstr::arena_perks_quad_strike_g_s, G->VR_ATT_DAGGER_, E (e)->classname.bits ()));
	}
	// if(((bits & ARK_FEED) != 0) && (time >= ar_mgr.ark_feed_at))
	if ((float)((int)bits & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f && G->time >= E (G->ar_mgr)->ark_feed_at)
	{
		// ar_mgr.ark_feed_at = time + ARK_FEED_GAP;
		G->ar_mgr.set (&qfields::ark_feed_at, G->time + G->TRUE_);
		// float before = by.health;
		before = E (by)->health;
		// VR_ARK_Heal(by, ARK_FEED_HP);
		qc::VR_ARK_Heal (by, G->AID_LAVA_NAILS_);
		// dprint(sprintf("arena_perks: Feeder: %g back for %s (%g health)\n", by.health - before, e.classname, by.health));
		bi::dprint (
		    bi::sprintf (qstr::arena_perks_feeder_g_back_for, E (by)->health - before, E (e)->classname.bits (), E (by)->health));
	}
	// }
}

// vr_arena_perks.qc:518
void VR_ARK_Decap (Ent e, Ent by, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Decap);
	float before, t0;
	// if(!VR_ARK_Running()) { return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return;
	}
	// if((ar_mgr.ark_taken & ARK_SNAP) == 0) { return; }
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)G->VR_ATT_DAGGER_) == 0.0f)
	{
		return;
	}
	// if(!by || !(by.flags & FL_CLIENT)) { return; }
	if (QCPP_ENOT (by) || !(float)((int)E (by)->flags & (int)G->FL_CLIENT_))
	{
		return;
	}
	// float before = by.health;
	before = E (by)->health;
	// VR_ARK_Heal(by, ARK_SNAP_HP);
	qc::VR_ARK_Heal (by, G->VR_MELEE_JUMP_);
	// dprint(sprintf("arena_perks: Neck Snapper: %g back for %s (%g health)\n", by.health - before, e.classname, by.health));
	bi::dprint (
	    bi::sprintf (qstr::arena_perks_neck_snapper_g_back, E (by)->health - before, E (e)->classname.bits (), E (by)->health));
	// }
}

// vr_arena_perks.qc:531
void VR_ARK_ArmorBonus (Ent p, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_ArmorBonus);
	float t0;
	// if(!VR_ARK_Running()) { return; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return;
	}
	// if((ar_mgr.ark_taken & ARK_IRON) == 0) { return; }
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) == 0.0f)
	{
		return;
	}
	// if(!(p.flags & FL_CLIENT)) { return; }
	if (!QI ((float)((int)E (p)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// p.armorvalue = xValue + ARK_IRON_ARM;
	p.set (&qfields::armorvalue, xValue + G->IID_ROCKETS_);
	// dprint(sprintf("arena_perks: Iron Skin: armour worth %g, not %g\n", p.armorvalue, xValue));
	bi::dprint (bi::sprintf (qstr::arena_perks_iron_skin_armour_worth, E (p)->armorvalue, xValue));
	// }
}

// vr_arena_perks.qc:542
float VR_ARK_Kept ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Kept);
	float t0;
	// if(!VR_ARK_Running()) { return FALSE; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return 0.0f;
	}
	// return (ar_mgr.ark_taken & ARK_SPOIL) != 0;
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f;
}

// vr_arena_perks.qc:551
float VR_ARK_PlateCost (Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_PlateCost);
	float t0;
	// if(!VR_ARK_Running()) { return 1; }
	t0 = qc::VR_ARK_Running ();
	if (!QI (t0))
	{
		return 1.0f;
	}
	// if((ar_mgr.ark_taken & ARK_OPEN) == 0) { return 1; }
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)G->VR_HANDGUARD_MAIN_) == 0.0f)
	{
		return 1.0f;
	}
	// if(!(xBy.flags & FL_CLIENT)) { return 1; }
	if (!QI ((float)((int)E (xBy)->flags & (int)G->FL_CLIENT_)))
	{
		return 1.0f;
	}
	// return ARK_OPEN_COST;
	return G->VR_ATT_DAGGER_;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_VR_ARK_PERKS ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_VR_ARK_PERKS (F (OFS_PARM0));
}
void ArraySet_ark_offer_bit ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ark_offer_bit (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ark_offer_bit ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ark_offer_bit (F (OFS_PARM0));
}
void VR_ARK_PoolBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_PoolBit (F (OFS_PARM0));
}
void VR_ARK_IndexOf ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_IndexOf (F (OFS_PARM0));
}
void VR_ARK_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARK_Name (F (OFS_PARM0)).id ();
}
void VR_ARK_What ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARK_What (F (OFS_PARM0)).id ();
}
void VR_ARK_Model ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARK_Model (F (OFS_PARM0)).id ();
}
void VR_ARK_Colour ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_ARK_Colour (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_ARK_Opt_On ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Opt_On ();
}
void VR_ARK_Opt_Count ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Opt_Count ();
}
void VR_ARK_Running ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Running ();
}
void VR_ARK_Has ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Has (F (OFS_PARM0));
}
void VR_ARK_CountTaken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CountTaken ();
}
void VR_ARK_CountLeft ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CountLeft ();
}
void VR_ARK_Take ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Take (F (OFS_PARM0));
}
void VR_ARK_Untaken ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Untaken (F (OFS_PARM0));
}
void VR_ARK_CanOffer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CanOffer (F (OFS_PARM0));
}
void VR_ARK_OfferTurn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_OfferTurn (F (OFS_PARM0));
}
void VR_ARK_Choose ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Choose (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARK_Resume ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Resume ();
	QCPP_DONEG ();
}
void VR_ARK_CloseOffer ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_CloseOffer ();
	QCPP_DONEG ();
}
void VR_ARK_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Hold ();
	QCPP_DONEG ();
}
void VR_ARK_HoldThink ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_HoldThink (game::self ());
	QCPP_DONEG ();
}
void VR_ARK_Offer ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Offer (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARK_CardSerial ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CardSerial ();
}
void VR_ARK_CardCount ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CardCount ();
}
void VR_ARK_CardBit ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CardBit (F (OFS_PARM0));
}
void VR_ARK_CardTitle ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARK_CardTitle ().id ();
}
void VR_ARK_PoolSize ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_PoolSize ();
}
void VR_ARK_CardsSeen ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CardsSeen ();
}
void VR_ARK_CardPick ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_CardPick (F (OFS_PARM0));
}
void VR_ARK_DebugOffer ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_DebugOffer ();
	QCPP_DONEG ();
}
void VR_ARK_Heal ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Heal (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ARK_GiveQuad ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_GiveQuad (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ARK_SecondWind ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_SecondWind ();
	QCPP_DONEG ();
}
void VR_ARK_TopUp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_TopUp (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void VR_ARK_Quartermaster ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Quartermaster (Ent (I (OFS_PARM0)));
}
void VR_ARK_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Frame ();
	QCPP_DONEG ();
}
void VR_ARK_WaveDone ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_WaveDone (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_ARK_Kill ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Kill (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_ARK_Decap ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_Decap (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_ARK_ArmorBonus ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARK_ArmorBonus (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_ARK_Kept ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_Kept ();
}
void VR_ARK_PlateCost ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARK_PlateCost (Ent (I (OFS_PARM0)));
}
} // namespace qct
