// vr_deathdrop_test.cpp -- the game code of QuakeC's vr_deathdrop_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr_ad.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_deathdrop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_DDT_Holster = 9640;
constexpr int VR_DDT_Weapon = 9641;
constexpr int VR_DDT_Flags = 9642;
constexpr int VR_DDT_Arm = 9643;
constexpr int VR_DDT_KillAndCheck = 9644;
constexpr int VR_DeathDropTest_Run = 9645;
constexpr int VR_DeathDropTest_Frame = 9646;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_client_slot_free_for_a {64256}; // "a client slot free for a bot (maxplayers 2 or more)"
constexpr game::StrImm deathdrops {64276}; // "deathdrops"
constexpr game::StrImm deathdrops_s_slot_g_prop_g {64274}; // "deathdrops: %s slot %g: prop %g weapon %g flags %g\n"
constexpr game::StrImm deathmatch_or_coop_a_death_drops {64277}; // "deathmatch or coop (a death drops the weapons)"
constexpr game::StrImm holster_g {55898}; // "holster %g"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm s_s_from_s_dropped_as {64273}; // "%s: %s from %s dropped as itself, its own record (#%g)"
constexpr game::StrImm s_the_dead_one_s_records {64275}; // "%s: the dead one's records moved to the drops (none left ..."
constexpr game::StrImm s_the_shotgun_from_s_dropped {64272}; // "%s: the shotgun from %s dropped with its magazine (3 roun..."
constexpr game::StrImm the_bot {64278}; // "the bot"
constexpr game::StrImm the_dagger {60243}; // "the dagger"
constexpr game::StrImm the_knight_s_sword {60242}; // "the knight's sword"
constexpr game::StrImm the_main_hand {58470}; // "the main hand"
constexpr game::StrImm the_off_hand {58471}; // "the off hand"
constexpr game::StrImm the_player {64279}; // "the player"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
} // namespace

namespace qc
{


// vr_deathdrop_test.qc:15
float VR_DDT_Holster (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Holster);
	if (s == 2.0f)
	{
		return qk::QVR_HS_LEFT_SHOULDER_HOLSTER;
	}
	if (s == 3.0f)
	{
		return qk::QVR_HS_RIGHT_SHOULDER_HOLSTER;
	}
	if (s == 4.0f)
	{
		return qk::QVR_HS_LEFT_HIP_HOLSTER;
	}
	if (s == 5.0f)
	{
		return qk::QVR_HS_RIGHT_HIP_HOLSTER;
	}
	if (s == 6.0f)
	{
		return qk::QVR_HS_LEFT_UPPER_HOLSTER;
	}
	return qk::QVR_HS_RIGHT_UPPER_HOLSTER;
}

// vr_deathdrop_test.qc:26
float VR_DDT_Weapon (float s)
{
	const FnFrame frame (fnum::VR_DDT_Weapon);
	float ternary;
	// return s == 6 ? WID_SHOTGUN : WID_SWORD;
	if (s == 6.0f)
	{
		ternary = 4.0f;
		return ternary;
	}
	ternary = 13.0f;
	return ternary;
}

// vr_deathdrop_test.qc:32
float VR_DDT_Flags (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Flags);
	if (s >= 6.0f)
	{
		return 0.0f;
	}
	if (s == 1.0f)
	{
		float t90 = qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
		return (float)((int)t90 | (int)qk::QVR_WPNFLAG_REVGRIP);
	}
	return qc::VR_ADMelee_Flags (qk::VR_SWORDKIND_DAGGER);
}

// vr_deathdrop_test.qc:40
void VR_DDT_Arm (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_Arm);
	int oself = G->self.ofs ();
	G->self = p;
	qc::VRGiveEntWeapon (p, qk::cVR_MainHand, WID_SWORD, qc::VR_DDT_Flags (0.0f), 0.0f);
	qc::VRGiveEntWeapon (p, qk::cVR_OffHand, WID_SWORD, qc::VR_DDT_Flags (1.0f), 0.0f);
	G->vr_ddt_uid[0] = E (E (p)->weaponinst)->wi_uid;
	G->vr_ddt_uid[1] = E (E (p)->weaponinst2)->wi_uid;
	float s = 2.0f;
	while (frame.turn () && (s < 8.0f))
	{
		float hs = qc::VR_DDT_Holster (s);
		float wid = qc::VR_DDT_Weapon (s);
		// (the shotgun's magazine: 3 rounds, not a full one)
		int r = qc::WeaponInst_New (wid == WID_SHOTGUN ? 3.0f : 0.0f).ofs ();
		qc::setHolsterWeapon (game::self (), hs, wid);
		qc::setHolsterWeaponFlags (game::self (), hs, qc::VR_DDT_Flags (s));
		float t92 = qc::VR_DDT_Flags (s);
		int t93 = qc::WeaponIdToModel (wid, t92).id ();
		qc::setHolsterWeaponModel (game::self (), hs, game::Str (t93));
		qc::VRSetEntHolsterWeaponInst (p, hs, Ent (r));
		game::ref (G->vr_ddt_uid, s) = E (r)->wi_uid;
		s = s + 1.0f;
	}
	G->self = Ent (oself);
}

