// vr_arena_perks_test.cpp -- the game code of QuakeC's vr_arena_perks_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_arena_perks_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int ar_slot = 4240;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_APK_CvarName = 21545;
constexpr int VR_APK_Save = 21546;
constexpr int VR_APK_Restore = 21547;
constexpr int VR_APK_SetDefaults = 21548;
constexpr int VR_APK_Check = 21549;
constexpr int VR_APK_End = 21550;
constexpr int VR_APK2_CardBits = 21551;
constexpr int VR_APK_BadCard = 21552;
constexpr int VR_APK2_OfferChecks = 21553;
constexpr int VR_APK2_PickChecks = 21554;
constexpr int VR_APK2_Begin = 21555;
constexpr int VR_APK2_Frame = 21556;
constexpr int VR_APK1_Pool = 21557;
constexpr int VR_APK1_State = 21558;
constexpr int VR_APK1_Run = 21559;
constexpr int VR_APK3_Save = 21560;
constexpr int VR_APK3_Restore = 21561;
constexpr int VR_APK_Near = 21562;
constexpr int VR_APK3_Kill = 21563;
constexpr int VR_APK3_Off = 21564;
constexpr int VR_APK3_Quad = 21565;
constexpr int VR_APK3_QuadLate = 21566;
constexpr int VR_APK3_Feed = 21567;
constexpr int VR_APK3_Snap = 21568;
constexpr int VR_APK3_Iron = 21569;
constexpr int VR_APK3_Wind = 21570;
constexpr int VR_APK3_Quart = 21571;
constexpr int VR_APK3_Spoils = 21572;
constexpr int VR_APK_CountEnts = 21573;
constexpr int VR_APK3_NoField = 21574;
constexpr int VR_APK3_Begin = 21575;
constexpr int VR_APK3_Frame = 21576;
constexpr int VR_APK4_KillOne = 21577;
constexpr int VR_APK4_Begin = 21578;
constexpr int VR_APK4_OfferChecks = 21579;
constexpr int VR_APK4_Frame = 21580;
constexpr int VR_APK5_Begin = 21581;
constexpr int VR_APK5_Still = 21582;
constexpr int VR_APK5_Frame = 21583;
constexpr int VR_ARENA_PERKS_Test_Frame = 21584;
constexpr int VR_ARK_HoldThink = 20714;
} // namespace fnum
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_arena_perks_test.qc:36
Str VR_APK_CvarName (float i)
{
	QCPP_FN (VR_APK_CvarName);
	if (i == 0.0f)
	{
		return QS ("vr_arena_perks");
	}
	if (i == 1.0f)
	{
		return QS ("vr_arena_perk_count");
	}
	if (i == 2.0f)
	{
		return QS ("vr_arena_max_alive");
	}
	if (i == 3.0f)
	{
		return QS ("vr_arena_wave_rest");
	}
	if (i == 4.0f)
	{
		return QS ("vr_arena_skill_impact");
	}
	if (i == 5.0f)
	{
		return QS ("vr_arena_countdown");
	}
	return QS ("");
}

// vr_arena_perks_test.qc:48
void VR_APK_Save ()
{
	QCPP_FN (VR_APK_Save);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_APK_NCVARS))
	{
		game::ref (G->ark_t_keep, i) = bi::cvar (Str (QI (qc::VR_APK_CvarName (i).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_perks_test.qc:54
void VR_APK_Restore ()
{
	QCPP_FN (VR_APK_Restore);
	float i = 0.0f;
	while (frame.turn () && (i < qk::VR_APK_NCVARS))
	{
		int t90 = qc::VR_APK_CvarName (i).id ();
		float t0 = QF (t90);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos (game::at (G->ark_t_keep, i)).bits ())));
		i = i + 1.0f;
	}
}

// vr_arena_perks_test.qc:61
void VR_APK_SetDefaults ()
{
	QCPP_FN (VR_APK_SetDefaults);
	bi::cvar_set (QS ("vr_arena_perks"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("3"));
	// (the arena these tests drive is its knobs themselves: no difficulty in the way)
	bi::cvar_set (QS ("vr_arena_skill_impact"), QS ("0"));
}

// vr_arena_perks_test.qc:67
void VR_APK_Check (float ok, Str what)
{
	const FnFrame frame (fnum::VR_APK_Check);
	// void(float ok, string what) VR_APK_Check = { VR_Test_Check(ok, what); }; // (`arena_perks: FAIL <what>`)
	qc::VR_Test_Check (ok, what);
}

// vr_arena_perks_test.qc:70
void VR_APK_End ()
{
	QCPP_FN (VR_APK_End);
	// (arena_full, arena_cards: their verdict lines' own prefix)
	G->vr_test_tag = G->ark_t_prefix;
	qc::VR_Test_Verdict ();
	// (test 3 borrows a live player's health, armour, guns and quad)
	qc::VR_APK3_Restore ();
	qc::VR_APK_Restore ();
	// (the run's perks are the test's, not the player's)
	if (G->ar_mgr)
	{
		G->ar_mgr.set (&qfields::ark_taken, G->ark_t_taken0);
	}
	// (a test's cards never left holding the arena)
	if (G->ar_mgr)
	{
		qc::VR_ARK_CloseOffer ();
	}
	if (G->ark_t_case == 5.0f)
	{
		bi::localcmd (QS ("vr_mock_button main trigger 0\nvr_arena_cards_mock_laser off\n"));
	}
	bi::cvar_set (QS ("vr_arena_perks_test"), QS ("0"));
	G->ark_t_case = 0.0f;
}

// vr_arena_perks_test.qc:88
float VR_APK2_CardBits ()
{
	const FnFrame frame (fnum::VR_APK2_CardBits);
	float bits = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		bool t0 = i < qc::VR_ARK_CardCount ();
		if (!t0)
			break;
		bits = (float)((int)bits | (int)qc::VR_ARK_CardBit (i));
		i = i + 1.0f;
	}
	return bits;
}

// vr_arena_perks_test.qc:97
float VR_APK_BadCard ()
{
	QCPP_FN (VR_APK_BadCard);
	float bad = 0.0f;
	float bits = 0.0f;
	float i = 0.0f;
	while (frame.turn ())
	{
		float t0 = i < qc::VR_ARK_CardCount ();
		if (!QI (t0))
			break;
		float bit = qc::VR_ARK_CardBit (i);
		if (!QI (qc::VR_ARK_CanOffer (bit)))
		{
			bad = bad + 1.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_Model (bit), QS ("")))
		{
			bad = bad + 1.0f;
		}
		if ((float)((int)bits & (int)bit) != 0.0f)
		{
			bad = bad + 1.0f;
		}
		bits = (float)((int)bits | (int)bit);
		i = i + 1.0f;
	}
	return bad;
}

