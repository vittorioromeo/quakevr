// vr_armedgrunt_test.cpp -- the game code of QuakeC's vr_armedgrunt_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "vr_armedkinds.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/cvars/vr_cvars_misc_g.hpp" // (vr_geomod_explosions)
#include "cvar.h"
#include "vr/vr_meleetell.hpp" // (meleeonly: test 79 quickens the swing)
#include "decls/vr_armedgrunt.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_armedgrunt_pose.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedgrunt_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agt_kills_by = 39429;
constexpr int vr_agt_row = 39436;
constexpr int vr_agt_player = 39399;
constexpr int parm0 = 4;
constexpr int cvarh_vr_agrunt_test_kind = 1781;
constexpr int parm1 = 7;
constexpr int v_right = 65;
constexpr int return_ = 1;
constexpr int parm2 = 10;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
constexpr int enemy = 75;
constexpr int classname = 28;
constexpr int flags = 76;
constexpr int vr_ag_act = 4037;
constexpr int vr_ag_act_kind = 4038;
constexpr int vr_ag_act_hand = 903;
constexpr int vr_ag_act_at = 4039;
constexpr int nextthink = 46;
constexpr int frame = 30;
constexpr int angles = 19;
constexpr int origin = 10;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGT_Kind = 20778;
constexpr int VR_AGT_Classname = 20779;
constexpr int VR_AGT_Wid = 20780;
constexpr int VR_AGT_Class = 20781;
constexpr int VR_AGT_Name = 20782;
constexpr int VR_AGT_Spawn = 20783;
constexpr int VR_AGT_Hunt = 20784;
constexpr int VR_AGT_NeedsDrawn = 20785;
constexpr int VR_AGT_Remove = 20786;
constexpr int VR_AGT_ClearWeapons = 20787;
constexpr int VR_AGT_ClearGibs = 20788;
constexpr int VR_AGT_HoldStart = 20789;
constexpr int VR_AGT_ClearShots = 20790;
constexpr int VR_AGT_Print = 20791;
constexpr int VR_AGT_Check = 20792;
constexpr int VR_AGT_LyingNear = 20793;
constexpr int VR_AGTest_Weapons = 20794;
constexpr int VR_AGT_HandToHeight = 20796;
constexpr int VR_AGTest_Yank = 20797;
constexpr int VR_AGTest_State = 20798;
constexpr int VR_AGTest_Blast = 20799;
constexpr int VR_AGTest_IdleRearm = 20800;
constexpr int VR_AGT_PoseRow = 20801;
constexpr int VR_AGTest_Dual = 20802;
constexpr int VR_AGT_SweepSwing = 20803;
constexpr int VR_AGT_SpawnPair = 20805;
constexpr int VR_AGTest_DualSpawns = 20806;
constexpr int VR_AGT_RemovePair = 20807;
constexpr int VR_AGT_PairCheck = 20808;
constexpr int VR_AGT_Volley = 20809;
constexpr int VR_AGTest_DualGuns = 20810;
constexpr int VR_AGT_SheetSet = 20811;
constexpr int VR_AGT_SheetPoseName = 20812;
constexpr int VR_AGT_SheetPose = 20813;
constexpr int VR_AGTest_Sheet = 20814;
constexpr int VR_AGTest_Frame = 20816;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm agtest {72488}; // "agtest"
constexpr game::StrImm agtest_s_nl {72406}; // "agtest: %s\n"
constexpr game::StrImm aim_ahead {72469}; // "aim ahead"
constexpr game::StrImm aim_down {72471}; // "aim down"
constexpr game::StrImm aim_left {72472}; // "aim left"
constexpr game::StrImm aim_right {72473}; // "aim right"
constexpr game::StrImm aim_up {72470}; // "aim up"
constexpr game::StrImm alive {56219}; // "alive"
constexpr game::StrImm arms_only {72480}; // "arms only"
constexpr game::StrImm blast_g_engagements_g_self_kills {72426}; // "blast: %g engagements, %g self-kills (%g gl, %g rl, %g pr..."
constexpr game::StrImm blast_g_s_g_shots_g {72431}; // "blast: #%g %s: %g shots, %g held, %s, %.0f from you"
constexpr game::StrImm blast_g_shots_g_held_0f {72427}; // "blast: %g shots, %g held, %.0f damage to you"
constexpr game::StrImm blow {54630}; // "blow"
constexpr game::StrImm body {57788}; // "body"
constexpr game::StrImm both_held {72454}; // "both held"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm clip_g_reserve_g_g_reloads {72411}; // "clip %g, reserve %g, %g reloads, %g disarms:"
constexpr game::StrImm colon {72407}; // ":"
constexpr game::StrImm dash {58150}; // "-"
constexpr game::StrImm dead {54776}; // "dead"
constexpr game::StrImm disarm_held_s_lying_s_with {72413}; // "disarm: held %s, lying %s with %g:"
constexpr game::StrImm drop_lying_s_with_g_held {72419}; // "drop: lying %s with %g (held %g):"
constexpr game::StrImm dual {72444}; // "dual:"
constexpr game::StrImm dual_blows_right_g_left_g {72438}; // "dual: blows right %g, left %g:"
constexpr game::StrImm dual_died_g_weapons_fell_your {72443}; // "dual: died: %g weapons fell (your hands %s, %s):"
constexpr game::StrImm dual_holds_s_left_g_and {72437}; // "dual: holds %s (left %g) and %s (left %g):"
constexpr game::StrImm dual_killed_health_g_holds_g {72442}; // "dual: killed: health %g, holds %g %g"
constexpr game::StrImm dual_left_disarmed_holds_s_left {72440}; // "dual: left disarmed: holds %s (left %g), second %s:"
constexpr game::StrImm dual_re_armed_g_pickups_second {72441}; // "dual: re-armed: %g pickups, second %s (left %g):"
constexpr game::StrImm dualspawn_g_of_g_dual_nail {72450}; // "dualspawn: %g of %g dual nail pistol grunts drew both guns:"
constexpr game::StrImm dualspawn_g_weapons_s_s_left {72452}; // "dualspawn %g: weapons %s, %s (left %g %g), %g not drawn (..."
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm empty_2 {57035}; // "empty"
constexpr game::StrImm every_weapon {72408}; // "every weapon:"
constexpr game::StrImm fists {55237}; // "fists"
constexpr game::StrImm front {72483}; // "front"
constexpr game::StrImm grabmain_nl {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59186}; // "-grabmain\n"
constexpr game::StrImm grenade {53559}; // "grenade"
constexpr game::StrImm guns {72468}; // "guns:"
constexpr game::StrImm guns_aims_2f_deg_off_one {72459}; // "guns: aims %.2f deg off (one gun) vs %.2f (two): x%.2f (w..."
constexpr game::StrImm guns_died_g_weapons_fell {72465}; // "guns: died: %g weapons fell:"
constexpr game::StrImm guns_fight_right_s_g_shots {72464}; // "guns: fight: right %s %g shots, left %s %g shots, %g relo..."
constexpr game::StrImm guns_kick_0f_deg_s_at {72463}; // "guns: kick (%.0f deg/s at Heft 0.5): two super nailguns' ..."
constexpr game::StrImm guns_kick_shot_g_two_super {72462}; // "guns: kick: shot %g: two super nailguns' aim up %.2f deg ..."
constexpr game::StrImm guns_kicks_deg_s_a_shot {72461}; // "guns: kicks (deg/s a shot in one hand): shotgun %.0f, sup..."
constexpr game::StrImm guns_penalty_0_two_shotguns_pellets {72460}; // "guns: penalty 0: two shotguns' pellets %.2f deg off (one ..."
constexpr game::StrImm guns_penalty_g_pellets_2f_deg {72458}; // "guns: penalty %g: pellets %.2f deg off (one gun) vs %.2f ..."
constexpr game::StrImm guns_pickup_0_left_hand_s {72466}; // "guns: pickup 0: left hand %s:"
constexpr game::StrImm guns_pickup_1_g_pickups_left {72467}; // "guns: pickup 1: %g pickups, left hand %s:"
constexpr game::StrImm guns_s_s_s_left_s {72453}; // "guns: %s + %s: %s (left %s):"
constexpr game::StrImm guns_the_big_ones_pair_rocket {72456}; // "guns: the big ones pair: rocket launcher %g, Laser Cannon..."
constexpr game::StrImm guns_these_pair_grenade_launcher_g {72457}; // "guns: these pair: grenade launcher %g, thunderbolt %g, pr..."
constexpr game::StrImm idle {56055}; // "idle"
constexpr game::StrImm killed_itself {72432}; // "killed itself"
constexpr game::StrImm missile {55215}; // "missile"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_2 {45497}; // "0"
constexpr game::StrImm n0_5 {58905}; // "0.5"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1_2 {54936}; // "-1"
constexpr game::StrImm n1_3 {45459}; // "1"
constexpr game::StrImm n2 {54925}; // "2"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm none {53498}; // "none"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm one {72455}; // "one"
constexpr game::StrImm pain {72475}; // "pain"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm rearm_frame_g_enemy_s_health {72414}; // "rearm: frame %g, enemy %s, health %g, a weapon %.0f away ..."
constexpr game::StrImm rearm_idle_g_pickups_holds_s {72433}; // "rearm idle: %g pickups, holds %s, enemy %s, after %.1f s:"
constexpr game::StrImm rearm_next_think_in_g_knockdown {72415}; // "rearm: next think in %g, knockdown %g, movetype %g, seek ..."
constexpr game::StrImm rearm_s_g_pickups_holds_s {72416}; // "rearm (%s): %g pickups, holds %s:"
constexpr game::StrImm reload_g_shots_g_reloads_clip {72412}; // "reload: %g shots, %g reloads, clip %g, reserve %g:"
constexpr game::StrImm run {70903}; // "run"
constexpr game::StrImm s_code_g {72409}; // "%s (code %g)"
constexpr game::StrImm s_g_shots_g_blows_g {72410}; // "%s: %g shots, %g blows, %g damage to you, "
constexpr game::StrImm scratch5 {72436}; // "scratch5"
constexpr game::StrImm sequence {72420}; // "sequence:"
constexpr game::StrImm sheet_done {72484}; // "sheet: done"
constexpr game::StrImm sheet_s_s_set_g_s {72477}; // "sheet: %s %s, set %g %s: %s, %s (tag %g)"
constexpr game::StrImm side {72482}; // "side"
constexpr game::StrImm something {61190}; // "something"
constexpr game::StrImm state_g_armed_grunts {72425}; // "state: %g armed grunts"
constexpr game::StrImm state_s_at_v_the_grunt {72424}; // "state:   %s at %v (the grunt's origin + %v), angles %v, m..."
constexpr game::StrImm state_s_health_g_holds_s {72423}; // "state: %s health %g, holds %s (clip %g, reserve %g), its ..."
constexpr game::StrImm strike_eighth_g {72478}; // "strike eighth %g"
constexpr game::StrImm sweep_done {72449}; // "sweep: done"
constexpr game::StrImm sweep_held_s_health_g_frame {72448}; // "sweep: held: %s health %g frame %g model %s at %v"
constexpr game::StrImm sweep_s_holds_s_and_s {72447}; // "sweep: %s holds %s and %s; the second %s"
constexpr game::StrImm take_phase_g {72479}; // "take phase %g"
constexpr game::StrImm take_up {72474}; // "take up"
constexpr game::StrImm takes_guns {72417}; // "takes guns"
constexpr game::StrImm takes_no_guns {72418}; // "takes no guns"
constexpr game::StrImm test_g_over {72487}; // "test %g over:"
constexpr game::StrImm the_test_s_blow_on_its {72439}; // "the test's blow on its left hand's weapon"
constexpr game::StrImm three_quarter {72481}; // "three-quarter"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm vr_agrunt_aim_error {51224}; // "vr_agrunt_aim_error"
constexpr game::StrImm vr_agrunt_disarm {51261}; // "vr_agrunt_disarm"
constexpr game::StrImm vr_agrunt_dual_penalty {51270}; // "vr_agrunt_dual_penalty"
constexpr game::StrImm vr_agrunt_dual_pickup {51271}; // "vr_agrunt_dual_pickup"
constexpr game::StrImm vr_agrunt_ik_err_nl {72446}; // "vr_agrunt_ik_err\n"
constexpr game::StrImm vr_agrunt_ik_tag {72445}; // "vr_agrunt_ik_tag"
constexpr game::StrImm vr_agrunt_parry_disarm {51307}; // "vr_agrunt_parry_disarm"
constexpr game::StrImm vr_agrunt_reserve {51390}; // "vr_agrunt_reserve"
constexpr game::StrImm vr_agrunt_strike_shoulder {51436}; // "vr_agrunt_strike_shoulder"
constexpr game::StrImm vr_agrunt_strike_torso {51437}; // "vr_agrunt_strike_torso"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_test_kind {51443}; // "vr_agrunt_test_kind"
constexpr game::StrImm vr_agrunt_tug {51454}; // "vr_agrunt_tug"
constexpr game::StrImm vr_agrunt_weapon_probe_nl {72451}; // "vr_agrunt_weapon_probe\n"
constexpr game::StrImm vr_agrunt_weapon_undrawn {51522}; // "vr_agrunt_weapon_undrawn"
constexpr game::StrImm vr_agt_sheet_target {72476}; // "vr_agt_sheet_target"
constexpr game::StrImm vr_mock_fast {52685}; // "vr_mock_fast"
constexpr game::StrImm vr_mock_hand_lift {52686}; // "vr_mock_hand_lift"
constexpr game::StrImm vr_wofs_w_heft_05 {53393}; // "vr_wofs_w_heft_05"
constexpr game::StrImm yank_the_hand_at_v_the {72421}; // "yank: the hand at %v, the gun at %v"
constexpr game::StrImm yank_your_main_hand_s_the {72422}; // "yank:your main hand %s, the grunt holds %s:"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// The armed humanoids' tests (vr_agrunt_test) written before deathgun count the weapons falling as one dies: they run
// with it off, as then (271 sets its own); vr_agrunt_deathgun as it was before the run, -1 not set aside.
float deathgunKeptForTests = -1.0f;

// vr_agrunt_test `t` begins: deathgun off but for its own test.
void VR_AG_DeathGunTestsBegin (float t)
{
	if (t == 271.0f || deathgunKeptForTests >= 0.0f)
	{
		return;
	}
	deathgunKeptForTests = qvr::vr_agrunt_deathgun.value;
	Cvar_SetValueQuick (&qvr::vr_agrunt_deathgun, 0.0f);
}

// ... it is over: deathgun as it was.
void VR_AG_DeathGunTestsEnd ()
{
	if (deathgunKeptForTests < 0.0f)
	{
		return;
	}
	Cvar_SetValueQuick (&qvr::vr_agrunt_deathgun, deathgunKeptForTests);
	deathgunKeptForTests = -1.0f;
}

// The vr_agrunt_test tests written before altammo (each but its own, 277) spawn their guns plain: the chance set aside
// while one runs, -1 not set aside.
float chanceKeptForTests = -1.0f;

void VR_AG_AltAmmoTestsBegin (float t)
{
	if (t == 277.0f || chanceKeptForTests >= 0.0f)
	{
		return;
	}
	chanceKeptForTests = qvr::vr_agrunt_altammo_chance.value;
	Cvar_SetValueQuick (&qvr::vr_agrunt_altammo_chance, 0.0f);
}

void VR_AG_AltAmmoTestsEnd ()
{
	if (chanceKeptForTests < 0.0f)
	{
		return;
	}
	Cvar_SetValueQuick (&qvr::vr_agrunt_altammo_chance, chanceKeptForTests);
	chanceKeptForTests = -1.0f;
}

// vr_agrunt_test 47 (agammo) fights one enemy after another on one patch of floor, you held in place: since the
// destructible world is on by default, its launchers' craters took the later axes' enemies 58 units under you, out of
// reach of any blow. The weapons tests (1, 12) and ragaim (248) go through the launchers half way too: in 1 you stood in
// a pit 83 to 110 units deep for the last two guns, out of their line, and in 248 the later guns' lines ended in the
// craters' rims. Blasts carve nothing while these run; -1 not set aside.
float blastCarveKeptForTests = -1.0f;

static bool VR_AG_WantsWholeFloor (float t)
{
	return t == 1.0f || t == 12.0f || t == 47.0f || t == 248.0f || t == 291.0f || t == 299.0f;
}

void VR_AG_BlastCarveTestsBegin (float t)
{
	if (!VR_AG_WantsWholeFloor (t) || blastCarveKeptForTests >= 0.0f)
	{
		return;
	}
	blastCarveKeptForTests = qvr::vr_geomod_explosions.value;
	Cvar_SetValueQuick (&qvr::vr_geomod_explosions, 0.0f);
}

void VR_AG_BlastCarveTestsEnd ()
{
	if (blastCarveKeptForTests < 0.0f)
	{
		return;
	}
	Cvar_SetValueQuick (&qvr::vr_geomod_explosions, blastCarveKeptForTests);
	blastCarveKeptForTests = -1.0f;
}

// vr_armedgrunt_test.qc:477
void ArrayGet_vr_agt_kills_by (float __indexg)
{
	QCPP_ENTERF (25053);
	// float vr_agt_kills_by[3];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_agt_kills_by);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_agt_kills_by + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_agt_kills_by + 2);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 3.0f));
	QCPP_RETURNG (g::vr_agt_kills_by + 2);
	return;
}

// vr_armedgrunt_test.qc:477
void ArraySet_vr_agt_kills_by (float indexs___, float value___)
{
	QCPP_ENTERF (25054);
	// float vr_agt_kills_by[3];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 3.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_agt_kills_by[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_agt_kills_by[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_agt_kills_by[2] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_test.qc:592
void ArraySet_vr_agt_row (float indexs___, int value___)
{
	QCPP_ENTERF (25055);
	// entity vr_agt_row[4];
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 4.0f))
		{
			if (indexs___ < 1.0f)
			{
				G->vr_agt_row[0] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 2.0f)
			{
				G->vr_agt_row[1] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 3.0f)
			{
				G->vr_agt_row[2] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 4.0f)
			{
				G->vr_agt_row[3] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_test.qc:592
void ArrayGet_vr_agt_row (float __indexg)
{
	QCPP_ENTERF (25056);
	// entity vr_agt_row[4];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 1.0f)
		{
			QCPP_RETURNG (g::vr_agt_row);
			return;
		}
		if (__indexg < 2.0f)
		{
			QCPP_RETURNG (g::vr_agt_row + 1);
			return;
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (g::vr_agt_row + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::vr_agt_row + 3);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 4.0f));
	QCPP_RETURNG (g::vr_agt_row + 3);
	return;
}

// vr_armedgrunt_test.qc:1487
void ArrayGet_w1 (float __indexg)
{
	QCPP_ENTERF (25057);
	constexpr int l_w1 = 77501;
	// float w1[5];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_w1);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_w1 + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (l_w1 + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_w1 + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_w1 + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (l_w1 + 4);
	return;
}

// vr_armedgrunt_test.qc:1488
void ArrayGet_w2 (float __indexg)
{
	QCPP_ENTERF (25058);
	constexpr int l_w2 = 77506;
	// float w2[5];
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 3.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (l_w2);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (l_w2 + 1);
				return;
			}
		}
		if (__indexg < 3.0f)
		{
			QCPP_RETURNG (l_w2 + 2);
			return;
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (l_w2 + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (l_w2 + 4);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 5.0f));
	QCPP_RETURNG (l_w2 + 4);
	return;
}


// vr_armedgrunt_test.qc:26
float VR_AGT_Kind ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Kind);
	// float() VR_AGT_Kind = { return min(VR_AM_ROWS - 1, max(0, rint(cvar_hget(cvarh_vr_agrunt_test_kind)))); };
	F (OFS_PARM0) = G->cvarh_vr_agrunt_test_kind;
	QCPP_BUILTIN (697952, 1, 241); // cvar_hget
	F (OFS_PARM0) = F (OFS_RETURN);
	QCPP_BUILTIN (697954, 1, 32); // rint
	F (OFS_PARM0) = 0.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (697957, 2, 58); // max
	F (OFS_PARM0) = armed::rows - 1.0f;
	F (OFS_PARM1) = F (OFS_RETURN);
	QCPP_BUILTIN (697960, 2, 57); // min
	return F (OFS_RETURN);
}

// vr_armedgrunt_test.qc:28
Str VR_AGT_Classname ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Classname);
	// string() VR_AGT_Classname = { VR_AM_Row(VR_AGT_Kind()); return vr_am_classname; };
	qc::VR_AM_Row (qc::VR_AGT_Kind ());
	return G->vr_am_classname;
}

// vr_armedgrunt_test.qc:31
float VR_AGT_Wid (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Wid);
	// if(i == 0) { return -1; }
	if (i == 0.0f)
	{
		return -1.0f;
	}
	// if(i == 1) { return WID_AXE; }
	if (i == 1.0f)
	{
		return 2.0f;
	}
	// if(i == 2) { return WID_SWORD; }
	if (i == 2.0f)
	{
		return 13.0f;
	}
	// if(i == 3) { return WID_CROWBAR; }
	if (i == 3.0f)
	{
		return 17.0f;
	}
	// if(i == 4) { return WID_CHAINSAW; }
	if (i == 4.0f)
	{
		return 14.0f;
	}
	// if(i == 5) { return WID_MJOLNIR; }
	if (i == 5.0f)
	{
		return 3.0f;
	}
	// if(i == 6) { return WID_SHOTGUN; }
	if (i == 6.0f)
	{
		return 4.0f;
	}
	// if(i == 7) { return WID_SUPER_SHOTGUN; }
	if (i == 7.0f)
	{
		return 5.0f;
	}
	// if(i == 8) { return WID_NAILGUN; }
	if (i == 8.0f)
	{
		return 6.0f;
	}
	// if(i == 9) { return WID_SUPER_NAILGUN; }
	if (i == 9.0f)
	{
		return 7.0f;
	}
	// if(i == 10) { return WID_GRENADE_LAUNCHER; }
	if (i == 10.0f)
	{
		return 8.0f;
	}
	// if(i == 11) { return WID_ROCKET_LAUNCHER; }
	if (i == 11.0f)
	{
		return 10.0f;
	}
	// if(i == 12) { return WID_LIGHTNING; }
	if (i == 12.0f)
	{
		return 11.0f;
	}
	// if(i == 13) { return WID_LASER_CANNON; }
	if (i == 13.0f)
	{
		return 12.0f;
	}
	// if(i == 14) { return WID_PROXIMITY_GUN; }
	if (i == 14.0f)
	{
		return 9.0f;
	}
	// if(i == 15) { return WID_GRUNTGUN; }
	if (i == 15.0f)
	{
		return 15.0f;
	}
	// if(i == 16) { return WID_ENFRIFLE; }
	if (i == 16.0f)
	{
		return 16.0f;
	}
	// if(i == 17) { return WID_ADROCKET; }
	if (i == 17.0f)
	{
		return 20.0f;
	}
	// if(i == 18) { return WID_ADGRENADE; }
	if (i == 18.0f)
	{
		return 21.0f;
	}
	// if(i == 19) { return WID_ADPLASMA; }
	if (i == 19.0f)
	{
		return 22.0f;
	}
	// if(i == 20) { return WID_ADDEFENDER; }
	if (i == 20.0f)
	{
		return 23.0f;
	}
	// if(i == 21) { return WID_ADCENTURION; }
	if (i == 21.0f)
	{
		return 25.0f;
	}
	// if(i == 22) { return WID_ADPYRO; }
	if (i == 22.0f)
	{
		return 26.0f;
	}
	// if(i == 23) { return WID_ADFUMIGATOR; }
	if (i == 23.0f)
	{
		return 27.0f;
	}
	// if(i == 24) { return WID_ADCROSSBOW; }
	if (i == 24.0f)
	{
		return 28.0f;
	}
	// if(i == 25) { return VR_AG_CODE_SHADOWAXE; }
	if (i == 25.0f)
	{
		return G->VR_AG_CODE_SHADOWAXE_;
	}
	// if(i == 26) { return VR_AG_CODE_WIDOWMAKER; }
	if (i == 26.0f)
	{
		return G->VR_AG_CODE_WIDOWMAKER_;
	}
	// if(i == 27) { return VR_AG_CODE_PLASMAGUN; }
	if (i == 27.0f)
	{
		return G->VR_AG_CODE_PLASMAGUN_;
	}
	// return VR_AG_CODE_ADMELEE + (i - 27); // (28..37: kinds 1..10)
	return G->BOT_PARRY_NEAR_ + (i - 27.0f);
}

// vr_armedgrunt_test.qc:67
float VR_AGT_Class (float code)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Class);
	// if(code < 0) { return VR_AG_CLASS_FISTS; }
	if (code < 0.0f)
	{
		return 0.0f;
	}
	// VR_AG_Decode(code);
	qc::VR_AG_Decode (code);
	// return VR_AG_Class(vr_ag_dec_wid);
	return qc::VR_AG_Class (G->vr_ag_dec_wid);
}

// vr_armedgrunt_test.qc:73
Str VR_AGT_Name (float wid)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Name);
	int ternary;
	// string(float wid) VR_AGT_Name = { return wid < 0 ? "fists" : WeaponNameOf(wid, 0); };
	if (wid < 0.0f)
	{
		ternary = qstr::fists.id ();
		return Str (ternary);
	}
	ternary = qc::WeaponNameOf (wid, 0.0f).id ();
	return Str (ternary);
}

// vr_armedgrunt_test.qc:79
Ent VR_AGT_Spawn (float wid, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Spawn);
	int p, oldself, g_;
	glm::vec3 fw, at;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// makevectors(p.angles);
	bi::makevectors (E (p)->angles);
	// vector fw = v_forward;
	fw = G->v_forward;
	// fw_z = 0;
	fw.z = 0.0f;
	// fw = normalize(fw);
	fw = qbi::normalize (fw);
	// traceline(p.origin, p.origin + fw * dist, TRUE, p);
	bi::traceline (E (p)->origin, E (p)->origin + (fw * dist), G->TRUE_, Ent (p));
	// vector at = trace_endpos - fw * 24;
	at = G->trace_endpos - (fw * 24.0f);
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(p.origin - at);
	bi::vectoyaw (E (p)->origin - at);
	QSETF (G->self, fld::angles_y, 698097, F (OFS_RETURN));
	// self.weapon = wid;
	game::self ().set (&qfields::weapon, wid);
	// self.weapon2 = vr_agt_weapon2; // (the dual wielding test's left hand)
	game::self ().set (&qfields::weapon2, G->vr_agt_weapon2);
	// VR_AM_Spawn(VR_AGT_Kind());
	qc::VR_AM_Spawn (qc::VR_AGT_Kind ());
	// entity g = self;
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedgrunt_test.qc:103
void VR_AGT_Hunt (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Hunt);
	// entity oldself = self;
	// self = g;
	const SelfScope selfScope (g_);
	// self.enemy = vr_agt_player; // (first: an unarmed one's stand in that start looks for a weapon, and would not know you are near)
	game::self ().set (&qfields::enemy, G->vr_agt_player);
	// if(self.think == walkmonster_start_go)
	if (E (G->self)->think == G->walkmonster_start_go)
	{
		// walkmonster_start_go();
		qc::walkmonster_start_go ();
	}
	// self.enemy = vr_agt_player;
	game::self ().set (&qfields::enemy, G->vr_agt_player);
	// FoundTarget();
	qc::FoundTarget (game::self ());
	// self = oldself;
	// };
}

