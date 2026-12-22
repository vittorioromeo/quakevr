// vr_embed_edge_test.cpp -- the game code of QuakeC's vr_embed_edge_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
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

#ifdef QVR_TESTS

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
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
	float n;
	int e;
	// float n = 0;
	n = 0.0f;
	// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
	e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// n = n + 1;
		n = n + 1.0f;
		// }
		e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
	}
	// return n;
	return n;
}

// vr_embed_edge_test.qc:29
void VR_EE_Verdict ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Verdict);
	// localcmd("vr_mock_hand_to_absolute 0\nvr_slowmo 1\n");
	bi::localcmd (qstr::vr_mock_hand_to_absolute_0);
	// cvar_set("vr_embed", "1");
	bi::cvar_set (qstr::vr_embed, qstr::n1);
	// vr_et_on = 0;
	G->vr_et_on = 0.0f;
	// VR_Test_Verdict();
	qc::VR_Test_Verdict ();
	// };
}

// vr_embed_edge_test.qc:37
void VR_EE_NextCase (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_NextCase);
	float ternary, t0;
	int w;
	// localcmd(sprintf("-grabmain\n-graboff\nvr_mock_hand_aim main off\nvr_mock_hand_glide 0\nvr_slowmo 1\nvr_mock_hand_to off %v\nvr_mock_walk_to off\nvr_mock_stick
	bi::localcmd (bi::sprintf (qstr::grabmain_nl_graboff_nl_vr_mock, G->vr_ee_offhome));
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (self).ofs ();
	// if(w != world)
	if (w != G->world.ofs ())
	{
		// VR_Embed_DropHands(w, "test");
		qc::VR_Embed_DropHands (Ent (w), qstr::test);
	}
	// VRSetHandEmpty(self, cVR_MainHand);
	qc::VRSetHandEmpty (self, G->TRUE_);
	// VRSetHandEmpty(self, cVR_OffHand);
	qc::VRSetHandEmpty (self, G->cVR_OffHand);
	// vr_eh_down = 0;
	G->vr_eh_down = 0.0f;
	// vr_ee_target = world;
	G->vr_ee_target = G->world;
	// vr_et_v = 0;
	G->vr_et_v = 0.0f;
	// vr_et_v2 = 0;
	G->vr_et_v2 = 0.0f;
	// localcmd("tune vr_embed_stagger_sword 0.6\n");
	bi::localcmd (qstr::tune_vr_embed_stagger_sword_0);
	// if(vr_ee_m2 != world)
	if (G->vr_ee_m2 != G->world)
	{
		// remove(vr_ee_m2);
		bi::remove (G->vr_ee_m2);
		// vr_ee_m2 = world;
		G->vr_ee_m2 = G->world;
	}
	// VR_EH_ClearGibs();
	qc::VR_EH_ClearGibs ();
	// VR_ET_NextCase();
	qc::VR_ET_NextCase ();
	// vr_ee_blades0 = vr_et_on == 13 ? VR_EE_Blades() : 0;
	if (G->vr_et_on == 13.0f)
	{
		t0 = qc::VR_EE_Blades ();
		ternary = t0;
	}
	else
	{
		ternary = 0.0f;
	}
	G->vr_ee_blades0 = ternary;
	// };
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
	float t0, t1;
	// (its grunt in front of the headset: in VR .angles is the main hand's aim, wherever the last case left it, and a stab
	// to the side or behind misses more often)
	if (G->vr_et_s == 0.0f)
		G->self.set (&qfields::angles, glm::vec3 (0.0f, G->self->v_viewangle.y, 0.0f));
	if (G->vr_et_s == 3.0f && (G->vr_et_case == 8.0f || G->vr_et_case == 9.0f))
	{
		// (the hand drawn back waits here for a moment: a staggering or falling body has moved on meanwhile, and the
		// thrust went by it. The thrust is VR_EH_Blow's own: 10 units past the target.)
		const Ent b = qc::VR_Blow (G->self, G->TRUE_);
		const glm::vec3 line = b->mh_far - b->mh_grip;
		const glm::vec3 end = qc::VR_EH_Target (G->vr_et_m) - line + (G->vr_eh_fw * 10.0f);
		if (const glm::vec3 moved = end - G->vr_eh_end; qbi::vlen (moved) > 0.5f)
		{
			G->vr_eh_end = end;
			G->vr_eh_start = G->vr_eh_start + moved;
			qc::VR_EH_HandTo (G->vr_eh_start, 0.0f);
		}
	}
	// if(VR_EH_Blow(WID_SWORD, xSpeed, 0, FALSE, t))
	t0 = qc::VR_EH_Blow (13.0f, xSpeed, 0.0f, G->cVR_OffHand, t) != 0.0f;
	if (QI (t0))
	{
		// vr_et_w = VR_EH_Blade();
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
		t0 = G->vr_et_w != G->world;
		t1 = E (G->self)->weapon;
		bi::sprintf (qstr::case_g_stuck_holds_g, G->vr_et_case, t1 + (E (G->self)->weapon2 * 0.0f));
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// if(vr_et_w == world)
		if (G->vr_et_w == G->world)
		{
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
			// return;
			return;
		}
		// VR_ET_To(10);
		qc::VR_ET_To (10.0f);
	}
	// };
}

// vr_embed_edge_test.qc:79
void VR_EE_Teleport (Ent xWho, glm::vec3 xBy)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Teleport);
	int d, t, was, wasOther;
	// entity d = spawn();
	d = bi::spawn ().ofs ();
	// d.classname = "info_teleport_destination";
	Ent (d).set (&qfields::classname, qstr::info_teleport_destination);
	// d.targetname = "vr_ee_dest";
	Ent (d).set (&qfields::targetname, qstr::vr_ee_dest);
	// setorigin(d, xWho.origin + xBy);
	bi::setorigin (Ent (d), E (xWho)->origin + xBy);
	// entity t = spawn();
	t = bi::spawn ().ofs ();
	// t.classname = "trigger_teleport";
	Ent (t).set (&qfields::classname, qstr::trigger_teleport);
	// t.target = "vr_ee_dest";
	Ent (t).set (&qfields::target, qstr::vr_ee_dest);
	// entity was = self;
	was = G->self.ofs ();
	// entity wasOther = other;
	wasOther = G->other.ofs ();
	// self = t;
	G->self = Ent (t);
	// other = xWho;
	G->other = xWho;
	// teleport_touch();
	qc::teleport_touch ();
	// self = was;
	G->self = Ent (was);
	// other = wasOther;
	G->other = Ent (wasOther);
	// remove(t);
	bi::remove (Ent (t));
	// remove(d);
	bi::remove (Ent (d));
	// };
}

// vr_embed_edge_test.qc:100
void VR_EE_InHand (Ent self, Str xWhat)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_InHand);
	float t5 = F (77509); // (read before written on a path: the VM's slot)
	float h, ternary, stuck, t0, t11;
	int p;
	// entity p = self;
	p = self.ofs ();
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// VR_Test_Check(VR_EH_Blade() == world && VRGetEntWeapon(p, h) == WID_SWORD && !VR_Hand_HeldOff(p, h), sprintf("%s: in the hand (holds %g, kind %g)", xWhat, VRGet
	I (OFS_RETURN) = qc::VR_EH_Blade (self).ofs ();
	t0 = I (OFS_RETURN) == G->world.ofs ();
	if (QI (t0))
	{
		t5 = ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
	}
	t0 = (t0 && t5) && !qc::VR_Hand_HeldOff (Ent (p), h);
	t11 = (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand));
	if (h == G->cVR_OffHand)
	{
		ternary = E (p)->vr_hold_kind_off;
	}
	else
	{
		ternary = E (p)->vr_hold_kind_main;
	}
	bi::sprintf (qstr::s_in_the_hand_holds_g, xWhat, t11, ternary);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// float stuck = VR_EE_Blades() - vr_ee_blades0;
	F (OFS_RETURN) = qc::VR_EE_Blades ();
	stuck = F (OFS_RETURN) - G->vr_ee_blades0;
	// VR_Test_Check(stuck <= 0, sprintf("%s: no blade left behind (%g, %g before)", xWhat, stuck, vr_ee_blades0));
	t0 = stuck <= 0.0f;
	bi::sprintf (qstr::s_no_blade_left_behind_g, xWhat, stuck, G->vr_ee_blades0);
	qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
	// };
}