// vr_arena_perks_test.qc:113
void VR_APK2_OfferChecks ()
{
	QCPP_FN (VR_APK2_OfferChecks);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f), QS ("a boss wave's clear offers three cards"));
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > 0.0f), QS ("and the offer is open for the panel to show"));
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f),
	                  QS ("the three are apart: another perk each, a picture each, none already taken"));
	qc::VR_APK_Check (float ((qc::VR_APK2_CardBits () != 0.0f) && (qc::VR_ARK_CountTaken () == 0.0f)),
	                  QS ("an offer standing takes nothing by itself"));
	float t0 = qc::VR_ARK_OfferTurn (5.0f);
	qc::VR_APK_Check (float (t0 != qc::VR_ARK_OfferTurn (10.0f)), QS ("a later boss turns to another three"));
	qc::VR_APK_Check (float ((qc::VR_ARK_CardBit (-1.0f) == 0.0f) && (qc::VR_ARK_CardBit (3.0f) == 0.0f)),
	                  QS ("there is no card past the offer's"));
	float serial = qc::VR_ARK_CardSerial ();
	qc::VR_ARK_Take (qk::ARK_QUAD);
	qc::VR_ARK_Offer (10.0f);
	float later = qc::VR_APK2_CardBits ();
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 3.0f),
	                  QS ("a new offer replaces the cards open, it does not add to them"));
	qc::VR_APK_Check (float (qc::VR_ARK_CardSerial () > serial),
	                  QS ("and it is a new offer for the panel (placed in front again)"));
	qc::VR_APK_Check (float ((float)((int)later & (int)qk::ARK_QUAD) == 0.0f),
	                  QS ("a perk this run took is not offered again"));
	qc::VR_APK_Check (float (later != 0.0f), QS ("and it still offers three"));
	bi::cvar_set (QS ("vr_arena_perks"), QS ("0"));
	qc::VR_ARK_Offer (15.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), QS ("vr_arena_perks 0: a boss wave's clear offers nothing"));
	bi::cvar_set (QS ("vr_arena_perks"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("2"));
	qc::VR_ARK_Offer (20.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 2.0f), QS ("vr_arena_perk_count says how many cards are offered"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("3"));
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	qc::VR_ARK_Offer (25.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), QS ("a run that took every perk is offered nothing"));
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:151
void VR_APK2_PickChecks ()
{
	QCPP_FN (VR_APK2_PickChecks);
	qc::VR_ARK_Offer (5.0f);
	float n = qc::VR_ARK_CardCount ();
	float chosen = qc::VR_ARK_CardBit (1.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (n)), QS ("a pick past the last card takes nothing"));
	qc::VR_APK_Check (float ((qc::VR_ARK_CountTaken () == 0.0f) && (qc::VR_ARK_CardCount () == n)),
	                  QS ("and leaves the offer open"));
	qc::VR_APK_Check (qc::VR_ARK_CardPick (1.0f), QS ("picking a card takes"));
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), QS ("picking a card takes its perk"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), QS ("and exactly one perk: the choice is one of three"));
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), QS ("the perks not chosen stay untaken"));
	qc::VR_APK_Check (float ((qc::VR_ARK_CardCount () == 0.0f) && (qc::VR_ARK_CardSerial () == 0.0f)),
	                  QS ("the cards go with it"));
	qc::VR_APK_Check (float (!qc::VR_ARK_CardPick (0.0f)), QS ("and a second pick of the same offer takes nothing"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), QS ("one perk still"));
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:170
void VR_APK2_Begin ()
{
	QCPP_FN (VR_APK2_Begin);
	G->ark_t_step = 1.0f;
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, QS ("the arena's director is not in this map (vr_arena 1 before the map, or vrarena)"));
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// (the fifth boss cleared)
	qc::VR_ARK_Offer (5.0f);
}

// vr_arena_perks_test.qc:185
void VR_APK2_Frame ()
{
	QCPP_FN (VR_APK2_Frame);
	// (a frame, as a real clear's offer has)
	if (G->ark_t_step == 1.0f)
	{
		G->ark_t_step = 2.0f;
		return;
	}
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK2_OfferChecks ();
		G->ark_t_step = 3.0f;
		return;
	}
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK2_PickChecks ();
		qc::VR_APK_End ();
		return;
	}
}

