// vr_armedgrunt_strike_test.cpp -- the game code of QuakeC's vr_armedgrunt_strike_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_entry.h"
#include "game_consts.h"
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
#include "vr/vr_weapon_ids.h"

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
constexpr int SUB_Null = 879;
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
	if (c == 0.0f)
	{
		return qstr::fist_on_its_barrel_unaware;
	}
	if (c == 1.0f)
	{
		return qstr::fist_on_its_barrel_caught_out;
	}
	if (c == 2.0f)
	{
		return qstr::fist_into_its_raised_parry_beat;
	}
	if (c == 3.0f)
	{
		return qstr::fist_into_its_raised_parry_beat_2;
	}
	if (c == 4.0f)
	{
		return qstr::fist_on_its_forearm_caught_out;
	}
	if (c == 5.0f)
	{
		return qstr::open_hand_reaching_for_its_barrel;
	}
	if (c == 6.0f)
	{
		return qstr::a_2_m_s_push_on;
	}
	if (c == 7.0f)
	{
		return qstr::a_held_shotgun_bashed_through_its;
	}
	if (c == 8.0f)
	{
		return qstr::a_carried_crate_swung_into_its;
	}
	if (c == 9.0f)
	{
		return qstr::a_gun_thrown_across_its_barrel;
	}
	if (c == 10.0f)
	{
		return qstr::a_gun_thrown_at_its_gun;
	}
	if (c == 11.0f)
	{
		return qstr::the_melee_s_punch_on_its;
	}
	if (c == 12.0f)
	{
		return qstr::the_melee_s_punch_through_its;
	}
	if (c == 13.0f)
	{
		return qstr::the_melee_s_punch_through_its_2;
	}
	return qstr::fist_on_its_barrel_caught_out_2;
}

// vr_armedgrunt_strike_test.qc:54
void VR_AGST_Hold (Ent g_, float state)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Hold);
	float ternary_77502, ternary_77503;
	int ternary;
	g_.set (&qfields::think, game::Fn (fnum::SUB_Null));
	g_.set (&qfields::nextthink, -1.0f);
	g_.set (&qfields::health, 1000.0f);
	g_.set (&qfields::pain_finished, 0.0f);
	g_.set (&qfields::vr_ag_act, 0.0f);
	if (state > 0.0f)
	{
		ternary = G->vr_agt_player.ofs ();
	}
	else
	{
		ternary = G->world.ofs ();
	}
	g_.set (&qfields::enemy, Ent (ternary));
	if (state == 2.0f)
	{
		ternary_77502 = G->time - 0.200000003f;
	}
	else
	{
		ternary_77502 = -1.0f;
	}
	g_.set (&qfields::vr_agpar_ready, ternary_77502);
	if (state == 2.0f)
	{
		ternary_77503 = 1.0f;
	}
	else
	{
		ternary_77503 = 0.0f;
	}
	g_.set (&qfields::vr_agpar_w, ternary_77503);
	g_.set (&qfields::vr_agpar_seen, G->time);
	g_.set (&qfields::vr_agpar_tby, G->vr_agt_player);
	qc::VR_AgArmor_Give (g_, 0.0f, 0.0f);
}