// vr_embed_edge_test.qc:112
void VR_EE_Step ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Step);
	float t1 = F (77550); // (read before written on a path: the VM's slot)
	float t2 = F (77551); // (read before written on a path: the VM's slot)
	float t7 = F (77556); // (read before written on a path: the VM's slot)
	float t19 = F (77592); // (read before written on a path: the VM's slot)
	float t20 = F (84942); // (read before written on a path: the VM's slot)
	float t, h, off, c, ternary, keeper, ternary_77522, first, ternary_77524, wasS, ternary_77532, ternary_77534,
	    ternary_77535, t0, t10, t17, t18;
	int p, w, m, who, ternary_77508, ternary_77515, seeker, was_77517, found, was2, found2, ternary_77533, ternary_77536;
	glm::vec3 was, ternary_77512, lineN, lineM, v4, v9, v10;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float off = cVR_OffHand;
	off = 0.0f;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// float c = vr_et_case;
	c = G->vr_et_case;
	// if(m != world && m.health > 0 && c != 8 && c != 9 && c != 12 && !m.vr_knockdown)
	t0 = m != G->world.ofs () && E (m)->health > 0.0f;
	t0 = t0 && (c != 8.0f);
	t0 = t0 && (c != 9.0f);
	t1 = c != 12.0f;
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !E (m)->vr_knockdown;
	}
	if (t0 && t1)
	{
		// m.nextthink = time + 0.5;
		t1 = QF (QCPP_ADDRESS (m, fld::nextthink, 299498));
		QCPP_STOREP (QI (t1), QI (G->time + 0.5f));
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if(c == 0)
	if (c == 0.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// cvar_set("vr_embed", "0");
			bi::cvar_set (qstr::vr_embed, qstr::n0);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 1))
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t1 = (w == G->world.ofs ()) || (t > 1.0f);
		}
		if (t0 && t1)
		{
			// VR_EE_InHand("vr_embed off during a hold");
			qc::VR_EE_InHand (game::self (), qstr::vr_embed_off_during_a_hold);
			// cvar_set("vr_embed", "1");
			bi::cvar_set (qstr::vr_embed, qstr::n1);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 1 || c == 2)
	t1 = c == 2.0f;
	if ((c == 1.0f) || t1)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(c == 1 ? 4 : 6, t);
			if (c == 1.0f)
			{
				ternary = 4.0f;
			}
			else
			{
				ternary = 6.0f;
			}
			qc::VR_EE_Stab (ternary, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// entity who = c == 1 ? m : p;
			if (c == 1.0f)
			{
				ternary_77508 = m;
			}
			else
			{
				ternary_77508 = p;
			}
			who = ternary_77508;
			// vector was = who.origin;
			was = E (who)->origin;
			// VR_EE_Teleport(who, c == 1 ? v_forward * 300 : v_forward * -300);
			if (c == 1.0f)
			{
				ternary_77512 = G->v_forward * 300.0f;
			}
			else
			{
				ternary_77512 = G->v_forward * -300.0f;
			}
			qc::VR_EE_Teleport (Ent (who), ternary_77512);
			// VR_Test_Check(vlen(who.origin - was) > 250, sprintf("case %g: it went through the teleporter (%.0f units; solid %g, health %g)", c, vlen(who.origin - was), who.
			t0 = qbi::vlen (E (who)->origin - was) > 250.0f;
			F (OFS_RETURN) = qbi::vlen (E (who)->origin - was);
			bi::sprintf (qstr::case_g_it_went_through_the, c, F (OFS_RETURN), E (who)->solid, E (who)->health);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 2))
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t1 = (w == G->world.ofs ()) || (t > 2.0f);
		}
		if (t0 && t1)
		{
			// VR_EE_InHand(c == 1 ? "the body teleported" : "the holder teleported");
			if (c == 1.0f)
			{
				ternary_77515 = qstr::the_body_teleported.id ();
			}
			else
			{
				ternary_77515 = qstr::the_holder_teleported.id ();
			}
			qc::VR_EE_InHand (game::self (), Str (ternary_77515));
			// VR_Test_Check(ragdolltug(m, p, h, 1) < 0, "no spring left on it");
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   qstr::no_spring_left_on_it);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 3)
	if (c == 3.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t1 = !(((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (h != G->cVR_OffHand)) +
			       ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)));
		}
		t0 = t0 && t1;
		if (t0 && (t > 0.100000001f))
		{
			// vr_et_v = vlen(vr_et_w.origin - m.origin);
			G->vr_et_v = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			// makevectors('0 1 0' * p.angles_y);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (p)->angles.y);
			// VR_EE_Teleport(m, v_right * 200);
			qc::VR_EE_Teleport (Ent (m), G->v_right * 200.0f);
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.3)
		if ((G->vr_et_s == 12.0f) && (t > 0.300000012f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && fabs(vlen(vr_et_w.origin - m.origin) - vr_et_v) < 16, sprintf("left in a body: it goes with it (%.1f from it, wa
			t0 = qc::VR_AxeStick_InMonster (G->vr_et_w);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = qbi::fabs (qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin) - G->vr_et_v) < 16.0f;
			}
			t0 = t0 && t1;
			F (OFS_RETURN) = qbi::vlen (E (G->vr_et_w)->origin - E (m)->origin);
			bi::sprintf (qstr::left_in_a_body_it_goes, F (OFS_RETURN), G->vr_et_v);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 4)
	if (c == 4.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// vr_ee_m2 = VR_ART_SpawnKind(p, 40, 0, 70); // (empty handed: it looks for a weapon)
			G->vr_ee_m2 = qc::VR_ART_SpawnKind (Ent (p), 40.0f, 0.0f, 70.0f);
			// vr_ee_m2.enemy = world;
			G->vr_ee_m2.set (&qfields::enemy, G->world);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.1)
		if ((G->vr_et_s == 11.0f) && (t > 0.100000001f))
		{
			// entity seeker = vr_ee_m2;
			seeker = G->vr_ee_m2.ofs ();
			// seeker.nextthink = time + 1;
			Ent (seeker).set (&qfields::nextthink, G->time + 1.0f);
			// entity was = self;
			was_77517 = G->self.ofs ();
			// self = seeker;
			G->self = Ent (seeker);
			// entity found = VR_AG_FindWeapon();
			found = qc::VR_AG_FindWeapon ().ofs ();
			// self = was;
			G->self = Ent (was_77517);
			// VR_Test_Check(found != vr_et_w, sprintf("an armed enemy doesn't look for one held (found %s)", found.classname));
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (qstr::an_armed_enemy_doesn_t_look, E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!VR_EnemyWeapons_Counted(vr_et_w), "the drop cap doesn't count one held");
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)), qstr::the_drop_cap_doesn_t_count);
			// VR_Embed_DropHands(vr_et_w, "test");
			qc::VR_Embed_DropHands (G->vr_et_w, qstr::test);
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// self = seeker;
			G->self = Ent (seeker);
			// found = VR_AG_FindWeapon();
			found = qc::VR_AG_FindWeapon ().ofs ();
			// self = was;
			G->self = Ent (was_77517);
			// VR_Test_Check(found != vr_et_w, sprintf("nor for one left (found %s)", found.classname));
			t0 = found != G->vr_et_w.ofs ();
			bi::sprintf (qstr::nor_for_one_left_found_s, E (found)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!VR_EnemyWeapons_Counted(vr_et_w), "the drop cap doesn't count one left");
			qc::VR_Test_Check (float (!qc::VR_EnemyWeapons_Counted (G->vr_et_w)), qstr::the_drop_cap_doesn_t_count_2);
			// vr_et_w2 = CreateThrownWeapon(p, WID_SWORD, 0, WeaponInst_New(0), seeker.origin + '12 0 0', '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
			I (OFS_RETURN) = qc::WeaponInst_New (0.0f).ofs ();
			F (54559) = G->cVR_OffHand;
			F (54562) = G->cVR_OffHand;
			F (54605) = 0.0f;
			G->vr_et_w2 = Ent (
			    QCALLI (qc::CreateThrownWeapon,
			            p,
			            13.0f,
			            0.0f,
			            F (OFS_RETURN),
			            E (seeker)->origin + glm::vec3 (12.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f),
			            glm::vec3 (0.0f, 0.0f, 0.0f)));
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.6)
		if ((G->vr_et_s == 12.0f) && (t > 0.600000024f))
		{
			// entity was2 = self;
			was2 = G->self.ofs ();
			// vr_ee_m2.nextthink = time + 1;
			G->vr_ee_m2.set (&qfields::nextthink, G->time + 1.0f);
			// self = vr_ee_m2;
			G->self = G->vr_ee_m2;
			// entity found2 = VR_AG_FindWeapon();
			found2 = qc::VR_AG_FindWeapon ().ofs ();
			// self = was2;
			G->self = Ent (was2);
			// VR_Test_Check(found2 == vr_et_w2, sprintf("the control: one lying at its feet it does (found %s, %g)", found2.classname, vr_et_w2.weapon));
			t0 = found2 == G->vr_et_w2.ofs ();
			bi::sprintf (qstr::the_control_one_lying_at_its, E (found2)->classname.bits (), E (G->vr_et_w2)->weapon);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 5)
	if (c == 5.0f)
	{
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && !VR_HandGrabUtil_IsHandGrabbing(p, h) && t > 0.1)
		t0 = G->vr_et_s == 11.0f;
		if (QI (t0))
		{
			t2 = (float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_);
			t7 = E (p)->vrbits0;
			t1 = !(((!(!t2)) * (h != G->cVR_OffHand)) +
			       ((!(!(float)((int)t7 & (int)G->VR_ATT_DAGGER_))) * (h == G->cVR_OffHand)));
		}
		t0 = t0 && t1;
		if (t0 && (t > 0.100000001f))
		{
			// m.health = 1;
			Ent (m).set (&qfields::health, 1.0f);
			// T_Damage(m, p, p, 2);
			qc::T_Damage (Ent (m), Ent (p), Ent (p), 2.0f);
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 1)
		t1 = t > 1.0f;
		if ((G->vr_et_s == 12.0f) && t1)
		{
			// VR_Test_Check(m.health <= 0 && VR_AxeStick_InMonster(vr_et_w), sprintf("it stays in the corpse (health %g, kind %g)", m.health, vr_et_w.vr_stick_kind));
			t0 = E (m)->health <= 0.0f && qc::VR_AxeStick_InMonster (G->vr_et_w);
			bi::sprintf (qstr::it_stays_in_the_corpse_health, E (m)->health, E (G->vr_et_w)->vr_stick_kind);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// remove(m); // (what fading out and every other going comes to: SUB_Remove, the arena's)
			bi::remove (Ent (m));
			// vr_et_m = world;
			G->vr_et_m = G->world;
			// VR_ET_To(13);
			qc::VR_ET_To (13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && (vr_et_w.flags & FL_ONGROUND || t > 3))
		t0 = G->vr_et_s == 13.0f;
		if (QI (t0))
		{
			t1 = (float)((int)E (G->vr_et_w)->flags & (int)G->FL_ONGROUND_);
			t2 = t > 3.0f;
			t1 = t1 || t2;
		}
		if (t0 && t1)
		{
			// VR_Test_Check(vr_et_w.classname == "thrown_weapon" && vr_et_w.vr_stick_kind == AXESTICK_OUT && vr_et_w.weapon == WID_SWORD, sprintf("the body gone: it falls, a
			t0 = QCPP_SEQ (E (G->vr_et_w)->classname, qstr::thrown_weapon);
			if (QI (t0))
			{
				t1 = E (G->vr_et_w)->vr_stick_kind == G->MGH_HORDE_SQUAD_CAT_ERROR_;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = E (G->vr_et_w)->weapon == 13.0f;
			}
			t0 = t0 && t1;
			bi::sprintf (qstr::the_body_gone_it_falls_a,
			             E (G->vr_et_w)->vr_stick_kind,
			             (float)((int)E (G->vr_et_w)->flags & (int)G->FL_ONGROUND_));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!VR_AxeStick_Kept(vr_et_w), "lying there, as any weapon");
			qc::VR_Test_Check (float (!qc::VR_AxeStick_Kept (G->vr_et_w)), qstr::lying_there_as_any_weapon);
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// vr_eh_end = vr_et_w.origin;
			G->vr_eh_end = E (G->vr_et_w)->origin;
			// VR_EH_HandTo(vr_eh_end, 0);
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			// VR_ET_To(14);
			qc::VR_ET_To (14.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 14 && t > 0.1 && vlen(VRGetHandPos(h) - vr_et_w.origin) > 2 && vr_et_v2 < 10)
		t0 = (G->vr_et_s == 14.0f) && (t > 0.100000001f);
		if (QI (t0))
		{
			v4 = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			     (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			t2 = qbi::vlen (v4 - E (G->vr_et_w)->origin) > 2.0f;
		}
		t0 = t0 && t2;
		if (t0 && (G->vr_et_v2 < 10.0f))
		{
			// vr_eh_end = vr_eh_end + vr_et_w.origin - VRGetHandPos(h);
			G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
			               ((E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			                (E (G->self)->offhandpos * float (h == G->cVR_OffHand)));
			// VR_EH_HandTo(vr_eh_end, 0);
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			// vr_et_v2 = vr_et_v2 + 1;
			G->vr_et_v2 = G->vr_et_v2 + 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// else if(vr_et_s == 14 && t > 0.1)
		if ((G->vr_et_s == 14.0f) && (t > 0.100000001f))
		{
			// localcmd("+grabmain\n");
			bi::localcmd (qstr::grabmain_nl_2);
			// VR_ET_To(15);
			qc::VR_ET_To (15.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 15 && (VRGetEntWeapon(p, h) == WID_SWORD || t > 0.5))
		t2 = G->vr_et_s == 15.0f;
		if (QI (t2))
		{
			t7 = ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			t7 = t7 || (t > 0.5f);
		}
		if (t2 && t7)
		{
			// VR_Test_Check(VRGetEntWeapon(p, h) == WID_SWORD, sprintf("a grip on it takes it (holds %g, %.1f from it)", VRGetEntWeapon(p, h), vlen(VRGetHandPos(h) - vr_et_w.
			t10 = ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			t17 = (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand));
			v10 = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			      (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
			bi::sprintf (qstr::a_grip_on_it_takes_it, t17, F (OFS_RETURN));
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 6 || c == 7)
	if ((c == 6.0f) || (c == 7.0f))
	{
		// float keeper = c == 6 ? off : h; // (the hand that stays on longer)
		if (c == 6.0f)
		{
			ternary_77522 = off;
		}
		else
		{
			ternary_77522 = h;
		}
		keeper = ternary_77522;
		// float first = c == 6 ? h : off;
		if (c == 6.0f)
		{
			ternary_77524 = h;
		}
		else
		{
			ternary_77524 = off;
		}
		first = ternary_77524;
		// if(vr_et_s == 3 && vr_et_v2 != -1)
		if ((G->vr_et_s == 3.0f) && (G->vr_et_v2 != -1.0f))
		{
			// vector lineN = normalize(VR_Blow(h).mh_far - VR_Blow(h).mh_grip);
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			v10 = E (qc::VR_Blow (game::self (), h))->mh_grip;
			lineN = qbi::normalize (v9 - v10);
			// localcmd(sprintf("vr_mock_hand_glide 0\nvr_mock_hand_to off %v\n+graboff\n", vr_eh_start + lineN * 12));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_glide_0_nl, G->vr_eh_start + (lineN * 12.0f)));
			// vr_et_v2 = -1;
			G->vr_et_v2 = -1.0f;
			// vr_et_t0 = time; // (time for the grip to close)
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// if(vr_et_s == 3 && t < 0.3)
		if ((G->vr_et_s == 3.0f) && (t < 0.300000012f))
		{
			// return;
			return;
		}
		// float wasS = vr_et_s;
		wasS = G->vr_et_s;
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// if(wasS == 3 && vr_et_s == 4)
			if (!((wasS == 3.0f) && (G->vr_et_s == 4.0f)))
			{
				return;
			}
			// vector lineM = normalize(VR_Blow(h).mh_far - VR_Blow(h).mh_grip);
			v9 = E (qc::VR_Blow (game::self (), h))->mh_far;
			v10 = E (qc::VR_Blow (game::self (), h))->mh_grip;
			lineM = qbi::normalize (v9 - v10);
			// bprint(sprintf("embededge: two hands: aiming %g, the other's grip %g\n", VRGet2HAiming(p), weaponanygrip(p, off)));
			t18 = !(!(float)((int)E (p)->vrbits0 & (int)G->FL_MONSTER_));
			bi::bprint (bi::sprintf (qstr::embededge_two_hands_aiming_g_the, t18, bi::weaponanygrip (Ent (p), off)));
			// localcmd(sprintf("vr_mock_hand_to off %v\n", vr_eh_end + lineM * 12));
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, G->vr_eh_end + (lineM * 12.0f)));
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0 && t > 0.2)
		t18 = G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f;
		t19 = t > 0.200000003f;
		if (t18 && t19)
		{
			// VR_Test_Check(vr_et_w.vr_hold_hands == 3 && vr_et_w.vr_hold_handle == 2, sprintf("a two-handed stab: both on it, the main by its handle (hands %g, handle %g)",
			t18 = E (G->vr_et_w)->vr_hold_hands == 3.0f && E (G->vr_et_w)->vr_hold_handle == 2.0f;
			bi::sprintf (qstr::a_two_handed_stab_both_on, E (G->vr_et_w)->vr_hold_hands, E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(VR_Hand_Kind(p, off) == VR_HOLD_EMBED && VR_Hand_HeldOff(p, off), "the other hand is held off too");
			if (off == G->cVR_OffHand)
			{
				ternary_77532 = E (p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77532 = E (p)->vr_hold_kind_main;
			}
			t18 = ternary_77532 == G->IID_WETSUIT_;
			if (QI (t18))
			{
				F (OFS_RETURN) = qc::VR_Hand_HeldOff (Ent (p), off);
			}
			qc::VR_Test_Check (float (t18 && F (OFS_RETURN)), qstr::the_other_hand_is_held_off);
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0 && ragdolltug(m, p, off, 1) < 0, sprintf("one spring, on the handle's hand (%g, %g)", ragdolltug(m, p, h, 1), ragdollt
			t18 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			t19 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), off, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::one_spring_on_the_handle_s, t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// localcmd(first == h ? "-grabmain\n" : "-graboff\n");
			if (first == h)
			{
				ternary_77533 = qstr::grabmain_nl.id ();
			}
			else
			{
				ternary_77533 = qstr::graboff_nl.id ();
			}
			bi::localcmd (Str (ternary_77533));
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && !VR_HandGrabUtil_IsHandGrabbing(p, first) && t > 0.15)
		t18 = G->vr_et_s == 11.0f &&
		      !(((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (first != G->cVR_OffHand)) +
		        ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (first == G->cVR_OffHand)));
		t19 = t > 0.150000006f;
		if (t18 && t19)
		{
			// VR_Test_Check(VR_Hand_Free(p, first, 0) && VR_Hand_Kind(p, keeper) == VR_HOLD_EMBED && VR_Embed_Held(vr_et_w), "one opens: the other holds on");
			t18 = qc::VR_Hand_Free (Ent (p), first, 0.0f);
			t19 = t18 != 0.0f;
			if (QI (t19))
			{
				if (keeper == G->cVR_OffHand)
				{
					ternary_77534 = E (p)->vr_hold_kind_off;
				}
				else
				{
					ternary_77534 = E (p)->vr_hold_kind_main;
				}
				t19 = ternary_77534 == G->IID_WETSUIT_;
			}
			t18 = t18 && t19;
			if (QI (t18))
			{
				F (OFS_RETURN) = qc::VR_Embed_Held (G->vr_et_w);
			}
			qc::VR_Test_Check (float (t18 && F (OFS_RETURN)), qstr::one_opens_the_other_holds_on);
			// VR_Test_Check(vr_et_w.vr_hold_handle == (keeper == h ? 2 : 1), sprintf("the handle's the hand left (%g)", vr_et_w.vr_hold_handle));
			t18 = E (G->vr_et_w)->vr_hold_handle;
			t19 = keeper == h;
			if (QI (t19))
			{
				ternary_77535 = 2.0f;
			}
			else
			{
				ternary_77535 = 1.0f;
			}
			t18 = t18 == ternary_77535;
			bi::sprintf (qstr::the_handle_s_the_hand_left, E (G->vr_et_w)->vr_hold_handle);
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(ragdolltug(m, p, keeper, 1) >= 0 && ragdolltug(m, p, first, 1) < 0, sprintf("the spring goes with it (%g, %g)", ragdolltug(m, p, keeper, 1), ragdo
			t18 = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f &&
			      qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			t19 = F (OFS_RETURN);
			F (OFS_RETURN) = qc::ragdolltug (Ent (m), Ent (p), first, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::the_spring_goes_with_it_g, t19, F (OFS_RETURN));
			qc::VR_Test_Check (t18, Str (QI (F (OFS_RETURN))));
			// localcmd(keeper == h ? "-grabmain\n" : "-graboff\n");
			if (keeper == h)
			{
				ternary_77536 = qstr::grabmain_nl.id ();
			}
			else
			{
				ternary_77536 = qstr::graboff_nl.id ();
			}
			bi::localcmd (Str (ternary_77536));
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && !VR_HandGrabUtil_IsHandGrabbing(p, keeper) && t > 0.15)
		t18 = G->vr_et_s == 12.0f;
		if (QI (t18))
		{
			t19 = !(((!(!(float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_))) * (keeper != G->cVR_OffHand)) +
			        ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (keeper == G->cVR_OffHand)));
		}
		t18 = t18 && t19;
		if (t18 && (t > 0.150000006f))
		{
			// VR_Test_Check(VR_AxeStick_InMonster(vr_et_w) && !VR_Embed_Held(vr_et_w) && VR_Hand_Free(p, keeper, 0), "both open: it stays");
			t18 = qc::VR_AxeStick_InMonster (G->vr_et_w);
			t19 = t18 != 0.0f;
			if (QI (t19))
			{
				t19 = !qc::VR_Embed_Held (G->vr_et_w);
			}
			t18 = t18 && t19;
			if (QI (t18))
			{
				F (OFS_RETURN) = qc::VR_Hand_Free (Ent (p), keeper, 0.0f);
			}
			qc::VR_Test_Check (float (t18 && F (OFS_RETURN)), qstr::both_open_it_stays);
			// VR_Test_Check(ragdolltug(m, p, keeper, 1) < 0, "no spring");
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), keeper, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) <
			                          0.0f),
			                   qstr::no_spring);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 8)
	if (c == 8.0f)
	{
		// if(vr_et_s == 0 && !vr_et_v)
		t19 = !G->vr_et_v;
		if ((G->vr_et_s == 0.0f) && t19)
		{
			// vr_et_m = VR_ET_Grunt(54);
			G->vr_et_m = qc::VR_ET_Grunt (54.0f);
			// vr_et_v = 1;
			G->vr_et_v = 1.0f;
			// return;
			return;
		}
		// if(vr_et_s == 0 && m.health > 0 && !m.vr_knockdown)
		t18 = G->vr_et_s == 0.0f;
		if (QI (t18))
		{
			t19 = E (m)->health > 0.0f;
		}
		if ((t18 && t19) && !E (m)->vr_knockdown)
		{
			// VR_Test_Check(VR_Knockdown_Start(m), "knocked down");
			qc::VR_Test_Check (qc::VR_Knockdown_Start (Ent (m)), qstr::knocked_down);
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// return;
			return;
		}
		// if(vr_et_s == 0 && t > 0.7)
		if ((G->vr_et_s == 0.0f) && (t > 0.699999988f))
		{
			// vr_et_v = 0;
			G->vr_et_v = 0.0f;
			// vr_eh_down = 1.2;
			G->vr_eh_down = 1.20000005f;
			// vr_ee_target = m;
			G->vr_ee_target = Ent (m);
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// localcmd("+grabmain\n");
			bi::localcmd (qstr::grabmain_nl_2);
			// return;
			return;
		}
		// if(vr_et_s > 0 && vr_et_s < 10)
		t19 = G->vr_et_s < 10.0f;
		if ((G->vr_et_s > 0.0f) && t19)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
		{
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0, "a body knocked down: held by the limb it's in");
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   qstr::a_body_knocked_down_held_by);
			// VR_Test_Check(VR_EH_Blade() == vr_et_w, "held");
			I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
			qc::VR_Test_Check (float (I (OFS_RETURN) == G->vr_et_w.ofs ()), qstr::held);
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * 50, 1.6);
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 50.0f), 1.60000002f);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 4))
		t19 = G->vr_et_s == 11.0f;
		if (QI (t19))
		{
			t20 = (w == G->world.ofs ()) || (t > 4.0f);
		}
		if (t19 && t20)
		{
			// VR_EE_InHand("pulled out of a knocked down body");
			qc::VR_EE_InHand (game::self (), qstr::pulled_out_of_a_knocked_down);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 9)
	if (c == 9.0f)
	{
		// if(vr_et_s == 0 && !vr_et_v)
		t20 = !G->vr_et_v;
		if ((G->vr_et_s == 0.0f) && t20)
		{
			// localcmd("tune vr_embed_stagger_sword 4\n");
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
			// vr_et_v = 1;
			G->vr_et_v = 1.0f;
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6.5, t);
			qc::VR_EE_Stab (6.5f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0 && vr_et_v == 2)
		t19 = G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f;
		t20 = G->vr_et_v == 2.0f;
		if (t19 && t20)
		{
			// VR_Test_Check(m.vr_knockdown && VR_EH_Blade() == vr_et_w, sprintf("stabbed again while it staggers: held (down %g)", m.vr_knockdown));
			t19 = E (m)->vr_knockdown;
			t20 = t19 != 0.0f;
			if (QI (t20))
			{
				I (OFS_RETURN) = qc::VR_EH_Blade (game::self ()).ofs ();
				t20 = I (OFS_RETURN) == G->vr_et_w.ofs ();
			}
			t19 = t19 && t20;
			bi::sprintf (qstr::stabbed_again_while_it_staggers_held, E (m)->vr_knockdown);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(ragdolltug(m, p, h, 1) >= 0, "the spring on it");
			qc::VR_Test_Check (float (qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >=
			                          0.0f),
			                   qstr::the_spring_on_it);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t19 = G->vr_et_s == 10.0f;
		if (QI (t19))
		{
			t20 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t19 && t20)
		{
			// VR_Test_Check(m.vr_knockdown && m.vr_kd_stagger, sprintf("a real stab: staggering (%g, %g)", m.vr_knockdown, m.vr_kd_stagger));
			t19 = E (m)->vr_knockdown;
			t19 = t19 && E (m)->vr_kd_stagger;
			bi::sprintf (qstr::a_real_stab_staggering_g_g, E (m)->vr_knockdown, E (m)->vr_kd_stagger);
			qc::VR_Test_Check (t19, Str (QI (F (OFS_RETURN))));
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * 44, 0.8);
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 44.0f), 0.800000012f);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && (w == world || t > 2))
		if (G->vr_et_s == 11.0f && ((w == G->world.ofs ()) || (t > 2.0f)))
		{
			// VR_EE_InHand("out of a staggering body");
			qc::VR_EE_InHand (game::self (), qstr::out_of_a_staggering_body);
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.05)
		if ((G->vr_et_s == 12.0f) && (t > 0.0500000007f))
		{
			// vr_ee_target = m;
			G->vr_ee_target = Ent (m);
			// vr_eh_down = 0;
			G->vr_eh_down = 0.0f;
			// vr_et_s = 1;
			G->vr_et_s = 1.0f;
			// vr_et_t0 = time;
			G->vr_et_t0 = G->time;
			// vr_et_v = 2;
			G->vr_et_v = 2.0f;
		}
		// return;
		return;
	}
	// VR_EE_Rest();
	qc::VR_EE_Rest ();
	// };
}