// vr_arena_perks_test.qc:196
void VR_APK1_Pool ()
{
	QCPP_FN (VR_APK1_Pool);
	float t1 = F (87732); // (read before written on a path: the VM's slot)
	float bit, t0;
	float seen = 0.0f;
	float distinct = 1.0f;
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (bit == 0.0f)
		{
			distinct = 0.0f;
		}
		if ((float)((int)seen & (int)bit) != 0.0f)
		{
			distinct = 0.0f;
		}
		seen = (float)((int)seen | (int)bit);
		i = i + 1.0f;
	}
	qc::VR_APK_Check (distinct, QS ("the pool holds seven distinct perks"));
	qc::VR_APK_Check (float (qc::VR_ARK_PoolBit (qk::ARK_POOL_N) == 0.0f), QS ("the pool has nothing past its last rung"));
	float named = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (QCPP_SEQ (qc::VR_ARK_Name (bit), QS ("")))
		{
			named = 0.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_What (bit), QS ("")))
		{
			named = 0.0f;
		}
		if (QCPP_SEQ (qc::VR_ARK_Model (bit), QS ("")))
		{
			named = 0.0f;
		}
		float j = i + 1.0f;
		while (frame.turn () && (j < qk::ARK_POOL_N))
		{
			t0 = qc::VR_ARK_Model (bit).bits ();
			if (QCPP_SEQ (QI (t0), qc::VR_ARK_Model (qc::VR_ARK_PoolBit (j))))
			{
				named = 0.0f;
			}
			j = j + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_APK_Check (named, QS ("every perk is named, described, and wears a model no other perk wears"));
	float coloured = 1.0f;
	i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		bit = qc::VR_ARK_PoolBit (i);
		if (QI (qveq (qc::VR_ARK_Colour (bit), glm::vec3 (0.0f, 0.0f, 0.0f))))
		{
			coloured = 0.0f;
		}
		t0 = bi::strlen (Str (QI (qc::VR_ARK_Name (bit).bits ()))) > 14.0f;
		if (!QI (t0))
		{
			t1 = bi::strlen (Str (QI (qc::VR_ARK_What (bit).bits ()))) > 64.0f;
		}
		if (t0 || t1)
		{
			coloured = 0.0f;
		}
		float k = i + 1.0f;
		while (frame.turn () && (k < qk::ARK_POOL_N))
		{
			glm::vec3 v0 = qc::VR_ARK_Colour (bit);
			if (QI (qveq (v0, qc::VR_ARK_Colour (qc::VR_ARK_PoolBit (k)))))
			{
				coloured = 0.0f;
			}
			k = k + 1.0f;
		}
		i = i + 1.0f;
	}
	qc::VR_APK_Check (coloured, QS ("every perk's card has a colour no other card has, and text that fits a card"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("9"));
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == qk::ARK_POOL_N),
	                  QS ("the offer count is clamped to the pool's size"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("0"));
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 1.0f), QS ("at least one perk is offered"));
	bi::cvar_set (QS ("vr_arena_perk_count"), QS ("3"));
	qc::VR_APK_Check (float (qc::VR_ARK_Opt_Count () == 3.0f), QS ("three perks are offered by default"));
	bi::cvar_set (QS ("vr_arena_perks"), QS ("0"));
	qc::VR_APK_Check (float (!qc::VR_ARK_Opt_On ()), QS ("vr_arena_perks 0 turns the offer off"));
	bi::cvar_set (QS ("vr_arena_perks"), QS ("1"));
	qc::VR_APK_Check (qc::VR_ARK_Opt_On (), QS ("vr_arena_perks 1 (the default) leaves the offer on"));
}

// vr_arena_perks_test.qc:258
void VR_APK1_State ()
{
	QCPP_FN (VR_APK1_State);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_Has (qk::ARK_QUAD)), QS ("a fresh run has taken no perk"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), QS ("a fresh run counts no perk taken"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == qk::ARK_POOL_N),
	                  QS ("a fresh run may offer every perk in the pool"));
	qc::VR_APK_Check (qc::VR_ARK_Take (qk::ARK_QUAD), QS ("a perk can be taken"));
	qc::VR_APK_Check (qc::VR_ARK_Has (qk::ARK_QUAD), QS ("the director keeps the perk the player took"));
	qc::VR_APK_Check (float (!qc::VR_ARK_Take (qk::ARK_QUAD)), QS ("the same perk is not taken twice"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 1.0f), QS ("and the run holds exactly one"));
	qc::VR_APK_Check (float (!qc::VR_ARK_CanOffer (qk::ARK_QUAD)), QS ("a perk already taken is not offered again"));
	qc::VR_APK_Check (qc::VR_ARK_CanOffer (qk::ARK_FEED), QS ("a perk not taken still may be offered"));
	float i = 0.0f;
	while (frame.turn () && (i < qk::ARK_POOL_N))
	{
		qc::VR_ARK_Take (qc::VR_ARK_PoolBit (i));
		i = i + 1.0f;
	}
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 0.0f), QS ("a run that took every perk has nothing left to offer"));
}

// vr_arena_perks_test.qc:278
void VR_APK1_Run ()
{
	QCPP_FN (VR_APK1_Run);
	if (!G->ar_mgr)
	{
		F (OFS_PARM0) = 0.0f;
		I (OFS_PARM1) = QS ("the arena's director is not in this map (vr_arena 1 before the map, or vrarena)").id ();
		QCPP_CALL (765421, 2, game::entry<qc::VR_APK_Check>);
		return;
	}
	qc::VR_APK1_Pool ();
	qc::VR_APK1_State ();
}

// vr_arena_perks_test.qc:294
void VR_APK3_Save ()
{
	QCPP_FN (VR_APK3_Save);
	G->ark_t_p = qc::VR_PlayerAlive ();
	if (!G->ark_t_p)
	{
		return;
	}
	G->ark_t_saved = 1.0f;
	G->ark_t_health0 = E (G->ark_t_p)->health;
	G->ark_t_max0 = E (G->ark_t_p)->max_health;
	G->ark_t_armor0 = E (G->ark_t_p)->armorvalue;
	G->ark_t_items0 = E (G->ark_t_p)->items;
	G->ark_t_shells0 = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS);
	G->ark_t_quad0 = E (G->ark_t_p)->super_damage_finished;
}

