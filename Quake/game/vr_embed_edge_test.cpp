// vr_embed_edge_test.cpp -- the game code of QuakeC's vr_embed_edge_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_embed.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_embed_edge_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "vr/vr_weapon_ids.h"

#ifdef QVR_TESTS

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_EE_Blades = 4217;
constexpr int VR_EE_Verdict = 4218;
constexpr int VR_EE_NextCase = 4219;
constexpr int VR_EE_Stab = 4220;
constexpr int VR_EE_Teleport = 4221;
constexpr int VR_EE_InHand = 4222;
constexpr int VR_EE_Step = 4223;
constexpr int VR_EE_Rest = 4224;
constexpr int VR_EE_Scene = 4225;
constexpr int VR_EE_After = 4226;
constexpr int VR_EE_Heavy = 4227;
constexpr int VR_EE_Frame = 4228;
constexpr int VR_EE_Ask = 4229;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_blade_held_as_the_level {59694}; // "a blade held as the level ended: in the hand in the next"
constexpr game::StrImm a_body_knocked_down_held_by {59656}; // "a body knocked down: held by the limb it's in"
constexpr game::StrImm a_grip_on_it_takes_it {59646}; // "a grip on it takes it (holds %g, %.1f from it)"
constexpr game::StrImm a_grip_takes_it_again_kind {59681}; // "a grip takes it again (kind %g, %.1f from it)"
constexpr game::StrImm a_real_stab_staggering_g_g {59661}; // "a real stab: staggering (%g, %g)"
constexpr game::StrImm a_spring_on_it_again_if {59682}; // "a spring on it again, if it's a ragdoll still (%g, %g)"
constexpr game::StrImm a_two_handed_stab_both_on {59649}; // "a two-handed stab: both on it, the main by its handle (ha..."
constexpr game::StrImm after_the_fist_let_go_pulled {59669}; // "after the fist let go, pulled"
constexpr game::StrImm an_armed_enemy_doesn_t_look {59635}; // "an armed enemy doesn't look for one held (found %s)"
constexpr game::StrImm both_open_it_stays {59210}; // "both open: it stays"
constexpr game::StrImm case_g_it_went_through_the {59630}; // "case %g: it went through the teleporter (%.0f units; soli..."
constexpr game::StrImm case_g_stuck_holds_g {59624}; // "case %g: stuck (holds %g)"
constexpr game::StrImm embedafter {59689}; // "embedafter"
constexpr game::StrImm embedafter_mode_g_hands_g_the {59678}; // "embedafter: mode %g: hands %g, the hand's kind %g, body d..."
constexpr game::StrImm embededge {59688}; // "embededge"
constexpr game::StrImm embededge_bullet_time_a_hard_pull {59673}; // "embededge: bullet time: a hard pull of 8 units: the blade..."
constexpr game::StrImm embededge_bullet_time_hand_scale_2f {59671}; // "embededge: bullet time: hand scale %.2f, the blow read %...."
constexpr game::StrImm embededge_case_g_the_other_hand {59665}; // "embededge: case %g: the other hand's fist on it: its kind..."
constexpr game::StrImm embededge_two_hands_aiming_g_the {59648}; // "embededge: two hands: aiming %g, the other's grip %g\n"
constexpr game::StrImm embedheavy {59695}; // "embedheavy"
constexpr game::StrImm embedheavy_s_g_health_hold_2f {59685}; // "embedheavy: %s (%g health), hold %.2f, light %g, from %v ..."
constexpr game::StrImm embedlevel {59690}; // "embedlevel"
constexpr game::StrImm embedlevel_main_hand_holds_g_s {59691}; // "embedlevel: main hand holds %g (%s), kind %g, sword %g; t..."
constexpr game::StrImm embedsave_blade_s_hands_g_body {59676}; // "embedsave: blade %s, hands %g, body down %g, spring %g\n"
constexpr game::StrImm embedsave_ready_nl {59137}; // "embedsave: ready\n"
constexpr game::StrImm grabmain_nl {59186}; // "-grabmain\n"
constexpr game::StrImm grabmain_nl_2 {59145}; // "+grabmain\n"
constexpr game::StrImm grabmain_nl_graboff_nl_vr_mock {59623}; // "-grabmain\n-graboff\nvr_mock_hand_aim main off\nvr_mock_h..."
constexpr game::StrImm graboff_nl {59096}; // "-graboff\n"
constexpr game::StrImm graboff_nl_2 {59093}; // "+graboff\n"
constexpr game::StrImm held {54759}; // "held"
constexpr game::StrImm info_teleport_destination {59625}; // "info_teleport_destination"
constexpr game::StrImm it_runs_2f {59672}; // "it runs (%.2f)"
constexpr game::StrImm it_stays_in_the_corpse_health {59643}; // "it stays in the corpse (health %g, kind %g)"
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm left_in_a_body_it_goes {59634}; // "left in a body: it goes with it (%.1f from it, was %.1f)"
constexpr game::StrImm left_no_hand_on_it {59679}; // "left: no hand on it"
constexpr game::StrImm lying_there_as_any_weapon {59645}; // "lying there, as any weapon"
constexpr game::StrImm monster_boss {53517}; // "monster_boss"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm no_spring {59655}; // "no spring"
constexpr game::StrImm no_spring_left_on_it {59633}; // "no spring left on it"
constexpr game::StrImm nor_for_one_left_found_s {59637}; // "nor for one left (found %s)"
constexpr game::StrImm not_held {59666}; // "not held"
constexpr game::StrImm not_the_sword {59693}; // "not the sword"
constexpr game::StrImm one_opens_the_other_holds_on {59652}; // "one opens: the other holds on"
constexpr game::StrImm one_spring_on_the_handle_s {59651}; // "one spring, on the handle's hand (%g, %g)"
constexpr game::StrImm out_of_a_staggering_body {59662}; // "out of a staggering body"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm pulled_after_the_load {59683}; // "pulled after the load"
constexpr game::StrImm pulled_out_of_a_knocked_down {59657}; // "pulled out of a knocked down body"
constexpr game::StrImm s_a_very_strong_stab_doesn {59271}; // "%s: a very strong stab doesn't stagger it"
constexpr game::StrImm s_in_the_hand_holds_g {59627}; // "%s: in the hand (holds %g, kind %g)"
constexpr game::StrImm s_never_dragged_1f_units {59273}; // "%s: never dragged (%.1f units)"
constexpr game::StrImm s_no_blade_left_behind_g {59628}; // "%s: no blade left behind (%g, %g before)"
constexpr game::StrImm s_no_ragdoll_no_hold {59274}; // "%s: no ragdoll, no hold"
constexpr game::StrImm s_not_light {59686}; // "%s: not light"
constexpr game::StrImm s_walking_off_it_comes_out {59687}; // "%s: walking off, it comes out into the hand (%.2f s, hold..."
constexpr game::StrImm s_you_slowed_while_it_held {59275}; // "%s: you slowed while it held (%.2f)"
constexpr game::StrImm stabbed_again_while_it_staggers_held {59659}; // "stabbed again while it staggers: held (down %g)"
constexpr game::StrImm standing_or_staggering_as_the_case {59664}; // "standing or staggering as the case asks (%g)"
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_blade_held_still_or_in {59667}; // "the blade held still, or in the hand (holds %g)"
constexpr game::StrImm the_blade_s_still_in_the {59677}; // "the blade's still in the body"
constexpr game::StrImm the_body_gone_it_falls_a {59644}; // "the body gone: it falls, a weapon (kind %g, on the ground..."
constexpr game::StrImm the_body_teleported {59631}; // "the body teleported"
constexpr game::StrImm the_control_one_lying_at_its {59642}; // "the control: one lying at its feet it does (found %s, %g)"
constexpr game::StrImm the_drop_cap_doesn_t_count {59636}; // "the drop cap doesn't count one held"
constexpr game::StrImm the_drop_cap_doesn_t_count_2 {59638}; // "the drop cap doesn't count one left"
constexpr game::StrImm the_fist_let_go_kind_g {59668}; // "the fist let go (kind %g)"
constexpr game::StrImm the_hand_s_on_it_still {59680}; // "the hand's on it still"
constexpr game::StrImm the_handle_s_the_hand_left {59653}; // "the handle's the hand left (%g)"
constexpr game::StrImm the_holder_teleported {59632}; // "the holder teleported"
constexpr game::StrImm the_map_has_one {59684}; // "the map has one"
constexpr game::StrImm the_other_hand_is_held_off {59650}; // "the other hand is held off too"
constexpr game::StrImm the_pull_counts_1f_1f {59674}; // "the pull counts (%.1f, %.1f)"
constexpr game::StrImm the_spring_goes_with_it_g {59654}; // "the spring goes with it (%g, %g)"
constexpr game::StrImm the_spring_on_it {59660}; // "the spring on it"
constexpr game::StrImm the_sword {59692}; // "the sword"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm timed_out_case_g_state_g {59521}; // "timed out: case %g state %g"
constexpr game::StrImm timed_out_state_g {59522}; // "timed out: state %g"
constexpr game::StrImm trigger_teleport {53551}; // "trigger_teleport"
constexpr game::StrImm tune_vr_embed_stagger_sword_0 {59276}; // "tune vr_embed_stagger_sword 0.6\n"
constexpr game::StrImm tune_vr_embed_stagger_sword_4 {59658}; // "tune vr_embed_stagger_sword 4\n"
constexpr game::StrImm vr_ee_dest {59626}; // "vr_ee_dest"
constexpr game::StrImm vr_embed {51991}; // "vr_embed"
constexpr game::StrImm vr_embed_off_during_a_hold {59629}; // "vr_embed off during a hold"
constexpr game::StrImm vr_hit_stagger {52436}; // "vr_hit_stagger"
constexpr game::StrImm vr_kdtrig {52469}; // "vr_kdtrig"
constexpr game::StrImm vr_mock_hand_glide_0_nl {59647}; // "vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n+graboff\n"
constexpr game::StrImm vr_mock_hand_to_absolute_0 {59622}; // "vr_mock_hand_to_absolute 0\nvr_slowmo 1\n"
constexpr game::StrImm vr_mock_hand_to_absolute_1 {59510}; // "vr_mock_hand_to_absolute 1\n"
constexpr game::StrImm vr_mock_hand_to_off_v {59450}; // "vr_mock_hand_to off %v\n"
constexpr game::StrImm vr_slowmo_0_3_nl {59670}; // "vr_slowmo 0.3\n"
constexpr game::StrImm vr_slowmo_1_nl {59675}; // "vr_slowmo 1\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_embed_edge_test.qc:19
float VR_EE_Blades ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Blades);
	float n = 0.0f;
	int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	while (frame.turn () && e)
	{
		n = n + 1.0f;
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	return n;
}