// vr_embed_edge_test.qc:439
void VR_EE_Rest ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Rest);
	float t9 = F (77520); // (read before written on a path: the VM's slot)
	float t10 = F (77521); // (read before written on a path: the VM's slot)
	float t, h, off, c, ternary, ternary_77508, ternary_77510, t0, t1, t11;
	int p, w, m, ternary_77507, ternary_77509;
	glm::vec3 v0;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float off = cVR_OffHand;
	off = 0.0f;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// float c = vr_et_case;
	c = G->vr_et_case;
	// if(c == 10 || c == 11)
	if ((c == 10.0f) || (c == 11.0f))
	{
		// if(vr_et_s == 0 && c == 11)
		t1 = c == 11.0f;
		if ((G->vr_et_s == 0.0f) && t1)
		{
			// localcmd("tune vr_embed_stagger_sword 4\n");
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(c == 11 ? 6.5 : 4.2, t);
			if (c == 11.0f)
			{
				ternary = 6.5f;
			}
			else
			{
				ternary = 4.19999981f;
			}
			qc::VR_EE_Stab (ternary, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
		t0 = G->vr_et_s == 10.0f;
		if (QI (t0))
		{
			t1 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		if (t0 && t1)
		{
			// VR_Test_Check(c == 10 ? !m.vr_knockdown : m.vr_knockdown, sprintf("standing or staggering as the case asks (%g)", m.vr_knockdown));
			if (c == 10.0f)
			{
				ternary_77507 = QI (!E (m)->vr_knockdown);
			}
			else
			{
				ternary_77507 = QI (E (m)->vr_knockdown);
			}
			bi::sprintf (qstr::standing_or_staggering_as_the_case, E (m)->vr_knockdown);
			qc::VR_Test_Check (QF (ternary_77507), Str (QI (F (OFS_RETURN))));
			// localcmd(sprintf("vr_mock_hand_to off %v\n", VR_ET_Chest(m) + '0 0 10'));
			v0 = qc::VR_ET_Chest (Ent (m)) + glm::vec3 (0.0f, 0.0f, 10.0f);
			bi::localcmd (bi::sprintf (qstr::vr_mock_hand_to_off_v, v0));
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.15)
		if ((G->vr_et_s == 11.0f) && (t > 0.150000006f))
		{
			// localcmd("+graboff\n");
			bi::localcmd (qstr::graboff_nl_2);
			// VR_ET_To(12);
			qc::VR_ET_To (12.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 12 && t > 0.4)
		if ((G->vr_et_s == 12.0f) && (t > 0.400000006f))
		{
			// bprint(sprintf("embededge: case %g: the other hand's fist on it: its kind %g (foe %g, ragdoll %g), the blade %s, body down %g\n", c, VR_Hand_Kind(p, off), VR_HO
			if (off == G->cVR_OffHand)
			{
				ternary_77508 = E (p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77508 = E (p)->vr_hold_kind_main;
				// w == world ? "not held" : "held", m.vr_knockdown));
			}
			if (w == G->world.ofs ())
			{
				ternary_77509 = qstr::not_held.id ();
			}
			else
			{
				ternary_77509 = qstr::held.id ();
			}
			bi::bprint (bi::sprintf (qstr::embededge_case_g_the_other_hand,
			                         c,
			                         ternary_77508,
			                         G->QVR_HS_RIGHT_HIP_HOLSTER_,
			                         G->VR_ATT_DAGGER_,
			                         ternary_77509,
			                         E (m)->vr_knockdown));
			// VR_Test_Check(w == vr_et_w || VRGetEntWeapon(p, h) == WID_SWORD, sprintf("the blade held still, or in the hand (holds %g)", VRGetEntWeapon(p, h)));
			t0 = w == G->vr_et_w.ofs () ||
			     ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			bi::sprintf (qstr::the_blade_held_still_or_in,
			             (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand)));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// localcmd("-graboff\n");
			bi::localcmd (qstr::graboff_nl);
			// VR_ET_To(13);
			qc::VR_ET_To (13.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 13 && !VR_HandGrabUtil_IsHandGrabbing(p, off) && t > 0.15)
		t0 = G->vr_et_s == 13.0f;
		if (QI (t0))
		{
			t10 = (float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_);
			t9 = !(((!(!t10)) * (off != G->cVR_OffHand)) +
			       ((!(!(float)((int)E (p)->vrbits0 & (int)G->VR_ATT_DAGGER_))) * (off == G->cVR_OffHand)));
		}
		t0 = t0 && t9;
		if (t0 && (t > 0.150000006f))
		{
			// VR_Test_Check(VR_Hand_Free(p, off, 0), sprintf("the fist let go (kind %g)", VR_Hand_Kind(p, off)));
			F (OFS_RETURN) = qc::VR_Hand_Free (Ent (p), off, 0.0f);
			t9 = F (OFS_RETURN);
			if (off == G->cVR_OffHand)
			{
				ternary_77510 = E (p)->vr_hold_kind_off;
			}
			else
			{
				ternary_77510 = E (p)->vr_hold_kind_main;
			}
			bi::sprintf (qstr::the_fist_let_go_kind_g, ternary_77510);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			// if(w != world)
			if (w != G->world.ofs ())
			{
				// vr_et_at = VRGetHandPos(h);
				G->vr_et_at = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
				              (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
				// VR_EH_HandTo(vr_et_at - w.vr_stick_dir * 60, 0.8);
				qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 0.800000012f);
			}
			// VR_ET_To(14);
			qc::VR_ET_To (14.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 14 && (w == world || t > 3))
		t9 = G->vr_et_s == 14.0f;
		if (QI (t9))
		{
			t10 = (w == G->world.ofs ()) || (t > 3.0f);
		}
		if (t9 && t10)
		{
			// VR_EE_InHand("after the fist let go, pulled");
			qc::VR_EE_InHand (game::self (), qstr::after_the_fist_let_go_pulled);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// if(c == 12)
	if (c == 12.0f)
	{
		// if(vr_et_s == 0)
		if (G->vr_et_s == 0.0f)
		{
			// localcmd("vr_slowmo 0.3\n");
			bi::localcmd (qstr::vr_slowmo_0_3_nl);
			// vr_et_v = vr_hand_time_scale;
			G->vr_et_v = G->vr_hand_time_scale;
		}
		// if(vr_et_s < 10)
		if (G->vr_et_s < 10.0f)
		{
			// VR_EE_Stab(6, t);
			qc::VR_EE_Stab (6.0f, t);
			// return;
			return;
		}
		// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0 && t > 0.05)
		t9 = G->vr_et_s == 10.0f;
		if (QI (t9))
		{
			t10 = E (G->vr_et_w)->vr_stick_goal == 0.0f;
		}
		t9 = t9 && t10;
		if (t9 && (t > 0.0500000007f))
		{
			// bprint(sprintf("embededge: bullet time: hand scale %.2f, the blow read %.1f m/s, %.1f units in\n", vr_hand_time_scale, VR_Blow(h).mh_speed, vr_et_w.vr_stick_dep
			I (OFS_RETURN) = qc::VR_Blow (game::self (), h).ofs ();
			bi::bprint (bi::sprintf (qstr::embededge_bullet_time_hand_scale_2f,
			                         G->vr_hand_time_scale,
			                         E (I (OFS_RETURN))->mh_speed,
			                         E (G->vr_et_w)->vr_stick_depth + E (G->vr_et_w)->vr_stick_slide));
			// VR_Test_Check(vr_hand_time_scale < 0.5, sprintf("it runs (%.2f)", vr_hand_time_scale));
			t9 = G->vr_hand_time_scale < 0.5f;
			bi::sprintf (qstr::it_runs_2f, G->vr_hand_time_scale);
			qc::VR_Test_Check (t9, Str (QI (F (OFS_RETURN))));
			// vr_ee_real = vr_et_w.vr_stick_slide;
			G->vr_ee_real = E (G->vr_et_w)->vr_stick_slide;
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (E (G->self)->handpos * float (h != G->cVR_OffHand)) +
			              (E (G->self)->offhandpos * float (h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - vr_et_w.vr_stick_dir * 8, 0.05);
			qc::VR_EH_HandTo (G->vr_et_at - (E (G->vr_et_w)->vr_stick_dir * 8.0f), 0.0500000007f);
			// VR_ET_To(11);
			qc::VR_ET_To (11.0f);
			// return;
			return;
		}
		// else if(vr_et_s == 11 && t > 0.3)
		t11 = t > 0.300000012f;
		if ((G->vr_et_s == 11.0f) && t11)
		{
			// bprint(sprintf("embededge: bullet time: a hard pull of 8 units: the blade slid %.1f to %.1f, err %.1f, held %g\n", vr_ee_real, w.vr_stick_slide, w.vr_hold_err,
			bi::bprint (bi::sprintf (qstr::embededge_bullet_time_a_hard_pull,
			                         G->vr_ee_real,
			                         E (w)->vr_stick_slide,
			                         E (w)->vr_hold_err,
			                         float (w != G->world.ofs ())));
			// VR_Test_Check(w == world || w.vr_stick_slide < vr_ee_real - 0.5 || fabs(w.vr_hold_err) > 1, sprintf("the pull counts (%.1f, %.1f)", w.vr_stick_slide, w.vr_hold_
			t10 = w == G->world.ofs ();
			if (!QI (t10))
			{
				t11 = E (w)->vr_stick_slide < (G->vr_ee_real - 0.5f);
			}
			t10 = (t10 || t11) || qbi::fabs (E (w)->vr_hold_err) > 1.0f;
			bi::sprintf (qstr::the_pull_counts_1f_1f, E (w)->vr_stick_slide, E (w)->vr_hold_err);
			qc::VR_Test_Check (t10, Str (QI (F (OFS_RETURN))));
			// localcmd("vr_slowmo 1\n");
			bi::localcmd (qstr::vr_slowmo_1_nl);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// return;
		return;
	}
	// VR_EE_Verdict();
	qc::VR_EE_Verdict ();
	// };
}

// vr_embed_edge_test.qc:530
void VR_EE_Scene ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Scene);
	float t, ternary;
	int p;
	// entity p = self;
	p = G->self.ofs ();
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// VR_EE_Stab(vr_ee_mode == 14 ? 4.2 : 6.5, t);
		if (G->vr_ee_mode == 14.0f)
		{
			ternary = 4.19999981f;
		}
		else
		{
			ternary = 6.5f;
		}
		qc::VR_EE_Stab (ternary, t);
		// };
		return;
	}
	// else if(vr_et_s == 10 && vr_et_w.vr_stick_goal == 0)
	if (G->vr_et_s == 10.0f && E (G->vr_et_w)->vr_stick_goal == 0.0f)
	{
		// if(vr_ee_mode == 17)
		if (G->vr_ee_mode == 17.0f)
		{
			// localcmd("-grabmain\n");
			bi::localcmd (qstr::grabmain_nl);
		}
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11 && t > 0.2)
	if ((G->vr_et_s == 11.0f) && (t > 0.200000003f))
	{
		// bprint(sprintf("embedsave: blade %s, hands %g, body down %g, spring %g\n", vr_et_w.netname, vr_et_w.vr_hold_hands, vr_et_m.vr_knockdown, ragdolltug(vr_et_m, p,
		F (OFS_RETURN) = qc::ragdolltug (G->vr_et_m, Ent (p), G->TRUE_, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (bi::sprintf (qstr::embedsave_blade_s_hands_g_body,
		                         E (G->vr_et_w)->netname.bits (),
		                         E (G->vr_et_w)->vr_hold_hands,
		                         E (G->vr_et_m)->vr_knockdown,
		                         F (OFS_RETURN)));
		// bprint("embedsave: ready\n");
		bi::bprint (qstr::embedsave_ready_nl);
		// (player11: the script's own alias, to save and load: a script waiting for the line above holds up the test's
		// commands too, its grip never closed: alias embed_ready "save x;wait10;load x;wait60;vr_embed_test 15")
		bi::localcmd (Str::engine ("embed_ready\n"));
		// vr_et_on = 0;
		G->vr_et_on = 0.0f;
	}
	// };
}

// vr_embed_edge_test.qc:555
void VR_EE_After (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_After);
	float t6 = F (77512); // (read before written on a path: the VM's slot)
	float t9 = F (84979); // (read before written on a path: the VM's slot)
	float h, t, ternary, ternary_77505, t0, t7, t8;
	int p, w, e;
	glm::vec3 v4, v10;
	// entity p = self;
	p = self.ofs ();
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (self).ofs ();
	// if(vr_et_s == 0)
	if (G->vr_et_s == 0.0f)
	{
		// vr_et_w = world;
		G->vr_et_w = G->world;
		// for(entity e = find(world, classname, "thrown_weapon"); e; e = find(e, classname, "thrown_weapon"))
		e = bi::find (G->world, fld::classname, qstr::thrown_weapon).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(VR_AxeStick_IsStuck(e))
			t0 = qc::VR_AxeStick_IsStuck (Ent (e)) != 0.0f;
			if (QI (t0))
			{
				// vr_et_w = e;
				G->vr_et_w = Ent (e);
			}
			// }
			e = bi::find (Ent (e), fld::classname, qstr::thrown_weapon).ofs ();
		}
		// VR_Test_Check(vr_et_w != world && VR_AxeStick_InMonster(vr_et_w), "the blade's still in the body");
		t0 = G->vr_et_w != G->world;
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_AxeStick_InMonster (G->vr_et_w);
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::the_blade_s_still_in_the);
		// if(vr_et_w == world)
		if (G->vr_et_w == G->world)
		{
			// VR_EE_Verdict();
			qc::VR_EE_Verdict ();
			// return;
			return;
		}
		// bprint(sprintf("embedafter: mode %g: hands %g, the hand's kind %g, body down %g, stagger %g, spring %g, holds %g\n", vr_ee_mode, vr_et_w.vr_hold_hands, VR_Hand_
		if (h == G->cVR_OffHand)
		{
			ternary = E (p)->vr_hold_kind_off;
		}
		else
		{
			ternary = E (p)->vr_hold_kind_main;
		}
		t0 = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
		bi::bprint (bi::sprintf (qstr::embedafter_mode_g_hands_g_the,
		                         G->vr_ee_mode,
		                         E (G->vr_et_w)->vr_hold_hands,
		                         ternary,
		                         E (G->vr_et_m)->vr_knockdown,
		                         E (G->vr_et_m)->vr_kd_stagger,
		                         t0,
		                         (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))));
		// if(vr_ee_mode == 17)
		if (G->vr_ee_mode == 17.0f)
		{
			// VR_Test_Check(!VR_Embed_Held(vr_et_w) && VR_Hand_Free(p, h, 0), "left: no hand on it");
			t0 = !qc::VR_Embed_Held (G->vr_et_w);
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_Hand_Free (Ent (p), h, 0.0f);
			}
			qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::left_no_hand_on_it);
			// vr_eh_end = vr_et_w.origin;
			G->vr_eh_end = E (G->vr_et_w)->origin;
			// VR_EH_HandTo(vr_eh_end, 0);
			qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
			// vr_et_v2 = 0;
			G->vr_et_v2 = 0.0f;
			// VR_ET_To(1);
			qc::VR_ET_To (1.0f);
			// else
			return;
		}
		// VR_Test_Check(w == vr_et_w && VR_Hand_HeldOff(p, h), "the hand's on it still");
		t0 = w == G->vr_et_w.ofs ();
		if (QI (t0))
		{
			F (OFS_RETURN) = qc::VR_Hand_HeldOff (Ent (p), h);
		}
		qc::VR_Test_Check (float (t0 && F (OFS_RETURN)), qstr::the_hand_s_on_it_still);
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.1 && vlen(VRGetHandPos(h) - vr_et_w.origin) > 2 && vr_et_v2 < 10)
	t0 = (G->vr_et_s == 1.0f) && (t > 0.100000001f);
	if (QI (t0))
	{
		v4 = (self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand));
		t6 = qbi::vlen (v4 - E (G->vr_et_w)->origin) > 2.0f;
	}
	t0 = t0 && t6;
	if (t0 && (G->vr_et_v2 < 10.0f))
	{
		// vr_eh_end = vr_eh_end + vr_et_w.origin - VRGetHandPos(h);
		G->vr_eh_end = (G->vr_eh_end + E (G->vr_et_w)->origin) -
		               ((self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand)));
		// VR_EH_HandTo(vr_eh_end, 0);
		qc::VR_EH_HandTo (G->vr_eh_end, 0.0f);
		// vr_et_v2 = vr_et_v2 + 1;
		G->vr_et_v2 = G->vr_et_v2 + 1.0f;
		// vr_et_t0 = time;
		G->vr_et_t0 = G->time;
		// };
		return;
	}
	// else if(vr_et_s == 1 && t > 0.1)
	t7 = t > 0.100000001f;
	if ((G->vr_et_s == 1.0f) && t7)
	{
		// localcmd("+grabmain\n");
		bi::localcmd (qstr::grabmain_nl_2);
		// VR_ET_To(2);
		qc::VR_ET_To (2.0f);
		// };
		return;
	}
	// else if(vr_et_s == 2 && (w != world || t > 0.5))
	t6 = G->vr_et_s == 2.0f;
	if (QI (t6))
	{
		t7 = (w != G->world.ofs ()) || (t > 0.5f);
	}
	if (t6 && t7)
	{
		// VR_Test_Check(w == vr_et_w, sprintf("a grip takes it again (kind %g, %.1f from it)", VR_Hand_Kind(p, h), vlen(VRGetHandPos(h) - vr_et_w.origin)));
		t6 = w == G->vr_et_w.ofs ();
		if (h == G->cVR_OffHand)
		{
			ternary_77505 = E (p)->vr_hold_kind_off;
		}
		else
		{
			ternary_77505 = E (p)->vr_hold_kind_main;
		}
		v10 = (self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand));
		F (OFS_RETURN) = qbi::vlen (v10 - E (G->vr_et_w)->origin);
		bi::sprintf (qstr::a_grip_takes_it_again_kind, ternary_77505, F (OFS_RETURN));
		qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		// VR_ET_To(4);
		qc::VR_ET_To (4.0f);
		// };
		return;
	}
	// else if(vr_et_s == 4 && t > 0.3)
	if ((G->vr_et_s == 4.0f) && (t > 0.300000012f))
	{
		// if(vr_ee_mode == 16 && w != world)
		t8 = w != G->world.ofs ();
		if ((G->vr_ee_mode == 16.0f) && t8)
		{
			// VR_Test_Check(vr_et_m.vr_knockdown == 0 || ragdolltug(vr_et_m, p, h, 1) >= 0, sprintf("a spring on it again, if it's a ragdoll still (%g, %g)", vr_et_m.vr_knock
			t6 = E (G->vr_et_m)->vr_knockdown == 0.0f ||
			     qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) >= 0.0f;
			F (OFS_RETURN) = qc::ragdolltug (G->vr_et_m, Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6));
			bi::sprintf (qstr::a_spring_on_it_again_if, E (G->vr_et_m)->vr_knockdown, F (OFS_RETURN));
			qc::VR_Test_Check (t6, Str (QI (F (OFS_RETURN))));
		}
		// if(w != world)
		if (w != G->world.ofs ())
		{
			// vr_et_at = VRGetHandPos(h);
			G->vr_et_at = (self->handpos * float (h != G->cVR_OffHand)) + (self->offhandpos * float (h == G->cVR_OffHand));
			// VR_EH_HandTo(vr_et_at - w.vr_stick_dir * 60, 1.6);
			qc::VR_EH_HandTo (G->vr_et_at - (E (w)->vr_stick_dir * 60.0f), 1.60000002f);
		}
		// VR_ET_To(5);
		qc::VR_ET_To (5.0f);
		// };
		return;
	}
	// else if(vr_et_s == 5 && (w == world || t > 5))
	t8 = G->vr_et_s == 5.0f;
	if (QI (t8))
	{
		t9 = (w == G->world.ofs ()) || (t > 5.0f);
	}
	if (t8 && t9)
	{
		// VR_EE_InHand("pulled after the load");
		qc::VR_EE_InHand (self, qstr::pulled_after_the_load);
		// VR_EE_Verdict();
		qc::VR_EE_Verdict ();
	}
	// };
}

