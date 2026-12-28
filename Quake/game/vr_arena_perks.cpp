// vr_arena_perks.cpp -- the game code of QuakeC's vr_arena_perks.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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


// vr_arena_perks.qc:93
float VR_ARK_PoolBit (float xIndex)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_PoolBit);
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		// if(xIndex == i) { return VR_ARK_PERKS[i].bit; }
		if (xIndex == i)
		{
			return F (g::VR_ARK_PERKS_ + game::arrayIndex (i * 7.0f, 56));
		}
		i = i + 1.0f;
	}
	return 0.0f;
}

// vr_arena_perks.qc:103
float VR_ARK_IndexOf (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_IndexOf);
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		// if(VR_ARK_PERKS[i].bit == xBit) { return i; }
		if (F (g::VR_ARK_PERKS_ + game::arrayIndex (i * 7.0f, 56)) == xBit)
		{
			return i;
		}
		i = i + 1.0f;
	}
	return -1.0f;
}

// vr_arena_perks.qc:112
game::Str VR_ARK_Name (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Name);
	float i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].name : "";
	if (i >= 0.0f)
	{
		return game::Str (QI (F (g::VR_ARK_PERKS_ + game::arrayIndex ((i * 7.0f) + 1.0f, 56))));
	}
	return qstr::empty;
}

// vr_arena_perks.qc:118
game::Str VR_ARK_What (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_What);
	float i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].what : "";
	if (i >= 0.0f)
	{
		return game::Str (QI (F (g::VR_ARK_PERKS_ + game::arrayIndex ((i * 7.0f) + 2.0f, 56))));
	}
	return qstr::empty;
}

// vr_arena_perks.qc:124
game::Str VR_ARK_Model (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Model);
	float i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].model : "";
	if (i >= 0.0f)
	{
		return game::Str (QI (F (g::VR_ARK_PERKS_ + game::arrayIndex ((i * 7.0f) + 3.0f, 56))));
	}
	return qstr::empty;
}

// vr_arena_perks.qc:130
glm::vec3 VR_ARK_Colour (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Colour);
	glm::vec3 v0;
	float i = qc::VR_ARK_IndexOf (xBit);
	// return i >= 0 ? VR_ARK_PERKS[i].colour : '0.5 0.5 0.5';
	if (i >= 0.0f)
	{
		float t0 = (i * 7.0f) + 4.0f;
		v0.x = F (g::VR_ARK_PERKS_ + game::arrayIndex (t0, 56));
		v0.y = F (g::VR_ARK_PERKS_ + game::arrayIndex (t0 + 1.0f, 56));
		v0.z = F (g::VR_ARK_PERKS_ + game::arrayIndex (t0 + 2.0f, 56));
		return v0;
	}
	return glm::vec3 (0.5f, 0.5f, 0.5f);
}

// vr_arena_perks.qc:139
float VR_ARK_Opt_On ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Opt_On);
	// float() VR_ARK_Opt_On    { return cvar_hget(cvarh_vr_arena_perks) != 0; }
	return float (qbi::cvar_hget (G->cvarh_vr_arena_perks) != 0.0f);
}

// vr_arena_perks.qc:145
float VR_ARK_Opt_Count ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Opt_Count);
	float t0 = qbi::cvar_hget (G->cvarh_vr_arena_perk_count);
	F (OFS_PARM0) = qc::VR_ARENA_SkillWhole (t0 * qc::VR_ARENA_Skill (0.75f, 1.25f, 1.5f));
	F (OFS_PARM1) = 1.0f;
	F (OFS_PARM2) = qk::ARK_POOL_N;
	QCPP_CALL (695992, 3, game::entry<qc::clamp>);
	return F (OFS_RETURN);
}

// vr_arena_perks.qc:151
float VR_ARK_Running ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Running);
	if (!G->ar_mgr)
	{
		return 0.0f;
	}
	return qc::VR_ARENA_On ();
}

// vr_arena_perks.qc:157
float VR_ARK_Has (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Has);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 0.0f;
	}
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)xBit) != 0.0f;
}

// vr_arena_perks.qc:164
float VR_ARK_CountTaken ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CountTaken);
	float n = 0.0f;
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 0.0f;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		float t0 = E (G->ar_mgr)->ark_taken;
		if ((float)((int)t0 & (int)qc::VR_ARK_PoolBit (i)))
		{
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	return n;
}

