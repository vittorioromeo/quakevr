// vr_botgrab_test.cpp -- the game code of QuakeC's vr_botgrab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_botgrab_test.h"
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
constexpr int VR_BG_Find = 20418;
constexpr int VR_BG_Hold = 20419;
constexpr int VR_BG_Grab = 20420;
constexpr int VR_BG_End = 20421;
constexpr int VR_BG_Run = 20422;
constexpr int VR_BotGrabTest_Frame = 20423;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_grab_at_the_drawn_weapon {72152}; // "a grab at the drawn weapon takes hold: %s"
constexpr game::StrImm a_grab_off_the_drawn_weapon {72154}; // "a grab off the drawn weapon takes nothing: %s"
constexpr game::StrImm a_human_and_the_victim_timed {72156}; // "a human and the victim (timed out)"
constexpr game::StrImm dmtest {72053}; // "dmtest"
constexpr game::StrImm dmtest_hold_fail_no_human_and {72155}; // "dmtest: hold: FAIL no human and victim (timed out)\n"
constexpr game::StrImm dmtest_hold_s_human_g_held {72157}; // "dmtest: hold: %s (human %g) held by %s, its %s: ready\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_away_the_s_in_the {72153}; // "pulled away: the %s in the human's hand (%s)"
constexpr game::StrImm s_s_s_the_grab_1f {72151}; // "%s's %s, the grab %.1f units from its weapon as the serve..."
constexpr game::StrImm vr_dm_test {51903}; // "vr_dm_test"
constexpr game::StrImm vr_player_disarm_grab {52783}; // "vr_player_disarm_grab"
constexpr game::StrImm vr_player_disarm_pvp {52787}; // "vr_player_disarm_pvp"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_botgrab_test.qc:27
float VR_BG_Find ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Find);
	G->vr_dmt_human = G->world;
	G->vr_bg_victim = G->world;
	float who = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		if (E (p)->ishuman && (E (p)->health > 0.0f))
		{
			if (!G->vr_dmt_human)
			{
				G->vr_dmt_human = Ent (p);
			}
			else if ((who == 1.0f) && QCPP_ENOT (G->vr_bg_victim))
			{
				G->vr_bg_victim = Ent (p);
			}
		}
		else
		{
			if ((who == 0.0f) && (float)((int)E (p)->flags & (int)qk::FL_CLIENT) && (E (p)->health > 0.0f) &&
			    QCPP_ENOT (G->vr_bg_victim))
			{
				G->vr_bg_victim = Ent (p);
			}
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	return G->vr_dmt_human.bits () && G->vr_bg_victim.bits ();
}