// vr_arena_perks_test.qc:307
void VR_APK3_Restore ()
{
	QCPP_FN (VR_APK3_Restore);
	if ((!G->ark_t_saved) || QCPP_ENOT (G->ark_t_p))
	{
		return;
	}
	G->ark_t_p.set (&qfields::armorvalue, G->ark_t_armor0);
	G->ark_t_p.set (&qfields::items, G->ark_t_items0);
	G->ark_t_p.set (&qfields::max_health, G->ark_t_max0);
	G->ark_t_p.set (&qfields::health, G->ark_t_health0);
	if (E (G->ark_t_p)->max_health > 0.0f && E (G->ark_t_p)->health > E (G->ark_t_p)->max_health)
	{
		G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health);
	}
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, G->ark_t_shells0);
	G->ark_t_p.set (&qfields::super_damage_finished, G->ark_t_quad0);
	G->ark_t_saved = 0.0f;
}

// vr_arena_perks_test.qc:321
float VR_APK_Near (float xA, float xB)
{
	QCPP_FN (VR_APK_Near);
	return (xA > (xB - 0.00999999978f)) && (xA < (xB + 0.00999999978f));
}

// vr_arena_perks_test.qc:327
void VR_APK3_Kill (Ent e, Ent by, float xKind)
{
	const FnFrame frame (fnum::VR_APK3_Kill);
	qc::VR_Hit_Begin (xKind, -1.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VR_ARK_Kill (e, by);
	qc::VR_Hit_End ();
}

// vr_arena_perks_test.qc:334
void VR_APK3_Off ()
{
	QCPP_FN (VR_APK3_Off);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 0.0f),
	                  QS ("with no perk taken picked up armour is worth what it always was"));
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), QS ("with no perk taken a beheading heals nobody"));
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f), QS ("with no perk taken a hand kill heals nobody"));
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f),
	                  QS ("with no perk taken a hand kill gives no quad"));
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), QS ("with no perk taken the arena's gun cap is as set"));
	int t0 = QI (E (G->ark_t_p)->max_health);
	qc::VR_APK_Check (float (QF (t0) == qc::VR_MaxHealth (G->ark_t_p)),
	                  QS ("with no perk taken health tops at what it always did"));
}

// vr_arena_perks_test.qc:355
void VR_APK3_Quad ()
{
	QCPP_FN (VR_APK3_Quad);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_QUAD);
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished > G->time),
	                  QS ("Quad Strike: a foe killed with the hands brings the quad"));
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, qk::ARK_QUAD_SECS),
	                  QS ("and it lasts 2 seconds, no longer"));
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_time == 1.0f), QS ("and it is the shipped quad the arena borrows"));
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f),
	                  QS ("Quad Strike: a kill that was not a swing of a hand gives nothing"));
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	qc::VR_APK3_Kill (G->world, G->world, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished == 0.0f),
	                  QS ("Quad Strike: a foe another foe killed is nobody's perk"));
	// (a picked-up Quad Damage with 25 s left)
	G->ark_t_p.set (&qfields::super_damage_finished, G->time + 25.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_MELEE);
	qc::VR_APK_Check (qc::VR_APK_Near (E (G->ark_t_p)->super_damage_finished - G->time, 25.0f),
	                  QS ("Quad Strike never cuts a longer quad short"));
	G->ark_t_p.set (&qfields::super_damage_finished, 0.0f);
	// (measured again once its 2 seconds are past)
	G->ark_t_quad_at = (G->time + qk::ARK_QUAD_SECS) + 0.5f;
}

// vr_arena_perks_test.qc:381
void VR_APK3_QuadLate ()
{
	QCPP_FN (VR_APK3_QuadLate);
	qc::VR_APK_Check (float (E (G->ark_t_p)->super_damage_finished <= G->time),
	                  QS ("Quad Strike: and it is gone again 2 seconds later"));
}

// vr_arena_perks_test.qc:386
void VR_APK3_Feed ()
{
	QCPP_FN (VR_APK3_Feed);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_FEED);
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), QS ("Feeder: a kill restores 5 health"));
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), QS ("Feeder: and no more than once a second"));
	G->ar_mgr.set (&qfields::ark_feed_at, G->time + 1.0f);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 55.0f), QS ("Feeder: the next kill waits for its second"));
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 60.0f),
	                  QS ("Feeder: once its second is past a kill restores 5 again"));
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 2.0f);
	// (the last kill is the cap check, not the gap: let it feed)
	G->ar_mgr.set (&qfields::ark_feed_at, G->time);
	qc::VR_APK3_Kill (G->world, G->ark_t_p, qk::QVR_HITKIND_SHOT);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  QS ("Feeder: never past what health tops at"));
}

// vr_arena_perks_test.qc:412
void VR_APK3_Snap ()
{
	QCPP_FN (VR_APK3_Snap);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SNAP);
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 70.0f), QS ("Neck Snapper: a foe beheaded restores 20 health"));
	G->ark_t_p.set (&qfields::health, E (G->ark_t_p)->max_health - 5.0f);
	qc::VR_ARK_Decap (G->world, G->ark_t_p, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == E (G->ark_t_p)->max_health),
	                  QS ("Neck Snapper: never past what health tops at"));
	G->ark_t_p.set (&qfields::health, 50.0f);
	qc::VR_ARK_Decap (G->world, G->world, 1.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->health == 50.0f),
	                  QS ("Neck Snapper: a foe beheaded by someone who is not a player heals nobody"));
}