// vr_arena_perks.qc:175
float VR_ARK_CountLeft ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CountLeft);
	// float() VR_ARK_CountLeft = { return ARK_POOL_N - VR_ARK_CountTaken(); }
	return qk::ARK_POOL_N - qc::VR_ARK_CountTaken ();
}

// vr_arena_perks.qc:179
float VR_ARK_Take (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Take);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 0.0f;
	}
	if (qc::VR_ARK_Has (xBit) != 0.0f)
	{
		return 0.0f;
	}
	G->ar_mgr.set (&qfields::ark_taken, (float)((int)E (G->ar_mgr)->ark_taken | (int)xBit));
	if (qbi::cvar_hget (G->cvarh_developer) != 0.0f)
	{
		float t0 = qc::VR_ARK_Name (xBit).bits ();
		bi::dprint (bi::sprintf (qstr::arena_perks_s_taken_g_of, t0, qc::VR_ARK_CountTaken (), qk::ARK_POOL_N));
	}
	return 1.0f;
}

// vr_arena_perks.qc:189
float VR_ARK_Untaken (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Untaken);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 1.0f;
	}
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)xBit) == 0.0f;
}

// vr_arena_perks.qc:195
float VR_ARK_CanOffer (float xBit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CanOffer);
	// float(float xBit) VR_ARK_CanOffer = { return (xBit != 0) && VR_ARK_Untaken(xBit); }
	return (xBit != 0.0f) && qc::VR_ARK_Untaken (xBit);
}

// vr_arena_perks.qc:214
float VR_ARK_OfferTurn (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_OfferTurn);
	// float(float xWave) VR_ARK_OfferTurn = { return VR_ARENA_Mod(xWave, ARK_POOL_N); }
	return qc::VR_ARENA_Mod (xWave, qk::ARK_POOL_N);
}

// vr_arena_perks.qc:219
void VR_ARK_Choose (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Choose);
	float want = qc::VR_ARK_Opt_Count ();
	float left = qc::VR_ARK_CountLeft ();
	float turn = qc::VR_ARK_OfferTurn (xWave);
	float n = 0.0f;
	if (want > left)
	{
		want = left;
	}
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N) && (n < want))
	{
		float bit = qc::VR_ARK_PoolBit (qc::VR_ARENA_Mod (turn + i, qk::ARK_POOL_N));
		if (!QI (qc::VR_ARK_CanOffer (bit)))
		{
		}
		else
		{
			game::ref (G->ark_offer_bit, n) = bit;
			n = n + 1.0f;
		}
		i = i + 1.0f;
	}
	G->ark_offer_n = n;
}

// vr_arena_perks.qc:240
void VR_ARK_Resume ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Resume);
	if (!G->ar_mgr)
	{
		return;
	}
	if (E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink))
	{
		return;
	}
	float held = G->time - G->ark_hold_at;
	if (G->ar_rest_at > 0.0f)
	{
		G->ar_rest_at = G->ar_rest_at + held;
	}
	G->ar_mgr.set (&qfields::think, E (G->ar_mgr)->ark_resume);
	G->ar_mgr.set (&qfields::nextthink, G->time + E (G->ar_mgr)->ark_resume_left);
	G->ark_hold_at = 0.0f;
	bi::dprint (bi::sprintf (qstr::arena_perks_the_arena_goes_on, held, E (G->ar_mgr)->ark_resume_left));
}

// vr_arena_perks.qc:254
void VR_ARK_CloseOffer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CloseOffer);
	G->ark_open = 0.0f;
	qc::VR_ARK_Resume ();
}

// vr_arena_perks.qc:262
void VR_ARK_Hold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Hold);
	if (!G->ar_mgr)
	{
		return;
	}
	if (E (G->ar_mgr)->think == game::Fn (fnum::VR_ARK_HoldThink))
	{
		return;
	}
	if (!QI (qc::VR_ARENA_Between ()))
	{
		return;
	}
	G->ar_mgr.set (&qfields::ark_resume, E (G->ar_mgr)->think);
	G->ar_mgr.set (&qfields::ark_resume_left, qbi::max_ (0.0f, E (G->ar_mgr)->nextthink - G->time));
	G->ar_mgr.set (&qfields::think, game::Fn (fnum::VR_ARK_HoldThink));
	G->ar_mgr.set (&qfields::nextthink, G->time + qk::AR_TICK);
	G->ark_hold_at = G->time;
	bi::dprint (bi::sprintf (qstr::arena_perks_the_arena_waits_for, E (G->ar_mgr)->ark_resume_left));
}