// vr_armedgrunt_test.qc:121
void VR_AGT_NeedsDrawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_NeedsDrawn);
	bool t0;
	// if(cvar_hget(cvarh_vr_mock_fast) >= 2)
	t0 = qbi::cvar_hget (G->cvarh_vr_mock_fast) >= 2.0f;
	if (t0)
	{
		// vr_agt_was_undrawn = TRUE;
		G->vr_agt_was_undrawn = G->TRUE_;
		// cvar_set("vr_mock_fast", "1");
		bi::cvar_set (qstr::vr_mock_fast, qstr::n1);
	}
	// };
}

// vr_armedgrunt_test.qc:130
void VR_AGT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Remove);
	// if(g.vr_ag_prop)
	if (E (g_)->vr_ag_prop)
	{
		// g.vr_ag_prop.weaponinst = world;
		E (g_)->vr_ag_prop.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop);
		bi::remove (E (g_)->vr_ag_prop);
	}
	// g.vr_ag_prop = world;
	g_.set (&qfields::vr_ag_prop, G->world);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// g.vr_ag_prop2.weaponinst = world;
		E (g_)->vr_ag_prop2.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop2);
		bi::remove (E (g_)->vr_ag_prop2);
	}
	// g.vr_ag_prop2 = world;
	g_.set (&qfields::vr_ag_prop2, G->world);
	// remove(g);
	bi::remove (g_);
	// };
}

// vr_armedgrunt_test.qc:148
void VR_AGT_ClearWeapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_ClearWeapons);
	int e, n;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = find(e, classname, "thrown_weapon");
		n = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		// remove(e);
		bi::remove (Ent (e));
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedgrunt_test.qc:162
void VR_AGT_ClearGibs ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_ClearGibs);
	float t0, t1;
	int e, n;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = nextent(e);
		n = bi::nextent (Ent (e)).ofs ();
		// if((VR_Scene_Kind(e) & VR_SCENE_GIBS) && e.carry_player == world)
		F (OFS_RETURN) = qc::VR_Scene_Kind (Ent (e));
		t0 = (float)((int)F (OFS_RETURN) & (int)G->TRUE_);
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (e)->carry_player == G->world;
		}
		if (t0 && t1)
		{
			// VR_Scene_Remove(e);
			qc::VR_Scene_Remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedgrunt_test.qc:181
void VR_AGT_HoldStart ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_HoldStart);
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(!vr_agt_start_set)
	if (!QI (G->vr_agt_start_set))
	{
		// vr_agt_start = p.origin;
		G->vr_agt_start = E (p)->origin;
		// vr_agt_start_set = TRUE;
		G->vr_agt_start_set = G->TRUE_;
		// return;
		return;
	}
	// setorigin(p, vr_agt_start);
	bi::setorigin (Ent (p), G->vr_agt_start);
	// p.velocity = '0 0 0';
	Ent (p).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// };
}

// vr_armedgrunt_test.qc:196
void VR_AGT_ClearShots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_ClearShots);
	int t1 = I (87669); // (read before written on a path: the VM's slot)
	int e, n, t0;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity n = nextent(e);
		n = bi::nextent (Ent (e)).ofs ();
		// if(e.classname == "grenade" || e.classname == "missile" || e.classname == "proximity_grenade")
		t0 = QI (QCPP_SEQ (E (e)->classname, qstr::grenade));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::missile));
		}
		t0 = QI (QF (t0) || QF (t1));
		if (!t0)
		{
			t1 = QI (QCPP_SEQ (E (e)->classname, qstr::proximity_grenade));
		}
		if (QF (t0) || QF (t1))
		{
			// remove(e);
			bi::remove (Ent (e));
		}
		// e = n;
		e = n;
	}
	// }
	// };
}

// vr_armedgrunt_test.qc:209
void VR_AGT_Print (Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Print);
	// void(string s) VR_AGT_Print = { bprint(sprintf("agtest: %s\n", s)); };
	bi::bprint (bi::sprintf (qstr::agtest_s_nl, s));
}

// vr_armedgrunt_test.qc:213
void VR_AGT_Check (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Check);
	float t0;
	// if(substring(what, strlen(what) - 1, 1) == ":") { what = substring(what, 0, strlen(what) - 1); } // (older "<what>:")
	t0 = bi::strlen (what) - 1.0f;
	t0 = QCPP_SEQ (bi::substring (what, t0, 1.0f).id (), qstr::colon);
	if (QI (t0))
	{
		t0 = bi::strlen (what) - 1.0f;
		what = bi::substring (what, 0.0f, t0);
	}
	// VR_Test_Check(ok, what);
	qc::VR_Test_Check (ok, what);
	// };
}

// vr_armedgrunt_test.qc:220
Ent VR_AGT_LyingNear (glm::vec3 at)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_LyingNear);
	float bestDist;
	int best, e;
	bool t0;
	// entity best = world;
	best = G->world.ofs ();
	// float bestDist = 96;
	bestDist = 96.0f;
	// entity e = find(world, classname, "thrown_weapon");
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(vlen(e.origin - at) < bestDist)
		t0 = qbi::vlen (E (e)->origin - at) < bestDist;
		if (t0)
		{
			// best = e;
			best = e;
			// bestDist = vlen(e.origin - at);
			bestDist = qbi::vlen (E (e)->origin - at);
		}
		// e = find(e, classname, "thrown_weapon");
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_armedgrunt_test.qc:237
void VR_AGTest_Weapons ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Weapons);
	float ternary, wid, c, dist, ternary_77504, ternary_77505, dmg, t0;
	int g_, nm, ternary_77508;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agt_index >= (cvar_hget(cvarh_vr_agrunt_test) == 1 ? VR_AGT_COUNT : VR_AGT_ALL))
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test) == 1.0f;
		if (QI (t0))
		{
			ternary = G->QVR_PARTICLE_PRESET_CONTACTSPARKS_;
		}
		else
		{
			ternary = G->IID_MULTI_ROCKETS_;
		}
		if (G->vr_agt_index >= ternary)
		{
			// VR_Test_VerdictPart("every weapon:");
			qc::VR_Test_VerdictPart (qstr::every_weapon);
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// VR_AGT_ClearShots();
		qc::VR_AGT_ClearShots ();
		// VR_AGT_ClearGibs();
		qc::VR_AGT_ClearGibs ();
		// VR_AGT_HoldStart();
		qc::VR_AGT_HoldStart ();
		// float wid = VR_AGT_Wid(vr_agt_index);
		wid = qc::VR_AGT_Wid (G->vr_agt_index);
		// float c = VR_AGT_Class(wid);
		c = qc::VR_AGT_Class (wid);
		// float dist = (c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS) ? 70 : c == VR_AG_CLASS_EXPLOSIVE ? 360 : 240;
		if ((c == 1.0f) || (c == 0.0f))
		{
			ternary_77504 = 70.0f;
		}
		else
		{
			if (c == 3.0f)
			{
				ternary_77505 = 360.0f;
			}
			else
			{
				ternary_77505 = 240.0f;
			}
			ternary_77504 = ternary_77505;
		}
		dist = ternary_77504;
		// vr_agt_grunt = VR_AGT_Spawn(wid, dist);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (wid, dist);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.6;
		G->vr_agt_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_dmg0 = vr_ag_player_dmg;
		G->vr_agt_dmg0 = G->vr_ag_player_dmg;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 5;
		G->vr_agt_until = G->time + 5.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && g.health > 0)
	if (G->time < G->vr_agt_until && E (g_)->health > 0.0f)
	{
		// return;
		return;
	}
	// float dmg = vr_ag_player_dmg - vr_agt_dmg0;
	dmg = G->vr_ag_player_dmg - G->vr_agt_dmg0;
	// string nm = g.vr_ag_prop ? g.vr_ag_prop.netname : sprintf("%s (code %g)", VR_AGT_Name(g.vr_ag_lastwid), g.vr_ag_code);
	if (E (g_)->vr_ag_prop)
	{
		ternary_77508 = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		I (OFS_RETURN) = qc::VR_AGT_Name (E (g_)->vr_ag_lastwid).id ();
		ternary_77508 = bi::sprintf (qstr::s_code_g, F (OFS_RETURN), E (g_)->vr_ag_code).id ();
	}
	nm = ternary_77508;
	// g.vr_ag_strikes, dmg), sprintf("clip %g, reserve %g, %g reloads, %g disarms:",
	bi::sprintf (qstr::s_g_shots_g_blows_g, nm, E (g_)->vr_ag_total_shots, E (g_)->vr_ag_strikes, dmg);
	// g.vr_ag_prop.weaponinst.wi_clip, g.vr_ag_reserve, g.vr_ag_reloads, g.vr_ag_disarms)), dmg > 0);
	F (OFS_PARM1) = E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_clip;
	F (OFS_PARM2) = E (g_)->vr_ag_reserve;
	F (OFS_PARM3) = E (g_)->vr_ag_reloads;
	F (OFS_PARM4) = E (g_)->vr_ag_disarms;
	I (OFS_PARM0) = qstr::clip_g_reserve_g_g_reloads.id ();
	t0 = F (OFS_RETURN);
	QCPP_BUILTIN (698369, 5, 65); // sprintf
	qc::VR_AGT_Check (Str (QI (bi::strcat (Str (QI (t0)), Str (QI (F (OFS_RETURN)))).bits ())), float (dmg > 0.0f));
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_index = vr_agt_index + 1;
	G->vr_agt_index = G->vr_agt_index + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// if(cvar_hget(cvarh_vr_agrunt_test) >= 100)
	t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test) >= 100.0f;
	if (QI (t0))
	{
		// cvar_set("vr_agrunt_test", "0"); // (one weapon's)
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_test.qc:288
void VR_AGTest_Sequence ()
{
	QCPP_ENTERF (20795);
	float t2 = F (87669); // (read before written on a path: the VM's slot)
	float ternary_77511, takes, t0;
	int t3 = I (87679); // (read before written on a path: the VM's slot)
	int g_, p, w, ternary, ternary_77509, lying, ternary_77513, ternary_77514, ternary_77515, w2, ternary_77520;
	glm::vec3 hat, hq, at;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// cvar_set("vr_agrunt_reserve", "1");
		bi::cvar_set (qstr::vr_agrunt_reserve, qstr::n1);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 200);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 200.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.6;
		G->vr_agt_until = G->time + 0.600000024f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			QCPP_LEAVE ();
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 25;
		G->vr_agt_until = G->time + 25.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 2) // fires its clip out, reloads
	if (G->vr_agt_step == 2.0f)
	{
		// if(g.vr_ag_reloads < 1 && time < vr_agt_until) { return; }
		if ((E (g_)->vr_ag_reloads < 1.0f) && (G->time < G->vr_agt_until))
		{
			QCPP_LEAVE ();
			return;
		}
		// g.vr_ag_prop.weaponinst.wi_clip, g.vr_ag_reserve), g.vr_ag_reloads >= 1 && g.vr_ag_prop.weaponinst.wi_clip > 0);
		bi::sprintf (qstr::reload_g_shots_g_reloads_clip,
		             G->vr_ag_shots_fired,
		             E (g_)->vr_ag_reloads,
		             E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_clip,
		             E (g_)->vr_ag_reserve);
		t0 = E (g_)->vr_ag_reloads >= 1.0f;
		t2 = F (OFS_RETURN);
		if (QI (t0))
		{
			t3 = QI (E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_clip > 0.0f);
		}
		qc::VR_AGT_Check (Str (QI (t2)), float (t0 && QF (t3)));
		// vr_agt_clip = g.vr_ag_prop.weaponinst.wi_clip;
		G->vr_agt_clip = E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_clip;
		// vector hat = g.vr_ag_prop.origin;
		hat = E (E (g_)->vr_ag_prop)->origin;
		// vector hq = disarmhull(g.vr_ag_prop, 0, hat, hat, 0);
		hq = bi::disarmhull (E (g_)->vr_ag_prop, 0.0f, hat, hat, 0.0f);
		// if(hq_z > 0)
		if (hq.z > 0.0f)
		{
			// hat = disarmhull(g.vr_ag_prop, 20, '0 0 0', '0 0 0', 0);
			hat = bi::disarmhull (E (g_)->vr_ag_prop, 20.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
		}
		// VR_Hit_SetZone(g, 0, hat);
		qc::VR_Hit_SetZone (Ent (g_), 0.0f, hat);
		// T_Damage(g, p, p, 12);
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 12.0f);
		// hit_targ = world;
		G->hit_targ = G->world;
		// entity w = VR_AGT_LyingNear(g.origin);
		w = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		// VR_AGT_Check(sprintf("disarm: held %s, lying %s with %g:", g.vr_ag_prop ? "something" : "nothing",
		if (E (g_)->vr_ag_prop)
		{
			ternary = qstr::something.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
			// w ? w.netname : "nothing", w.weaponinst.wi_clip), !g.vr_ag_prop && w && w.weaponinst.wi_clip == vr_agt_clip);
		}
		if (w)
		{
			ternary_77509 = E (w)->netname.id ();
		}
		else
		{
			ternary_77509 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::disarm_held_s_lying_s_with, ternary, ternary_77509, E (E (w)->weaponinst)->wi_clip);
		t2 = F (OFS_RETURN);
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop) && QF (w);
		if (QI (t0))
		{
			t3 = QI (E (E (w)->weaponinst)->wi_clip == G->vr_agt_clip);
		}
		qc::VR_AGT_Check (Str (QI (t2)), float (t0 && QF (t3)));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 12;
		G->vr_agt_until = G->time + 12.0f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 3) // goes back for it
	if (G->vr_agt_step == 3.0f)
	{
		// if((!g.vr_ag_prop || g.vr_ag_pickups < 1) && time < vr_agt_until && g.health > 0) { return; }
		t0 = QCPP_ENOT (E (g_)->vr_ag_prop) || E (g_)->vr_ag_pickups < 1.0f;
		t2 = G->time < G->vr_agt_until;
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (g_)->health > 0.0f;
		}
		if (t0 && t2)
		{
			QCPP_LEAVE ();
			return;
		}
		// entity lying = VR_AGT_LyingNear(g.origin);
		lying = qc::VR_AGT_LyingNear (E (g_)->origin).ofs ();
		// g.enemy.classname, g.health, lying ? vlen(lying.origin - g.origin) : -1, vlen(lying.velocity), lying.vr_depleted));
		t0 = E (g_)->enemy.bits ();
		if (lying)
		{
			t2 = qbi::vlen (E (lying)->origin - E (g_)->origin);
			ternary_77511 = t2;
		}
		else
		{
			ternary_77511 = -1.0f;
		}
		F (OFS_RETURN) = qbi::vlen (E (lying)->velocity);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::rearm_frame_g_enemy_s_health,
		                 E (g_)->frame,
		                 E (QI (t0))->classname.bits (),
		                 E (g_)->health,
		                 ternary_77511,
		                 F (OFS_RETURN),
		                 E (lying)->vr_depleted)
		        .bits ())));
		// VR_AGT_Print(sprintf("rearm: next think in %g, knockdown %g, movetype %g, seek %s, seek next in %g", g.nextthink - time,
		// g.vr_knockdown, g.movetype, g.vr_ag_seek.classname, g.vr_ag_seek_next - time));
		t3 = QI (E (g_)->vr_ag_seek_next - G->time);
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::rearm_next_think_in_g_knockdown,
		                 E (g_)->nextthink - G->time,
		                 E (g_)->vr_knockdown,
		                 E (g_)->movetype,
		                 E (E (g_)->vr_ag_seek)->classname.bits (),
		                 t3)
		        .bits ())));
		// float takes = VR_AM_Takes(g, WID_SHOTGUN);
		takes = qc::VR_AM_Takes (Ent (g_), 4.0f);
		// VR_AGT_Check(sprintf("rearm (%s): %g pickups, holds %s:", takes ? "takes guns" : "takes no guns", g.vr_ag_pickups,
		if (takes != 0.0f)
		{
			ternary_77513 = qstr::takes_guns.id ();
		}
		else
		{
			ternary_77513 = qstr::takes_no_guns.id ();
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"),
		}
		if (E (g_)->vr_ag_prop)
		{
			ternary_77514 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77514 = qstr::nothing.id ();
		}
		bi::sprintf (qstr::rearm_s_g_pickups_holds_s, ternary_77513, E (g_)->vr_ag_pickups, ternary_77514);
		// takes ? (g.vr_ag_pickups >= 1 && g.vr_ag_prop != world) : (g.vr_ag_pickups == 0 && !g.vr_ag_prop));
		t2 = F (OFS_RETURN);
		if (takes != 0.0f)
		{
			t0 = E (g_)->vr_ag_pickups >= 1.0f;
			if (QI (t0))
			{
				t3 = QI (E (g_)->vr_ag_prop != G->world);
			}
			ternary_77515 = QI (t0 && QF (t3));
		}
		else
		{
			t0 = E (g_)->vr_ag_pickups == 0.0f;
			if (QI (t0))
			{
				t3 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
			}
			ternary_77515 = QI (t0 && QF (t3));
		}
		qc::VR_AGT_Check (Str (QI (t2)), QF (ternary_77515));
		// if(takes)
		t0 = takes != 0.0f;
		if (QI (t0))
		{
			// vr_agt_clip = g.vr_ag_prop.weaponinst.wi_clip; // (else the clip it was knocked out with)
			t0 = E (E (g_)->vr_ag_prop)->weaponinst.bits ();
			G->vr_agt_clip = E (QI (t0))->wi_clip;
		}
		// vector at = g.origin;
		at = E (g_)->origin;
		// T_Damage(g, p, p, 200);
		qc::T_Damage (Ent (g_), Ent (p), Ent (p), 200.0f);
		// entity w2 = VR_AGT_LyingNear(at);
		w2 = qc::VR_AGT_LyingNear (at).ofs ();
		// if(!takes)
		if (!QI (takes))
		{
			// w2 = find(world, classname, "thrown_weapon");
			w2 = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
			// while(w2 && w2.weapon != WID_SHOTGUN)
			for (;;)
			{
				QCPP_LOOP ();
				if (w2)
				{
					t0 = E (w2)->weapon != 4.0f;
				}
				t0 = QF (w2) && t0;
				if (!QI (t0))
					break;
				// w2 = find(w2, classname, "thrown_weapon");
				w2 = bi::find (Ent (w2), fld::classname, qstr::thrown_weapon).ofs ();
			}
			// }
		}
		// VR_AGT_Check(sprintf("drop: lying %s with %g (held %g):", w2 ? w2.netname : "nothing", w2.weaponinst.wi_clip, vr_agt_clip),
		if (w2)
		{
			ternary_77520 = E (w2)->netname.id ();
		}
		else
		{
			ternary_77520 = qstr::nothing.id ();
		}
		// w2 && w2.weapon == WID_SHOTGUN && w2.weaponinst.wi_clip == vr_agt_clip);
		t0 = bi::sprintf (qstr::drop_lying_s_with_g_held, ternary_77520, E (E (w2)->weaponinst)->wi_clip, G->vr_agt_clip)
		         .bits ();
		if (w2)
		{
			t2 = E (w2)->weapon == 4.0f;
		}
		t2 = QF (w2) && t2;
		if (QI (t2))
		{
			t3 = QI (E (E (w2)->weaponinst)->wi_clip == G->vr_agt_clip);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t2 && QF (t3)));
		// VR_Test_VerdictPart("sequence:");
		qc::VR_Test_VerdictPart (qstr::sequence);
		// cvar_set("vr_agrunt_reserve", "2");
		bi::cvar_set (qstr::vr_agrunt_reserve, qstr::n2);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_test.qc:379
void VR_AGT_HandToHeight (Ent p, float z)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_HandToHeight);
	float dz, t0, t1;
	// float dz = z - p.handpos_z;
	dz = z - E (p)->handpos.z;
	// if(fabs(dz) > 1)
	t0 = qbi::fabs (dz) > 1.0f;
	if (QI (t0))
	{
		// cvar_set("vr_mock_hand_lift", ftos(cvar_hget(cvarh_vr_mock_hand_lift) + dz / VRMetersToUnits()));
		t0 = qbi::cvar_hget (G->cvarh_vr_mock_hand_lift);
		t1 = dz / qc::VRMetersToUnits ();
		bi::cvar_set (qstr::vr_mock_hand_lift, Str (QI (bi::ftos (t0 + t1).bits ())));
	}
	// };
}

// vr_armedgrunt_test.qc:390
void VR_AGTest_Yank ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Yank);
	float t0;
	int t1 = I (87669); // (read before written on a path: the VM's slot)
	int t2 = I (87679); // (read before written on a path: the VM's slot)
	int g_, p, ternary;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// p.weapon = WID_FIST; // (the main hand empty)
		Ent (p).set (&qfields::weapon, 0.0f);
		// p.weaponinst = world;
		Ent (p).set (&qfields::weaponinst, G->world);
		// p.weaponflags = 0;
		Ent (p).set (&qfields::weaponflags, 0.0f);
		// cvar_set("vr_agrunt_tug", "0"); // (the grab at once: the tug-of-war is vr_agrunt_test 21..23)
		bi::cvar_set (qstr::vr_agrunt_tug, qstr::n0);
		// cvar_set("vr_mock_hand_lift", "0");
		bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 100); // (out of the hand's reach until it is brought there)
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 100.0f);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// VR_AGT_HandToHeight(p, g.vr_ag_prop.origin_z); // (its kind's gun height: an enforcer's is higher)
		qc::VR_AGT_HandToHeight (Ent (p), E (E (g_)->vr_ag_prop)->origin.z);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.3;
		G->vr_agt_until = G->time + 0.300000012f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGPT_ToHand(g, p);
		qc::VR_AGPT_ToHand (Ent (g_), Ent (p));
		// VR_AGT_Print(sprintf("yank: the hand at %v, the gun at %v", p.handpos, g.vr_ag_prop.origin));
		qc::VR_AGT_Print (Str (
		    QI (bi::sprintf (qstr::yank_the_hand_at_v_the, E (p)->handpos, E (E (g_)->vr_ag_prop)->origin).bits ())));
		// p.mainhand_lastgrabtime = time;
		Ent (p).set (&qfields::mainhand_lastgrabtime, G->time);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 3;
		G->vr_agt_until = G->time + 3.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && p.weapon != WID_SHOTGUN)
	t0 = G->time < G->vr_agt_until;
	if (QI (t0))
	{
		t1 = QI (E (p)->weapon != 4.0f);
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// cvar_set("vr_mock_hand_lift", "0");
	bi::cvar_set (qstr::vr_mock_hand_lift, qstr::n0);
	// localcmd("-grabmain\n");
	bi::localcmd (qstr::grabmain_nl_2);
	// VR_AGT_Check(sprintf("yank:your main hand %s, the grunt holds %s:", VR_AGT_Name(p.weapon),
	I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon).id ();
	// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing"), p.weapon == WID_SHOTGUN && !g.vr_ag_prop);
	t1 = QI (F (OFS_RETURN));
	if (E (g_)->vr_ag_prop)
	{
		ternary = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = qstr::nothing.id ();
	}
	bi::sprintf (qstr::yank_your_main_hand_s_the, t1, ternary);
	t0 = E (p)->weapon == 4.0f;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (g_)->vr_ag_prop));
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && QF (t2)));
	// cvar_set("vr_agrunt_tug", "1");
	bi::cvar_set (qstr::vr_agrunt_tug, qstr::n1);
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_test.qc:446
void VR_AGTest_State ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_State);
	float n, ternary_77503, t0, t2;
	int e, q, ternary, t1;
	glm::vec3 v0;
	// float n = 0;
	n = 0.0f;
	// entity e = find(world, classname, VR_AGT_Classname());
	I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
	e = bi::find (G->world, fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.vr_ag)
		if (E (e)->vr_ag != 0.0f)
		{
			// n = n + 1;
			n = n + 1.0f;
			// entity q = e.vr_ag_prop;
			q = E (e)->vr_ag_prop.ofs ();
			// VR_AGT_Name(e.vr_ag_wid), e.health, q ? q.netname : "nothing", q.weaponinst.wi_clip,
			t0 = qc::VR_AGT_Name (E (e)->vr_ag_wid).bits ();
			if (q)
			{
				ternary = E (q)->netname.id ();
			}
			else
			{
				ternary = qstr::nothing.id ();
			}
			t1 = E (q)->weaponinst.ofs ();
			// e.vr_ag_reserve, q ? vlen(q.origin - VR_AM_Hand(e)) : -1));
			if (q)
			{
				v0 = E (q)->origin;
				t2 = qbi::vlen (v0 - qc::VR_AM_Hand (Ent (e)));
				ternary_77503 = t2;
			}
			else
			{
				ternary_77503 = -1.0f;
			}
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::state_s_health_g_holds_s, t0, E (e)->health, ternary, E (t1)->wi_clip, E (e)->vr_ag_reserve, ternary_77503)
			        .bits ())));
			// if(q)
			if (q)
			{
				// q.origin - e.origin, q.angles, weaponmuzzle(q)));
				v0 = E (q)->origin - E (e)->origin;
				QSETV (OFS_RETURN, qc::weaponmuzzle (Ent (q)));
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::state_s_at_v_the_grunt, E (q)->model.bits (), E (q)->origin, v0, E (q)->angles, QV (OFS_RETURN))
				        .bits ())));
			}
			// e = find(e, classname, VR_AGT_Classname());
		}
		I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
		e = bi::find (Ent (e), fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
	}
	// }
	// VR_AGT_Print(sprintf("state: %g armed grunts", n));
	qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::state_g_armed_grunts, n).bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_test.qc:480
