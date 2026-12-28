// vr_flaregun_test.cpp -- the game code of QuakeC's vr_flaregun_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/vr_flaregun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_radiuslist.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_flc_x = 46840;
constexpr int vr_flc_y = 47096;
constexpr int vr_flc_z = 47352;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int flags = 76;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_FLT_Check = 21682;
constexpr int VR_FLT_Next = 21683;
constexpr int VR_FLT_Trigger = 21684;
constexpr int VR_FLT_ClearFlares = 21685;
constexpr int VR_FLT_End = 21686;
constexpr int VR_FLT_Ahead = 21687;
constexpr int VR_FLT_FlareAt = 21688;
constexpr int VR_FLT_Give = 21689;
constexpr int VR_FLT_Scene = 21690;
constexpr int VR_FLC_List = 21691;
constexpr int VR_FLC_CrateUnder = 21692;
constexpr int VR_FLC_Tops = 21693;
constexpr int VR_FLC_Frame = 21694;
constexpr int VR_FLM_Frame = 21695;
constexpr int VR_FLT_Frame = 21696;
constexpr int VR_FlareGun_TestFrame = 21697;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_corpse_on_a_flare_lying {75511}; // "a corpse on a flare lying burning: on fire %g after %.2f s"
constexpr game::StrImm a_crate_struck_g_hits_on {75487}; // "a crate struck (%g hits): on fire %g"
constexpr game::StrImm a_different_plan {75473}; // "a different plan"
constexpr game::StrImm a_flare_into_a_corpse_ragdoll {75509}; // "a flare into a corpse (ragdoll %g): on fire %g (%g hits) ..."
constexpr game::StrImm a_grunt_struck_g_hits_health {75486}; // "a grunt struck (%g hits): health %g of 30, on fire %g"
constexpr game::StrImm a_spent_one_lying_about_depleted {75483}; // "a spent one lying about: depleted %g (no loot beam, no fo..."
constexpr game::StrImm an_armed_grunt_with_a_flare {75504}; // "an armed grunt with a flare gun first (%s), its %s stowed"
constexpr game::StrImm an_explosive_box_struck_g_hits {75488}; // "an explosive box struck (%g hits): set off %g (%s, health..."
constexpr game::StrImm at_the_top_of_its_climb {75498}; // "at the top of its climb, drifting: skin %g"
constexpr game::StrImm attack_nl {58719}; // "+attack\n"
constexpr game::StrImm attack_nl_2 {58720}; // "-attack\n"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm barrel {61311}; // "barrel"
constexpr game::StrImm both_hands {75302}; // "both hands"
constexpr game::StrImm burning_out_over_its_last_1 {75491}; // "burning out over its last 1.5 s: alpha %.2f at 1.0 s"
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm fail {53507}; // "FAIL"
constexpr game::StrImm first_plan {75469}; // "first plan"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm flarecrates_s_a_flare_gun_at {75453}; // "flarecrates: %s: a flare gun at %v (on a crate: %g)\n"
constexpr game::StrImm flarecrates_s_g_flare_guns_g {75454}; // "flarecrates: %s: %g flare guns, %g not on a crate, checks..."
constexpr game::StrImm flarecrates_s_s_g_g_g {75471}; // "flarecrates: %s: %s (%g, %g), %g on crates, %g not\n"
constexpr game::StrImm flaremuzzle {75447}; // "flaremuzzle"
constexpr game::StrImm flaretest {75448}; // "flaretest"
constexpr game::StrImm flaretest_a_flare_at_the_corpse {75508}; // "flaretest: a flare at the corpse (ragdoll %g, corpse %g, ..."
constexpr game::StrImm flaretest_a_flare_at_the_grunt {75485}; // "flaretest: a flare at the grunt at %v (you at %v), %g fra..."
constexpr game::StrImm flaretest_a_flare_at_the_wall {75489}; // "flaretest: a flare at the wall %.0f units away\n"
constexpr game::StrImm flaretest_a_flare_gun_in_s {75449}; // "flaretest: a flare gun in %s\n"
constexpr game::StrImm flaretest_a_flare_gun_in_the {75450}; // "flaretest: a flare gun in the right hip (loaded) and the ..."
constexpr game::StrImm flaretest_a_flare_lying_burning_at {75510}; // "flaretest: a flare lying burning at %v, the corpse's midd..."
constexpr game::StrImm flaretest_a_flare_up_at_0f {75496}; // "flaretest: a flare up at %.0f u/s (headroom %.0f)\n"
constexpr game::StrImm flaretest_no_player_nl {75512}; // "flaretest: no player\n"
constexpr game::StrImm flaretest_the_flares_scene_one_into {75451}; // "flaretest: the flares' scene: one into the wall ahead, on..."
constexpr game::StrImm flaretops {75464}; // "flaretops"
constexpr game::StrImm flaretops_laid_g_flare_guns_g {75463}; // "flaretops: laid %g flare guns (%g on barrels), %g crowbar..."
constexpr game::StrImm flaretops_weapon_g_at_v_on {75455}; // "flaretops: weapon %g at %v on no top\n"
constexpr game::StrImm flaretops_weapon_g_moved_from_g {75462}; // "flaretops: weapon %g moved from %g %g %g to %v\n"
constexpr game::StrImm g_flare_guns_on_barrels {75466}; // "%g flare guns on barrels"
constexpr game::StrImm g_moved {75468}; // "%g moved"
constexpr game::StrImm g_on_no_top {75467}; // "%g on no top"
constexpr game::StrImm its_two_flares_g_then_g {75505}; // "its two flares: %g then %g fired, skins %g then %g"
constexpr game::StrImm loaded_clip_g_its_counter_g {75479}; // "loaded: clip %g, its counter %g, skin %g"
constexpr game::StrImm misc_null_wav {54326}; // "misc/null.wav"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n20 {56126}; // "20"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n600 {56235}; // "600"
constexpr game::StrImm n8 {56223}; // "8"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm one_from_the_pool_s_first {75502}; // "one from the pool: %s first, its %s stowed"
constexpr game::StrImm one_with_a_flare_left_depleted {75484}; // "one with a flare left: depleted %g, skin %g"
constexpr game::StrImm out_after_2f_s_drifting_vr {75501}; // "out after %.2f s drifting (vr_flare_air_time 3; landed fi..."
constexpr game::StrImm out_after_2f_s_stuck_vr {75492}; // "out after %.2f s stuck (vr_flare_stick_time 2)"
constexpr game::StrImm pass {53506}; // "PASS"
constexpr game::StrImm planned_again {75470}; // "planned again"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_v_flaregun_mdl {54145}; // "progs/v_flaregun.mdl"
constexpr game::StrImm pulled_again_g_flares_want_2 {75481}; // "pulled again: %g flares (want 2), the second from barrel ..."
constexpr game::StrImm restart_nl {56537}; // "restart\n"
constexpr game::StrImm s_s_s_nl {53505}; // "%s: %s %s\n"
constexpr game::StrImm scale {58635}; // "scale"
constexpr game::StrImm settled_g_flare_guns_g_crowbars {75465}; // "settled: %g flare guns, %g crowbars"
constexpr game::StrImm sinking_1f_units_in_its_first {75500}; // "sinking: %.1f units in its first second (want 20)"
constexpr game::StrImm spent_clip_g_counter_g_skin {75482}; // "spent: clip %g, counter %g, skin %g (want 2)"
constexpr game::StrImm step_g_timed_out {60943}; // "step %g timed out"
constexpr game::StrImm stuck_in_the_wall_skin_g {75490}; // "stuck in the wall: skin %g, still %g"
constexpr game::StrImm temp1 {51115}; // "temp1"
constexpr game::StrImm the_air_flare_never_drifted_or {75503}; // "the air flare: never drifted or never out (state %g)"
constexpr game::StrImm the_first_flare_along_the_shot {75475}; // "the first flare along the shot line: %.3f degrees off"
constexpr game::StrImm the_first_flare_from_the_top {75474}; // "the first flare from the top barrel's muzzle: barrel %g, ..."
constexpr game::StrImm the_main_hand {58470}; // "the main hand"
constexpr game::StrImm the_same_plan {75472}; // "the same plan"
constexpr game::StrImm the_second_along_the_shot_line {75477}; // "the second along the shot line: %.3f degrees off"
constexpr game::StrImm the_second_from_the_bottom_barrel {75476}; // "the second from the bottom barrel's: barrel %g, %.3f unit..."
constexpr game::StrImm the_spent_flare_gun_thrown_away {75506}; // "the spent flare gun thrown away: %g (depleted %g, skin %g)"
constexpr game::StrImm the_trigger_held_0_4_s {75480}; // "the trigger held 0.4 s: %g flare (want 1), from barrel %g..."
constexpr game::StrImm the_wall_s_flare_never_stuck {75497}; // "the wall's flare: never stuck or never out"
constexpr game::StrImm then_its_own_s_in_its {75507}; // "then its own: %s in its hand"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm two_flares_fired_g {75478}; // "two flares fired (%g)"
constexpr game::StrImm vr_agrunt_dual_chance {51269}; // "vr_agrunt_dual_chance"
constexpr game::StrImm vr_agrunt_flaregun {51280}; // "vr_agrunt_flaregun"
constexpr game::StrImm vr_flare {58510}; // "vr_flare"
constexpr game::StrImm vr_flare_air_fall {52172}; // "vr_flare_air_fall"
constexpr game::StrImm vr_flare_air_time {52174}; // "vr_flare_air_time"
constexpr game::StrImm vr_flare_stick_time {52176}; // "vr_flare_stick_time"
constexpr game::StrImm vr_flare_test {52177}; // "vr_flare_test"
constexpr game::StrImm vr_mock_hand_main_0_15 {75306}; // "vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"
constexpr game::StrImm vr_weapon_grip_mode {53387}; // "vr_weapon_grip_mode"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


// vr_flaregun_test.qc:40
void VR_FLT_Check (float ok, Str what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Check);
	int ternary, ternary_77502;
	// VR_Test_Count(ok);
	qc::VR_Test_Count (ok);
	// dprint(sprintf("%s: %s %s\n", vr_flt_mode == 5 ? "flaremuzzle" : "flaretest", ok ? "PASS" : "FAIL", what));
	if (G->vr_flt_mode == 5.0f)
	{
		ternary = qstr::flaremuzzle.id ();
	}
	else
	{
		ternary = qstr::flaretest.id ();
	}
	if (ok != 0.0f)
	{
		ternary_77502 = qstr::pass.id ();
	}
	else
	{
		ternary_77502 = qstr::fail.id ();
	}
	bi::dprint (bi::sprintf (qstr::s_s_s_nl, ternary, ternary_77502, what));
	// };
}

// vr_flaregun_test.qc:45
void VR_FLT_Next ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Next);
	// void() VR_FLT_Next = { vr_flt_step++; vr_flt_frames = 0; };
	G->vr_flt_step = G->vr_flt_step + 1.0f;
	G->vr_flt_frames = 0.0f;
}

// vr_flaregun_test.qc:50
void VR_FLT_Trigger (float xOn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Trigger);
	float ternary;
	int ternary_77501;
	// xOn = xOn ? 1 : 0;
	if (xOn != 0.0f)
	{
		ternary = 1.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	xOn = ternary;
	// if(xOn != vr_flt_trigger)
	if (xOn != G->vr_flt_trigger)
	{
		// localcmd(xOn ? "+attack\n" : "-attack\n");
		if (xOn != 0.0f)
		{
			ternary_77501 = qstr::attack_nl.id ();
		}
		else
		{
			ternary_77501 = qstr::attack_nl_2.id ();
		}
		bi::localcmd (Str (ternary_77501));
		// vr_flt_trigger = xOn;
		G->vr_flt_trigger = xOn;
	}
	// };
}

// vr_flaregun_test.qc:61
void VR_FLT_ClearFlares ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_ClearFlares);
	int f, nx;
	// entity f = find(world, classname, "vr_flare");
	f = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
	// while(f)
	for (;;)
	{
		frame.loop ();
		if (!f)
			break;
		// entity nx = find(f, classname, "vr_flare");
		nx = bi::find (Ent (f), fld::classname, qstr::vr_flare).ofs ();
		// sound(f, CHAN_BODY, "misc/null.wav", 1, ATTN_IDLE);
		qc::sound (Ent (f), qk::CHAN_BODY, qstr::misc_null_wav, 1.0f, qk::ATTN_IDLE);
		// remove(f);
		bi::remove (Ent (f));
		// f = nx;
		f = nx;
	}
	// }
	// };
}