// vr_embed_edge_test.qc:630
void VR_EE_Heavy ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Heavy);
	float h, t, t0, t1, t9;
	int t2 = I (77508); // (read before written on a path: the VM's slot)
	int p, w, m, best, e;
	// entity p = self;
	p = G->self.ofs ();
	// float h = cVR_MainHand;
	h = G->TRUE_;
	// float t = time - vr_et_t0;
	t = G->time - G->vr_et_t0;
	// entity w = VR_EH_Blade();
	w = qc::VR_EH_Blade (game::self ()).ofs ();
	// entity m = vr_et_m;
	m = G->vr_et_m.ofs ();
	// if(vr_et_s == 0 && vr_ee_target == world)
	t1 = G->vr_ee_target == G->world;
	if ((G->vr_et_s == 0.0f) && t1)
	{
		// entity best = world;
		best = G->world.ofs ();
		// for(entity e = nextent(world); e; e = nextent(e))
		e = bi::nextent (G->world).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.health > 0 && (e.classname == "monster_ogre" || e.classname == "monster_shambler" || e.classname == "monster_boss" || e.classname
			t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = QCPP_SEQ (E (e)->classname, qstr::monster_ogre);
				if (!QI (t1))
				{
					t2 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_shambler));
				}
				t1 = t1 || QF (t2);
				if (!QI (t1))
				{
					t2 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_boss));
				}
				t1 = t1 || QF (t2);
				if (!QI (t1))
				{
					t2 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_shalrath));
				}
				t1 = t1 || QF (t2);
				if (!QI (t1))
				{
					t2 = QI (QCPP_SEQ (E (e)->classname, qstr::monster_demon1));
				}
				t1 = t1 || QF (t2);
			}
			if (t0 && t1)
			{
				// if(best == world || vlen(e.origin - p.origin) < vlen(best.origin - p.origin))
				t0 = best == G->world.ofs ();
				if (!QI (t0))
				{
					t1 = qbi::vlen (E (e)->origin - E (p)->origin);
					t1 = t1 < qbi::vlen (E (best)->origin - E (p)->origin);
				}
				if (t0 || t1)
				{
					// best = e;
					best = e;
				}
				// }
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// VR_Test_Check(best != world, "the map has one");
		qc::VR_Test_Check (float (best != G->world.ofs ()), qstr::the_map_has_one);
		// if(best == world)
		if (best == G->world.ofs ())
		{
			// VR_EE_Verdict();
			qc::VR_EE_Verdict ();
			// return;
			return;
		}
		// vr_ee_target = best;
		G->vr_ee_target = Ent (best);
		// makevectors('0 1 0' * best.angles_y);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * E (best)->angles.y);
		// vr_eh_home = best.origin + v_forward * 64;
		G->vr_eh_home = E (best)->origin + (G->v_forward * 64.0f);
		// vr_eh_home_z = best.origin_z + best.mins_z - p.mins_z + 1;
		t0 = E (best)->origin.z + E (best)->mins.z;
		t1 = E (p)->mins.z;
		G->vr_eh_home.z = (t0 - t1) + 1.0f;
		// bprint(sprintf("embedheavy: %s (%g health), hold %.2f, light %g, from %v at %v\n", best.classname, best.health, VR_FoeGrab_Strength(best, 0, 0), VR_Embed_Light(
		F (OFS_RETURN) = qc::VR_FoeGrab_Strength (Ent (best), 0.0f, 0.0f);
		t0 = F (OFS_RETURN);
		F (OFS_RETURN) = qc::VR_Embed_Light (Ent (best));
		bi::bprint (bi::sprintf (qstr::embedheavy_s_g_health_hold_2f,
		                         E (best)->classname.bits (),
		                         E (best)->health,
		                         t0,
		                         F (OFS_RETURN),
		                         G->vr_eh_home,
		                         E (best)->origin));
	}
	// if(m != world && m.health > 0)
	t0 = m != G->world.ofs ();
	if (QI (t0))
	{
		t1 = E (m)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// m.nextthink = time + 0.5;
		t1 = QF (QCPP_ADDRESS (m, fld::nextthink, 301177));
		QCPP_STOREP (QI (t1), QI (G->time + 0.5f));
		// m.velocity = '0 0 0';
		Ent (m).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// if(vr_et_s < 10)
	if (G->vr_et_s < 10.0f)
	{
		// VR_EE_Stab(9, t);
		qc::VR_EE_Stab (9.0f, t);
		// if(vr_et_s == 10)
		if (!(G->vr_et_s == 10.0f))
		{
			return;
		}
		// VR_Test_Check(!VR_Embed_Light(vr_et_m), sprintf("%s: not light", vr_et_m.classname));
		t0 = !qc::VR_Embed_Light (G->vr_et_m);
		bi::sprintf (qstr::s_not_light, E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// VR_Test_Check(!vr_et_m.vr_knockdown, sprintf("%s: a very strong stab doesn't stagger it", vr_et_m.classname));
		t0 = !E (G->vr_et_m)->vr_knockdown;
		bi::sprintf (qstr::s_a_very_strong_stab_doesn, E (G->vr_et_m)->classname.bits ());
		qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
		// };
		return;
	}
	// else if(vr_et_s == 10 && (w == world || w.vr_stick_goal == 0))
	t0 = G->vr_et_s == 10.0f;
	if (QI (t0))
	{
		t1 = w == G->world.ofs ();
		if (!QI (t1))
		{
			t2 = QI (E (w)->vr_stick_goal == 0.0f);
		}
		t1 = t1 || QF (t2);
	}
	if (t0 && t1)
	{
		// vr_et_at = m.origin;
		G->vr_et_at = E (m)->origin;
		// vr_em_share = 1;
		G->vr_em_share = 1.0f;
		// VR_EM_Walk(vr_eh_fw * -1);
		qc::VR_EM_Walk (game::self (), G->vr_eh_fw * -1.0f);
		// VR_ET_To(11);
		qc::VR_ET_To (11.0f);
		// };
		return;
	}
	// else if(vr_et_s == 11)
	if (G->vr_et_s == 11.0f)
	{
		// vr_em_share = min(vr_em_share, p.vr_heavy_move);
		G->vr_em_share = qbi::min_ (G->vr_em_share, E (p)->vr_heavy_move);
		// if(w == world || t > 3)
		if ((w == G->world.ofs ()) || (t > 3.0f))
		{
			// VR_EM_Walk('0 0 0');
			qc::VR_EM_Walk (game::self (), glm::vec3 (0.0f, 0.0f, 0.0f));
			// VR_Test_Check(w == world && VRGetEntWeapon(p, h) == WID_SWORD, sprintf("%s: walking off, it comes out into the hand (%.2f s, holds %g)", m.classname, t, VRGetEn
			t0 = w == G->world.ofs () &&
			     ((E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * (h == G->cVR_OffHand))) == 13.0f;
			t9 = h == G->cVR_OffHand;
			bi::sprintf (qstr::s_walking_off_it_comes_out,
			             E (m)->classname.bits (),
			             t,
			             (E (p)->weapon * (h != G->cVR_OffHand)) + (E (p)->weapon2 * t9));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vlen(m.origin - vr_et_at) < 1, sprintf("%s: never dragged (%.1f units)", m.classname, vlen(m.origin - vr_et_at)));
			t0 = qbi::vlen (E (m)->origin - G->vr_et_at) < 1.0f;
			F (OFS_RETURN) = qbi::vlen (E (m)->origin - G->vr_et_at);
			bi::sprintf (qstr::s_never_dragged_1f_units, E (m)->classname.bits (), F (OFS_RETURN));
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(!m.vr_knockdown && ragdolltug(m, p, h, 1) < 0, sprintf("%s: no ragdoll, no hold", m.classname));
			t0 = !E (m)->vr_knockdown;
			if (QI (t0))
			{
				t9 = qc::ragdolltug (Ent (m), Ent (p), h, 1.0f, QV (OFS_PARM4), F (OFS_PARM5), F (OFS_PARM6)) < 0.0f;
			}
			t0 = t0 && t9;
			bi::sprintf (qstr::s_no_ragdoll_no_hold, E (m)->classname.bits ());
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_Test_Check(vr_em_share < 0.4, sprintf("%s: you slowed while it held (%.2f)", m.classname, vr_em_share));
			t0 = G->vr_em_share < 0.400000006f;
			bi::sprintf (qstr::s_you_slowed_while_it_held, E (m)->classname.bits (), G->vr_em_share);
			qc::VR_Test_Check (t0, Str (QI (F (OFS_RETURN))));
			// VR_EE_Verdict();
			qc::VR_EE_Verdict ();
		}
		// };
	}
}