void VR_AGTest_Blast ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Blast);
	float k, wid, ternary, ternary_77506, kk, t0;
	int t1 = I (77511); // (read before written on a path: the VM's slot)
	int g_, p, e, n, ternary_77508, ternary_77509;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agt_index == 0)
		if (G->vr_agt_index == 0.0f)
		{
			// vr_ag_self_kills = 0;
			G->vr_ag_self_kills = 0.0f;
			// vr_ag_self_dmg = 0;
			G->vr_ag_self_dmg = 0.0f;
			// vr_ag_held_fire = 0;
			G->vr_ag_held_fire = 0.0f;
			// vr_ag_shots_fired = 0;
			G->vr_ag_shots_fired = 0.0f;
			// vr_agt_dmg0 = vr_ag_player_dmg;
			G->vr_agt_dmg0 = G->vr_ag_player_dmg;
			// vr_agt_yaw0 = p.angles_y;
			G->vr_agt_yaw0 = E (p)->angles.y;
			// vr_agt_kills_by[0] = 0;
			G->vr_agt_kills_by[0] = 0.0f;
			// vr_agt_kills_by[1] = 0;
			G->vr_agt_kills_by[1] = 0.0f;
			// vr_agt_kills_by[2] = 0;
			G->vr_agt_kills_by[2] = 0.0f;
		}
		// if(vr_agt_index >= VR_AGT_BLAST)
		if (G->vr_agt_index >= G->VR_MELEE_TIPJUMP_)
		{
			// p.angles_y = vr_agt_yaw0;
			QSETF (p, fld::angles_y, 698882, G->vr_agt_yaw0);
			// VR_AGT_BLAST, vr_ag_self_kills, vr_agt_kills_by[0], vr_agt_kills_by[1], vr_agt_kills_by[2], vr_ag_self_dmg));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::blast_g_engagements_g_self_kills,
			                 G->VR_MELEE_TIPJUMP_,
			                 G->vr_ag_self_kills,
			                 G->vr_agt_kills_by[0],
			                 G->vr_agt_kills_by[1],
			                 G->vr_agt_kills_by[2],
			                 G->vr_ag_self_dmg)
			        .bits ())));
			// vr_ag_player_dmg - vr_agt_dmg0));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::blast_g_shots_g_held_0f, G->vr_ag_shots_fired, G->vr_ag_held_fire, G->vr_ag_player_dmg - G->vr_agt_dmg0)
			        .bits ())));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// entity e = find(world, classname, "proximity_grenade");
		e = bi::find (G->world, fld::classname, qstr::proximity_grenade).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// entity n = find(e, classname, "proximity_grenade");
			n = bi::find (Ent (e), fld::classname, qstr::proximity_grenade).ofs ();
			// remove(e);
			bi::remove (Ent (e));
			// e = n;
			e = n;
		}
		// }
		// NumProximityGrenades = 0;
		G->NumProximityGrenades = 0.0f;
		// float k = vr_agt_index - 3 * floor(vr_agt_index / 3);
		t0 = 3.0f * qbi::floor (G->vr_agt_index / 3.0f);
		k = G->vr_agt_index - t0;
		// float wid = k == 0 ? WID_GRENADE_LAUNCHER : k == 1 ? WID_ROCKET_LAUNCHER : WID_PROXIMITY_GUN;
		if (k == 0.0f)
		{
			ternary = 8.0f;
		}
		else
		{
			if (k == 1.0f)
			{
				ternary_77506 = 10.0f;
			}
			else
			{
				ternary_77506 = 9.0f;
			}
			ternary = ternary_77506;
		}
		wid = ternary;
		// p.angles_y = vr_agt_yaw0 + vr_agt_index * 137.5; // (headings spread round: the golden angle)
		QSETF (p, fld::angles_y, 698940, G->vr_agt_yaw0 + (G->vr_agt_index * 137.5f));
		// vr_agt_grunt = VR_AGT_Spawn(wid, 120 + 300 * random());
		t0 = 300.0f * qbi::random ();
		G->vr_agt_grunt = qc::VR_AGT_Spawn (wid, 120.0f + t0);
		// vr_agt_kills0 = vr_ag_self_kills;
		G->vr_agt_kills0 = G->vr_ag_self_kills;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.4;
		G->vr_agt_until = G->time + 0.400000006f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 7;
		G->vr_agt_until = G->time + 7.0f;
		// return;
		return;
	}
	// if(time < vr_agt_until && g.health > 0)
	t0 = G->time < G->vr_agt_until;
	if (QI (t0))
	{
		t1 = QI (E (g_)->health > 0.0f);
	}
	if (t0 && QF (t1))
	{
		// return;
		return;
	}
	// if(vr_ag_self_kills > vr_agt_kills0)
	if (G->vr_ag_self_kills > G->vr_agt_kills0)
	{
		// float kk = vr_agt_index - 3 * floor(vr_agt_index / 3);
		t0 = 3.0f * qbi::floor (G->vr_agt_index / 3.0f);
		kk = G->vr_agt_index - t0;
		// vr_agt_kills_by[kk] = vr_agt_kills_by[kk] + 1;
		t0 = (qc::ArrayGet_vr_agt_kills_by (kk), F (OFS_RETURN)) + 1.0f;
		qc::ArraySet_vr_agt_kills_by (kk, t0);
	}
	// VR_AGT_Name(g.vr_ag_lastwid), g.vr_ag_total_shots, g.vr_ag_held,
	// vr_ag_self_kills > vr_agt_kills0 ? "killed itself" : g.health > 0 ? "alive" : "dead", vlen(g.origin - p.origin)));
	t1 = QI (qc::VR_AGT_Name (E (g_)->vr_ag_lastwid).bits ());
	if (G->vr_ag_self_kills > G->vr_agt_kills0)
	{
		ternary_77508 = qstr::killed_itself.id ();
	}
	else
	{
		if (E (g_)->health > 0.0f)
		{
			ternary_77509 = qstr::alive.id ();
		}
		else
		{
			ternary_77509 = qstr::dead.id ();
		}
		ternary_77508 = ternary_77509;
	}
	F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (p)->origin);
	qc::VR_AGT_Print (Str (QI (
	    bi::sprintf (qstr::blast_g_s_g_shots_g, G->vr_agt_index, t1, E (g_)->vr_ag_total_shots, E (g_)->vr_ag_held, ternary_77508, F (OFS_RETURN))
	        .bits ())));
	// if(g.health > 0)
	if (E (g_)->health > 0.0f)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (Ent (g_));
	}
	// vr_agt_index = vr_agt_index + 1;
	G->vr_agt_index = G->vr_agt_index + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}

// vr_armedgrunt_test.qc:557
void VR_AGTest_IdleRearm ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_IdleRearm);
	float t0;
	int t2 = I (87679); // (read before written on a path: the VM's slot)
	int g_, p, src, ternary, ternary_77503, t1;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_grunt = VR_AGT_Spawn(-1, 260);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (-1.0f, 260.0f);
		// makevectors(p.angles);
		bi::makevectors (E (p)->angles);
		// p.angles_y = p.angles_y + 30;
		QSETF (p, fld::angles_y, 699035, E (p)->angles.y + 30.0f);
		// entity src = VR_AGT_Spawn(WID_SHOTGUN, 200); // (a grunt dropping its shotgun: it lies there)
		src = qc::VR_AGT_Spawn (4.0f, 200.0f).ofs ();
		// p.angles_y = p.angles_y - 30;
		QSETF (p, fld::angles_y, 699043, E (p)->angles.y - 30.0f);
		// VR_AG_DropHeld(src, '0 0 0');
		qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_AGT_Remove(src);
		qc::VR_AGT_Remove (Ent (src));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 12;
		G->vr_agt_until = G->time + 12.0f;
		// return;
		return;
	}
	// if(!g.vr_ag_prop && time < vr_agt_until)
	if (QCPP_ENOT (E (g_)->vr_ag_prop) && (G->time < G->vr_agt_until))
	{
		// return;
		return;
	}
	// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", g.enemy ? g.enemy.classname : "none", 12 - (vr_agt_until - time)),
	if (E (g_)->vr_ag_prop)
	{
		ternary = E (E (g_)->vr_ag_prop)->netname.id ();
	}
	else
	{
		ternary = qstr::nothing.id ();
	}
	if (E (g_)->enemy)
	{
		ternary_77503 = E (E (g_)->enemy)->classname.id ();
	}
	else
	{
		ternary_77503 = qstr::none.id ();
	}
	bi::sprintf (qstr::rearm_idle_g_pickups_holds_s,
	             E (g_)->vr_ag_pickups,
	             ternary,
	             ternary_77503,
	             12.0f - (G->vr_agt_until - G->time));
	// g.vr_ag_prop != world && !g.enemy);
	t0 = E (g_)->vr_ag_prop != G->world;
	t1 = QI (F (OFS_RETURN));
	if (QI (t0))
	{
		t2 = QI (QCPP_ENOT (E (g_)->enemy));
	}
	qc::VR_AGT_Check (Str (t1), float (t0 && QF (t2)));
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_test.qc:596
void VR_AGT_PoseRow (float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_PoseRow);
	float t2 = F (87669); // (read before written on a path: the VM's slot)
	float k, wid, ternary, ternary_77503, ternary_77504, ternary_77505, ternary_77506, ternary_77513, ternary_77515, ph,
	    ternary_77519, ternary_77520, ternary_77521, s, ternary_77523, ternary_77524, ternary_77525, ternary_77529, t0;
	int r, g_, p;
	glm::vec3 side, keep, ternary_77526, v0;
	// if(vr_agt_row_made != t)
	if (G->vr_agt_row_made != t)
	{
		// vr_agt_row_made = t;
		G->vr_agt_row_made = t;
		// for(k = 0; k < 4; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 4.0f))
				break;
			// float wid = t == 14 ? VR_AGT_Wid(k == 0 ? 0 : k) : (k == 0 ? WID_CHAINSAW : k == 1 ? WID_MJOLNIR : k == 2 ? WID_SHOTGUN :
			if (t == 14.0f)
			{
				if (k == 0.0f)
				{
					ternary = 0.0f;
				}
				else
				{
					ternary = k;
				}
				t0 = qc::VR_AGT_Wid (ternary);
				ternary_77503 = t0;
			}
			else
			{
				if (k == 0.0f)
				{
					ternary_77504 = 14.0f;
				}
				else
				{
					if (k == 1.0f)
					{
						ternary_77505 = 3.0f;
					}
					else
					{
						if (k == 2.0f)
						{
							ternary_77506 = 4.0f;
							// WID_SUPER_SHOTGUN);
						}
						else
						{
							ternary_77506 = 5.0f;
						}
						ternary_77505 = ternary_77506;
					}
					ternary_77504 = ternary_77505;
				}
				ternary_77503 = ternary_77504;
			}
			wid = ternary_77503;
			// makevectors(vr_agt_player.angles);
			bi::makevectors (E (G->vr_agt_player)->angles);
			// vector side = v_right;
			side = G->v_right;
			// side_z = 0;
			side.z = 0.0f;
			// vector keep = vr_agt_player.origin;
			keep = E (G->vr_agt_player)->origin;
			// setorigin(vr_agt_player, keep + side * ((k - 1.5) * 40));
			bi::setorigin (G->vr_agt_player, keep + (side * ((k - 1.5f) * 40.0f)));
			// vr_agt_weapon2 = (t == 14 && k > 0 && cvar_hget(cvarh_scratch4) > 0) ? WID_SWORD : 0; // (scratch4: a sword in each left hand)
			t2 = k > 0.0f;
			if (((t == 14.0f) && t2) && qbi::cvar_hget (G->cvarh_scratch4) > 0.0f)
			{
				ternary_77513 = 13.0f;
			}
			else
			{
				ternary_77513 = 0.0f;
			}
			G->vr_agt_weapon2 = ternary_77513;
			// entity r = VR_AGT_Spawn(wid, cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : 120); // (scratch1: further off)
			t0 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
			if (QI (t0))
			{
				t0 = qbi::cvar_hget (G->cvarh_scratch1);
				ternary_77515 = t0;
			}
			else
			{
				ternary_77515 = 120.0f;
			}
			r = qc::VR_AGT_Spawn (wid, ternary_77515).ofs ();
			// vr_agt_weapon2 = 0;
			G->vr_agt_weapon2 = 0.0f;
			// r.angles_y = vectoyaw(keep - r.origin) + 60;
			t0 = bi::vectoyaw (keep - E (r)->origin) + 60.0f;
			t2 = QF (QCPP_ADDRESS (r, fld::angles_y, 699178));
			QCPP_STOREP (QI (t2), QI (t0));
			// setorigin(vr_agt_player, keep);
			bi::setorigin (G->vr_agt_player, keep);
			// vr_agt_row[k] = r;
			qc::ArraySet_vr_agt_row (k, r);
			// }
			k = k + 1.0f;
		}
	}
	// float ph = cvar_hget(cvarh_scratch2);
	ph = qbi::cvar_hget (G->cvarh_scratch2);
	// for(k = 0; k < 4; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < 4.0f))
			break;
		// entity g = vr_agt_row[k];
		g_ = (qc::ArrayGet_vr_agt_row (k), I (OFS_RETURN));
		// if(g && g.vr_ag && g.health > 0 && cvar("scratch5") > 0)
		t0 = QF (g_) && E (g_)->vr_ag;
		if (QI (t0))
		{
			t2 = E (g_)->health > 0.0f;
		}
		if ((t0 && t2) && bi::cvar (qstr::scratch5) > 0.0f)
		{
			// VR_Guard_Raise(g, vr_agt_player.origin + '0 0 22', normalize(g.origin - vr_agt_player.origin));
			v0 = E (G->vr_agt_player)->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
			QSETV (OFS_RETURN, qbi::normalize (E (g_)->origin - E (G->vr_agt_player)->origin));
			qc::VR_Guard_Raise (Ent (g_), v0, QV (OFS_RETURN));
		}
		// if(!g || !g.vr_ag || ph <= 0)
		t0 = QCPP_ENOT (g_) || !E (g_)->vr_ag;
		t2 = ph <= 0.0f;
		if (t0 || t2)
		{
			// continue;
			// entity p = g.vr_ag_prop;
		}
		else
		{
			p = E (g_)->vr_ag_prop.ofs ();
			// g.vr_ag_act = !p ? VR_AGP_PUNCH : p.weapon == WID_CHAINSAW ? VR_AGP_SAW : VR_AG_Class(p.weapon) == VR_AG_CLASS_MELEE ?
			if (!p)
			{
				ternary_77519 = G->TRUE_;
			}
			else
			{
				if (E (p)->weapon == 14.0f)
				{
					ternary_77520 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					t0 = qc::VR_AG_Class (E (p)->weapon) == 1.0f;
					if (QI (t0))
					{
						// VR_AGP_SWING : 0;
						ternary_77521 = G->VR_ATT_DAGGER_;
					}
					else
					{
						ternary_77521 = 0.0f;
					}
					ternary_77520 = ternary_77521;
				}
				ternary_77519 = ternary_77520;
			}
			Ent (g_).set (&qfields::vr_ag_act, ternary_77519);
			// g.vr_ag_act_kind = cvar_hget(cvarh_scratch3);
			F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_scratch3);
			Ent (g_).set (&qfields::vr_ag_act_kind, F (OFS_RETURN));
			// g.vr_ag_act_hand = 2; // (two held: both swing)
			Ent (g_).set (&qfields::vr_ag_act_hand, 2.0f);
			// if(g.vr_ag_act == VR_AGP_PUNCH)
			if (E (g_)->vr_ag_act == G->TRUE_)
			{
				// g.vr_ag_act_kind = min(4, g.vr_ag_act_kind);
				F (OFS_RETURN) = qbi::min_ (4.0f, E (g_)->vr_ag_act_kind);
				Ent (g_).set (&qfields::vr_ag_act_kind, F (OFS_RETURN));
			}
			// g.vr_ag_readyw = 0.7;
			Ent (g_).set (&qfields::vr_ag_readyw, 0.699999988f);
			// VR_AGP_Times(g);
			qc::VR_AGP_Times (Ent (g_));
			// float s = ph == 1 ? vr_agp_tw : ph == 2 ? vr_agp_tw + vr_agp_ts * 0.6 : ph == 3 ? vr_agp_tw + vr_agp_ts + vr_agp_th * 0.5 :
			if (ph == 1.0f)
			{
				ternary_77523 = G->vr_agp_tw;
			}
			else
			{
				if (ph == 2.0f)
				{
					ternary_77524 = G->vr_agp_tw + (G->vr_agp_ts * 0.600000024f);
				}
				else
				{
					if (ph == 3.0f)
					{
						ternary_77525 = (G->vr_agp_tw + G->vr_agp_ts) + (G->vr_agp_th * 0.5f);
						// vr_agp_tw + vr_agp_ts + vr_agp_th + vr_agp_tr * 0.5;
					}
					else
					{
						ternary_77525 = ((G->vr_agp_tw + G->vr_agp_ts) + G->vr_agp_th) + (G->vr_agp_tr * 0.5f);
					}
					ternary_77524 = ternary_77525;
				}
				ternary_77523 = ternary_77524;
			}
			s = ternary_77523;
			// g.vr_ag_act_at = time - s;
			Ent (g_).set (&qfields::vr_ag_act_at, G->time - s);
			// g.vr_ag_act_tick = time;
			Ent (g_).set (&qfields::vr_ag_act_tick, G->time);
			// g.vr_ag_act_hit = 2; // (no blow, no cut)
			Ent (g_).set (&qfields::vr_ag_act_hit, 2.0f);
			// VR_AGP_Body(g);
			qc::VR_AGP_Body (Ent (g_));
			// g.vr_ag_aim = (!g.vr_ag_act && ph >= 2) ? VR_AGP_ToWorld('1 0 0') : '0 0 0';
			if ((!E (g_)->vr_ag_act) && (ph >= 2.0f))
			{
				v0 = qc::VR_AGP_ToWorld (glm::vec3 (1.0f, 0.0f, 0.0f));
				ternary_77526 = v0;
			}
			else
			{
				ternary_77526 = glm::vec3 (0.0f, 0.0f, 0.0f);
			}
			Ent (g_).set (&qfields::vr_ag_aim, ternary_77526);
			// g.vr_ag_kick_at = (!g.vr_ag_act && ph == 2) ? time - 0.03 : 0;
			if ((!E (g_)->vr_ag_act) && (ph == 2.0f))
			{
				ternary_77529 = G->time - 0.0299999993f;
			}
			else
			{
				ternary_77529 = 0.0f;
			}
			Ent (g_).set (&qfields::vr_ag_kick_at, ternary_77529);
			// g.nextthink = time + 1; // (held: its AI stands)
			t2 = QF (QCPP_ADDRESS (g_, fld::nextthink, 699321));
			QCPP_STOREP (QI (t2), QI (G->time + 1.0f));
			// }
		}
		k = k + 1.0f;
	}
	// };
}

// vr_armedgrunt_test.qc:662
void VR_AGTest_Dual ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Dual);
	float t1 = F (87669); // (read before written on a path: the VM's slot)
	float t2 = F (87679); // (read before written on a path: the VM's slot)
	float t0;
	int g_, p, pr, pl, ternary, ternary_77504, ternary_77505, ternary_77506, e;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// vr_agt_weapon2 = WID_CROWBAR;
		G->vr_agt_weapon2 = 17.0f;
		// vr_agt_grunt = VR_AGT_Spawn(WID_SWORD, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (13.0f, 60.0f);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// entity pr = g.vr_ag_prop;
		pr = E (g_)->vr_ag_prop.ofs ();
		// entity pl = g.vr_ag_prop2;
		pl = E (g_)->vr_ag_prop2.ofs ();
		// VR_AGT_Check(sprintf("dual: holds %s (left %g) and %s (left %g):", pr ? pr.netname : "nothing", pr.vr_ag_left,
		if (pr)
		{
			ternary = E (pr)->netname.id ();
		}
		else
		{
			ternary = qstr::nothing.id ();
			// pl ? pl.netname : "nothing", pl.vr_ag_left), pr && pl && !pr.vr_ag_left && pl.vr_ag_left && pl.weapon == WID_CROWBAR);
		}
		if (pl)
		{
			ternary_77504 = E (pl)->netname.id ();
		}
		else
		{
			ternary_77504 = qstr::nothing.id ();
		}
		t0 = bi::sprintf (qstr::dual_holds_s_left_g_and, ternary, E (pr)->vr_ag_left, ternary_77504, E (pl)->vr_ag_left).bits ();
		t1 = (QF (pr) && QF (pl)) && !E (pr)->vr_ag_left;
		t2 = E (pl)->vr_ag_left;
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = E (pl)->weapon == 17.0f;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_keep_disarm = cvar_hget(cvarh_vr_agrunt_disarm);
		G->vr_agt_keep_disarm = qbi::cvar_hget (G->cvarh_vr_agrunt_disarm);
		// vr_agt_keep_parry = cvar_hget(cvarh_vr_agrunt_parry_disarm);
		G->vr_agt_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry_disarm);
		// cvar_set("vr_agrunt_disarm", "0"); // (the fight's own disarms off: the test's blow below)
		bi::cvar_set (qstr::vr_agrunt_disarm, qstr::n0);
		// cvar_set("vr_agrunt_parry_disarm", "0");
		bi::cvar_set (qstr::vr_agrunt_parry_disarm, qstr::n0);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 8;
		G->vr_agt_until = G->time + 8.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(time < vr_agt_until && (g.vr_ag_strikes_l < 1 || g.vr_ag_strikes - g.vr_ag_strikes_l < 1)) { return; }
		t0 = G->time < G->vr_agt_until;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_strikes_l < 1.0f;
			if (!QI (t1))
			{
				t2 = (E (g_)->vr_ag_strikes - E (g_)->vr_ag_strikes_l) < 1.0f;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			return;
		}
		// cvar_set("vr_agrunt_disarm", ftos(vr_agt_keep_disarm));
		bi::cvar_set (qstr::vr_agrunt_disarm, Str (QI (bi::ftos (G->vr_agt_keep_disarm).bits ())));
		// cvar_set("vr_agrunt_parry_disarm", ftos(vr_agt_keep_parry));
		bi::cvar_set (qstr::vr_agrunt_parry_disarm, Str (QI (bi::ftos (G->vr_agt_keep_parry).bits ())));
		// VR_AGT_Check(sprintf("dual: blows right %g, left %g:", g.vr_ag_strikes - g.vr_ag_strikes_l, g.vr_ag_strikes_l),
		bi::sprintf (qstr::dual_blows_right_g_left_g, E (g_)->vr_ag_strikes - E (g_)->vr_ag_strikes_l, E (g_)->vr_ag_strikes_l);
		// g.vr_ag_strikes_l >= 1 && g.vr_ag_strikes - g.vr_ag_strikes_l >= 1);
		t0 = E (g_)->vr_ag_strikes_l >= 1.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = (E (g_)->vr_ag_strikes - E (g_)->vr_ag_strikes_l) >= 1.0f;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// if(g.vr_ag_prop2 && !g.vr_ag_prop.vr_ag_left)
		t0 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t0))
		{
			t1 = !E (E (g_)->vr_ag_prop)->vr_ag_left;
		}
		if (t0 && t1)
		{
			// VR_AG_Swap(g);
			qc::VR_AG_Swap (Ent (g_));
		}
		// VR_AG_Disarm(g, '0 1 0', 60, "the test's blow on its left hand's weapon");
		qc::VR_AG_Disarm (Ent (g_), glm::vec3 (0.0f, 1.0f, 0.0f), 60.0f, qstr::the_test_s_blow_on_its);
		// VR_AGT_Check(sprintf("dual: left disarmed: holds %s (left %g), second %s:", g.vr_ag_prop.netname, g.vr_ag_prop.vr_ag_left,
		t0 = E (g_)->vr_ag_prop.bits ();
		t1 = E (g_)->vr_ag_prop.bits ();
		// g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "none"), g.vr_ag_prop.weapon == WID_SWORD && !g.vr_ag_prop.vr_ag_left &&
		t2 = E (g_)->vr_ag_prop2.bits ();
		if (QI (t2))
		{
			t2 = E (g_)->vr_ag_prop2.bits ();
			ternary_77505 = E (QI (t2))->netname.id ();
		}
		else
		{
			ternary_77505 = qstr::none.id ();
		}
		bi::sprintf (qstr::dual_left_disarmed_holds_s_left, E (QI (t0))->netname.bits (), E (QI (t1))->vr_ag_left, ternary_77505);
		t0 = E (E (g_)->vr_ag_prop)->weapon == 13.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = !E (E (g_)->vr_ag_prop)->vr_ag_left;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			// !g.vr_ag_prop2);
			t2 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// p.flags = p.flags | FL_NOTARGET; // (out of the fight: it goes for a second weapon)
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// g.enemy = world;
		Ent (g_).set (&qfields::enemy, G->world);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 10;
		G->vr_agt_until = G->time + 10.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// if(time < vr_agt_until && !g.vr_ag_prop2) { return; }
		if (G->time < G->vr_agt_until && QCPP_ENOT (E (g_)->vr_ag_prop2))
		{
			return;
		}
		// g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "none", g.vr_ag_prop2.vr_ag_left), g.vr_ag_prop2 && g.vr_ag_prop2.vr_ag_left);
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77506 = E (E (g_)->vr_ag_prop2)->netname.id ();
		}
		else
		{
			ternary_77506 = qstr::none.id ();
		}
		bi::sprintf (qstr::dual_re_armed_g_pickups_second,
		             E (g_)->vr_ag_pickups,
		             ternary_77506,
		             E (E (g_)->vr_ag_prop2)->vr_ag_left);
		t0 = E (g_)->vr_ag_prop2.bits ();
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop2)->vr_ag_left;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// g.health = -10; // (killed outright: a blow from you its blades would parry)
		Ent (g_).set (&qfields::health, -10.0f);
		// Killed(g, p);
		qc::Killed (Ent (g_), Ent (p));
		// VR_AGT_Print(sprintf("dual: killed: health %g, holds %g %g", g.health, g.vr_ag_prop != world, g.vr_ag_prop2 != world));
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::dual_killed_health_g_holds_g,
		                                        E (g_)->health,
		                                        float (E (g_)->vr_ag_prop != G->world),
		                                        float (E (g_)->vr_ag_prop2 != G->world))
		                               .bits ())));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// vr_agt_count = 0;
		G->vr_agt_count = 0.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// vr_agt_count = vr_agt_count + 1;
			G->vr_agt_count = G->vr_agt_count + 1.0f;
			// e = find(e, classname, "thrown_weapon");
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// }
		// if(p.weapon == WID_SWORD || p.weapon == WID_CROWBAR) { vr_agt_count = vr_agt_count + 1; }
		if (E (p)->weapon == 13.0f || E (p)->weapon == 17.0f)
		{
			G->vr_agt_count = G->vr_agt_count + 1.0f;
		}
		// if(p.weapon2 == WID_SWORD || p.weapon2 == WID_CROWBAR) { vr_agt_count = vr_agt_count + 1; }
		if (E (p)->weapon2 == 13.0f || E (p)->weapon2 == 17.0f)
		{
			G->vr_agt_count = G->vr_agt_count + 1.0f;
		}
		// VR_AGT_Check(sprintf("dual: died: %g weapons fell (your hands %s, %s):", vr_agt_count, VR_AGT_Name(p.weapon),
		// VR_AGT_Name(p.weapon2)), vr_agt_count == 2);
		t0 = qc::VR_AGT_Name (E (p)->weapon).bits ();
		I (OFS_RETURN) = qc::VR_AGT_Name (E (p)->weapon2).id ();
		bi::sprintf (qstr::dual_died_g_weapons_fell_your, G->vr_agt_count, t0, F (OFS_RETURN));
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agt_count == 2.0f));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// VR_Test_VerdictPart("dual:");
		qc::VR_Test_VerdictPart (qstr::dual);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_test.qc:751