// vr_armedgrunt_strike_test.qc:73
void VR_AGST_Blow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Blow);
	float n = F (OFS_PARM4);
	float sp = F (OFS_PARM6);
	float closed = F (OFS_PARM7);
	int b;
	glm::vec3 a0 = QV (OFS_PARM0);
	glm::vec3 a1 = QV (OFS_PARM1);
	glm::vec3 b0 = QV (OFS_PARM2);
	glm::vec3 b1 = QV (OFS_PARM3);
	glm::vec3 dir = QV (OFS_PARM5);
	// void(vector a0, vector a1, vector b0, vector b1, float n, vector dir, float sp, float closed, float thing) VR_AGST_Blow =
	float thing = F (54559);
	int pl = G->vr_agt_player.ofs ();
	{
		const SelfScope selfScope {Ent (pl)};
		b = qc::VR_Blow (game::self (), qk::cVR_MainHand).ofs ();
	}
	Ent (b).set (&qfields::mh_thing, thing);
	Ent (b).set (&qfields::mh_time, G->time);
	Ent (b).set (&qfields::mh_fast, sp);
	Ent (b).set (&qfields::mh_fresh, 1.0f);
	Ent (b).set (&qfields::mh_dt, 0.013888889f);
	Ent (b).set (&qfields::mh_lenient, 1.0f);
	Ent (b).set (&qfields::mh_vfar_last, dir * sp);
	Ent (b).set (&qfields::mh_vgrip_last, dir * sp);
	Ent (b).set (&qfields::mh_n, n);
	QSETV3 (b, fld::mh_pp, 719602, a0);
	QSETV3 (b, I (g::mh_pp + 3), 719604, a1);
	QSETV3 (b, fld::mh_cp, 719606, b0);
	QSETV3 (b, I (g::mh_cp + 3), 719608, b1);
	Ent (pl).set (&qfields::handpos, b0);
	glm::vec3 v0 = dir * sp;
	Ent (pl).set (&qfields::handvel, v0 * (1.0f / (G->vr_hand_time_scale > 0.0f ? G->vr_hand_time_scale : 1.0f)));
	Ent (pl).set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	Ent (pl).set (&qfields::vrbits0,
	              E (pl)->vrbits0 - (float)((int)E (pl)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	if (closed != 0.0f)
	{
		Ent (pl).set (&qfields::vrbits0, (float)((int)E (pl)->vrbits0 | (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	}
	Ent (pl).set (&qfields::vr_ag_knock_at, 0.0f);
	QCPP_DONE ();
	return;
}

// vr_armedgrunt_strike_test.qc:107
float VR_AGST_Melee (Ent g_, glm::vec3 at, glm::vec3 dir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Melee);
	int p = G->vr_agt_player.ofs ();
	float mult = qc::VR_Melee_Positional (g_, at, dir);
	G->vr_agpt2_expect = qc::VR_Melee_CapDamage (20.0f * mult, mult);
	float h0 = E (g_)->health;
	{
		const SelfScope selfScope {Ent (p)};
		qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, qk::cVR_MainHand, at, dir);
		qc::T_Damage_VRMelee (g_, Ent (p), Ent (p), 20.0f);
		qc::VR_Hit_End ();
	}
	return h0 - E (g_)->health;
}

// vr_armedgrunt_strike_test.qc:122
void VR_AGST_End ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_End);
	int p = G->vr_agt_player.ofs ();
	// (a tunable: set by `tune`)
	bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, G->vr_agst_keep_beat));
	bi::cvar_set (qstr::vr_agrunt_parry, Str (QI (bi::ftos (G->vr_agst_keep_parry).bits ())));
	bi::cvar_set (qstr::vr_timescale, Str (QI (bi::ftos (G->vr_agst_keep_scale).bits ())));
	bi::cvar_set (qstr::vr_agarmor_rule, Str (QI (bi::ftos (G->vr_agst_keep_armor).bits ())));
	qc::VR_AGPT_Clear ();
	Ent (p).set (&qfields::flags, E (p)->flags - (float)((int)E (p)->flags & (int)qk::FL_NOTARGET));
	Ent (p).set (&qfields::vrbits0, E (p)->vrbits0 - (float)((int)E (p)->vrbits0 & (int)qk::QVR_VRBITS0_MAINHAND_GRABBING));
	G->vr_agst_case = 0.0f;
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
}