// vr_botgrab_test.qc:45
void VR_BG_Hold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Hold);
	int v = G->vr_bg_victim.ofs ();
	if ((G->vr_bg_n <= 1.0f) && !qc::VR_BT_Place (64.0f, 8.0f))
	{
		// (no room: the test's grab still runs, at its drawn weapon wherever it is)
		G->vr_bt_spot = E (G->vr_dmt_human)->origin;
	}
	bi::setorigin (Ent (v), G->vr_bt_spot);
	Ent (v).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (v).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_bt_spot));
	Ent (v).set (&qfields::v_angle, QV (OFS_RETURN));
	Ent (v).set (&qfields::fixangle, 1.0f);
	if (E (v)->ishuman != 0.0f)
	{
		// if(VRIsHandWeaponless(v, cVR_MainHand))
		if (((E (v)->weapon + (E (v)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
		{
			// (held by his grip; its model his client draws: W_SetCurrentAmmoFor)
			qc::VR_DMT_ArmWith (Ent (v), WID_SHOTGUN);
		}
		return;
	}
	// The bot can choose an empty hand again each tick. When the fixture arms
	// it after bot_setvrfields, refresh both the model and its measured endpoint.
	if (E (v)->weapon == 0.0f)
	{
		qc::VR_DMT_ArmWith (Ent (v), 4.0f);
		Ent (v).set (&qfields::muzzlepos, bi::weapondrawnpose (Ent (v), 1.0f, 53.0f));
	}
	Ent (v).set (&qfields::attack_finished, G->time + 1.0f);
	Ent (v).set (&qfields::button0, 0.0f);
	Ent (v).set (&qfields::takedamage, qk::DAMAGE_NO);
}

// vr_botgrab_test.qc:72
void VR_BG_Grab (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Grab);
	glm::vec3 at;
	int him = G->vr_dmt_human.ofs ();
	int v = G->vr_bg_victim.ofs ();
	at.x = qbi::cvar_hget (G->cvarh_vr_dm_test_x);
	at.y = qbi::cvar_hget (G->cvarh_vr_dm_test_y);
	at.z = qbi::cvar_hget (G->cvarh_vr_dm_test_z);
	// VRGiveEntWeapon(him, cVR_MainHand, WID_FIST, 0, 0); // (his hand empty: what a grab takes goes there)
	qc::VRGiveEntWeapon (Ent (him), qk::cVR_MainHand, 0.0f, 0.0f, 0.0f);
	Ent (him).set (&qfields::vr_pdg_of, G->world);
	// float gun = VRGetEntWeapon(v, cVR_MainHand);
	float gun = E (v)->weapon + (E (v)->weapon2 * 0.0f);
	float pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	float grab = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
	bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n1);
	bi::cvar_set (qstr::vr_player_disarm_grab, qstr::n1);
	glm::vec3 wasPos = E (him)->handpos;
	glm::vec3 wasVel = E (him)->handvel;
	glm::vec3 wasBody = E (him)->velocity;
	float lc = bi::lagcompbegin (Ent (him));
	float gap = qc::VR_PDG_Gap (Ent (v), qk::cVR_MainHand, at);
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	Ent (him).set (&qfields::handpos, at);
	Ent (him).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (him).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float takes = G->vr_pdg_takes;
	float held = qc::VR_PDG_Try (Ent (him), qk::cVR_MainHand) && (E (him)->vr_pdg_of.ofs () == v);
	if (held != 0.0f)
	{
		// (held a moment)
		Ent (him).set (&qfields::vr_pdg_since, G->time - 0.100000001f);
		glm::vec3 away = qbi::normalize (at - (E (v)->origin + (E (v)->view_ofs * 0.600000024f)));
		Ent (him).set (&qfields::handpos, at + away);
		// Supply the same relative pull against a moving hand and a supported or heavy weapon.
		// The separate sysweap checks cover the hold factor itself.
		const float factor = qc::VR_PD_HoldFactor (Ent (v), 1.0f);
		glm::vec3 v0 = E (v)->handvel + away * ((qbi::cvar_hget (G->cvarh_vr_player_disarm_pull) + 1.0f) / factor);
		Ent (him).set (&qfields::handvel, v0);
		qc::VR_PDG_Hold (Ent (him));
	}
	Ent (him).set (&qfields::vr_pdg_of, G->world);
	Ent (him).set (&qfields::handpos, wasPos);
	Ent (him).set (&qfields::handvel, wasVel);
	Ent (him).set (&qfields::velocity, wasBody);
	bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (pvp).bits ())));
	bi::cvar_set (qstr::vr_player_disarm_grab, Str (QI (bi::ftos (grab).bits ())));
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (gun).id ();
	float t2 = F (OFS_RETURN);
	float t3 = qbi::cvar_hget (G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	t3 = t3 * qc::VRMetersToUnits ();
	int where = bi::sprintf (qstr::s_s_s_the_grab_1f, E (v)->netname.bits (), t2, gap, t3).id ();
	if (ask == 17.0f)
	{
		bi::sprintf (qstr::a_grab_at_the_drawn_weapon, where);
		qc::VR_Test_Check (held, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_pdg_takes == takes + 1 && VRGetEntWeapon(him, cVR_MainHand) == gun &&
		// VRIsHandWeaponless(v, cVR_MainHand), sprintf("pulled away: the %s in the human's hand (%s)",
		t2 = (G->vr_pdg_takes == (takes + 1.0f)) && ((E (him)->weapon + (E (him)->weapon2 * 0.0f)) == gun) &&
		     ((E (v)->weapon + (E (v)->weapon2 * 0.0f)) == 0.0f);
		// WeaponIdToWeaponName(gun), WeaponIdToWeaponName(VRGetEntWeapon(him, cVR_MainHand))));
		float t7 = qc::WeaponIdToWeaponName (gun).bits ();
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (him)->weapon + (E (him)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pulled_away_the_s_in_the, t7, F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		return;
	}
	// VR_Test_Check(!held && vr_pdg_takes == takes && !VRIsHandWeaponless(v, cVR_MainHand),
	t2 = (!held) && (G->vr_pdg_takes == takes) && !((E (v)->weapon + (E (v)->weapon2 * 0.0f)) == 0.0f);
	bi::sprintf (qstr::a_grab_off_the_drawn_weapon, where);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
}

// vr_botgrab_test.qc:127
void VR_BG_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_End);
	float t0 = F (87625); // (read before written on a path: the VM's slot)
	if (G->vr_bg_victim)
	{
		t0 = !E (G->vr_bg_victim)->ishuman;
	}
	if (G->vr_bg_victim.bits () && t0)
	{
		G->vr_bg_victim.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	G->vr_bg_on = 0.0f;
}

// vr_botgrab_test.qc:137
void VR_BG_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Run);
	if (G->vr_bg_on != ask)
	{
		G->vr_bg_on = ask;
		G->vr_bg_n = 0.0f;
		G->vr_bg_ready = 0.0f;
		G->vr_bg_filled = 0.0f;
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO); // (16's hold line too: to every client)
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
	}
	G->vr_bg_n = G->vr_bg_n + 1.0f;
	if (!QI (qc::VR_BG_Find ()))
	{
		if (G->vr_bg_n >= qk::VR_BG_GIVEUP)
		{
			qc::VR_Test_Print (qstr::dmtest_hold_fail_no_human_and);
			if (ask != 16.0f)
			{
				qc::VR_Test_Check (0.0f, qstr::a_human_and_the_victim_timed);
				qc::VR_Test_Verdict ();
			}
			qc::VR_BG_End ();
		}
		return;
	}
	qc::VR_BG_Hold ();
	if ((ask == 23.0f) && (!G->vr_bg_filled))
	{
		G->vr_bg_filled = 1.0f;
		// WID_GRENADE_LAUNCHER);
		qc::VR_FNK_SetHolsters (G->vr_dmt_human, 29.0f, 31.0f, 4.0f, 6.0f, 5.0f, 8.0f);
		// WID_GRENADE_LAUNCHER);
		qc::VR_FNK_SetHolsters (G->vr_bg_victim, 29.0f, 31.0f, 4.0f, 6.0f, 5.0f, 8.0f);
		G->vr_dmt_spot = E (G->vr_dmt_human)->origin;
	}
	// The human who walks in this hold (mp_holstersway) is put back where he stood once he stands still away from it:
	// walking on from wherever the last way ended took him off DM4's ledge into the lava.
	if (ask == 23.0f && E (G->vr_dmt_human)->health > 0.0f && qbi::vlen (E (G->vr_dmt_human)->velocity) < 1.0f &&
	    qbi::vlen (E (G->vr_dmt_human)->origin - G->vr_dmt_spot) > 8.0f)
	{
		bi::setorigin (G->vr_dmt_human, G->vr_dmt_spot);
		Ent (G->vr_dmt_human).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if ((ask == 24.0f) && (!G->vr_bg_filled))
	{
		G->vr_bg_filled = 1.0f;
		qc::VR_FNK_SetHolsters (G->vr_dmt_human, WID_REVOLVER, WID_REVOLVER, WID_NAILGUN, WID_NAILGUN, WID_SHOTGUN, WID_SHOTGUN);
		qc::VR_FNK_SetHolsters (G->vr_bg_victim, WID_REVOLVER, WID_REVOLVER, WID_NAILGUN, WID_NAILGUN, WID_SHOTGUN, WID_SHOTGUN);
	}
	if ((ask == 16.0f) || (ask == 23.0f) || (ask == 24.0f))
	{
		if ((!G->vr_bg_ready) && (G->vr_bg_n >= qk::VR_DMT_HOLD))
		{
			G->vr_bg_ready = 1.0f;
			// cVR_MainHand))));
			float ternary = E (G->vr_bg_victim)->ishuman != 0.0f ? 1.0f : 0.0f;
			int t90 = qc::WeaponIdToWeaponName (E (G->vr_bg_victim)->weapon + (E (G->vr_bg_victim)->weapon2 * 0.0f)).id ();
			qc::VR_Test_Print (Str (
			    QI (bi::sprintf (qstr::dmtest_hold_s_human_g_held,
			                     E (G->vr_bg_victim)->netname.bits (),
			                     ternary,
			                     E (G->vr_dmt_human)->netname.bits (),
			                     QF (t90))
			            .bits ())));
		}
		return;
	}
	qc::VR_BG_Grab (ask);
	qc::VR_Test_Verdict ();
	qc::VR_BG_End ();
}

// vr_botgrab_test.qc:196
void VR_BotGrabTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BotGrabTest_Frame);
	float ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	if (((ask >= 16.0f) && (ask <= 18.0f)) || (ask == 23.0f) || (ask == 24.0f))
	{
		qc::VR_BG_Run (ask);
		return;
	}
	if (G->vr_bg_on != 0.0f)
	{
		qc::VR_BG_End ();
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