// vr_embed_edge_test.qc:699
float VR_EE_Frame (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Frame);
	// if(vr_et_on == 13)
	if (G->vr_et_on == 13.0f)
	{
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: case %g state %g", vr_et_case, vr_et_s));
			bi::sprintf (qstr::timed_out_case_g_state_g, G->vr_et_case, G->vr_et_s);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// cvar_set("vr_embed", "1");
			bi::cvar_set (qstr::vr_embed, qstr::n1);
			// VR_EE_NextCase();
			qc::VR_EE_NextCase (game::self ());
		}
		// VR_EE_Step();
		qc::VR_EE_Step ();
		// return TRUE;
		return G->TRUE_;
	}
	// if(vr_et_on == 14)
	if (G->vr_et_on == 14.0f)
	{
		// VR_EE_Scene();
		qc::VR_EE_Scene ();
		// return TRUE;
		return G->TRUE_;
	}
	// if(vr_et_on == 15)
	if (G->vr_et_on == 15.0f)
	{
		// VR_EE_After();
		qc::VR_EE_After (game::self ());
		// return TRUE;
		return G->TRUE_;
	}
	// if(vr_et_on == 19)
	if (G->vr_et_on == 19.0f)
	{
		// if(time - vr_et_t0 > VR_ET_GIVEUP)
		if ((G->time - G->vr_et_t0) > G->MOVETYPE_BOUNCE_)
		{
			// VR_Test_Check(FALSE, sprintf("timed out: state %g", vr_et_s));
			bi::sprintf (qstr::timed_out_state_g, G->vr_et_s);
			qc::VR_Test_Check (G->cVR_OffHand, Str (QI (F (OFS_RETURN))));
			// VR_EE_Verdict();
			qc::VR_EE_Verdict ();
			// return TRUE;
			return G->TRUE_;
		}
		// VR_EE_Heavy();
		qc::VR_EE_Heavy ();
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// vr_embed_edge_test.qc:737
void VR_EE_Ask (float ask)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_EE_Ask);
	float t3 = F (85043); // (read before written on a path: the VM's slot)
	float wid, ternary_77503, t0, t2;
	int p, ternary;
	// entity p = VR_Player();
	p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// vr_eh_home = p.origin;
	G->vr_eh_home = E (p)->origin;
	// vr_ee_offhome = VRGetEntHandPos(p, cVR_OffHand);
	G->vr_ee_offhome = (E (p)->handpos * 0.0f) + (E (p)->offhandpos * 1.0f);
	// vr_ee_target = world;
	G->vr_ee_target = G->world;
	// vr_eh_down = 0;
	G->vr_eh_down = 0.0f;
	// vr_et_case = 0;
	G->vr_et_case = 0.0f;
	// vr_ee_blades0 = 0;
	G->vr_ee_blades0 = 0.0f;
	// VR_ET_To(0);
	qc::VR_ET_To (0.0f);
	// if(ask == 13)
	if (ask == 13.0f)
	{
		// VR_Test_BeginFlags("embededge", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::embededge, G->TRUE_);
		// cvar_set("vr_hit_stagger", "0"); // (a blow's own chances: what's looked at is the blade's)
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		// cvar_set("vr_kdtrig", "0");
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		// vr_et_on = 13;
		G->vr_et_on = 13.0f;
		// vr_ee_blades0 = VR_EE_Blades();
		G->vr_ee_blades0 = qc::VR_EE_Blades ();
		// };
		return;
	}
	// else if(ask == 14 || ask == 16 || ask == 17)
	t0 = (ask == 14.0f) || (ask == 16.0f);
	if (t0 || (ask == 17.0f))
	{
		// cvar_set("vr_hit_stagger", "0");
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		// cvar_set("vr_kdtrig", "0");
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		// if(ask != 14)
		if (ask != 14.0f)
		{
			// localcmd("tune vr_embed_stagger_sword 4\n");
			bi::localcmd (qstr::tune_vr_embed_stagger_sword_4);
		}
		// vr_ee_mode = ask;
		G->vr_ee_mode = ask;
		// vr_et_on = 14;
		G->vr_et_on = 14.0f;
		// };
		return;
	}
	// else if(ask == 15)
	if (ask == 15.0f)
	{
		// VR_Test_BeginFlags("embedafter", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::embedafter, G->TRUE_);
		// vr_et_on = 15;
		G->vr_et_on = 15.0f;
		// };
		return;
	}
	// else if(ask == 18 || ask == 20)
	if ((ask == 18.0f) || (ask == 20.0f))
	{
		// VR_Test_BeginFlags("embedlevel", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::embedlevel, G->TRUE_);
		// float wid = VRGetEntWeapon(p, cVR_MainHand);
		t0 = E (p)->weapon;
		wid = t0 + (E (p)->weapon2 * 0.0f);
		// bprint(sprintf("embedlevel: main hand holds %g (%s), kind %g, sword %g; thrown weapons in this level: %g\n", wid, wid == WID_SWORD ? "the sword" : "not the swor
		if (wid == 13.0f)
		{
			ternary = qstr::the_sword.id ();
		}
		else
		{
			ternary = qstr::not_the_sword.id ();
		}
		if (I (616))
		{
			ternary_77503 = E (p)->vr_hold_kind_off;
		}
		else
		{
			ternary_77503 = E (p)->vr_hold_kind_main;
		}
		bi::find (G->world, fld::classname, qstr::thrown_weapon);
		bi::bprint (bi::sprintf (qstr::embedlevel_main_hand_holds_g_s,
		                         wid,
		                         ternary,
		                         ternary_77503,
		                         13.0f,
		                         float (I (OFS_RETURN) != G->world.ofs ())));
		// if(ask == 18)
		if (ask == 18.0f)
		{
			// VR_Test_Check(wid == WID_SWORD && VR_Hand_Free(p, cVR_MainHand, VR_HANDFREE_LOCKED) && !VR_Hand_HeldOff(p, cVR_MainHand), "a blade held as the level ended: in t
			t2 = wid == 13.0f && qc::VR_Hand_Free (Ent (p), G->TRUE_, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			if (QI (t2))
			{
				t3 = !qc::VR_Hand_HeldOff (Ent (p), G->TRUE_);
			}
			qc::VR_Test_Check (float (t2 && t3), qstr::a_blade_held_as_the_level);
		}
		// VR_Test_Verdict();
		qc::VR_Test_Verdict ();
		// };
		return;
	}
	// else if(ask == 19)
	if (ask == 19.0f)
	{
		// VR_Test_BeginFlags("embedheavy", VR_TEST_LOUD);
		qc::VR_Test_BeginFlags (qstr::embedheavy, G->TRUE_);
		// cvar_set("vr_hit_stagger", "0");
		bi::cvar_set (qstr::vr_hit_stagger, qstr::n0);
		// cvar_set("vr_kdtrig", "0");
		bi::cvar_set (qstr::vr_kdtrig, qstr::n0);
		// localcmd("vr_mock_hand_to_absolute 1\n");
		bi::localcmd (qstr::vr_mock_hand_to_absolute_1);
		// vr_et_on = 19;
		G->vr_et_on = 19.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_EE_Blades ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EE_Blades ();
}
void VR_EE_Verdict ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Verdict ();
	QCPP_DONEG ();
}
void VR_EE_NextCase ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_NextCase (game::self ());
	QCPP_DONEG ();
}
void VR_EE_Stab ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Stab (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_EE_Teleport ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Teleport (Ent (I (OFS_PARM0)), QV (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_EE_InHand ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_InHand (game::self (), Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_EE_Step ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Step ();
	QCPP_DONEG ();
}
void VR_EE_Rest ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Rest ();
	QCPP_DONEG ();
}
void VR_EE_Scene ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Scene ();
	QCPP_DONEG ();
}
void VR_EE_After ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_After (game::self ());
	QCPP_DONEG ();
}
void VR_EE_Heavy ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Heavy ();
	QCPP_DONEG ();
}
void VR_EE_Frame ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_EE_Frame (Ent (I (OFS_PARM0)));
}
void VR_EE_Ask ()
{
	float* const qg = qcvm->globals;
	qc::VR_EE_Ask (F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