// vr_armedgrunt_strike_test.qc:137
void VR_AGST_Strike (Ent g_, float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Strike);
	float t91, t92;
	float alone, hs, h0, kept, t0, t1, t2_77585;
	int t, t2;
	glm::vec3 g0, g1, f, toBody, c11, hq, a, b, bodyAt, v0;
	int p = G->vr_agt_player.ofs ();
	int w = E (g_)->vr_ag_prop.ofs ();
	qc::VR_AG_WeaponLine (Ent (w));
	glm::vec3 wa = G->vr_ag_wa;
	glm::vec3 wb = G->vr_ag_wb;
	glm::vec3 along = qbi::normalize (wb - wa);
	glm::vec3 side = qbi::normalize (qc::VR_Cross (along, glm::vec3 (0.0f, 0.0f, 1.0f)));
	glm::vec3 up = qbi::normalize (qc::VR_Cross (side, along));
	// (on its barrel, away from its hand)
	glm::vec3 bar = wa + ((wb - wa) * 0.75f);
	// (a 6 m/s blow's way in a frame: 3.3 units)
	float step = (6.0f * qc::VRMetersToUnits ()) / 72.0f;
	float n0 = G->vr_agpar_n;
	float d0 = G->vr_ag_strike_dis;
	float fb = G->vr_ag_feedbacks;
	float sp = 6.0f;
	float state = 1.0f;
	if ((c == 0.0f) || (c == 6.0f) || (c == 9.0f) || (c == 10.0f))
	{
		state = 0.0f;
	}
	if ((c == 2.0f) || (c == 3.0f) || (c == 13.0f))
	{
		state = 2.0f;
	}
	qc::VR_AGST_Hold (g_, state);
	float expectDis = 1.0f;
	float expectParry = 0.0f;
	float dmg = -1.0f;
	int extra = qstr::empty.id ();
	float okExtra = 1.0f;
	G->vr_ag_strike_where = 0.0f;
	Ent (p).set (&qfields::weapon, WID_FIST);
	if ((c <= 6.0f) || (c == 14.0f))
	{
		glm::vec3 at = bar;
		if (c == 4.0f)
		{
			qc::VR_AGS_HandLine (g_, Ent (w));
			at = G->vr_ags_hb;
			// (ogrepress: the middle of its drawn forearm, no part of its hand: this one is a blow on its body)
			const glm::vec3 fore = bi::disarmhull (g_,
			                                       E (w)->vr_ag_left != 0.0f ? 26.0f : 25.0f,
			                                       glm::vec3 (0.0f),
			                                       glm::vec3 (0.0f),
			                                       0.0f);
			if (qbi::vlen (fore - G->vr_ags_ha) < 48.0f)
				at = fore + qbi::normalize (fore - (wa + wb) * 0.5f) * 2.0f;
			float t90 = qc::VR_AG_SegDist (at, at, wa, wb);
			extra = bi::sprintf (qstr::n1f_units_off_its_weapon_s, t90).id ();
		}
		if (c == 6.0f)
		{
			sp = 2.0f;
			step = (2.0f * qc::VRMetersToUnits ()) / 72.0f;
		}
		// VR_AGST_Blow(at + side * step * 0.5, '0 0 0', at - side * step * 0.5, '0 0 0', 1, side * -1, sp, c != 5, VR_MTHING_FIST);
		F (54559) = 0.0f;
		QCALL (qc::VR_AGST_Blow,
		       at + ((side * step) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       at - ((side * step) * 0.5f),
		       glm::vec3 (0.0f, 0.0f, 0.0f),
		       1.0f,
		       side * -1.0f,
		       sp,
		       float (c != 5.0f));
		expectDis = (c != 2.0f) && (c != 5.0f) && (c != 6.0f) && (c != 4.0f);
		expectParry = c == 2.0f;
		qc::VR_AG_WeaponStruck (g_, Ent (w));
	}
	else
	{
		switch (qcpp_case (c))
		{
			case 7:
				Ent (p).set (&qfields::weapon, WID_SHOTGUN);
				g0 = bar + (side * 22.0f);
				g1 = bar - (side * 2.0f);
				v0 = g0 + (up * (step + 1.5f));
				F (54559) = qk::VR_MTHING_GUN;
				QCALL (qc::VR_AGST_Blow, v0, g1 + (up * (step + 1.5f)), g0 + (up * 1.5f), g1 + (up * 1.5f), 2.0f, up * -1.0f, sp, 1.0f);
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				Ent (p).set (&qfields::weapon, WID_FIST);
				break;
			case 8:
				f = bar + (up * 13.0f);
				// VR_AGST_Blow(f + side * step * 0.5, '0 0 0', f - side * step * 0.5, '0 0 0', 1, side * -1, sp, TRUE, VR_MTHING_FIST);
				F (54559) = 0.0f;
				QCALL (qc::VR_AGST_Blow,
				       f + ((side * step) * 0.5f),
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       f - ((side * step) * 0.5f),
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       1.0f,
				       side * -1.0f,
				       sp,
				       1.0f);
				alone = qc::VR_AG_StrikeMeets (g_, Ent (w), Ent (p), qk::cVR_MainHand);
				G->vr_agst_crate = Ent (bi::spawn ().ofs ());
				G->vr_agst_crate.set (&qfields::classname, qstr::vr_agst_crate);
				G->vr_agst_crate.set (&qfields::flags, qk::FL_FORCEGRABBABLE);
				bi::setsize (G->vr_agst_crate, glm::vec3 (-12.0f, -12.0f, -12.0f), glm::vec3 (12.0f, 12.0f, 12.0f));
				bi::setorigin (G->vr_agst_crate, (bar - ((side * step) * 0.5f)) + (up * 1.0f));
				qc::VR_Hand_Take (Ent (p), qk::cVR_MainHand, G->vr_agst_crate);
				extra = bi::sprintf (qstr::the_fist_alone_met_it_s, alone >= 0.0f ? qstr::yes.id () : qstr::no.id ()).id ();
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				qc::VR_Hand_Release (Ent (p), qk::cVR_MainHand, qstr::test);
				bi::remove (G->vr_agst_crate);
				G->vr_agst_crate = G->world;
				expectDis = alone < 0.0f;
				break;
			case 9:
				t = qc::VR_AGPT_Weapon (WID_NAILGUN, bar + (side * 4.0f), 0.0f).ofs ();
				bi::setorigin (Ent (t), bar + (side * 4.0f));
				v0 = side * -14.0f;
				Ent (t).set (&qfields::velocity, v0 * qc::VRMetersToUnits ());
				Ent (t).set (&qfields::movetype, qk::MOVETYPE_FLY);
				qc::VR_AG_WeaponStruck (g_, Ent (w));
				t91 = qc::VR_Thrown_Mass (Ent (t));
				extra = bi::sprintf (qstr::n1f_kg, t91).id ();
				break;
			case 10:
				qc::VR_AGS_HandLine (g_, Ent (w));
				toBody = ((E (g_)->absmin + E (g_)->absmax) * 0.5f) - G->vr_ags_ha;
				toBody.z = 0.0f;
				c11 = (G->vr_ags_ha + (qbi::normalize (G->vr_ags_hb - G->vr_ags_ha) * 2.0f)) -
				      (qbi::normalize (toBody) * 6.0f);
				hs = E (w)->vr_ag_left != 0.0f ? 2.0f : 1.0f;
				hq = bi::disarmhull (g_, hs, c11, c11, 0.0f);
				if (hq.z > 0.0f)
				{
					c11 = bi::disarmhull (g_, hs + 20.0f, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f), 0.0f);
				}
				t2 = qc::VR_AGPT_Weapon (WID_NAILGUN, c11, 0.0f).ofs ();
				bi::setorigin (Ent (t2), c11);
				v0 = qbi::normalize (toBody) * -14.0f;
				Ent (t2).set (&qfields::velocity, v0 * qc::VRMetersToUnits ());
				Ent (t2).set (&qfields::movetype, qk::MOVETYPE_FLY);
				Ent (t2).set (&qfields::owner, Ent (p));
				h0 = E (g_)->health;
				{
					const SelfScope selfScope {Ent (t2)};
					qc::PositionalDamage (game::self (), g_, E (t2)->origin, qbi::normalize (toBody));
					qc::T_Damage (g_, Ent (t2), Ent (p), 5.0f);
				}
				t0 = h0 - E (g_)->health;
				t1 = qc::VR_Thrown_Mass (Ent (t2));
				t2_77585 = qc::VR_AG_BlowGap (g_, Ent (w), c11);
				t92 = qc::VR_AG_BlowGap (g_, Ent (w), G->vr_hr_at);
				extra = bi::sprintf (qstr::g_damage_1f_kg_aimed_2f, t0, t1, t2_77585, t92, hq.z).id ();
				break;
			default:
				if (c == 11.0f)
				{
					a = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, -14.0f, -16.0f));
					b = qc::VR_AGPT2_At (g_, glm::vec3 (6.0f, 14.0f, -16.0f));
					bodyAt = qc::VR_AGPT2_At (g_, glm::vec3 (2.0f, 0.0f, -16.0f));
					expectDis = 0.0f;
				}
				else
				{
					a = bar + ((side * step) * 0.5f);
					b = bar - ((side * step) * 0.5f);
					bodyAt = qc::VR_AGPT2_At (g_, qc::VR_AGPar_Chest (g_));
					expectDis = c == 12.0f;
					expectParry = c == 13.0f;
					// VR_AGST_Blow(a, '0 0 0', b, '0 0 0', 1, normalize(b - a), sp, TRUE, VR_MTHING_FIST);
				}
				QSETV (OFS_RETURN, qbi::normalize (b - a));
				F (54559) = 0.0f;
				QCALL (qc::VR_AGST_Blow,
				       a,
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       b,
				       glm::vec3 (0.0f, 0.0f, 0.0f),
				       1.0f,
				       QV (OFS_RETURN),
				       sp,
				       1.0f);
				dmg = qc::VR_AGST_Melee (g_, bodyAt, qbi::normalize (b - a));
				kept = 20.0f * qbi::cvar_hget (G->cvarh_vr_agrunt_parry_damage);
				extra = bi::sprintf (qstr::g_damage_unparried_g_parried_g, dmg, G->vr_agpt2_expect, kept).id ();
				if (expectParry != 0.0f)
				{
					okExtra = qbi::fabs (dmg - kept) < 0.00999999978f;
				}
				else if (c == 11.0f)
				{
					okExtra = (qbi::fabs (dmg - G->vr_agpt2_expect) < 0.00999999978f) && (dmg > 0.0f);
				}
				else
				{
					okExtra = dmg > (kept + 0.00999999978f);
				}
				break;
		}
	}
	float disarmed = QCPP_ENOT (E (g_)->vr_ag_prop);
	float parried = G->vr_agpar_n - n0;
	float okDis = disarmed == expectDis;
	float okParry = c == 4.0f || (parried > 0.0f) == expectParry; // (its parry may meet a fist by its weapon)
	if (c == 4.0f)
	{
		// (its forearm is neither its hand nor its weapon: nothing met)
		okExtra = G->vr_ag_strike_where == 0.0f;
	}
	float ok = (okDis && okParry) && okExtra;
	extra = bi::sprintf (qstr::s_g_g_g, extra, okDis, okParry, okExtra).id ();
	int want = expectParry != 0.0f ? qstr::parried.id () : qstr::neither.id ();
	if (expectDis != 0.0f)
	{
		want = qstr::disarmed.id ();
	}
	int got = bi::sprintf (qstr::s_parried_g_strikes_disarmed_g,
	                       disarmed != 0.0f ? qstr::disarmed.id () : qstr::armed.id (),
	                       parried,
	                       G->vr_ag_strike_dis - d0,
	                       G->vr_ag_feedbacks - fb)
	              .id ();
	int t93 = qc::VR_AGST_Name (c).id ();
	qc::VR_AGT_Check (Str (QI (bi::sprintf (qstr::strike_s_s_s_expected_s, QF (t93), got, extra, want, G->vr_ag_strike_why)
	                               .bits ())),
	                  ok);
}