// vr_embed_edge_test.qc:29
void VR_EE_Verdict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Verdict);
	bi::localcmd (qstr::vr_mock_hand_to_absolute_0);
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	G->vr_et_on = 0.0f;
	qc::VR_Test_Verdict ();
}

// vr_embed_edge_test.qc:37
void VR_EE_NextCase (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_NextCase);
	// localcmd(sprintf("-grabmain\n-graboff\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_slowmo 1\nvr_mock_hand_to off %v\nvr_mock_walk_to off\nvr_mock_stick
	bi::localcmd (bi::sprintf (qstr::grabmain_nl_graboff_nl_vr_mock, G->vr_ee_offhome));
	int w = qc::VR_EH_Blade (self).ofs ();
	if (w != G->world.ofs ())
	{
		qc::VR_Embed_DropHands (Ent (w), qstr::test);
	}
	qc::VRSetHandEmpty (self, qk::cVR_MainHand);
	qc::VRSetHandEmpty (self, qk::cVR_OffHand);
	G->vr_eh_down = 0.0f;
	G->vr_ee_target = G->world;
	G->vr_et_v = 0.0f;
	G->vr_et_v2 = 0.0f;
	bi::localcmd (qstr::tune_vr_embed_stagger_sword_0);
	if (G->vr_ee_m2 != G->world)
	{
		bi::remove (G->vr_ee_m2);
		G->vr_ee_m2 = G->world;
	}
	qc::VR_EH_ClearGibs ();
	qc::VR_ET_NextCase ();
	G->vr_ee_blades0 = G->vr_et_on == 13.0f ? qc::VR_EE_Blades () : 0.0f;
}

namespace
{
constexpr float mostStabs = 4.0f; // stabs a case may take
} // namespace

