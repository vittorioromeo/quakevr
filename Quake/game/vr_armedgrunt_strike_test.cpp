// vr_armedgrunt_strike_test.cpp -- the game code of QuakeC's vr_armedgrunt_strike_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr_agarmor.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr_carry.h"
#include "decls/vr_melee.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/vr_armedgrunt_strike_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int mh_pp = 6507;
constexpr int mh_cp = 6534;
} // namespace g
namespace fld
{
constexpr int mh_pp = 1184;
constexpr int mh_cp = 1211;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGST_Name = 21010;
constexpr int VR_AGST_Hold = 21011;
constexpr int VR_AGST_Blow = 21012;
constexpr int VR_AGST_Melee = 21013;
constexpr int VR_AGST_End = 21014;
constexpr int VR_AGST_Strike = 21015;
constexpr int VR_AGST_Frame = 21016;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_2_m_s_push_on {73040}; // "a 2 m/s push on its barrel, unaware"
constexpr game::StrImm a_carried_crate_swung_into_its {73042}; // "a carried crate swung into its barrel, caught out"
constexpr game::StrImm a_gun_thrown_across_its_barrel {73043}; // "a gun thrown across its barrel"
constexpr game::StrImm a_gun_thrown_at_its_gun {73044}; // "a gun thrown at its gun hand, bounced off its body"
constexpr game::StrImm a_held_shotgun_bashed_through_its {73041}; // "a held shotgun bashed through its barrel, caught out"
constexpr game::StrImm armed {57471}; // "armed"
constexpr game::StrImm disarmed {72801}; // "disarmed"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm fist_into_its_raised_parry_beat {73036}; // "fist into its raised parry, beat 0"
constexpr game::StrImm fist_into_its_raised_parry_beat_2 {73037}; // "fist into its raised parry, beat 1"
constexpr game::StrImm fist_on_its_barrel_caught_out {73035}; // "fist on its barrel, caught out"
constexpr game::StrImm fist_on_its_barrel_caught_out_2 {73048}; // "fist on its barrel, caught out, slow motion (vr_timescale..."
constexpr game::StrImm fist_on_its_barrel_unaware {73034}; // "fist on its barrel, unaware"
constexpr game::StrImm fist_on_its_forearm_caught_out {73038}; // "fist on its forearm, caught out"
constexpr game::StrImm g_damage_1f_kg_aimed_2f {73054}; // ", %g damage, %.1f kg, aimed %.2f off its hand, struck %.2..."
constexpr game::StrImm g_damage_unparried_g_parried_g {73055}; // ", %g damage (unparried %g, parried %g)"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n0_3 {73060}; // "0.3"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n1f_kg {73053}; // ", %.1f kg"
constexpr game::StrImm n1f_units_off_its_weapon_s {73050}; // ", %.1f units off its weapon's line"
constexpr game::StrImm neither {73057}; // "neither"
constexpr game::StrImm no {58129}; // "no"
constexpr game::StrImm open_hand_reaching_for_its_barrel {73039}; // "open hand reaching for its barrel, caught out"
constexpr game::StrImm parried {61263}; // "parried"
constexpr game::StrImm s_g_g_g {73056}; // "%s [%g%g%g]"
constexpr game::StrImm s_parried_g_strikes_disarmed_g {73058}; // "%s, parried %g, strikes disarmed %g, %g clatter"
constexpr game::StrImm strike_s_s_s_expected_s {73059}; // "strike %s: %s%s; expected %s (%s)"
constexpr game::StrImm strike_s_timed_out_takedamage_g {73061}; // "strike %s: timed out (takedamage %g, weapon %g, hand time..."
constexpr game::StrImm test {54850}; // "test"
constexpr game::StrImm the_fist_alone_met_it_s {73052}; // ", the fist alone met it: %s"
constexpr game::StrImm the_melee_s_punch_on_its {73045}; // "the melee's punch on its legs, caught out"
constexpr game::StrImm the_melee_s_punch_through_its {73046}; // "the melee's punch through its barrel into its chest, caug..."
constexpr game::StrImm the_melee_s_punch_through_its_2 {73047}; // "the melee's punch through its barrel into its raised parr..."
constexpr game::StrImm tune_vr_agrunt_strike_beat_g {73049}; // "tune vr_agrunt_strike_beat %g\n"
constexpr game::StrImm vr_agarmor_rule {51196}; // "vr_agarmor_rule"
constexpr game::StrImm vr_agrunt_parry {51302}; // "vr_agrunt_parry"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agst_crate {73051}; // "vr_agst_crate"
constexpr game::StrImm vr_timescale {53366}; // "vr_timescale"
constexpr game::StrImm yes {58128}; // "yes"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// vr_armedgrunt_strike_test.qc:34
Str VR_AGST_Name (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Name);
	// if(c == 0) { return "fist on its barrel, unaware"; }
	if (c == 0.0f)
	{
		return qstr::fist_on_its_barrel_unaware;
	}
	// if(c == 1) { return "fist on its barrel, caught out"; }
	if (c == 1.0f)
	{
		return qstr::fist_on_its_barrel_caught_out;
	}
	// if(c == 2) { return "fist into its raised parry, beat 0"; }
	if (c == 2.0f)
	{
		return qstr::fist_into_its_raised_parry_beat;
	}
	// if(c == 3) { return "fist into its raised parry, beat 1"; }
	if (c == 3.0f)
	{
		return qstr::fist_into_its_raised_parry_beat_2;
	}
	// if(c == 4) { return "fist on its forearm, caught out"; }
	if (c == 4.0f)
	{
		return qstr::fist_on_its_forearm_caught_out;
	}
	// if(c == 5) { return "open hand reaching for its barrel, caught out"; }
	if (c == 5.0f)
	{
		return qstr::open_hand_reaching_for_its_barrel;
	}
	// if(c == 6) { return "a 2 m/s push on its barrel, unaware"; }
	if (c == 6.0f)
	{
		return qstr::a_2_m_s_push_on;
	}
	// if(c == 7) { return "a held shotgun bashed through its barrel, caught out"; }
	if (c == 7.0f)
	{
		return qstr::a_held_shotgun_bashed_through_its;
	}
	// if(c == 8) { return "a carried crate swung into its barrel, caught out"; }
	if (c == 8.0f)
	{
		return qstr::a_carried_crate_swung_into_its;
	}
	// if(c == 9) { return "a gun thrown across its barrel"; }
	if (c == 9.0f)
	{
		return qstr::a_gun_thrown_across_its_barrel;
	}
	// if(c == 10) { return "a gun thrown at its gun hand, bounced off its body"; }
	if (c == 10.0f)
	{
		return qstr::a_gun_thrown_at_its_gun;
	}
	// if(c == 11) { return "the melee's punch on its legs, caught out"; }
	if (c == 11.0f)
	{
		return qstr::the_melee_s_punch_on_its;
	}
	// if(c == 12) { return "the melee's punch through its barrel into its chest, caught out"; }
	if (c == 12.0f)
	{
		return qstr::the_melee_s_punch_through_its;
	}
	// if(c == 13) { return "the melee's punch through its barrel into its raised parry, beat 0"; }
	if (c == 13.0f)
	{
		return qstr::the_melee_s_punch_through_its_2;
	}
	// return "fist on its barrel, caught out, slow motion (vr_timescale 0.3)";
	return qstr::fist_on_its_barrel_caught_out_2;
}