// vr_arena_perks.qc:277
void VR_ARK_HoldThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_HoldThink);
	if ((G->ark_open && (G->ark_seen_at <= 0.0f)) && (G->time - G->ark_open_at) > qk::ARK_UNSEEN)
	{
		qc::VR_ARENA_PrintAll (qstr::arena_no_perk_panel_to_choose);
		bi::dprint (qstr::arena_perks_no_panel_showed_the);
		G->ark_open = 0.0f;
	}
	if (!QI (G->ark_open))
	{
		qc::VR_ARK_Resume ();
		return;
	}
	self.set (&qfields::nextthink, G->time + qk::AR_TICK);
}

// vr_arena_perks.qc:295
void VR_ARK_Offer (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Offer);
	qc::VR_ARK_CloseOffer ();
	G->ark_offer_n = 0.0f;
	// (a game for several players has no panel to choose on, arenacards::canOffer: no offer, and nothing said of it)
	if (svs.maxclients != 1)
	{
		return;
	}
	G->ar_mgr.set (&qfields::ark_offer_wave, xWave);
	if (!QI (qc::VR_ARK_Opt_On ()))
	{
		bi::dprint (qstr::arena_perks_a_boss_wave_offers);
		return;
	}
	qc::VR_ARK_Choose (xWave);
	if (G->ark_offer_n == 0.0f)
	{
		qc::VR_ARENA_PrintAll (qstr::arena_every_perk_is_taken_already);
		bi::dprint (qstr::arena_perks_the_pool_is_empty);
		return;
	}
	G->ark_open = 1.0f;
	G->ark_open_serial = G->ark_open_serial + 1.0f;
	G->ark_open_at = G->time;
	G->ark_seen_at = 0.0f;
	qc::VR_ARK_Hold ();
	float t90 = qc::VR_ARK_CountLeft ();
	bi::dprint (bi::sprintf (qstr::arena_perks_wave_g_offers_g, xWave, G->ark_offer_n, t90));
}

// vr_arena_perks.qc:325
float VR_ARK_CardSerial ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardSerial);
	if (!qc::VR_ARK_Running () || (!G->ark_open))
	{
		return 0.0f;
	}
	return G->ark_open_serial;
}

// vr_arena_perks.qc:330
float VR_ARK_CardCount ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardCount);
	float ternary;
	// float() VR_ARK_CardCount = { return VR_ARK_CardSerial() ? ark_offer_n : 0; }
	if (qc::VR_ARK_CardSerial () != 0.0f)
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
	if ((i < 0.0f) || (i >= G->ark_offer_n))
	{
		return 0.0f;
	}
	return game::at (G->ark_offer_bit, i);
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
	return qk::ARK_POOL_N;
}

// vr_arena_perks.qc:343
float VR_ARK_CardsSeen ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardsSeen);
	if (G->ark_open && (G->ark_seen_at <= 0.0f))
	{
		bi::dprint (bi::sprintf (qstr::arena_perks_the_panel_shows_the, G->ark_offer_n));
	}
	G->ark_seen_at = G->time;
	return qc::VR_ARK_CountTaken ();
}

// vr_arena_perks.qc:351
float VR_ARK_CardPick (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_CardPick);
	if ((!G->ark_open) || QCPP_ENOT (G->ar_mgr))
	{
		return 0.0f;
	}
	float bit = qc::VR_ARK_CardBit (i);
	if (bit == 0.0f)
	{
		return 0.0f;
	}
	int name = qc::VR_ARK_Name (bit).id ();
	qc::VR_ARK_Take (bit);
	qc::VR_ARK_CloseOffer ();
	int p = qc::VR_PlayerAlive ().ofs ();
	int o = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && o)
	{
		if (o == p)
		{
			I (OFS_RETURN) = qc::VR_ARK_What (bit).id ();
			bi::sprintf (qstr::arena_s_taken_nl_nl_s, name, F (OFS_RETURN));
			qc::VR_ARENA_Show (Ent (o), game::Str (QI (F (OFS_RETURN))), qk::AR_SAY);
		}
		else
		{
			bi::sprintf (qstr::arena_s_taken_nl, name);
			qc::VR_ARENA_Show (Ent (o), game::Str (QI (F (OFS_RETURN))), qk::AR_SAY);
		}
		o = bi::find (Ent (o), fld::classname, qstr::player).ofs ();
	}
	// (the same little haptic the shipped pickups give)
	if (p != G->world.ofs ())
	{
		qc::stuffcmd (Ent (p), qstr::bf_nl);
	}
	float t0 = i + 1.0f;
	float t90 = qc::VR_ARK_CountTaken ();
	bi::dprint (bi::sprintf (qstr::arena_perks_s_chosen_card_g, name, t0, G->ark_offer_n, t90));
	return 1.0f;
}