// vr_embed_edge_test.qc:63
void VR_EE_Stab (float xSpeed, float t)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Stab);
	// (its grunt in front of the headset: in VR .angles is the main hand's aim, wherever the last case left it, and a stab
	// to the side or behind misses more often)
	if (G->vr_et_s == 0.0f)
		G->self.set (&qfields::angles, glm::vec3 (0.0f, G->self->v_viewangle.y, 0.0f));
	if (G->vr_et_s == 3.0f && (G->vr_et_case == 8.0f || G->vr_et_case == 9.0f))
	{
		// (the hand drawn back waits here for a moment: a staggering or falling body has moved on meanwhile, and the
		// thrust went by it. The thrust is VR_EH_Blow's own: 10 units past the target.)
		const Ent b = qc::VR_Blow (G->self, 1.0f);
		const glm::vec3 line = b->mh_far - b->mh_grip;
		const glm::vec3 end = qc::VR_EH_Target (G->vr_et_m) - line + (G->vr_eh_fw * 10.0f);
		if (const glm::vec3 moved = end - G->vr_eh_end; qbi::vlen (moved) > 0.5f)
		{
			G->vr_eh_end = end;
			G->vr_eh_start = G->vr_eh_start + moved;
			qc::VR_EH_HandTo (G->vr_eh_start, 0.0f);
		}
	}
	if (qc::VR_EH_Blow (WID_SWORD, xSpeed, 0.0f, 0.0f, t) != 0.0f)
	{
		G->vr_et_w = qc::VR_EH_Blade (game::self ());
		if (const float tries = E (G->vr_et_m)->count + 1.0f;
		    G->vr_et_w == G->world && tries < mostStabs && E (G->vr_et_m)->health > 0.0f)
		{
			G->vr_et_m.set (&qfields::count, tries); // (no monster's own: a new body starts at 0)
			// (a mock stab may miss, a body on its feet or going down: the same body again)
			Con_Printf ("embededge: case %g: stab %g missed, once more\n", G->vr_et_case, tries);
			G->vr_ee_target = G->vr_et_m;
			qc::VR_ET_To (0.0f);
			return;
		}
		// VR_Test_Check(vr_et_w != world, sprintf("case %g: stuck (holds %g)", vr_et_case, VRGetEntWeapon(self, cVR_MainHand)));
		float t0 = G->vr_et_w != G->world;
		bi::sprintf (qstr::case_g_stuck_holds_g, G->vr_et_case, E (G->self)->weapon + (E (G->self)->weapon2 * 0.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		if (G->vr_et_w == G->world)
		{
			qc::VR_EE_NextCase (game::self ());
			return;
		}
		qc::VR_ET_To (10.0f);
	}
}

// vr_embed_edge_test.qc:79
void VR_EE_Teleport (Ent xWho, glm::vec3 xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Teleport);
	int d = bi::spawn ().ofs ();
	Ent (d).set (&qfields::classname, qstr::info_teleport_destination);
	Ent (d).set (&qfields::targetname, qstr::vr_ee_dest);
	bi::setorigin (Ent (d), E (xWho)->origin + xBy);
	int t = bi::spawn ().ofs ();
	Ent (t).set (&qfields::classname, qstr::trigger_teleport);
	Ent (t).set (&qfields::target, qstr::vr_ee_dest);
	int was = G->self.ofs ();
	int wasOther = G->other.ofs ();
	G->self = Ent (t);
	G->other = xWho;
	qc::teleport_touch ();
	G->self = Ent (was);
	G->other = Ent (wasOther);
	bi::remove (Ent (t));
	bi::remove (Ent (d));
}