// vr_armedgrunt_strike_test.qc:54
void VR_AGST_Hold (Ent g_, float state)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Hold);
	float ternary_77502, ternary_77503;
	int ternary;
	// g.think = SUB_Null;
	g_.set (&qfields::think, G->SUB_Null);
	// g.nextthink = -1;
	g_.set (&qfields::nextthink, -1.0f);
	// g.health = 1000;
	g_.set (&qfields::health, 1000.0f);
	// g.pain_finished = 0;
	g_.set (&qfields::pain_finished, 0.0f);
	// g.vr_ag_act = 0;
	g_.set (&qfields::vr_ag_act, 0.0f);
	// g.enemy = state > 0 ? vr_agt_player : world;
	if (state > 0.0f)
	{
		ternary = G->vr_agt_player.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	g_.set (&qfields::enemy, Ent (ternary));
	// g.vr_agpar_ready = state == 2 ? time - 0.2 : -1;
	if (state == 2.0f)
	{
		ternary_77502 = G->time - 0.200000003f;
	}
	else
	{
		ternary_77502 = -1.0f;
	}
	g_.set (&qfields::vr_agpar_ready, ternary_77502);
	// g.vr_agpar_w = state == 2 ? 1 : 0;
	if (state == 2.0f)
	{
		ternary_77503 = 1.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	g_.set (&qfields::vr_agpar_w, ternary_77503);
	// g.vr_agpar_seen = time;
	g_.set (&qfields::vr_agpar_seen, G->time);
	// g.vr_agpar_tby = vr_agt_player;
	g_.set (&qfields::vr_agpar_tby, G->vr_agt_player);
	// VR_AgArmor_Give(g, 0, 0);
	qc::VR_AgArmor_Give (g_, 0.0f, 0.0f);
	// };
}

// vr_armedgrunt_strike_test.qc:73
void VR_AGST_Blow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Blow);
	float n = F (OFS_PARM4);
	float sp = F (OFS_PARM6);
	float closed = F (OFS_PARM7);
	float thing, ternary;
	int pl, b, t0;
	glm::vec3 a0 = QV (OFS_PARM0);
	glm::vec3 a1 = QV (OFS_PARM1);
	glm::vec3 b0 = QV (OFS_PARM2);
	glm::vec3 b1 = QV (OFS_PARM3);
	glm::vec3 dir = QV (OFS_PARM5);
	glm::vec3 v0;
	// void(vector a0, vector a1, vector b0, vector b1, float n, vector dir, float sp, float closed, float thing) VR_AGST_Blow =
	thing = F (54559);
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity was = self;
	// self = pl;
	{
		const SelfScope selfScope {Ent (pl)};
		// entity b = VR_Blow(cVR_MainHand);
		b = qc::VR_Blow (game::self (), G->TRUE_).ofs ();
		// self = was;
	}
	// b.mh_thing = thing;
	Ent (b).set (&qfields::mh_thing, thing);
	// b.mh_time = time;
	Ent (b).set (&qfields::mh_time, G->time);
	// b.mh_fast = sp;
	Ent (b).set (&qfields::mh_fast, sp);
	// b.mh_fresh = TRUE;
	Ent (b).set (&qfields::mh_fresh, G->TRUE_);
	// b.mh_dt = 1 / 72;
	Ent (b).set (&qfields::mh_dt, 0.013888889f);
	// b.mh_lenient = 1;
	Ent (b).set (&qfields::mh_lenient, 1.0f);
	// b.mh_vfar_last = dir * sp;
	Ent (b).set (&qfields::mh_vfar_last, dir * sp);
	// b.mh_vgrip_last = dir * sp;
	Ent (b).set (&qfields::mh_vgrip_last, dir * sp);
	// b.mh_n = n;
	Ent (b).set (&qfields::mh_n, n);
	// b.mh_pp[0] = a0;
	QSETV3 (b, fld::mh_pp, 719602, a0);
	// b.mh_pp[1] = a1;
	QSETV3 (b, I (g::mh_pp + 3), 719604, a1);
	// b.mh_cp[0] = b0;
	QSETV3 (b, fld::mh_cp, 719606, b0);
	// b.mh_cp[1] = b1;
	QSETV3 (b, I (g::mh_cp + 3), 719608, b1);
	// pl.handpos = b0;
	Ent (pl).set (&qfields::handpos, b0);
	// pl.handvel = dir * sp / (vr_hand_time_scale > 0 ? vr_hand_time_scale : 1);
	v0 = dir * sp;
	if (G->vr_hand_time_scale > 0.0f)
	{
		ternary = G->vr_hand_time_scale;
	}
	else
	{
		ternary = 1.0f;
	}
	v0 = v0 * (1.0f / ternary);
	Ent (pl).set (&qfields::handvel, v0);
	// pl.velocity = '0 0 0';
	Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// pl.vrbits0 = pl.vrbits0 - (pl.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = QI (E (pl)->vrbits0 - (float)((int)E (pl)->vrbits0 & (int)G->FL_CLIENT_));
	Ent (pl).set (&qfields::vrbits0, QF (t0));
	// if(closed)
	if (closed != 0.0f)
	{
		// pl.vrbits0 = pl.vrbits0 | QVR_VRBITS0_MAINHAND_GRABBING;
		Ent (pl).set (&qfields::vrbits0, (float)((int)E (pl)->vrbits0 | (int)G->FL_CLIENT_));
	}
	// pl.vr_ag_knock_at = 0;
	Ent (pl).set (&qfields::vr_ag_knock_at, 0.0f);
	// };
	QCPP_DONE ();
	return;
}