void VR_AGT_SweepSwing (Ent g_, float a, float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_SweepSwing);
	float len, s;
	int t0;
	// g.vr_ag_act = VR_AGP_SWING;
	g_.set (&qfields::vr_ag_act, G->VR_ATT_DAGGER_);
	// g.vr_ag_act_kind = a & 3;
	g_.set (&qfields::vr_ag_act_kind, (float)((int)a & (int)3.0f));
	// g.vr_ag_act_hand = floor(a / 4);
	g_.set (&qfields::vr_ag_act_hand, qbi::floor (a / 4.0f));
	// if(!g.vr_ag_prop)
	if (!E (g_)->vr_ag_prop)
	{
		// g.vr_ag_act = VR_AGP_PUNCH;
		g_.set (&qfields::vr_ag_act, G->TRUE_);
		// g.vr_ag_act_kind = a - floor(a / 5) * 5;
		t0 = QI (qbi::floor (a / 5.0f) * 5.0f);
		g_.set (&qfields::vr_ag_act_kind, a - QF (t0));
		// g.vr_ag_act_hand = 0;
		g_.set (&qfields::vr_ag_act_hand, 0.0f);
	}
	// g.vr_ag_act_hit = 2; // (no blow)
	g_.set (&qfields::vr_ag_act_hit, 2.0f);
	// g.vr_ag_act_hitl = 1;
	g_.set (&qfields::vr_ag_act_hitl, 1.0f);
	// g.vr_ag_act_tick = time;
	g_.set (&qfields::vr_ag_act_tick, G->time);
	// g.vr_ag_readyw = 0.7;
	g_.set (&qfields::vr_ag_readyw, 0.699999988f);
	// float len = VR_AGP_Length(g);
	len = qc::VR_AGP_Length (g_);
	// float s = time - g.vr_ag_act_at;
	s = G->time - E (g_)->vr_ag_act_at;
	// g.frame = VR_AM_StandFrame(g, floor(s * 10));
	F (OFS_RETURN) = qbi::floor (s * 10.0f);
	F (OFS_RETURN) = qc::VR_AM_StandFrame (g_, F (OFS_RETURN));
	g_.set (&qfields::frame, F (OFS_RETURN));
	// cvar_set("vr_agrunt_ik_tag", ftos(base + a * 8 + min(7, floor(s / len * 8))));
	t0 = QI (base + (a * 8.0f));
	F (OFS_RETURN) = qbi::floor ((s / len) * 8.0f);
	bi::cvar_set (qstr::vr_agrunt_ik_tag, Str (QI (bi::ftos (QF (t0) + qbi::min_ (7.0f, F (OFS_RETURN))).bits ())));
	// };
}

// vr_armedgrunt_test.qc:773
void VR_AGTest_Sweep ()
{
	QCPP_ENTERF (20804);
	float hold, t43, w1, ternary, ternary_77505, w2, ternary_77507, ternary_77508, ternary_77509, ternary_77510,
	    ternary_77511, ternary_77512, tag, ternary_77519, base, ternary_77523, count, ternary_77525, len0, t0;
	int g_, p, ternary_77513, h, s, ternary_77521, t1;
	glm::vec3 at0, at;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float hold = cvar_hget(cvarh_scratch1);
	hold = qbi::cvar_hget (G->cvarh_scratch1);
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags | FL_NOTARGET;
		t0 = (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_);
		t1 = QCPP_ADDRESS (p, fld::flags, 699664);
		QCPP_STOREP (t1, QI (t0));
		// if(vr_agt_grunt && vr_agt_grunt.classname != "" && vr_agt_grunt.health > 0) { VR_AGT_Remove(vr_agt_grunt); } // (a rerun's)
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		t0 = G->vr_agt_grunt.bits () && t0;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_agt_grunt)->health > 0.0f);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// if(vr_agt_sweep2 && vr_agt_sweep2.classname != "" && vr_agt_sweep2.health > 0) { VR_AGT_Remove(vr_agt_sweep2); }
		if (G->vr_agt_sweep2)
		{
			t0 = QCPP_SNE (E (G->vr_agt_sweep2)->classname, qstr::empty);
		}
		t0 = G->vr_agt_sweep2.bits () && t0;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_agt_sweep2)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			qc::VR_AGT_Remove (G->vr_agt_sweep2);
		}
		// float t43 = cvar_hget(cvarh_vr_agrunt_test) == 43; // (43: a shotgun and a nail gun, every frame only)
		t43 = qbi::cvar_hget (G->cvarh_vr_agrunt_test) == 43.0f;
		// float w1 = cvar_hget(cvarh_scratch2) ? cvar_hget(cvarh_scratch2) - 1 : (t43 ? WID_SHOTGUN : WID_AXE);
		t0 = qbi::cvar_hget (G->cvarh_scratch2) != 0.0f;
		if (QI (t0))
		{
			ternary = qbi::cvar_hget (G->cvarh_scratch2) - 1.0f;
		}
		else
		{
			if (t43 != 0.0f)
			{
				ternary_77505 = 4.0f;
			}
			else
			{
				ternary_77505 = 2.0f;
			}
			ternary = ternary_77505;
		}
		w1 = ternary;
		// if(cvar_hget(cvarh_scratch2) < 0)
		t0 = qbi::cvar_hget (G->cvarh_scratch2) < 0.0f;
		if (QI (t0))
		{
			// w1 = -1; // (scratch2 -1: its fists, every punch: VR_AGT_SweepSwing)
			w1 = -1.0f;
		}
		// float w2 = cvar_hget(cvarh_scratch3) ? cvar_hget(cvarh_scratch3) - 1 : (t43 ? WID_NAILGUN : WID_AXE);
		t0 = qbi::cvar_hget (G->cvarh_scratch3) != 0.0f;
		if (QI (t0))
		{
			ternary_77507 = qbi::cvar_hget (G->cvarh_scratch3) - 1.0f;
		}
		else
		{
			if (t43 != 0.0f)
			{
				ternary_77508 = 6.0f;
			}
			else
			{
				ternary_77508 = 2.0f;
			}
			ternary_77507 = ternary_77508;
		}
		w2 = ternary_77507;
		// vr_agt_weapon2 = w2 >= 0 ? w2 : 0;
		if (w2 >= 0.0f)
		{
			ternary_77509 = w2;
		}
		else
		{
			ternary_77509 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77509;
		// vr_agt_grunt = VR_AGT_Spawn(w1, cvar_hget(cvarh_scratch4) ? cvar_hget(cvarh_scratch4) : 90);
		t0 = qbi::cvar_hget (G->cvarh_scratch4) != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_scratch4);
			ternary_77510 = t0;
		}
		else
		{
			ternary_77510 = 90.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (w1, ternary_77510);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// g.angles_y = vectoyaw(p.origin - g.origin) + (cvar_hget(cvarh_temp1) ? cvar_hget(cvarh_temp1) : 90); // (side on: its right hand towards you)
		t0 = bi::vectoyaw (E (p)->origin - E (g_)->origin);
		t1 = QI (qbi::cvar_hget (G->cvarh_temp1) != 0.0f);
		if (t1)
		{
			t1 = QI (qbi::cvar_hget (G->cvarh_temp1));
			ternary_77511 = QF (t1);
		}
		else
		{
			ternary_77511 = 90.0f;
		}
		QSETF (g_, fld::angles_y, 699764, t0 + ternary_77511);
		// vr_agt_sweep2 = VR_AGT_Spawn(WID_AXE, -200); // (behind you, not drawn, until its turn)
		G->vr_agt_sweep2 = qc::VR_AGT_Spawn (2.0f, -200.0f);
		// vr_agt_sweep2.angles_y = g.angles_y;
		QSETF (G->vr_agt_sweep2, fld::angles_y, 699771, E (g_)->angles.y);
		// vr_agt_sweep_n = cvar_hget(cvarh_vr_agrunt_test_kind) == 1 ? 108 : 120;
		t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test_kind) == 1.0f;
		if (QI (t0))
		{
			ternary_77512 = 108.0f;
		}
		else
		{
			ternary_77512 = 120.0f;
		}
		G->vr_agt_sweep_n = ternary_77512;
		// localcmd("vr_agrunt_ik_err\n"); // (counted afresh)
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		// VR_AGT_Print(sprintf("sweep: %s holds %s and %s; the second %s", g.classname, g.vr_ag_prop.netname,
		t0 = E (g_)->vr_ag_prop.bits ();
		// g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "nothing", vr_agt_sweep2.vr_ag_prop.netname));
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77513 = E (E (g_)->vr_ag_prop2)->netname.id ();
		}
		else
		{
			ternary_77513 = qstr::nothing.id ();
		}
		qc::VR_AGT_Print (Str (QI (bi::sprintf (qstr::sweep_s_holds_s_and_s,
		                                        E (g_)->classname.bits (),
		                                        E (QI (t0))->netname.bits (),
		                                        ternary_77513,
		                                        E (E (G->vr_agt_sweep2)->vr_ag_prop)->netname.bits ())
		                               .bits ())));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vr_agt_until = time + 0.15;
		G->vr_agt_until = G->time + 0.150000006f;
		// return;
		QCPP_LEAVE ();
		return;
	}
	// entity h = vr_agt_sweep2;
	h = G->vr_agt_sweep2.ofs ();
	// g.nextthink = time + 1; // (held: its AI stands)
	QSETF (g_, fld::nextthink, 699805, G->time + 1.0f);
	// h.nextthink = time + 1;
	QSETF (h, fld::nextthink, 699808, G->time + 1.0f);
	// g.enemy = world;
	QSETI (g_, fld::enemy, 699810, G->world);
	// h.enemy = world;
	QSETI (h, fld::enemy, 699812, G->world);
	// float tag = -1;
	tag = -1.0f;
	// if(hold >= 200 && vr_agt_step == 1)
	if ((hold >= 200.0f) && (G->vr_agt_step == 1.0f))
	{
		// vr_agt_step = 2; // (held further on: straight there)
		G->vr_agt_step = 2.0f;
	}
	// if(hold >= 400 && vr_agt_step == 2)
	if ((hold >= 400.0f) && (G->vr_agt_step == 2.0f))
	{
		// vector at0 = g.origin;
		at0 = E (g_)->origin;
		// setorigin(g, h.origin);
		bi::setorigin (Ent (g_), E (h)->origin);
		// setorigin(h, at0);
		bi::setorigin (Ent (h), at0);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(hold > 0 && hold < 200)
		if ((hold > 0.0f) && (hold < 200.0f))
		{
			// vr_agt_index = hold;
			G->vr_agt_index = hold;
			// if(time >= vr_agt_until)
			if (G->time >= G->vr_agt_until)
			{
				// g.model, g.origin));
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::sweep_held_s_health_g_frame,
				                 E (g_)->classname.bits (),
				                 E (g_)->health,
				                 E (g_)->frame,
				                 E (g_)->model.bits (),
				                 E (g_)->origin)
				        .bits ())));
			}
			// vr_agt_until = time + 1;
			G->vr_agt_until = G->time + 1.0f;
		}
		// g.vr_ag_act = 0;
		QSETF (g_, fld::vr_ag_act, 699851, 0.0f);
		// g.frame = vr_agt_index;
		QSETF (g_, fld::frame, 699853, G->vr_agt_index);
		// tag = vr_agt_index;
		tag = G->vr_agt_index;
		// if(time >= vr_agt_until)
		if (G->time >= G->vr_agt_until)
		{
			// vr_agt_index = vr_agt_index + 1;
			G->vr_agt_index = G->vr_agt_index + 1.0f;
			// vr_agt_until = time + 0.15;
			G->vr_agt_until = G->time + 0.150000006f;
			// if(vr_agt_index >= vr_agt_sweep_n)
			if (G->vr_agt_index >= G->vr_agt_sweep_n)
			{
				// vr_agt_step = cvar_hget(cvarh_vr_agrunt_test) == 43 ? 4 : 2; // (43: the guns' frames alone)
				t0 = qbi::cvar_hget (G->cvarh_vr_agrunt_test) == 43.0f;
				if (QI (t0))
				{
					ternary_77519 = 4.0f;
				}
				else
				{
					ternary_77519 = 2.0f;
				}
				G->vr_agt_step = ternary_77519;
				// vr_agt_index = 0;
				G->vr_agt_index = 0.0f;
				// g.vr_ag_act_at = time;
				QSETF (g_, fld::vr_ag_act_at, 699871, G->time);
			}
			// if(vr_agt_step == 2 || vr_agt_step == 3)
		}
	}
	t1 = QI (G->vr_agt_step == 3.0f);
	if ((G->vr_agt_step == 2.0f) || QF (t1))
	{
		// entity s = vr_agt_step == 2 ? g : h;
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77521 = g_;
		}
		else
		{
			ternary_77521 = h;
		}
		s = ternary_77521;
		// float base = vr_agt_step == 2 ? 200 : 400;
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77523 = 200.0f;
		}
		else
		{
			ternary_77523 = 400.0f;
		}
		base = ternary_77523;
		// float count = vr_agt_step == 2 ? 12 : 4;
		if (G->vr_agt_step == 2.0f)
		{
			ternary_77525 = 12.0f;
		}
		else
		{
			ternary_77525 = 4.0f;
		}
		count = ternary_77525;
		// if(hold >= base && hold < base + count * 8)
		t0 = hold >= base;
		if (QI (t0))
		{
			t1 = QI (hold < (base + (count * 8.0f)));
		}
		if (t0 && QF (t1))
		{
			// vr_agt_index = floor((hold - base) / 8);
			G->vr_agt_index = qbi::floor ((hold - base) / 8.0f);
			// s.vr_ag_act_kind = vr_agt_index & 3;
			QSETF (s, fld::vr_ag_act_kind, 699907, (float)((int)G->vr_agt_index & (int)3.0f));
			// s.vr_ag_act_hand = floor(vr_agt_index / 4);
			F (OFS_RETURN) = qbi::floor (G->vr_agt_index / 4.0f);
			QSETF (s, fld::vr_ag_act_hand, 699911, F (OFS_RETURN));
			// VR_AGT_SweepSwing(s, vr_agt_index, base); // (its attack's kind and length: a punch's with its fists)
			qc::VR_AGT_SweepSwing (Ent (s), G->vr_agt_index, base);
			// float len0 = VR_AGP_Length(s);
			len0 = qc::VR_AGP_Length (Ent (s));
			// s.vr_ag_act_at = time - len0 * ((hold - base - vr_agt_index * 8) + 0.5) / 8;
			t0 = G->time - ((len0 * (((hold - base) - (G->vr_agt_index * 8.0f)) + 0.5f)) / 8.0f);
			QSETF (s, fld::vr_ag_act_at, 699927, t0);
		}
		// VR_AGT_SweepSwing(s, vr_agt_index, base);
		qc::VR_AGT_SweepSwing (Ent (s), G->vr_agt_index, base);
		// if(time - s.vr_ag_act_at >= VR_AGP_Length(s))
		t0 = G->time - E (s)->vr_ag_act_at;
		t0 = t0 >= qc::VR_AGP_Length (Ent (s));
		if (QI (t0))
		{
			// vr_agt_index = vr_agt_index + 1;
			G->vr_agt_index = G->vr_agt_index + 1.0f;
			// s.vr_ag_act_at = time;
			QSETF (s, fld::vr_ag_act_at, 699940, G->time);
			// if(vr_agt_index >= count)
			if (G->vr_agt_index >= count)
			{
				// s.vr_ag_act = 0;
				QSETF (s, fld::vr_ag_act, 699944, 0.0f);
				// vr_agt_index = 0;
				G->vr_agt_index = 0.0f;
				// vr_agt_step = vr_agt_step + 1;
				G->vr_agt_step = G->vr_agt_step + 1.0f;
				// h.vr_ag_act_at = time;
				QSETF (h, fld::vr_ag_act_at, 699948, G->time);
				// if(vr_agt_step == 3)
				if (G->vr_agt_step == 3.0f)
				{
					// vector at = g.origin; // (the two change places)
					at = E (g_)->origin;
					// setorigin(g, h.origin);
					bi::setorigin (Ent (g_), E (h)->origin);
					// setorigin(h, at);
					bi::setorigin (Ent (h), at);
				}
				// return;
			}
		}
		QCPP_LEAVE ();
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// cvar_set("vr_agrunt_ik_tag", "-1");
		bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1_2);
		// localcmd("vr_agrunt_ik_err\n");
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		QSETF (p, fld::flags, 699971, t0);
		// VR_AGT_Print("sweep: done");
		qc::VR_AGT_Print (qstr::sweep_done);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// return;
		QCPP_LEAVE ();
		return;
	}
	// cvar_set("vr_agrunt_ik_tag", ftos(tag));
	bi::cvar_set (qstr::vr_agrunt_ik_tag, Str (QI (bi::ftos (tag).bits ())));
	// };
	QCPP_LEAVE ();
	return;
}

// vr_armedgrunt_test.qc:918
Ent VR_AGT_SpawnPair (float w1, float w2, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_SpawnPair);
	int g_;
	// vr_agt_weapon2 = w2;
	G->vr_agt_weapon2 = w2;
	// entity g = VR_AGT_Spawn(w1, dist);
	g_ = qc::VR_AGT_Spawn (w1, dist).ofs ();
	// vr_agt_weapon2 = 0;
	G->vr_agt_weapon2 = 0.0f;
	// return g;
	return Ent (g_);
}

// vr_armedgrunt_test.qc:935
void VR_AGTest_DualSpawns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_DualSpawns);
	float undrawn, both, t0;
	int g_, t1;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// vr_agt_ds_n = 0;
		G->vr_agt_ds_n = 0.0f;
		// vr_agt_ds_bad = 0;
		G->vr_agt_ds_bad = 0.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(time < vr_agt_until) { return; }
	if (G->time < G->vr_agt_until)
	{
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// if(vr_agt_ds_n >= 30)
		if (G->vr_agt_ds_n >= 30.0f)
		{
			// VR_AGT_Check(sprintf("dualspawn: %g of %g dual nail pistol grunts drew both guns:", vr_agt_ds_n - vr_agt_ds_bad,
			// vr_agt_ds_n), vr_agt_ds_bad == 0);
			bi::sprintf (qstr::dualspawn_g_of_g_dual_nail, G->vr_agt_ds_n - G->vr_agt_ds_bad, G->vr_agt_ds_n);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agt_ds_bad == 0.0f));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// vr_agt_ds_g = VR_AGT_SpawnPair(WID_NAILPISTOL, WID_NAILPISTOL, 120);
		G->vr_agt_ds_g = qc::VR_AGT_SpawnPair (29.0f, 29.0f, 120.0f);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 0.25; // (its weapons placed, sent and drawn: a few frames)
		G->vr_agt_until = G->time + 0.25f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// cvar_set("vr_agrunt_weapon_undrawn", "-1");
		bi::cvar_set (qstr::vr_agrunt_weapon_undrawn, qstr::n1_2);
		// localcmd("vr_agrunt_weapon_probe\n"); // (the client's last frame: run before the next)
		bi::localcmd (qstr::vr_agrunt_weapon_probe_nl);
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// float undrawn = cvar_hget(cvarh_vr_agrunt_weapon_undrawn);
		undrawn = qbi::cvar_hget (G->cvarh_vr_agrunt_weapon_undrawn);
		// if(undrawn < 0) { return; } // (the probe not run yet)
		if (undrawn < 0.0f)
		{
			return;
		}
		// entity g = vr_agt_ds_g;
		g_ = G->vr_agt_ds_g.ofs ();
		// float both = g.vr_ag_prop && g.vr_ag_prop2 && g.vr_ag_prop.modelindex && g.vr_ag_prop2.modelindex;
		t1 = E (g_)->vr_ag_prop2.ofs ();
		t0 = E (g_)->vr_ag_prop.bits () && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop)->modelindex);
		}
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop2)->modelindex);
		}
		both = t0 && QF (t1);
		// if(undrawn > 0 || !both)
		if ((undrawn > 0.0f) || (!both))
		{
			// vr_agt_ds_bad = vr_agt_ds_bad + 1;
			G->vr_agt_ds_bad = G->vr_agt_ds_bad + 1.0f;
			// vr_agt_ds_n, g.vr_ag_prop.model, g.vr_ag_prop2.model, g.vr_ag_prop.vr_ag_left, g.vr_ag_prop2.vr_ag_left, undrawn));
			qc::VR_AGT_Print (Str (QI (
			    bi::sprintf (qstr::dualspawn_g_weapons_s_s_left,
			                 G->vr_agt_ds_n,
			                 E (E (g_)->vr_ag_prop)->model.bits (),
			                 E (E (g_)->vr_ag_prop2)->model.bits (),
			                 E (E (g_)->vr_ag_prop)->vr_ag_left,
			                 E (E (g_)->vr_ag_prop2)->vr_ag_left,
			                 undrawn)
			        .bits ())));
		}
		// vr_agt_ds_n = vr_agt_ds_n + 1;
		G->vr_agt_ds_n = G->vr_agt_ds_n + 1.0f;
		// VR_AGT_RemovePair(g);
		qc::VR_AGT_RemovePair (Ent (g_));
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// vr_agt_until = time + 0.6; // (the freed slots reused by the next: ED_Alloc after 0.5 s)
		G->vr_agt_until = G->time + 0.600000024f;
	}
	// };
}

// vr_armedgrunt_test.qc:984
void VR_AGT_RemovePair (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_RemovePair);
	// if(g.vr_ag_prop2)
	if (E (g_)->vr_ag_prop2)
	{
		// g.vr_ag_prop2.weaponinst = world;
		E (g_)->vr_ag_prop2.set (&qfields::weaponinst, G->world);
		// remove(g.vr_ag_prop2);
		bi::remove (E (g_)->vr_ag_prop2);
		// g.vr_ag_prop2 = world;
		g_.set (&qfields::vr_ag_prop2, G->world);
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (g_);
	// };
}

// vr_armedgrunt_test.qc:996
void VR_AGT_PairCheck (float w1, float w2, float want)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_PairCheck);
	float both, t2;
	int t1 = I (87669); // (read before written on a path: the VM's slot)
	int g_, ternary, ternary_77505, t0;
	// entity g = VR_AGT_SpawnPair(w1, w2, 400);
	g_ = qc::VR_AGT_SpawnPair (w1, w2, 400.0f).ofs ();
	// float both = g.vr_ag_prop != world && g.vr_ag_prop2 != world;
	t0 = QI (E (g_)->vr_ag_prop != G->world);
	if (t0)
	{
		t1 = QI (E (g_)->vr_ag_prop2 != G->world);
	}
	both = QF (t0) && QF (t1);
	// VR_AGT_Check(sprintf("guns: %s + %s: %s (left %s):", VR_AGT_Name(w1), VR_AGT_Name(w2), both ? "both held" : "one",
	t0 = QI (qc::VR_AGT_Name (w1).bits ());
	I (OFS_RETURN) = qc::VR_AGT_Name (w2).id ();
	t2 = F (OFS_RETURN);
	if (both != 0.0f)
	{
		ternary = qstr::both_held.id ();
	}
	else
	{
		ternary = qstr::one.id ();
		// g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "none"), both == want);
	}
	if (E (g_)->vr_ag_prop2)
	{
		ternary_77505 = E (E (g_)->vr_ag_prop2)->netname.id ();
	}
	else
	{
		ternary_77505 = qstr::none.id ();
	}
	bi::sprintf (qstr::guns_s_s_s_left_s, t0, t2, ternary, ternary_77505);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (both == want));
	// VR_AGT_RemovePair(g);
	qc::VR_AGT_RemovePair (Ent (g_));
	// };
}

// vr_armedgrunt_test.qc:1006
void VR_AGT_Volley (Ent g_, Ent pr, float n)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_Volley);
	float aims, k, ternary;
	int oldself;
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = g;
	G->self = g_;
	// g.enemy = vr_agt_player;
	g_.set (&qfields::enemy, G->vr_agt_player);
	// vr_fire_dev_sum = 0;
	G->vr_fire_dev_sum = 0.0f;
	// vr_fire_dev_n = 0;
	G->vr_fire_dev_n = 0.0f;
	// float aims = 0;
	aims = 0.0f;
	// for(k = 0; k < n; k++)
	k = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(k < n))
			break;
		// pr.weaponinst.wi_clip = 8;
		E (pr)->weaponinst.set (&qfields::wi_clip, 8.0f);
		// pr.vr_ag_hk = 0;
		pr.set (&qfields::vr_ag_hk, 0.0f);
		// VR_AG_ShootProp(pr);
		qc::VR_AG_ShootProp (pr);
		// aims = aims + vr_ag_last_aimdev;
		aims = aims + G->vr_ag_last_aimdev;
		// }
		k = k + 1.0f;
	}
	// self = oldself;
	G->self = Ent (oldself);
	// vr_agt_kick_sum = vr_fire_dev_n > 0 ? vr_fire_dev_sum / vr_fire_dev_n : 0;
	if (G->vr_fire_dev_n > 0.0f)
	{
		ternary = G->vr_fire_dev_sum / G->vr_fire_dev_n;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_agt_kick_sum = ternary;
	// vr_agt_kick_sum1 = aims / n;
	G->vr_agt_kick_sum1 = aims / n;
	// };
}