// vr_flaregun_test.qc:73
void VR_FLT_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_End);
	float t0;
	// VR_FLT_Trigger(0);
	qc::VR_FLT_Trigger (0.0f);
	// VR_FLT_ClearFlares();
	qc::VR_FLT_ClearFlares ();
	// VR_NPT_Freeze(FALSE);
	qc::VR_NPT_Freeze (0.0f);
	// cvar_set("vr_weapon_grip_mode", ftos(vr_flt_grip));
	bi::cvar_set (qstr::vr_weapon_grip_mode, Str (QI (bi::ftos (G->vr_flt_grip).bits ())));
	// cvar_set("vr_flare_stick_time", ftos(vr_flt_stick));
	bi::cvar_set (qstr::vr_flare_stick_time, Str (QI (bi::ftos (G->vr_flt_stick).bits ())));
	// cvar_set("vr_flare_air_time", ftos(vr_flt_air));
	bi::cvar_set (qstr::vr_flare_air_time, Str (QI (bi::ftos (G->vr_flt_air).bits ())));
	// cvar_set("vr_flare_air_fall", ftos(vr_flt_fall));
	bi::cvar_set (qstr::vr_flare_air_fall, Str (QI (bi::ftos (G->vr_flt_fall).bits ())));
	// cvar_set("vr_agrunt_flaregun", ftos(vr_flt_agfg));
	bi::cvar_set (qstr::vr_agrunt_flaregun, Str (QI (bi::ftos (G->vr_flt_agfg).bits ())));
	// cvar_set("vr_agrunt_dual_chance", ftos(vr_flt_dual));
	bi::cvar_set (qstr::vr_agrunt_dual_chance, Str (QI (bi::ftos (G->vr_flt_dual).bits ())));
	// if(!vr_flt_notarget) vr_flt_player.flags = vr_flt_player.flags - (vr_flt_player.flags & FL_NOTARGET);
	if (!QI (G->vr_flt_notarget))
	{
		t0 = E (G->vr_flt_player)->flags - (float)((int)E (G->vr_flt_player)->flags & (int)qk::FL_NOTARGET);
		G->vr_flt_player.set (&qfields::flags, t0);
	}
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// vr_flt_step = 0;
	G->vr_flt_step = 0.0f;
	// };
}

// vr_flaregun_test.qc:90
glm::vec3 VR_FLT_Ahead (float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Ahead);
	float ternary;
	int p;
	glm::vec3 at;
	// entity p = vr_flt_player;
	p = G->vr_flt_player.ofs ();
	// makevectors('0 1 0' * p.angles_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
	// traceline(p.origin, p.origin + v_forward * xDist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (G->v_forward * xDist), 1.0f, Ent (p));
	// vector at = trace_endpos - v_forward * (trace_fraction < 1 ? 32 : 0);
	if (G->trace_fraction < 1.0f)
	{
		ternary = 32.0f;
	}
	else
	{
		ternary = 0.0f;
	}
	at = G->trace_endpos - (G->v_forward * ternary);
	// traceline(at, at - '0 0 256', TRUE, p);
	bi::traceline (at, at - glm::vec3 (0.0f, 0.0f, 256.0f), 1.0f, Ent (p));
	// return trace_endpos;
	return G->trace_endpos;
}

// vr_flaregun_test.qc:101
Ent VR_FLT_FlareAt (glm::vec3 xAt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_FlareAt);
	int f;
	glm::vec3 dir, v0;
	// entity os = self;
	// self = vr_flt_player;
	{
		const SelfScope selfScope (G->vr_flt_player);
		// vector dir = normalize(xAt - vr_flt_player.origin);
		dir = qbi::normalize (xAt - E (G->vr_flt_player)->origin);
		// dir_z = 0;
		dir.z = 0.0f;
		// dir = normalize(dir);
		dir = qbi::normalize (dir);
		// entity f = VR_Flare_Launch(xAt - dir * 40, dir, cvar_hget(cvarh_vr_flaregun_speed), '0 0 0');
		v0 = xAt - (dir * 40.0f);
		f = qc::VR_Flare_Launch (game::self (), v0, dir, qbi::cvar_hget (G->cvarh_vr_flaregun_speed), glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		// self = os;
	}
	// return f;
	return Ent (f);
}

// vr_flaregun_test.qc:114
void VR_FLT_Give (float req)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Give);
	int p, ternary;
	// entity p = vr_flt_player;
	p = G->vr_flt_player.ofs ();
	// entity os = self;
	// self = p;
	const SelfScope selfScope {Ent (p)};
	// if(req == 2 || req == 3)
	if ((req == 2.0f) || (req == 3.0f))
	{
		// VRGiveEntWeapon(self, cVR_MainHand, WID_FLAREGUN, 0, VR_FlareGun_Barrels());
		F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
		qc::VRGiveEntWeapon (G->self, qk::cVR_MainHand, 30.0f, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
		// if(req == 3)
		if (req == 3.0f)
		{
			// VRGiveEntWeapon(self, cVR_OffHand, WID_FLAREGUN, 0, VR_FlareGun_Barrels());
			F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
			qc::VRGiveEntWeapon (G->self, qk::cVR_OffHand, 30.0f, 0.0f, F (OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_OffHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_OffHand);
		}
		// updateAmmoCounters();
		qc::updateAmmoCounters (game::self ());
		// dprint(sprintf("flaretest: a flare gun in %s\n", req == 3 ? "both hands" : "the main hand"));
		if (req == 3.0f)
		{
			ternary = qstr::both_hands.id ();
		}
		else
		{
			ternary = qstr::the_main_hand.id ();
		}
		bi::dprint (bi::sprintf (qstr::flaretest_a_flare_gun_in_s, ternary));
		// else
		// p.holsterweapon3 = WID_FLAREGUN;
	}
	else
	{
		Ent (p).set (&qfields::holsterweapon3, 30.0f);
		// p.holsterweaponflags3 = 0;
		Ent (p).set (&qfields::holsterweaponflags3, 0.0f);
		// p.holsterweaponinst3 = WeaponInst_Carried(WID_FLAREGUN, VR_FlareGun_Barrels(), 0);
		F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
		I (OFS_RETURN) = qc::WeaponInst_Carried (30.0f, F (OFS_RETURN), 0.0f).ofs ();
		Ent (p).set (&qfields::holsterweaponinst3, Ent (I (OFS_RETURN)));
		// p.holsterweaponmodel3 = WeaponIdToModel(WID_FLAREGUN, 0);
		Ent (p).set (&qfields::holsterweaponmodel3, qc::WeaponIdToModel (30.0f, 0.0f));
		// p.holsterweapon5 = WID_FLAREGUN;
		Ent (p).set (&qfields::holsterweapon5, 30.0f);
		// p.holsterweaponflags5 = 0;
		Ent (p).set (&qfields::holsterweaponflags5, 0.0f);
		// p.holsterweaponinst5 = WeaponInst_Carried(WID_FLAREGUN, 1, 0); // (one fired: skin 1)
		Ent (p).set (&qfields::holsterweaponinst5, qc::WeaponInst_Carried (30.0f, 1.0f, 0.0f));
		// p.holsterweaponmodel5 = WeaponIdToModel(WID_FLAREGUN, 0);
		Ent (p).set (&qfields::holsterweaponmodel5, qc::WeaponIdToModel (30.0f, 0.0f));
		// dprint("flaretest: a flare gun in the right hip (loaded) and the right upper holster (one fired)\n");
		bi::dprint (qstr::flaretest_a_flare_gun_in_the);
		// self = os;
	}
	// };
}

// vr_flaregun_test.qc:148
void VR_FLT_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Scene);
	int p, a;
	glm::vec3 eye, v0;
	// entity p = vr_flt_player;
	p = G->vr_flt_player.ofs ();
	// VR_FLT_Give(2);
	qc::VR_FLT_Give (2.0f);
	// cvar_set("vr_flare_stick_time", "600");
	bi::cvar_set (qstr::vr_flare_stick_time, qstr::n600);
	// cvar_set("vr_flare_air_time", "600");
	bi::cvar_set (qstr::vr_flare_air_time, qstr::n600);
	// cvar_set("vr_flare_air_fall", "1");
	bi::cvar_set (qstr::vr_flare_air_fall, qstr::n1);
	// entity os = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// makevectors('0 1 0' * p.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
		// vector eye = p.origin + '0 0 22';
		eye = E (p)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
		// traceline(eye, eye + v_forward * 600, TRUE, p);
		bi::traceline (eye, eye + (G->v_forward * 600.0f), 1.0f, Ent (p));
		// VR_Flare_Launch(trace_endpos - v_forward * 24, v_forward, 600, '0 0 0');                  // into the wall
		qc::VR_Flare_Launch (game::self (),
		                     G->trace_endpos - (G->v_forward * 24.0f),
		                     G->v_forward,
		                     600.0f,
		                     glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_Flare_Launch(p.origin + v_forward * 72 + '0 0 -10', '0 0 -1', 200, '0 0 0');              // onto the floor
		qc::VR_Flare_Launch (game::self (),
		                     (E (p)->origin + (G->v_forward * 72.0f)) + glm::vec3 (0.0f, 0.0f, -10.0f),
		                     glm::vec3 (0.0f, 0.0f, -1.0f),
		                     200.0f,
		                     glm::vec3 (0.0f, 0.0f, 0.0f));
		// entity a = VR_Flare_Launch(p.origin + v_forward * 160 + v_right * 48 + '0 0 90', '0 0 1', 10, '0 0 0');
		v0 = E (p)->origin + (G->v_forward * 160.0f);
		a = qc::VR_Flare_Launch (game::self (),
		                         (v0 + (G->v_right * 48.0f)) + glm::vec3 (0.0f, 0.0f, 90.0f),
		                         glm::vec3 (0.0f, 0.0f, 1.0f),
		                         10.0f,
		                         glm::vec3 (0.0f, 0.0f, 0.0f))
		        .ofs ();
		// VR_Flare_Drift(a);                                                                           // drifting above
		qc::VR_Flare_Drift (Ent (a));
		// self = os;
	}
	// dprint("flaretest: the flares' scene: one into the wall ahead, one on the floor, one drifting\n");
	bi::dprint (qstr::flaretest_the_flares_scene_one_into);
	// };
}

// vr_flaregun_test.qc:176
void VR_FLC_List (Str xWhen)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLC_List);
	float near_, t0, t2;
	int e, c;
	glm::vec3 d;
	// vr_flc_n = vr_flc_far = vr_flc_hash = 0;
	G->vr_flc_hash = 0.0f;
	G->vr_flc_far = 0.0f;
	G->vr_flc_n = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.weapon == WID_FLAREGUN)
		if (E (e)->weapon == 30.0f)
		{
			// vr_flc_n++;
			G->vr_flc_n = G->vr_flc_n + 1.0f;
			// vr_flc_hash = (vr_flc_hash * 7 + fabs(rint(e.origin_x)) + fabs(rint(e.origin_y)) * 3 + fabs(rint(e.origin_z)) * 5) % 999983;
			t0 = G->vr_flc_hash * 7.0f;
			t0 = t0 + qbi::fabs (qbi::rint (E (e)->origin.x));
			t2 = qbi::fabs (qbi::rint (E (e)->origin.y)) * 3.0f;
			t0 = t0 + t2;
			t2 = qbi::fabs (qbi::rint (E (e)->origin.z)) * 5.0f;
			G->vr_flc_hash = qc::mod (t0 + t2, 999983.0f);
			// float near = FALSE;
			near_ = 0.0f;
			// entity c = findradius(e.origin, 64);
			RadiusList inRange (E (e)->origin, 64.0f);
			c = inRange.next ();
			// while(c)
			for (;;)
			{
				frame.loop ();
				if (!c)
					break;
				// vector d = c.origin - e.origin;
				d = E (c)->origin - E (e)->origin;
				// d_z = 0;
				d.z = 0.0f;
				// if(VR_Crate_Is(c) && c.origin_z < e.origin_z && vlen(d) < 48) { near = TRUE; }
				t0 = qc::VR_Crate_Is (Ent (c));
				t2 = t0 != 0.0f;
				if (QI (t2))
				{
					t2 = E (c)->origin.z < E (e)->origin.z;
				}
				t0 = t0 && t2;
				if (QI (t0))
				{
					t2 = qbi::vlen (d) < 48.0f;
				}
				if (t0 && t2)
				{
					near_ = 1.0f;
				}
				// c = c.chain;
				c = inRange.next ();
			}
			// }
			// if(!near) { vr_flc_far++; }
			if (!QI (near_))
			{
				G->vr_flc_far = G->vr_flc_far + 1.0f;
			}
			// dprint(sprintf("flarecrates: %s: a flare gun at %v (on a crate: %g)\n", xWhen, e.origin, near));
			bi::dprint (bi::sprintf (qstr::flarecrates_s_a_flare_gun_at, xWhen, E (e)->origin, near_));
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// dprint(sprintf("flarecrates: %s: %g flare guns, %g not on a crate, checksum %g\n", xWhen, vr_flc_n, vr_flc_far, vr_flc_hash));
	bi::dprint (bi::sprintf (qstr::flarecrates_s_g_flare_guns_g, xWhen, G->vr_flc_n, G->vr_flc_far, G->vr_flc_hash));
	// };
}

