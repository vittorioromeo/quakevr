// vr_playerdisarm_test.cpp -- the game code of QuakeC's vr_playerdisarm_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_playerdisarm_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

#ifdef QVR_TESTS

namespace
{
float keptGruntDisarm = -1.0f; // vr_agrunt_disarm before the melee test (-1: not set by it)
}

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_PDT_To = 20367;
constexpr int VR_PDT_End = 20368;
constexpr int VR_PDT_Arm = 20369;
constexpr int VR_PDT_Shooter = 20370;
constexpr int VR_PDT_Aim = 20371;
constexpr int VR_PDT_Blast = 20372;
constexpr int VR_PDT_Laser = 20373;
constexpr int VR_PDT_Run = 20374;
constexpr int VR_PDT_Grunt = 20375;
constexpr int VR_PDT_Melee = 20376;
constexpr int VR_PDT_RuleBlow = 20377;
constexpr int VR_PDT_Rules = 20378;
constexpr int VR_PDT_IsMelee = 20379;
constexpr int VR_PlayerDisarmTest_Frame = 20380;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blade_blow_8_on_your {72041}; // "a blade blow (8) on your body, not your weapon"
constexpr game::StrImm a_blast_across_the_body_no {72023}; // "a blast across the body: no hit on the gun (%g), not disa..."
constexpr game::StrImm a_blast_across_the_gun_hits {72016}; // "a blast across the gun: hits counted on it (%g)"
constexpr game::StrImm a_dog_s_bite_8_on {72040}; // "a dog's bite (8) on your body"
constexpr game::StrImm a_full_blast_across_the_gun {72017}; // "a full blast across the gun (two jolts at once): knocked ..."
constexpr game::StrImm a_heavy_blade_blow_20_on {72037}; // "a heavy blade blow (20) on your weapon"
constexpr game::StrImm a_heavy_claw_20_on_your {72042}; // "a heavy claw (20) on your body"
constexpr game::StrImm a_light_blade_blow_5_on {72035}; // "a light blade blow (5) on your weapon"
constexpr game::StrImm a_second_laser_within_the_window {72025}; // "a second laser within the window: knocked out (%g)"
constexpr game::StrImm a_second_one_within_the_window {72036}; // "a second one within the window"
constexpr game::StrImm an_armed_humanoid_s_fist_5 {72038}; // "an armed humanoid's fist (5) on your body"
constexpr game::StrImm an_enforcer_s_laser_across_the {72024}; // "an enforcer's laser across the gun (15 damage: one jolt):..."
constexpr game::StrImm axe_only {72031}; // "axe only"
constexpr game::StrImm blows_g_held_g_ended_g {72049}; // " (blows %g, held %g, ended %g, pending %g, act %g, its we..."
constexpr game::StrImm case_g_spawned_holding_g_and {72029}; // "case %g: spawned holding %g and %g (gun and axe %g)"
constexpr game::StrImm dropped_as_a_world_weapon_you {72020}; // "dropped as a world weapon you can take: %s, weapon %g"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm gun_and_axe {72030}; // "gun and axe"
constexpr game::StrImm it_lies_on_the_floor_1f {72022}; // "it lies on the floor: %.1f units over it (you at %.1f, it..."
constexpr game::StrImm its_clip_kept_g_was_g {72021}; // "its clip kept: %g (was %g)"
constexpr game::StrImm its_fist_again_after_the_window {72039}; // "its fist again after the window (0.25 s)"
constexpr game::StrImm its_sounds_started_the_clang_the {72019}; // "its sounds started (the clang, the sting): %g of %g disarms"
constexpr game::StrImm knocked_out {71988}; // "knocked out"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_25 {58972}; // "0.25"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n100 {61166}; // "100"
constexpr game::StrImm n40 {58876}; // "40"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm pdtest {72047}; // "pdtest"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm reset_vr_player_disarm_nl {72026}; // "reset vr_player_disarm\n"
constexpr game::StrImm s_blows_landing_on_your_weapon {72034}; // "%s: blows landing on your weapon jolted it (%g warnings),..."
constexpr game::StrImm s_g_blows_every_one_held {72032}; // "%s: %g blows; every one held back for your weapon near it..."
constexpr game::StrImm s_nl {70758}; // "%s\n"
constexpr game::StrImm s_s_jolts_g_warnings_g {72045}; // "%s: %s (jolts %g, warnings %g, knocked out %g, held %g)"
constexpr game::StrImm s_the_blows_that_landed_hurt {72033}; // "%s: the blows that landed hurt you (%g damage; %g parried)"
constexpr game::StrImm the_main_hand_empty {72018}; // "the main hand empty"
constexpr game::StrImm the_shotgun_held_out_in_the {72015}; // "the shotgun held out in the main hand: its line"
constexpr game::StrImm the_warning_still_held {72046}; // "the warning, still held"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_state_g_case_g {72048}; // "timed out: state %g, case %g, rule case %g%s"
constexpr game::StrImm vr_agrunt_vol_blow {51483}; // "vr_agrunt_vol_blow"
constexpr game::StrImm vr_mock_hand_main_vr_mock {72014}; // "vr_mock_hand main; vr_mock_hand off\n"
constexpr game::StrImm vr_pd_test {52774}; // "vr_pd_test"
constexpr game::StrImm vr_player_disarm {52781}; // "vr_player_disarm"
constexpr game::StrImm vr_player_disarm_0_a_heavy {72043}; // "vr_player_disarm 0: a heavy blade blow on your weapon"
constexpr game::StrImm vr_player_disarm_0_the_default {72028}; // "vr_player_disarm 0 (the default): a blast across the gun ..."
constexpr game::StrImm vr_player_disarm_chance {52782}; // "vr_player_disarm_chance"
constexpr game::StrImm vr_player_disarm_defaults_to_0 {72027}; // "vr_player_disarm defaults to 0 (off in 1.1)"
constexpr game::StrImm vr_player_disarm_jolts {52785}; // "vr_player_disarm_jolts"
constexpr game::StrImm vr_player_disarm_jolts_1_a {72044}; // "vr_player_disarm_jolts 1: a light blade blow on your weapon"
constexpr game::StrImm vr_player_disarm_window {52792}; // "vr_player_disarm_window"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_playerdisarm_test.qc:31
void VR_PDT_To (float s, float frames)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_To);
	// vr_pdt_s = s;
	G->vr_pdt_s = s;
	// vr_pdt_wait = frames;
	G->vr_pdt_wait = frames;
	// vr_pdt_t0 = time;
	G->vr_pdt_t0 = G->time;
	// vr_pdt_n = 0;
	G->vr_pdt_n = 0.0f;
	// };
}