// vr_armedgrunt_test.qc:1027
void VR_AGTest_DualGuns ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_DualGuns);
	float t1 = F (77525); // (read before written on a path: the VM's slot)
	float t2 = F (77526); // (read before written on a path: the VM's slot)
	float keepPen, heldBefore, sp1, aim1, sp2, aim2, want, k2, k1, kickNow, t0, t3, t4;
	int g_, p, a, b, pa, ternary, pb, ternary_77517, e, src, ternary_77520, l, ternary_77522, ternary_77523;
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// VR_AGT_PairCheck(WID_SHOTGUN, WID_SHOTGUN, TRUE);
		qc::VR_AGT_PairCheck (4.0f, 4.0f, G->TRUE_);
		// VR_AGT_PairCheck(WID_SHOTGUN, WID_NAILGUN, TRUE);
		qc::VR_AGT_PairCheck (4.0f, 6.0f, G->TRUE_);
		// VR_AGT_PairCheck(WID_SUPER_SHOTGUN, WID_GRENADE_LAUNCHER, TRUE);
		qc::VR_AGT_PairCheck (5.0f, 8.0f, G->TRUE_);
		// VR_AGT_PairCheck(WID_SUPER_NAILGUN, WID_LIGHTNING, TRUE);
		qc::VR_AGT_PairCheck (7.0f, 11.0f, G->TRUE_);
		// VR_AGT_PairCheck(WID_SHOTGUN, WID_ROCKET_LAUNCHER, FALSE);
		qc::VR_AGT_PairCheck (4.0f, 10.0f, G->cVR_OffHand);
		// VR_AGT_PairCheck(WID_ROCKET_LAUNCHER, WID_SHOTGUN, FALSE);
		qc::VR_AGT_PairCheck (10.0f, 4.0f, G->cVR_OffHand);
		// VR_AGT_PairCheck(WID_SHOTGUN, WID_CHAINSAW, FALSE);
		qc::VR_AGT_PairCheck (4.0f, 14.0f, G->cVR_OffHand);
		// VR_AGT_PairCheck(WID_SHOTGUN, WID_AXE, TRUE);
		qc::VR_AGT_PairCheck (4.0f, 2.0f, G->TRUE_);
		// VR_AGT_PairCheck(WID_AXE, WID_SHOTGUN, FALSE);
		qc::VR_AGT_PairCheck (2.0f, 4.0f, G->cVR_OffHand);
		// VR_AGT_PairCheck(WID_AXE, WID_SWORD, TRUE);
		qc::VR_AGT_PairCheck (2.0f, 13.0f, G->TRUE_);
		// "rocket launcher %g:", VR_AG_Pairable(WID_ROCKET_LAUNCHER, 0), VR_AG_Pairable(WID_LASER_CANNON, 0),
		F (OFS_RETURN) = qc::VR_AG_Pairable (10.0f, 0.0f);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (12.0f, 0.0f);
		// VR_AG_Pairable(WID_CHAINSAW, 0), VR_AG_Pairable(WID_MJOLNIR, 0), VR_AG_Pairable(WID_ADROCKET, 0)),
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (14.0f, 0.0f);
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (3.0f, 0.0f);
		t3 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (20.0f, 0.0f);
		bi::sprintf (qstr::guns_the_big_ones_pair_rocket, t0, t1, t2, t3, F (OFS_RETURN));
		// !VR_AG_Pairable(WID_ROCKET_LAUNCHER, 0) && !VR_AG_Pairable(WID_LASER_CANNON, 0) &&
		t0 = F (OFS_RETURN);
		t1 = !qc::VR_AG_Pairable (10.0f, 0.0f);
		if (QI (t1))
		{
			t2 = !qc::VR_AG_Pairable (12.0f, 0.0f);
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			// !VR_AG_Pairable(WID_CHAINSAW, 0) && !VR_AG_Pairable(WID_MJOLNIR, 0) && !VR_AG_Pairable(WID_ADROCKET, 0));
			t2 = !qc::VR_AG_Pairable (14.0f, 0.0f);
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = !qc::VR_AG_Pairable (3.0f, 0.0f);
		}
		t1 = t1 && t2;
		if (QI (t1))
		{
			t2 = !qc::VR_AG_Pairable (20.0f, 0.0f);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
		// VR_AG_Pairable(WID_GRENADE_LAUNCHER, 0), VR_AG_Pairable(WID_LIGHTNING, 0), VR_AG_Pairable(WID_PROXIMITY_GUN, 0),
		F (OFS_RETURN) = qc::VR_AG_Pairable (8.0f, 0.0f);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (11.0f, 0.0f);
		t1 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (9.0f, 0.0f);
		// VR_AG_Pairable(WID_ADPLASMA, 0)), VR_AG_Pairable(WID_GRENADE_LAUNCHER, 0) && VR_AG_Pairable(WID_LIGHTNING, 0));
		t2 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_AG_Pairable (22.0f, 0.0f);
		bi::sprintf (qstr::guns_these_pair_grenade_launcher_g, t0, t1, t2, F (OFS_RETURN));
		t0 = F (OFS_RETURN);
		t1 = qc::VR_AG_Pairable (8.0f, 0.0f);
		if (t1 != 0.0f)
		{
			F (OFS_RETURN) = qc::VR_AG_Pairable (11.0f, 0.0f);
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (t1 && F (OFS_RETURN)));
		// float keepPen = cvar_hget(cvarh_vr_agrunt_dual_penalty);
		keepPen = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_penalty);
		// vr_agt_keep_err = cvar_hget(cvarh_vr_agrunt_aim_error);
		G->vr_agt_keep_err = qbi::cvar_hget (G->cvarh_vr_agrunt_aim_error);
		// cvar_set("vr_agrunt_aim_error", "4");
		bi::cvar_set (qstr::vr_agrunt_aim_error, qstr::n4);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// p.angles_y = p.angles_y - 15;
		QSETF (p, fld::angles_y, 700314, E (p)->angles.y - 15.0f);
		// entity a = VR_AGT_Spawn(WID_SHOTGUN, 220);
		a = qc::VR_AGT_Spawn (4.0f, 220.0f).ofs ();
		// p.angles_y = p.angles_y + 30;
		QSETF (p, fld::angles_y, 700322, E (p)->angles.y + 30.0f);
		// entity b = VR_AGT_SpawnPair(WID_SHOTGUN, WID_SHOTGUN, 220);
		b = qc::VR_AGT_SpawnPair (4.0f, 4.0f, 220.0f).ofs ();
		// p.angles_y = p.angles_y - 15;
		QSETF (p, fld::angles_y, 700331, E (p)->angles.y - 15.0f);
		// float heldBefore = vr_ag_ff_held;
		heldBefore = G->vr_ag_ff_held;
		// a.takedamage = DAMAGE_NO; // (side by side: the other's pellets)
		Ent (a).set (&qfields::takedamage, 0.0f);
		// b.takedamage = DAMAGE_NO;
		Ent (b).set (&qfields::takedamage, 0.0f);
		// VR_AGT_Volley(a, a.vr_ag_prop, 40);
		qc::VR_AGT_Volley (Ent (a), E (a)->vr_ag_prop, 40.0f);
		// float sp1 = vr_agt_kick_sum;
		sp1 = G->vr_agt_kick_sum;
		// float aim1 = vr_agt_kick_sum1;
		aim1 = G->vr_agt_kick_sum1;
		// VR_AGT_Volley(b, b.vr_ag_prop, 20);
		qc::VR_AGT_Volley (Ent (b), E (b)->vr_ag_prop, 20.0f);
		// float sp2 = vr_agt_kick_sum;
		sp2 = G->vr_agt_kick_sum;
		// float aim2 = vr_agt_kick_sum1;
		aim2 = G->vr_agt_kick_sum1;
		// VR_AGT_Volley(b, b.vr_ag_prop2, 20);
		qc::VR_AGT_Volley (Ent (b), E (b)->vr_ag_prop2, 20.0f);
		// sp2 = (sp2 + vr_agt_kick_sum) * 0.5;
		sp2 = (sp2 + G->vr_agt_kick_sum) * 0.5f;
		// aim2 = (aim2 + vr_agt_kick_sum1) * 0.5;
		aim2 = (aim2 + G->vr_agt_kick_sum1) * 0.5f;
		// float want = 1 + keepPen * (1 / max(0.05, cvar_hget(cvarh_vr_2h_spread_reduction)) - 1);
		t0 = 1.0f / qbi::max_ (0.0500000007f, qbi::cvar_hget (G->cvarh_vr_2h_spread_reduction));
		want = 1.0f + (keepPen * (t0 - 1.0f));
		// "held for a friend:", keepPen, sp1, sp2, sp2 / max(0.001, sp1), want, vr_ag_ff_held - heldBefore),
		t0 = sp2 / qbi::max_ (0.00100000005f, sp1);
		bi::sprintf (qstr::guns_penalty_g_pellets_2f_deg, keepPen, sp1, sp2, t0, want, G->vr_ag_ff_held - heldBefore);
		// fabs(sp2 / max(0.001, sp1) - want) < 0.15 * want && vr_ag_ff_held == heldBefore);
		t0 = F (OFS_RETURN);
		t1 = sp2 / qbi::max_ (0.00100000005f, sp1);
		F (OFS_RETURN) = qbi::fabs (t1 - want);
		qc::VR_AGT_Check (Str (QI (t0)),
		                  float ((F (OFS_RETURN) < (0.150000006f * want)) && (G->vr_ag_ff_held == heldBefore)));
		// aim2 / max(0.001, aim1), want), fabs(aim2 / max(0.001, aim1) - want) < 0.25 * want);
		t0 = aim2 / qbi::max_ (0.00100000005f, aim1);
		bi::sprintf (qstr::guns_aims_2f_deg_off_one, aim1, aim2, t0, want);
		t0 = F (OFS_RETURN);
		t1 = aim2 / qbi::max_ (0.00100000005f, aim1);
		F (OFS_RETURN) = qbi::fabs (t1 - want);
		qc::VR_AGT_Check (Str (QI (t0)), float (F (OFS_RETURN) < (0.25f * want)));
		// cvar_set("vr_agrunt_dual_penalty", "0");
		bi::cvar_set (qstr::vr_agrunt_dual_penalty, qstr::n0);
		// VR_AGT_Volley(b, b.vr_ag_prop, 40);
		qc::VR_AGT_Volley (Ent (b), E (b)->vr_ag_prop, 40.0f);
		// VR_AGT_Check(sprintf("guns: penalty 0: two shotguns' pellets %.2f deg off (one gun %.2f):", vr_agt_kick_sum, sp1),
		bi::sprintf (qstr::guns_penalty_0_two_shotguns_pellets, G->vr_agt_kick_sum, sp1);
		// fabs(vr_agt_kick_sum / max(0.001, sp1) - 1) < 0.15);
		t0 = F (OFS_RETURN);
		t1 = qbi::fabs ((G->vr_agt_kick_sum / qbi::max_ (0.00100000005f, sp1)) - 1.0f) < 0.150000006f;
		qc::VR_AGT_Check (Str (QI (t0)), t1);
		// cvar_set("vr_agrunt_dual_penalty", ftos(keepPen));
		bi::cvar_set (qstr::vr_agrunt_dual_penalty, Str (QI (bi::ftos (keepPen).bits ())));
		// cvar_set("vr_agrunt_aim_error", ftos(vr_agt_keep_err));
		bi::cvar_set (qstr::vr_agrunt_aim_error, Str (QI (bi::ftos (G->vr_agt_keep_err).bits ())));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// VR_AGT_Remove(a);
		qc::VR_AGT_Remove (Ent (a));
		// VR_AGT_RemovePair(b);
		qc::VR_AGT_RemovePair (Ent (b));
		// "nailgun %.0f, grenade launcher %.0f, thunderbolt %.0f", weaponheft(WeaponIdToModel(WID_SHOTGUN, 0), 1),
		// weaponheft(WeaponIdToModel(WID_SUPER_SHOTGUN, 0), 1), weaponheft(WeaponIdToModel(WID_NAILGUN, 0), 1),
		t0 = bi::weaponheft (Str (QI (qc::WeaponIdToModel (4.0f, 0.0f).bits ())), 1.0f);
		t1 = bi::weaponheft (Str (QI (qc::WeaponIdToModel (5.0f, 0.0f).bits ())), 1.0f);
		// weaponheft(WeaponIdToModel(WID_SUPER_NAILGUN, 0), 1), weaponheft(WeaponIdToModel(WID_GRENADE_LAUNCHER, 0), 1),
		t2 = bi::weaponheft (Str (QI (qc::WeaponIdToModel (6.0f, 0.0f).bits ())), 1.0f);
		t3 = bi::weaponheft (Str (QI (qc::WeaponIdToModel (7.0f, 0.0f).bits ())), 1.0f);
		// weaponheft(WeaponIdToModel(WID_LIGHTNING, 0), 1)));
		t4 = bi::weaponheft (Str (QI (qc::WeaponIdToModel (8.0f, 0.0f).bits ())), 1.0f);
		bi::weaponheft (Str (QI (qc::WeaponIdToModel (11.0f, 0.0f).bits ())), 1.0f);
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::guns_kicks_deg_s_a_shot, t0, t1, t2, t3, t4, F (OFS_RETURN)).bits ())));
		// vr_agt_keep_heft = cvar_hget(cvarh_vr_wofs_w_heft_05);
		G->vr_agt_keep_heft = qbi::cvar_hget (G->cvarh_vr_wofs_w_heft_05);
		// cvar_set("vr_wofs_w_heft_05", "0.5");
		bi::cvar_set (qstr::vr_wofs_w_heft_05, qstr::n0_5);
		// vr_agt_grunt = VR_AGT_SpawnPair(WID_SUPER_NAILGUN, WID_SUPER_NAILGUN, 220);
		G->vr_agt_grunt = qc::VR_AGT_SpawnPair (7.0f, 7.0f, 220.0f);
		// p.angles_y = p.angles_y + 25; // (side by side: neither in the other's line of fire)
		QSETF (p, fld::angles_y, 700522, E (p)->angles.y + 25.0f);
		// vr_agt_g2 = VR_AGT_Spawn(WID_SUPER_NAILGUN, 260);
		G->vr_agt_g2 = qc::VR_AGT_Spawn (7.0f, 260.0f);
		// p.angles_y = p.angles_y - 25;
		QSETF (p, fld::angles_y, 700530, E (p)->angles.y - 25.0f);
		// vr_agt_grunt.takedamage = DAMAGE_NO;
		G->vr_agt_grunt.set (&qfields::takedamage, 0.0f);
		// vr_agt_g2.takedamage = DAMAGE_NO;
		G->vr_agt_g2.set (&qfields::takedamage, 0.0f);
		// p.flags = p.flags | FL_GODMODE;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// vr_agt_kick_sum = 0;
		G->vr_agt_kick_sum = 0.0f;
		// vr_agt_kick_sum1 = 0;
		G->vr_agt_kick_sum1 = 0.0f;
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vr_agt_until = time;
		G->vr_agt_until = G->time;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// g.nextthink = time + 1;
		Ent (g_).set (&qfields::nextthink, G->time + 1.0f);
		// vr_agt_g2.nextthink = time + 1;
		G->vr_agt_g2.set (&qfields::nextthink, G->time + 1.0f);
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// vr_agt_until = time + 0.1;
		G->vr_agt_until = G->time + 0.100000001f;
		// entity oldself = self;
		// self = g;
		{
			const SelfScope selfScope {Ent (g_)};
			// g.enemy = p;
			Ent (g_).set (&qfields::enemy, Ent (p));
			// g.vr_ag_prop.weaponinst.wi_clip = 50;
			Ent (E (E (g_)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 50.0f);
			// VR_AG_ShootProp(g.vr_ag_prop);
			qc::VR_AG_ShootProp (E (g_)->vr_ag_prop);
			// float k2 = vr_ag_last_kick;
			k2 = G->vr_ag_last_kick;
			// self = vr_agt_g2;
			G->self = G->vr_agt_g2;
			// vr_agt_g2.enemy = p;
			G->vr_agt_g2.set (&qfields::enemy, Ent (p));
			// vr_agt_g2.vr_ag_prop.weaponinst.wi_clip = 50;
			Ent (E (E (G->vr_agt_g2)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 50.0f);
			// VR_AG_ShootProp(vr_agt_g2.vr_ag_prop);
			qc::VR_AG_ShootProp (Ent (QI (E (G->vr_agt_g2)->vr_ag_prop.bits ())));
			// float k1 = vr_ag_last_kick;
			k1 = G->vr_ag_last_kick;
			// self = oldself;
		}
		// vr_agt_index + 1, k2, g.vr_ag_prop.vr_ag_hk, k1));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::guns_kick_shot_g_two_super, G->vr_agt_index + 1.0f, k2, E (E (g_)->vr_ag_prop)->vr_ag_hk, k1)
		        .bits ())));
		// vr_agt_kick_sum = vr_agt_kick_sum + k2;
		G->vr_agt_kick_sum = G->vr_agt_kick_sum + k2;
		// vr_agt_kick_sum1 = vr_agt_kick_sum1 + k1;
		G->vr_agt_kick_sum1 = G->vr_agt_kick_sum1 + k1;
		// vr_agt_index = vr_agt_index + 1;
		G->vr_agt_index = G->vr_agt_index + 1.0f;
		// if(vr_agt_index < 6) { return; }
		if (G->vr_agt_index < 6.0f)
		{
			return;
		}
		// float kickNow = weaponheft(WeaponIdToModel(WID_SUPER_NAILGUN, 0), 1);
		kickNow = bi::weaponheft (Str (QI (qc::WeaponIdToModel (7.0f, 0.0f).bits ())), 1.0f);
		// cvar_set("vr_wofs_w_heft_05", ftos(vr_agt_keep_heft));
		bi::cvar_set (qstr::vr_wofs_w_heft_05, Str (QI (bi::ftos (G->vr_agt_keep_heft).bits ())));
		// kickNow, vr_agt_kick_sum, vr_agt_kick_sum1), vr_agt_kick_sum1 == 0 && vr_agt_kick_sum > 0);
		bi::sprintf (qstr::guns_kick_0f_deg_s_at, kickNow, G->vr_agt_kick_sum, G->vr_agt_kick_sum1);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((G->vr_agt_kick_sum1 == 0.0f) && (G->vr_agt_kick_sum > 0.0f)));
		// VR_AGT_RemovePair(g);
		qc::VR_AGT_RemovePair (Ent (g_));
		// VR_AGT_Remove(vr_agt_g2);
		qc::VR_AGT_Remove (G->vr_agt_g2);
		// vr_agt_grunt = VR_AGT_SpawnPair(WID_NAILGUN, WID_SHOTGUN, 200);
		G->vr_agt_grunt = qc::VR_AGT_SpawnPair (6.0f, 4.0f, 200.0f);
		// g = vr_agt_grunt;
		g_ = G->vr_agt_grunt.ofs ();
		// g.vr_ag_prop.weaponinst.wi_clip = 6;
		Ent (E (E (g_)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 6.0f);
		// g.vr_ag_prop2.weaponinst.wi_clip = 2;
		Ent (E (E (g_)->vr_ag_prop2)->weaponinst).set (&qfields::wi_clip, 2.0f);
		// g.vr_ag_reserve2 = 8;
		Ent (g_).set (&qfields::vr_ag_reserve2, 8.0f);
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_until = time + 12;
		G->vr_agt_until = G->time + 12.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 2)
	if (G->vr_agt_step == 2.0f)
	{
		// entity pa = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop2 : g.vr_ag_prop;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary = E (g_)->vr_ag_prop2.ofs ();
		}
		else
		{
			ternary = E (g_)->vr_ag_prop.ofs ();
		}
		pa = ternary;
		// entity pb = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77517 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77517 = E (g_)->vr_ag_prop2.ofs ();
		}
		pb = ternary_77517;
		// if(time < vr_agt_until && (g.vr_ag_reloads < 1 || pa.vr_ag_total_shots < 1 || pb.vr_ag_total_shots < 1)) { return; }
		t0 = G->time < G->vr_agt_until;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_reloads < 1.0f;
			if (!QI (t1))
			{
				t2 = E (pa)->vr_ag_total_shots < 1.0f;
			}
			t1 = t1 || t2;
			if (!QI (t1))
			{
				t2 = E (pb)->vr_ag_total_shots < 1.0f;
			}
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			return;
		}
		// pa.vr_ag_total_shots, pb.netname, pb.vr_ag_total_shots, g.vr_ag_reloads, (g.vr_ag_prop != world) + (g.vr_ag_prop2 != world)),
		bi::sprintf (qstr::guns_fight_right_s_g_shots,
		             E (pa)->netname.bits (),
		             E (pa)->vr_ag_total_shots,
		             E (pb)->netname.bits (),
		             E (pb)->vr_ag_total_shots,
		             E (g_)->vr_ag_reloads,
		             (E (g_)->vr_ag_prop != G->world) + (E (g_)->vr_ag_prop2 != G->world));
		// pa.vr_ag_total_shots >= 1 && pb.vr_ag_total_shots >= 1 && g.vr_ag_reloads >= 1 && g.vr_ag_prop2);
		t0 = E (pa)->vr_ag_total_shots >= 1.0f;
		t1 = F (OFS_RETURN);
		if (QI (t0))
		{
			t2 = E (pb)->vr_ag_total_shots >= 1.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (g_)->vr_ag_reloads >= 1.0f;
		}
		t0 = t0 && t2;
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && E (g_)->vr_ag_prop2.bits ()));
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// g.health = -10;
		Ent (g_).set (&qfields::health, -10.0f);
		// Killed(g, p);
		qc::Killed (Ent (g_), Ent (p));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_until = time + 1;
		G->vr_agt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 3)
	if (G->vr_agt_step == 3.0f)
	{
		// if(time < vr_agt_until) { return; }
		if (G->time < G->vr_agt_until)
		{
			return;
		}
		// vr_agt_count = 0;
		G->vr_agt_count = 0.0f;
		// entity e = find(world, classname, "thrown_weapon");
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// vr_agt_count = vr_agt_count + 1;
			G->vr_agt_count = G->vr_agt_count + 1.0f;
			// e = find(e, classname, "thrown_weapon");
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// }
		// VR_AGT_Check(sprintf("guns: died: %g weapons fell:", vr_agt_count), vr_agt_count == 2);
		bi::sprintf (qstr::guns_died_g_weapons_fell, G->vr_agt_count);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (G->vr_agt_count == 2.0f));
		// p.flags = p.flags - (p.flags & FL_GODMODE);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		Ent (p).set (&qfields::flags, t0);
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// p.flags = p.flags | FL_NOTARGET;
		Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		// vr_agt_keep_pickup = cvar_hget(cvarh_vr_agrunt_dual_pickup);
		G->vr_agt_keep_pickup = qbi::cvar_hget (G->cvarh_vr_agrunt_dual_pickup);
		// cvar_set("vr_agrunt_dual_pickup", "0");
		bi::cvar_set (qstr::vr_agrunt_dual_pickup, qstr::n0);
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 260);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 260.0f);
		// p.angles_y = p.angles_y + 25;
		QSETF (p, fld::angles_y, 700765, E (p)->angles.y + 25.0f);
		// entity src = VR_AGT_Spawn(WID_NAILGUN, 220); // (a grunt dropping its nail gun: it lies there)
		src = qc::VR_AGT_Spawn (6.0f, 220.0f).ofs ();
		// p.angles_y = p.angles_y - 25;
		QSETF (p, fld::angles_y, 700773, E (p)->angles.y - 25.0f);
		// VR_AG_DropHeld(src, '0 0 0');
		qc::VR_AG_DropHeld (Ent (src), glm::vec3 (0.0f, 0.0f, 0.0f));
		// VR_AGT_Remove(src);
		qc::VR_AGT_Remove (Ent (src));
		// vr_agt_step = 4;
		G->vr_agt_step = 4.0f;
		// vr_agt_until = time + 6;
		G->vr_agt_until = G->time + 6.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 4)
	if (G->vr_agt_step == 4.0f)
	{
		// if(time < vr_agt_until && !g.vr_ag_prop2) { return; }
		t0 = G->time < G->vr_agt_until;
		if (QI (t0))
		{
			t1 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		if (t0 && t1)
		{
			return;
		}
		// VR_AGT_Check(sprintf("guns: pickup 0: left hand %s:", g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "empty"), !g.vr_ag_prop2);
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77520 = E (E (g_)->vr_ag_prop2)->netname.id ();
		}
		else
		{
			ternary_77520 = qstr::empty_2.id ();
		}
		bi::sprintf (qstr::guns_pickup_0_left_hand_s, ternary_77520);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (QCPP_ENOT (E (g_)->vr_ag_prop2)));
		// cvar_set("vr_agrunt_dual_pickup", "1");
		bi::cvar_set (qstr::vr_agrunt_dual_pickup, qstr::n1);
		// vr_agt_step = 5;
		G->vr_agt_step = 5.0f;
		// vr_agt_until = time + 12;
		G->vr_agt_until = G->time + 12.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 5)
	if (G->vr_agt_step == 5.0f)
	{
		// if(time < vr_agt_until && !(g.vr_ag_prop2 && g.vr_ag_took_at <= 0)) { return; }
		t0 = G->time < G->vr_agt_until;
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t1))
			{
				t2 = E (g_)->vr_ag_took_at <= 0.0f;
			}
			t1 = !(t1 && t2);
		}
		if (t0 && t1)
		{
			return;
		}
		// entity l = g.vr_ag_prop.vr_ag_left ? g.vr_ag_prop : g.vr_ag_prop2;
		if (E (E (g_)->vr_ag_prop)->vr_ag_left != 0.0f)
		{
			ternary_77522 = E (g_)->vr_ag_prop.ofs ();
		}
		else
		{
			ternary_77522 = E (g_)->vr_ag_prop2.ofs ();
		}
		l = ternary_77522;
		// VR_AGT_Check(sprintf("guns: pickup 1: %g pickups, left hand %s:", g.vr_ag_pickups, l ? l.netname : "empty"),
		if (l)
		{
			ternary_77523 = E (l)->netname.id ();
		}
		else
		{
			ternary_77523 = qstr::empty_2.id ();
		}
		// l && l.weapon == WID_NAILGUN);
		t0 = bi::sprintf (qstr::guns_pickup_1_g_pickups_left, E (g_)->vr_ag_pickups, ternary_77523).bits ();
		if (l)
		{
			t1 = E (l)->weapon == 6.0f;
		}
		qc::VR_AGT_Check (Str (QI (t0)), float (QF (l) && t1));
		// cvar_set("vr_agrunt_dual_pickup", ftos(vr_agt_keep_pickup));
		bi::cvar_set (qstr::vr_agrunt_dual_pickup, Str (QI (bi::ftos (G->vr_agt_keep_pickup).bits ())));
		// p.flags = p.flags - (p.flags & FL_NOTARGET);
		t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (p).set (&qfields::flags, t0);
		// VR_Test_VerdictPart("guns:");
		qc::VR_Test_VerdictPart (qstr::guns);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_test.qc:1246
float VR_AGT_SheetSet (float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_SheetSet);
	// vr_agt_sheet_w2 = -1;
	G->vr_agt_sheet_w2 = -1.0f;
	// if(s == 0) { return -1; }
	if (s == 0.0f)
	{
		return -1.0f;
	}
	// if(s == 1) { return WID_SWORD; }
	if (s == 1.0f)
	{
		return 13.0f;
	}
	// if(s == 2) { return WID_AXE; }
	if (s == 2.0f)
	{
		return 2.0f;
	}
	// if(s == 3) { return WID_SHOTGUN; }
	if (s == 3.0f)
	{
		return 4.0f;
	}
	// if(s == 4) { return WID_SUPER_SHOTGUN; }
	if (s == 4.0f)
	{
		return 5.0f;
	}
	// if(s == 5) { return WID_NAILGUN; }
	if (s == 5.0f)
	{
		return 6.0f;
	}
	// if(s == 6) { return WID_SUPER_NAILGUN; }
	if (s == 6.0f)
	{
		return 7.0f;
	}
	// if(s == 7) { return WID_GRENADE_LAUNCHER; }
	if (s == 7.0f)
	{
		return 8.0f;
	}
	// if(s == 8) { return WID_ROCKET_LAUNCHER; }
	if (s == 8.0f)
	{
		return 10.0f;
	}
	// if(s == 9) { return WID_LIGHTNING; }
	if (s == 9.0f)
	{
		return 11.0f;
	}
	// if(s == 10) { return WID_ENFRIFLE; }
	if (s == 10.0f)
	{
		return 16.0f;
	}
	// if(s == 11) { vr_agt_sheet_w2 = WID_SHOTGUN; return WID_SHOTGUN; }
	if (s == 11.0f)
	{
		G->vr_agt_sheet_w2 = 4.0f;
		return 4.0f;
	}
	// if(s == 12) { vr_agt_sheet_w2 = WID_AXE; return WID_AXE; }
	if (s == 12.0f)
	{
		G->vr_agt_sheet_w2 = 2.0f;
		return 2.0f;
	}
	// if(s == 14) { vr_agt_sheet_w2 = WID_SWORD; return WID_SWORD; } // (the one-handed melee weapons left-handed too)
	if (s == 14.0f)
	{
		G->vr_agt_sheet_w2 = 13.0f;
		return 13.0f;
	}
	// if(s == 15) { vr_agt_sheet_w2 = WID_CROWBAR; return WID_CROWBAR; }
	if (s == 15.0f)
	{
		G->vr_agt_sheet_w2 = 17.0f;
		return 17.0f;
	}
	// if(s == 16) { return WID_NAILPISTOL; }
	if (s == 16.0f)
	{
		return 29.0f;
	}
	// if(s == 17) { vr_agt_sheet_w2 = WID_NAILPISTOL; return WID_NAILPISTOL; } // (a pair)
	if (s == 17.0f)
	{
		G->vr_agt_sheet_w2 = 29.0f;
		return 29.0f;
	}
	// return WID_CHAINSAW;
	return 14.0f;
}