// vr_armedgrunt_strike_test.qc:309
void VR_AGST_Frame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGST_Frame);
	int p = G->vr_agt_player.ofs ();
	int g_ = G->vr_agt_grunt.ofs ();
	if (G->vr_agt_step == 0.0f)
	{
		if (G->vr_agst_case == 0.0f)
		{
			G->vr_agst_keep_beat = qbi::cvar_hget (G->cvarh_vr_agrunt_strike_beat);
			G->vr_agst_keep_parry = qbi::cvar_hget (G->cvarh_vr_agrunt_parry);
			G->vr_agst_keep_scale = qbi::cvar_hget (G->cvarh_vr_timescale);
			G->vr_agst_keep_armor = qbi::cvar_hget (G->cvarh_vr_agarmor_rule);
			bi::cvar_set (qstr::vr_agrunt_parry, qstr::n1);
			bi::cvar_set (qstr::vr_agarmor_rule, qstr::n0);
			Ent (p).set (&qfields::flags, (float)((int)E (p)->flags | (int)qk::FL_NOTARGET));
		}
		if (G->vr_agst_case >= qk::VR_AGST_CASES)
		{
			qc::VR_AGST_End ();
			return;
		}
		qc::VR_AGPT_Clear ();
		qc::VR_AGPT_EmptyHand (Ent (p));
		bi::cvar_set (qstr::vr_timescale, Str (G->vr_agst_case == 14.0f ? qstr::n0_3.id () : qstr::n1.id ()));
		float beat = G->vr_agst_keep_beat;
		if (G->vr_agst_case == 3.0f)
		{
			beat = 1.0f;
		}
		else if ((G->vr_agst_case == 2.0f) || (G->vr_agst_case == 13.0f))
		{
			beat = 0.0f;
		}
		bi::localcmd (bi::sprintf (qstr::tune_vr_agrunt_strike_beat_g, beat));
		G->vr_agt_grunt = qc::VR_AGT_Spawn (WID_SHOTGUN, 60.0f);
		G->vr_agst_until = G->time + 5.0f;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		int ternary_77504 = G->vr_agst_case == 14.0f
		                        ? QI ((G->vr_hand_time_scale > 0.0f) && (G->vr_hand_time_scale <= 0.310000002f))
		                        : QI ((G->vr_hand_time_scale >= 0.99000001f) || (G->vr_hand_time_scale <= 0.0f));
		float scaled = QF (ternary_77504);
		float t0 = E (g_)->takedamage;
		int t1 = E (g_)->vr_ag_prop.ofs ();
		if (!((t0 && QF (t1) && (E (E (g_)->vr_ag_prop)->vr_ag_was_n >= 1.0f)) && scaled))
		{
			if (G->time > G->vr_agst_until)
			{
				int t90 = qc::VR_AGST_Name (G->vr_agst_case).id ();
				F (OFS_PARM0) = bi::sprintf (qstr::strike_s_timed_out_takedamage_g,
				                             QF (t90),
				                             E (g_)->takedamage,
				                             float (E (g_)->vr_ag_prop != G->world),
				                             G->vr_hand_time_scale)
				                    .bits ();
				F (OFS_PARM1) = 0.0f;
				QCPP_CALL (720286, 2, game::entry<qc::VR_AGT_Check>);
				G->vr_agt_step = 2.0f;
			}
			return;
		}
		qc::VR_AGST_Strike (Ent (g_), G->vr_agst_case);
		G->vr_agt_step = 2.0f;
		return;
	}
	qc::VR_AGT_Remove (Ent (g_));
	G->vr_agt_grunt = G->world;
	G->vr_agst_case = G->vr_agst_case + 1.0f;
	G->vr_agt_step = 0.0f;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).

#endif // QVR_TESTS