// vr_flaregun_test.qc:214
Ent VR_FLC_CrateUnder (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLC_CrateUnder);
	float t0, t4;
	int c;
	glm::vec3 d;
	// entity c = findradius(e.origin, 64);
	RadiusList inRange (E (e)->origin, 64.0f);
	c = inRange.next ();
	// while(c)
	for (;;)
	{
		frame.loop ();
		if (!c)
			break;
		// vector d = e.origin - c.origin;
		d = E (e)->origin - E (c)->origin;
		// if(VR_Crate_Is(c) && fabs(d_x) <= c.maxs_x + 1 && fabs(d_y) <= c.maxs_y + 1 && d_z >= c.maxs_z - 1 && d_z <= c.maxs_z + 16)
		t0 = qc::VR_Crate_Is (Ent (c));
		t4 = t0 != 0.0f;
		if (QI (t4))
		{
			t4 = qbi::fabs (d.x) <= (E (c)->maxs.x + 1.0f);
		}
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = qbi::fabs (d.y) <= (E (c)->maxs.y + 1.0f);
		}
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = d.z >= (E (c)->maxs.z - 1.0f);
		}
		t0 = t0 && t4;
		if (QI (t0))
		{
			t4 = d.z <= (E (c)->maxs.z + 16.0f);
		}
		if (t0 && t4)
		{
			// return c;
			return Ent (c);
		}
		// c = c.chain;
		c = inRange.next ();
	}
	// }
	// return world;
	return G->world;
}

// vr_flaregun_test.qc:229
void VR_FLC_Tops (float xSettled)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLC_Tops);
	float t1 = F (77509); // (read before written on a path: the VM's slot)
	float i, guns, bars, barrelGuns, off, moved, t0;
	int e, c;
	// float i = 0, guns = 0, bars = 0, barrelGuns = 0, off = 0, moved = 0;
	i = 0.0f;
	guns = 0.0f;
	bars = 0.0f;
	barrelGuns = 0.0f;
	off = 0.0f;
	moved = 0.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e && (i < VR_FLC_ITEMS))
	for (;;)
	{
		frame.loop ();
		if (!(QF (e) && (i < qk::VR_FLC_ITEMS)))
			break;
		// if(e.weapon == WID_FLAREGUN || e.weapon == WID_CROWBAR)
		t0 = E (e)->weapon == 30.0f;
		if (!QI (t0))
		{
			t1 = E (e)->weapon == 17.0f;
		}
		if (t0 || t1)
		{
			// entity c = VR_FLC_CrateUnder(e);
			c = qc::VR_FLC_CrateUnder (Ent (e)).ofs ();
			// if(e.weapon == WID_CROWBAR)
			t0 = E (e)->weapon == 17.0f;
			if (QI (t0))
			{
				// bars++;
				bars = bars + 1.0f;
				// else
				// guns++;
			}
			else
			{
				guns = guns + 1.0f;
				// if(c && (strstrofs(c.model, "barrel", 0) >= 0))
				if (c)
				{
					t0 = bi::strstrofs (E (c)->model, qstr::barrel, 0.0f) >= 0.0f;
				}
				if (QF (c) && t0)
				{
					// barrelGuns++;
					barrelGuns = barrelGuns + 1.0f;
				}
				// if(!c)
			}
			if (!c)
			{
				// off++;
				off = off + 1.0f;
				// dprint(sprintf("flaretops: weapon %g at %v on no top\n", e.weapon, e.origin));
				bi::dprint (bi::sprintf (qstr::flaretops_weapon_g_at_v_on, E (e)->weapon, E (e)->origin));
			}
			// if(!xSettled)
			if (!QI (xSettled))
			{
				// vr_flc_x[i] = e.origin_x;
				game::ref (G->vr_flc_x, i) = E (e)->origin.x;
				// vr_flc_y[i] = e.origin_y;
				game::ref (G->vr_flc_y, i) = E (e)->origin.y;
				// vr_flc_z[i] = e.origin_z;
				game::ref (G->vr_flc_z, i) = E (e)->origin.z;
				// else if(fabs(e.origin_x - vr_flc_x[i]) > 2 || fabs(e.origin_y - vr_flc_y[i]) > 2 || fabs(e.origin_z - vr_flc_z[i]) > 2)
			}
			else
			{
				t0 = E (e)->origin.x;
				t0 = qbi::fabs (t0 - game::at (G->vr_flc_x, i)) > 2.0f;
				if (!QI (t0))
				{
					t1 = E (e)->origin.y;
					t1 = qbi::fabs (t1 - game::at (G->vr_flc_y, i)) > 2.0f;
				}
				t0 = t0 || t1;
				if (!QI (t0))
				{
					t1 = E (e)->origin.z;
					t1 = qbi::fabs (t1 - game::at (G->vr_flc_z, i)) > 2.0f;
				}
				if (t0 || t1)
				{
					// moved++;
					moved = moved + 1.0f;
					// dprint(sprintf("flaretops: weapon %g moved from %g %g %g to %v\n", e.weapon, vr_flc_x[i], vr_flc_y[i], vr_flc_z[i], e.origin));
					t0 = game::at (G->vr_flc_x, i);
					t1 = game::at (G->vr_flc_y, i);
					F (OFS_RETURN) = game::at (G->vr_flc_z, i);
					bi::dprint (
					    bi::sprintf (qstr::flaretops_weapon_g_moved_from_g, E (e)->weapon, t0, t1, F (OFS_RETURN), E (e)->origin));
				}
				// i++;
			}
			i = i + 1.0f;
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// if(!xSettled)
	if (!QI (xSettled))
	{
		// dprint(sprintf("flaretops: laid %g flare guns (%g on barrels), %g crowbars, %g on no top\n", guns, barrelGuns, bars, off));
		bi::dprint (bi::sprintf (qstr::flaretops_laid_g_flare_guns_g, guns, barrelGuns, bars, off));
		// return;
		return;
	}
	// VR_Test_Begin("flaretops");
	qc::VR_Test_Begin (qstr::flaretops);
	// VR_Test_Check(guns > 0 && bars > 0, sprintf("settled: %g flare guns, %g crowbars", guns, bars));
	t0 = (guns > 0.0f) && (bars > 0.0f);
	bi::sprintf (qstr::settled_g_flare_guns_g_crowbars, guns, bars);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(barrelGuns > 0, sprintf("%g flare guns on barrels", barrelGuns));
	t0 = barrelGuns > 0.0f;
	bi::sprintf (qstr::g_flare_guns_on_barrels, barrelGuns);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!off, sprintf("%g on no top", off));
	t0 = !off;
	bi::sprintf (qstr::g_on_no_top, off);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Check(!moved, sprintf("%g moved", moved));
	t0 = !moved;
	bi::sprintf (qstr::g_moved, moved);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_flaregun_test.qc:283
void VR_FLC_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLC_Frame);
	float req, first, ok;
	int ternary, ternary_77503;
	bool t0;
	// vr_flc_frames++;
	G->vr_flc_frames = G->vr_flc_frames + 1.0f;
	// float req = cvar_hget(cvarh_vr_flare_test);
	req = qbi::cvar_hget (G->cvarh_vr_flare_test);
	// if(req == 10)
	if (req == 10.0f)
	{
		// if(vr_flc_frames == 3) { VR_FLC_Tops(FALSE); }
		if (G->vr_flc_frames == 3.0f)
		{
			qc::VR_FLC_Tops (0.0f);
		}
		// if(vr_flc_frames == 3 + VR_FLC_SETTLE_FRAMES)
		if (G->vr_flc_frames == 219.0f)
		{
			// VR_FLC_Tops(TRUE);
			qc::VR_FLC_Tops (1.0f);
			// cvar_set("vr_flare_test", "0");
			bi::cvar_set (qstr::vr_flare_test, qstr::n0);
		}
		// return;
		return;
	}
	// if(vr_flc_listed || (time < 2))
	if (G->vr_flc_listed || (G->time < 2.0f))
	{
		// return;
		return;
	}
	// vr_flc_listed = TRUE;
	G->vr_flc_listed = 1.0f;
	// if(req == 7)
	if (req == 7.0f)
	{
		// VR_FLC_List("first plan");
		qc::VR_FLC_List (qstr::first_plan);
		// cvar_set("temp1", ftos(vr_flc_hash));
		bi::cvar_set (qstr::temp1, Str (QI (bi::ftos (G->vr_flc_hash).bits ())));
		// cvar_set("vr_flare_test", "8");
		bi::cvar_set (qstr::vr_flare_test, qstr::n8);
		// localcmd("restart\n");
		bi::localcmd (qstr::restart_nl);
		// return;
		return;
	}
	// float first = cvar_hget(cvarh_temp1);
	first = qbi::cvar_hget (G->cvarh_temp1);
	// VR_FLC_List("planned again");
	qc::VR_FLC_List (qstr::planned_again);
	// float ok = first == vr_flc_hash && vr_flc_n > 0 && vr_flc_far == 0;
	t0 = (first == G->vr_flc_hash) && (G->vr_flc_n > 0.0f);
	ok = t0 && (G->vr_flc_far == 0.0f);
	// dprint(sprintf("flarecrates: %s: %s (%g, %g), %g on crates, %g not\n", ok ? "PASS" : "FAIL",
	if (ok != 0.0f)
	{
		ternary = qstr::pass.id ();
	}
	else
	{
		ternary = qstr::fail.id ();
		// first == vr_flc_hash ? "the same plan" : "a different plan", first, vr_flc_hash, vr_flc_n, vr_flc_far));
	}
	if (first == G->vr_flc_hash)
	{
		ternary_77503 = qstr::the_same_plan.id ();
	}
	else
	{
		ternary_77503 = qstr::a_different_plan.id ();
	}
	bi::dprint (
	    bi::sprintf (qstr::flarecrates_s_s_g_g_g, ternary, ternary_77503, first, G->vr_flc_hash, G->vr_flc_n, G->vr_flc_far));
	// cvar_set("vr_flare_test", "0");
	bi::cvar_set (qstr::vr_flare_test, qstr::n0);
	// };
}

