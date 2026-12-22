// vr_botgrab_test.cpp -- the game code of QuakeC's vr_botgrab_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_botgrab_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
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
	float who, t0, t1;
	int p;
	// vr_dmt_human = world;
	G->vr_dmt_human = G->world;
	// vr_bg_victim = world;
	G->vr_bg_victim = G->world;
	// float who = cvar_hget(cvarh_vr_dm_test_who);
	who = qbi::cvar_hget (G->cvarh_vr_dm_test_who);
	// for(entity p = VR_Player(); p; p = VR_NextPlayer(p))
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!p)
			break;
		// if(p.ishuman && p.health > 0)
		t0 = E (p)->ishuman;
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (p)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// if(!vr_dmt_human) { vr_dmt_human = p; }
			if (!G->vr_dmt_human)
			{
				G->vr_dmt_human = Ent (p);
				// else if(who == 1 && !vr_bg_victim) { vr_bg_victim = p; }
			}
			else if ((who == 1.0f) && QCPP_ENOT (G->vr_bg_victim))
			{
				G->vr_bg_victim = Ent (p);
			}
			// else if(who == 0 && (p.flags & FL_CLIENT) && p.health > 0 && !vr_bg_victim) { vr_bg_victim = p; }
		}
		else
		{
			t0 = who == 0.0f;
			if (QI (t0))
			{
				t1 = (float)((int)E (p)->flags & (int)G->FL_CLIENT_);
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (p)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (t0 && QCPP_ENOT (G->vr_bg_victim))
			{
				G->vr_bg_victim = Ent (p);
			}
			// }
		}
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
	// return vr_dmt_human && vr_bg_victim;
	return G->vr_dmt_human.bits () && G->vr_bg_victim.bits ();
}

// vr_botgrab_test.qc:45
void VR_BG_Hold ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Hold);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	int v;
	// entity v = vr_bg_victim;
	v = G->vr_bg_victim.ofs ();
	// if(vr_bg_n <= 1 && !VR_BT_Place(64, 8))
	t0 = G->vr_bg_n <= 1.0f;
	if (QI (t0))
	{
		t1 = !qc::VR_BT_Place (64.0f, 8.0f);
	}
	if (t0 && t1)
	{
		// vr_bt_spot = vr_dmt_human.origin; // (no room: the test's grab still runs, at its drawn weapon wherever it is)
		G->vr_bt_spot = E (G->vr_dmt_human)->origin;
	}
	// setorigin(v, vr_bt_spot);
	bi::setorigin (Ent (v), G->vr_bt_spot);
	// v.velocity = '0 0 0';
	Ent (v).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// v.v_angle = v.angles = vectoangles(vr_dmt_human.origin - vr_bt_spot);
	Ent (v).set (&qfields::angles, bi::vectoangles (E (G->vr_dmt_human)->origin - G->vr_bt_spot));
	Ent (v).set (&qfields::v_angle, QV (OFS_RETURN));
	// v.fixangle = TRUE;
	Ent (v).set (&qfields::fixangle, G->TRUE_);
	// if(v.ishuman)
	if (E (v)->ishuman != 0.0f)
	{
		// if(VRIsHandWeaponless(v, cVR_MainHand))
		t0 = E (v)->weapon;
		if (((t0 + (E (v)->weapon2 * 0.0f)) == 0.0f) != 0.0f)
		{
			// VR_DMT_ArmWith(v, WID_SHOTGUN); // (held by his grip; its model his client draws: W_SetCurrentAmmoFor)
			qc::VR_DMT_ArmWith (Ent (v), 4.0f);
		}
		// return;
		return;
	}
	// The bot can choose an empty hand again each tick. When the fixture arms
	// it after bot_setvrfields, refresh both the model and its measured endpoint.
	if (E (v)->weapon == 0.0f)
	{
		qc::VR_DMT_ArmWith (Ent (v), 4.0f);
		Ent (v).set (&qfields::muzzlepos, bi::weapondrawnpose (Ent (v), G->TRUE_, 53.0f));
	}
	// v.attack_finished = time + 1;
	Ent (v).set (&qfields::attack_finished, G->time + 1.0f);
	// v.button0 = 0;
	Ent (v).set (&qfields::button0, 0.0f);
	// v.takedamage = DAMAGE_NO;
	Ent (v).set (&qfields::takedamage, 0.0f);
	// };
}