// vr_playerdisarm_test.qc:39
void VR_PDT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_End);
	if (keptGruntDisarm >= 0.0f)
	{
		bi::cvar_set (Str::engine ("vr_agrunt_disarm"), Str (QI (bi::ftos (keptGruntDisarm).bits ())));
		keptGruntDisarm = -1.0f;
	}
	// cvar_set("vr_player_disarm", ftos(vr_pdt_pve)); // (PvE as it was: off by default)
	bi::cvar_set (qstr::vr_player_disarm, Str (QI (bi::ftos (G->vr_pdt_pve).bits ())));
	// cvar_set("vr_player_disarm_chance", ftos(vr_pdt_chance));
	bi::cvar_set (qstr::vr_player_disarm_chance, Str (QI (bi::ftos (G->vr_pdt_chance).bits ())));
	// cvar_set("vr_player_disarm_jolts", ftos(vr_pdt_jolts));
	bi::cvar_set (qstr::vr_player_disarm_jolts, Str (QI (bi::ftos (G->vr_pdt_jolts).bits ())));
	// cvar_set("vr_player_disarm_window", ftos(vr_pdt_window));
	bi::cvar_set (qstr::vr_player_disarm_window, Str (QI (bi::ftos (G->vr_pdt_window).bits ())));
	// if(vr_pdt_shooter)
	if (G->vr_pdt_shooter)
	{
		// remove(vr_pdt_shooter);
		bi::remove (G->vr_pdt_shooter);
		// vr_pdt_shooter = world;
		G->vr_pdt_shooter = G->world;
	}
	// localcmd("vr_mock_hand main; vr_mock_hand off\n");
	bi::localcmd (qstr::vr_mock_hand_main_vr_mock);
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_pdt_on = 0;
	G->vr_pdt_on = 0.0f;
	// cvar_set("vr_pd_test", "0");
	bi::cvar_set (qstr::vr_pd_test, qstr::n0);
	// };
}

// vr_playerdisarm_test.qc:56
void VR_PDT_Arm (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Arm);
	float h;
	int st, ternary;
	// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, VR_PDT_CLIP);
	qc::VRGiveEntWeapon (p, G->TRUE_, 4.0f, 0.0f, G->AID_LAVA_NAILS_);
	// VRGiveEntWeapon(p, cVR_OffHand, WID_FIST, 0, 0);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, 0.0f, 0.0f, 0.0f);
	// W_SetCurrentAmmoFor(cVR_MainHand);
	qc::W_SetCurrentAmmoFor (self, G->TRUE_);
	// VR_Scene_HoldGiven(p, cVR_MainHand); // (held with the mock's grip unpressed)
	qc::VR_Scene_HoldGiven (p, G->TRUE_);
	// p.health = 100;
	p.set (&qfields::health, 100.0f);
	// vr_pdt_dis0 = vr_pd_disarms;
	G->vr_pdt_dis0 = G->vr_pd_disarms;
	// vr_pdt_hits0 = vr_pd_hits;
	G->vr_pdt_hits0 = G->vr_pd_hits;
	// vr_pdt_warn0 = vr_pd_warns;
	G->vr_pdt_warn0 = G->vr_pd_warns;
	// for(float h = 0; h <= 1; h++) // (a fresh grip: no jolts kept from the case before)
	h = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(h <= 1.0f))
			break;
		// entity st = h == cVR_MainHand ? p.vr_pd_main : p.vr_pd_off;
		if (h == G->TRUE_)
		{
			ternary = E (p)->vr_pd_main.ofs ();
		}
		else
		{
			ternary = E (p)->vr_pd_off.ofs ();
		}
		st = ternary;
		// if(st)
		if (st)
		{
			// st.vr_pd_jolts = 0;
			Ent (st).set (&qfields::vr_pd_jolts, 0.0f);
			// st.vr_pd_jnew = 0;
			Ent (st).set (&qfields::vr_pd_jnew, 0.0f);
			// st.vr_pd_sum = 0;
			Ent (st).set (&qfields::vr_pd_sum, 0.0f);
		}
		// }
		h = h + 1.0f;
	}
	// };
}

// vr_playerdisarm_test.qc:79
Ent VR_PDT_Shooter (Str cls_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Shooter);
	// if(vr_pdt_shooter)
	if (G->vr_pdt_shooter)
	{
		// remove(vr_pdt_shooter);
		bi::remove (G->vr_pdt_shooter);
	}
	// vr_pdt_shooter = spawn();
	G->vr_pdt_shooter = Ent (bi::spawn ().ofs ());
	// vr_pdt_shooter.classname = cls;
	G->vr_pdt_shooter.set (&qfields::classname, cls_);
	// vr_pdt_shooter.flags = FL_MONSTER;
	G->vr_pdt_shooter.set (&qfields::flags, G->FL_MONSTER_);
	// vr_pdt_shooter.takedamage = DAMAGE_AIM;
	G->vr_pdt_shooter.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// vr_pdt_shooter.health = 100;
	G->vr_pdt_shooter.set (&qfields::health, 100.0f);
	// return vr_pdt_shooter;
	return G->vr_pdt_shooter;
}

// vr_playerdisarm_test.qc:96
void VR_PDT_Aim (Ent p, float xLow)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Aim);
	glm::vec3 mid, fwd, side, at, ternary;
	// VR_Parry_WeaponLine(p, cVR_MainHand);
	qc::VR_Parry_WeaponLine (p, G->TRUE_);
	// vector mid = vr_parry_butt + (vr_parry_end - vr_parry_butt) * 0.75; // (out ahead of your box: the laser's touch)
	mid = G->vr_parry_butt + ((G->vr_parry_end - G->vr_parry_butt) * 0.75f);
	// vector fwd = vr_parry_end - vr_parry_butt;
	fwd = G->vr_parry_end - G->vr_parry_butt;
	// fwd_z = 0;
	fwd.z = 0.0f;
	// fwd = normalize(fwd);
	fwd = qbi::normalize (fwd);
	// side_x = fwd_y;
	side.x = fwd.y;
	// side_y = -fwd_x;
	side.y = 0.0f - fwd.x;
	// side_z = 0;
	side.z = 0.0f;
	// vector at = xLow ? p.origin : mid;
	if (xLow != 0.0f)
	{
		ternary = E (p)->origin;
	}
	else
	{
		ternary = mid;
	}
	at = ternary;
	// traceline(at, at + side * 200, TRUE, p); // (never inside a wall)
	bi::traceline (at, at + (side * 200.0f), G->TRUE_, p);
	// vr_pdt_from = trace_endpos - side * 8;
	G->vr_pdt_from = G->trace_endpos - (side * 8.0f);
	// vr_pdt_dir = normalize(at - vr_pdt_from);
	G->vr_pdt_dir = qbi::normalize (at - G->vr_pdt_from);
	// };
}

// vr_playerdisarm_test.qc:113
void VR_PDT_Blast (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Blast);
	int oldSelf;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = VR_PDT_Shooter("monster_army");
	G->self = qc::VR_PDT_Shooter (qstr::monster_army);
	// setorigin(self, vr_pdt_from);
	bi::setorigin (G->self, G->vr_pdt_from);
	// FireBulletsImpl(6, vr_pdt_dir, '0 0 0', vr_pdt_from, 2048, FALSE);
	qc::FireBulletsImpl (6.0f, G->vr_pdt_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->vr_pdt_from, 2048.0f, G->cVR_OffHand);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_playerdisarm_test.qc:123
void VR_PDT_Laser (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Laser);
	int oldSelf;
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = VR_PDT_Shooter("monster_enforcer");
	G->self = qc::VR_PDT_Shooter (qstr::monster_enforcer);
	// setorigin(self, vr_pdt_from);
	bi::setorigin (G->self, G->vr_pdt_from);
	// vr_pdt_laser = LaunchLaser(vr_pdt_from, vr_pdt_dir);
	G->vr_pdt_laser = qc::LaunchLaser (game::self (), G->vr_pdt_from, G->vr_pdt_dir);
	// vr_pdt_laser.velocity = vr_pdt_dir * 600; // (straight at it: no aim cone)
	G->vr_pdt_laser.set (&qfields::velocity, G->vr_pdt_dir * 600.0f);
	// self = oldSelf;
	G->self = Ent (oldSelf);
	// };
}