// vr_arena_perks.qc:377
void VR_ARK_DebugOffer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_DebugOffer);
	if (!QI (qc::VR_ARK_Running ()))
	{
		bi::dprint (qstr::arena_perks_no_survival_arena_run);
		return;
	}
	if (!QI (qc::VR_ARENA_Between ()))
	{
		qc::VR_ARENA_PrintAll (qstr::arena_perk_cards_come_only_between);
		return;
	}
	float every = qbi::max_ (1.0f, qc::VR_ARENA_BossEvery ());
	qc::VR_ARK_Offer (qbi::max_ (every, qbi::ceil (qbi::max_ (G->ar_wave, 1.0f) / every) * every));
}

// vr_arena_perks.qc:395
void VR_ARK_Heal (Ent p, float xUp)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Heal);
	if (!QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	if (E (p)->health <= 0.0f)
	{
		return;
	}
	if (E (p)->max_health <= 0.0f)
	{
		p.set (&qfields::max_health, qc::VR_MaxHealth (p));
	}
	if (E (p)->health >= E (p)->max_health)
	{
		return;
	}
	p.set (&qfields::health, qbi::min_ (E (p)->health + xUp, E (p)->max_health));
}

// vr_arena_perks.qc:406
void VR_ARK_GiveQuad (Ent p, float xSecs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_GiveQuad);
	if (E (p)->super_damage_finished >= (G->time + xSecs))
	{
		return;
	}
	p.set (&qfields::super_time, 1.0f);
	p.set (&qfields::super_damage_finished, G->time + xSecs);
	qc::VR_ItemUtil_EntAddItem (p, qk::IID_QUAD);
	qc::VR_QuadSound (p, qstr::the_arena_s_quad_strike);
}

// vr_arena_perks.qc:418
void VR_ARK_SecondWind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_SecondWind);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (!QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT)))
		{
		}
		else
		{
			float top = qc::VR_MaxHealth (Ent (p)) + qk::ARK_WIND_HP;
			if (E (p)->max_health < top)
			{
				float was = E (p)->max_health;
				Ent (p).set (&qfields::max_health, top);
				// (full at the old top: 15 more)
				float t0 = was > 0.0f;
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
				bi::dprint (bi::sprintf (qstr::arena_perks_second_wind_s_s, E (p)->classname.bits (), top));
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// vr_arena_perks.qc:437
float VR_ARK_TopUp (Ent p, float xAid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_TopUp);
	float have = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, xAid);
	float top = qc::VR_MaxAmmo (p, xAid);
	if (have >= top)
	{
		return 0.0f;
	}
	float gave = qbi::min_ (qk::ARK_QUART_AMMO, top - have);
	qc::VR_AmmoUtil_AddAmmoCountByAmmoId (p, xAid, gave);
	return gave;
}

// vr_arena_perks.qc:448
float VR_ARK_Quartermaster (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Quartermaster);
	float gave = 0.0f;
	if ((float)((int)E (p)->items & (int)qk::IT_SHOTGUN) != 0.0f ||
	    (float)((int)E (p)->items & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, qk::AID_SHELLS);
	}
	if ((float)((int)E (p)->items & (int)qk::IT_NAILGUN) != 0.0f ||
	    (float)((int)E (p)->items & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, qk::AID_NAILS);
	}
	if ((float)((int)E (p)->items & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f ||
	    (float)((int)E (p)->items & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, qk::AID_ROCKETS);
	}
	if ((float)((int)E (p)->items & (int)qk::IT_LIGHTNING) != 0.0f)
	{
		gave = gave + qc::VR_ARK_TopUp (p, qk::AID_CELLS);
	}
	return gave;
}