// vr_arena_perks_test.qc:429
void VR_APK3_Iron ()
{
	QCPP_FN (VR_APK3_Iron);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_IRON);
	G->ark_t_p.set (&qfields::armorvalue, 0.0f);
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 100.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 125.0f), QS ("Iron Skin: green armour is worth 125, not 100"));
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 150.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 175.0f), QS ("Iron Skin: yellow armour is worth 175, not 150"));
	qc::VR_ARK_ArmorBonus (G->ark_t_p, 200.0f);
	qc::VR_APK_Check (float (E (G->ark_t_p)->armorvalue == 225.0f), QS ("Iron Skin: red armour is worth 225, not 200"));
	qc::VR_APK_Check (float ((E (G->ark_t_p)->armorvalue - 200.0f) == qk::ARK_IRON_ARM),
	                  QS ("Iron Skin: never more than 25 past what the armour is worth"));
}

// vr_arena_perks_test.qc:445
void VR_APK3_Wind ()
{
	QCPP_FN (VR_APK3_Wind);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_WIND);
	float t90 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, t90);
	qc::VR_ARK_SecondWind ();
	int t0 = QI (E (G->ark_t_p)->max_health);
	float t91 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t91 + qk::ARK_WIND_HP)), QS ("Second Wind: health reaches 15 past its normal top"));
	qc::VR_ARK_SecondWind ();
	t0 = QI (E (G->ark_t_p)->max_health);
	float t92 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t92 + qk::ARK_WIND_HP)), QS ("Second Wind: and does not creep up when said again"));
	// (as if a fresh level: back to the ordinary top, and full)
	float t93 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::max_health, t93);
	float t94 = qc::VR_MaxHealth (G->ark_t_p);
	G->ark_t_p.set (&qfields::health, t94);
	qc::VR_ARK_SecondWind ();
	t0 = QI (E (G->ark_t_p)->health);
	float t95 = qc::VR_MaxHealth (G->ark_t_p);
	qc::VR_APK_Check (float (QF (t0) == (t95 + qk::ARK_WIND_HP)), QS ("Second Wind: full at the old top comes up with it"));
}

// vr_arena_perks_test.qc:462
void VR_APK3_Quart ()
{
	QCPP_FN (VR_APK3_Quart);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_QUART);
	G->ark_t_p.set (&qfields::items, qk::IT_SHOTGUN);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == qk::ARK_QUART_AMMO),
	                  QS ("Quartermaster: 15 rounds for a wave cleared"));
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS) == 25.0f),
	                  QS ("Quartermaster: and the rounds are in the player"));
	float t91 = qc::VR_MaxAmmo (G->ark_t_p, qk::AID_SHELLS);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, t91);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f),
	                  QS ("Quartermaster: nothing for a player already carrying all he may"));
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	G->ark_t_p.set (&qfields::items, 0.0f);
	qc::VR_APK_Check (float (qc::VR_ARK_Quartermaster (G->ark_t_p) == 0.0f),
	                  QS ("Quartermaster: nothing for ammunition no gun of his uses"));
	G->ark_t_p.set (&qfields::items, qk::IT_SHOTGUN);
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS, 10.0f);
	// (an ordinary wave: no boss, so no cards either)
	qc::VR_ARK_WaveDone (3.0f);
	qc::VR_APK_Check (float (qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->ark_t_p, qk::AID_SHELLS) == 25.0f),
	                  QS ("Quartermaster: a wave's clear is what hands it out"));
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), QS ("and an ordinary wave clear still offers nothing"));
}

// vr_arena_perks_test.qc:485
void VR_APK3_Spoils ()
{
	QCPP_FN (VR_APK3_Spoils);
	G->ar_mgr.set (&qfields::ark_taken, qk::ARK_SPOIL);
	float gun0 = qbi::cvar_hget (G->cvarh_vr_arena_gun_max);
	bi::cvar_set (QS ("vr_arena_gun_max"), QS ("24"));
	qc::VR_APK_Check (qc::VR_ARK_Kept (), QS ("Spoils: taken"));
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 48.0f),
	                  QS ("Spoils: taken, twice vr_arena_gun_max of the foes' guns lie about"));
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_APK_Check (float (!qc::VR_ARK_Kept ()), QS ("Spoils: not taken"));
	qc::VR_APK_Check (float (qc::VR_ARENA_GunMost () == 24.0f), QS ("Spoils: not taken, vr_arena_gun_max of them"));
	bi::cvar_set (QS ("vr_arena_gun_max"), Str (QI (bi::ftos (gun0).bits ())));
	qc::VR_APK_Check (qc::VR_ARK_Running (), QS ("Spoils: and the perks only ever work inside a running arena run"));
}

// vr_arena_perks_test.qc:501
float VR_APK_CountEnts ()
{
	QCPP_FN (VR_APK_CountEnts);
	float n = 0.0f;
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::nextent (Ent (e)).ofs ();
	}
	return n;
}

// vr_arena_perks_test.qc:509
void VR_APK3_NoField ()
{
	QCPP_FN (VR_APK3_NoField);
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	qc::VR_ARK_CloseOffer ();
	float ents0 = qc::VR_APK_CountEnts ();
	float walk0 = G->ar_item_next;
	// (wave 5 is a boss wave: this is what a real boss clear does)
	qc::VR_ARK_Offer (5.0f);
	int t0 = QI (qc::VR_ARK_CardCount ());
	qc::VR_APK_Check (float (QF (t0) == qc::VR_ARK_Opt_Count ()), QS ("a boss wave's clear offers all the cards it says"));
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f),
	                  QS ("every card shows a real item's model and offers its own perk"));
	qc::VR_APK_Check (float (qc::VR_APK_CountEnts () == ents0),
	                  QS ("the offer puts nothing in the field: its cards are the panel's"));
	qc::VR_APK_Check (float (G->ar_item_next == walk0), QS ("and the wave's drops keep the item points they had"));
	qc::VR_ARK_CloseOffer ();
}