// vr_deathdrop_test.qc:65
void VR_DDT_KillAndCheck (Ent p, game::Str who)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DDT_KillAndCheck);
	int t1 = I (77513); // (read before written on a path: the VM's slot)
	int ternary, ternary_77507, t0;
	qc::VR_DDT_Arm (p);
	{
		const SelfScope selfScope (p);
		p.set (&qfields::health, 0.0f);
		qc::PlayerDie ();
	}
	float s = 0.0f;
	while (frame.turn () && (s < 8.0f))
	{
		int w = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		int hit = G->world.ofs ();
		while (frame.turn () && w)
		{
			t0 = QI (E (w)->vr_drop_born == G->time);
			if (t0)
			{
				t1 = QI (E (E (w)->weaponinst)->wi_uid);
				t1 = QI (QF (t1) == game::at (G->vr_ddt_uid, s));
			}
			if (QF (t0) && QF (t1))
			{
				hit = w;
			}
			w = bi::find (Ent (w), fld::classname, qstr::thrown_weapon).ofs ();
		}
		if (s == 0.0f)
		{
			ternary = qstr::the_main_hand.id ();
		}
		else
		{
			if (s == 1.0f)
			{
				ternary_77507 = qstr::the_off_hand.id ();
			}
			else
			{
				float t90 = qc::VR_DDT_Holster (s);
				ternary_77507 = bi::sprintf (qstr::holster_g, t90).id ();
			}
			ternary = ternary_77507;
		}
		int from = ternary;
		if (qc::VR_DDT_Weapon (s) == WID_SHOTGUN)
		{
			// VR_Test_Check(hit != world && hit.weapon == WID_SHOTGUN && hit.weaponinst.wi_clip == 3,
			t0 = QI (hit != G->world.ofs ());
			if (t0)
			{
				t1 = QI (E (hit)->weapon == 4.0f);
			}
			t0 = QI (QF (t0) && QF (t1));
			if (t0)
			{
				t1 = QI (E (E (hit)->weaponinst)->wi_clip == 3.0f);
			}
			t0 = QI (QF (t0) && QF (t1));
			F (OFS_RETURN) = game::at (G->vr_ddt_uid, s);
			bi::sprintf (qstr::s_the_shotgun_from_s_dropped, who, from, F (OFS_RETURN));
			qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
			s = s + 1.0f;
			continue;
		}
		float want = qc::VR_ADMelee_Kind (qc::VR_DDT_Flags (s));
		float t91 = qc::VR_DDT_Flags (s);
		float rev = (float)((int)t91 & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f;
		int what = want == qk::VR_SWORDKIND_DAGGER ? qstr::the_dagger.id () : qstr::the_knight_s_sword.id ();
		// VR_Test_Check(hit != world && hit.weapon == WID_SWORD && VR_ADMelee_Kind(hit.weaponflags) == want &&
		t0 = QI (hit != G->world.ofs ());
		if (t0)
		{
			t1 = QI (E (hit)->weapon == 13.0f);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (qc::VR_ADMelee_Kind (E (hit)->weaponflags) == want);
		}
		t0 = QI (QF (t0) && QF (t1));
		if (t0)
		{
			t1 = QI (((float)((int)E (hit)->weaponflags & (int)qk::QVR_WPNFLAG_REVGRIP) != 0.0f) == rev);
		}
		t0 = QI (QF (t0) && QF (t1));
		F (OFS_RETURN) = game::at (G->vr_ddt_uid, s);
		bi::sprintf (qstr::s_s_from_s_dropped_as, who, what, from, F (OFS_RETURN));
		qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
		t0 = QI (hit == G->world.ofs ());
		if (!t0)
		{
			t1 = QI (qc::VR_ADMelee_Kind (E (hit)->weaponflags) != want);
		}
		if (QF (t0) || QF (t1))
		{
			bi::bprint (bi::sprintf (qstr::deathdrops_s_slot_g_prop_g,
			                         who,
			                         s,
			                         float (hit != G->world.ofs ()),
			                         E (hit)->weapon,
			                         E (hit)->weaponflags));
		}
		s = s + 1.0f;
	}
	t0 = QI (QCPP_ENOT (E (p)->weaponinst) && QCPP_ENOT (E (p)->weaponinst2) && QCPP_ENOT (E (p)->holsterweaponinst0) &&
	         QCPP_ENOT (E (p)->holsterweaponinst1) && QCPP_ENOT (E (p)->holsterweaponinst2) &&
	         QCPP_ENOT (E (p)->holsterweaponinst3) && QCPP_ENOT (E (p)->holsterweaponinst4) &&
	         QCPP_ENOT (E (p)->holsterweaponinst5));
	bi::sprintf (qstr::s_the_dead_one_s_records, who);
	qc::VR_Test_Check (QF (t0), game::Str (QI (F (OFS_RETURN))));
}

// vr_deathdrop_test.qc:113
void VR_DeathDropTest_Run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropTest_Run);
	int pl = G->self.ofs ();
	qc::VR_Test_BeginFlags (qstr::deathdrops, qk::VR_TEST_LOUD);
	qc::VR_Test_Check (float (G->deathmatch || G->coop), qstr::deathmatch_or_coop_a_death_drops);
	float f = qc::ClientNextAvailable ();
	qc::VR_Test_Check (float (f != -1.0f), qstr::a_client_slot_free_for_a);
	if (f != -1.0f)
	{
		qc::BotConnect (0.0f, 0.0f, 1.0f);
		int bot = qc::GetClientEntity (f).ofs ();
		qc::VR_DDT_KillAndCheck (Ent (bot), qstr::the_bot);
	}
	qc::VR_DDT_KillAndCheck (Ent (pl), qstr::the_player);
	G->self = Ent (pl);
	qc::VR_Test_Verdict ();
}

// vr_deathdrop_test.qc:131
void VR_DeathDropTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DeathDropTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	if (ask == 21.0f)
	{
		if (bi::find (G->world, fld::classname, qstr::player).ofs () == G->world.ofs ())
		{
			// (kept until the player is in)
			return;
		}
		bi::cvar_set (qstr::vr_dm_test, qstr::n0);
		int oself = G->self.ofs ();
		G->self = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		qc::VR_DeathDropTest_Run ();
		G->self = Ent (oself);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