// vr_flaregun_test.qc:324
void VR_FLM_Frame (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLM_Frame);
	float s, off, want, along, across, off1, t0, t1;
	int p;
	glm::vec3 m, d;
	// entity p = vr_flt_player;
	p = G->vr_flt_player.ofs ();
	// float s = vr_flt_step;
	s = G->vr_flt_step;
	// if(s == 1 && vr_flt_frames == 1)
	if ((s == 1.0f) && (G->vr_flt_frames == 1.0f))
	{
		// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n");
		bi::localcmd (qstr::vr_mock_hand_main_0_15);
		// };
		return;
	}
	// else if(s == 1 && vr_flt_frames >= 12 && time >= p.vr_readytime)
	t1 = G->vr_flt_frames >= 12.0f;
	t0 = (s == 1.0f) && t1;
	if (QI (t0))
	{
		t1 = G->time >= E (p)->vr_readytime;
	}
	if (t0 && t1)
	{
		// VRGiveEntWeapon(p, cVR_MainHand, WID_FLAREGUN, 0, VR_FlareGun_Barrels());
		F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
		qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 30.0f, 0.0f, F (OFS_RETURN));
		// W_SetCurrentAmmoFor(cVR_MainHand);
		qc::W_SetCurrentAmmoFor (self, qk::cVR_MainHand);
		// VRSetAttackFinished(cVR_MainHand, 0);
		qc::VRSetAttackFinished (self, qk::cVR_MainHand, 0.0f);
		// vr_fg_shots = 0;
		G->vr_fg_shots = 0.0f;
		// VR_FLT_Next();
		qc::VR_FLT_Next ();
		// };
		return;
	}
	// else if(s == 2)
	if (s == 2.0f)
	{
		// VR_FLT_Trigger((vr_flt_frames >= 2 && vr_flt_frames <= 6) || (vr_flt_frames >= 40 && vr_flt_frames <= 44));
		t1 = G->vr_flt_frames <= 6.0f;
		t0 = (G->vr_flt_frames >= 2.0f) && t1;
		if (!QI (t0))
		{
			t1 = (G->vr_flt_frames >= 40.0f) && (G->vr_flt_frames <= 44.0f);
		}
		qc::VR_FLT_Trigger (float (t0 || t1));
		// if(vr_fg_shots == 1 && vr_flt_barrel0 < 0)
		t1 = G->vr_flt_barrel0 < 0.0f;
		if ((G->vr_fg_shots == 1.0f) && t1)
		{
			// vr_flt_barrel0 = vr_fg_lastbarrel;
			G->vr_flt_barrel0 = G->vr_fg_lastbarrel;
			// vr_flt_from0 = vr_fg_lastfrom;
			G->vr_flt_from0 = G->vr_fg_lastfrom;
			// makevectors(VRGetWeaponFireRot(cVR_MainHand));
			bi::makevectors (qc::VRGetWeaponFireRot (self, qk::cVR_MainHand));
			// vr_flt_fwd0 = v_forward;
			G->vr_flt_fwd0 = G->v_forward;
			// vr_flt_up0 = v_up;
			G->vr_flt_up0 = G->v_up;
			// vector m = VRGetMuzzlePos(cVR_MainHand);
			m = (self->muzzlepos * 1.0f) + (self->offmuzzlepos * 0.0f);
			// VR_FLT_Check(vr_flt_barrel0 == 0 && vlen(vr_flt_from0 - m) < 0.05,
			t0 = G->vr_flt_barrel0 == 0.0f && qbi::vlen (G->vr_flt_from0 - m) < 0.0500000007f;
			// vlen(vr_flt_from0 - m)));
			F (OFS_RETURN) = qbi::vlen (G->vr_flt_from0 - m);
			bi::sprintf (qstr::the_first_flare_from_the_top, G->vr_flt_barrel0, F (OFS_RETURN));
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			// float off = VR_DegreesBetween(vr_fg_lastflare.velocity, vr_flt_fwd0);
			off = qc::VR_DegreesBetween (E (G->vr_fg_lastflare)->velocity, G->vr_flt_fwd0);
			// VR_FLT_Check(off < 0.5, sprintf("the first flare along the shot line: %.3f degrees off", off));
			t0 = off < 0.5f;
			bi::sprintf (qstr::the_first_flare_along_the_shot, off);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(vr_fg_shots == 2 && vr_flt_barrel1 < 0)
		t1 = G->vr_flt_barrel1 < 0.0f;
		if ((G->vr_fg_shots == 2.0f) && t1)
		{
			// vr_flt_barrel1 = vr_fg_lastbarrel;
			G->vr_flt_barrel1 = G->vr_fg_lastbarrel;
			// vr_flt_from1 = vr_fg_lastfrom;
			G->vr_flt_from1 = G->vr_fg_lastfrom;
			// vector d = vr_flt_from0 - vr_flt_from1;
			d = G->vr_flt_from0 - G->vr_flt_from1;
			// float want = VR_FLAREGUN_BARREL_GAP * weaponvalue("progs/v_flaregun.mdl", "scale");
			bi::weaponvalue (qstr::progs_v_flaregun_mdl, qstr::scale);
			want = qk::VR_FLAREGUN_BARREL_GAP * F (OFS_RETURN);
			// float along = d * vr_flt_up0;
			along = qdot (d, G->vr_flt_up0);
			// float across = vlen(d - vr_flt_up0 * along);
			across = qbi::vlen (d - (G->vr_flt_up0 * along));
			// VR_FLT_Check(vr_flt_barrel1 == 1 && fabs(along - want) < 0.05 && across < 0.05,
			t0 = G->vr_flt_barrel1 == 1.0f && qbi::fabs (along - want) < 0.0500000007f;
			t0 = t0 && (across < 0.0500000007f);
			// "(want %.3f), %.3f off it", vr_flt_barrel1, along, want, across));
			bi::sprintf (qstr::the_second_from_the_bottom_barrel, G->vr_flt_barrel1, along, want, across);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			// float off1 = VR_DegreesBetween(vr_fg_lastflare.velocity, VRGetWeaponFireRotFwd(cVR_MainHand));
			QSETV (OFS_RETURN, qc::VRGetWeaponFireRotFwd (self, qk::cVR_MainHand));
			off1 = qc::VR_DegreesBetween (E (G->vr_fg_lastflare)->velocity, QV (OFS_RETURN));
			// VR_FLT_Check(off1 < 0.5, sprintf("the second along the shot line: %.3f degrees off", off1));
			t0 = off1 < 0.5f;
			bi::sprintf (qstr::the_second_along_the_shot_line, off1);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
		}
		// if(vr_flt_frames == 60)
		if (G->vr_flt_frames == 60.0f)
		{
			// VR_FLT_Check(vr_fg_shots == 2, sprintf("two flares fired (%g)", vr_fg_shots));
			t0 = G->vr_fg_shots == 2.0f;
			bi::sprintf (qstr::two_flares_fired_g, G->vr_fg_shots);
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_FLT_End();
			qc::VR_FLT_End ();
		}
		// };
	}
}