// vr_playerdisarm_test.qc:133
void VR_PDT_Run (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Run);
	float t6 = F (77506); // (read before written on a path: the VM's slot)
	float t9 = F (77509); // (read before written on a path: the VM's slot)
	float t14 = F (77514); // (read before written on a path: the VM's slot)
	float t16 = F (87515); // (read before written on a path: the VM's slot)
	float t0, t2, t12;
	int t4 = I (77504); // (read before written on a path: the VM's slot)
	// vr_pdt_n = vr_pdt_n + 1;
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	// if(vr_pdt_s == 0)
	if (G->vr_pdt_s == 0.0f)
	{
		// VR_PDT_Arm(p);
		qc::VR_PDT_Arm (game::self (), p);
		// VR_PDT_To(1, VR_PDT_POSE_FRAMES);
		qc::VR_PDT_To (1.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// return;
		return;
	}
	// if(vr_pdt_s == 1)
	if (G->vr_pdt_s == 1.0f)
	{
		// VR_Test_Check(VR_Parry_WeaponLine(p, cVR_MainHand), "the shotgun held out in the main hand: its line");
		qc::VR_Test_Check (qc::VR_Parry_WeaponLine (p, G->TRUE_), qstr::the_shotgun_held_out_in_the);
		// VR_PDT_Aim(p, FALSE);
		qc::VR_PDT_Aim (p, G->cVR_OffHand);
		// VR_PDT_Blast(p);
		qc::VR_PDT_Blast (p);
		// VR_Test_Check(vr_pd_hits > vr_pdt_hits0, sprintf("a blast across the gun: hits counted on it (%g)", vr_pd_hits - vr_pdt_hits0));
		t0 = G->vr_pd_hits > G->vr_pdt_hits0;
		bi::sprintf (qstr::a_blast_across_the_gun_hits, G->vr_pd_hits - G->vr_pdt_hits0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_PDT_To(2, 2); // (the roll: the next PlayerPostThink)
		qc::VR_PDT_To (2.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_pdt_s == 2)
	if (G->vr_pdt_s == 2.0f)
	{
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 + 1 && vr_pd_last_hand == cVR_MainHand && vr_pd_warns == vr_pdt_warn0,
		t0 = (G->vr_pd_disarms == (G->vr_pdt_dis0 + 1.0f)) && (G->vr_pd_last_hand == G->TRUE_);
		t0 = t0 && (G->vr_pd_warns == G->vr_pdt_warn0);
		// vr_pd_disarms - vr_pdt_dis0, vr_pd_warns - vr_pdt_warn0));
		bi::sprintf (qstr::a_full_blast_across_the_gun, G->vr_pd_disarms - G->vr_pdt_dis0, G->vr_pd_warns - G->vr_pdt_warn0);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(VRIsHandWeaponless(p, cVR_MainHand), "the main hand empty");
		t0 = E (p)->weapon;
		qc::VR_Test_Check (float ((t0 + (E (p)->weapon2 * 0.0f)) == 0.0f), qstr::the_main_hand_empty);
		// VR_Test_Check(vr_pd_sounds == vr_pd_disarms, sprintf("its sounds started (the clang, the sting): %g of %g disarms",
		t2 = G->vr_pd_sounds == G->vr_pd_disarms;
		// vr_pd_sounds, vr_pd_disarms));
		bi::sprintf (qstr::its_sounds_started_the_clang_the, G->vr_pd_sounds, G->vr_pd_disarms);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// vr_pdt_drop = vr_wpn_dropped;
		G->vr_pdt_drop = G->vr_wpn_dropped;
		// VR_Test_Check(vr_pdt_drop != world && vr_pdt_drop.classname == "thrown_weapon" && vr_pdt_drop.weapon == WID_SHOTGUN &&
		t2 = G->vr_pdt_drop != G->world;
		if (QI (t2))
		{
			t4 = QI (QCPP_SEQ (E (G->vr_pdt_drop)->classname, qstr::thrown_weapon));
		}
		t2 = t2 && QF (t4);
		if (QI (t2))
		{
			t4 = QI (E (G->vr_pdt_drop)->weapon == 4.0f);
		}
		t2 = t2 && QF (t4);
		if (QI (t2))
		{
			// vr_pdt_drop.handtouch == wpnthrow_handtouch,
			t4 = QI (E (G->vr_pdt_drop)->handtouch == G->wpnthrow_handtouch);
		}
		t2 = t2 && QF (t4);
		// sprintf("dropped as a world weapon you can take: %s, weapon %g", vr_pdt_drop.classname, vr_pdt_drop.weapon));
		bi::sprintf (qstr::dropped_as_a_world_weapon_you, E (G->vr_pdt_drop)->classname.bits (), E (G->vr_pdt_drop)->weapon);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(vr_pdt_drop.weaponinst.wi_clip == VR_PDT_CLIP,
		t2 = E (E (G->vr_pdt_drop)->weaponinst)->wi_clip == G->AID_LAVA_NAILS_;
		// sprintf("its clip kept: %g (was %g)", vr_pdt_drop.weaponinst.wi_clip, VR_PDT_CLIP));
		bi::sprintf (qstr::its_clip_kept_g_was_g, E (E (G->vr_pdt_drop)->weaponinst)->wi_clip, G->AID_LAVA_NAILS_);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_PDT_To(3, 0);
		qc::VR_PDT_To (3.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_pdt_s == 3)
	if (G->vr_pdt_s == 3.0f)
	{
		// if(vr_pdt_drop == world || vlen(vr_pdt_drop.velocity) > 1)
		t2 = G->vr_pdt_drop == G->world;
		if (!QI (t2))
		{
			t4 = QI (qbi::vlen (E (G->vr_pdt_drop)->velocity) > 1.0f);
		}
		if (t2 || QF (t4))
		{
			// vr_pdt_n = 0;
			G->vr_pdt_n = 0.0f;
			// return;
			return;
		}
		// if(vr_pdt_n < 10)
		if (G->vr_pdt_n < 10.0f)
		{
			// return;
			return;
		}
		// traceline(vr_pdt_drop.origin, vr_pdt_drop.origin - '0 0 32', TRUE, vr_pdt_drop);
		bi::traceline (E (G->vr_pdt_drop)->origin,
		               E (G->vr_pdt_drop)->origin - glm::vec3 (0.0f, 0.0f, 32.0f),
		               G->TRUE_,
		               G->vr_pdt_drop);
		// VR_Test_Check(trace_fraction < 1 && vr_pdt_drop.origin_z - trace_endpos_z < 16 && vr_pdt_drop.origin_z < p.origin_z,
		t2 = G->trace_fraction < 1.0f;
		if (QI (t2))
		{
			t4 = QI ((E (G->vr_pdt_drop)->origin.z - G->trace_endpos.z) < 16.0f);
		}
		t2 = t2 && QF (t4);
		if (QI (t2))
		{
			t4 = QI (E (G->vr_pdt_drop)->origin.z < E (p)->origin.z);
		}
		t2 = t2 && QF (t4);
		// sprintf("it lies on the floor: %.1f units over it (you at %.1f, it at %.1f)", vr_pdt_drop.origin_z - trace_endpos_z,
		// p.origin_z, vr_pdt_drop.origin_z));
		bi::sprintf (qstr::it_lies_on_the_floor_1f,
		             E (G->vr_pdt_drop)->origin.z - G->trace_endpos.z,
		             E (p)->origin.z,
		             E (G->vr_pdt_drop)->origin.z);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// remove(vr_pdt_drop);
		bi::remove (G->vr_pdt_drop);
		// vr_pdt_drop = world;
		G->vr_pdt_drop = G->world;
		// VR_PDT_Arm(p);
		qc::VR_PDT_Arm (game::self (), p);
		// VR_PDT_To(4, VR_PDT_POSE_FRAMES);
		qc::VR_PDT_To (4.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// return;
		return;
	}
	// if(vr_pdt_s == 4)
	if (G->vr_pdt_s == 4.0f)
	{
		// VR_PDT_Aim(p, TRUE);
		qc::VR_PDT_Aim (p, G->TRUE_);
		// VR_PDT_Blast(p);
		qc::VR_PDT_Blast (p);
		// VR_PDT_To(5, 2);
		qc::VR_PDT_To (5.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_pdt_s == 5)
	if (G->vr_pdt_s == 5.0f)
	{
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 && vr_pd_hits == vr_pdt_hits0 && !VRIsHandWeaponless(p, cVR_MainHand),
		t2 = (G->vr_pd_disarms == G->vr_pdt_dis0) && (G->vr_pd_hits == G->vr_pdt_hits0);
		if (QI (t2))
		{
			t4 = QI (E (p)->weapon);
			t6 = !((QF (t4) + (E (p)->weapon2 * 0.0f)) == 0.0f);
		}
		t2 = t2 && t6;
		// sprintf("a blast across the body: no hit on the gun (%g), not disarmed (%g)", vr_pd_hits - vr_pdt_hits0,
		// vr_pd_disarms - vr_pdt_dis0));
		bi::sprintf (qstr::a_blast_across_the_body_no, G->vr_pd_hits - G->vr_pdt_hits0, G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_PDT_Arm(p);
		qc::VR_PDT_Arm (game::self (), p);
		// VR_PDT_Aim(p, FALSE);
		qc::VR_PDT_Aim (p, G->cVR_OffHand);
		// VR_PDT_Laser(p);
		qc::VR_PDT_Laser (p);
		// vr_pdt_case = 0;
		G->vr_pdt_case = 0.0f;
		// VR_PDT_To(6, 0);
		qc::VR_PDT_To (6.0f, 0.0f);
		// return;
		return;
	}
	// if(vr_pdt_s == 6)
	if (G->vr_pdt_s == 6.0f)
	{
		// if(vr_pd_disarms == vr_pdt_dis0 && vr_pdt_laser.solid == SOLID_BBOX && vr_pdt_laser.touch == Laser_Touch)
		t2 = G->vr_pd_disarms == G->vr_pdt_dis0;
		if (QI (t2))
		{
			t6 = E (G->vr_pdt_laser)->solid == G->VR_ATT_DAGGER_;
		}
		t2 = t2 && t6;
		if (QI (t2))
		{
			t6 = E (G->vr_pdt_laser)->touch == G->Laser_Touch;
		}
		if (t2 && t6)
		{
			// return; // (on its way: 200 units at 600 a second)
			return;
		}
		// if(vr_pdt_n < 2)
		if (G->vr_pdt_n < 2.0f)
		{
			// return; // (its jolt read: the next PlayerPostThink)
			return;
		}
		// if(vr_pdt_case == 0)
		if (G->vr_pdt_case == 0.0f)
		{
			// VR_Test_Check(vr_pd_warns == vr_pdt_warn0 + 1 && vr_pd_disarms == vr_pdt_dis0 && !VRIsHandWeaponless(p, cVR_MainHand),
			t2 = (G->vr_pd_warns == (G->vr_pdt_warn0 + 1.0f)) && (G->vr_pd_disarms == G->vr_pdt_dis0);
			if (QI (t2))
			{
				t6 = E (p)->weapon;
				t9 = !((t6 + (E (p)->weapon2 * 0.0f)) == 0.0f);
			}
			t2 = t2 && t9;
			// vr_pd_warns - vr_pdt_warn0, vr_pd_disarms - vr_pdt_dis0));
			bi::sprintf (qstr::an_enforcer_s_laser_across_the,
			             G->vr_pd_warns - G->vr_pdt_warn0,
			             G->vr_pd_disarms - G->vr_pdt_dis0);
			qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
			// vr_pdt_case = 1;
			G->vr_pdt_case = 1.0f;
			// VR_PDT_Aim(p, FALSE);
			qc::VR_PDT_Aim (p, G->cVR_OffHand);
			// VR_PDT_Laser(p);
			qc::VR_PDT_Laser (p);
			// VR_PDT_To(6, 0);
			qc::VR_PDT_To (6.0f, 0.0f);
			// return;
			return;
		}
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 + 1 && VRIsHandWeaponless(p, cVR_MainHand),
		t2 = G->vr_pd_disarms == (G->vr_pdt_dis0 + 1.0f);
		if (QI (t2))
		{
			t9 = E (p)->weapon;
			t14 = (t9 + (E (p)->weapon2 * 0.0f)) == 0.0f;
		}
		t2 = t2 && t14;
		// sprintf("a second laser within the window: knocked out (%g)", vr_pd_disarms - vr_pdt_dis0));
		bi::sprintf (qstr::a_second_laser_within_the_window, G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// if(vr_wpn_dropped != world)
		if (G->vr_wpn_dropped != G->world)
		{
			// remove(vr_wpn_dropped);
			bi::remove (G->vr_wpn_dropped);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
		}
		// VR_PDT_Arm(p);
		qc::VR_PDT_Arm (game::self (), p);
		// localcmd("reset vr_player_disarm\n"); // its default: off in 1.1 (checked in state 7)
		bi::localcmd (qstr::reset_vr_player_disarm_nl);
		// VR_PDT_To(7, VR_PDT_POSE_FRAMES);
		qc::VR_PDT_To (7.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// return;
		return;
	}
	// if(vr_pdt_s == 7)
	if (G->vr_pdt_s == 7.0f)
	{
		// VR_Test_Check(!cvar_hget(cvarh_vr_player_disarm), "vr_player_disarm defaults to 0 (off in 1.1)");
		qc::VR_Test_Check (float (!qbi::cvar_hget (G->cvarh_vr_player_disarm)), qstr::vr_player_disarm_defaults_to_0);
		// VR_PDT_Aim(p, FALSE);
		qc::VR_PDT_Aim (p, G->cVR_OffHand);
		// VR_PDT_Blast(p);
		qc::VR_PDT_Blast (p);
		// VR_PDT_To(8, 2);
		qc::VR_PDT_To (8.0f, 2.0f);
		// return;
		return;
	}
	// if(vr_pdt_s == 8)
	if (G->vr_pdt_s == 8.0f)
	{
		// VR_Test_Check(vr_pd_disarms == vr_pdt_dis0 && vr_pd_hits == vr_pdt_hits0 && !VRIsHandWeaponless(p, cVR_MainHand),
		t2 = (G->vr_pd_disarms == G->vr_pdt_dis0) && (G->vr_pd_hits == G->vr_pdt_hits0);
		if (QI (t2))
		{
			t12 = E (p)->weapon;
			t16 = !((t12 + (E (p)->weapon2 * 0.0f)) == 0.0f);
		}
		t2 = t2 && t16;
		// sprintf("vr_player_disarm 0 (the default): a blast across the gun does nothing (%g hits, %g disarms)", vr_pd_hits - vr_pdt_hits0,
		// vr_pd_disarms - vr_pdt_dis0));
		bi::sprintf (qstr::vr_player_disarm_0_the_default, G->vr_pd_hits - G->vr_pdt_hits0, G->vr_pd_disarms - G->vr_pdt_dis0);
		qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
		// VR_PDT_End();
		qc::VR_PDT_End ();
	}
	// };
}

// vr_playerdisarm_test.qc:278
Ent VR_PDT_Grunt (float wid, float wid2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Grunt);
	int p, oldself, g_;
	glm::vec3 fw, at;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * 70, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * 70.0f), G->TRUE_, Ent (p));
	// vector at = trace_endpos - fw * 16;
	at = G->trace_endpos - (fw * 16.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 680017, F (OFS_RETURN));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// self.weapon2 = wid2;
	game::self ().set (&qfields::weapon2, wid2);
	// VR_AM_Spawn(VR_AM_GRUNT);
	qc::VR_AM_Spawn (G->cVR_OffHand);
	// entity g = self;
	g_ = G->self.ofs ();
	// if(g.think == walkmonster_start_go)
	if (E (g_)->think == G->walkmonster_start_go)
	{
		// walkmonster_start_go();
		qc::walkmonster_start_go ();
	}
	// g.enemy = p;
	Ent (g_).set (&qfields::enemy, Ent (p));
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_playerdisarm_test.qc:305
void VR_PDT_Melee (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Melee);
	float t1 = F (77511); // (read before written on a path: the VM's slot)
	float ternary, ternary_77501, blows, held, ended, rolls, dis, t0, t2, t4;
	int g_, what, ternary_77509;
	// vr_pdt_n = vr_pdt_n + 1;
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	// if(vr_pdt_s == 0)
	if (G->vr_pdt_s == 0.0f)
	{
		// VR_PDT_Arm(p);
		qc::VR_PDT_Arm (game::self (), p);
		// p.health = 1000;
		p.set (&qfields::health, 1000.0f);
		// vr_pdt_hurt = 0;
		G->vr_pdt_hurt = 0.0f;
		// vr_pdt_g = VR_PDT_Grunt(vr_pdt_case == 0 ? WID_SHOTGUN : WID_AXE, vr_pdt_case == 0 ? WID_AXE : 0);
		if (G->vr_pdt_case == 0.0f)
		{
			ternary = 4.0f;
		}
		else
		{
			ternary = 2.0f;
		}
		if (G->vr_pdt_case == 0.0f)
		{
			ternary_77501 = 2.0f;
		}
		else
		{
			ternary_77501 = 0.0f;
		}
		G->vr_pdt_g = qc::VR_PDT_Grunt (ternary, ternary_77501);
		// vr_pdt_h0 = vr_drp_held_n;
		G->vr_pdt_h0 = G->vr_drp_held_n;
		// vr_pdt_hd0 = vr_drp_held_done;
		G->vr_pdt_hd0 = G->vr_drp_held_done;
		// vr_pdt_pr0 = vr_drp_parries;
		G->vr_pdt_pr0 = G->vr_drp_parries;
		// vr_pdt_rolls0 = vr_pd_rolls;
		G->vr_pdt_rolls0 = G->vr_pd_rolls;
		// vr_pdt_strikes0 = vr_pdt_g.vr_ag_strikes;
		G->vr_pdt_strikes0 = E (G->vr_pdt_g)->vr_ag_strikes;
		// VR_Test_Check(vr_pdt_case == 1 || (vr_pdt_g.vr_ag_gunaxe && vr_pdt_g.vr_ag_wid == WID_SHOTGUN && vr_pdt_g.vr_ag_wid2 == WID_AXE),
		t0 = G->vr_pdt_case == 1.0f;
		if (!QI (t0))
		{
			t1 = E (G->vr_pdt_g)->vr_ag_gunaxe;
			t2 = t1 != 0.0f;
			if (QI (t2))
			{
				t2 = E (G->vr_pdt_g)->vr_ag_wid == 4.0f;
			}
			t1 = (t1 && t2) && E (G->vr_pdt_g)->vr_ag_wid2 == 2.0f;
		}
		t0 = t0 || t1;
		// vr_pdt_g.vr_ag_gunaxe));
		bi::sprintf (qstr::case_g_spawned_holding_g_and,
		             G->vr_pdt_case,
		             E (G->vr_pdt_g)->vr_ag_wid,
		             E (G->vr_pdt_g)->vr_ag_wid2,
		             E (G->vr_pdt_g)->vr_ag_gunaxe);
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_PDT_To(1, 0);
		qc::VR_PDT_To (1.0f, 0.0f);
		// return;
		return;
	}
	// if(p.health < 1000)
	if (E (p)->health < 1000.0f)
	{
		// vr_pdt_hurt = vr_pdt_hurt + 1000 - p.health;
		G->vr_pdt_hurt = (G->vr_pdt_hurt + 1000.0f) - E (p)->health;
		// p.health = 1000;
		p.set (&qfields::health, 1000.0f);
	}
	// if(VRIsHandWeaponless(p, cVR_MainHand))
	t0 = E (p)->weapon;
	t4 = (t0 + (E (p)->weapon2 * 0.0f)) == 0.0f;
	if (t4 != 0.0f)
	{
		// if(vr_wpn_dropped != world)
		if (G->vr_wpn_dropped != G->world)
		{
			// remove(vr_wpn_dropped);
			bi::remove (G->vr_wpn_dropped);
			// vr_wpn_dropped = world;
			G->vr_wpn_dropped = G->world;
		}
		// VRGiveEntWeapon(p, cVR_MainHand, WID_SHOTGUN, 0, VR_PDT_CLIP);
		qc::VRGiveEntWeapon (p, G->TRUE_, 4.0f, 0.0f, G->AID_LAVA_NAILS_);
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), G->TRUE_);
		// VR_Scene_HoldGiven(p, cVR_MainHand);
		qc::VR_Scene_HoldGiven (p, G->TRUE_);
	}
	// entity g = vr_pdt_g;
	g_ = G->vr_pdt_g.ofs ();
	// g.health = max(g.health, 500); // (your parries' staggers never kill it)
	F (OFS_RETURN) = qbi::max_ (E (g_)->health, 500.0f);
	Ent (g_).set (&qfields::health, F (OFS_RETURN));
	// float blows = g.vr_ag_strikes - vr_pdt_strikes0;
	blows = E (g_)->vr_ag_strikes - G->vr_pdt_strikes0;
	// if(blows < 4 || g.vr_drp_pend > 0)
	if (blows < 4.0f || E (g_)->vr_drp_pend > 0.0f)
	{
		// return;
		return;
	}
	// float held = vr_drp_held_n - vr_pdt_h0;
	held = G->vr_drp_held_n - G->vr_pdt_h0;
	// float ended = vr_drp_held_done - vr_pdt_hd0;
	ended = G->vr_drp_held_done - G->vr_pdt_hd0;
	// float rolls = vr_pd_rolls - vr_pdt_rolls0;
	rolls = G->vr_pd_rolls - G->vr_pdt_rolls0;
	// float dis = vr_pd_disarms - vr_pdt_dis0;
	dis = G->vr_pd_disarms - G->vr_pdt_dis0;
	// string what = vr_pdt_case == 0 ? "gun and axe" : "axe only";
	if (G->vr_pdt_case == 0.0f)
	{
		ternary_77509 = qstr::gun_and_axe.id ();
	}
	else
	{
		ternary_77509 = qstr::axe_only.id ();
	}
	what = ternary_77509;
	// VR_Test_Check(held == ended, sprintf("%s: %g blows; every one held back for your weapon near its way ended (%g of %g)", what,
	t2 = held == ended;
	// blows, ended, held));
	bi::sprintf (qstr::s_g_blows_every_one_held, what, blows, ended, held);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(vr_pdt_hurt > 0, sprintf("%s: the blows that landed hurt you (%g damage; %g parried)", what, vr_pdt_hurt,
	t2 = G->vr_pdt_hurt > 0.0f;
	// vr_drp_parries - vr_pdt_pr0));
	bi::sprintf (qstr::s_the_blows_that_landed_hurt, what, G->vr_pdt_hurt, G->vr_drp_parries - G->vr_pdt_pr0);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(rolls > 0 && dis == rolls, sprintf("%s: blows landing on your weapon jolted it (%g warnings), the jolts "
	t2 = (rolls > 0.0f) && (dis == rolls);
	// "reached knocked it out each time at a certain chance (%g of %g)", what, vr_pd_warns - vr_pdt_warn0, dis, rolls));
	bi::sprintf (qstr::s_blows_landing_on_your_weapon, what, G->vr_pd_warns - G->vr_pdt_warn0, dis, rolls);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// remove(g.vr_ag_prop);
	bi::remove (E (g_)->vr_ag_prop);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// remove(g.vr_ag_prop2);
		bi::remove (E (g_)->vr_ag_prop2);
	}
	// remove(g);
	bi::remove (Ent (g_));
	// vr_pdt_g = world;
	G->vr_pdt_g = G->world;
	// vr_pdt_case = vr_pdt_case + 1;
	G->vr_pdt_case = G->vr_pdt_case + 1.0f;
	// if(vr_pdt_case < 2)
	if (G->vr_pdt_case < 2.0f)
	{
		// VR_PDT_To(0, VR_PDT_POSE_FRAMES);
		qc::VR_PDT_To (0.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// return;
		return;
	}
	// cvar_set("vr_agrunt_vol_blow", ftos(vr_pdt_volblow));
	bi::cvar_set (qstr::vr_agrunt_vol_blow, Str (QI (bi::ftos (G->vr_pdt_volblow).bits ())));
	// VR_PDT_End();
	qc::VR_PDT_End ();
	// };
}

// vr_playerdisarm_test.qc:390
Str VR_PDT_RuleBlow (Ent p, float k)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_RuleBlow);
	float dmg, onW, line, ag, ternary_77509;
	int cls_, name, ternary, by;
	// string cls = "monster_knight";
	cls_ = qstr::monster_knight.id ();
	// float dmg = 5;
	dmg = 5.0f;
	// float onW = TRUE;
	onW = G->TRUE_;
	// float line = TRUE;
	line = G->TRUE_;
	// float ag = FALSE;
	ag = 0.0f;
	// string name = "a light blade blow (5) on your weapon";
	name = qstr::a_light_blade_blow_5_on.id ();
	// if(k == 1) { name = "a second one within the window"; }
	if (k == 1.0f)
	{
		name = qstr::a_second_one_within_the_window.id ();
	}
	// if(k == 2) { dmg = 20; name = "a heavy blade blow (20) on your weapon"; }
	if (k == 2.0f)
	{
		dmg = 20.0f;
		name = qstr::a_heavy_blade_blow_20_on.id ();
	}
	// if(k == 3 || k == 4)
	if ((k == 3.0f) || (k == 4.0f))
	{
		// cls = "monster_army";
		cls_ = qstr::monster_army.id ();
		// ag = TRUE;
		ag = G->TRUE_;
		// onW = FALSE;
		onW = G->cVR_OffHand;
		// line = FALSE;
		line = G->cVR_OffHand;
		// name = k == 3 ? "an armed humanoid's fist (5) on your body" : "its fist again after the window (0.25 s)";
		if (k == 3.0f)
		{
			ternary = qstr::an_armed_humanoid_s_fist_5.id ();
		}
		else
		{
			ternary = qstr::its_fist_again_after_the_window.id ();
		}
		name = ternary;
	}
	// if(k == 5) { cls = "monster_dog"; dmg = 8; onW = FALSE; line = FALSE; name = "a dog's bite (8) on your body"; }
	if (k == 5.0f)
	{
		cls_ = qstr::monster_dog.id ();
		dmg = 8.0f;
		onW = G->cVR_OffHand;
		line = G->cVR_OffHand;
		name = qstr::a_dog_s_bite_8_on.id ();
	}
	// if(k == 6) { dmg = 8; onW = FALSE; name = "a blade blow (8) on your body, not your weapon"; }
	if (k == 6.0f)
	{
		dmg = 8.0f;
		onW = G->cVR_OffHand;
		name = qstr::a_blade_blow_8_on_your.id ();
	}
	// if(k == 7) { cls = "monster_shambler"; dmg = 20; onW = FALSE; line = FALSE; name = "a heavy claw (20) on your body"; }
	if (k == 7.0f)
	{
		cls_ = qstr::monster_shambler.id ();
		dmg = 20.0f;
		onW = G->cVR_OffHand;
		line = G->cVR_OffHand;
		name = qstr::a_heavy_claw_20_on_your.id ();
	}
	// if(k == 8) { dmg = 20; name = "vr_player_disarm 0: a heavy blade blow on your weapon"; }
	if (k == 8.0f)
	{
		dmg = 20.0f;
		name = qstr::vr_player_disarm_0_a_heavy.id ();
	}
	// if(k == 9) { name = "vr_player_disarm_jolts 1: a light blade blow on your weapon"; }
	if (k == 9.0f)
	{
		name = qstr::vr_player_disarm_jolts_1_a.id ();
	}
	// if(k == 8) { cvar_set("vr_player_disarm", "0"); }
	if (k == 8.0f)
	{
		bi::cvar_set (qstr::vr_player_disarm, qstr::n0);
	}
	// if(k == 9) { cvar_set("vr_player_disarm_jolts", "1"); }
	if (k == 9.0f)
	{
		bi::cvar_set (qstr::vr_player_disarm_jolts, qstr::n1);
	}
	// entity by = VR_PDT_Shooter(cls);
	by = qc::VR_PDT_Shooter (Str (cls_)).ofs ();
	// by.vr_ag = ag;
	Ent (by).set (&qfields::vr_ag, ag);
	// setorigin(by, p.origin + '40 0 0');
	bi::setorigin (Ent (by), E (p)->origin + glm::vec3 (40.0f, 0.0f, 0.0f));
	// vr_pdt_d0 = vr_pd_disarms;
	G->vr_pdt_d0 = G->vr_pd_disarms;
	// vr_pdt_w0 = vr_pd_warns;
	G->vr_pdt_w0 = G->vr_pd_warns;
	// vr_pdt_j0 = vr_pd_jolted;
	G->vr_pdt_j0 = G->vr_pd_jolted;
	// VR_PD_Blow(p, by, onW ? cVR_MainHand : -1, dmg, 0, line);
	if (onW != 0.0f)
	{
		ternary_77509 = G->TRUE_;
	}
	else
	{
		ternary_77509 = -1.0f;
	}
	qc::VR_PD_Blow (p, Ent (by), ternary_77509, dmg, 0.0f, line);
	// return name;
	return Str (name);
}

// vr_playerdisarm_test.qc:426
void VR_PDT_Rules (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_Rules);
	float k, ternary, d, w, j, held, wantD, wantW, wantJ, ternary_77509, ternary_77510, t0, t2, t4;
	int ternary_77511, ternary_77512;
	// vr_pdt_n = vr_pdt_n + 1;
	G->vr_pdt_n = G->vr_pdt_n + 1.0f;
	// float k = vr_pdt_k;
	k = G->vr_pdt_k;
	// if(vr_pdt_s == 0)
	if (G->vr_pdt_s == 0.0f)
	{
		// if(k != 1 && k != 4) // (those build on the case before)
		if ((k != 1.0f) && (k != 4.0f))
		{
			// VR_PDT_Arm(p);
			qc::VR_PDT_Arm (game::self (), p);
			// VR_PDT_To(1, VR_PDT_POSE_FRAMES);
			qc::VR_PDT_To (1.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
			// return;
			return;
		}
		// VR_PDT_To(1, k == 4 ? 30 : 0); // (case 4: the 0.25 s window over)
		if (k == 4.0f)
		{
			ternary = 30.0f;
		}
		else
		{
			ternary = 0.0f;
		}
		qc::VR_PDT_To (1.0f, ternary);
		// return;
		return;
	}
	// if(vr_pdt_s == 1)
	if (G->vr_pdt_s == 1.0f)
	{
		// vr_pdt_name = VR_PDT_RuleBlow(p, k);
		G->vr_pdt_name = qc::VR_PDT_RuleBlow (p, k);
		// VR_PDT_To(2, 2); // (its jolts read: the next PlayerPostThink)
		qc::VR_PDT_To (2.0f, 2.0f);
		// return;
		return;
	}
	// float d = vr_pd_disarms - vr_pdt_d0;
	d = G->vr_pd_disarms - G->vr_pdt_d0;
	// float w = vr_pd_warns - vr_pdt_w0;
	w = G->vr_pd_warns - G->vr_pdt_w0;
	// float j = vr_pd_jolted - vr_pdt_j0;
	j = G->vr_pd_jolted - G->vr_pdt_j0;
	// float held = !VRIsHandWeaponless(p, cVR_MainHand);
	t0 = E (p)->weapon;
	held = !((t0 + (E (p)->weapon2 * 0.0f)) == 0.0f);
	// float wantD = (k == 1 || k == 2 || k == 9);
	t2 = (k == 1.0f) || (k == 2.0f);
	wantD = t2 || (k == 9.0f);
	// float wantW = (k == 0 || k == 3 || k == 4 || k == 7);
	t2 = (k == 0.0f) || (k == 3.0f);
	t2 = t2 || (k == 4.0f);
	wantW = t2 || (k == 7.0f);
	// float wantJ = (k == 2) ? 2 : ((k == 5 || k == 6 || k == 8) ? 0 : 1);
	if (k == 2.0f)
	{
		ternary_77509 = 2.0f;
	}
	else
	{
		t2 = (k == 5.0f) || (k == 6.0f);
		if (t2 || (k == 8.0f))
		{
			ternary_77510 = 0.0f;
		}
		else
		{
			ternary_77510 = 1.0f;
		}
		ternary_77509 = ternary_77510;
	}
	wantJ = ternary_77509;
	// VR_Test_Check(d == wantD && w == wantW && j == wantJ && held == !wantD,
	t2 = (d == wantD) && (w == wantW);
	t4 = j == wantJ;
	t2 = (t2 && t4) && held == (!wantD);
	// wantD ? "knocked out" : (wantW ? "the warning, still held" : "nothing"), j, w, d, held));
	if (wantD != 0.0f)
	{
		ternary_77511 = qstr::knocked_out.id ();
	}
	else
	{
		if (wantW != 0.0f)
		{
			ternary_77512 = qstr::the_warning_still_held.id ();
		}
		else
		{
			ternary_77512 = qstr::nothing.id ();
		}
		ternary_77511 = ternary_77512;
	}
	bi::sprintf (qstr::s_s_jolts_g_warnings_g, G->vr_pdt_name, ternary_77511, j, w, d, held);
	qc::VR_Test_Check (t2, Str (QI (F (OFS_RETURN))));
	// if(k == 8) { cvar_set("vr_player_disarm", "1"); }
	if (k == 8.0f)
	{
		bi::cvar_set (qstr::vr_player_disarm, qstr::n1);
	}
	// if(k == 9) { cvar_set("vr_player_disarm_jolts", ftos(vr_pdt_jolts)); }
	if (k == 9.0f)
	{
		bi::cvar_set (qstr::vr_player_disarm_jolts, Str (QI (bi::ftos (G->vr_pdt_jolts).bits ())));
	}
	// if(vr_wpn_dropped != world && !held)
	if ((G->vr_wpn_dropped != G->world) && (!held))
	{
		// remove(vr_wpn_dropped);
		bi::remove (G->vr_wpn_dropped);
		// vr_wpn_dropped = world;
		G->vr_wpn_dropped = G->world;
	}
	// vr_pdt_k = k + 1;
	G->vr_pdt_k = k + 1.0f;
	// if(vr_pdt_k >= VR_PDT_RULES)
	if (G->vr_pdt_k >= G->MOVETYPE_BOUNCE_)
	{
		// VR_PDT_End();
		qc::VR_PDT_End ();
		// return;
		return;
	}
	// VR_PDT_To(0, 0);
	qc::VR_PDT_To (0.0f, 0.0f);
	// };
}

// vr_playerdisarm_test.qc:473
float VR_PDT_IsMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PDT_IsMelee);
	// float() VR_PDT_IsMelee = { return vr_pdt_on == 2; }; // (the melee test: vr_pd_test 2)
	return G->vr_pdt_on == 2.0f;
}

// vr_playerdisarm_test.qc:476
void VR_PlayerDisarmTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlayerDisarmTest_Frame);
	float ask, ternary, t0, t1, t2;
	int p, ternary_77502, oldSelf;
	glm::vec3 v0, v1;
	// float ask = cvar_hget(cvarh_vr_pd_test);
	ask = qbi::cvar_hget (G->cvarh_vr_pd_test);
	// if(!ask)
	if (!QI (ask))
	{
		// return;
		return;
	}
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// if(p == world)
	if (p == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(vr_pdt_on != ask)
	if (G->vr_pdt_on != ask)
	{
		// VR_Test_BeginFlags("pdtest", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::pdtest, G->TRUE_);
		// vr_pdt_on = ask;
		G->vr_pdt_on = ask;
		// vr_pdt_chance = cvar_hget(cvarh_vr_player_disarm_chance);
		G->vr_pdt_chance = qbi::cvar_hget (G->cvarh_vr_player_disarm_chance);
		// vr_pdt_pve = cvar_hget(cvarh_vr_player_disarm);
		G->vr_pdt_pve = qbi::cvar_hget (G->cvarh_vr_player_disarm);
		// vr_pdt_jolts = cvar_hget(cvarh_vr_player_disarm_jolts);
		G->vr_pdt_jolts = qbi::cvar_hget (G->cvarh_vr_player_disarm_jolts);
		// vr_pdt_window = cvar_hget(cvarh_vr_player_disarm_window);
		G->vr_pdt_window = qbi::cvar_hget (G->cvarh_vr_player_disarm_window);
		// vr_pdt_k = 0;
		G->vr_pdt_k = 0.0f;
		// if(vr_pdt_on == 3)
		if (G->vr_pdt_on == 3.0f)
		{
			// cvar_set("vr_player_disarm_window", "0.25"); // (case 4: the grip recovered after it)
			bi::cvar_set (qstr::vr_player_disarm_window, qstr::n0_25);
		}
		// cvar_set("vr_player_disarm", "1"); // (PvE: the grunts' and enforcers' shots and blows)
		bi::cvar_set (qstr::vr_player_disarm, qstr::n1);
		// cvar_set("vr_player_disarm_chance", "100"); // (certain)
		bi::cvar_set (qstr::vr_player_disarm_chance, qstr::n100);
		// localcmd(sprintf("%s\n", VR_PDT_POSE));
		bi::localcmd (bi::sprintf (qstr::s_nl, G->VR_PDT_POSE_));
		// VR_PDT_To(0, VR_PDT_POSE_FRAMES);
		qc::VR_PDT_To (0.0f, G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// vr_pdt_case = 0;
		G->vr_pdt_case = 0.0f;
		// vr_pdt_volblow = cvar_hget(cvarh_vr_agrunt_vol_blow);
		G->vr_pdt_volblow = qbi::cvar_hget (G->cvarh_vr_agrunt_vol_blow);
		// if(VR_PDT_IsMelee())
		t0 = qc::VR_PDT_IsMelee () != 0.0f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_vol_blow", "40");
			bi::cvar_set (qstr::vr_agrunt_vol_blow, qstr::n40);
			// The gun a blow knocks out of your hand can fly into the grunt and take its axe: no blows left to count.
			keptGruntDisarm = qvr::vr_agrunt_disarm.value;
			bi::cvar_set (Str::engine ("vr_agrunt_disarm"), Str::engine ("0"));
		}
		// if(vr_pdt_wait > 0)
	}
	if (G->vr_pdt_wait > 0.0f)
	{
		// vr_pdt_wait = vr_pdt_wait - 1;
		G->vr_pdt_wait = G->vr_pdt_wait - 1.0f;
		// return;
		return;
	}
	// if(time - vr_pdt_t0 > (VR_PDT_IsMelee() ? 25 : VR_PDT_GIVEUP)) // (test 2: four blows, each a swing's while)
	t0 = G->time - G->vr_pdt_t0;
	t1 = qc::VR_PDT_IsMelee () != 0.0f;
	if (QI (t1))
	{
		ternary = 25.0f;
	}
	else
	{
		ternary = G->QVR_HS_RIGHT_HIP_HOLSTER_;
	}
	if (t0 > ternary)
	{
		// VR_Test_Check(FALSE, sprintf("timed out: state %g, case %g, rule case %g%s", vr_pdt_s, vr_pdt_case, vr_pdt_k, !vr_pdt_g ? "" :
		if (!G->vr_pdt_g)
		{
			ternary_77502 = qstr::empty.id ();
			// vr_pdt_g.vr_ag_strikes - vr_pdt_strikes0, vr_drp_held_n - vr_pdt_h0, vr_drp_held_done - vr_pdt_hd0,
		}
		else
		{
			t0 = E (G->vr_pdt_g)->vr_ag_strikes - G->vr_pdt_strikes0;
			t1 = G->vr_drp_held_n - G->vr_pdt_h0;
			t2 = G->vr_drp_held_done - G->vr_pdt_hd0;
			// vr_pdt_g.vr_drp_pend, vr_pdt_g.vr_ag_act, vr_pdt_g.vr_ag_wid, vlen(vr_pdt_g.origin - VR_Player().origin))));
			v0 = E (G->vr_pdt_g)->origin;
			v1 = E (bi::find (G->world, fld::classname, qstr::player).ofs ())->origin;
			F (OFS_RETURN) = qbi::vlen (v0 - v1);
			ternary_77502 = bi::sprintf (qstr::blows_g_held_g_ended_g,
			                             t0,
			                             t1,
			                             t2,
			                             E (G->vr_pdt_g)->vr_drp_pend,
			                             E (G->vr_pdt_g)->vr_ag_act,
			                             E (G->vr_pdt_g)->vr_ag_wid,
			                             F (OFS_RETURN))
			                    .id ();
		}
		bi::sprintf (qstr::timed_out_state_g_case_g, G->vr_pdt_s, G->vr_pdt_case, G->vr_pdt_k, ternary_77502);
		qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
		// if(VR_PDT_IsMelee())
		t0 = qc::VR_PDT_IsMelee () != 0.0f;
		if (QI (t0))
		{
			// cvar_set("vr_agrunt_vol_blow", ftos(vr_pdt_volblow));
			bi::cvar_set (qstr::vr_agrunt_vol_blow, Str (QI (bi::ftos (G->vr_pdt_volblow).bits ())));
		}
		// VR_PDT_End();
		qc::VR_PDT_End ();
		// return;
		return;
	}
	// entity oldSelf = self;
	oldSelf = G->self.ofs ();
	// self = p; // (the hands' getters read self)
	G->self = Ent (p);
	// if(ask == 1) { VR_PDT_Run(p); }
	switch (qcpp_case (ask))
	{
		case 1:
			qc::VR_PDT_Run (Ent (p));
			// else if(ask == 2) { VR_PDT_Melee(p); }
			break;
		case 2:
			qc::VR_PDT_Melee (Ent (p));
			// else if(ask == 3) { VR_PDT_Rules(p); }
			break;
		case 3:
			qc::VR_PDT_Rules (Ent (p));
			// else { VR_PDT_End(); }
			break;
		default:
			qc::VR_PDT_End ();
			// self = oldSelf;
			break;
	}
	G->self = Ent (oldSelf);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_PDT_To ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_To (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_PDT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_End ();
	QCPP_DONEG ();
}
void VR_PDT_Arm ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Arm (game::self (), Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_Shooter ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PDT_Shooter (Str (I (OFS_PARM0))).ofs ();
}
void VR_PDT_Aim ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Aim (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_PDT_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Blast (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_Laser ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Laser (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_Run ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Run (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_Grunt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PDT_Grunt (F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_PDT_Melee ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Melee (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_RuleBlow ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_PDT_RuleBlow (Ent (I (OFS_PARM0)), F (OFS_PARM1)).id ();
}
void VR_PDT_Rules ()
{
	float* const qg = qcvm->globals;
	qc::VR_PDT_Rules (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_PDT_IsMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_PDT_IsMelee ();
}
void VR_PlayerDisarmTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_PlayerDisarmTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