// vr_armedgrunt_test.qc:1268
Str VR_AGT_SheetPoseName (float p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_SheetPoseName);
	// if(p == 0) { return "idle"; }
	if (p == 0.0f)
	{
		return qstr::idle;
	}
	// if(p == 1) { return "aim ahead"; }
	if (p == 1.0f)
	{
		return qstr::aim_ahead;
	}
	// if(p == 2) { return "aim up"; }
	if (p == 2.0f)
	{
		return qstr::aim_up;
	}
	// if(p == 3) { return "aim down"; }
	if (p == 3.0f)
	{
		return qstr::aim_down;
	}
	// if(p == 4) { return "aim left"; }
	if (p == 4.0f)
	{
		return qstr::aim_left;
	}
	// if(p == 5) { return "aim right"; }
	if (p == 5.0f)
	{
		return qstr::aim_right;
	}
	// if(p == 6) { return "run"; }
	if (p == 6.0f)
	{
		return qstr::run;
	}
	// if(p == 7) { return "take up"; }
	if (p == 7.0f)
	{
		return qstr::take_up;
	}
	// if(p == 8) { return "pain"; }
	if (p == 8.0f)
	{
		return qstr::pain;
	}
	// return "blow";
	return qstr::blow;
}

// vr_armedgrunt_test.qc:1283
void VR_AGT_SheetPose (Ent g_, float pose)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGT_SheetPose);
	float sheet, takeSheet, tk, ternary, strike, cs, ternary_77514, ternary_77515, ternary_77516, c, ternary_77518,
	    ternary_77519, ternary_77520, ternary_77521, ternary_77522, t0;
	int p;
	glm::vec3 chest, t, v0;
	// VR_AM_Row(g.vr_ag_kind);
	qc::VR_AM_Row (E (g_)->vr_ag_kind);
	// entity p = g.vr_ag_prop;
	p = E (g_)->vr_ag_prop.ofs ();
	// g.nextthink = time + 1;
	g_.set (&qfields::nextthink, G->time + 1.0f);
	// g.velocity = '0 0 0';
	g_.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.vr_ag_aim = '0 0 0';
	g_.set (&qfields::vr_ag_aim, glm::vec3 (0.0f, 0.0f, 0.0f));
	// g.enemy = world;
	g_.set (&qfields::enemy, G->world);
	// g.frame = VR_AM_StandFrame(g, 0);
	g_.set (&qfields::frame, qc::VR_AM_StandFrame (g_, 0.0f));
	// makevectors([0, g.angles_y, 0]);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (g_)->angles.y);
	// vector chest = g.origin + '0 0 12';
	chest = E (g_)->origin + glm::vec3 (0.0f, 0.0f, 12.0f);
	// vector t = chest + v_forward * 200;
	t = chest + (G->v_forward * 200.0f);
	// if(pose == 2) { t = chest + v_forward * 140 + '0 0 140'; }
	if (pose == 2.0f)
	{
		t = (chest + (G->v_forward * 140.0f)) + glm::vec3 (0.0f, 0.0f, 140.0f);
	}
	// if(pose == 3) { t = chest + v_forward * 170 - '0 0 100'; }
	if (pose == 3.0f)
	{
		t = (chest + (G->v_forward * 170.0f)) - glm::vec3 (0.0f, 0.0f, 100.0f);
	}
	// if(pose == 4) { t = chest + v_forward * 150 - v_right * 130; }
	if (pose == 4.0f)
	{
		t = (chest + (G->v_forward * 150.0f)) - (G->v_right * 130.0f);
	}
	// if(pose == 5) { t = chest + v_forward * 150 + v_right * 130; }
	if (pose == 5.0f)
	{
		t = (chest + (G->v_forward * 150.0f)) + (G->v_right * 130.0f);
	}
	// setorigin(vr_agt_sheet_tgt, t);
	bi::setorigin (G->vr_agt_sheet_tgt, t);
	// if((pose >= 1 && pose <= 5) || pose == 9)
	t0 = (pose >= 1.0f) && (pose <= 5.0f);
	if (t0 || (pose == 9.0f))
	{
		// g.enemy = vr_agt_sheet_tgt;
		t0 = QF (QCPP_ADDRESS (g_, fld::enemy, 701009));
		QCPP_STOREP (QI (t0), G->vr_agt_sheet_tgt);
		// if(p && VR_AG_Class(p.weapon) != VR_AG_CLASS_MELEE)
		if (p)
		{
			t0 = qc::VR_AG_Class (E (p)->weapon) != 1.0f;
		}
		if (QF (p) && t0)
		{
			// g.vr_ag_aim = normalize(t - p.origin);
			g_.set (&qfields::vr_ag_aim, qbi::normalize (t - E (p)->origin));
		}
		// float sheet = cvar_hget(cvarh_scratch1) <= 0; // (the strike sheet: its eighths all on its stand frame)
	}
	sheet = qbi::cvar_hget (G->cvarh_scratch1) <= 0.0f;
	// if(pose == 6 && sheet)
	if ((pose == 6.0f) && sheet)
	{
		// g.frame = vr_am_f_run + (floor(time * 10) & 7);
		t0 = (float)((int)qbi::floor (G->time * 10.0f) & (int)7.0f);
		g_.set (&qfields::frame, G->vr_am_f_run + t0);
	}
	// if(pose == 7 && p && sheet)
	if (((pose == 7.0f) && QF (p)) && sheet)
	{
		// g.frame = vr_am_f_take + max(1, vr_am_n_take) - 1;
		g_.set (&qfields::frame, (G->vr_am_f_take + qbi::max_ (1.0f, G->vr_am_n_take)) - 1.0f);
		// g.vr_ag_took_at = time - 5; // (its hand just closed on it: still where it lay)
		g_.set (&qfields::vr_ag_took_at, G->time - 5.0f);
		// g.vr_ag_took_grab = time - 0.001;
		g_.set (&qfields::vr_ag_took_grab, G->time - 0.00100000005f);
		// float takeSheet = cvar_hget(cvarh_scratch1) < 0;
		takeSheet = qbi::cvar_hget (G->cvarh_scratch1) < 0.0f;
		// if(takeSheet && vr_agt_sheet_take < 1)
		if (takeSheet && (G->vr_agt_sheet_take < 1.0f))
		{
			// float tk = max(1, vr_am_n_take) * VR_AG_TAKE_FRAME;
			tk = qbi::max_ (1.0f, G->vr_am_n_take) * G->VR_MELEE_RELOAD_FROM_;
			// g.frame = vr_am_f_take + min(max(1, vr_am_n_take) - 1, floor(vr_agt_sheet_take * max(1, vr_am_n_take)));
			t0 = qbi::max_ (1.0f, G->vr_am_n_take) - 1.0f;
			F (OFS_RETURN) = qbi::max_ (1.0f, G->vr_am_n_take);
			F (OFS_RETURN) = qbi::floor (G->vr_agt_sheet_take * F (OFS_RETURN));
			F (OFS_RETURN) = qbi::min_ (t0, F (OFS_RETURN));
			g_.set (&qfields::frame, G->vr_am_f_take + F (OFS_RETURN));
			// g.vr_ag_took_at = time - vr_agt_sheet_take * tk;
			g_.set (&qfields::vr_ag_took_at, G->time - (G->vr_agt_sheet_take * tk));
			// g.vr_ag_took_grab = g.vr_ag_took_at + tk;
			g_.set (&qfields::vr_ag_took_grab, E (g_)->vr_ag_took_at + tk);
			// g.think = vr_ag_takestep; // (taking: its reach not cut short, VR_AG_PlaceProp; held, its nextthink ahead)
			g_.set (&qfields::think, G->vr_ag_takestep);
			// else if(takeSheet && vr_agt_sheet_take > 1)
		}
		else if (takeSheet && (G->vr_agt_sheet_take > 1.0f))
		{
			// g.vr_ag_took_grab = time - (vr_agt_sheet_take - 1) * VR_AG_LIFT_TIME; // (... on its way up)
			g_.set (&qfields::vr_ag_took_grab, G->time - ((G->vr_agt_sheet_take - 1.0f) * G->VR_BLADE_FROM_CLUB_));
		}
		// g.vr_ag_took_org = g.origin + v_forward * 18 + v_right * 4 + '0 0 -22';
		v0 = E (g_)->origin + (G->v_forward * 18.0f);
		g_.set (&qfields::vr_ag_took_org, (v0 + (G->v_right * 4.0f)) + glm::vec3 (0.0f, 0.0f, -22.0f));
		// g.vr_ag_took_fw = v_forward;
		g_.set (&qfields::vr_ag_took_fw, G->v_forward);
		// g.vr_ag_took_up = '0 0 1';
		g_.set (&qfields::vr_ag_took_up, glm::vec3 (0.0f, 0.0f, 1.0f));
		// else
		// g.vr_ag_took_at = 0;
	}
	else
	{
		g_.set (&qfields::vr_ag_took_at, 0.0f);
		// if(pose == 8 && sheet)
	}
	if ((pose == 8.0f) && sheet)
	{
		// g.frame = g.vr_ag_kind == VR_AM_ENFORCER ? 67 : 41;
		if (E (g_)->vr_ag_kind == G->TRUE_)
		{
			ternary = 67.0f;
		}
		else
		{
			ternary = 41.0f;
		}
		g_.set (&qfields::frame, ternary);
	}
	// float strike = cvar_hget(cvarh_scratch1); // (the strike sheet: its kind + 1; each pose an eighth of it)
	strike = qbi::cvar_hget (G->cvarh_scratch1);
	// if(strike > 0)
	if (strike > 0.0f)
	{
		// float cs = p ? VR_AG_Class(p.weapon) : VR_AG_CLASS_FISTS;
		if (p)
		{
			t0 = qc::VR_AG_Class (E (p)->weapon);
			ternary_77514 = t0;
		}
		else
		{
			ternary_77514 = 0.0f;
		}
		cs = ternary_77514;
		// if(cs == VR_AG_CLASS_MELEE || cs == VR_AG_CLASS_FISTS)
		if ((cs == 1.0f) || (cs == 0.0f))
		{
			// g.enemy = vr_agt_sheet_tgt;
			g_.set (&qfields::enemy, G->vr_agt_sheet_tgt);
			// setorigin(vr_agt_sheet_tgt, chest + v_forward * 40);
			bi::setorigin (G->vr_agt_sheet_tgt, chest + (G->v_forward * 40.0f));
			// g.vr_ag_act = cs == VR_AG_CLASS_FISTS ? VR_AGP_PUNCH : p.weapon == WID_CHAINSAW ? VR_AGP_SAW : VR_AGP_SWING;
			if (cs == 0.0f)
			{
				ternary_77515 = G->TRUE_;
			}
			else
			{
				if (E (p)->weapon == 14.0f)
				{
					ternary_77516 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77516 = G->VR_ATT_DAGGER_;
				}
				ternary_77515 = ternary_77516;
			}
			g_.set (&qfields::vr_ag_act, ternary_77515);
			// g.vr_ag_act_kind = strike - 1;
			g_.set (&qfields::vr_ag_act_kind, strike - 1.0f);
			// g.vr_ag_act_hand = 0;
			g_.set (&qfields::vr_ag_act_hand, 0.0f);
			// g.vr_ag_act_hit = 2;
			g_.set (&qfields::vr_ag_act_hit, 2.0f);
			// g.vr_ag_act_hitl = 1;
			g_.set (&qfields::vr_ag_act_hitl, 1.0f);
			// g.vr_ag_act_tick = time;
			g_.set (&qfields::vr_ag_act_tick, G->time);
			// g.vr_ag_act_var = 0.5;
			g_.set (&qfields::vr_ag_act_var, 0.5f);
			// g.vr_ag_readyw = 0.7;
			g_.set (&qfields::vr_ag_readyw, 0.699999988f);
			// g.vr_ag_act_at = time - VR_AGP_Length(g) * (pose + 0.5) / 8;
			F (OFS_RETURN) = qc::VR_AGP_Length (g_);
			g_.set (&qfields::vr_ag_act_at, G->time - ((F (OFS_RETURN) * (pose + 0.5f)) / 8.0f));
		}
		// g.vr_ag_took_at = 0;
		g_.set (&qfields::vr_ag_took_at, 0.0f);
		// return;
		return;
	}
	// if(pose == 9)
	if (pose == 9.0f)
	{
		// float c = p ? VR_AG_Class(p.weapon) : VR_AG_CLASS_FISTS;
		if (p)
		{
			t0 = qc::VR_AG_Class (E (p)->weapon);
			ternary_77518 = t0;
		}
		else
		{
			ternary_77518 = 0.0f;
		}
		c = ternary_77518;
		// if(c == VR_AG_CLASS_MELEE || c == VR_AG_CLASS_FISTS)
		if ((c == 1.0f) || (c == 0.0f))
		{
			// g.vr_ag_act = c == VR_AG_CLASS_FISTS ? VR_AGP_PUNCH : p.weapon == WID_CHAINSAW ? VR_AGP_SAW : VR_AGP_SWING;
			if (c == 0.0f)
			{
				ternary_77519 = G->TRUE_;
			}
			else
			{
				if (E (p)->weapon == 14.0f)
				{
					ternary_77520 = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				}
				else
				{
					ternary_77520 = G->VR_ATT_DAGGER_;
				}
				ternary_77519 = ternary_77520;
			}
			g_.set (&qfields::vr_ag_act, ternary_77519);
			// g.vr_ag_act_kind = c == VR_AG_CLASS_FISTS ? 1 : 0;
			if (c == 0.0f)
			{
				ternary_77521 = 1.0f;
			}
			else
			{
				ternary_77521 = 0.0f;
			}
			g_.set (&qfields::vr_ag_act_kind, ternary_77521);
			// g.vr_ag_act_hand = 0;
			g_.set (&qfields::vr_ag_act_hand, 0.0f);
			// g.vr_ag_act_hit = 2;
			g_.set (&qfields::vr_ag_act_hit, 2.0f);
			// g.vr_ag_act_hitl = 1;
			g_.set (&qfields::vr_ag_act_hitl, 1.0f);
			// g.vr_ag_act_tick = time;
			g_.set (&qfields::vr_ag_act_tick, G->time);
			// VR_AGP_Times(g);
			qc::VR_AGP_Times (g_);
			// g.vr_ag_act_at = time - vr_agp_tw - (c == VR_AG_CLASS_FISTS ? 0.8 : 0.6) * vr_agp_ts;
			t0 = G->time - G->vr_agp_tw;
			if (c == 0.0f)
			{
				ternary_77522 = 0.800000012f;
			}
			else
			{
				ternary_77522 = 0.600000024f;
			}
			t0 = t0 - (ternary_77522 * G->vr_agp_ts);
			g_.set (&qfields::vr_ag_act_at, t0);
			// };
			return;
		}
		// g.vr_ag_kick_at = time - 0.05;
		g_.set (&qfields::vr_ag_kick_at, G->time - 0.0500000007f);
		// if(p) { p.vr_ag_kick_at = time - 0.05; }
		if (p)
		{
			Ent (p).set (&qfields::vr_ag_kick_at, G->time - 0.0500000007f);
		}
		// if(g.vr_ag_prop2) { g.vr_ag_prop2.vr_ag_kick_at = time - 0.05; }
		if (E (g_)->vr_ag_prop2)
		{
			E (g_)->vr_ag_prop2.set (&qfields::vr_ag_kick_at, G->time - 0.0500000007f);
		}
		// };
	}
}