// vr_embed_edge_test.qc:100
void VR_EE_InHand (Ent self, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_InHand);
	int p = self.ofs ();
	float h = qk::cVR_MainHand;
	// VR_Test_Check(VR_EH_Blade() == world && VRGetEntWeapon(p, h) == WID_SWORD && !VR_Hand_HeldOff(p, h), sprintf("%s: in the hand (holds %g, kind %g)", xWhat, VRGet
	I (OFS_RETURN) = qc::VR_EH_Blade (self).ofs ();
	float t0 = ((I (OFS_RETURN) == G->world.ofs ()) &&
	            (((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD)) &&
	           !qc::VR_Hand_HeldOff (Ent (p), h);
	float t11 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
	bi::sprintf (qstr::s_in_the_hand_holds_g,
	             xWhat,
	             t11,
	             h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	F (OFS_RETURN) = qc::VR_EE_Blades ();
	float stuck = F (OFS_RETURN) - G->vr_ee_blades0;
	t0 = stuck <= 0.0f;
	bi::sprintf (qstr::s_no_blade_left_behind_g, xWhat, stuck, G->vr_ee_blades0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
}

// vr_embed_edge_test.qc:112
void VR_EE_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Step);
	float t2 = F (77551); // (read before written on a path: the VM's slot)
	float t19;
	float t0, t18;
	glm::vec3 v9;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	float off = qk::cVR_OffHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	float c = G->vr_et_case;
	if (m != G->world.ofs () && E (m)->health > 0.0f && (c != 8.0f) && (c != 9.0f) && (c != 12.0f) && !E (m)->vr_knockdown)
	{
		QSETF (m, fld::nextthink, 299498, G->time + 0.5f);
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (c == 0.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::cvar_set (qstr::vr_embed, qstr::n0);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 1.0f)))
		{
			qc::VR_EE_InHand (game::self (), qstr::vr_embed_off_during_a_hold);
			bi::cvar_set (qstr::vr_embed, qstr::n1);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	float t1 = c == 2.0f;
	if ((c == 1.0f) || t1)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (c == 1.0f ? 4.0f : 6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			int who = c == 1.0f ? m : p;
			glm::vec3 was = E (who)->origin;
			qc::VR_EE_Teleport (Ent (who), c == 1.0f ? G->v_forward * 300.0f : G->v_forward * -300.0f);
			// VR_Test_Check(vlen(who.origin - was) > 250, sprintf("case %g: it went through the teleporter (%.0f units; solid %g, health %g)", c, vlen(who.origin - was), who.
			t0 = qbi::vlen (E (who)->origin - was) > 250.0f;
			F (OFS_RETURN) = qbi::vlen (E (who)->origin - was);
			bi::sprintf (qstr::case_g_it_went_through_the, c, F (OFS_RETURN), E (who)->solid, E (who)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 2.0f)))
		{
			qc::VR_EE_InHand (game::self (),
			                  Str (c == 1.0f ? qstr::the_body_teleported.id () : qstr::the_holder_teleported.id ()));
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   qstr::no_spring_left_on_it);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 3.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			bi::localcmd (qstr::grabmain_nl);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (h != qk::cVR_OffHand)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (h == qk::cVR_OffHand))) &&
		    (t > 0.100000001f))
		{
			G->vr_et_v = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			qc::VR_EE_Teleport (Ent (m), G->v_right * 200.0f);
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && fabs(vlen(vr_et_w.origin - m.origin) - vr_et_v) < 16, sprintf("left in a body: it goes with it (%.1f from it, wa
			t0 = qc::VR_AxeStick_InMonster (G->vr_et_w) &&
			     (qbi::fabs (qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin) - G->vr_et_v) < 16.0f);
			F (OFS_RETURN) = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			bi::sprintf (qstr::left_in_a_body_it_goes, F (OFS_RETURN), G->vr_et_v);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 4.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			// (empty handed: it looks for a weapon)
			G->vr_ee_m2 = qc::VR_ART_SpawnKind (Ent (p), 40.0f, 0.0f, 70.0f);
			G->vr_ee_m2.set (&qfields::enemy, G->world);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.100000001f))
		{
			int seeker = G->vr_ee_m2.ofs ();
			Ent (seeker).set (&qfields::nextthink, G->time + 1.0f);
			int was_77517 = G->self.ofs ();
			G->self = Ent (seeker);
			int found = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was_77517);
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (qstr::an_armed_enemy_doesn_t_look, E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)), qstr::the_drop_cap_doesn_t_count);
			qc::VR_Embed_DropHands (G->vr_et_w, qstr::test);
			bi::localcmd (qstr::grabmain_nl);
			G->self = Ent (seeker);
			found = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was_77517);
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (qstr::nor_for_one_left_found_s, E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)), qstr::the_drop_cap_doesn_t_count_2);
			// vr_et_w2 = CreateThrownWeapon(p, WID_SWORD, 0, WeaponInst_New(0), seeker.origin + '12 0 0', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
			int t90 = qc::WeaponInst_New (0.0f).ofs ();
			F (54559) = 0.0f;
			F (54562) = 0.0f;
			F (54605) = 0.0f;
			G->vr_et_w2 = Ent (
			    QCALLI (qc::CreateThrownWeapon,
			            p,
			            13.0f,
			            0.0f,
			            QF (t90),
			            E (seeker)->origin + glm::vec3 (12.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f)));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.600000024f))
		{
			int was2 = G->self.ofs ();
			G->vr_ee_m2.set (&qfields::nextthink, G->time + 1.0f);
			G->self = G->vr_ee_m2;
			int found2 = qc::VR_AG_FindWeapon ().ofs ();
			G->self = Ent (was2);
			t0 = found2 == G->vr_et_w2.ofs ();
			bi::sprintf (qstr::the_control_one_lying_at_its, E (found2)->classname.bits (), E (G->vr_et_w2)->weapon);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 5.0f)
	{
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			bi::localcmd (qstr::grabmain_nl);
			qc::VR_ET_To (11.0f);
			return;
		}
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t2 = (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING);
			t1 = !(((!(!t2)) * (h != qk::cVR_OffHand)) + ((!(!(float)((int)E (p)->vrbits0 & 2))) * (h == qk::cVR_OffHand)));
		}
		if (t0 && t1 && (t > 0.100000001f))
		{
			Ent (m).set (&qfields::health, 1.0f);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 2.0f);
			qc::VR_ET_To (12.0f);
			return;
		}
		t1 = t > 1.0f;
		if ((G->vr_et_s == 12.0f) && t1)
		{
			t0 = E (m)->health <= 0.0f && qc::VR_AxeStick_InMonster (G->vr_et_w);
			bi::sprintf (qstr::it_stays_in_the_corpse_health, E (m)->health, E (G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// (what fading out and every other going comes to: SUB_Remove, the arena's)
			bi::remove (Ent (m));
			G->vr_et_m = G->world;
			qc::VR_ET_To (13.0f);
			return;
		}
		t0 = G->vr_et_s == 13.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (G->vr_et_w)->flags & (int)qk::FL_ONGROUND);
			t2 = t > 3.0f;
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// VR_Test_Check(vr_et_w.classname == "thrown_weapon" && vr_et_w.vr_stick_kind == AXESTICK_OUT && vr_et_w.weapon == WID_SWORD, sprintf("the body gone: it falls, a
			t0 = QCPP_SEQ (E (G->vr_et_w)->classname, qstr::thrown_weapon) &&
			     (E (G->vr_et_w)->vr_stick_kind == qk::AXESTICK_OUT) && (E (G->vr_et_w)->weapon == WID_SWORD);
			bi::sprintf (qstr::the_body_gone_it_falls_a,
			             E (G->vr_et_w)->vr_stick_kind,
			             (float)((int)E (G->vr_et_w)->flags & (int)qk::FL_ONGROUND));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (!qc::VR_AxeStick_Kept (G->vr_et_w)), qstr::lying_there_as_any_weapon);
			G->vr_et_v2 = 0.0f;
			G->vr_eh_end = E (G->vr_et_w)->origin;
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			qc::VR_ET_To (14.0f);
			return;
		}
		t0 = (G->vr_et_s == 14.0f) && (t > 0.100000001f);
		if (QI (t0))
		{
			glm::vec3 v4 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			               (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			t2 = qbi::vlen (v4 - E (G->vr_et_w)->origin) > 2.0f;
		}
		if (t0 && t2 && (G->vr_et_v2 < 10.0f))
		{
			G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
			               ((E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand)));
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 14.0f) && (t > 0.100000001f))
		{
			bi::localcmd (qstr::grabmain_nl_2);
			qc::VR_ET_To (15.0f);
			return;
		}
		if ((G->vr_et_s == 15.0f) &&
		    ((((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD) ||
		     (t > 0.5f)))
		{
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a grip on it takes it (holds %g, %.1f from it)", VRGetEntWeapon(p, h), vlen(VRGetHandPos(h) - vr_et_w.
			float t10 = ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			float t17 = (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand));
			glm::vec3 v10 = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
			bi::sprintf (qstr::a_grip_on_it_takes_it, t17, F (OFS_RETURN));
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if ((c == 6.0f) || (c == 7.0f))
	{
		// (the hand that stays on longer)
		float keeper = c == 6.0f ? off : h;
		float first = c == 6.0f ? h : off;
		if ((G->vr_et_s == 3.0f) && (G->vr_et_v2 != -1.0f))
		{
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			glm::vec3 lineN = qbi::normalize (v9 - E (qc::VR_Blow (game::self (), h))->mh_grip);
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, G->vr_eh_start + (lineN * 12.0f)));
			G->vr_et_v2 = -1.0f;
			// (time for the grip to close)
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 3.0f) && (t < 0.300000012f))
		{
			return;
		}
		float wasS = G->vr_et_s;
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			if (!((wasS == 3.0f) && (G->vr_et_s == 4.0f)))
			{
				return;
			}
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			glm::vec3 lineM = qbi::normalize (v9 - E (qc::VR_Blow (game::self (), h))->mh_grip);
			t18 = !(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_2H_AIMING));
			bi::bprint (bi::sprintf (qstr::embededge_two_hands_aiming_g_the, t18, bi::weaponanygrip (Ent (p), off)));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, G->vr_eh_end + (lineM * 12.0f)));
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f && (t > 0.200000003f))
		{
			// VR_Test_Check(vr_et_w.vr_hold_hands == 3 && vr_et_w.vr_hold_handle == 2, sprintf("a two-handed stab: both on it, the main by its handle (hands %g, handle %g)",
			t18 = E (G->vr_et_w)->vr_hold_hands == 3.0f && E (G->vr_et_w)->vr_hold_handle == 2.0f;
			bi::sprintf (qstr::a_two_handed_stab_both_on, E (G->vr_et_w)->vr_hold_hands, E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			float ternary_77532 = off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
			qc::VR_Test_Check (float ((ternary_77532 == qk::VR_HOLD_EMBED) && qc::VR_Hand_HeldOff (Ent (p), off)),
			                   qstr::the_other_hand_is_held_off);
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0 && ragdolltug(m, p, off, 1) < 0, sprintf("one spring, on the handle's hand (%g, %g)", ragdolltug(m, p, h, 1), ragdollt
			t18 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			t19 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::one_spring_on_the_handle_s, t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			bi::localcmd (Str (first == h ? qstr::grabmain_nl.id () : qstr::graboff_nl.id ()));
			qc::VR_ET_To (11.0f);
			return;
		}
		if (G->vr_et_s == 11.0f &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (first != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (first == 0.0f))) &&
		    (t > 0.150000006f))
		{
			t18 = qc::VR_Hand_Free (Ent (p), first, 0.0f) &&
			      ((keeper == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main) == qk::VR_HOLD_EMBED);
			if (QI (t18))
			{
				F (OFS_RETURN) = qc::VR_Embed_Held (G->vr_et_w);
			}
			qc::VR_Test_Check (float (t18 && F (OFS_RETURN)), qstr::one_opens_the_other_holds_on);
			t18 = E (G->vr_et_w)->vr_hold_handle;
			t18 = t18 == (keeper == h ? 2.0f : 1.0f);
			bi::sprintf (qstr::the_handle_s_the_hand_left, E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(ragdolltug(m, p, keeper, 1) >= 0 && ragdolltug(m, p, first, 1) < 0, sprintf("the spring goes with it (%g, %g)", ragdolltug(m, p, keeper, 1), ragdo
			t18 = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			t19 = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::the_spring_goes_with_it_g, t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			bi::localcmd (Str (keeper == h ? qstr::grabmain_nl.id () : qstr::graboff_nl.id ()));
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) &&
		    !(((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING))) * (keeper != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (keeper == 0.0f))) &&
		    (t > 0.150000006f))
		{
			qc::VR_Test_Check (float (qc::VR_AxeStick_InMonster (G->vr_et_w) && !qc::VR_Embed_Held (G->vr_et_w) &&
			                          qc::VR_Hand_Free (Ent (p), keeper, 0.0f)),
			                   qstr::both_open_it_stays);
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   qstr::no_spring);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 8.0f)
	{
		if ((G->vr_et_s == 0.0f) && !G->vr_et_v)
		{
			G->vr_et_m = qc::VR_ET_Grunt (54.0f);
			G->vr_et_v = 1.0f;
			return;
		}
		if (((G->vr_et_s == 0.0f) && (E (m)->health > 0.0f)) && !E (m)->vr_knockdown)
		{
			qc::VR_Test_Check (qc::VR_Knockdown_Start (Ent (m)), qstr::knocked_down);
			G->vr_et_t0 = G->time;
			return;
		}
		if ((G->vr_et_s == 0.0f) && (t > 0.699999988f))
		{
			G->vr_et_v = 0.0f;
			G->vr_eh_down = 1.20000005f;
			G->vr_ee_target = Ent (m);
			qc::VR_ET_To (1.0f);
			bi::localcmd (qstr::grabmain_nl_2);
			return;
		}
		if ((G->vr_et_s > 0.0f) && (G->vr_et_s < 10.0f))
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
		{
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   qstr::a_body_knocked_down_held_by);
			int t95 = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float (t95 == G->vr_et_w.ofs ()), qstr::held);
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 50.0f), 1.60000002f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && ((w == G->world.ofs ()) || (t > 4.0f)))
		{
			qc::VR_EE_InHand (game::self (), qstr::pulled_out_of_a_knocked_down);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 9.0f)
	{
		if ((G->vr_et_s == 0.0f) && !G->vr_et_v)
		{
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
			G->vr_et_v = 1.0f;
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.5f, t);
			return;
		}
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f && (G->vr_et_v == 2.0f))
		{
			t19 = E (m)->vr_knockdown;
			float t20 = t19 != 0.0f;
			if (QI (t20))
			{
				I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
				t20 = I (OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t19 = t19 && t20;
			bi::sprintf (qstr::stabbed_again_while_it_staggers_held, E (m)->vr_knockdown);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   qstr::the_spring_on_it);
			qc::VR_EE_NextCase (game::self ());
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			t19 = E (m)->vr_knockdown && E (m)->vr_kd_stagger;
			bi::sprintf (qstr::a_real_stab_staggering_g_g, E (m)->vr_knockdown, E (m)->vr_kd_stagger);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 44.0f), 0.800000012f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if (G->vr_et_s == 11.0f && ((w == G->world.ofs ()) || (t > 2.0f)))
		{
			qc::VR_EE_InHand (game::self (), qstr::out_of_a_staggering_body);
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.0500000007f))
		{
			G->vr_ee_target = Ent (m);
			G->vr_eh_down = 0.0f;
			G->vr_et_s = 1.0f;
			G->vr_et_t0 = G->time;
			G->vr_et_v = 2.0f;
		}
		return;
	}
	qc::VR_EE_Rest ();
}