// vr_arena_perks_test.qc:525
void VR_APK3_Begin ()
{
	QCPP_FN (VR_APK3_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, QS ("the arena's director is not in this map (vr_arena 1 before the map, or vrarena)"));
		qc::VR_APK_End ();
		return;
	}
	qc::VR_APK3_Save ();
	if (!G->ark_t_p)
	{
		qc::VR_APK_Check (0.0f, QS ("no player to work on"));
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	G->ar_mgr.set (&qfields::ark_feed_at, 0.0f);
	qc::VR_APK3_Off ();
	qc::VR_APK3_Quad ();
	G->ark_t_step = 1.0f;
}

// vr_arena_perks_test.qc:549
void VR_APK3_Frame ()
{
	QCPP_FN (VR_APK3_Frame);
	if (G->ark_t_step == 1.0f)
	{
		if (G->time < G->ark_t_quad_at)
		{
			return;
		}
		qc::VR_APK3_QuadLate ();
		G->ark_t_step = 2.0f;
		return;
	}
	if (G->ark_t_step == 2.0f)
	{
		qc::VR_APK3_Feed ();
		G->ark_t_step = 3.0f;
		return;
	}
	if (G->ark_t_step == 3.0f)
	{
		qc::VR_APK3_Snap ();
		G->ark_t_step = 4.0f;
		return;
	}
	if (G->ark_t_step == 4.0f)
	{
		qc::VR_APK3_Iron ();
		G->ark_t_step = 5.0f;
		return;
	}
	if (G->ark_t_step == 5.0f)
	{
		qc::VR_APK3_Wind ();
		G->ark_t_step = 6.0f;
		return;
	}
	if (G->ark_t_step == 6.0f)
	{
		qc::VR_APK3_Quart ();
		G->ark_t_step = 7.0f;
		return;
	}
	if (G->ark_t_step == 7.0f)
	{
		qc::VR_APK3_NoField ();
		G->ark_t_step = 8.0f;
		return;
	}
	qc::VR_APK3_Spoils ();
	qc::VR_APK3_Restore ();
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:576
float VR_APK4_KillOne ()
{
	QCPP_FN (VR_APK4_KillOne);
	int p = qc::VR_PlayerAlive ().ofs ();
	if (p == G->world.ofs ())
	{
		return 0.0f;
	}
	int e = bi::findflags (G->world, fld::ar_slot, G->ar_wave).ofs ();
	while (frame.turn () && e)
	{
		int next = bi::findflags (Ent (e), fld::ar_slot, G->ar_wave).ofs ();
		if ((E (e)->health > 0.0f) && E (e)->takedamage)
		{
			qc::T_Damage (Ent (e), Ent (p), Ent (p), E (e)->health + 100.0f);
			return 1.0f;
		}
		e = next;
	}
	return 0.0f;
}

// vr_arena_perks_test.qc:591
void VR_APK4_Begin ()
{
	QCPP_FN (VR_APK4_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, QS ("the arena's director is not in this map (vr_arena 1 before the map, or vrarena)"));
		qc::VR_APK_End ();
		return;
	}
	qc::VR_APK3_Save ();
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	// (small waves: the drive to the first boss wave has to fit in a test)
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("2"));
	// (the ladder's own counts: 1.8 since 2026-11-12, its waves too long for 90 s)
	bi::cvar_set (QS ("vr_arena_wave_size"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_wave_rest"), QS ("1"));
	// (no countdown: the perk tests time their own waves)
	bi::cvar_set (QS ("vr_arena_countdown"), QS ("0"));
	G->ark_t_until = G->time + 90.0f;
	G->ark_t_step = 1.0f;
	bi::dprint (QS ("arena_full: driving this map's arena to its first boss wave\n"));
}

// vr_arena_perks_test.qc:611
void VR_APK4_OfferChecks ()
{
	QCPP_FN (VR_APK4_OfferChecks);
	float boss = qbi::cvar_hget (G->cvarh_vr_arena_boss_every);
	qc::VR_APK_Check (float (G->ar_wave >= boss), QS ("the run reached its first boss wave"));
	qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (E (G->ar_mgr)->ark_offer_wave),
	                  QS ("the offer came from a boss wave's clear"));
	qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), QS ("the offer itself takes no perk"));
	float t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), QS ("the boss wave's clear offered every card it says"));
	qc::VR_APK_Check (float (qc::VR_APK_BadCard () == 0.0f),
	                  QS ("every card shows a shipped item's model and offers its own perk"));
	qc::VR_APK_Check (float ((E (G->ar_mgr)->think == game::Fn (fnum::VR_ARK_HoldThink)) && qc::VR_ARENA_Between ()),
	                  QS ("the arena waits between the waves while the cards are up"));
	qc::VR_APK_Check (float (qc::VR_ARENA_CountAlive () == 0.0f), QS ("with nothing of the wave left in the field"));
	float chosen = qc::VR_ARK_CardBit (0.0f);
	qc::VR_APK_Check (qc::VR_ARK_CardPick (0.0f), QS ("picking a card is the choice"));
	qc::VR_APK_Check (qc::VR_ARK_Has (chosen), QS ("the perk taken stands on the director"));
	qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == chosen), QS ("and it is exactly the one the player picked"));
	// VR_APK_Check(VR_ARK_CountLeft() == ARK_POOL_N - 1, "the rest of the pool is still there to offer");
	qc::VR_APK_Check (float (qc::VR_ARK_CountLeft () == 7.0f), QS ("the rest of the pool is still there to offer"));
	qc::VR_APK_Check (float (qc::VR_ARK_CardCount () == 0.0f), QS ("and the cards are gone"));
	qc::VR_APK_Check (float ((E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink)) && qc::VR_ARENA_Between ()),
	                  QS ("the arena goes on with its rest"));
	// (the next boss wave's offer, asked for here rather than waited for)
	qc::VR_ARK_Offer (2.0f * boss);
	t0 = qc::VR_ARK_CardCount ();
	qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), QS ("a later boss wave offers again"));
	qc::VR_APK_Check (float (((float)((int)qc::VR_APK2_CardBits () & (int)chosen)) == 0.0f),
	                  QS ("and never a perk this run already took"));
	qc::VR_ARK_CloseOffer ();
	qc::VR_APK3_Restore ();
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:640
void VR_APK4_Frame ()
{
	QCPP_FN (VR_APK4_Frame);
	if (G->ark_t_step == 1.0f)
	{
		qc::VR_APK4_KillOne ();
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			G->ark_t_step = 2.0f;
		}
		return;
	}
	qc::VR_APK4_OfferChecks ();
}