// vr_armedgrunt_test.qc:1392
void VR_AGTest_Sheet ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Sheet);
	float first, last, ternary, hold, ternary_77504, w1, ternary_77506, ternary_77507, tag, ternary_77510, strike,
	    takes, ternary_77513, ternary_77514, ternary_77515, ternary_77516, ternary_77517, ternary_77520, s,
	    ternary_77531, ternary_77532, ternary_77533, ternary_77534, t0;
	int t1 = I (77536); // (read before written on a path: the VM's slot)
	int pl, g_, ternary_77518, ternary_77519, ternary_77522, ternary_77523, ternary_77524, ternary_77525, ternary_77526,
	    ternary_77527, ternary_77528, ternary_77529, ternary_77530;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// float first = cvar_hget(cvarh_scratch2);
	first = qbi::cvar_hget (G->cvarh_scratch2);
	// float last = cvar_hget(cvarh_scratch3) >= first ? cvar_hget(cvarh_scratch3) : first;
	t0 = qbi::cvar_hget (G->cvarh_scratch3) >= first;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_scratch3);
		ternary = t0;
	}
	else
	{
		ternary = first;
	}
	last = ternary;
	// float hold = cvar_hget(cvarh_temp1) > 0 ? cvar_hget(cvarh_temp1) : 0.7;
	t0 = qbi::cvar_hget (G->cvarh_temp1) > 0.0f;
	if (QI (t0))
	{
		t0 = qbi::cvar_hget (G->cvarh_temp1);
		ternary_77504 = t0;
	}
	else
	{
		ternary_77504 = 0.699999988f;
	}
	hold = ternary_77504;
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// VR_AGT_ClearWeapons();
		qc::VR_AGT_ClearWeapons ();
		// pl.flags = pl.flags | FL_NOTARGET;
		t0 = (float)((int)E (pl)->flags | (int)G->VR_HANDGUARD_MAIN_);
		t1 = QCPP_ADDRESS (pl, fld::flags, 701286);
		QCPP_STOREP (t1, QI (t0));
		// if(vr_agt_grunt && vr_agt_grunt.classname != "" && vr_agt_grunt.health > 0) { VR_AGT_Remove(vr_agt_grunt); }
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		t0 = G->vr_agt_grunt.bits () && t0;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_agt_grunt)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// if(!vr_agt_sheet_tgt) { vr_agt_sheet_tgt = spawn(); vr_agt_sheet_tgt.classname = "vr_agt_sheet_target"; }
		if (!G->vr_agt_sheet_tgt)
		{
			G->vr_agt_sheet_tgt = Ent (bi::spawn ().ofs ());
			G->vr_agt_sheet_tgt.set (&qfields::classname, qstr::vr_agt_sheet_target);
		}
		// vr_agt_sheet_set = first;
		G->vr_agt_sheet_set = first;
		// vr_agt_sheet_pose = 0;
		G->vr_agt_sheet_pose = 0.0f;
		// vr_agt_sheet_view = 0;
		G->vr_agt_sheet_view = 0.0f;
		// vr_agt_sheet_torso = cvar_hget(cvarh_vr_agrunt_strike_torso);
		G->vr_agt_sheet_torso = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_torso);
		// vr_agt_sheet_shoulder = cvar_hget(cvarh_vr_agrunt_strike_shoulder);
		G->vr_agt_sheet_shoulder = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_shoulder);
		// localcmd("vr_agrunt_ik_err\n"); // (counted afresh)
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
	}
	// if(vr_agt_step == 1)
	t0 = G->vr_agt_step == 1.0f;
	if (QI (t0))
	{
		// if(vr_agt_grunt && vr_agt_grunt.classname != "" && vr_agt_grunt.health > 0) { VR_AGT_Remove(vr_agt_grunt); }
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		t0 = G->vr_agt_grunt.bits () && t0;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_agt_grunt)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// float w1 = VR_AGT_SheetSet(vr_agt_sheet_set);
		w1 = qc::VR_AGT_SheetSet (G->vr_agt_sheet_set);
		// vr_agt_weapon2 = vr_agt_sheet_w2 >= 0 ? vr_agt_sheet_w2 : 0;
		if (G->vr_agt_sheet_w2 >= 0.0f)
		{
			ternary_77506 = G->vr_agt_sheet_w2;
		}
		else
		{
			ternary_77506 = 0.0f;
		}
		G->vr_agt_weapon2 = ternary_77506;
		// vr_agt_grunt = VR_AGT_Spawn(w1, cvar_hget(cvarh_scratch4) ? cvar_hget(cvarh_scratch4) : 110);
		t0 = qbi::cvar_hget (G->cvarh_scratch4) != 0.0f;
		if (QI (t0))
		{
			t0 = qbi::cvar_hget (G->cvarh_scratch4);
			ternary_77507 = t0;
		}
		else
		{
			ternary_77507 = 110.0f;
		}
		G->vr_agt_grunt = qc::VR_AGT_Spawn (w1, ternary_77507);
		// vr_agt_weapon2 = 0;
		G->vr_agt_weapon2 = 0.0f;
		// vr_agt_sheet_at = time;
		G->vr_agt_sheet_at = G->time;
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
	}
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// float tag = vr_agt_sheet_set * 20 + vr_agt_sheet_pose * (cvar_hget(cvarh_scratch1) < 0 ? 3 : 2) + vr_agt_sheet_view; // (the take sheet: 3 views)
	t0 = G->vr_agt_sheet_set * 20.0f;
	t1 = QI (qbi::cvar_hget (G->cvarh_scratch1) < 0.0f);
	if (t1)
	{
		ternary_77510 = 3.0f;
	}
	else
	{
		ternary_77510 = 2.0f;
	}
	tag = (t0 + (G->vr_agt_sheet_pose * ternary_77510)) + G->vr_agt_sheet_view;
	// float strike = cvar_hget(cvarh_scratch1) > 0; // (the strike sheet: side on, each eighth without (view 0) and with its body)
	strike = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
	// float takes = cvar_hget(cvarh_scratch1) < 0;
	takes = qbi::cvar_hget (G->cvarh_scratch1) < 0.0f;
	// vr_agt_sheet_take = vr_agt_sheet_pose == 0 ? 0.45 : vr_agt_sheet_pose == 1 ? 0.8 : vr_agt_sheet_pose == 2 ? 1 : 1.5;
	if (G->vr_agt_sheet_pose == 0.0f)
	{
		ternary_77513 = 0.449999988f;
	}
	else
	{
		if (G->vr_agt_sheet_pose == 1.0f)
		{
			ternary_77514 = 0.800000012f;
		}
		else
		{
			if (G->vr_agt_sheet_pose == 2.0f)
			{
				ternary_77515 = 1.0f;
			}
			else
			{
				ternary_77515 = 1.5f;
			}
			ternary_77514 = ternary_77515;
		}
		ternary_77513 = ternary_77514;
	}
	G->vr_agt_sheet_take = ternary_77513;
	// g.angles_y = vectoyaw(pl.origin - g.origin) + ((vr_agt_sheet_view || strike) ? (vr_agt_sheet_view == 2 ? 45 : 90) : 0) + 0.01;
	t0 = bi::vectoyaw (E (pl)->origin - E (g_)->origin);
	if (G->vr_agt_sheet_view || strike)
	{
		if (G->vr_agt_sheet_view == 2.0f)
		{
			ternary_77516 = 45.0f;
		}
		else
		{
			ternary_77516 = 90.0f;
		}
		ternary_77517 = ternary_77516;
	}
	else
	{
		ternary_77517 = 0.0f;
	}
	QSETF (g_, fld::angles_y, 701407, (t0 + ternary_77517) + 0.00999999978f);
	// if(strike)
	if (strike != 0.0f)
	{
		// cvar_set("vr_agrunt_strike_torso", vr_agt_sheet_view ? ftos(vr_agt_sheet_torso) : "0");
		if (G->vr_agt_sheet_view != 0.0f)
		{
			t0 = bi::ftos (G->vr_agt_sheet_torso).bits ();
			ternary_77518 = QI (t0);
		}
		else
		{
			ternary_77518 = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_strike_torso, Str (ternary_77518));
		// cvar_set("vr_agrunt_strike_shoulder", vr_agt_sheet_view ? ftos(vr_agt_sheet_shoulder) : "0");
		if (G->vr_agt_sheet_view != 0.0f)
		{
			t0 = bi::ftos (G->vr_agt_sheet_shoulder).bits ();
			ternary_77519 = QI (t0);
		}
		else
		{
			ternary_77519 = qstr::n0.id ();
		}
		bi::cvar_set (qstr::vr_agrunt_strike_shoulder, Str (ternary_77519));
	}
	// VR_AGT_SheetPose(g, takes ? 7 : vr_agt_sheet_pose);
	if (takes != 0.0f)
	{
		ternary_77520 = 7.0f;
	}
	else
	{
		ternary_77520 = G->vr_agt_sheet_pose;
	}
	qc::VR_AGT_SheetPose (Ent (g_), ternary_77520);
	// float s = time - vr_agt_sheet_at;
	s = G->time - G->vr_agt_sheet_at;
	// cvar_set("vr_agrunt_ik_tag", s >= hold * 0.6 ? ftos(tag) : "-1");
	if (s >= (hold * 0.600000024f))
	{
		t0 = bi::ftos (tag).bits ();
		ternary_77522 = QI (t0);
	}
	else
	{
		ternary_77522 = qstr::n1_2.id ();
	}
	bi::cvar_set (qstr::vr_agrunt_ik_tag, Str (ternary_77522));
	// if(vr_agt_step == 2 && s >= hold)
	if ((G->vr_agt_step == 2.0f) && (s >= hold))
	{
		// VR_AGT_Print(sprintf("sheet: %s %s, set %g %s: %s, %s (tag %g)", VR_AM_UiKindName(g.vr_ag_kind), g.vr_ag_prop ?
		t1 = QI (qc::VR_AM_UiKindName (E (g_)->vr_ag_kind).bits ());
		if (E (g_)->vr_ag_prop)
		{
			// g.vr_ag_prop.netname : "fists", vr_agt_sheet_set, g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "-",
			ternary_77523 = E (E (g_)->vr_ag_prop)->netname.id ();
		}
		else
		{
			ternary_77523 = qstr::fists.id ();
		}
		if (E (g_)->vr_ag_prop2)
		{
			ternary_77524 = E (E (g_)->vr_ag_prop2)->netname.id ();
		}
		else
		{
			ternary_77524 = qstr::dash.id ();
			// strike ? sprintf("strike eighth %g", vr_agt_sheet_pose) : takes ? sprintf("take phase %g", vr_agt_sheet_take) :
		}
		if (strike != 0.0f)
		{
			t0 = bi::sprintf (qstr::strike_eighth_g, G->vr_agt_sheet_pose).bits ();
			ternary_77525 = QI (t0);
		}
		else
		{
			if (takes != 0.0f)
			{
				t0 = bi::sprintf (qstr::take_phase_g, G->vr_agt_sheet_take).bits ();
				ternary_77526 = QI (t0);
				// VR_AGT_SheetPoseName(vr_agt_sheet_pose), strike ? (vr_agt_sheet_view ? "body" : "arms only") :
			}
			else
			{
				ternary_77526 = qc::VR_AGT_SheetPoseName (G->vr_agt_sheet_pose).id ();
			}
			ternary_77525 = ternary_77526;
		}
		if (strike != 0.0f)
		{
			if (G->vr_agt_sheet_view != 0.0f)
			{
				ternary_77527 = qstr::body.id ();
			}
			else
			{
				ternary_77527 = qstr::arms_only.id ();
			}
			ternary_77528 = ternary_77527;
			// (vr_agt_sheet_view == 2 ? "three-quarter" : vr_agt_sheet_view ? "side" : "front"), tag));
		}
		else
		{
			if (G->vr_agt_sheet_view == 2.0f)
			{
				ternary_77529 = qstr::three_quarter.id ();
			}
			else
			{
				if (G->vr_agt_sheet_view != 0.0f)
				{
					ternary_77530 = qstr::side.id ();
				}
				else
				{
					ternary_77530 = qstr::front.id ();
				}
				ternary_77529 = ternary_77530;
			}
			ternary_77528 = ternary_77529;
		}
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::sheet_s_s_set_g_s, t1, ternary_77523, G->vr_agt_sheet_set, ternary_77524, ternary_77525, ternary_77528, tag)
		        .bits ())));
		// vr_agt_step = 3;
		G->vr_agt_step = 3.0f;
		// vr_agt_sheet_at = time;
		G->vr_agt_sheet_at = G->time;
		// return;
		return;
	}
	// if(vr_agt_step == 3 && s >= 0.2)
	t1 = QI (s >= 0.200000003f);
	if ((G->vr_agt_step == 3.0f) && QF (t1))
	{
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// vr_agt_sheet_at = time;
		G->vr_agt_sheet_at = G->time;
		// vr_agt_sheet_view = vr_agt_sheet_view + 1;
		G->vr_agt_sheet_view = G->vr_agt_sheet_view + 1.0f;
		// if(vr_agt_sheet_view > (takes ? 2 : 1))
		if (takes != 0.0f)
		{
			ternary_77531 = 2.0f;
		}
		else
		{
			ternary_77531 = 1.0f;
		}
		if (G->vr_agt_sheet_view > ternary_77531)
		{
			// vr_agt_sheet_view = 0;
			G->vr_agt_sheet_view = 0.0f;
			// vr_agt_sheet_pose = vr_agt_sheet_pose + 1;
			G->vr_agt_sheet_pose = G->vr_agt_sheet_pose + 1.0f;
			// if(vr_agt_sheet_pose > (strike ? 7 : takes ? 3 : 9))
			if (strike != 0.0f)
			{
				ternary_77532 = 7.0f;
			}
			else
			{
				if (takes != 0.0f)
				{
					ternary_77533 = 3.0f;
				}
				else
				{
					ternary_77533 = 9.0f;
				}
				ternary_77532 = ternary_77533;
			}
			if (G->vr_agt_sheet_pose > ternary_77532)
			{
				// vr_agt_sheet_pose = 0;
				G->vr_agt_sheet_pose = 0.0f;
				// vr_agt_sheet_set = vr_agt_sheet_set + 1;
				G->vr_agt_sheet_set = G->vr_agt_sheet_set + 1.0f;
				// vr_agt_step = vr_agt_sheet_set > last ? 4 : 1;
				if (G->vr_agt_sheet_set > last)
				{
					ternary_77534 = 4.0f;
				}
				else
				{
					ternary_77534 = 1.0f;
				}
				G->vr_agt_step = ternary_77534;
			}
			// if(vr_agt_step == 4)
		}
	}
	t0 = G->vr_agt_step == 4.0f;
	if (QI (t0))
	{
		// cvar_set("vr_agrunt_ik_tag", "-1");
		bi::cvar_set (qstr::vr_agrunt_ik_tag, qstr::n1_2);
		// localcmd("vr_agrunt_ik_err\n");
		bi::localcmd (qstr::vr_agrunt_ik_err_nl);
		// if(vr_agt_grunt && vr_agt_grunt.classname != "" && vr_agt_grunt.health > 0) { VR_AGT_Remove(vr_agt_grunt); }
		if (G->vr_agt_grunt)
		{
			t0 = QCPP_SNE (E (G->vr_agt_grunt)->classname, qstr::empty);
		}
		t0 = G->vr_agt_grunt.bits () && t0;
		if (QI (t0))
		{
			t1 = QI (E (G->vr_agt_grunt)->health > 0.0f);
		}
		if (t0 && QF (t1))
		{
			qc::VR_AGT_Remove (G->vr_agt_grunt);
		}
		// pl.flags = pl.flags - (pl.flags & FL_NOTARGET);
		t0 = E (pl)->flags - (float)((int)E (pl)->flags & (int)G->VR_HANDGUARD_MAIN_);
		Ent (pl).set (&qfields::flags, t0);
		// if(strike)
		if (strike != 0.0f)
		{
			// cvar_set("vr_agrunt_strike_torso", ftos(vr_agt_sheet_torso));
			bi::cvar_set (qstr::vr_agrunt_strike_torso, Str (QI (bi::ftos (G->vr_agt_sheet_torso).bits ())));
			// cvar_set("vr_agrunt_strike_shoulder", ftos(vr_agt_sheet_shoulder));
			bi::cvar_set (qstr::vr_agrunt_strike_shoulder, Str (QI (bi::ftos (G->vr_agt_sheet_shoulder).bits ())));
		}
		// VR_AGT_Print("sheet: done");
		qc::VR_AGT_Print (qstr::sheet_done);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedgrunt_test.qc:1484
void VR_AGTest_DualRow ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QCCpp_EnterFn (vm, 20815);
	constexpr int l_p = 77499;
	constexpr int l_keepKind = 77500;
	constexpr int l_return = 1;
	constexpr int l_w1 = 77501;
	constexpr int l_w2 = 77506;
	constexpr int l_k = 77511;
	constexpr int l_locked_9780 = 77520;
	constexpr int l_ternary = 77512;
	constexpr int l_side = 77513;
	constexpr int l_side_z = 77515;
	constexpr int l_keep = 77516;
	constexpr int l_r = 77519;
	// entity p = vr_agt_player;
	I (l_p) = I (g::vr_agt_player);
	// float keepKind = cvar_hget(cvarh_vr_agrunt_test_kind);
	I (g::parm0) = I (g::cvarh_vr_agrunt_test_kind);
	QCPP_BUILTIN (701607, 1, 241); // cvar_hget
	I (l_keepKind) = I (l_return);
	// w1[0] = WID_SHOTGUN;        w2[0] = WID_SHOTGUN;
	F (l_w1) = 4.0f;
	F (l_w2) = 4.0f;
	// w1[1] = WID_NAILGUN;        w2[1] = WID_NAILGUN;
	F (l_w1 + 1) = 6.0f;
	F (l_w2 + 1) = 6.0f;
	// w1[2] = WID_SUPER_SHOTGUN;  w2[2] = WID_GRENADE_LAUNCHER;
	F (l_w1 + 2) = 5.0f;
	F (l_w2 + 2) = 8.0f;
	// w1[3] = WID_SUPER_NAILGUN;  w2[3] = WID_SUPER_NAILGUN;
	F (l_w1 + 3) = 7.0f;
	F (l_w2 + 3) = 7.0f;
	// w1[4] = WID_SHOTGUN;        w2[4] = WID_LIGHTNING;
	F (l_w1 + 4) = 4.0f;
	F (l_w2 + 4) = 11.0f;
	// for(k = 0; k < 5; k++)
	F (l_k) = 0.0f;
	for (;;)
	{
		F (l_locked_9780) = F (l_k) < 5.0f;
		if (!I (l_locked_9780))
			break;
		// cvar_set("vr_agrunt_test_kind", k >= 3 ? "1" : "0");
		F (l_locked_9780) = F (l_k) >= 3.0f;
		if (I (l_locked_9780))
		{
			I (l_ternary) = qstr::n1_3.id ();
		}
		else
		{
			I (l_ternary) = I (53525); // "0"
		}
		I (g::parm0) = qstr::vr_agrunt_test_kind.id ();
		I (g::parm1) = I (l_ternary);
		QCPP_BUILTIN (701629, 2, 49); // cvar_set
		// makevectors(p.angles);
		QCPP_LOADV (g::parm0, I (l_p), fld::angles);
		QCPP_BUILTIN (701631, 1, 2); // makevectors
		// vector side = v_right;
		QCPP_VSTORE (l_side, g::v_right);
		// side_z = 0;
		F (l_side_z) = 0.0f;
		// vector keep = p.origin;
		QCPP_LOADV (l_keep, I (l_p), fld::origin);
		// setorigin(p, keep + side * ((k - 2) * 40));
		F (l_locked_9780) = F (l_k) - 2.0f;
		F (l_locked_9780) = F (l_locked_9780) * 40.0f;
		QCPP_MULVF (87670, l_side, l_locked_9780);
		QCPP_VADD (87670, l_keep, 87670);
		I (g::parm0) = I (l_p);
		QCPP_VSTORE (g::parm1, 87670);
		QCPP_BUILTIN (701641, 2, 3); // setorigin
		// entity r = VR_AGT_SpawnPair(w1[k], w2[k], 300);
		I (g::parm0) = I (l_k);
		QCPP_CALL (701643, 1, qct::ArrayGet_w1);
		I (g::parm0) = I (l_k);
		I (l_locked_9780) = I (g::return_);
		QCPP_CALL (701646, 1, qct::ArrayGet_w2);
		I (g::parm0) = I (l_locked_9780);
		I (g::parm1) = I (l_return);
		F (g::parm2) = 300.0f;
		QCPP_CALL (701650, 3, qct::VR_AGT_SpawnPair);
		I (l_r) = I (l_return);
		// r.angles_y = vectoyaw(keep - r.origin);
		QCPP_LOADV (87670, I (l_r), fld::origin);
		QCPP_VSUB (g::parm0, l_keep, 87670);
		QCPP_BUILTIN (701654, 1, 12); // vectoyaw
		I (l_locked_9780) = QCPP_ADDRESS (I (l_r), fld::angles_y, 701655);
		QCPP_STOREP (I (l_locked_9780), I (l_return));
		// setorigin(p, keep);
		I (g::parm0) = I (l_p);
		QCPP_VSTORE (g::parm1, l_keep);
		QCPP_BUILTIN (701659, 2, 3); // setorigin
		// }
		F (l_k) = F (l_k) + 1.0f;
	}
	// cvar_set("vr_agrunt_test_kind", ftos(keepKind));
	I (g::parm0) = I (l_keepKind);
	QCPP_BUILTIN (701663, 1, 23); // ftos
	I (g::parm0) = qstr::vr_agrunt_test_kind.id ();
	I (g::parm1) = I (l_return);
	QCPP_BUILTIN (701666, 2, 49); // cvar_set
	// cvar_set("vr_agrunt_test", "0");
	I (g::parm0) = qstr::vr_agrunt_test.id ();
	I (g::parm1) = qstr::n0_2.id ();
	QCPP_BUILTIN (701669, 2, 49); // cvar_set
	// };
	QCPP_RETURN (0, 701670);
	return;
}