// vr_flaregun_test.qc:381
void VR_FLT_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FLT_Frame);
	float t1 = F (77562); // (read before written on a path: the VM's slot)
	float t2 = F (87829); // (read before written on a path: the VM's slot)
	float s, best, k, lasted, room, sp, sank, lasted7, ternary_77534, main_, n0, n1, n2, sk1, sk2, draws, dead, t0;
	int p, w, w1, g_, os3, c, os4, b, f, a, pooled, ternary, ternary_77533, ag, ternary_77537, ternary_77538, os8, fl,
	    thrown, tw, ternary_77549, cg, lf, cg2;
	glm::vec3 at3, at4, to, dir4, mid, v0;
	// entity p = vr_flt_player;
	p = G->vr_flt_player.ofs ();
	// float s = vr_flt_step;
	s = G->vr_flt_step;
	// if(s == 1 && time < p.vr_readytime)
	t0 = s == 1.0f;
	if (QI (t0))
	{
		t1 = G->time < E (p)->vr_readytime;
	}
	if (t0 && t1)
	{
		// vr_flt_frames = 0; // (the player not ready yet after spawning: its guns don't fire)
		G->vr_flt_frames = 0.0f;
		// else if(s == 1 && vr_flt_frames == 1)
	}
	else if ((s == 1.0f) && (G->vr_flt_frames == 1.0f))
	{
		// localcmd("vr_mock_hand main 0.15 1.2 -0.45 70 0 0\n"); // (the main hand out ahead, aiming level)
		bi::localcmd (qstr::vr_mock_hand_main_0_15);
		// else if(s == 1 && vr_flt_frames >= 12)
	}
	else
	{
		t1 = G->vr_flt_frames >= 12.0f;
		if ((s == 1.0f) && t1)
		{
			// p.flags = p.flags | FL_GODMODE;
			t1 = QF (QCPP_ADDRESS (p, fld::flags, 775938));
			QCPP_STOREP (QI (t1), QI ((float)((int)E (p)->flags | (int)qk::FL_GODMODE)));
			// VRGiveEntWeapon(p, cVR_MainHand, WID_FLAREGUN, 0, VR_FlareGun_Barrels());
			F (OFS_RETURN) = qc::VR_FlareGun_Barrels ();
			qc::VRGiveEntWeapon (Ent (p), qk::cVR_MainHand, 30.0f, 0.0f, F (OFS_RETURN));
			// W_SetCurrentAmmoFor(cVR_MainHand);
			qc::W_SetCurrentAmmoFor (game::self (), qk::cVR_MainHand);
			// updateAmmoCounters();
			qc::updateAmmoCounters (game::self ());
			// VRSetAttackFinished(cVR_MainHand, 0);
			qc::VRSetAttackFinished (game::self (), qk::cVR_MainHand, 0.0f);
			// vr_fg_shots = vr_fg_dry = 0;
			G->vr_fg_dry = 0.0f;
			G->vr_fg_shots = 0.0f;
			// VR_FLT_Check(VRGetWeaponClip(cVR_MainHand) == 2 && p.ammocounter == 2 && VR_FlareGun_Skin(2) == 0,
			t0 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 2.0f;
			if (QI (t0))
			{
				t1 = E (p)->ammocounter == 2.0f;
			}
			t0 = (t0 && t1) && qc::VR_FlareGun_Skin (2.0f) == 0.0f;
			// sprintf("loaded: clip %g, its counter %g, skin %g", VRGetWeaponClip(cVR_MainHand), p.ammocounter,
			F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
			// VR_FlareGun_Skin(VRGetWeaponClip(cVR_MainHand))));
			t1 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
			bi::sprintf (qstr::loaded_clip_g_its_counter_g, t1, E (p)->ammocounter, F (OFS_RETURN));
			qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_FLT_Next();
			qc::VR_FLT_Next ();
			// else if(s == 2)
		}
		else if (s == 2.0f)
		{
			// VR_FLT_Trigger((vr_flt_frames >= 2 && vr_flt_frames <= 32) || (vr_flt_frames >= 40 && vr_flt_frames <= 44) ||
			t1 = G->vr_flt_frames <= 32.0f;
			t0 = (G->vr_flt_frames >= 2.0f) && t1;
			if (!QI (t0))
			{
				t1 = (G->vr_flt_frames >= 40.0f) && (G->vr_flt_frames <= 44.0f);
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				// (vr_flt_frames >= 80 && vr_flt_frames <= 84));
				t1 = (G->vr_flt_frames >= 80.0f) && (G->vr_flt_frames <= 84.0f);
			}
			qc::VR_FLT_Trigger (float (t0 || t1));
			// if(vr_fg_shots == 1 && vr_flt_barrel0 < 0) { vr_flt_barrel0 = vr_fg_lastbarrel; }
			if ((G->vr_fg_shots == 1.0f) && (G->vr_flt_barrel0 < 0.0f))
			{
				G->vr_flt_barrel0 = G->vr_fg_lastbarrel;
			}
			// if(vr_fg_shots == 2 && vr_flt_barrel1 < 0) { vr_flt_barrel1 = vr_fg_lastbarrel; }
			if ((G->vr_fg_shots == 2.0f) && (G->vr_flt_barrel1 < 0.0f))
			{
				G->vr_flt_barrel1 = G->vr_fg_lastbarrel;
			}
			// if(vr_flt_frames == 34)
			if (G->vr_flt_frames == 34.0f)
			{
				// VR_FLT_Check(vr_fg_shots == 1 && vr_flt_barrel0 == 0 && VR_FlareGun_Skin(VRGetWeaponClip(cVR_MainHand)) == 1,
				t1 = G->vr_flt_barrel0 == 0.0f;
				t0 = (G->vr_fg_shots == 1.0f) && t1;
				if (QI (t0))
				{
					t1 = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand)) == 1.0f;
				}
				t0 = t0 && t1;
				// vr_flt_barrel0, VR_FlareGun_Skin(VRGetWeaponClip(cVR_MainHand))));
				F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
				bi::sprintf (qstr::the_trigger_held_0_4_s, G->vr_fg_shots, G->vr_flt_barrel0, F (OFS_RETURN));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
			}
			// if(vr_flt_frames == 110)
			if (G->vr_flt_frames == 110.0f)
			{
				// VR_FLT_Check(vr_fg_shots == 2 && vr_flt_barrel1 == 1 && vr_fg_dry == 1,
				t0 = (G->vr_fg_shots == 2.0f) && (G->vr_flt_barrel1 == 1.0f);
				t1 = G->vr_fg_dry == 1.0f;
				t0 = t0 && t1;
				// "clicks (want 1)", vr_fg_shots, vr_flt_barrel1, vr_fg_dry));
				bi::sprintf (qstr::pulled_again_g_flares_want_2, G->vr_fg_shots, G->vr_flt_barrel1, G->vr_fg_dry);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_FLT_Check(VRGetWeaponClip(cVR_MainHand) == 0 && p.ammocounter == 0 &&
				t0 = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand) == 0.0f;
				if (QI (t0))
				{
					t1 = E (p)->ammocounter == 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					// VR_FlareGun_Skin(VRGetWeaponClip(cVR_MainHand)) == 2, sprintf("spent: clip %g, counter %g, skin %g (want 2)",
					t1 = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand)) == 2.0f;
				}
				t0 = t0 && t1;
				// VRGetWeaponClip(cVR_MainHand), p.ammocounter, VR_FlareGun_Skin(VRGetWeaponClip(cVR_MainHand))));
				F (OFS_RETURN) = qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand);
				t1 = F (OFS_RETURN);
				F (OFS_RETURN) = qc::VR_FlareGun_Skin (qc::VRGetWeaponClip (game::self (), qk::cVR_MainHand));
				bi::sprintf (qstr::spent_clip_g_counter_g_skin, t1, E (p)->ammocounter, F (OFS_RETURN));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// entity w = VR_FlareGun_Spawn(world, p.origin + '0 0 48', '0 0 0', '0 0 0', 0);
				w = qc::VR_FlareGun_Spawn (G->world,
				                           E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f),
				                           glm::vec3 (0.0f, 0.0f, 0.0f),
				                           glm::vec3 (0.0f, 0.0f, 0.0f),
				                           0.0f)
				        .ofs ();
				// VR_FLT_Check(w && w.vr_depleted && w.skin == 2 && VR_EnemyGun_DepletedSkipped(w),
				t0 = QF (w) && E (w)->vr_depleted;
				if (QI (t0))
				{
					t1 = E (w)->skin == 2.0f;
				}
				t0 = (t0 && t1) && qc::VR_EnemyGun_DepletedSkipped (Ent (w));
				// VR_EnemyGun_DepletedSkipped(w), w.skin));
				F (OFS_RETURN) = qc::VR_EnemyGun_DepletedSkipped (Ent (w));
				bi::sprintf (qstr::a_spent_one_lying_about_depleted, E (w)->vr_depleted, F (OFS_RETURN), E (w)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// entity w1 = VR_FlareGun_Spawn(world, p.origin + '0 0 48', '0 0 0', '0 0 0', 1);
				w1 = qc::VR_FlareGun_Spawn (G->world,
				                            E (p)->origin + glm::vec3 (0.0f, 0.0f, 48.0f),
				                            glm::vec3 (0.0f, 0.0f, 0.0f),
				                            glm::vec3 (0.0f, 0.0f, 0.0f),
				                            1.0f)
				         .ofs ();
				// VR_FLT_Check(w1 && !w1.vr_depleted && w1.skin == 1, sprintf("one with a flare left: depleted %g, skin %g",
				if (w1)
				{
					t0 = !E (w1)->vr_depleted;
				}
				t0 = QF (w1) && t0;
				if (QI (t0))
				{
					t1 = E (w1)->skin == 1.0f;
				}
				t0 = t0 && t1;
				// w1.vr_depleted, w1.skin));
				bi::sprintf (qstr::one_with_a_flare_left_depleted, E (w1)->vr_depleted, E (w1)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(w) { remove(w); }
				if (w)
				{
					bi::remove (Ent (w));
				}
				// if(w1) { remove(w1); }
				if (w1)
				{
					bi::remove (Ent (w1));
				}
				// VR_FLT_ClearFlares();
				qc::VR_FLT_ClearFlares ();
				// vr_flt_e = VR_NPT_Grunt(140, -1, 0); // (a grunt, its fists: standing still)
				G->vr_flt_e = qc::VR_NPT_Grunt (140.0f, -1.0f, 0.0f);
				// vr_flt_t0 = 0;
				G->vr_flt_t0 = 0.0f;
				// vr_fg_hits = vr_fg_ignited = 0;
				G->vr_fg_ignited = 0.0f;
				G->vr_fg_hits = 0.0f;
				// VR_FLT_Next();
				qc::VR_FLT_Next ();
			}
			// else if(s == 3)
		}
		else if (s == 3.0f)
		{
			// entity g = vr_flt_e;
			g_ = G->vr_flt_e.ofs ();
			// if(vr_flt_t0 == 0 && g.takedamage) // (its own start done: it takes damage)
			if ((G->vr_flt_t0 == 0.0f) && E (g_)->takedamage)
			{
				// VR_FLT_FlareAt(g.origin + '0 0 8');
				qc::VR_FLT_FlareAt (E (g_)->origin + glm::vec3 (0.0f, 0.0f, 8.0f));
				// dprint(sprintf("flaretest: a flare at the grunt at %v (you at %v), %g frames in\n", g.origin, p.origin, vr_flt_frames));
				bi::dprint (
				    bi::sprintf (qstr::flaretest_a_flare_at_the_grunt, E (g_)->origin, E (p)->origin, G->vr_flt_frames));
				// vr_flt_t0 = time;
				G->vr_flt_t0 = G->time;
			}
			// if(vr_fg_hits >= 1 || vr_flt_frames == 90)
			t1 = G->vr_flt_frames == 90.0f;
			if ((G->vr_fg_hits >= 1.0f) || t1)
			{
				// VR_FLT_Check(vr_fg_hits == 1 && g.burn_fire != world && g.health < 30 && vr_fg_ignited == 1,
				t0 = G->vr_fg_hits == 1.0f;
				if (QI (t0))
				{
					t1 = E (g_)->burn_fire != G->world;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (g_)->health < 30.0f;
				}
				t0 = t0 && t1;
				t0 = t0 && (G->vr_fg_ignited == 1.0f);
				// sprintf("a grunt struck (%g hits): health %g of 30, on fire %g", vr_fg_hits, g.health, g.burn_fire != world));
				bi::sprintf (qstr::a_grunt_struck_g_hits_health,
				             G->vr_fg_hits,
				             E (g_)->health,
				             float (E (g_)->burn_fire != G->world));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(g.burn_fire) { remove(g.burn_fire); g.burn_fire = world; }
				if (E (g_)->burn_fire)
				{
					bi::remove (E (g_)->burn_fire);
					Ent (g_).set (&qfields::burn_fire, G->world);
				}
				// VR_AGT_Remove(g);
				qc::VR_AGT_Remove (Ent (g_));
				// VR_FLT_ClearFlares();
				qc::VR_FLT_ClearFlares ();
				// vector at3 = VR_FLT_Ahead(140);
				at3 = qc::VR_FLT_Ahead (140.0f);
				// entity os3 = self;
				os3 = G->self.ofs ();
				// self = spawn();
				G->self = Ent (bi::spawn ().ofs ());
				// setorigin(self, at3 + '0 0 40');
				bi::setorigin (G->self, at3 + glm::vec3 (0.0f, 0.0f, 40.0f));
				// vr_crate();
				qc::vr_crate ();
				// vr_flt_e = self;
				G->vr_flt_e = G->self;
				// self = os3;
				G->self = Ent (os3);
				// vr_fg_hits = vr_fg_ignited = 0;
				G->vr_fg_ignited = 0.0f;
				G->vr_fg_hits = 0.0f;
				// VR_FLT_Next();
				qc::VR_FLT_Next ();
			}
			// else if(s == 4)
		}
		else if (s == 4.0f)
		{
			// entity c = vr_flt_e;
			c = G->vr_flt_e.ofs ();
			// if(vr_flt_frames == 3)
			if (G->vr_flt_frames == 3.0f)
			{
				// VR_FLT_FlareAt(c.origin + (c.mins + c.maxs) * 0.5);
				qc::VR_FLT_FlareAt (E (c)->origin + ((E (c)->mins + E (c)->maxs) * 0.5f));
			}
			// if(vr_fg_hits >= 1 || vr_flt_frames == 72)
			t1 = G->vr_flt_frames == 72.0f;
			if ((G->vr_fg_hits >= 1.0f) || t1)
			{
				// VR_FLT_Check(vr_fg_hits == 1 && c.burn_fire != world, sprintf("a crate struck (%g hits): on fire %g", vr_fg_hits,
				t0 = G->vr_fg_hits == 1.0f;
				if (QI (t0))
				{
					t1 = E (c)->burn_fire != G->world;
				}
				t0 = t0 && t1;
				// c.burn_fire != world));
				bi::sprintf (qstr::a_crate_struck_g_hits_on, G->vr_fg_hits, float (E (c)->burn_fire != G->world));
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(c.burn_fire) { remove(c.burn_fire); c.burn_fire = world; }
				if (E (c)->burn_fire)
				{
					bi::remove (E (c)->burn_fire);
					Ent (c).set (&qfields::burn_fire, G->world);
				}
				// remove(c);
				bi::remove (Ent (c));
				// VR_FLT_ClearFlares();
				qc::VR_FLT_ClearFlares ();
				// vector at4 = VR_FLT_Ahead(160);
				at4 = qc::VR_FLT_Ahead (160.0f);
				// entity os4 = self;
				os4 = G->self.ofs ();
				// self = spawn();
				G->self = Ent (bi::spawn ().ofs ());
				// setorigin(self, at4 + '0 0 8');
				bi::setorigin (G->self, at4 + glm::vec3 (0.0f, 0.0f, 8.0f));
				// misc_explobox();
				qc::misc_explobox (game::self ());
				// vr_flt_e = self;
				G->vr_flt_e = G->self;
				// self = os4;
				G->self = Ent (os4);
				// vr_fg_hits = vr_fg_booms = 0;
				G->vr_fg_booms = 0.0f;
				G->vr_fg_hits = 0.0f;
				// VR_FLT_Next();
				qc::VR_FLT_Next ();
			}
			// else if(s == 5)
		}
		else if (s == 5.0f)
		{
			// entity b = vr_flt_e;
			b = G->vr_flt_e.ofs ();
			// if(vr_flt_frames == 3)
			if (G->vr_flt_frames == 3.0f)
			{
				// VR_FLT_FlareAt(b.origin + (b.mins + b.maxs) * 0.5);
				qc::VR_FLT_FlareAt (E (b)->origin + ((E (b)->mins + E (b)->maxs) * 0.5f));
			}
			// if(vr_fg_hits >= 1 || vr_flt_frames == 72)
			if ((G->vr_fg_hits >= 1.0f) || (G->vr_flt_frames == 72.0f))
			{
				// VR_FLT_Check(vr_fg_hits == 1 && vr_fg_booms == 1 && (b.classname == "explo_box" || b.health <= 0),
				t1 = G->vr_fg_booms == 1.0f;
				t0 = (G->vr_fg_hits == 1.0f) && t1;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (b)->classname, qstr::explo_box);
					if (!QI (t1))
					{
						t2 = E (b)->health <= 0.0f;
					}
					t1 = t1 || t2;
				}
				t0 = t0 && t1;
				// b.health));
				bi::sprintf (qstr::an_explosive_box_struck_g_hits,
				             G->vr_fg_hits,
				             G->vr_fg_booms,
				             E (b)->classname.bits (),
				             E (b)->health);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_FLT_ClearFlares();
				qc::VR_FLT_ClearFlares ();
				// cvar_set("vr_flare_stick_time", "2");
				bi::cvar_set (qstr::vr_flare_stick_time, qstr::n2);
				// float best = 100000;
				best = 100000.0f;
				// vector to = '0 0 0';
				to = glm::vec3 (0.0f, 0.0f, 0.0f);
				// vector dir4 = '0 0 0';
				dir4 = glm::vec3 (0.0f, 0.0f, 0.0f);
				// for(k = 0; k < 4; k++)
				k = 0.0f;
				for (;;)
				{
					frame.loop ();
					if (!(k < 4.0f))
						break;
					// makevectors('0 1 0' * (p.angles_y + k * 90));
					t1 = k * 90.0f;
					bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (p)->angles.y + t1));
					// traceline(p.origin + '0 0 20', p.origin + '0 0 20' + v_forward * 2000, TRUE, p);
					bi::traceline (E (p)->origin + glm::vec3 (0.0f, 0.0f, 20.0f),
					               (E (p)->origin + glm::vec3 (0.0f, 0.0f, 20.0f)) + (G->v_forward * 2000.0f),
					               1.0f,
					               Ent (p));
					// if(trace_fraction < 1 && trace_fraction * 2000 < best && trace_fraction * 2000 > 48)
					t0 = G->trace_fraction < 1.0f;
					if (QI (t0))
					{
						t1 = (G->trace_fraction * 2000.0f) < best;
					}
					t0 = t0 && t1;
					if (QI (t0))
					{
						t1 = (G->trace_fraction * 2000.0f) > 48.0f;
					}
					if (t0 && t1)
					{
						// best = trace_fraction * 2000;
						best = G->trace_fraction * 2000.0f;
						// to = trace_endpos;
						to = G->trace_endpos;
						// dir4 = v_forward;
						dir4 = G->v_forward;
					}
					// }
					k = k + 1.0f;
				}
				// entity os5 = self;
				// self = p;
				{
					const SelfScope selfScope {Ent (p)};
					// vr_flt_e = VR_Flare_Launch(to - dir4 * 40, dir4, cvar_hget(cvarh_vr_flaregun_speed), '0 0 0');
					v0 = to - (dir4 * 40.0f);
					F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_flaregun_speed);
					G->vr_flt_e = qc::VR_Flare_Launch (game::self (), v0, dir4, F (OFS_RETURN), glm::vec3 (0.0f, 0.0f, 0.0f));
					// self = os5;
				}
				// vr_flt_t0 = 0;
				G->vr_flt_t0 = 0.0f;
				// dprint(sprintf("flaretest: a flare at the wall %.0f units away\n", best));
				bi::dprint (bi::sprintf (qstr::flaretest_a_flare_at_the_wall, best));
				// VR_FLT_Next();
				qc::VR_FLT_Next ();
			}
			// else if(s == 6)
		}
		else
		{
			if (s == 6.0f)
			{
				// entity f = vr_flt_e;
				f = G->vr_flt_e.ofs ();
				// if(vr_flt_t0 == 0 && f && f.classname == "vr_flare" && f.vr_flare_state == VR_FLARE_STUCK)
				t0 = (G->vr_flt_t0 == 0.0f) && QF (f);
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (f)->classname, qstr::vr_flare);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (f)->vr_flare_state == qk::VR_FLARE_STUCK;
				}
				if (t0 && t1)
				{
					// vr_flt_t0 = time;
					G->vr_flt_t0 = G->time;
					// VR_FLT_Check(f.skin == 1 && f.movetype == MOVETYPE_NONE && f.velocity == '0 0 0',
					t0 = E (f)->skin == 1.0f;
					if (QI (t0))
					{
						t1 = E (f)->movetype == qk::MOVETYPE_NONE;
					}
					t0 = (t0 && t1) && qveq (E (f)->velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
					// sprintf("stuck in the wall: skin %g, still %g", f.skin, f.movetype == MOVETYPE_NONE));
					bi::sprintf (qstr::stuck_in_the_wall_skin_g, E (f)->skin, float (E (f)->movetype == qk::MOVETYPE_NONE));
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// if(vr_flt_t0 > 0 && vr_fg_out != f && time - vr_flt_t0 > 1.0 && time - vr_flt_t0 < 1.02)
				t1 = G->vr_fg_out.ofs () != f;
				t0 = (G->vr_flt_t0 > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) > 1.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) < 1.01999998f;
				}
				if (t0 && t1)
				{
					// VR_FLT_Check(f.alpha < 1 && f.alpha > 0.5, sprintf("burning out over its last 1.5 s: alpha %.2f at 1.0 s", f.alpha));
					t0 = E (f)->alpha < 1.0f;
					if (QI (t0))
					{
						t1 = E (f)->alpha > 0.5f;
					}
					t0 = t0 && t1;
					bi::sprintf (qstr::burning_out_over_its_last_1, E (f)->alpha);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// if(vr_flt_t0 > 0 && (vr_fg_out == f || f.vr_flare_state != VR_FLARE_STUCK))
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = G->vr_fg_out.ofs () == f;
					if (!QI (t1))
					{
						t2 = E (f)->vr_flare_state != qk::VR_FLARE_STUCK;
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					// float lasted = vr_fg_out_at - vr_flt_t0;
					lasted = G->vr_fg_out_at - G->vr_flt_t0;
					// VR_FLT_Check(fabs(lasted - 2) < 0.08, sprintf("out after %.2f s stuck (vr_flare_stick_time 2)", lasted));
					t0 = qbi::fabs (lasted - 2.0f) < 0.0799999982f;
					bi::sprintf (qstr::out_after_2f_s_stuck_vr, lasted);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					// traceline(p.origin, p.origin + '0 0 400', TRUE, p);
					bi::traceline (E (p)->origin, E (p)->origin + glm::vec3 (0.0f, 0.0f, 400.0f), 1.0f, Ent (p));
					// float room = vlen(trace_endpos - p.origin);
					room = qbi::vlen (G->trace_endpos - E (p)->origin);
					// float sp = sqrt(2 * cvar_hget(cvarh_vr_flaregun_gravity) * cvar_hget(cvarh_sv_gravity) * min(100, room * 0.4));
					t0 = 2.0f * qbi::cvar_hget (G->cvarh_vr_flaregun_gravity);
					t0 = t0 * qbi::cvar_hget (G->cvarh_sv_gravity);
					sp = qbi::sqrt (t0 * qbi::min_ (100.0f, room * 0.400000006f));
					// cvar_set("vr_flare_air_time", "3");
					bi::cvar_set (qstr::vr_flare_air_time, qstr::n3);
					// cvar_set("vr_flare_air_fall", "20");
					bi::cvar_set (qstr::vr_flare_air_fall, qstr::n20);
					// entity os6 = self;
					// self = p;
					{
						const SelfScope selfScope2 {Ent (p)};
						// makevectors('-89 0 0' + '0 1 0' * p.angles_y);
						bi::makevectors (glm::vec3 (-89.0f, 0.0f, 0.0f) + (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y));
						// vr_flt_e = VR_Flare_Launch(p.origin + '0 0 16', v_forward, sp / v_forward_z, '0 0 0');
						G->vr_flt_e = qc::VR_Flare_Launch (game::self (),
						                                   E (p)->origin + glm::vec3 (0.0f, 0.0f, 16.0f),
						                                   G->v_forward,
						                                   sp / G->v_forward.z,
						                                   glm::vec3 (0.0f, 0.0f, 0.0f));
						// self = os6;
					}
					// vr_flt_t0 = 0;
					G->vr_flt_t0 = 0.0f;
					// dprint(sprintf("flaretest: a flare up at %.0f u/s (headroom %.0f)\n", sp / v_forward_z, room));
					bi::dprint (bi::sprintf (qstr::flaretest_a_flare_up_at_0f, sp / G->v_forward.z, room));
					// VR_FLT_Next();
					qc::VR_FLT_Next ();
					// else if(vr_flt_frames == 72 * 6)
					goto s777039;
				}
				if (!(G->vr_flt_frames == 432.0f))
					goto s777039;
				// VR_FLT_Check(FALSE, "the wall's flare: never stuck or never out");
				qc::VR_FLT_Check (0.0f, qstr::the_wall_s_flare_never_stuck);
				// VR_FLT_End();
				qc::VR_FLT_End ();
				// return;
				return;
			}
			// else if(s == 7)
			if (s == 7.0f)
			{
				// entity a = vr_flt_e;
				a = G->vr_flt_e.ofs ();
				// if(vr_flt_t0 == 0 && a.classname == "vr_flare" && a.vr_flare_state == VR_FLARE_AIR)
				t0 = G->vr_flt_t0 == 0.0f;
				if (QI (t0))
				{
					t1 = QCPP_SEQ (E (a)->classname, qstr::vr_flare);
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (a)->vr_flare_state == qk::VR_FLARE_AIR;
				}
				if (t0 && t1)
				{
					// vr_flt_t0 = time;
					G->vr_flt_t0 = G->time;
					// vr_flt_z0 = a.origin_z;
					G->vr_flt_z0 = E (a)->origin.z;
					// VR_FLT_Check(a.skin == 2 && a.movetype == MOVETYPE_FLY, sprintf("at the top of its climb, drifting: skin %g", a.skin));
					t0 = E (a)->skin == 2.0f && E (a)->movetype == qk::MOVETYPE_FLY;
					bi::sprintf (qstr::at_the_top_of_its_climb, E (a)->skin);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// if(vr_flt_t0 > 0 && vr_fg_out != a && time - vr_flt_t0 >= 1 && time - vr_flt_t0 < 1.012)
				t1 = G->vr_fg_out.ofs () != a;
				t0 = (G->vr_flt_t0 > 0.0f) && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) >= 1.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = (G->time - G->vr_flt_t0) < 1.01199996f;
				}
				if (t0 && t1)
				{
					// float sank = vr_flt_z0 - a.origin_z;
					sank = G->vr_flt_z0 - E (a)->origin.z;
					// VR_FLT_Check(fabs(sank - 20) < 2, sprintf("sinking: %.1f units in its first second (want 20)", sank));
					t0 = qbi::fabs (sank - 20.0f) < 2.0f;
					bi::sprintf (qstr::sinking_1f_units_in_its_first, sank);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				}
				// if(vr_flt_t0 > 0 && (vr_fg_out == a || a.vr_flare_state != VR_FLARE_AIR))
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = G->vr_fg_out.ofs () == a;
					if (!QI (t1))
					{
						t2 = E (a)->vr_flare_state != qk::VR_FLARE_AIR;
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					// float lasted7 = vr_fg_out_at - vr_flt_t0;
					lasted7 = G->vr_fg_out_at - G->vr_flt_t0;
					// VR_FLT_Check(fabs(lasted7 - 3) < 0.08 && vr_fg_out == a,
					t0 = qbi::fabs (lasted7 - 3.0f) < 0.0799999982f;
					t0 = t0 && (G->vr_fg_out.ofs () == a);
					// sprintf("out after %.2f s drifting (vr_flare_air_time 3; landed first: %g)", lasted7, vr_fg_out != a));
					t1 = G->vr_fg_out.ofs () != a;
					bi::sprintf (qstr::out_after_2f_s_drifting_vr, lasted7, t1);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					// VR_FLT_ClearFlares();
					qc::VR_FLT_ClearFlares ();
					// cvar_set("vr_agrunt_flaregun", "1");
					bi::cvar_set (qstr::vr_agrunt_flaregun, qstr::n1);
					// cvar_set("vr_agrunt_dual_chance", "0");
					bi::cvar_set (qstr::vr_agrunt_dual_chance, qstr::n0);
					// entity pooled = VR_NPT_Grunt(200, 0, 0);
					pooled = qc::VR_NPT_Grunt (200.0f, 0.0f, 0.0f).ofs ();
					// VR_FLT_Check(pooled.vr_ag_prop ? (pooled.vr_ag_prop.weapon == WID_FLAREGUN && pooled.vr_ag_main_wid > 0) :
					if (E (pooled)->vr_ag_prop)
					{
						t0 = E (E (pooled)->vr_ag_prop)->weapon == 30.0f;
						if (QI (t0))
						{
							t1 = E (pooled)->vr_ag_main_wid > 0.0f;
						}
						ternary = QI (t0 && t1);
						// pooled.vr_ag_main_wid == 0, sprintf("one from the pool: %s first, its %s stowed",
					}
					else
					{
						ternary = QI (E (pooled)->vr_ag_main_wid == 0.0f);
						// pooled.vr_ag_prop ? pooled.vr_ag_prop.netname : "fists", WeaponIdToWeaponName(pooled.vr_ag_main_wid)));
					}
					if (E (pooled)->vr_ag_prop)
					{
						ternary_77533 = E (E (pooled)->vr_ag_prop)->netname.id ();
					}
					else
					{
						ternary_77533 = qstr::fists.id ();
					}
					I (OFS_RETURN) = qc::WeaponIdToWeaponName (E (pooled)->vr_ag_main_wid).id ();
					bi::sprintf (qstr::one_from_the_pool_s_first, ternary_77533, F (OFS_RETURN));
					qc::VR_FLT_Check (QF (ternary), Str (QI (F (OFS_RETURN))));
					// VR_AGT_Remove(pooled);
					qc::VR_AGT_Remove (Ent (pooled));
					// vr_flt_e = VR_NPT_Grunt(300, cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : WID_SHOTGUN, 0);
					t0 = qbi::cvar_hget (G->cvarh_temp1) > 0.0f;
					if (QI (t0))
					{
						t0 = qbi::cvar_hget (G->cvarh_temp1);
						ternary_77534 = t0;
					}
					else
					{
						ternary_77534 = 4.0f;
					}
					G->vr_flt_e = qc::VR_NPT_Grunt (300.0f, ternary_77534, 0.0f);
					// VR_AG_MaybeFlareGun(vr_flt_e, 0);
					qc::VR_AG_MaybeFlareGun (G->vr_flt_e, 0.0f);
					// VR_FLT_Next();
					qc::VR_FLT_Next ();
					// else if(vr_flt_frames == 72 * 8)
					goto s777039;
				}
				if (!(G->vr_flt_frames == 576.0f))
					goto s777039;
				// VR_FLT_Check(FALSE, sprintf("the air flare: never drifted or never out (state %g)", a.vr_flare_state));
				bi::sprintf (qstr::the_air_flare_never_drifted_or, E (a)->vr_flare_state);
				qc::VR_FLT_Check (0.0f, Str (QI (F (OFS_RETURN))));
				// VR_FLT_End();
				qc::VR_FLT_End ();
				// return;
				return;
			}
			// else if(s == 8 && vr_flt_frames == 2)
			t1 = G->vr_flt_frames == 2.0f;
			if ((s == 8.0f) && t1)
			{
				// entity ag = vr_flt_e;
				ag = G->vr_flt_e.ofs ();
				// float main = ag.vr_ag_main_wid;
				main_ = E (ag)->vr_ag_main_wid;
				// VR_FLT_Check(ag.vr_ag_prop && ag.vr_ag_prop.weapon == WID_FLAREGUN && main > 0 && ag.vr_ag_prop.skin == 0,
				t0 = E (ag)->vr_ag_prop.bits ();
				if (QI (t0))
				{
					t1 = E (E (ag)->vr_ag_prop)->weapon == 30.0f;
				}
				t0 = t0 && t1;
				t1 = main_ > 0.0f;
				t0 = (t0 && t1) && E (E (ag)->vr_ag_prop)->skin == 0.0f;
				// sprintf("an armed grunt with a flare gun first (%s), its %s stowed", ag.vr_ag_prop ? ag.vr_ag_prop.netname : "none",
				if (E (ag)->vr_ag_prop)
				{
					ternary_77537 = E (E (ag)->vr_ag_prop)->netname.id ();
				}
				else
				{
					ternary_77537 = qstr::none.id ();
					// main > 0 ? WeaponIdToWeaponName(main) : "nothing"));
				}
				t1 = main_ > 0.0f;
				if (QI (t1))
				{
					t1 = qc::WeaponIdToWeaponName (main_).bits ();
					ternary_77538 = QI (t1);
				}
				else
				{
					ternary_77538 = qstr::nothing.id ();
				}
				bi::sprintf (qstr::an_armed_grunt_with_a_flare, ternary_77537, ternary_77538);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// entity os8 = self;
				os8 = G->self.ofs ();
				// self = ag;
				G->self = Ent (ag);
				// ag.enemy = p;
				Ent (ag).set (&qfields::enemy, Ent (p));
				// float n0 = 0, n1 = 0, n2 = 0, sk1 = -1, sk2 = -1;
				n0 = 0.0f;
				n1 = 0.0f;
				n2 = 0.0f;
				sk1 = -1.0f;
				sk2 = -1.0f;
				// entity fl = find(world, classname, "vr_flare");
				fl = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
				// while(fl) { if(fl.owner == ag) n0++; fl = find(fl, classname, "vr_flare"); }
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n0 = n0 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, qstr::vr_flare).ofs ();
				}
				// if(ag.vr_ag_prop) { VR_AG_ShootProp(ag.vr_ag_prop); sk1 = ag.vr_ag_prop.skin; }
				if (E (ag)->vr_ag_prop)
				{
					qc::VR_AG_ShootProp (E (ag)->vr_ag_prop);
					sk1 = E (E (ag)->vr_ag_prop)->skin;
				}
				// fl = find(world, classname, "vr_flare");
				fl = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
				// while(fl) { if(fl.owner == ag) n1++; fl = find(fl, classname, "vr_flare"); }
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n1 = n1 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, qstr::vr_flare).ofs ();
				}
				// if(ag.vr_ag_prop) { VR_AG_ShootProp(ag.vr_ag_prop); sk2 = ag.vr_ag_prop.skin; }
				if (E (ag)->vr_ag_prop)
				{
					qc::VR_AG_ShootProp (E (ag)->vr_ag_prop);
					sk2 = E (E (ag)->vr_ag_prop)->skin;
				}
				// fl = find(world, classname, "vr_flare");
				fl = bi::find (G->world, fld::classname, qstr::vr_flare).ofs ();
				// while(fl) { if(fl.owner == ag) n2++; fl = find(fl, classname, "vr_flare"); }
				for (;;)
				{
					frame.loop ();
					if (!fl)
						break;
					if (E (fl)->owner.ofs () == ag)
					{
						n2 = n2 + 1.0f;
					}
					fl = bi::find (Ent (fl), fld::classname, qstr::vr_flare).ofs ();
				}
				// float draws = vr_ag_flare_draws;
				draws = G->vr_ag_flare_draws;
				// VR_AG_AfterAttack();
				qc::VR_AG_AfterAttack ();
				// self = os8;
				G->self = Ent (os8);
				// VR_FLT_Check(n1 - n0 == 1 && n2 - n1 == 1 && sk1 == 1 && sk2 == 2,
				t0 = (n1 - n0) == 1.0f && (n2 - n1) == 1.0f;
				t0 = t0 && (sk1 == 1.0f);
				t0 = t0 && (sk2 == 2.0f);
				// sprintf("its two flares: %g then %g fired, skins %g then %g", n1 - n0, n2 - n1, sk1, sk2));
				t1 = n1 - n0;
				bi::sprintf (qstr::its_two_flares_g_then_g, t1, n2 - n1, sk1, sk2);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// entity thrown = world;
				thrown = G->world.ofs ();
				// entity tw = find(world, classname, "thrown_weapon");
				tw = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
				// while(tw) { if(tw.weapon == WID_FLAREGUN && vlen(tw.origin - ag.origin) < 128) thrown = tw; tw = find(tw, classname, "thrown_weapon"); }
				for (;;)
				{
					frame.loop ();
					if (!tw)
						break;
					t0 = E (tw)->weapon == 30.0f;
					if (QI (t0))
					{
						t1 = qbi::vlen (E (tw)->origin - E (ag)->origin) < 128.0f;
					}
					if (t0 && t1)
					{
						thrown = tw;
					}
					tw = bi::find (Ent (tw), fld::classname, qstr::thrown_weapon).ofs ();
				}
				// VR_FLT_Check(thrown != world && thrown.vr_depleted && thrown.skin == 2,
				t1 = E (thrown)->vr_depleted;
				t0 = ((thrown != G->world.ofs ()) && t1) && E (thrown)->skin == 2.0f;
				// sprintf("the spent flare gun thrown away: %g (depleted %g, skin %g)", thrown != world, thrown.vr_depleted, thrown.skin));
				t1 = thrown != G->world.ofs ();
				bi::sprintf (qstr::the_spent_flare_gun_thrown_away, t1, E (thrown)->vr_depleted, E (thrown)->skin);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// VR_FLT_Check(ag.vr_ag_prop && ag.vr_ag_prop.weapon == main && ag.vr_ag_main_wid == 0 && vr_ag_flare_draws == draws + 1,
				t0 = E (ag)->vr_ag_prop.bits ();
				if (QI (t0))
				{
					t1 = E (E (ag)->vr_ag_prop)->weapon == main_;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = E (ag)->vr_ag_main_wid == 0.0f;
				}
				t0 = t0 && t1;
				if (QI (t0))
				{
					t1 = G->vr_ag_flare_draws == (draws + 1.0f);
				}
				t0 = t0 && t1;
				// sprintf("then its own: %s in its hand", ag.vr_ag_prop ? ag.vr_ag_prop.netname : "none"));
				if (E (ag)->vr_ag_prop)
				{
					ternary_77549 = E (E (ag)->vr_ag_prop)->netname.id ();
				}
				else
				{
					ternary_77549 = qstr::none.id ();
				}
				bi::sprintf (qstr::then_its_own_s_in_its, ternary_77549);
				qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
				// if(thrown) { remove(thrown); }
				if (thrown)
				{
					bi::remove (Ent (thrown));
				}
				// VR_AGT_Remove(ag);
				qc::VR_AGT_Remove (Ent (ag));
				// VR_FLT_ClearFlares();
				qc::VR_FLT_ClearFlares ();
				// vr_flt_e = VR_NPT_Grunt(140, -1, 0);
				G->vr_flt_e = qc::VR_NPT_Grunt (140.0f, -1.0f, 0.0f);
				// vr_flt_t0 = 0;
				G->vr_flt_t0 = 0.0f;
				// VR_FLT_Next();
				qc::VR_FLT_Next ();
				// else if(s == 9)
			}
			else if (s == 9.0f)
			{
				// entity cg = vr_flt_e;
				cg = G->vr_flt_e.ofs ();
				// if(vr_flt_t0 == 0 && cg.takedamage && cg.health > 0)
				t1 = E (cg)->takedamage;
				t0 = (G->vr_flt_t0 == 0.0f) && t1;
				if (QI (t0))
				{
					t1 = E (cg)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// T_Damage(cg, p, p, cg.health + 20);
					qc::T_Damage (Ent (cg), Ent (p), Ent (p), E (cg)->health + 20.0f);
				}
				// float dead = cg.health <= 0 && isragdoll(cg) && (cg.frame == 17 || cg.frame == 28);
				t0 = E (cg)->health <= 0.0f;
				if (QI (t0))
				{
					bi::isragdoll (Ent (cg));
				}
				t0 = t0 && F (OFS_RETURN);
				if (QI (t0))
				{
					t1 = E (cg)->frame == 17.0f;
					if (!QI (t1))
					{
						t2 = E (cg)->frame == 28.0f;
					}
					t1 = t1 || t2;
				}
				dead = t0 && t1;
				// if(vr_flt_t0 == 0 && dead)
				if ((G->vr_flt_t0 == 0.0f) && dead)
				{
					// vr_fg_hits = vr_fg_ignited = 0;
					G->vr_fg_ignited = 0.0f;
					G->vr_fg_hits = 0.0f;
					// if(cg.burn_fire) { remove(cg.burn_fire); cg.burn_fire = world; }
					if (E (cg)->burn_fire)
					{
						bi::remove (E (cg)->burn_fire);
						Ent (cg).set (&qfields::burn_fire, G->world);
					}
					// VR_FLT_FlareAt((cg.absmin + cg.absmax) * 0.5);
					qc::VR_FLT_FlareAt ((E (cg)->absmin + E (cg)->absmax) * 0.5f);
					// vr_flt_t0 = time;
					G->vr_flt_t0 = G->time;
					// isragdoll(cg), cg.vr_corpse, cg.vr_corpse_dying, VR_Burn_Can(cg), cg.takedamage, cg.solid, (cg.absmin + cg.absmax) * 0.5));
					t0 = bi::isragdoll (Ent (cg));
					F (OFS_RETURN) = qc::VR_Burn_Can (Ent (cg));
					bi::dprint (bi::sprintf (qstr::flaretest_a_flare_at_the_corpse,
					                         t0,
					                         E (cg)->vr_corpse,
					                         E (cg)->vr_corpse_dying,
					                         F (OFS_RETURN),
					                         E (cg)->takedamage,
					                         E (cg)->solid,
					                         (E (cg)->absmin + E (cg)->absmax) * 0.5f));
				}
				// if(vr_flt_t0 > 0 && (cg.burn_fire != world || time > vr_flt_t0 + 1))
				t0 = G->vr_flt_t0 > 0.0f;
				if (QI (t0))
				{
					t1 = E (cg)->burn_fire != G->world;
					if (!QI (t1))
					{
						t2 = G->time > (G->vr_flt_t0 + 1.0f);
					}
					t1 = t1 || t2;
				}
				if (t0 && t1)
				{
					// VR_FLT_Check(cg.burn_fire != world && vr_fg_ignited == 1, sprintf("a flare into a corpse (ragdoll %g): on fire %g "
					t0 = (E (cg)->burn_fire != G->world) && (G->vr_fg_ignited == 1.0f);
					// "(%g hits) after %.2f s", isragdoll(cg), cg.burn_fire != world, vr_fg_hits, time - vr_flt_t0));
					bi::isragdoll (Ent (cg));
					bi::sprintf (qstr::a_flare_into_a_corpse_ragdoll,
					             F (OFS_RETURN),
					             float (E (cg)->burn_fire != G->world),
					             G->vr_fg_hits,
					             G->time - G->vr_flt_t0);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					// if(cg.burn_fire) { remove(cg.burn_fire); cg.burn_fire = world; }
					if (E (cg)->burn_fire)
					{
						bi::remove (E (cg)->burn_fire);
						Ent (cg).set (&qfields::burn_fire, G->world);
					}
					// VR_FLT_ClearFlares();
					qc::VR_FLT_ClearFlares ();
					// vector mid = (cg.absmin + cg.absmax) * 0.5;
					mid = (E (cg)->absmin + E (cg)->absmax) * 0.5f;
					// traceline(mid, mid - '0 0 128', TRUE, cg);
					bi::traceline (mid, mid - glm::vec3 (0.0f, 0.0f, 128.0f), 1.0f, Ent (cg));
					// entity os9 = self;
					// self = p;
					{
						const SelfScope selfScope3 {Ent (p)};
						// entity lf = VR_Flare_Launch(trace_endpos + '0 0 1', '1 0 0', 1, '0 0 0');
						lf = qc::VR_Flare_Launch (game::self (),
						                          G->trace_endpos + glm::vec3 (0.0f, 0.0f, 1.0f),
						                          glm::vec3 (1.0f, 0.0f, 0.0f),
						                          1.0f,
						                          glm::vec3 (0.0f, 0.0f, 0.0f))
						         .ofs ();
						// self = os9;
					}
					// VR_Flare_Stick(lf, '0 0 1', '1 0 0', FALSE);
					qc::VR_Flare_Stick (Ent (lf), glm::vec3 (0.0f, 0.0f, 1.0f), glm::vec3 (1.0f, 0.0f, 0.0f), 0.0f);
					// vr_flt_t0 = time;
					G->vr_flt_t0 = G->time;
					// dprint(sprintf("flaretest: a flare lying burning at %v, the corpse's middle %v\n", lf.origin, mid));
					bi::dprint (bi::sprintf (qstr::flaretest_a_flare_lying_burning_at, E (lf)->origin, mid));
					// VR_FLT_Next();
					qc::VR_FLT_Next ();
				}
				// else if(s == 10)
			}
			else if (s == 10.0f)
			{
				// entity cg2 = vr_flt_e;
				cg2 = G->vr_flt_e.ofs ();
				// if(cg2.burn_fire != world || time > vr_flt_t0 + 2)
				t0 = E (cg2)->burn_fire != G->world;
				if (!QI (t0))
				{
					t1 = G->time > (G->vr_flt_t0 + 2.0f);
				}
				if (t0 || t1)
				{
					// VR_FLT_Check(cg2.burn_fire != world, sprintf("a corpse on a flare lying burning: on fire %g after %.2f s",
					t0 = E (cg2)->burn_fire != G->world;
					// cg2.burn_fire != world, time - vr_flt_t0));
					bi::sprintf (qstr::a_corpse_on_a_flare_lying,
					             float (E (cg2)->burn_fire != G->world),
					             G->time - G->vr_flt_t0);
					qc::VR_FLT_Check (t0, Str (QI (F (OFS_RETURN))));
					// if(cg2.burn_fire) { remove(cg2.burn_fire); cg2.burn_fire = world; }
					if (E (cg2)->burn_fire)
					{
						bi::remove (E (cg2)->burn_fire);
						Ent (cg2).set (&qfields::burn_fire, G->world);
					}
					// VR_AGT_Remove(cg2);
					qc::VR_AGT_Remove (Ent (cg2));
					// VR_FLT_End();
					qc::VR_FLT_End ();
					// return;
					return;
				}
				// if(vr_flt_frames > 72 * 12) // (a safety net only: a stuck step)
			}
		}
	}