// vr_botgrab_test.qc:72
void VR_BG_Grab (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Grab);
	float t5 = F (77530); // (read before written on a path: the VM's slot)
	float t9 = F (77534); // (read before written on a path: the VM's slot)
	float t16 = F (87635); // (read before written on a path: the VM's slot)
	float gun, pvp, grab, lc, gap, takes, held, t2, t3, t7;
	int him, v, where, t0;
	glm::vec3 at, wasPos, wasVel, wasBody, away, v0;
	// entity him = vr_dmt_human, v = vr_bg_victim;
	him = G->vr_dmt_human.ofs ();
	v = G->vr_bg_victim.ofs ();
	// at_x = cvar_hget(cvarh_vr_dm_test_x);
	at.x = qbi::cvar_hget (G->cvarh_vr_dm_test_x);
	// at_y = cvar_hget(cvarh_vr_dm_test_y);
	at.y = qbi::cvar_hget (G->cvarh_vr_dm_test_y);
	// at_z = cvar_hget(cvarh_vr_dm_test_z);
	at.z = qbi::cvar_hget (G->cvarh_vr_dm_test_z);
	// VRGiveEntWeapon(him, cVR_MainHand, WID_FIST, 0, 0); // (his hand empty: what a grab takes goes there)
	qc::VRGiveEntWeapon (Ent (him), G->TRUE_, 0.0f, 0.0f, 0.0f);
	// him.vr_pdg_of = world;
	Ent (him).set (&qfields::vr_pdg_of, G->world);
	// float gun = VRGetEntWeapon(v, cVR_MainHand);
	t0 = QI (E (v)->weapon);
	gun = QF (t0) + (E (v)->weapon2 * 0.0f);
	// float pvp = cvar_hget(cvarh_vr_player_disarm_pvp), grab = cvar_hget(cvarh_vr_player_disarm_grab);
	pvp = qbi::cvar_hget (G->cvarh_vr_player_disarm_pvp);
	grab = qbi::cvar_hget (G->cvarh_vr_player_disarm_grab);
	// cvar_set("vr_player_disarm_pvp", "1");
	bi::cvar_set (qstr::vr_player_disarm_pvp, qstr::n1);
	// cvar_set("vr_player_disarm_grab", "1");
	bi::cvar_set (qstr::vr_player_disarm_grab, qstr::n1);
	// vector wasPos = him.handpos, wasVel = him.handvel, wasBody = him.velocity;
	wasPos = E (him)->handpos;
	wasVel = E (him)->handvel;
	wasBody = E (him)->velocity;
	// float lc = lagcompbegin(him);
	lc = bi::lagcompbegin (Ent (him));
	// float gap = VR_PDG_Gap(v, cVR_MainHand, at);
	gap = qc::VR_PDG_Gap (Ent (v), G->TRUE_, at);
	// if(lc)
	if (lc != 0.0f)
	{
		// lagcompend();
		bi::lagcompend ();
	}
	// him.handpos = at;
	Ent (him).set (&qfields::handpos, at);
	// him.handvel = '0 0 0';
	Ent (him).set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	// him.velocity = '0 0 0';
	Ent (him).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// float takes = vr_pdg_takes;
	takes = G->vr_pdg_takes;
	// float held = VR_PDG_Try(him, cVR_MainHand) && him.vr_pdg_of == v;
	t2 = qc::VR_PDG_Try (Ent (him), G->TRUE_);
	t3 = t2 != 0.0f;
	if (QI (t3))
	{
		t3 = E (him)->vr_pdg_of.ofs () == v;
	}
	held = t2 && t3;
	// if(held)
	if (held != 0.0f)
	{
		// him.vr_pdg_since = time - 0.1; // (held a moment)
		Ent (him).set (&qfields::vr_pdg_since, G->time - 0.100000001f);
		// vector away = normalize(at - (v.origin + v.view_ofs * 0.6));
		away = qbi::normalize (at - (E (v)->origin + (E (v)->view_ofs * 0.600000024f)));
		// him.handpos = at + away;
		Ent (him).set (&qfields::handpos, at + away);
		// Supply the same relative pull against a moving hand and a supported or heavy weapon.
		// The separate sysweap checks cover the hold factor itself.
		const float factor = qc::VR_PD_HoldFactor (Ent (v), G->TRUE_);
		t2 = qbi::cvar_hget (G->cvarh_vr_player_disarm_pull) + 1.0f;
		v0 = E (v)->handvel + away * (t2 / factor);
		Ent (him).set (&qfields::handvel, v0);
		// VR_PDG_Hold(him);
		qc::VR_PDG_Hold (Ent (him));
	}
	// him.vr_pdg_of = world;
	Ent (him).set (&qfields::vr_pdg_of, G->world);
	// him.handpos = wasPos;
	Ent (him).set (&qfields::handpos, wasPos);
	// him.handvel = wasVel;
	Ent (him).set (&qfields::handvel, wasVel);
	// him.velocity = wasBody;
	Ent (him).set (&qfields::velocity, wasBody);
	// cvar_set("vr_player_disarm_pvp", ftos(pvp));
	bi::cvar_set (qstr::vr_player_disarm_pvp, Str (QI (bi::ftos (pvp).bits ())));
	// cvar_set("vr_player_disarm_grab", ftos(grab));
	bi::cvar_set (qstr::vr_player_disarm_grab, Str (QI (bi::ftos (grab).bits ())));
	// WeaponIdToWeaponName(gun), gap, cvar_hget(cvarh_vr_player_disarm_reach) * 0.01 * VRMetersToUnits());
	I (OFS_RETURN) = qc::WeaponIdToWeaponName (gun).id ();
	t2 = F (OFS_RETURN);
	t3 = qbi::cvar_hget (G->cvarh_vr_player_disarm_reach) * 0.00999999978f;
	t3 = t3 * qc::VRMetersToUnits ();
	where = bi::sprintf (qstr::s_s_s_the_grab_1f, E (v)->netname.bits (), t2, gap, t3).id ();
	// if(ask == 17)
	if (ask == 17.0f)
	{
		// VR_Test_Check(held, sprintf("a grab at the drawn weapon takes hold: %s", where));
		bi::sprintf (qstr::a_grab_at_the_drawn_weapon, where);
		qc::VR_Test_Check (held, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_pdg_takes == takes + 1 && VRGetEntWeapon(him, cVR_MainHand) == gun &&
		t2 = G->vr_pdg_takes == (takes + 1.0f);
		if (QI (t2))
		{
			t3 = E (him)->weapon;
			t5 = (t3 + (E (him)->weapon2 * 0.0f)) == gun;
		}
		t2 = t2 && t5;
		if (QI (t2))
		{
			// VRIsHandWeaponless(v, cVR_MainHand), sprintf("pulled away: the %s in the human's hand (%s)",
			t5 = E (v)->weapon;
			t9 = (t5 + (E (v)->weapon2 * 0.0f)) == 0.0f;
		}
		t2 = t2 && t9;
		// WeaponIdToWeaponName(gun), WeaponIdToWeaponName(VRGetEntWeapon(him, cVR_MainHand))));
		t7 = qc::WeaponIdToWeaponName (gun).bits ();
		t9 = E (him)->weapon;
		I (OFS_RETURN) = qc::WeaponIdToWeaponName (t9 + (E (him)->weapon2 * 0.0f)).id ();
		bi::sprintf (qstr::pulled_away_the_s_in_the, t7, F (OFS_RETURN));
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// };
		return;
	}
	// VR_Test_Check(!held && vr_pdg_takes == takes && !VRIsHandWeaponless(v, cVR_MainHand),
	t2 = (!held) && (G->vr_pdg_takes == takes);
	if (QI (t2))
	{
		t7 = E (v)->weapon;
		t16 = !((t7 + (E (v)->weapon2 * 0.0f)) == 0.0f);
	}
	t2 = t2 && t16;
	// sprintf("a grab off the drawn weapon takes nothing: %s", where));
	bi::sprintf (qstr::a_grab_off_the_drawn_weapon, where);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_botgrab_test.qc:127
void VR_BG_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_End);
	float t0 = F (87625); // (read before written on a path: the VM's slot)
	// if(vr_bg_victim && !vr_bg_victim.ishuman)
	if (G->vr_bg_victim)
	{
		t0 = !E (G->vr_bg_victim)->ishuman;
	}
	if (G->vr_bg_victim.bits () && t0)
	{
		// vr_bg_victim.takedamage = DAMAGE_AIM;
		G->vr_bg_victim.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// cvar_set("vr_dm_test", "0");
	bi::cvar_set (qstr::vr_dm_test, qstr::n0);
	// vr_bg_on = 0;
	G->vr_bg_on = 0.0f;
	// };
}