// vr_arena_perks_test.qc:672
void VR_APK5_Begin ()
{
	QCPP_FN (VR_APK5_Begin);
	if (!G->ar_mgr)
	{
		qc::VR_APK_Check (0.0f, QS ("the arena's director is not in this map (vrarena)"));
		qc::VR_APK_End ();
		return;
	}
	int t90 = qc::VR_PlayerAlive ().ofs ();
	if (t90 == G->world.ofs ())
	{
		qc::VR_APK_Check (0.0f, QS ("no player is up to choose (god, and the map's own player)"));
		qc::VR_APK_End ();
		return;
	}
	qc::VR_ARK_CloseOffer ();
	G->ar_mgr.set (&qfields::ark_taken, 0.0f);
	bi::cvar_set (QS ("vr_arena_max_alive"), QS ("2"));
	bi::cvar_set (QS ("vr_arena_wave_rest"), QS ("1"));
	bi::cvar_set (QS ("vr_arena_countdown"), QS ("1"));
	// (the first boss wave next: its clear makes the offer)
	qc::VR_ARENA_FastForward (qbi::cvar_hget (G->cvarh_vr_arena_boss_every));
	G->ark_t5_bad = 0.0f;
	G->ark_t_until = G->time + 120.0f;
	G->ark_t_step = 1.0f;
	bi::dprint (QS ("arena_cards: jumping to the first boss wave\n"));
}

// vr_arena_perks_test.qc:699
float VR_APK5_Still ()
{
	QCPP_FN (VR_APK5_Still);
	if (G->ar_wave != G->ark_t5_wave)
	{
		return 0.0f;
	}
	if ((G->ar_count_at > 0.0f) || (G->ar_count_said != G->ark_t5_said))
	{
		return 0.0f;
	}
	if (qc::VR_ARENA_CountAlive () > 0.0f)
	{
		return 0.0f;
	}
	if (E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink))
	{
		return 0.0f;
	}
	return E (G->ar_mgr)->ark_resume_left == G->ark_t5_left;
}

// vr_arena_perks_test.qc:708
void VR_APK5_Frame ()
{
	QCPP_FN (VR_APK5_Frame);
	float t0;
	// the boss wave's foes brought down until its clear's cards are up
	if (G->ark_t_step == 1.0f)
	{
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			G->ark_t_step = 2.0f;
			return;
		}
		qc::VR_APK4_KillOne ();
		return;
	}
	// the panel showing them
	if (G->ark_t_step == 2.0f)
	{
		if (G->ark_seen_at <= 0.0f)
		{
			return;
		}
		G->ark_t5_wave = G->ar_wave;
		G->ark_t5_left = E (G->ar_mgr)->ark_resume_left;
		G->ark_t5_said = G->ar_count_said;
		G->ark_t5_t0 = G->time;
		qc::VR_APK_Check (qc::VR_ARENA_IsBossWave (G->ar_wave), QS ("the cards came up after a boss wave's clear"));
		t0 = qc::VR_ARK_CardCount ();
		qc::VR_APK_Check (float (t0 == qc::VR_ARK_Opt_Count ()), QS ("with every card it offers"));
		qc::VR_APK_Check (float (G->ark_t5_left > 0.0f), QS ("and the rest after the clear still to run"));
		float t90 = qc::VR_ARK_CardCount ();
		bi::dprint (
		    bi::sprintf (QS ("arena_cards: %g cards shown after wave %g, %g s of rest held\n"), t90, G->ar_wave, G->ark_t5_left));
		G->ark_t_step = 3.0f;
		return;
	}
	// ARK_T5_WAIT s untouched: nothing may move
	if (G->ark_t_step == 3.0f)
	{
		if (!QI (qc::VR_APK5_Still ()))
		{
			G->ark_t5_bad = G->ark_t5_bad + 1.0f;
		}
		if (G->time < (G->ark_t5_t0 + qk::ARK_T5_WAIT))
		{
			return;
		}
		t0 = G->ark_t5_bad == 0.0f;
		bi::sprintf (QS ("the arena stood still while the cards were up (%g frames moved)"), G->ark_t5_bad);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_resume_left == G->ark_t5_left),
		                  QS ("the rest's time did not run down meanwhile"));
		qc::VR_APK_Check (float (qc::VR_ARK_CountTaken () == 0.0f), QS ("and nothing was taken by itself"));
		// ark_t5_bit = VR_ARK_CardBit(ARK_T5_CARD - 1);
		G->ark_t5_bit = qc::VR_ARK_CardBit (1.0f);
		bi::localcmd (bi::sprintf (QS ("vr_arena_cards_mock_laser %g\n"), qk::ARK_T5_CARD));
		G->ark_t5_frames = 0.0f;
		G->ark_t_step = 4.0f;
		return;
	}
	// the laser's light on the card: the screenshot
	if (G->ark_t_step == 4.0f)
	{
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		if (G->ark_t5_frames < qk::ARK_T5_SETTLE)
		{
			return;
		}
		bi::localcmd (QS ("screenshot\n"));
		G->ark_t5_frames = 0.0f;
		G->ark_t_step = 5.0f;
		return;
	}
	// the trigger pulled on it
	if (G->ark_t_step == 5.0f)
	{
		G->ark_t5_frames = G->ark_t5_frames + 1.0f;
		if (G->ark_t5_frames < qk::ARK_T5_SETTLE)
		{
			return;
		}
		qc::VR_APK_Check (float (qc::VR_ARK_CardCount () > 0.0f),
		                  QS ("the cards were still up when the trigger was pulled"));
		bi::localcmd (QS ("vr_mock_button main trigger 1\n"));
		G->ark_t_step = 6.0f;
		return;
	}
	// the pick taken
	if (G->ark_t_step == 6.0f)
	{
		if (qc::VR_ARK_CardCount () > 0.0f)
		{
			return;
		}
		G->ark_t5_pick = G->time;
		bi::localcmd (QS ("vr_mock_button main trigger 0\nvr_arena_cards_mock_laser off\n"));
		t0 = qc::VR_ARK_Has (G->ark_t5_bit);
		I (OFS_RETURN) = qc::VR_ARK_Name (G->ark_t5_bit).id ();
		bi::sprintf (QS ("the trigger on card %g took its perk (%s)"), qk::ARK_T5_CARD, F (OFS_RETURN));
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		qc::VR_APK_Check (float (E (G->ar_mgr)->ark_taken == G->ark_t5_bit), QS ("and that perk alone"));
		qc::VR_APK_Check (float (E (G->ar_mgr)->think != game::Fn (fnum::VR_ARK_HoldThink)), QS ("the arena is let go"));
		qc::VR_APK_Check (float (qbi::fabs ((E (G->ar_mgr)->nextthink - G->time) - G->ark_t5_left) < 0.0500000007f),
		                  QS ("with the rest it had left when the cards came up"));
		G->ark_t_step = 7.0f;
		return;
	}
	// the countdown, the rest's remainder after the pick
	if (G->ark_t_step == 7.0f)
	{
		if (G->ar_count_at <= 0.0f)
		{
			return;
		}
		// VR_APK_Check(fabs(ar_count_at - ark_t5_pick - ark_t5_left) < AR_TICK + 0.05,
		t0 = qbi::fabs ((G->ar_count_at - G->ark_t5_pick) - G->ark_t5_left) < 0.550000012f;
		bi::sprintf (QS ("the countdown began %g s after the pick (the rest held: %g s)"),
		             G->ar_count_at - G->ark_t5_pick,
		             G->ark_t5_left);
		qc::VR_APK_Check (t0, Str (QI (F (OFS_RETURN))));
		G->ark_t_step = 8.0f;
		return;
	}
	// the next wave
	if (G->ar_wave <= G->ark_t5_wave)
	{
		return;
	}
	qc::VR_APK_Check (float (G->ar_wave == (G->ark_t5_wave + 1.0f)), QS ("and the next wave came after it"));
	qc::VR_APK_End ();
}