// vr_armedgrunt_strike_test.qc:107
float VR_AGST_Melee (Ent g_, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Melee);
	float mult, h0;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// float mult = VR_Melee_Positional(g, at, dir);
	mult = qc::VR_Melee_Positional (g_, at, dir);
	// vr_agpt2_expect = VR_Melee_CapDamage(20 * mult, mult);
	G->vr_agpt2_expect = qc::VR_Melee_CapDamage (20.0f * mult, mult);
	// float h0 = g.health;
	h0 = E (g_)->health;
	// entity was = self;
	// self = p;
	{
		const SelfScope selfScope {Ent (p)};
		// VR_Hit_Begin(QVR_HITKIND_MELEE, cVR_MainHand, at, dir);
		qc::VR_Hit_Begin (G->TRUE_, G->TRUE_, at, dir);
		// T_Damage_VRMelee(g, p, p, 20);
		qc::T_Damage_VRMelee (g_, Ent (p), Ent (p), 20.0f);
		// VR_Hit_End();
		qc::VR_Hit_End ();
		// self = was;
	}
	// return h0 - g.health;
	return h0 - E (g_)->health;
}

// vr_armedgrunt_strike_test.qc:122
void VR_AGST_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_End);
	float t0;
	int p;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", vr_agst_keep_beat)); // (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, G->vr_agst_keep_beat));
	// cvar_set("vr_agrunt_parry", ftos(vr_agst_keep_parry));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_agst_keep_parry).bits ())));
	// cvar_set("vr_timescale", ftos(vr_agst_keep_scale));
	bi::cvar_set (qstr::vr_timescale, Str (QI (bi::ftos (G->vr_agst_keep_scale).bits ())));
	// cvar_set("vr_agarmor_rule", ftos(vr_agst_keep_armor));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_agst_keep_armor).bits ())));
	// VR_AGPT_Clear();
	qc::VR_AGPT_Clear ();
	// p.flags = p.flags - (p.flags & FL_NOTARGET);
	t0 = E (p)->flags - (float)((int)E (p)->flags & (int)G->VR_HANDGUARD_MAIN_);
	Ent (p).set (&qfields::flags, t0);
	// p.vrbits0 = p.vrbits0 - (p.vrbits0 & QVR_VRBITS0_MAINHAND_GRABBING);
	t0 = E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)G->FL_CLIENT_);
	Ent (p).set (&qfields::vrbits0, t0);
	// vr_agst_case = 0;
	G->vr_agst_case = 0.0f;
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedgrunt_strike_test.qc:137
void VR_AGST_Strike (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Strike);
	float step, n0, d0, fb, sp, state, expectDis, expectParry, dmg, okExtra, alone, hs, ternary_77554, h0, kept,
	    disarmed, parried, okDis, okParry, ok, t0, t1, t2_77585;
	int p, w, extra, ternary, t, t2, want, ternary_77577, got, ternary_77579;
	glm::vec3 wa, wb, along, side, up, bar, at, g0, g1, f, toBody, c11, hq, a, b, bodyAt, v0, v1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity w = g.vr_ag_prop;
	w = E (g_)->vr_ag_prop.ofs ();
	// VR_AG_WeaponLine(w);
	qc::VR_AG_WeaponLine (Ent (w));
	// vector wa = vr_ag_wa;
	wa = G->vr_ag_wa;
	// vector wb = vr_ag_wb;
	wb = G->vr_ag_wb;
	// vector along = normalize(wb - wa);
	along = qbi::normalize (wb - wa);
	// vector side = normalize(VR_Cross(along, '0 0 1'));
	side = qbi::normalize (qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f)));
	// vector up = normalize(VR_Cross(side, along));
	up = qbi::normalize (qc::VR_Cross (side, along));
	// vector bar = wa + (wb - wa) * 0.75; // (on its barrel, away from its hand)
	bar = wa + ((wb - wa) * 0.75f);
	// float step = 6 * VRMetersToUnits() / 72; // (a 6 m/s blow's way in a frame: 3.3 units)
	t0 = 6.0f * qc::VRMetersToUnits ();
	step = t0 / 72.0f;
	// float n0 = vr_agpar_n;
	n0 = G->vr_agpar_n;
	// float d0 = vr_ag_strike_dis;
	d0 = G->vr_ag_strike_dis;
	// float fb = vr_ag_feedbacks;
	fb = G->vr_ag_feedbacks;
	// float sp = 6;
	sp = 6.0f;
	// float state = 1;
	state = 1.0f;
	// if(c == 0 || c == 6 || c == 9 || c == 10) { state = 0; }
	t0 = (c == 0.0f) || (c == 6.0f);
	t0 = t0 || (c == 9.0f);
	if (t0 || (c == 10.0f))
	{
		state = 0.0f;
	}
	// if(c == 2 || c == 3 || c == 13) { state = 2; }
	t0 = (c == 2.0f) || (c == 3.0f);
	if (t0 || (c == 13.0f))
	{
		state = 2.0f;
	}
	// VR_AGST_Hold(g, state);
	qc::VR_AGST_Hold (g_, state);
	// float expectDis = TRUE;
	expectDis = G->TRUE_;
	// float expectParry = FALSE;
	expectParry = 0.0f;
	// float dmg = -1;
	dmg = -1.0f;
	// string extra = "";
	extra = qstr::empty.id ();
	// float okExtra = TRUE;
	okExtra = G->TRUE_;
	// vr_ag_strike_where = 0;
	G->vr_ag_strike_where = 0.0f;
	// p.weapon = WID_FIST;
	Ent (p).set (&qfields::weapon, 0.0f);
	// if((c <= 6) || (c == 14))
	if ((c <= 6.0f) || (c == 14.0f))
	{
		// vector at = bar;
		at = bar;
		// if(c == 4)
		if (c == 4.0f)
		{
			// VR_AGS_HandLine(g, w);
			qc::VR_AGS_HandLine (g_, Ent (w));
			// at = vr_ags_hb;
			at = G->vr_ags_hb;
			// (ogrepress: the middle of its drawn forearm, no part of its hand: this one is a blow on its body)
			const glm::vec3 fore = bi::disarmhull (g_,
			                                       E (w)->vr_ag_left != 0.0f ? 26.0f : 25.0f,
			                                       glm::vec3 (0.0f),
			                                       glm::vec3 (0.0f),
			                                       0.0f);
			if (qbi::vlen (fore - G->vr_ags_ha) < 48.0f)
				at = fore + qbi::normalize (fore - (wa + wb) * 0.5f) * 2.0f;
			// extra = sprintf(", %.1f units off its weapon's line", VR_AG_SegDist(at, at, wa, wb));
			F (OFS_RETURN) = qc::VR_AG_SegDist (at, at, wa, wb);
			extra = bi::sprintf (qstr::n1f_units_off_its_weapon_s, F (OFS_RETURN)).id ();
		}
		// if(c == 6) { sp = 2; step = 2 * VRMetersToUnits() / 72; }
		if (c == 6.0f)
		{
			sp = 2.0f;
			t0 = 2.0f * qc::VRMetersToUnits ();
			step = t0 / 72.0f;
		}
		// VR_AGST_Blow(at + side * step * 0.5, '0 0 0', at - side * step * 0.5, '0 0 0', 1, side * -1, sp, c != 5, VR_MTHING_FIST);
		F (54559) = G->cVR_OffHand;
		QCALL (qc::VR_AGST_Blow,
		       at + ((side * step) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       at - ((side * step) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       1.0f,
		       side * -1.0f,
		       sp,
		       float (c != 5.0f));
		// expectDis = (c != 2 && c != 5 && c != 6);
		t0 = (c != 2.0f) && (c != 5.0f);
		expectDis = t0 && (c != 6.0f) && (c != 4.0f);
		// expectParry = (c == 2);
		expectParry = c == 2.0f;
		// VR_AG_WeaponStruck(g, w);
		qc::VR_AG_WeaponStruck (g_, Ent (w));
		// else if(c == 7)
	}
	else
	{
		switch (qcpp_case (c))
		{
			case 7:
				// p.weapon = WID_SHOTGUN;
				Ent (p).set (&qfields::weapon, 4.0f);
				// vector g0 = bar + side * 22;
				g0 = bar + (side * 22.0f);
				// vector g1 = bar - side * 2;
				g1 = bar - (side * 2.0f);
				// VR_AGST_Blow(g0 + up * (step + 1.5), g1 + up * (step + 1.5), g0 + up * 1.5, g1 + up * 1.5, 2, up * -1, sp, TRUE, VR_MTHING_GUN);
				v0 = g0 + (up * (step + 1.5f));
				F (54559) = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
				QCALL (qc::VR_AGST_Blow,
				       v0,
				       g1 + (up * (step + 1.5f)),
				       g0 + (up * 1.5f),
				       g1 + (up * 1.5f),
				       2.0f,
				       up * -1.0f,
				       sp,
				       G->TRUE_);
				// VR_AG_WeaponStruck(g, w);
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				// p.weapon = WID_FIST;
				Ent (p).set (&qfields::weapon, 0.0f);
				// else if(c == 8)
				break;
			case 8:
				// vector f = bar + up * 13;
				f = bar + (up * 13.0f);
				// VR_AGST_Blow(f + side * step * 0.5, '0 0 0', f - side * step * 0.5, '0 0 0', 1, side * -1, sp, TRUE, VR_MTHING_FIST);
				F (54559) = G->cVR_OffHand;
				QCALL (qc::VR_AGST_Blow,
				       f + ((side * step) * 0.5f),
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       f - ((side * step) * 0.5f),
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       1.0f,
				       side * -1.0f,
				       sp,
				       G->TRUE_);
				// float alone = VR_AG_StrikeMeets(g, w, p, cVR_MainHand);
				alone = qc::VR_AG_StrikeMeets (g_, Ent (w), Ent (p), G->TRUE_);
				// vr_agst_crate = spawn();
				G->vr_agst_crate = Ent (bi::spawn ().ofs ());
				// vr_agst_crate.classname = "vr_agst_crate";
				G->vr_agst_crate.set (&qfields::classname, qstr::vr_agst_crate);
				// vr_agst_crate.flags = FL_FORCEGRABBABLE;
				G->vr_agst_crate.set (&qfields::flags, G->FL_FORCEGRABBABLE_);
				// setsize(vr_agst_crate, '-12 -12 -12', '12 12 12');
				bi::setsize (G->vr_agst_crate, glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
				// setorigin(vr_agst_crate, bar - side * step * 0.5 + up * 1);
				bi::setorigin (G->vr_agst_crate, (bar - ((side * step) * 0.5f)) + (up * 1.0f));
				// VR_Hand_Take(p, cVR_MainHand, vr_agst_crate);
				qc::VR_Hand_Take (Ent (p), G->TRUE_, G->vr_agst_crate);
				// extra = sprintf(", the fist alone met it: %s", alone >= 0 ? "yes" : "no");
				if (alone >= 0.0f)
				{
					ternary = qstr::yes.id ();
				}
				else
				{
					ternary = qstr::no.id ();
				}
				extra = bi::sprintf (qstr::the_fist_alone_met_it_s, ternary).id ();
				// VR_AG_WeaponStruck(g, w);
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				// VR_Hand_Release(p, cVR_MainHand, "test");
				qc::VR_Hand_Release (Ent (p), G->TRUE_, qstr::test);
				// remove(vr_agst_crate);
				bi::remove (G->vr_agst_crate);
				// vr_agst_crate = world;
				G->vr_agst_crate = G->world;
				// expectDis = alone < 0;
				expectDis = alone < 0.0f;
				// else if(c == 9)
				break;
			case 9:
				// entity t = VR_AGPT_Weapon(WID_NAILGUN, bar + side * 4, FALSE);
				t = qc::VR_AGPT_Weapon (6.0f, bar + (side * 4.0f), G->cVR_OffHand).ofs ();
				// setorigin(t, bar + side * 4);
				bi::setorigin (Ent (t), bar + (side * 4.0f));
				// t.velocity = side * -14 * VRMetersToUnits();
				v0 = side * -14.0f;
				v0 = v0 * qc::VRMetersToUnits ();
				Ent (t).set (&qfields::velocity, v0);
				// t.movetype = MOVETYPE_FLY;
				Ent (t).set (&qfields::movetype, G->AID_LAVA_NAILS_);
				// VR_AG_WeaponStruck(g, w);
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				// extra = sprintf(", %.1f kg", VR_Thrown_Mass(t));
				F (OFS_RETURN) = qc::VR_Thrown_Mass (Ent (t));
				extra = bi::sprintf (qstr::n1f_kg, F (OFS_RETURN)).id ();
				// else if(c == 10)
				break;
			case 10:
				// VR_AGS_HandLine(g, w);
				qc::VR_AGS_HandLine (g_, Ent (w));
				// vector toBody = (g.absmin + g.absmax) * 0.5 - vr_ags_ha;
				toBody = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - G->vr_ags_ha;
				// toBody_z = 0;
				toBody.z = 0.0f;
				// vector c11 = vr_ags_ha + normalize(vr_ags_hb - vr_ags_ha) * 6 - normalize(toBody) * 6;
				v0 = qbi::normalize (G->vr_ags_hb - G->vr_ags_ha) * 2.0f;
				v0 = G->vr_ags_ha + v0;
				v1 = qbi::normalize (toBody) * 6.0f;
				c11 = v0 - v1;
				// float hs = w.vr_ag_left ? 2 : 1;
				if (E (w)->vr_ag_left != 0.0f)
				{
					ternary_77554 = 2.0f;
				}
				else
				{
					ternary_77554 = 1.0f;
				}
				hs = ternary_77554;
				// vector hq = disarmhull(g, hs, c11, c11, 0);
				hq = bi::disarmhull (g_, hs, c11, c11, 0.0f);
				// if(hq_z > 0)
				if (hq.z > 0.0f)
				{
					// c11 = disarmhull(g, hs + 20, '0 0 0', '0 0 0', 0);
					c11 = bi::disarmhull (g_, hs + 20.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
				}
				// entity t2 = VR_AGPT_Weapon(WID_NAILGUN, c11, FALSE);
				t2 = qc::VR_AGPT_Weapon (6.0f, c11, G->cVR_OffHand).ofs ();
				// setorigin(t2, c11);
				bi::setorigin (Ent (t2), c11);
				// t2.velocity = normalize(toBody) * -14 * VRMetersToUnits();
				v0 = qbi::normalize (toBody) * -14.0f;
				v0 = v0 * qc::VRMetersToUnits ();
				Ent (t2).set (&qfields::velocity, v0);
				// t2.movetype = MOVETYPE_FLY;
				Ent (t2).set (&qfields::movetype, G->AID_LAVA_NAILS_);
				// t2.owner = p;
				Ent (t2).set (&qfields::owner, Ent (p));
				// float h0 = g.health;
				h0 = E (g_)->health;
				// entity was = self;
				// self = t2;
				{
					const SelfScope selfScope {Ent (t2)};
					// PositionalDamage(g, t2.origin, normalize(toBody));
					qc::PositionalDamage (game::self (), g_, E (t2)->origin, qbi::normalize (toBody));
					// T_Damage(g, t2, p, 5);
					qc::T_Damage (g_, Ent (t2), Ent (p), 5.0f);
					// self = was;
				}
				// extra = sprintf(", %g damage, %.1f kg, aimed %.2f off its hand, struck %.2f off (hand hull %g)", h0 - g.health,
				t0 = h0 - E (g_)->health;
				// VR_Thrown_Mass(t2), VR_AG_BlowGap(g, w, c11), VR_AG_BlowGap(g, w, vr_hr_at), hq_z);
				t1 = qc::VR_Thrown_Mass (Ent (t2));
				t2_77585 = qc::VR_AG_BlowGap (g_, Ent (w), c11);
				F (OFS_RETURN) = qc::VR_AG_BlowGap (g_, Ent (w), G->vr_hr_at);
				extra = bi::sprintf (qstr::g_damage_1f_kg_aimed_2f, t0, t1, t2_77585, F (OFS_RETURN), hq.z).id ();
				// else
				// if(c == 11)
				break;
			default:
				if (c == 11.0f)
				{
					// a = VR_AGPT2_At(g, [6, -14, -16]);
					a = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, -14.0f, -16.0f));
					// b = VR_AGPT2_At(g, [6, 14, -16]);
					b = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, 14.0f, -16.0f));
					// bodyAt = VR_AGPT2_At(g, [2, 0, -16]);
					bodyAt = qc::VR_AGPT2_At (g_, glm::vec3 (2.0f, 0.0f, -16.0f));
					// expectDis = FALSE;
					expectDis = G->cVR_OffHand;
					// else
					// a = bar + side * step * 0.5;
				}
				else
				{
					a = bar + ((side * step) * 0.5f);
					// b = bar - side * step * 0.5;
					b = bar - ((side * step) * 0.5f);
					// bodyAt = VR_AGPT2_At(g, VR_AGPar_Chest(g));
					bodyAt = qc::VR_AGPT2_At (g_, qc::VR_AGPar_Chest (g_));
					// expectDis = c == 12;
					expectDis = c == 12.0f;
					// expectParry = c == 13;
					expectParry = c == 13.0f;
					// VR_AGST_Blow(a, '0 0 0', b, '0 0 0', 1, normalize(b - a), sp, TRUE, VR_MTHING_FIST);
				}
				QSETV (OFS_RETURN, qbi::normalize (b - a));
				F (54559) = G->cVR_OffHand;
				QCALL (qc::VR_AGST_Blow,
				       a,
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       b,
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       1.0f,
				       QV (OFS_RETURN),
				       sp,
				       G->TRUE_);
				// dmg = VR_AGST_Melee(g, bodyAt, normalize(b - a));
				dmg = qc::VR_AGST_Melee (g_, bodyAt, qbi::normalize (b - a));
				// float kept = 20 * cvar_hget(cvarh_vr_agrunt_parry_damage);
				kept = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
				// extra = sprintf(", %g damage (unparried %g, parried %g)", dmg, vr_agpt2_expect, kept);
				extra = bi::sprintf (qstr::g_damage_unparried_g_parried_g, dmg, G->vr_agpt2_expect, kept).id ();
				// if(expectParry)
				if (expectParry != 0.0f)
				{
					// okExtra = fabs(dmg - kept) < 0.01;
					okExtra = qbi::fabs (dmg - kept) < 0.00999999978f;
					// else if(c == 11)
				}
				else if (c == 11.0f)
				{
					// okExtra = (fabs(dmg - vr_agpt2_expect) < 0.01 && dmg > 0);
					t0 = qbi::fabs (dmg - G->vr_agpt2_expect) < 0.00999999978f;
					okExtra = t0 && (dmg > 0.0f);
					// else
					// okExtra = dmg > kept + 0.01;
				}
				else
				{
					okExtra = dmg > (kept + 0.00999999978f);
					// float disarmed = !g.vr_ag_prop;
				}
				break;
		}
	}
	disarmed = QCPP_ENOT (E (g_)->vr_ag_prop);
	// float parried = vr_agpar_n - n0;
	parried = G->vr_agpar_n - n0;
	// float okDis = disarmed == expectDis;
	okDis = disarmed == expectDis;
	// float okParry = (parried > 0) == expectParry;
	okParry = c == 4.0f || (parried > 0.0f) == expectParry; // (its parry may meet a fist by its weapon)
	// if(c == 4)
	if (c == 4.0f)
	{
		// (its forearm is neither its hand nor its weapon: nothing met)
		okExtra = G->vr_ag_strike_where == 0.0f;
	}
	// float ok = okDis && okParry && okExtra;
	ok = (okDis && okParry) && okExtra;
	// extra = sprintf("%s [%g%g%g]", extra, okDis, okParry, okExtra);
	extra = bi::sprintf (qstr::s_g_g_g, extra, okDis, okParry, okExtra).id ();
	// string want = expectParry ? "parried" : "neither";
	if (expectParry != 0.0f)
	{
		ternary_77577 = qstr::parried.id ();
	}
	else
	{
		ternary_77577 = qstr::neither.id ();
	}
	want = ternary_77577;
	// if(expectDis)
	if (expectDis != 0.0f)
	{
		// want = "disarmed";
		want = qstr::disarmed.id ();
	}
	// string got = sprintf("%s, parried %g, strikes disarmed %g, %g clatter", disarmed ? "disarmed" : "armed", parried,
	if (disarmed != 0.0f)
	{
		ternary_77579 = qstr::disarmed.id ();
	}
	else
	{
		ternary_77579 = qstr::armed.id ();
		// vr_ag_strike_dis - d0, vr_ag_feedbacks - fb);
	}
	got = bi::sprintf (qstr::s_parried_g_strikes_disarmed_g, ternary_77579, parried, G->vr_ag_strike_dis - d0, G->vr_ag_feedbacks - fb)
	          .id ();
	// VR_AGT_Check(sprintf("strike %s: %s%s; expected %s (%s)", VR_AGST_Name(c), got, extra, want, vr_ag_strike_why), ok);
	I (OFS_RETURN) = qc::VR_AGST_Name (c).id ();
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::strike_s_s_s_expected_s, F (OFS_RETURN), got, extra, want, G->vr_ag_strike_why)
	                               .bits ())),
	                  ok);
	// };
}