// vr_arena_perks.qc:463
void VR_ARK_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Frame);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return;
	}
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_WIND) != 0.0f)
	{
		qc::VR_ARK_SecondWind ();
	}
}

// vr_arena_perks.qc:469
void VR_ARK_WaveDone (float xWave)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_WaveDone);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return;
	}
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_QUART) != 0.0f)
	{
		float gave = 0.0f;
		float living = 0.0f;
		int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
		while (frame.turn () && p)
		{
			if (!QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT)))
			{
			}
			else if (E (p)->health <= 0.0f)
			{
			}
			else
			{
				gave = gave + qc::VR_ARK_Quartermaster (Ent (p));
				living = living + 1.0f;
			}
			p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
		}
		qc::VR_ARENA_PrintAll (
		    game::Str (QI (bi::sprintf (qstr::arena_quartermaster_g_rounds_back_g, gave, living).bits ())));
		bi::dprint (bi::sprintf (qstr::arena_perks_quartermaster_wave_g_gave, xWave, gave, living));
	}
	if (qc::VR_ARENA_IsBossWave (xWave) != 0.0f)
	{
		qc::VR_ARK_Offer (xWave);
	}
}

// vr_arena_perks.qc:494
void VR_ARK_Kill (Ent e, Ent by)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Kill);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return;
	}
	if (QCPP_ENOT (by) || !(float)((int)E (by)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	float bits = E (G->ar_mgr)->ark_taken;
	if (bits == 0.0f)
	{
		return;
	}
	if (((float)((int)bits & (int)qk::QVR_HITKIND_MELEE) != 0.0f) && (G->hit_kind == qk::ARK_QUAD))
	{
		qc::VR_ARK_GiveQuad (by, qk::ARK_QUAD_SECS);
		bi::dprint (bi::sprintf (qstr::arena_perks_quad_strike_g_s, qk::ARK_QUAD_SECS, E (e)->classname.bits ()));
	}
	if ((float)((int)bits & (int)qk::ARK_FEED) != 0.0f && G->time >= E (G->ar_mgr)->ark_feed_at)
	{
		G->ar_mgr.set (&qfields::ark_feed_at, G->time + qk::ARK_FEED_GAP);
		float before = E (by)->health;
		qc::VR_ARK_Heal (by, qk::ARK_FEED_HP);
		bi::dprint (
		    bi::sprintf (qstr::arena_perks_feeder_g_back_for, E (by)->health - before, E (e)->classname.bits (), E (by)->health));
	}
}

// vr_arena_perks.qc:518
void VR_ARK_Decap (Ent e, Ent by, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Decap);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return;
	}
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_SNAP) == 0.0f)
	{
		return;
	}
	if (QCPP_ENOT (by) || !(float)((int)E (by)->flags & (int)qk::FL_CLIENT))
	{
		return;
	}
	float before = E (by)->health;
	qc::VR_ARK_Heal (by, qk::ARK_SNAP_HP);
	bi::dprint (
	    bi::sprintf (qstr::arena_perks_neck_snapper_g_back, E (by)->health - before, E (e)->classname.bits (), E (by)->health));
}

// vr_arena_perks.qc:531
void VR_ARK_ArmorBonus (Ent p, float xValue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_ArmorBonus);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return;
	}
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_IRON) == 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)E (p)->flags & (int)qk::FL_CLIENT)))
	{
		return;
	}
	p.set (&qfields::armorvalue, xValue + qk::ARK_IRON_ARM);
	bi::dprint (bi::sprintf (qstr::arena_perks_iron_skin_armour_worth, E (p)->armorvalue, xValue));
}

// vr_arena_perks.qc:542
float VR_ARK_Kept ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_Kept);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 0.0f;
	}
	return (float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_SPOIL) != 0.0f;
}

// vr_arena_perks.qc:551
float VR_ARK_PlateCost (Ent xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARK_PlateCost);
	if (!QI (qc::VR_ARK_Running ()))
	{
		return 1.0f;
	}
	if ((float)((int)E (G->ar_mgr)->ark_taken & (int)qk::ARK_OPEN) == 0.0f)
	{
		return 1.0f;
	}
	if (!QI ((float)((int)E (xBy)->flags & (int)qk::FL_CLIENT)))
	{
		return 1.0f;
	}
	return qk::ARK_OPEN_COST;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