// vr_botgrab_test.qc:137
void VR_BG_Run (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BG_Run);
	float ternary, t0;
	// if(vr_bg_on != ask)
	if (G->vr_bg_on != ask)
	{
		// vr_bg_on = ask;
		G->vr_bg_on = ask;
		// vr_bg_n = 0;
		G->vr_bg_n = 0.0f;
		// vr_bg_ready = FALSE;
		G->vr_bg_ready = G->cVR_OffHand;
		// vr_bg_filled = FALSE;
		G->vr_bg_filled = G->cVR_OffHand;
		// VR_Test_BeginFlags("dmtest", VR_TEST_LOUD | VR_TEST_ECHO); // (16's hold line too: to every client)
		qc::VR_Test_BeginFlags (qstr::dmtest, 5.0f);
	}
	// vr_bg_n++;
	G->vr_bg_n = G->vr_bg_n + 1.0f;
	// if(!VR_BG_Find())
	t0 = qc::VR_BG_Find ();
	if (!QI (t0))
	{
		// if(vr_bg_n >= VR_BG_GIVEUP)
		if (G->vr_bg_n >= G->ad_ART_JUMPHEIGHT)
		{
			// VR_Test_Print("dmtest: hold: FAIL no human and victim (timed out)\n");
			qc::VR_Test_Print (qstr::dmtest_hold_fail_no_human_and);
			// if(ask != 16)
			if (ask != 16.0f)
			{
				// VR_Test_Check(FALSE, "a human and the victim (timed out)");
				qc::VR_Test_Check (G->cVR_OffHand, qstr::a_human_and_the_victim_timed);
				// VR_Test_Verdict();
				qc::VR_Test_Verdict ();
			}
			// VR_BG_End();
			qc::VR_BG_End ();
		}
		// return;
		return;
	}
	// VR_BG_Hold();
	qc::VR_BG_Hold ();
	// if(ask == 23 && !vr_bg_filled)
	if ((ask == 23.0f) && (!G->vr_bg_filled))
	{
		// vr_bg_filled = TRUE;
		G->vr_bg_filled = G->TRUE_;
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
	// if(ask == 24 && !vr_bg_filled)
	if ((ask == 24.0f) && (!G->vr_bg_filled))
	{
		// vr_bg_filled = TRUE;
		G->vr_bg_filled = G->TRUE_;
		// VR_FNK_SetHolsters(vr_dmt_human, WID_REVOLVER, WID_REVOLVER, WID_NAILGUN, WID_NAILGUN, WID_SHOTGUN, WID_SHOTGUN);
		qc::VR_FNK_SetHolsters (G->vr_dmt_human, 31.0f, 31.0f, 6.0f, 6.0f, 4.0f, 4.0f);
		// VR_FNK_SetHolsters(vr_bg_victim, WID_REVOLVER, WID_REVOLVER, WID_NAILGUN, WID_NAILGUN, WID_SHOTGUN, WID_SHOTGUN);
		qc::VR_FNK_SetHolsters (G->vr_bg_victim, 31.0f, 31.0f, 6.0f, 6.0f, 4.0f, 4.0f);
	}
	// if(ask == 16 || ask == 23 || ask == 24)
	t0 = (ask == 16.0f) || (ask == 23.0f);
	if (t0 || (ask == 24.0f))
	{
		// if(!vr_bg_ready && vr_bg_n >= VR_DMT_HOLD)
		if ((!G->vr_bg_ready) && (G->vr_bg_n >= G->VR_ARC_SETTLE_))
		{
			// vr_bg_ready = TRUE;
			G->vr_bg_ready = G->TRUE_;
			// vr_bg_victim.ishuman ? 1 : 0, vr_dmt_human.netname, WeaponIdToWeaponName(VRGetEntWeapon(vr_bg_victim,
			if (E (G->vr_bg_victim)->ishuman != 0.0f)
			{
				ternary = 1.0f;
			}
			else
			{
				ternary = 0.0f;
				// cVR_MainHand))));
			}
			t0 = E (G->vr_bg_victim)->weapon;
			I (OFS_RETURN) = qc::WeaponIdToWeaponName (t0 + (E (G->vr_bg_victim)->weapon2 * 0.0f)).id ();
			qc::VR_Test_Print (Str (
			    QI (bi::sprintf (qstr::dmtest_hold_s_human_g_held,
			                     E (G->vr_bg_victim)->netname.bits (),
			                     ternary,
			                     E (G->vr_dmt_human)->netname.bits (),
			                     F (OFS_RETURN))
			            .bits ())));
		}
		// return;
		return;
	}
	// VR_BG_Grab(ask);
	qc::VR_BG_Grab (ask);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// VR_BG_End();
	qc::VR_BG_End ();
	// };
}

// vr_botgrab_test.qc:196
void VR_BotGrabTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BotGrabTest_Frame);
	float ask;
	bool t0;
	// float ask = cvar_hget(cvarh_vr_dm_test);
	ask = qbi::cvar_hget (G->cvarh_vr_dm_test);
	// if((ask >= 16 && ask <= 18) || ask == 23 || ask == 24) { VR_BG_Run(ask); }
	t0 = (ask >= 16.0f) && (ask <= 18.0f);
	t0 = t0 || (ask == 23.0f);
	if (t0 || (ask == 24.0f))
	{
		qc::VR_BG_Run (ask);
		// };
		return;
	}
	// else if(vr_bg_on) { VR_BG_End(); }
	if (G->vr_bg_on != 0.0f)
	{
		qc::VR_BG_End ();
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_BG_Find ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_BG_Find ();
}
void VR_BG_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_BG_Hold ();
	QCPP_DONEG ();
}
void VR_BG_Grab ()
{
	float* const qg = qcvm->globals;
	qc::VR_BG_Grab (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_BG_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_BG_End ();
	QCPP_DONEG ();
}
void VR_BG_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_BG_Run (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_BotGrabTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_BotGrabTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