s777039:
	if (G->vr_flt_frames > 864.0f)
	{
		// VR_FLT_Check(FALSE, sprintf("step %g timed out", vr_flt_step));
		bi::sprintf (qstr::step_g_timed_out, G->vr_flt_step);
		qc::VR_FLT_Check (0.0f, Str (QI (F (OFS_RETURN))));
		// VR_FLT_End();
		qc::VR_FLT_End ();
	}
	// };
}

// vr_flaregun_test.qc:718
void VR_FlareGun_TestFrame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_FlareGun_TestFrame);
	float req, t0;
	int ternary;
	// float req = cvar_hget(cvarh_vr_flare_test);
	req = qbi::cvar_hget (G->cvarh_vr_flare_test);
	// if(req == 7 || req == 8 || req == 10)
	t0 = (req == 7.0f) || (req == 8.0f);
	if (t0 || (req == 10.0f))
	{
		// VR_FLC_Frame();
		qc::VR_FLC_Frame ();
		// return;
		return;
	}
	// vr_flc_frames = 0;
	G->vr_flc_frames = 0.0f;
	// if(req)
	if (req != 0.0f)
	{
		// cvar_set("vr_flare_test", "0");
		bi::cvar_set (qstr::vr_flare_test, qstr::n0);
		// vr_flt_player = VR_Player();
		G->vr_flt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// vr_npt_player = vr_flt_player; // (the nail pistol test's helpers: VR_NPT_Grunt)
		G->vr_npt_player = G->vr_flt_player;
		// if(!vr_flt_player) { dprint("flaretest: no player\n"); return; }
		if (!G->vr_flt_player)
		{
			bi::dprint (qstr::flaretest_no_player_nl);
			return;
		}
		// if(req >= 2 && req <= 4)
		if ((req >= 2.0f) && (req <= 4.0f))
		{
			// VR_FLT_Give(req);
			qc::VR_FLT_Give (req);
			// return;
			return;
		}
		// if(req == 6 || req == 9)
		if ((req == 6.0f) || (req == 9.0f))
		{
			// if(req == 9)
			if (req == 9.0f)
			{
				// lightstyle(0, "b"); // (9: the map's lights all but out: the flares light a dark room)
				bi::lightstyle (0.0f, qstr::b);
			}
			// VR_FLT_Scene();
			qc::VR_FLT_Scene ();
			// return;
			return;
		}
		// VR_Test_Begin(req == 5 ? "flaremuzzle" : "flaretest");
		if (req == 5.0f)
		{
			ternary = qstr::flaremuzzle.id ();
		}
		else
		{
			ternary = qstr::flaretest.id ();
		}
		qc::VR_Test_Begin (Str (ternary));
		// vr_flt_mode = req;
		G->vr_flt_mode = req;
		// vr_flt_grip = cvar_hget(cvarh_vr_weapon_grip_mode);
		G->vr_flt_grip = bi::hostpref (G->cvarh_vr_weapon_grip_mode);
		// vr_flt_stick = cvar_hget(cvarh_vr_flare_stick_time);
		G->vr_flt_stick = qbi::cvar_hget (G->cvarh_vr_flare_stick_time);
		// vr_flt_air = cvar_hget(cvarh_vr_flare_air_time);
		G->vr_flt_air = qbi::cvar_hget (G->cvarh_vr_flare_air_time);
		// vr_flt_fall = cvar_hget(cvarh_vr_flare_air_fall);
		G->vr_flt_fall = qbi::cvar_hget (G->cvarh_vr_flare_air_fall);
		// vr_flt_agfg = cvar_hget(cvarh_vr_agrunt_flaregun);
		G->vr_flt_agfg = qbi::cvar_hget (G->cvarh_vr_agrunt_flaregun);
		// vr_flt_dual = cvar_hget(cvarh_vr_agrunt_dual_chance);
		G->vr_flt_dual = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_chance);
		// cvar_set("vr_weapon_grip_mode", "1");
		bi::cvar_set (qstr::vr_weapon_grip_mode, qstr::n1);
		// vr_flt_notarget = (vr_flt_player.flags & FL_NOTARGET) != 0;
		G->vr_flt_notarget = (float)((int)E (G->vr_flt_player)->flags & (int)qk::FL_NOTARGET) != 0.0f;
		// vr_flt_player.flags = vr_flt_player.flags | FL_NOTARGET;
		G->vr_flt_player.set (&qfields::flags, (float)((int)E (G->vr_flt_player)->flags | (int)qk::FL_NOTARGET));
		// VR_NPT_Freeze(TRUE);
		qc::VR_NPT_Freeze (1.0f);
		// vr_flt_barrel0 = vr_flt_barrel1 = -1;
		G->vr_flt_barrel1 = -1.0f;
		G->vr_flt_barrel0 = -1.0f;
		// vr_flt_step = 1;
		G->vr_flt_step = 1.0f;
		// vr_flt_frames = 0;
		G->vr_flt_frames = 0.0f;
	}
	// if(!vr_flt_step) return;
	if (!QI (G->vr_flt_step))
	{
		return;
	}
	// entity os = self;
	// self = vr_flt_player;
	const SelfScope selfScope (G->vr_flt_player);
	// vr_flt_frames++;
	G->vr_flt_frames = G->vr_flt_frames + 1.0f;
	// if(vr_flt_mode == 5) { VR_FLM_Frame(); } else { VR_FLT_Frame(); }
	if (G->vr_flt_mode == 5.0f)
	{
		qc::VR_FLM_Frame (game::self ());
	}
	else
	{
		qc::VR_FLT_Frame ();
		// self = os;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_FLT_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Check (F (OFS_PARM0), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void VR_FLT_Next ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Next ();
	QCPP_DONEG ();
}
void VR_FLT_Trigger ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Trigger (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FLT_ClearFlares ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_ClearFlares ();
	QCPP_DONEG ();
}
void VR_FLT_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_End ();
	QCPP_DONEG ();
}
void VR_FLT_Ahead ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_FLT_Ahead (F (OFS_PARM0));
	QSETV (OFS_RETURN, r);
}
void VR_FLT_FlareAt ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FLT_FlareAt (QV (OFS_PARM0)).ofs ();
}
void VR_FLT_Give ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Give (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FLT_Scene ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Scene ();
	QCPP_DONEG ();
}
void VR_FLC_List ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLC_List (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_FLC_CrateUnder ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_FLC_CrateUnder (Ent (I (OFS_PARM0))).ofs ();
}
void VR_FLC_Tops ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLC_Tops (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_FLC_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLC_Frame ();
	QCPP_DONEG ();
}
void VR_FLM_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLM_Frame (game::self ());
	QCPP_DONEG ();
}
void VR_FLT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FLT_Frame ();
	QCPP_DONEG ();
}
void VR_FlareGun_TestFrame ()
{
	float* const qg = qcvm->globals;
	qc::VR_FlareGun_TestFrame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