// vr_armedgrunt_test.qc:1578
void VR_AGTest_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGTest_Frame);
	float t, base, k, i, ternary, ternary_77511, t0, t2;
	int r, h;
	glm::vec3 side, keep;
	// float t = cvar_hget(cvarh_vr_agrunt_test);
	t = qbi::cvar_hget (G->cvarh_vr_agrunt_test);
	// if(!t)
	if (!QI (t))
	{
		// if(vr_agt_running)
		if (G->vr_agt_running != 0.0f)
		{
			// VR_Test_Unnest(); // (a test inside it given up: agtest's tally again)
			qc::VR_Test_Unnest ();
			// VR_Test_VerdictPart(sprintf("test %g over:", vr_agt_running));
			qc::VR_Test_VerdictPart (Str (QI (bi::sprintf (qstr::test_g_over, G->vr_agt_running).bits ())));
			// vr_agt_running = 0;
			G->vr_agt_running = 0.0f;
			qc::VR_AG_DeathGunTestsEnd ();
			qc::VR_AG_AltAmmoTestsEnd ();
			qc::VR_AG_BlastCarveTestsEnd ();
			// if(vr_agt_was_undrawn)
			if (G->vr_agt_was_undrawn != 0.0f)
			{
				// vr_agt_was_undrawn = FALSE;
				G->vr_agt_was_undrawn = G->cVR_OffHand;
				// cvar_set("vr_mock_fast", "2");
				bi::cvar_set (qstr::vr_mock_fast, qstr::n2);
			}
			// vr_agt_player = world;
		}
		G->vr_agt_player = G->world;
		// vr_agt_row_made = 0;
		G->vr_agt_row_made = 0.0f;
		// return;
		return;
	}
	// vr_agt_running = t;
	G->vr_agt_running = t;
	qc::VR_AG_DeathGunTestsBegin (t); // (the tests before deathgun count weapons falling as one dies: it off but for 271)
	qc::VR_AG_AltAmmoTestsBegin (t); // (... and their guns spawn plain: the alternative ammo's chance 0 but for 277)
	qc::VR_AG_BlastCarveTestsBegin (t); // (1, 12, 47, 248: their launchers' blasts leave the floor whole)
	// if(!vr_agt_player)
	if (!G->vr_agt_player)
	{
		// vr_agt_player = VR_Player();
		G->vr_agt_player = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
		// vr_agt_step = 0;
		G->vr_agt_step = 0.0f;
		// vr_agt_index = 0;
		G->vr_agt_index = 0.0f;
		// vr_agt_start_set = FALSE;
		G->vr_agt_start_set = G->cVR_OffHand;
		// VR_Test_BeginFlags("agtest", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::agtest, G->TRUE_);
		// VR_AGRT_Begin();
		qc::VR_AGRT_Begin ();
		// VR_AGAM_Begin();
		qc::VR_AGAM_Begin ();
		// if(!vr_agt_player)
		if (!G->vr_agt_player)
		{
			// return;
			return;
		}
		// vr_agt_player.health = max(vr_agt_player.health, 500); // (kept alive)
	}
	F (OFS_RETURN) = qbi::max_ (E (G->vr_agt_player)->health, 500.0f);
	G->vr_agt_player.set (&qfields::health, F (OFS_RETURN));
	// if(t == 1 || t == 12 || (t >= 100 && t <= 199))
	t2 = t == 12.0f;
	t0 = (t == 1.0f) || t2;
	if (!QI (t0))
	{
		t2 = (t >= 100.0f) && (t <= 199.0f);
	}
	if (t0 || t2)
	{
		// if(t >= 100 && vr_agt_step == 0 && vr_agt_index == 0)
		t0 = (t >= 100.0f) && (G->vr_agt_step == 0.0f);
		if (t0 && (G->vr_agt_index == 0.0f))
		{
			// vr_agt_index = t - 100; // (`100+i`: weapon i alone)
			G->vr_agt_index = t - 100.0f;
		}
		// if(t == 12 && vr_agt_step == 0 && vr_agt_index == 0)
		t0 = (t == 12.0f) && (G->vr_agt_step == 0.0f);
		if (t0 && (G->vr_agt_index == 0.0f))
		{
			// vr_agt_index = VR_AGT_COUNT; // (Arcane Dimensions' weapons)
			G->vr_agt_index = G->QVR_PARTICLE_PRESET_CONTACTSPARKS_;
		}
		// VR_AGTest_Weapons();
		qc::VR_AGTest_Weapons ();
		// };
		return;
	}
	// else if(t == 11) { VR_AGTest_Blast(); }
	if (t == 11.0f)
	{
		qc::VR_AGTest_Blast ();
		// };
		return;
	}
	// else if(t == 13) { VR_AGTest_IdleRearm(); }
	if (t == 13.0f)
	{
		qc::VR_AGTest_IdleRearm ();
		// };
		return;
	}
	// else if(t == 2) { VR_AGTest_Sequence(); }
	if (t == 2.0f)
	{
		qc::VR_AGTest_Sequence ();
		// };
		return;
	}
	// else if(t == 3) { VR_AGTest_Yank(); }
	if (t == 3.0f)
	{
		qc::VR_AGTest_Yank ();
		// };
		return;
	}
	// else if(t == 40) { VR_AGTest_Dual(); }
	if (t == 40.0f)
	{
		qc::VR_AGTest_Dual ();
		// };
		return;
	}
	// else if(t == 41 || t == 43) { VR_AGTest_Sweep(); }
	if ((t == 41.0f) || (t == 43.0f))
	{
		qc::VR_AGTest_Sweep ();
		// };
		return;
	}
	// else if(t == 42) { VR_AGTest_DualGuns(); }
	if (t == 42.0f)
	{
		qc::VR_AGTest_DualGuns ();
		// };
		return;
	}
	// else if(t == 44) { VR_AGTest_DualRow(); }
	if (t == 44.0f)
	{
		qc::VR_AGTest_DualRow ();
		// };
		return;
	}
	// else if(t == 45) { VR_AGTest_Sheet(); } // (the arms' contact sheet: vr_agarms)
	if (t == 45.0f)
	{
		qc::VR_AGTest_Sheet ();
		// };
		return;
	}
	// else if(t == 46) { VR_AGTest_Glitch(); } // (the glitch finder: vr_armedgrunt_glitch_test.qc)
	if (t == 46.0f)
	{
		qc::VR_AGTest_Glitch ();
		// };
		return;
	}
	// else if(t == 47) { VR_AGAM_Frame(); } // (ammo, loot, damage, sounds: vr_armedgrunt_ammo_test.qc)
	if (t == 47.0f)
	{
		qc::VR_AGAM_Frame ();
		// };
		return;
	}
	// else if(t == 48) { VR_AGRG_Frame(); } // (their fighting distance: vr_armedgrunt_range_test.qc)
	if (t == 48.0f)
	{
		qc::VR_AGRG_Frame ();
		// };
		return;
	}
	// else if(t == 49) { VR_AGAIM_Frame(); } // (their aim's miss to the side by distance: vr_armedgrunt_range_test.qc)
	if (t == 49.0f)
	{
		qc::VR_AGAIM_Frame ();
		// };
		return;
	}
	// else if(t == 4) { VR_AGTest_State(); }
	if (t == 4.0f)
	{
		qc::VR_AGTest_State ();
		// };
		return;
	}
	// else if(t >= 20 && t <= 39) { VR_AGPT_Frame(t); } // (the gameplay tests: vr_armedgrunt_play_test.qc)
	if ((t >= 20.0f) && (t <= 39.0f))
	{
		qc::VR_AGPT_Frame (t);
		// };
		return;
	}
	// else if(t >= 50 && t <= 59) { VR_AGS_TestFrame(t); } // (shooting the weapon out: vr_armedgrunt_shot_test.qc)
	if ((t >= 50.0f) && (t <= 59.0f))
	{
		qc::VR_AGS_TestFrame (t);
		// };
		return;
	}
	// else if(t == 60) { VR_AGPar_Test(); } // (they parry your blows: vr_armedgrunt_parry_test.qc)
	if (t == 60.0f)
	{
		qc::VR_AGPar_Test ();
		// };
		return;
	}
	// else if(t >= 61 && t <= 64) { VR_AGBT_Frame(t); } // (pickups drawn, drops up close, friendly fire: vr_armedgrunt_bugs_test.qc)
	if ((t >= 61.0f) && (t <= 64.0f))
	{
		qc::VR_AGBT_Frame (t);
		// };
		return;
	}
	// else if(t == 65 || t == 66) { VR_AGCT_Frame(t); } // (grab anywhere, never a blow; a lying one reached for: vr_armedgrunt_close_test.qc)
	if ((t == 65.0f) || (t == 66.0f))
	{
		qc::VR_AGCT_Frame (t);
		// };
		return;
	}
	// else if(t >= 67 && t <= 69) { VR_AGGT_Frame(t); } // (the grab table, a dual wielder's off hand, holding on: vr_armedgrunt_grab_test.qc)
	if ((t >= 67.0f) && (t <= 69.0f))
	{
		qc::VR_AGGT_Frame (t);
		// };
		return;
	}
	// else if(t == 74 || t == 75) { VR_AGDT_Frame(t); } // (a knocked-down one's weapon grabbed; shots on the weapon: vr_armedgrunt_downtug_test.qc)
	if ((t == 74.0f) || (t == 75.0f))
	{
		qc::VR_AGDT_Frame (t);
		// };
		return;
	}
	// else if(t == 76) { VR_AGX_Frame(); } // (aimed at what it can hit, you behind cover: vr_armedgrunt_expose_test.qc)
	if (t == 76.0f)
	{
		qc::VR_AGX_Frame ();
		// };
		return;
	}
	// else if(t == 86) { VR_AGAIT_Frame(); } // (the AI behaviour knobs: vr_armedgrunt_ai_test.qc)
	if (t == 86.0f)
	{
		qc::VR_AGAIT_Frame ();
		// };
		return;
	}
	// else if(t == 87) { VR_AGLT_Frame(); } // (the strafe lean: vr_armedgrunt_ai_test.qc)
	if (t == 87.0f)
	{
		qc::VR_AGLT_Frame ();
		// };
		return;
	}
	// else if(t == 88) { VR_AGRW_Frame(); } // (the held weapon on an active ragdoll's hand: vr_armedgrunt_ragweapon_test.qc)
	if (t == 88.0f)
	{
		qc::VR_AGRW_Frame ();
		// };
		return;
	}
	// else if(t == 237) { vr_agrf_mode = 0; VR_AGRF_Frame(); } // (firing as a ragdoll, vr_agrunt_ragfire: vr_armedgrunt_ragfire_test.qc)
	if (t == 237.0f)
	{
		G->vr_agrf_mode = 0.0f;
		qc::VR_AGRF_Frame ();
		// };
		return;
	}
	// else if(t == 239) { vr_agrf_mode = 1; VR_AGRF_Frame(); } // (... its ragdoll goals' checks, overlapping goals: the same file)
	if (t == 239.0f)
	{
		G->vr_agrf_mode = 1.0f;
		qc::VR_AGRF_Frame ();
		// };
		return;
	}
	// else if(t == 95) { VR_AKNT_Frame(); } // (knights as armed humanoids: vr_armedknight_test.qc)
	if (t == 95.0f)
	{
		qc::VR_AKNT_Frame ();
		// };
		return;
	}
	// else if(t >= 70 && t <= 73) { VR_AGRT_Frame(t); } // (armed humanoid replacements: vr_armedrepl_test.qc)
	if ((t >= 70.0f) && (t <= 73.0f))
	{
		qc::VR_AGRT_Frame (t);
		// };
		return;
	}
	// else if(t == 80) { VR_RST_Frame(); } // (the Rig Studio's sequences played by QC: vr_rigseq_test.qc)
	if (t == 80.0f)
	{
		qc::VR_RST_Frame ();
		// };
		return;
	}
	// else if(t == 81) { VR_RST_TauntFrame(); } // (the armed grunt's taunt: vr_rigseq_test.qc)
	if (t == 81.0f)
	{
		qc::VR_RST_TauntFrame ();
		// };
		return;
	}
	// else if(t == 82) { VR_RST_KeysFrame(); } // (the Rig Studio's keys on the authored rig, drawn: vr_rigseq_test.qc)
	if (t == 82.0f)
	{
		qc::VR_RST_KeysFrame ();
		// };
		return;
	}
	// else if(t == 83) { VR_AGPC_Frame(); } // (the gun pose categories: vr_armedgrunt_posecat_test.qc)
	if (t == 83.0f)
	{
		qc::VR_AGPC_Frame ();
		// };
		return;
	}
	// else if(t == 84) { VR_AGSH_Frame(); } // (their posed shove: vr_armedgrunt_shove_test.qc)
	if (t == 84.0f)
	{
		qc::VR_AGSH_Frame ();
		// };
		return;
	}
	// else if(t == 85) { VR_AGMZ_Frame(); } // (dual guns: each shot from its own muzzle: vr_armedgrunt_muzzle_test.qc)
	if (t == 85.0f)
	{
		qc::VR_AGMZ_Frame ();
		// };
		return;
	}
	// else if(t == 17) { VR_DHV_Frame(); } // (his two views of Show Disarm Volumes: vr_disarmhull_view_test.qc)
	if (t == 17.0f)
	{
		qc::VR_DHV_Frame ();
		// };
		return;
	}
	// else if(t == 89) { VR_AGSC_Frame(); } // (a gun's holder shoves up close: vr_armedgrunt_shoveclose_test.qc)
	if (t == 89.0f)
	{
		qc::VR_AGSC_Frame ();
		// };
		return;
	}
	// else if(t == 18) { VR_AGMR_Frame(); } // (a long blade's standoff, its blows landing: vr_armedgrunt_reach_test.qc)
	if (t == 18.0f)
	{
		qc::VR_AGMR_Frame ();
		// };
		return;
	}
	// else if(t == 90) { VR_AGGD_Frame(); } // (the fists' guard in game as the studio shows it: vr_armedgrunt_guard_test.qc)
	if (t == 90.0f)
	{
		qc::VR_AGGD_Frame ();
		// };
		return;
	}
	// else if(t == 93) { VR_AGS_ProjTestFrame(); } // (projectiles' own rolls: vr_armedgrunt_shot_test.qc)
	if (t == 93.0f)
	{
		qc::VR_AGS_ProjTestFrame ();
		// };
		return;
	}
	// else if(t == 77) { VR_AGBL_Frame(); } // (your blow on its blade away from its hand: vr_armedgrunt_blade_test.qc)
	if (t == 77.0f)
	{
		qc::VR_AGBL_Frame ();
		// };
		return;
	}
	// else if(t == 78) { VR_DRPT_Frame(); } // (the directional parry of its swing: vr_dirparry_test.qc)
	if (t == 78.0f)
	{
		qc::VR_DRPT_Frame ();
		// };
		return;
	}
	// else if(t == 212) { VR_MRT_Frame(); } // (the shared melee rules: a side-step, Show Melee Arcs: vr_meleerules_test.qc)
	if (t == 212.0f)
	{
		qc::VR_MRT_Frame ();
		// };
		return;
	}
	// else if(t == 213) { VR_MRT_ParryFrame(); } // (a lost soul's bite parried: vr_meleerules_test.qc)
	if (t == 213.0f)
	{
		qc::VR_MRT_ParryFrame ();
		// };
		return;
	}
	// else if(t == 216) { VR_MRT_SwingFrame(); } // (Show Melee Arcs draws an armed humanoid's swing: vr_meleerules_test.qc)
	if (t == 216.0f)
	{
		qc::VR_MRT_SwingFrame ();
		// };
		return;
	}
	// else if(t == 215) { VR_AGCD_Frame(); } // (a grunt disarmed by shots still dies, coop too: vr_armedgrunt_coopdisarm_test.qc)
	if (t == 215.0f)
	{
		qc::VR_AGCD_Frame ();
		// };
		return;
	}
	// else if(t == 214) { VR_AGXT_Frame(); } // (a held weapon's drawn extent after a tune: vr_armedgrunt_extent_test.qc)
	if (t == 214.0f)
	{
		qc::VR_AGXT_Frame ();
		// };
		return;
	}
	// else if(t == 232) { VR_AGDZ_Frame(); } // (blinded by the flashlight: vr_armedgrunt_dazzle_test.qc)
	if (t == 232.0f)
	{
		qc::VR_AGDZ_Frame ();
		// };
		return;
	}
	// else if(t == 233) { VR_ATT_Frame(); } // (enemy attributes: the elite: vr_attrs_test.qc)
	if (t == 233.0f)
	{
		qc::VR_ATT_Frame ();
		// };
		return;
	}
	// else if(t == 234) { VR_ATL_Frame(); } // (the elite lineup's screenshot: vr_attrs_test.qc)
	if (t == 234.0f)
	{
		qc::VR_ATL_Frame ();
		// };
		return;
	}
	// else if(t == 238) { VR_E3_Frame(); } // (elites recover, get up and resist the ragdoll: vr_elite3_test.qc)
	if (t == 238.0f)
	{
		qc::VR_E3_Frame ();
		// };
		return;
	}
	// else if(t == 94) { VR_AGST_Frame(); } // (a deliberate strike or throw on its weapon or hand: vr_armedgrunt_strike_test.qc)
	if (t == 94.0f)
	{
		qc::VR_AGST_Frame ();
		// };
		return;
	}
	// else if(t == 96 || t == 98) { VR_AGPP_Frame(t); } // (its guard: the preventive and wind-up parries: vr_armedgrunt_preparry_test.qc)
	if ((t == 96.0f) || (t == 98.0f))
	{
		qc::VR_AGPP_Frame (t);
		// };
		return;
	}
	// else if(t == 205) { VR_AGL_Frame(); } // (a held gun stays with its body as it walks: vr_armedgrunt_gunlag_test.qc)
	if (t == 205.0f)
	{
		qc::VR_AGL_Frame ();
		// };
		return;
	}
	// else if(t == 99) { VR_DPT_Frame(); } // (the drawn pose: worn packs and disarm volumes on the body as drawn: vr_drawnpose_test.qc)
	if (t == 99.0f)
	{
		qc::VR_DPT_Frame ();
		// };
		return;
	}
	// else if(t == 79) { VR_SPT_Frame(); } // (shots and grip spheres from the drawn pose: vr_stalepose_test.qc)
	if (t == 79.0f)
	{
		qvr::meleetell::quicken (0.4f); // (meleeonly: a stale drawn grip needs a quick swing)
		qc::VR_SPT_Frame ();
		// };
		return;
	}
	// else if(t == 16) { VR_DHT_Frame(); } // (the disarm volumes as hulls of the drawn triangles: vr_disarmhull_test.qc)
	if (t == 16.0f)
	{
		qc::VR_DHT_Frame ();
		// };
		return;
	}
	// else if(t == 97) { VR_DVT_Frame(); } // (Show Disarm Volumes in each state, its eye images: vr_disarmviz_test.qc)
	if (t == 97.0f)
	{
		qc::VR_DVT_Frame ();
		// };
		return;
	}
	// else if(t == 91) { VR_AGRB_Frame(); } // (an active ragdoll's weapon grabbed at the gun or its hand: vr_armedgrunt_raggrab_test.qc)
	if (t == 91.0f)
	{
		qc::VR_AGRB_Frame ();
		// };
		return;
	}
	// else if(t == 92) { VR_AG2_Frame(); } // (two hands in the tug, a staggering or downed one's eased tug: vr_armedgrunt_twohand_test.qc)
	if (t == 92.0f)
	{
		qc::VR_AG2_Frame ();
		// };
		return;
	}
	// else if(t == 19) { VR_AGTP_Frame(); } // (the other fist's real punch in a tug: vr_armedgrunt_tugpunch_test.qc)
	if (t == 19.0f)
	{
		qc::VR_AGTP_Frame ();
		// };
		return;
	}
	// else if(t == 202) { VR_AGIT_Frame(); } // (the impact rule: vr_armedgrunt_impact_test.qc)
	if (t == 202.0f)
	{
		qc::VR_AGIT_Frame ();
		// };
		return;
	}
	// else if(t == 226 || t == 227) { VR_AGLOD_Frame(t); } // (the armed grunts' cost by state: vr_armedgrunt_lod_test.qc)
	if ((t == 226.0f) || (t == 227.0f))
	{
		qc::VR_AGLOD_Frame (t);
		// };
		return;
	}
	// else if(t == 228) { VR_AGLOD_WakeFrame(); } // (a far, unseen one wakes and fights as before: vr_armedgrunt_lod_test.qc)
	if (t == 228.0f)
	{
		qc::VR_AGLOD_WakeFrame ();
		// };
		return;
	}
	// else if(t == 235) { VR_AGLOD_CensusFrame(); } // (a fight's census, the think LOD on against off: vr_armedgrunt_lod_test.qc)
	if (t == 235.0f)
	{
		qc::VR_AGLOD_CensusFrame ();
		// };
		return;
	}
	// else if(t == 231) { VR_AGAP_Frame(); } // (AD's knights' own pose kind: hands on the weapon in every key: vr_armedgrunt_adpose_test.qc)
	if (t == 231.0f)
	{
		qc::VR_AGAP_Frame ();
		// };
		return;
	}
	// else if(t == 230) { VR_AGSP_Frame(); } // (an armed grunt with the spear: vr_armedgrunt_spear_test.qc)
	if (t == 230.0f)
	{
		qc::VR_AGSP_Frame ();
		// };
		return;
	}
	// else if(t == 240) { VR_AGBY_Frame(); } // (bayonet grunts: vr_armedgrunt_bayonet_test.qc)
	if (t == 240.0f)
	{
		qc::VR_AGBY_Frame ();
		// };
		return;
	}
	// else if(t == 241) { VR_AGBY_SpawnOne(); } // (... one to fight)
	if (t == 241.0f)
	{
		qc::VR_AGBY_SpawnOne ();
		// };
		return;
	}
	// else if(t == 242) { VR_AGBY_StripFrame(); } // (... the thrust's frame strip)
	if (t == 242.0f)
	{
		qc::VR_AGBY_StripFrame ();
		// };
		return;
	}
	// else if(t == 243 || t == 244) { VR_AGBY_LoopFrame(t == 244); } // (... thrusting on a loop: thrusttune)
	if ((t == 243.0f) || (t == 244.0f))
	{
		qc::VR_AGBY_LoopFrame (float (t == 244.0f));
		// };
		return;
	}
	// else if(t == 246) { VR_AGRR_Frame(); } // (a downed shotgun and nailgun grunt fire at their standing rate x vr_agrunt_ragfire_rate: vr_armedgrunt_ragrate_test.cpp)
	if (t == 246.0f)
	{
		qc::VR_AGRR_Frame ();
		return;
	}
	// else if(t == 248) { VR_AGRA_Frame(); } // (a downed grunt with each gun kind fires at you, you round it: vr_armedgrunt_ragaim_test.cpp)
	if (t == 248.0f)
	{
		qc::VR_AGRA_Frame ();
		return;
	}
	// else if(t == 258) { VR_AGGB_Frame(); } // (a downed shotgun, nailgun and rocket launcher grunt's weapon stays out of its torso and legs: Gun Collides With Owner, vr_armedgrunt_gunbody_test.cpp)
	if (t == 258.0f)
	{
		qc::VR_AGGB_Frame ();
		return;
	}
	// else if(t == 284) { VR_AGGF_Frame(); } // (gunfall: many falls, each armed kind and gun length, each way: the barrel through its own body: vr_armedgrunt_gunbody_test.cpp)
	if (t == 284.0f)
	{
		qc::VR_AGGF_Frame ();
		return;
	}
	// else if(t == 312) { VR_AGGS_Frame(); } // (groundshots: how many shots a downed gunner fires and lands: vr_armedgrunt_gunbody_test.cpp)
	if (t == 312.0f)
	{
		qc::VR_AGGS_Frame ();
		return;
	}
	// else if(t == 280) { VR_AGCG_Frame(); } // (corpsegrip: the grip on a gun on a corpse, or in its dead hand, takes the gun; a limb beyond its reach the limb: vr_corpsegun_test.cpp)
	if (t == 280.0f)
	{
		qc::VR_AGCG_Frame ();
		return;
	}
	// else if(t == 281) { VR_AGGL_Frame(); } // (gunlevel: a downed or dead grunt's gun out of the wall and floor: vr_gunlevel_test.cpp)
	if (t == 281.0f)
	{
		qc::VR_AGGL_Frame ();
		return;
	}
	// else if(t == 283) { VR_AGID_Frame(); } // (infectdog: an armed humanoid infected with a dog, killed many ways: the dog alive, solid, killable, never a ragdoll: vr_infectdog_test.cpp)
	if (t == 283.0f)
	{
		qc::VR_AGID_Frame ();
		return;
	}
	// else if(t == 294) { VR_AGOS_Frame(); } // (ogresaw: a whole attack of the armed ogre's saw against id's ogre's: vr_ogresaw_test.cpp)
	if (t == 294.0f)
	{
		qc::VR_AGOS_Frame ();
		return;
	}
	// else if(t == 290) { VR_AGMeet_Frame(); } // else if(t == 290) { VR_AGMeet_Frame(); } // (meleemeet: every armed kind's melee attacks begin and land with the boxes met: vr_ogrereach_test.cpp)
	if (t == 290.0f)
	{
		qc::VR_AGMeet_Frame ();
		return;
	}
	// else if(t == 291) { VR_AGStand_Frame(); } // (standground: each kind's kept distance and rush by its stand your ground: vr_ogrereach_test.cpp)
	if (t == 291.0f)
	{
		qc::VR_AGStand_Frame ();
		return;
	}
	// else if(t == 282) { VR_AGPQ_Frame(); } // (agposecache: armed grunts through every pose source, the agpose / disarmhull answers recorded: vr_agposecache_test.cpp)
	if (t == 282.0f)
	{
		qc::VR_AGPQ_Frame ();
		return;
	}
	// else if(t == 285) { VR_AGOT_Frame(); } // (ogretough: how often punches, tugs, kicks, shoves and sweeps move an armed ogre: vr_ogretough_test.cpp)
	if (t == 285.0f)
	{
		qc::VR_AGOT_Frame ();
		return;
	}
	// else if(t == 298) { VR_AGHO_Frame(); } // (handonly: how far up the forearm a punch, a blow, a shot and a grab count as the hand: vr_ogrepress_test.cpp)
	if (t == 298.0f)
	{
		qc::VR_AGHO_Frame ();
		return;
	}
	// else if(t == 299) { VR_AGPress_Frame(); } // (pressure: you keep your distance from each kind with each sort of weapon: vr_ogrepress_test.cpp)
	if (t == 299.0f)
	{
		qc::VR_AGPress_Frame ();
		return;
	}
	// else if(t == 304) { VR_AGGive_Frame(); } // (giveup: you make distance again from one that charges you: vr_agbrain_test.cpp)
	if (t == 304.0f)
	{
		qc::VR_AGGive_Frame ();
		return;
	}
	// else if(t == 305) { VR_AGShots_Frame(); } // (shotsmeet: shots at an armed ogre's weapons, each gun: vr_agbrain_test.cpp)
	if (t == 305.0f)
	{
		qc::VR_AGShots_Frame ();
		return;
	}
	// else if(t == 300) { VR_AGPG_Frame(); } // (parrygrip: how many parried blows take its weapon: vr_ogrepress_test.cpp)
	if (t == 300.0f)
	{
		qc::VR_AGPG_Frame ();
		return;
	}
	// else if(t >= 306 && t <= 308) { VR_AGBP_Frame(t); } // (agpose: the drawn head on you as it fires, its tank and pack on its back, its feet on the floor: vr_agbodypose_test.cpp)
	if (t >= 306.0f && t <= 308.0f)
	{
		qc::VR_AGBP_Frame (t);
		return;
	}
	// else if(t == 309) { VR_AGFollow_Frame(); } // (followed: you walk after each kind with a launcher: vr_launchershove_test.cpp)
	if (t == 309.0f)
	{
		qc::VR_AGFollow_Frame ();
		return;
	}
	// else if(t == 310) { VR_AGDry_Frame(); } // (dryfire: the click before an empty gun is thrown away: vr_launchershove_test.cpp)
	if (t == 310.0f)
	{
		qc::VR_AGDry_Frame ();
		return;
	}
	// else if(t == 311) { VR_AGPlain_Frame(); } // (plainshove: id's grunt and enforcer wait, an armed grunt doesn't: vr_launchershove_test.cpp)
	if (t == 311.0f)
	{
		qc::VR_AGPlain_Frame ();
		return;
	}
	// else if(t == 271) { VR_AGDG_Frame(); } // (deathgun: a dying grunt holds its gun through an ordinary death, last shots, then lets go; sudden deaths drop it at once: vr_armedgrunt_deathgun_test.cpp)
	if (t == 271.0f)
	{
		qc::VR_AGDG_Frame ();
		return;
	}
	// else if(t == 297) { VR_AGOV_Frame(); } // (the add-ons' ogres armed: vr_ogrevariants_test.cpp)
	if (t == 297.0f)
	{
		qc::VR_AGOV_Frame ();
		return;
	}
	// else if(t == 295) { VR_AGLO_Frame(); } // (loadoutrules: vr_loadouts_test.cpp)
	if (t == 295.0f)
	{
		qc::VR_AGLO_Frame ();
		return;
	}
	// else if(t == 277) { VR_AGAA_Frame(); } // (altammo: the chance's scaling, each gun spawned with its alternative ammo fires it and drops it loaded, a picked up lava nailgun fired: vr_armedgrunt_altammo_test.cpp)
	if (t == 277.0f)
	{
		qc::VR_AGAA_Frame ();
		return;
	}
	// else if(t == 278) { VR_AGAS_Frame(); } // (ammosync: the flat toolgun's kept weapon keeps its rounds; a gun's rounds are its record's for an armed grunt too: vr_ammosync_test.cpp)
	if (t == 278.0f)
	{
		qc::VR_AGAS_Frame ();
		return;
	}
	// else if(t == 279) { VR_AGDrop_Frame(); } // (agdrop: a gun an armed humanoid threw away empty, never taken again while so: vr_agdrop_test.cpp)
	if (t == 279.0f)
	{
		qc::VR_AGDrop_Frame ();
		return;
	}
	// else if(t == 276) { VR_HUMS_Frame(); } // (nailgrey: every armed humanoid's recolour by its weapon's ammo class, drawn: vr_humscheme_test.cpp)
	if (t == 276.0f)
	{
		qc::VR_HUMS_Frame ();
		return;
	}
	// else if(t == 259) { VR_AGGG_Frame(); } // (ghostgun: a downed grunt fires no weapon it does not hold drawn and always gets up: vr_armedgrunt_ghostgun_test.cpp)
	if (t == 259.0f)
	{
		qc::VR_AGGG_Frame ();
		return;
	}
	// else if(t == 264) { VR_AGRS_Frame(); } // (ragfirespring: a downed grunt's, enforcer's and crossbow knight's gun arm: overshoot, swings, settle, hand bob: vr_armedgrunt_ragspring_test.cpp)
	if (t == 264.0f)
	{
		qc::VR_AGRS_Frame ();
		return;
	}
	// else if(t == 247) { VR_BulletOrigin_Frame(); } // (a vanilla grunt's src 10 along its own facing; armed humanoids' shots from their drawn muzzles: vr_bulletorigin_test.cpp)
	if (t == 247.0f)
	{
		qc::VR_BulletOrigin_Frame ();
		return;
	}
	// else if(t == 245) { VR_AGBY_LoopStop(); } // (... its loop stopped)
	if (t == 245.0f)
	{
		qc::VR_AGBY_LoopStop ();
		// };
		return;
	}
	// else if(t == 229) { VR_AGLOD_PackFrame(); } // (a worn pack's LOD as its wearer leaves his PVS: vr_armedgrunt_lod_test.qc)
	if (t == 229.0f)
	{
		qc::VR_AGLOD_PackFrame ();
		// };
		return;
	}
	// else if(t == 210) { VR_LST_Frame(); } // (humanoids shoved off a ledge: vr_ledgeshove_test.qc)
	if (t == 210.0f)
	{
		qc::VR_LST_Frame ();
		// };
		return;
	}
	// else if(t == 225) { VR_RTH_Frame(); } // (living ragdolls' thuds: vr_ragthud_test.qc)
	if (t == 225.0f)
	{
		qc::VR_RTH_Frame ();
		// };
		return;
	}
	// else if(t == 236) { VR_RK_Frame(); } // (ragdolls striking living monsters: vr_ragknock_test.qc)
	if (t == 236.0f)
	{
		qc::VR_RK_Frame ();
		// };
		return;
	}
	// else if(t == 201) { VR_AGTest_DualSpawns(); } // (dual wielders' both guns drawn, 30 spawns)
	if (t == 201.0f)
	{
		qc::VR_AGTest_DualSpawns ();
		// };
		return;
	}
	// else if(t == 200) { VR_AGAW_Frame(); } // (disarm attempts on unaware grunts; dual wield: vr_armedgrunt_aware_test.qc)
	if (t == 200.0f)
	{
		qc::VR_AGAW_Frame ();
		// };
		return;
	}
	// else if(t == 211) { VR_AGSN_Frame(); } // (Pick Up a Second, smarter: vr_armedgrunt_second_test.qc)
	if (t == 211.0f)
	{
		qc::VR_AGSN_Frame ();
		// };
		return;
	}
	// else if(t == 203) { VR_AGDD_Frame(); } // (a dual wielder disarmed of its off hand's: vr_armedgrunt_dualdisarm_test.qc)
	if (t == 203.0f)
	{
		qc::VR_AGDD_Frame ();
		// };
		return;
	}
	// else if(t == 209) { VR_AGGT_Frame(t); } // (the grab table in bullet time: vr_armedgrunt_grab_test.qc)
	if (t == 209.0f)
	{
		qc::VR_AGGT_Frame (t);
		// };
		return;
	}
	// else if(t == 204) { VR_OGFT_Frame(); } // (ogres behind a friend: vr_ogre_friends_test.qc)
	if (t == 204.0f)
	{
		qc::VR_OGFT_Frame ();
		// };
		return;
	}
	// else if(t == 206) { VR_KMT_Frame(t); } // (a map's knights: the census, the kill, no gun taken: vr_armedknight_test.qc)
	if (t == 206.0f)
	{
		qc::VR_KMT_Frame (t);
		// };
		return;
	}
	// else if(t == 207) { VR_KMT_Frame(t); }
	if (t == 207.0f)
	{
		qc::VR_KMT_Frame (t);
		// };
		return;
	}
	// else if(t == 208) { VR_KMT_Frame(t); }
	if (t == 208.0f)
	{
		qc::VR_KMT_Frame (t);
		// };
		return;
	}
	// else if(t >= 6 && t <= 9) // a row of armed grunts ahead, 30 units apart (eyeshots): 6 guns, 7 melee, 8 more guns, 9 the rest
	if ((t >= 6.0f) && (t <= 9.0f))
	{
		// float base = (t - 6) * 4;
		base = (t - 6.0f) * 4.0f;
		// for(k = 0; k < 4; k++)
		k = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(k < 4.0f))
				break;
			// float i = base + k + 1;
			i = (base + k) + 1.0f;
			// if(i <= VR_AGT_COUNT)
			if (i <= G->QVR_PARTICLE_PRESET_CONTACTSPARKS_)
			{
				// makevectors(vr_agt_player.angles);
				bi::makevectors (E (G->vr_agt_player)->angles);
				// vector side = v_right;
				side = G->v_right;
				// side_z = 0;
				side.z = 0.0f;
				// vector keep = vr_agt_player.origin;
				keep = E (G->vr_agt_player)->origin;
				// setorigin(vr_agt_player, keep + side * ((k - 1.5) * 34));
				bi::setorigin (G->vr_agt_player, keep + (side * ((k - 1.5f) * 34.0f)));
				// entity r = VR_AGT_Spawn(VR_AGT_Wid(i < VR_AGT_COUNT ? i : 0), cvar_hget(cvarh_scratch1) > 0 ? cvar_hget(cvarh_scratch1) : 110);
				if (i < G->QVR_PARTICLE_PRESET_CONTACTSPARKS_)
				{
					ternary = i;
				}
				else
				{
					ternary = 0.0f;
				}
				t0 = qc::VR_AGT_Wid (ternary);
				t2 = qbi::cvar_hget (G->cvarh_scratch1) > 0.0f;
				if (QI (t2))
				{
					t2 = qbi::cvar_hget (G->cvarh_scratch1);
					ternary_77511 = t2;
				}
				else
				{
					ternary_77511 = 110.0f;
				}
				r = qc::VR_AGT_Spawn (t0, ternary_77511).ofs ();
				// r.angles_y = vectoyaw(keep - r.origin);
				bi::vectoyaw (keep - E (r)->origin);
				QSETF (r, fld::angles_y, 702168, F (OFS_RETURN));
				// setorigin(vr_agt_player, keep);
				bi::setorigin (G->vr_agt_player, keep);
			}
			// }
			k = k + 1.0f;
		}
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// };
		return;
	}
	// else if(t == 14 || t == 15) // the attacks' eyeshots: a row turned side-on, held at an attack's phase (VR_AGT_PosePhase)
	if ((t == 14.0f) || (t == 15.0f))
	{
		// VR_AGT_PoseRow(t);
		qc::VR_AGT_PoseRow (t);
		// };
		return;
	}
	// else if(t == 10) // every armed grunt hunts you now
	if (t == 10.0f)
	{
		// entity h = find(world, classname, VR_AGT_Classname());
		I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
		h = bi::find (G->world, fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
		// while(h)
		for (;;)
		{
			frame.loop ();
			if (!h)
				break;
			// if(h.vr_ag && h.health > 0)
			t0 = E (h)->vr_ag;
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				t2 = E (h)->health > 0.0f;
			}
			if (t0 && t2)
			{
				// VR_AGT_Hunt(h);
				qc::VR_AGT_Hunt (Ent (h));
			}
			// h = find(h, classname, VR_AGT_Classname());
			I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
			h = bi::find (Ent (h), fld::classname, Str (QI (F (OFS_RETURN)))).ofs ();
		}
		// }
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		// };
		return;
	}
	// else if(t == 5) // a few armed grunts ahead, hunting you (eyeshots, save and load)
	if (t == 5.0f)
	{
		// VR_AGT_Spawn(WID_SHOTGUN, 160);
		qc::VR_AGT_Spawn (4.0f, 160.0f);
		// makevectors(vr_agt_player.angles);
		bi::makevectors (E (G->vr_agt_player)->angles);
		// vr_agt_player.angles_y = vr_agt_player.angles_y + 25;
		QSETF (G->vr_agt_player, fld::angles_y, 702224, E (G->vr_agt_player)->angles.y + 25.0f);
		// VR_AGT_Spawn(WID_ROCKET_LAUNCHER, 220);
		qc::VR_AGT_Spawn (10.0f, 220.0f);
		// vr_agt_player.angles_y = vr_agt_player.angles_y - 50;
		QSETF (G->vr_agt_player, fld::angles_y, 702231, E (G->vr_agt_player)->angles.y - 50.0f);
		// VR_AGT_Spawn(WID_AXE, 130);
		qc::VR_AGT_Spawn (2.0f, 130.0f);
		// vr_agt_player.angles_y = vr_agt_player.angles_y + 25;
		QSETF (G->vr_agt_player, fld::angles_y, 702238, E (G->vr_agt_player)->angles.y + 25.0f);
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArrayGet_vr_agt_kills_by ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agt_kills_by (F (OFS_PARM0));
}
void ArraySet_vr_agt_kills_by ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agt_kills_by (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArraySet_vr_agt_row ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agt_row (F (OFS_PARM0), I (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_agt_row ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agt_row (F (OFS_PARM0));
}
void ArrayGet_w1 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_w1 (F (OFS_PARM0));
}
void ArrayGet_w2 ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_w2 (F (OFS_PARM0));
}
void VR_AGT_Kind ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGT_Kind ();
}
void VR_AGT_Classname ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_Classname ().id ();
}
void VR_AGT_Wid ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGT_Wid (F (OFS_PARM0));
}
void VR_AGT_Class ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGT_Class (F (OFS_PARM0));
}
void VR_AGT_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_Name (F (OFS_PARM0)).id ();
}
void VR_AGT_Spawn ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_Spawn (F (OFS_PARM0), F (OFS_PARM1)).ofs ();
}
void VR_AGT_Hunt ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_Hunt (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGT_NeedsDrawn ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_NeedsDrawn ();
	QCPP_DONEG ();
}
void VR_AGT_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGT_ClearWeapons ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_ClearWeapons ();
	QCPP_DONEG ();
}
void VR_AGT_ClearGibs ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_ClearGibs ();
	QCPP_DONEG ();
}
void VR_AGT_HoldStart ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_HoldStart ();
	QCPP_DONEG ();
}
void VR_AGT_ClearShots ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_ClearShots ();
	QCPP_DONEG ();
}
void VR_AGT_Print ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_Print (Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGT_Check ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_Check (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGT_LyingNear ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_LyingNear (QV (OFS_PARM0)).ofs ();
}
void VR_AGTest_Weapons ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Weapons ();
	QCPP_DONEG ();
}
void VR_AGTest_Sequence ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Sequence ();
	QCPP_DONEG ();
}
void VR_AGT_HandToHeight ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_HandToHeight (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGTest_Yank ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Yank ();
	QCPP_DONEG ();
}
void VR_AGTest_State ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_State ();
	QCPP_DONEG ();
}
void VR_AGTest_Blast ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Blast ();
	QCPP_DONEG ();
}
void VR_AGTest_IdleRearm ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_IdleRearm ();
	QCPP_DONEG ();
}
void VR_AGT_PoseRow ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_PoseRow (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGTest_Dual ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Dual ();
	QCPP_DONEG ();
}
void VR_AGT_SweepSwing ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_SweepSwing (Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGTest_Sweep ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Sweep ();
	QCPP_DONEG ();
}
void VR_AGT_SpawnPair ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_SpawnPair (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AGTest_DualSpawns ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_DualSpawns ();
	QCPP_DONEG ();
}
void VR_AGT_RemovePair ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_RemovePair (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGT_PairCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_PairCheck (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGT_Volley ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_Volley (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGTest_DualGuns ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_DualGuns ();
	QCPP_DONEG ();
}
void VR_AGT_SheetSet ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGT_SheetSet (F (OFS_PARM0));
}
void VR_AGT_SheetPoseName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGT_SheetPoseName (F (OFS_PARM0)).id ();
}
void VR_AGT_SheetPose ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGT_SheetPose (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGTest_Sheet ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Sheet ();
	QCPP_DONEG ();
}
void VR_AGTest_DualRow ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_DualRow ();
	QCPP_DONEG ();
}
void VR_AGTest_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGTest_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