// vr_embed_edge_test.qc:439
void VR_EE_Rest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Rest);
	float t9;
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	float h = qk::cVR_MainHand;
	float off = qk::cVR_OffHand;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	float c = G->vr_et_case;
	if ((c == 10.0f) || (c == 11.0f))
	{
		if ((G->vr_et_s == 0.0f) && (c == 11.0f))
		{
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (c == 11.0f ? 6.5f : 4.19999981f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f))
		{
			int ternary_77507 = c == 10.0f ? QI (!E (m)->vr_knockdown) : QI (E (m)->vr_knockdown);
			bi::sprintf (qstr::standing_or_staggering_as_the_case, E (m)->vr_knockdown);
			qc::VR_Test_Check (QF (ternary_77507), Str (QI (F (OFS_RETURN))));
			bi::localcmd (
			    bi::sprintf (qstr::vr_mock_hand_to_off_v, qc::VR_ET_Chest (Ent (m)) + glm::vec3 (0.0f, 0.0f, 10.0f)));
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.150000006f))
		{
			bi::localcmd (qstr::graboff_nl_2);
			qc::VR_ET_To (12.0f);
			return;
		}
		if ((G->vr_et_s == 12.0f) && (t > 0.400000006f))
		{
			// bprint(sprintf("embededge: case %g: the other hand's fist on it: its kind %g (foe %g, ragdoll %g), the blade %s, body down %g\n", c, VR_Hand_Kind(p, off), VR_HO
			float ternary_77508 = off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
			bi::bprint (bi::sprintf (qstr::embededge_case_g_the_other_hand,
			                         c,
			                         ternary_77508,
			                         6.0f,
			                         2.0f,
			                         w == G->world.ofs () ? qstr::not_held.id () : qstr::held.id (),
			                         E (m)->vr_knockdown));
			float t0 = w == G->vr_et_w.ofs () ||
			           ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			bi::sprintf (qstr::the_blade_held_still_or_in,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::graboff_nl);
			qc::VR_ET_To (13.0f);
			return;
		}
		if ((G->vr_et_s == 13.0f) &&
		    !(((!(!((float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING)))) * (off != 0.0f)) +
		      ((!(!(float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (off == 0.0f))) &&
		    (t > 0.150000006f))
		{
			F (OFS_RETURN) = qc::VR_Hand_Free (Ent (p), off, 0.0f);
			t9 = F (OFS_RETURN);
			bi::sprintf (qstr::the_fist_let_go_kind_g, off == 0.0f ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			if (w != G->world.ofs ())
			{
				G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
				              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
				qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 0.800000012f);
			}
			qc::VR_ET_To (14.0f);
			return;
		}
		if ((G->vr_et_s == 14.0f) && ((w == G->world.ofs ()) || (t > 3.0f)))
		{
			qc::VR_EE_InHand (game::self (), qstr::after_the_fist_let_go_pulled);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	if (c == 12.0f)
	{
		if (G->vr_et_s == 0.0f)
		{
			bi::localcmd (qstr::vr_slowmo_0_3_nl);
			G->vr_et_v = G->vr_hand_time_scale;
		}
		if (G->vr_et_s < 10.0f)
		{
			qc::VR_EE_Stab (6.0f, t);
			return;
		}
		if ((G->vr_et_s == 10.0f) && (E (G->vr_et_w)->vr_stick_goal == 0.0f) && (t > 0.0500000007f))
		{
			// bprint(sprintf("embededge: bullet time: hand scale %.2f, the blow read %.1f m/s, %.1f units in\n", vr_hand_time_scale, VR_Blow(h).mh_speed, vr_et_w.vr_stick_dep
			I (OFS_RETURN) = qc::VR_Blow (game::self (), h).ofs ();
			bi::bprint (bi::sprintf (qstr::embededge_bullet_time_hand_scale_2f,
			                         G->vr_hand_time_scale,
			                         E (I (OFS_RETURN))->mh_speed,
			                         E (G->vr_et_w)->vr_stick_depth + E (G->vr_et_w)->vr_stick_slide));
			t9 = G->vr_hand_time_scale < 0.5f;
			bi::sprintf (qstr::it_runs_2f, G->vr_hand_time_scale);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			G->vr_ee_real = E (G->vr_et_w)->vr_stick_slide;
			G->vr_et_at = (E (G->self)->handpos * float (h != qk::cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 8.0f), 0.0500000007f);
			qc::VR_ET_To (11.0f);
			return;
		}
		if ((G->vr_et_s == 11.0f) && (t > 0.300000012f))
		{
			// bprint(sprintf("embededge: bullet time: a hard pull of 8 units: the blade slid %.1f to %.1f, err %.1f, held %g\n", vr_ee_real, w.vr_stick_slide, w.vr_hold_err,
			bi::bprint (bi::sprintf (qstr::embededge_bullet_time_a_hard_pull,
			                         G->vr_ee_real,
			                         E (w)->vr_stick_slide,
			                         E (w)->vr_hold_err,
			                         float (w != G->world.ofs ())));
			// VR_Test_Check(w == world || w.vr_stick_slide < vr_ee_real - 0.5 || fabs(w.vr_hold_err) > 1, sprintf("the pull counts (%.1f, %.1f)", w.vr_stick_slide, w.vr_hold_
			float t10 = ((w == G->world.ofs ()) || (E (w)->vr_stick_slide < (G->vr_ee_real - 0.5f))) ||
			            qbi::fabs (E (w)->vr_hold_err) > 1.0f;
			bi::sprintf (qstr::the_pull_counts_1f_1f, E (w)->vr_stick_slide, E (w)->vr_hold_err);
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			bi::localcmd (qstr::vr_slowmo_1_nl);
			qc::VR_EE_NextCase (game::self ());
		}
		return;
	}
	qc::VR_EE_Verdict ();
}

// vr_embed_edge_test.qc:530
void VR_EE_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Scene);
	int p = G->self.ofs ();
	float t = G->time - G->vr_et_t0;
	if (G->vr_et_s < 10.0f)
	{
		qc::VR_EE_Stab (G->vr_ee_mode == 14.0f ? 4.19999981f : 6.5f, t);
		return;
	}
	if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
	{
		if (G->vr_ee_mode == 17.0f)
		{
			bi::localcmd (qstr::grabmain_nl);
		}
		qc::VR_ET_To (11.0f);
		return;
	}
	if ((G->vr_et_s == 11.0f) && (t > 0.200000003f))
	{
		// bprint(sprintf("embedsave: blade %s, hands %g, body down %g, spring %g\n", vr_et_w.netname, vr_et_w.vr_hold_hands, vr_et_m.vr_knockdown, ragdolltug(vr_et_m, p,
		float t90 = qc::ragdolltug (G->vr_et_m, Ent (p), 1.0f, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (bi::sprintf (qstr::embedsave_blade_s_hands_g_body,
		                         E (G->vr_et_w)->netname.bits (),
		                         E (G->vr_et_w)->vr_hold_hands,
		                         E (G->vr_et_m)->vr_knockdown,
		                         t90));
		bi::bprint (qstr::embedsave_ready_nl);
		// (player11: the script's own alias, to save and load: a script waiting for the line above holds up the test's
		// commands too, its grip never closed: alias embed_ready "save x;wait10;load x;wait60;vr_embed_test 15")
		bi::localcmd (Str::engine ("embed_ready\n"));
		G->vr_et_on = 0.0f;
	}
}

// vr_embed_edge_test.qc:555
void VR_EE_After (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_After);
	float t6;
	int p = self.ofs ();
	float h = qk::cVR_MainHand;
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (self).ofs ();
	if (G->vr_et_s == 0.0f)
	{
		G->vr_et_w = G->world;
		int e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		while (frame.turn () && e)
		{
			if (qc::VR_AxeStick_IsStuck (Ent (e)) != 0.0f)
			{
				G->vr_et_w = Ent (e);
			}
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		qc::VR_Test_Check (float ((G->vr_et_w != G->world) && qc::VR_AxeStick_InMonster (G->vr_et_w)),
		                   qstr::the_blade_s_still_in_the);
		if (G->vr_et_w == G->world)
		{
			qc::VR_EE_Verdict ();
			return;
		}
		// bprint(sprintf("embedafter: mode %g: hands %g, the hand's kind %g, body down %g, stagger %g, spring %g, holds %g\n", vr_ee_mode, vr_et_w.vr_hold_hands, VR_Hand_
		float ternary = h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		float t0 = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (bi::sprintf (qstr::embedafter_mode_g_hands_g_the,
		                         G->vr_ee_mode,
		                         E (G->vr_et_w)->vr_hold_hands,
		                         ternary,
		                         E (G->vr_et_m)->vr_knockdown,
		                         E (G->vr_et_m)->vr_kd_stagger,
		                         t0,
		                         (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))));
		if (G->vr_ee_mode == 17.0f)
		{
			qc::VR_Test_Check (float (!qc::VR_Embed_Held (G->vr_et_w) && qc::VR_Hand_Free (Ent (p), h, 0.0f)),
			                   qstr::left_no_hand_on_it);
			G->vr_eh_end = E (G->vr_et_w)->origin;
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			G->vr_et_v2 = 0.0f;
			qc::VR_ET_To (1.0f);
			return;
		}
		qc::VR_Test_Check (float ((w == G->vr_et_w.ofs ()) && qc::VR_Hand_HeldOff (Ent (p), h)),
		                   qstr::the_hand_s_on_it_still);
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.100000001f) &&
	    (qbi::vlen (((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand))) -
	                E (G->vr_et_w)->origin) > 2.0f) &&
	    (G->vr_et_v2 < 10.0f))
	{
		G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
		               ((self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand)));
		qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
		G->vr_et_v2 = G->vr_et_v2 + 1.0f;
		G->vr_et_t0 = G->time;
		return;
	}
	if ((G->vr_et_s == 1.0f) && (t > 0.100000001f))
	{
		bi::localcmd (qstr::grabmain_nl_2);
		qc::VR_ET_To (2.0f);
		return;
	}
	if ((G->vr_et_s == 2.0f) && ((w != G->world.ofs ()) || (t > 0.5f)))
	{
		t6 = w == G->vr_et_w.ofs ();
		float ternary_77505 = h == qk::cVR_OffHand ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		glm::vec3 v10 = (self->handpos * float (h != qk::cVR_OffHand)) + (self->offhandpos * float (h == qk::cVR_OffHand));
		F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
		bi::sprintf (qstr::a_grip_takes_it_again_kind, ternary_77505, F (OFS_RETURN));
		qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		qc::VR_ET_To (4.0f);
		return;
	}
	if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
	{
		if ((G->vr_ee_mode == 16.0f) && (w != G->world.ofs ()))
		{
			// VR_Test_Check(vr_et_m.vr_knockdown == 0 || ragdolltug(vr_et_m, p, h, 1) >= 0, sprintf("a spring on it again, if it's a ragdoll still (%g, %g)", vr_et_m.vr_knock
			t6 = E (G->vr_et_m)->vr_knockdown == 0.0f ||
			     qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f;
			F (OFS_RETURN) = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::a_spring_on_it_again_if, E (G->vr_et_m)->vr_knockdown, F (OFS_RETURN));
			qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		}
		if (w != G->world.ofs ())
		{
			G->vr_et_at = (self->handpos * float (h != qk::cVR_OffHand)) +
			              (self->offhandpos * float (h == qk::cVR_OffHand));
			qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 1.60000002f);
		}
		qc::VR_ET_To (5.0f);
		return;
	}
	if ((G->vr_et_s == 5.0f) && ((w == G->world.ofs ()) || (t > 5.0f)))
	{
		qc::VR_EE_InHand (self, qstr::pulled_after_the_load);
		qc::VR_EE_Verdict ();
	}
}