// vr_arena_perks_test.qc:792
void VR_ARENA_PERKS_Test_Frame ()
{
	QCPP_FN (VR_ARENA_PERKS_Test_Frame);
	float c = qbi::cvar_hget (G->cvarh_vr_arena_perks_test);
	if (c == 0.0f)
	{
		if (G->ark_t_case != 0.0f)
		{
			qc::VR_APK_Restore ();
			G->ark_t_case = 0.0f;
			bi::dprint (QS ("arena_perks: test stopped\n"));
		}
		return;
	}
	if (G->ark_t_case == 0.0f)
	{
		G->ark_t_case = c;
		qc::VR_Test_BeginFlags (QS ("arena_perks"), qk::VR_TEST_QUIET);
		G->ark_t_step = 0.0f;
		G->ark_t_until = G->time + 30.0f;
		G->ark_t_prefix = QS ("arena_perks");
		// (the full-map check: its verdict line is `arena_full: ...`)
		if (c == 4.0f)
		{
			G->ark_t_prefix = QS ("arena_full");
		}
		// (the panel's: `arena_cards: ...`)
		if (c == 5.0f)
		{
			G->ark_t_prefix = QS ("arena_cards");
		}
		qc::VR_APK_Save ();
		G->ark_t_taken0 = 0.0f;
		if (G->ar_mgr)
		{
			G->ark_t_taken0 = E (G->ar_mgr)->ark_taken;
		}
		qc::VR_APK_SetDefaults ();
		bi::dprint (bi::sprintf (QS ("arena_perks: test %g begin\n"), c));
		if (c == 1.0f)
		{
			qc::VR_APK1_Run ();
			qc::VR_APK_End ();
			return;
		}
		if (c == 2.0f)
		{
			qc::VR_APK2_Begin ();
			return;
		}
		if (c == 3.0f)
		{
			qc::VR_APK3_Begin ();
			return;
		}
		if (c == 4.0f)
		{
			qc::VR_APK4_Begin ();
			return;
		}
		if (c == 5.0f)
		{
			qc::VR_APK5_Begin ();
			return;
		}
		qc::VR_APK_Check (0.0f, QS ("no such arena perk test"));
		qc::VR_APK_End ();
		return;
	}
	// (a different case asked for while one runs: the running one finishes)
	if (G->ark_t_case != c)
	{
		return;
	}
	if (G->time > G->ark_t_until)
	{
		qc::VR_APK_Check (0.0f, QS ("the test timed out"));
		qc::VR_APK_End ();
		return;
	}
	if (G->ark_t_case == 2.0f)
	{
		qc::VR_APK2_Frame ();
		return;
	}
	if (G->ark_t_case == 3.0f)
	{
		qc::VR_APK3_Frame ();
		return;
	}
	if (G->ark_t_case == 4.0f)
	{
		qc::VR_APK4_Frame ();
		return;
	}
	if (G->ark_t_case == 5.0f)
	{
		qc::VR_APK5_Frame ();
		return;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