// vr_armedgrunt_strike_test.qc:309
void VR_AGST_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Frame);
	float beat, scaled, t0;
	int p, g_, ternary, ternary_77504, t1;
	// entity p = vr_agt_player;
	p = G->vr_agt_player.ofs ();
	// entity g = vr_agt_grunt;
	g_ = G->vr_agt_grunt.ofs ();
	// if(vr_agt_step == 0)
	if (G->vr_agt_step == 0.0f)
	{
		// if(vr_agst_case == 0)
		if (G->vr_agst_case == 0.0f)
		{
			// vr_agst_keep_beat = cvar_hget(cvarh_vr_agrunt_strike_beat);
			G->vr_agst_keep_beat = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat);
			// vr_agst_keep_parry = cvar_hget(cvarh_vr_agrunt_parry);
			G->vr_agst_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
			// vr_agst_keep_scale = cvar_hget(cvarh_vr_timescale);
			G->vr_agst_keep_scale = qbi::cvar_hget (G->cvarh_vr_timescale);
			// vr_agst_keep_armor = cvar_hget(cvarh_vr_agarmor_rule);
			G->vr_agst_keep_armor = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
			// cvar_set("vr_agrunt_parry", "1");
			bi::cvar_set (qstr::vr_agrunt_parry, qstr::n1);
			// cvar_set("vr_agarmor_rule", "0");
			bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
			// p.flags = p.flags | FL_NOTARGET;
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)G->VR_HANDGUARD_MAIN_));
		}
		// if(vr_agst_case >= VR_AGST_CASES)
		if (G->vr_agst_case >= G->VR_GRAB_AMMO_POUCH_)
		{
			// VR_AGST_End();
			qc::VR_AGST_End ();
			// return;
			return;
		}
		// VR_AGPT_Clear();
		qc::VR_AGPT_Clear ();
		// VR_AGPT_EmptyHand(p);
		qc::VR_AGPT_EmptyHand (Ent (p));
		// cvar_set("vr_timescale", vr_agst_case == 14 ? "0.3" : "1");
		if (G->vr_agst_case == 14.0f)
		{
			ternary = qstr::n0_3.id ();
		}
		else
		{
			ternary = qstr::n1.id ();
		}
		bi::cvar_set (qstr::vr_timescale, Str (ternary));
		// float beat = vr_agst_keep_beat;
		beat = G->vr_agst_keep_beat;
		// if(vr_agst_case == 3)
		if (G->vr_agst_case == 3.0f)
		{
			// beat = 1;
			beat = 1.0f;
			// else if(vr_agst_case == 2 || vr_agst_case == 13)
		}
		else if ((G->vr_agst_case == 2.0f) || (G->vr_agst_case == 13.0f))
		{
			// beat = 0;
			beat = 0.0f;
		}
		// localcmd(sprintf("tune vr_agrunt_strike_beat %g\n", beat));
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, beat));
		// vr_agt_grunt = VR_AGT_Spawn(WID_SHOTGUN, 60);
		G->vr_agt_grunt = qc::VR_AGT_Spawn (4.0f, 60.0f);
		// vr_agst_until = time + 5;
		G->vr_agst_until = G->time + 5.0f;
		// vr_agt_step = 1;
		G->vr_agt_step = 1.0f;
		// return;
		return;
	}
	// if(vr_agt_step == 1)
	if (G->vr_agt_step == 1.0f)
	{
		// float scaled = vr_agst_case == 14 ? vr_hand_time_scale > 0 && vr_hand_time_scale <= 0.31 : vr_hand_time_scale >= 0.99 || vr_hand_time_scale <= 0;
		if (G->vr_agst_case == 14.0f)
		{
			ternary_77504 = QI ((G->vr_hand_time_scale > 0.0f) && (G->vr_hand_time_scale <= 0.310000002f));
		}
		else
		{
			ternary_77504 = QI ((G->vr_hand_time_scale >= 0.99000001f) || (G->vr_hand_time_scale <= 0.0f));
		}
		scaled = QF (ternary_77504);
		// if(!(g.takedamage && g.vr_ag_prop && g.vr_ag_prop.vr_ag_was_n >= 1 && scaled))
		t0 = E (g_)->takedamage;
		t1 = E (g_)->vr_ag_prop.ofs ();
		t0 = t0 && QF (t1);
		if (QI (t0))
		{
			t1 = QI (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f);
		}
		if (!((t0 && QF (t1)) && scaled))
		{
			// if(time > vr_agst_until)
			if (G->time > G->vr_agst_until)
			{
				// VR_AGT_Check(sprintf("strike %s: timed out (takedamage %g, weapon %g, hand time scale %g)", VR_AGST_Name(vr_agst_case),
				I (OFS_RETURN) = qc::VR_AGST_Name (G->vr_agst_case).id ();
				// g.takedamage, g.vr_ag_prop != world, vr_hand_time_scale), FALSE);
				F (OFS_PARM0) = bi::sprintf (qstr::strike_s_timed_out_takedamage_g,
				                             F (OFS_RETURN),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world),
				                             G->vr_hand_time_scale)
				                    .bits ();
				F (OFS_PARM1) = G->cVR_OffHand;
				QCPP_CALL (720286, 2, qct::VR_AGT_Check);
				// vr_agt_step = 2;
				G->vr_agt_step = 2.0f;
			}
			// return;
			return;
		}
		// VR_AGST_Strike(g, vr_agst_case);
		qc::VR_AGST_Strike (Ent (g_), G->vr_agst_case);
		// vr_agt_step = 2;
		G->vr_agt_step = 2.0f;
		// return;
		return;
	}
	// VR_AGT_Remove(g);
	qc::VR_AGT_Remove (Ent (g_));
	// vr_agt_grunt = world;
	G->vr_agt_grunt = G->world;
	// vr_agst_case = vr_agst_case + 1;
	G->vr_agst_case = G->vr_agst_case + 1.0f;
	// vr_agt_step = 0;
	G->vr_agt_step = 0.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AGST_Name ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGST_Name (F (OFS_PARM0)).id ();
}
void VR_AGST_Hold ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Hold (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGST_Melee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGST_Melee (Ent (I (OFS_PARM0)), QV (OFS_PARM1), QV (OFS_PARM2));
}
void VR_AGST_End ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_End ();
	QCPP_DONEG ();
}
void VR_AGST_Strike ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Strike (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGST_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGST_Frame ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