// vr_embed_edge_test.qc:630
void VR_EE_Heavy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Heavy);
	float t0;
	int p = G->self.ofs ();
	float h = qk::cVR_MainHand;
	float t = G->time - G->vr_et_t0;
	int w = qc::VR_EH_Blade (game::self ()).ofs ();
	int m = G->vr_et_m.ofs ();
	if ((G->vr_et_s == 0.0f) && (G->vr_ee_target == G->world))
	{
		int best = G->world.ofs ();
		int e = bi::nextent (G->world).ofs ();
		while (frame.turn () && e)
		{
			// if((e.flags & FL_MONSTER) && e.health > 0 && (e.classname == "monster_ogre" || e.classname == "monster_shambler" || e.classname == "monster_boss" || e.classname
			t0 = (float)((int)E (e)->flags & (int)qk::FL_MONSTER);
			float t1 = (t0 != 0.0f) && (E (e)->health > 0.0f);
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_SEQ (E (e)->classname, qstr::monster_ogre) ||
				     QCPP_SEQ (E (e)->classname, qstr::monster_shambler) ||
				     QCPP_SEQ (E (e)->classname, qstr::monster_boss) ||
				     QCPP_SEQ (E (e)->classname, qstr::monster_shalrath) ||
				     QCPP_SEQ (E (e)->classname, qstr::monster_demon1);
			}
			if (t0 && t1)
			{
				t0 = best == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - E (p)->origin);
					t1 = t1 < qbi::vlen (E (best)->origin - E (p)->origin);
				}
				if (t0 || t1)
				{
					best = e;
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		qc::VR_Test_Check (float (best != G->world.ofs ()), qstr::the_map_has_one);
		if (best == G->world.ofs ())
		{
			qc::VR_EE_Verdict ();
			return;
		}
		G->vr_ee_target = Ent (best);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (best)->angles.y);
		G->vr_eh_home = E (best)->origin + (G->v_forward * 64.0f);
		G->vr_eh_home.z = ((E (best)->origin.z + E (best)->mins.z) - E (p)->mins.z) + 1.0f;
		// bprint(sprintf("embedheavy: %s (%g health), hold %.2f, light %g, from %v at %v\n", best.classname, best.health, VR_FoeGrab_Strength(best, 0, 0), VR_Embed_Light(
		t0 = qc::VR_FoeGrab_Strength (Ent (best), 0.0f, 0.0f);
		F (OFS_RETURN) = qc::VR_Embed_Light (Ent (best));
		bi::bprint (bi::sprintf (qstr::embedheavy_s_g_health_hold_2f,
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         t0,
		                         F (OFS_RETURN),
		                         G->vr_eh_home,
		                         E (best)->origin));
	}
	if ((m != G->world.ofs ()) && (E (m)->health > 0.0f))
	{
		QSETF (m, fld::nextthink, 301177, G->time + 0.5f);
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	if (G->vr_et_s < 10.0f)
	{
		qc::VR_EE_Stab (9.0f, t);
		if (!(G->vr_et_s == 10.0f))
		{
			return;
		}
		t0 = !qc::VR_Embed_Light (G->vr_et_m);
		bi::sprintf (qstr::s_not_light, E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		t0 = !E (G->vr_et_m)->vr_knockdown;
		bi::sprintf (qstr::s_a_very_strong_stab_doesn, E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		return;
	}
	if ((G->vr_et_s == 10.0f) && ((w == G->world.ofs ()) || (E (w)->vr_stick_goal == 0.0f)))
	{
		G->vr_et_at = E (m)->origin;
		G->vr_em_share = 1.0f;
		qc::VR_EM_Walk (game::self (), G->vr_eh_fw * -1.0f);
		qc::VR_ET_To (11.0f);
		return;
	}
	if (G->vr_et_s == 11.0f)
	{
		G->vr_em_share = qbi::min_ (G->vr_em_share, E (p)->vr_heavy_move);
		if ((w == G->world.ofs ()) || (t > 3.0f))
		{
			qc::VR_EM_Walk (game::self (), glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: walking off, it comes out into the hand (%.2f s, holds %g)", m.classname, t, VRGetEn
			t0 = w == G->world.ofs () &&
			     ((E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * (h == qk::cVR_OffHand))) == WID_SWORD;
			bi::sprintf (qstr::s_walking_off_it_comes_out,
			             E (m)->classname.bits (),
			             t,
			             (E (p)->weapon * (h != qk::cVR_OffHand)) + (E (p)->weapon2 * float (h == qk::cVR_OffHand)));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = qbi::vlen (E (m)->origin - G->vr_et_at) < 1.0f;
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->vr_et_at);
			bi::sprintf (qstr::s_never_dragged_1f_units, E (m)->classname.bits (), F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = !E (m)->vr_knockdown &&
			     (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f);
			bi::sprintf (qstr::s_no_ragdoll_no_hold, E (m)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			t0 = G->vr_em_share < 0.400000006f;
			bi::sprintf (qstr::s_you_slowed_while_it_held, E (m)->classname.bits (), G->vr_em_share);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_Verdict ();
		}
	}
}

// vr_embed_edge_test.qc:699
float VR_EE_Frame (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Frame);
	if (G->vr_et_on == 13.0f)
	{
		if ((G->time - G->vr_et_t0) > qk::VR_ET_GIVEUP)
		{
			bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			bi::cvar_set (qstr::vr_embed, qstr::n1);
			qc::VR_EE_NextCase (game::self ());
		}
		qc::VR_EE_Step ();
		return 1.0f;
	}
	if (G->vr_et_on == 14.0f)
	{
		qc::VR_EE_Scene ();
		return 1.0f;
	}
	if (G->vr_et_on == 15.0f)
	{
		qc::VR_EE_After (game::self ());
		return 1.0f;
	}
	if (G->vr_et_on == 19.0f)
	{
		if ((G->time - G->vr_et_t0) > qk::VR_ET_GIVEUP)
		{
			bi::sprintf (qstr::timed_out_state_g, G->vr_et_s);
			qc::VR_Test_Check (0.0f, Str (QI (F (OFS_RETURN))));
			qc::VR_EE_Verdict ();
			return 1.0f;
		}
		qc::VR_EE_Heavy ();
		return 1.0f;
	}
	return 0.0f;
}

// vr_embed_edge_test.qc:737
void VR_EE_Ask (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Ask);
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	G->vr_eh_home = E (p)->origin;
	// vr_ee_offhome = VRGetEntHandPos(p, cVR_OffHand);
	G->vr_ee_offhome = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	G->vr_ee_target = G->world;
	G->vr_eh_down = 0.0f;
	G->vr_et_case = 0.0f;
	G->vr_ee_blades0 = 0.0f;
	qc::VR_ET_To (0.0f);
	if (ask == 13.0f)
	{
		qc::VR_Test_BeginFlags (qstr::embededge, qk::VR_TEST_LOUD);
		// (a blow's own chances: what's looked at is the blade's)
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		G->vr_et_on = 13.0f;
		G->vr_ee_blades0 = qc::VR_EE_Blades ();
		return;
	}
	if ((ask == 14.0f) || (ask == 16.0f) || (ask == 17.0f))
	{
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		if (ask != 14.0f)
		{
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
		}
		G->vr_ee_mode = ask;
		G->vr_et_on = 14.0f;
		return;
	}
	if (ask == 15.0f)
	{
		qc::VR_Test_BeginFlags (qstr::embedafter, qk::VR_TEST_LOUD);
		G->vr_et_on = 15.0f;
		return;
	}
	if ((ask == 18.0f) || (ask == 20.0f))
	{
		qc::VR_Test_BeginFlags (qstr::embedlevel, qk::VR_TEST_LOUD);
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		float wid = E (p)->weapon + (E (p)->weapon2 * 0.0f);
		// bprint(sprintf("embedlevel: main hand holds %g (%s), kind %g, sword %g; thrown weapons in this level: %g\n", wid, wid == WID_SWORD ? "the sword" : "not the swor
		int ternary = wid == WID_SWORD ? qstr::the_sword.id () : qstr::not_the_sword.id ();
		float ternary_77503 = I (616) ? E (p)->vr_hold_kind_off : E (p)->vr_hold_kind_main;
		bi::find (G->world, fld::classname, qstr::thrown_weapon);
		bi::bprint (bi::sprintf (qstr::embedlevel_main_hand_holds_g_s,
		                         wid,
		                         ternary,
		                         ternary_77503,
		                         13.0f,
		                         float (I (OFS_RETURN) != G->world.ofs ())));
		if (ask == 18.0f)
		{
			// VR_Test_Check(wid == WID_SWORD && VR_Hand_Free(p, cVR_MainHand, VR_HANDFREE_LOCKED) && !VR_Hand_HeldOff(p, cVR_MainHand), "a blade held as the level ended: in t
			qc::VR_Test_Check (float (wid == WID_SWORD &&
			                          qc::VR_Hand_Free (Ent (p), qk::cVR_MainHand, qk::VR_HANDFREE_LOCKED) &&
			                          !qc::VR_Hand_HeldOff (Ent (p), qk::cVR_MainHand)),
			                   qstr::a_blade_held_as_the_level);
		}
		qc::VR_Test_Verdict ();
		return;
	}
	if (ask == 19.0f)
	{
		qc::VR_Test_BeginFlags (qstr::embedheavy, qk::VR_TEST_LOUD);
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		G->vr_et_on = 19.0f;
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
